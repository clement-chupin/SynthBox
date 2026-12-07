#pragma once
// FreeRTOS task API → pthreads

#include <pthread.h>
#include <unistd.h>
#include <stdint.h>

typedef void* TaskHandle_t;
typedef void (*TaskFunction_t)(void*);

// xTaskCreatePinnedToCore — ignore core affinity, use a pthread
static inline int xTaskCreatePinnedToCore(
    TaskFunction_t fn, const char* name, uint32_t stackSize,
    void* param, int priority, TaskHandle_t* handle, int core)
{
    (void)name; (void)stackSize; (void)priority; (void)core;
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    // Each task argument is heap-allocated so the lambda captures correctly
    struct Args { TaskFunction_t fn; void* p; };
    Args* a = new Args{fn, param};
    int r = pthread_create(&tid, &attr, [](void* v) -> void* {
        Args* a = (Args*)v;
        a->fn(a->p);
        delete a;
        return nullptr;
    }, a);
    pthread_attr_destroy(&attr);
    if (handle) *handle = (void*)(uintptr_t)tid;
    return r == 0 ? 1 : 0;
}

static inline int xTaskCreate(
    TaskFunction_t fn, const char* name, uint32_t stack,
    void* param, int prio, TaskHandle_t* handle)
{
    return xTaskCreatePinnedToCore(fn, name, stack, param, prio, handle, 0);
}

static inline unsigned uxTaskGetStackHighWaterMark(TaskHandle_t) { return 0; }   // no stack to measure here
static inline void vTaskDelay(uint32_t ticks) { usleep(ticks * 1000); }
static inline void vTaskDelayUntil(uint32_t* prev, uint32_t inc) {
    *prev += inc;
    usleep(inc * 1000);
}
static inline void vTaskDelete(TaskHandle_t) {}
static inline uint32_t xTaskGetTickCount() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}
static inline void taskYIELD() { sched_yield(); }
// portMUX_TYPE/taskENTER_CRITICAL(&mux)/taskEXIT_CRITICAL(&mux) — real ESP-IDF (this project's
// actual hardware target) requires the pointer-to-mutex form (the no-arg legacy macros aren't
// available in the framework version this builds against), so the simulator matches that same
// signature rather than the simpler no-arg one, keeping call sites identical for both targets.
// Backed by a REAL pthread mutex (not a no-op) — pthreads on the desktop can genuinely run in
// parallel across real CPU cores, unlike a single-core cooperative scheduler, so code relying
// on this for actual mutual exclusion (e.g. audio_engine.cpp's DJ background-job dispatch,
// guarding state shared between the main thread and a decode task) needs it to actually
// exclude here too, not just on real hardware.
typedef pthread_mutex_t portMUX_TYPE;
#define portMUX_INITIALIZER_UNLOCKED PTHREAD_MUTEX_INITIALIZER
static inline void taskENTER_CRITICAL(portMUX_TYPE* mux) { pthread_mutex_lock(mux); }
static inline void taskEXIT_CRITICAL(portMUX_TYPE* mux) { pthread_mutex_unlock(mux); }

// Task notifications — a real per-task counter + condition variable, keyed by the pthread
// a task runs on (a TaskHandle_t is that pthread's id, see xTaskCreatePinnedToCore above).
// These used to be stubs where ulTaskNotifyTake() returned 1 immediately, which turned
// every task that sleeps on it (main.cpp's audioHandlerTask and displayTask) into a busy
// loop pinning a whole CPU core each. `inline` (not `static inline`) so every translation
// unit shares the one registry.
struct SimTaskNotify {
    pthread_mutex_t m;
    pthread_cond_t  cv;
    uint32_t        count;
};
inline SimTaskNotify* simTaskNotifyFor(pthread_t t) {
    static pthread_mutex_t regLock = PTHREAD_MUTEX_INITIALIZER;
    static struct { pthread_t t; SimTaskNotify* n; } reg[32];
    static int regCount = 0;
    pthread_mutex_lock(&regLock);
    SimTaskNotify* n = nullptr;
    for (int i = 0; i < regCount; i++) if (pthread_equal(reg[i].t, t)) { n = reg[i].n; break; }
    if (!n && regCount < 32) {
        n = new SimTaskNotify;
        pthread_mutex_init(&n->m, nullptr);
        pthread_cond_init(&n->cv, nullptr);
        n->count = 0;
        reg[regCount].t = t; reg[regCount].n = n; regCount++;
    }
    pthread_mutex_unlock(&regLock);
    return n;
}
inline void xTaskNotifyGive(TaskHandle_t h) {
    if (!h) return;
    SimTaskNotify* n = simTaskNotifyFor((pthread_t)(uintptr_t)h);
    if (!n) return;
    pthread_mutex_lock(&n->m);
    n->count++;
    pthread_cond_signal(&n->cv);
    pthread_mutex_unlock(&n->m);
}
inline uint32_t ulTaskNotifyTake(int clearOnExit, uint32_t ticksToWait) {
    SimTaskNotify* n = simTaskNotifyFor(pthread_self());
    if (!n) { usleep(ticksToWait == 0xFFFFFFFFUL ? 1000 : ticksToWait * 1000); return 0; }
    pthread_mutex_lock(&n->m);
    if (ticksToWait == 0xFFFFFFFFUL) {
        while (n->count == 0) pthread_cond_wait(&n->cv, &n->m);
    } else if (ticksToWait > 0) {
        struct timespec ts;
        clock_gettime(CLOCK_REALTIME, &ts);
        ts.tv_sec  += ticksToWait / 1000;
        ts.tv_nsec += (long)(ticksToWait % 1000) * 1000000L;
        if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
        while (n->count == 0)
            if (pthread_cond_timedwait(&n->cv, &n->m, &ts) != 0) break;   // timed out
    }
    uint32_t v = n->count;
    if (v) n->count = clearOnExit ? 0 : v - 1;
    pthread_mutex_unlock(&n->m);
    return v;
}

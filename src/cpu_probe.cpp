// The two cores' use, measured on the board (2026-12-07, the owner: "regarde l'utilisation cpu, notamment si tu réussis à utiliser
// correctement l'entièreté du esp32 s3"): each core's FreeRTOS tick (1 kHz) samples the task running on it, so a task's share is its
// ticks over the total (statistical, +-1 % over a second). The idle tasks' share is what the core has free. Read by the test bridge's
// "cpu" verb and the "idle0" / "idle1" metrics (src/hw_test.cpp). Board only.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_freertos_hooks.h"

namespace {
constexpr int kSlots = 16;
struct Core { TaskHandle_t h[kSlots]; uint32_t n[kSlots]; uint32_t total; };
Core s_core[2];
portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR sample(int c) {
    const TaskHandle_t t = xTaskGetCurrentTaskHandle();
    Core& k = s_core[c];
    portENTER_CRITICAL_ISR(&s_mux);
    k.total++;
    for (int i = 0; i < kSlots; i++) {
        if (k.h[i] == t) { k.n[i]++; break; }
        if (!k.h[i]) { k.h[i] = t; k.n[i] = 1; break; }
    }
    portEXIT_CRITICAL_ISR(&s_mux);
}
void IRAM_ATTR tick0() { sample(0); }
void IRAM_ATTR tick1() { sample(1); }
}

void cpuProbeStart() {
    static bool on = false;
    if (on) return;
    on = esp_register_freertos_tick_hook_for_cpu(tick0, 0) == ESP_OK && esp_register_freertos_tick_hook_for_cpu(tick1, 1) == ESP_OK;
}
// Each core's tasks by share since the last call (or since cpuProbeReset()), "c0: audio2 52 loopTask 30 IDLE0 9 ... | c1: ...", in %.
// idlePct gets each core's idle share. reset: start a new window.
void cpuProbeTake(char* out, size_t n, int* idlePct, bool reset) {
    Core snap[2];
    portENTER_CRITICAL(&s_mux);
    memcpy(snap, s_core, sizeof snap);
    if (reset) memset(s_core, 0, sizeof s_core);
    portEXIT_CRITICAL(&s_mux);
    size_t k = 0; out[0] = 0;
    for (int c = 0; c < 2; c++) {
        const Core& s = snap[c];
        if (idlePct) idlePct[c] = 0;
        k += snprintf(out + k, k < n ? n - k : 0, "%sc%d:", c ? " | " : "", c);
        // biggest first, the ones over 0.5 %
        bool done[kSlots] = {};
        for (int r = 0; r < kSlots; r++) {
            int b = -1;
            for (int i = 0; i < kSlots; i++) if (s.h[i] && !done[i] && (b < 0 || s.n[i] > s.n[b])) b = i;
            if (b < 0) break;
            done[b] = true;
            const int pct = s.total ? (int)((s.n[b] * 100 + s.total / 2) / s.total) : 0;
            const char* nm = pcTaskGetName(s.h[b]);
            if (idlePct && nm && !strncmp(nm, "IDLE", 4)) idlePct[c] = pct;
            if (pct >= 1 && k < n) k += snprintf(out + k, n - k, " %s %d", nm ? nm : "?", pct);
        }
    }
}
#endif

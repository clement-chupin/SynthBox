// GrvEP: a 4 KB internal-RAM reserve for the card's writes (2026-12-10).
//
// FatFs's sector buffers live in PSRAM (CONFIG_FATFS_ALLOC_PREFER_EXTRAM) and the SDMMC host cannot DMA from there: each write
// asks heap_caps_malloc(MALLOC_CAP_DMA) for a bounce block, fopen() for its lock and FILE. With the internal heap near empty
// (SAMPL with 16 takes: ~10 KB, largest block 7.6 KB) those requests failed and a project was written as zeros. The reserve is
// taken at boot and handed back to the heap only while card writes run (SdWriteGuard, nested, from any task), so they always
// find memory; it is taken again afterwards (when it cannot be, the next guard's exit tries again).
#pragma once
#include <stdint.h>
#include <stddef.h>

#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"

static constexpr size_t kSdReserveBytes = 4096;

struct SdReserveState { void *blk; int depth; portMUX_TYPE mux; uint32_t misses; };
inline SdReserveState &sdReserveState() {
    static SdReserveState s = {nullptr, 0, portMUX_INITIALIZER_UNLOCKED, 0};
    return s;
}
inline void sdReserveTake() {   // the caller holds no lock; only one task reaches it at depth 0
    SdReserveState &s = sdReserveState();
    void *b = heap_caps_malloc(kSdReserveBytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA | MALLOC_CAP_8BIT);
    portENTER_CRITICAL(&s.mux);
    if (s.depth == 0 && !s.blk) { s.blk = b; b = nullptr; }
    if (!s.blk) s.misses++;
    portEXIT_CRITICAL(&s.mux);
    if (b) heap_caps_free(b);   // a guard opened meanwhile, or already held
}
inline void sdReserveInit() { sdReserveTake(); }   // setup()
inline void sdReserveEnter() {
    SdReserveState &s = sdReserveState();
    void *give = nullptr;
    portENTER_CRITICAL(&s.mux);
    if (s.depth++ == 0) { give = s.blk; s.blk = nullptr; }
    portEXIT_CRITICAL(&s.mux);
    if (give) heap_caps_free(give);
}
inline void sdReserveLeave() {
    SdReserveState &s = sdReserveState();
    bool last;
    portENTER_CRITICAL(&s.mux);
    last = (--s.depth == 0);
    portEXIT_CRITICAL(&s.mux);
    if (last) sdReserveTake();
}
inline bool sdReserveHeld() { return sdReserveState().blk != nullptr; }
#else
inline void sdReserveInit() {}
inline void sdReserveEnter() {}
inline void sdReserveLeave() {}
inline bool sdReserveHeld() { return true; }
#endif

struct SdWriteGuard {
    SdWriteGuard() { sdReserveEnter(); }
    ~SdWriteGuard() { sdReserveLeave(); }
    SdWriteGuard(const SdWriteGuard &) = delete;
    SdWriteGuard &operator=(const SdWriteGuard &) = delete;
};

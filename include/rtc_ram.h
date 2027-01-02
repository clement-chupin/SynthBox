// The RTC fast memory kept away from malloc() (2027-01-02, the owner: "des fois, dans SAMPLE, je n'arrive pas à charger des samples, mais si je
// reset le synthé, le sample peut être chargé").
//
// The ESP32-S3's 8 KB of RTC RAM are in the heap as ordinary internal memory (CONFIG_ESP_SYSTEM_ALLOW_RTC_FAST_MEM_AS_HEAP, precompiled):
// malloc() gives it once the main memory has no block that large, a file's stdio buffer for instance. The SD card's DMA cannot reach it, and
// ESP-IDF 5.5's driver does not see that: sdmmc_host_check_buffer_alignment() looks at the address's alignment only. The transfer is then
// reported done while nothing moved: a read returns what the buffer held (every .smp refused, every WAV "unreadable", in any mode, until
// that block went elsewhere or a restart), a write puts that garbage on the card (the files of the right size holding zeros). So all of it
// is taken at the boot: the keys' task has its stack there (it never touches the card), the rest is held for good.
#pragma once
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <esp_heap_caps.h>
static constexpr size_t kRtcStack = 5120;          // the keys' task (audioHandlerTask)
static void* s_rtcStackHold = nullptr;
static size_t s_rtcHeld = 0;
static void rtcRamFill() {                         // every block left, never given back
    for (size_t n; (n = heap_caps_get_largest_free_block(MALLOC_CAP_RTCRAM)) >= 16; ) {
        if (!heap_caps_malloc(n, MALLOC_CAP_RTCRAM)) break;
        s_rtcHeld += n;
    }
}
static void rtcRamTake() {                         // first thing in setup(), before the card
    s_rtcStackHold = heap_caps_malloc(kRtcStack + 64, MALLOC_CAP_RTCRAM);
    rtcRamFill();
}
static void rtcRamStackFree() { heap_caps_free(s_rtcStackHold); s_rtcStackHold = nullptr; }   // just before the task is made there
static size_t rtcRamFree() { return heap_caps_get_free_size(MALLOC_CAP_RTCRAM); }
#endif

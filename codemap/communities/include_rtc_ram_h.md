# include/rtc_ram.h

include/rtc_ram.h, lines 16-29, 4 functions.

> The RTC fast memory kept away from malloc() (2027-01-02, the owner: "des fois, dans SAMPLE, je n'arrive pas à charger des samples, mais si je reset le synthé, le sample peut être chargé"). The ESP32-S3's 8 KB of RTC RAM are in the heap as ordinary internal memory (CONFIG_ESP_SYSTEM_ALLOW_RTC_FAST_MEM_AS_HEAP, precompiled): malloc() gives it once the main memory has no block that large, a file's stdio buffer for instance. The SD card's DMA cannot reach it, and ESP-IDF 5.5's driver does not see that: sdmmc_host_check_buffer_alignment() looks at the address's alignment only. The transfer is then reported done while nothing moved: a read returns what the buffer held (every .smp refused, every WAV "unreadable", in any mode, until that block went elsewhere or a restart), a write puts that garbage on the card (the files of the right size holding zeros). So all of it

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5)

Called from: [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16 | `rtcRamFill()` | every block left, never given back | heap_caps_get_largest_free_block, heap_caps_malloc |
| 22 | `rtcRamTake()` | first thing in setup(), before the card | heap_caps_malloc, rtcRamFill |
| 26 | `rtcRamStackFree()` | just before the task is made there | heap_caps_free |
| 27 | `rtcRamFree()` |  | heap_caps_get_free_size |

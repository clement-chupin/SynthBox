# include/sd_reserve.h

include/sd_reserve.h, lines 19-63, 10 functions.

> GrvEP: a 4 KB internal-RAM reserve for the card's writes (2026-12-10). FatFs's sector buffers live in PSRAM (CONFIG_FATFS_ALLOC_PREFER_EXTRAM) and the SDMMC host cannot DMA from there: each write asks heap_caps_malloc(MALLOC_CAP_DMA) for a bounce block, fopen() for its lock and FILE. With the internal heap near empty (SAMPL with 16 takes: ~10 KB, largest block 7.6 KB) those requests failed and a project was written as zeros. The reserve is taken at boot and handed back to the heap only while card writes run (SdWriteGuard, nested, from any task), so they always find memory; it is taken again afterwards (when it cannot be, the next guard's exit tries again).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3)

Called from: [src/xfer_card.inc](./src_xfer_card_inc.md) (6), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 19 | `sdReserveState()` |  |  |
| 23 | `sdReserveTake()` | the caller holds no lock; only one task reaches it at depth 0 | heap_caps_free, heap_caps_malloc, sdReserveState |
| 32 | `sdReserveInit()` | setup() | sdReserveTake |
| 33 | `sdReserveEnter()` |  | heap_caps_free, sdReserveState |
| 41 | `sdReserveLeave()` |  | sdReserveState, sdReserveTake |
| 49 | `sdReserveHeld()` |  | sdReserveState |
| 51 | `sdReserveInit()` |  |  |
| 52 | `sdReserveEnter()` |  |  |
| 53 | `sdReserveLeave()` |  |  |
| 54 | `sdReserveHeld()` |  | sdReserveEnter, sdReserveLeave |

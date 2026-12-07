# src/main.cpp § PSRAM TABLES

src/main.cpp, lines 61-88, 2 functions.

> A big table the UI alone uses (patterns, paths, frame buffers: read by loop() and the core-0 tasks, never by the audio render on core 1 nor by a DMA) goes to the PSRAM: PSRAM_TABLE(name, type); #define name PSRAM_TAB(name) instead of `static type name;`, then used as before (`name` is `*pointer to the array`: indexing, sizeof, & and memcpy unchanged). The tables are allocated, zeroed, by psramTablesInit() at the very start of setup(): NOT during static initialization, where the board's PSRAM is not in the heap yet (pioarduino's qio_qspi libs have no CONFIG_SPIRAM_BOOT_INIT: initArduino() adds it, after the constructors; a static-init allocation fell back to internal

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (2)

Called from: [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 61 | `psramTableMake(void* p)` |  |  |
| 69 | `psramTablesInit()` |  | smpStaticAlloc, smpStaticBytes |

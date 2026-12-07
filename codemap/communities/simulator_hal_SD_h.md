# simulator/hal/SD.h

simulator/hal/SD.h, lines 42-258, 2 functions (vendored: keep changes minimal and marked).

> SD card simulator — maps SD paths to ~/Music/ using POSIX I/O

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (8), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 42 | `simSdRoot()` |  |  |
| 83 | `sdAbsPath(const char* sdPath)` |  | begin, flush, simSdRoot, write |

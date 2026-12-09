# simulator/hal/SD.h

simulator/hal/SD.h, lines 45-297, 3 functions (vendored: keep changes minimal and marked).

> SD card simulator — maps SD paths to ~/Music/ using POSIX I/O

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (8), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 45 | `simSdRoot()` |  |  |
| 92 | `simPhoneRoot()` | The phone's own files (2026-12-08, the owner: "aller chercher dans les musiques du téléphone pour les samples"): the card's /TELEPHONE is the phone's shared ... |  |
| 95 | `sdAbsPath(const char* sdPath)` |  | begin, flush, simPhoneRoot, simSdRoot, write |

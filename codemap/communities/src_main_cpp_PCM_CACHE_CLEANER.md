# src/main.cpp § PCM CACHE CLEANER

src/main.cpp, lines 6277-6339, 2 functions.

> Iterative depth-first recursive deletion of .pcm/.pcm16 cache files. Keeps directory handles open on a stack so openNextFile() position is preserved. Called from main loop; processes a small batch per call so OLED stays responsive. Only File::name() is used below (portable across the real ESP32 VFS FS.h, where name() is the basename, and the simulator/web SD.h HAL, which has no path()); full paths are rebuilt manually from a parallel path-string stack.

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6277 | `pcmCleanStart()` |  |  |
| 6289 | `pcmCleanStep(uint8_t entriesPerCall = 6)` | Returns true when fully done. | remove |

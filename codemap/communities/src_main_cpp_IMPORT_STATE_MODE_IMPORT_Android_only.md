# src/main.cpp § IMPORT STATE (MODE_IMPORT, Android only)

src/main.cpp, lines 1634-1701, 1 functions.

> SAF folder picker + import copy. B1 triggers the Java picker (GrvActivity. pickImportFolder(), via the one-off JNI bridge below); progress comes back not via a second JNI direction but by polling a tiny status file the Java import thread writes into the SD root — the same dir SD.h resolves to on Android (see simulator/hal/SD.h's simSdRoot() Android branch) — so this reuses the existing SD.open() file I/O instead of adding a native<-Java callback. 0=prompt/idle  1=running  2=done. On ESP32/simulator this mode just shows an "Android only" message; B1 is a no-op there (androidPickFolder() doesn't exist).

Called from: [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1634 | `androidPickFolder()` |  |  |

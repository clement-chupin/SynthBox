# src/main.cpp § BOOT CHECKS (proposition 06)

src/main.cpp, lines 89-102, 2 functions.

> A task that could not be created (no internal RAM for its stack) used to freeze the screen with no other sign. Each creation is checked; the first failure, or audioInit()'s (audioBootError()), goes to the serial port, a popup at boot and the DIAG page.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1)

Called from: [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (7), [src/modes/diag.inc](./src_modes_diag_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 89 | `bootTaskCheck(BaseType_t r, const char* name)` | A task that could not be created (no internal RAM for its stack) used to freeze the screen with no other sign. | heap_caps_get_free_size |
| 94 | `bootError()` |  | audioBootError |

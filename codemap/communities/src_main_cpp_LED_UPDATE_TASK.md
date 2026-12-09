# src/main.cpp § LED UPDATE TASK

src/main.cpp, lines 14289-15258, 2 functions.

> Binary semaphore: given by handleNoteKeyAudio() on each key event so LEDs respond immediately, even when the main loop is starved by AMY fill-buffer (Core 1).

Calls into: [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (29), [src/Leds.cpp](./src_Leds_cpp.md) (28), [simulator/sim_leds.cpp](./simulator_sim_leds_cpp.md) (28), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (9), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (2), [src/main.cpp § GEN HELPERS](./src_main_cpp_GEN_HELPERS.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (1), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1), [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](./src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) (1), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1), [src/main.cpp § KEYBOARD LAYOUT](./src_main_cpp_KEYBOARD_LAYOUT.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 14289 | `updateLedsAndShow()` |  | audioGranular2HasReverse, audioKeyLoaded, breakHeldTop, crdToIdx, dr2Played, getMidiNote, getMidiNoteByIdx, gran2KeyInfo +10 |
| 15234 | `ledUpdateTask(void*)` |  | updateLedsAndShow, xSemaphoreTake |

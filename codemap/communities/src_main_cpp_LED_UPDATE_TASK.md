# src/main.cpp § LED UPDATE TASK

src/main.cpp, lines 14402-15275, 2 functions.

> Binary semaphore: given by handleNoteKeyAudio() on each key event so LEDs respond immediately, even when the main loop is starved by AMY fill-buffer (Core 1).

Calls into: [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (25), [src/Leds.cpp](./src_Leds_cpp.md) (24), [simulator/sim_leds.cpp](./simulator_sim_leds_cpp.md) (24), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [src/main.cpp § GLOBAL / LOCAL VOLUME](./src_main_cpp_GLOBAL_LOCAL_VOLUME.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [src/beat_menu.inc](./src_beat_menu_inc.md) (2), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (2), [src/main.cpp § GEN HELPERS](./src_main_cpp_GEN_HELPERS.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 14402 | `updateLedsAndShow()` |  | audioGranular2HasReverse, audioKeyLoaded, breakHeldTop, crdToIdx, dr2Played, fxLibOf, gestActive, gestCols +19 |
| 15251 | `ledUpdateTask(void*)` |  | updateLedsAndShow, xSemaphoreTake |

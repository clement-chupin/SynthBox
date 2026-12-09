# src/main.cpp § LED UPDATE TASK

src/main.cpp, lines 15766-16861, 2 functions.

> Binary semaphore: given by handleNoteKeyAudio() on each key event so LEDs respond immediately, even when the main loop is starved by AMY fill-buffer (Core 1).

Calls into: [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (32), [src/Leds.cpp](./src_Leds_cpp.md) (31), [simulator/sim_leds.cpp](./simulator_sim_leds_cpp.md) (31), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (12), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (6), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (2), [src/main.cpp § ALEA — DRUMS with random SD samples (the owner, 2026-11-21)](./src_main_cpp_ALEA_DRUMS_with_random_SD_samples_the_owner_2026_11_21.md) (2), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (2), [src/main.cpp § GEN HELPERS](./src_main_cpp_GEN_HELPERS.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (1), [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](./src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 15766 | `updateLedsAndShow()` |  | alPatLen, alPlayed, audioGranular2HasReverse, audioKeyLoaded, breakHeldTop, crdToIdx, dr2Played, getMidiNote +18 |
| 16837 | `ledUpdateTask(void*)` |  | updateLedsAndShow, xSemaphoreTake |

# src/main.cpp § LOOP

src/main.cpp, lines 16646-20259, 2 functions.

> The current mode's pots (P2, P4-P7: rawDelta), each mode its own handling: loop() calls it once a pass, and the automation (PLAY held + a knob, autoTick()) through it again with a recorded parameter's context restored (2026-12-03).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (138), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (71), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (51), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (46), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (44), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (34), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (29), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (28), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (28), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (24), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (24), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (21)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/auto_rec.inc](./src_auto_rec_inc.md) (1), [simulator/sim_capi.cpp](./simulator_sim_capi_cpp.md) (1), [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16646 | `modePotsDispatch()` |  | applyFxPots, audioComputeStoneWaveform, audioDJIsLoaded, audioDJSetSpeed, audioDJSetStutterParams, audioFeAllOff, audioFeJoy, audioFeKnob +89 |
| 17491 | `loop()` |  | alAudioSeconds, androidPickFolder, applyAllFx, applyFxEffect, applyFxPots, applyFxSys, arIsOpen, arTick +310 |

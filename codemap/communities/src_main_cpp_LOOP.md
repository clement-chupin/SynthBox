# src/main.cpp § LOOP

src/main.cpp, lines 18681-23401, 2 functions.

> The current mode's pots (P2, P4-P7: rawDelta), each mode its own handling: loop() calls it once a pass, and the automation (PLAY held + a knob, autoTick()) through it again with a recorded parameter's context restored (2026-12-03).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (156), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (138), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (55), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (47), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (41), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (39), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (33), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (32), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (30), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (27), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (25), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (23)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/auto_rec.inc](./src_auto_rec_inc.md) (1), [simulator/sim_capi.cpp](./simulator_sim_capi_cpp.md) (1), [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 18681 | `modePotsDispatch()` |  | alDecayMs, alLenMs, alStepLen, alStepPitch, alStepVol, anyFxActive, applyFxPots, audioComputeStoneWaveform +102 |
| 20071 | `loop()` |  | alAudioSeconds, alBack, alEnsure, alForward, alLoopTick, alNavPopup, alPlay, alPlayed +289 |

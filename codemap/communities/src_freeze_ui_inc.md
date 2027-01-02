# src/freeze_ui.inc

src/freeze_ui.inc, lines 18-246, 16 functions.

Calls into: [src/freeze.inc](./src_freeze_inc.md) (13), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (9), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (5), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (3), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (3), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (2), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (2), [src/modes/siren.inc](./src_modes_siren_inc.md) (2), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (2), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (2)

Called from: [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (15), [src/hw_test.cpp](./src_hw_test_cpp.md) (14), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (8), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (8), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (5), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [src/modes/diag.inc](./src_modes_diag_inc.md) (2), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 18 | `frzHash(uint32_t h, const void* p, size_t n)` |  |  |
| 24 | `frzMix(uint32_t h, const T& v)` |  | frzHash |
| 25 | `frzGcd(int a, int b)` |  |  |
| 26 | `frzLcm(int a, int b)` |  | frzGcd |
| 29 | `frzGated(int u)` | PISTES (src/modes/tracks.inc): the unit's mode is not one of the project's | psGated |
| 31 | `frzInfo(int u, uint32_t* sig)` | The unit's loop: steps (0: silent, or not a loop: left alone), its signature. | arTgtOk, audioFeKnobValue, audioRack, audioRackParams, audioSampleRate, dxFrz, fm1IsKit, fm1StepHasNote +12 |
| 92 | `frzShown()` | the units the current mode plays (they stay live) |  |
| 104 | `frzKeyTouch()` | a note key, any mode (the keys' task) | millis |
| 105 | `frzSilence(int u)` | the notes its sequencer holds end, its engine cut (faded out already) | audioFeAllOff, audioOndeAllOff, audioRackAllNotesOff, audioSerumAllOff, fmPatternRelease, rkAllOff, srPadOff |
| 115 | `frzUnmute(int u)` | its sequencer plays again from this step, the notes under way caught up | fmChase, frzGated, rkChase |
| 123 | `frzLeave(int u, bool drop)` | heard -> the engine, at once | audioFrzLive, frzUnmute |
| 130 | `frzStep(bool fresh)` | The shared clock's step (loop(), before the tracks play it). | audioFrzPos, audioFrzSeek, audioSampleRate, bpmF, frzLeave, micros, millis |
| 159 | `frzTick()` | every loop() pass | audioFrzCapture, audioFrzDrop, audioFrzFail, audioFrzHeard, audioFrzLive, audioFrzMemAsked, audioFrzPlay, audioFrzService +10 |
| 234 | `frzHeard(int u)` |  |  |
| 236 | `simtFrz(int what)` | The runner's / the bridge's: 0..5 a unit's phase (FRP_*), 10 ONDE's, 6 the units heard from the cache (bits), 7 the cache's KB, 8 loops taken so far | audioFrzKB, frzHeard |
| 245 | `simtFrzMode(int m)` |  | grvClamp |

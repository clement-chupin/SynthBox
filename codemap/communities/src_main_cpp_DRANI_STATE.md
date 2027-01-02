# src/main.cpp § DRANI STATE

src/main.cpp, lines 4294-4764, 15 functions.

> Folder of .bvid images: first = base layer, next 8 = per-drum overlays.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (11), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (2)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (82), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (26), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (21), [src/modes/dj.inc](./src_modes_dj_inc.md) (18), [src/modes/duo.inc](./src_modes_duo_inc.md) (18), [src/modes/loop.inc](./src_modes_loop_inc.md) (18), [src/modes/grain.inc](./src_modes_grain_inc.md) (17), [src/modes/micro.inc](./src_modes_micro_inc.md) (16), [src/modes/gene.inc](./src_modes_gene_inc.md) (15), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (12), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (12), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (11)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4294 | `msgShow(const char* label, const char* text)` | A short message (a pattern picked, a bank loaded...), drawn as its own small box at the top of the screen: the pot popup is the P4-P7 view, and a message sen... | millis |
| 4305 | `bigPopupShow(const char* top, const char* val, const char* sub)` | A big centered popup (the owner, 2026-11-20: in DRUMS "on ne comprend pas très bien quelle altération est sélectionnée"): a small line on top (the pad), the ... | millis |
| 4320 | `rsCancel()` | F4 held 1 s = "the factory sounds ?", F4 again = done (2026-12-26, the owner: "Dans SIREN, et dans les autres modes où c'est nécessaire, un appuie sur F4 per... |  |
| 4340 | `potPopupReset()` | Re-baselines the "which pot just moved" snapshot and blanks the 4 slot values — called once per mode switch so a just-entered mode never shows a stale value ... | millis |
| 4349 | `potPopupFrameTick()` | Called once, at the very top of loop() (before readPots() refreshes pots[] for this iteration) — see the comment above for why this must be a once-per-iterat... | ctrlLabelsFor |
| 4369 | `btnMap(AppMode m)` | ---- One button scheme for every mode (the owner, 2026-11-18; |  |
| 4395 | `joyUnderHold(int b)` | The joystick under a held button: true while physical button b is held, and marks the hold as used. | abs, fm1CursorMove, fm1PatSelect, millis, msgShow |
| 4432 | `potPopupShow(const char* label, const char* valueStr)` |  | ctrlLabelsFor, millis |
| 4486 | `secStr(float sec, char* out, size_t n)` | A time for the long-sample readouts: ms precision under 10 s, tenths above. |  |
| 4505 | `sampleWinPosPerTurn(float w, float lenSec, float d)` | P6's travel per turn (a fraction of the file) for window w, from its speed smoothed over ~50 ms (one 10 ms tick of a slow turn must not read as a fast one). |  |
| 4513 | `sampleWinEdit(float& st, float& en, float lenSec, float jx)` |  | potPopupShow, sampleWinPosPerTurn, secStr, step |
| 4562 | `sampleWinView(float st, float en, float lenSec, float& v0, float& v1)` | The view a long-sample screen draws around the window: the whole file while the window is a large part of it, else three windows' worth centred on it (at lea... |  |
| 4568 | `stoneEnc(int ea, int eb)` | HWV2's encoders in STONE (stoneList above) | abs, audioStoneApplyWindow, audioStoneLengthMs, millis, potPopupShow, sampleWinView, secStr |
| 4598 | `drawSampleWin(const uint8_t* wave, float v0, float v1, float st, float ...)` | The waveform of [v0, v1] in the box (y0..y0+h), the window frame on it, and when zoomed a strip under it showing where the view sits in the whole file (3 px ... |  |
| 4616 | `sampleLoadText(SampleLoadState st, float sec, uint8_t err, const char* w...)` | A long sample's load as text: "Chargement... |  |

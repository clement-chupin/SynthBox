# src/main.cpp § DRANI STATE

src/main.cpp, lines 4282-4698, 15 functions.

> Folder of .bvid images: first = base layer, next 8 = per-drum overlays.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (11), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (138), [src/modes/duo.inc](./src_modes_duo_inc.md) (18), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (17), [src/modes/dj.inc](./src_modes_dj_inc.md) (17), [src/modes/loop.inc](./src_modes_loop_inc.md) (17), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (17), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (12), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (10), [src/modes/micro.inc](./src_modes_micro_inc.md) (10), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (9), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (8), [src/modes/metal.inc](./src_modes_metal_inc.md) (8)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4282 | `msgShow(const char* label, const char* text)` | A short message (a pattern picked, a bank loaded...), drawn as its own small box at the top of the screen: the pot popup is the P4-P7 view, and a message sen... | millis |
| 4293 | `bigPopupShow(const char* top, const char* val, const char* sub)` | A big centered popup (the owner, 2026-11-20: in DRUMS "on ne comprend pas très bien quelle altération est sélectionnée"): a small line on top (the pad), the ... | millis |
| 4317 | `potPopupReset()` | Re-baselines the "which pot just moved" snapshot and blanks the 4 slot values — called once per mode switch so a just-entered mode never shows a stale value ... | millis |
| 4326 | `potPopupFrameTick()` | Called once, at the very top of loop() (before readPots() refreshes pots[] for this iteration) — see the comment above for why this must be a once-per-iterat... | ctrlLabelsFor |
| 4342 | `btnMap(AppMode m)` | ---- One button scheme for every mode (the owner, 2026-11-18; |  |
| 4368 | `joyUnderHold(int b)` | The joystick under a held button: true while physical button b is held, and marks the hold as used. | abs |
| 4377 | `fm1JoyNav(float jx, float jy)` | The joystick alone, no note key held (the owner, 2026-11-25: "quand aucune touche n'est pressée, j'aimerais qu'il serve à naviguer [...] 64 pas, 4 pages de 1... | fm1CursorMove, fm1PatSelect, millis, msgShow |
| 4405 | `potPopupShow(const char* label, const char* valueStr)` |  | ctrlLabelsFor, millis |
| 4459 | `secStr(float sec, char* out, size_t n)` | A time for the long-sample readouts: ms precision under 10 s, tenths above. |  |
| 4478 | `sampleWinPosPerTurn(float w, float lenSec, float d)` | P6's travel per turn (a fraction of the file) for window w, from its speed smoothed over ~50 ms (one 10 ms tick of a slow turn must not read as a fast one). |  |
| 4486 | `sampleWinEdit(float& st, float& en, float lenSec, float jx)` |  | potPopupShow, sampleWinPosPerTurn, secStr, step |
| 4535 | `sampleWinView(float st, float en, float lenSec, float& v0, float& v1)` | The view a long-sample screen draws around the window: the whole file while the window is a large part of it, else three windows' worth centred on it (at lea... |  |
| 4541 | `stoneEnc(int ea, int eb)` | HWV2's encoders in STONE (stoneList above) | abs, audioStoneApplyWindow, audioStoneLengthMs, millis, potPopupShow, sampleWinView, secStr |
| 4571 | `drawSampleWin(const uint8_t* wave, float v0, float v1, float st, float ...)` | The waveform of [v0, v1] in the box (y0..y0+h), the window frame on it, and when zoomed a strip under it showing where the view sits in the whole file (3 px ... |  |
| 4589 | `sampleLoadText(SampleLoadState st, float sec, uint8_t err, const char* w...)` | A long sample's load as text: "Chargement... |  |

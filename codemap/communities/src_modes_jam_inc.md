# src/modes/jam.inc

src/modes/jam.inc, lines 47-409, 39 functions.

Calls into: [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (12), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (10), [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (10), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (10), [src/main.cpp](./src_main_cpp.md) (8), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (8), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (7), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (5), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/beat_menu.inc](./src_beat_menu_inc.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 47 | `jmRnd(uint32_t& s)` |  |  |
| 48 | `jmM(int k)` |  |  |
| 49 | `jmCur(int k)` |  | dxShownPat |
| 50 | `jmFilled(int k, int p)` |  | dxPatFilled |
| 51 | `jmEmpty(int k, int p)` |  | dxPatEmpty |
| 52 | `jmGo(int k, int p)` | now: the bars go on where they are (stopped: from its step 1) | dxGestSetNow, dxPages |
| 57 | `jmHash(int k, int p)` |  | jmM |
| 64 | `jmStateOf(int k, int p)` |  | jmFilled, jmHash |
| 69 | `jmWritable(int k, int p)` |  | jmStateOf |
| 70 | `jmDraftSlot(int k)` | where a new groove goes when the current pattern is kept: the draft, else the last empty one (-1: none) | jmFilled, jmStateOf |
| 76 | `jmSync(bool now)` | The pattern shown followed (changed here, in DRUMS, in GEST; | jmCur, jmFilled, jmStateOf, millis |
| 90 | `jmBuild(uint8_t (*g)[64])` | The groove of the point into g[role][step] (0..100, 0: none), 64 steps | grvClamp, jmRnd, put |
| 133 | `jmWriteTo(DxMem* m, int p, const uint8_t (*g)[64])` |  | grvClamp |
| 144 | `jmWrite()` |  | dxEnsure, jmBuild, jmCur, jmDraftSlot, jmGo, jmHash, jmM, jmSync +3 |
| 161 | `jmPick(int x, int y)` |  | grvClamp |
| 162 | `jmStyleStep(int d)` |  | potPopupShow |
| 166 | `jmLabels()` |  | fxParamName |
| 171 | `jmEnter(uint8_t)` |  | dxEnsure, jmCur, jmStateOf, jmSync |
| 179 | `jmExit(uint8_t)` |  | jmWrite |
| 180 | `jmVary()` |  | msgShow |
| 185 | `jmVaryUndo()` | (BEAT opened by F2's 2nd tap) |  |
| 186 | `jmOpenDrums()` | the kit's own mode on this pattern; back here as from GEST | jmCur, jmGo, jmWrite |
| 192 | `jmButton(uint8_t btn, bool pressed)` |  | jmOpenDrums, jmVary |
| 200 | `jmSaveOpen()` | B2's picker | jmCur, jmFilled, jmWrite, msgShow |
| 207 | `jmSaveStep(int d)` |  |  |
| 208 | `jmSaveDo()` |  | dxGestCopy, jmCur, jmGo, jmHash, jmStateOf, jmSync, millis, msgShow |
| 224 | `jmPatNext()` |  | dxGestPick, jmCur, jmSync, jmWrite, potPopupShow |
| 232 | `jmKitSwap()` | encoder B pushed: the other kit takes the groove, the one left falls silent (its saved patterns kept) | jmCur, jmEmpty, jmFilled, jmGo, jmStateOf, jmWrite, msgShow |
| 239 | `jmPushB()` |  | jmKitSwap, jmSaveDo |
| 240 | `jmKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: loop() writes the pattern) |  |
| 244 | `jmVal(int k)` |  |  |
| 245 | `jmPotLive(int i, char* out, size_t n, float* norm)` |  | jmVal |
| 254 | `jmPots()` |  | applyFxPots, grvClamp, jmVal, potAcc |
| 266 | `jmTick()` |  | grvClamp, jmCur, jmEmpty, jmFilled, jmPick, jmSaveDo, jmSaveStep, jmStateOf +4 |
| 292 | `jmModeBtn(int i, char* lbl, size_t n, bool act)` |  | fm1ClearAskClose, fm1ClearAskOpen, jmCur, jmGo, jmPatNext, jmSaveDo, jmSaveOpen, jmSaveStep +2 |
| 308 | `jmEnc(int eb)` |  | jmSaveStep, jmStyleStep |
| 310 | `jmDraw(char* buf, size_t bufN)` |  | colRect, jmCur, jmPotLive, max |
| 381 | `jmLeds()` |  | crdToIdx |
| 402 | `simtJam(int what)` | The runner / bridge: 0 the style, 1 x, 2 y, 3 the kit, 4 its pattern (1-based), 5 its hits, 6 the mean level of its snares, 7 its hits in the 4th bar, 8 its ... | jmCur, jmFilled, jmStateOf |

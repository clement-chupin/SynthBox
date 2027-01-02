# src/modes/lignes.inc

src/modes/lignes.inc, lines 43-560, 48 functions.

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (10), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (10), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (8), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (8), [include/grv_color.h](./include_grv_color_h.md) (8), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (7), [src/modes/dj.inc](./src_modes_dj_inc.md) (7), [src/main.cpp](./src_main_cpp.md) (5), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (3), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (24), [src/hw_test.cpp](./src_hw_test_cpp.md) (8), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/auto_rec.inc](./src_auto_rec_inc.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `lnLib(int ci)` |  |  |
| 44 | `lnSlot(int ci)` | the cell's module and values as rack.c reads them | lnLib |
| 50 | `lnSlotStore(int ci, const rack_slot_t& s)` |  |  |
| 51 | `lnParams(int ci, uint8_t* out)` | the values its pages show (F3's fxCellParams(): rack.c's order, a filter's envelope left out) | lnLib, rackMpOrder |
| 62 | `lnPages(int ci)` |  | lnParams |
| 63 | `lnMp(int ci, int k)` | the value at K1+k of the page shown: its index in v[], -1 none | lnParams |
| 68 | `lnEnumN(int ci, int mp)` | an enum's count (0: continuous) | lnSlot, rackEnumCount, rack_mparam_is_continuous |
| 73 | `lnLoadKnobs()` | K1-K4's positions <- the picked cell's page, the MIX page's values | lnMp, lnSlot, rackParamNorm |
| 80 | `lnCellName(int ci)` | a cell's name on the grid (7 letters at most in the 4 x 6 font; | lnLib, lnSlot, rack_mparam_format |
| 95 | `lnCellTitle(int ci)` | "A3 DELAY" | lnLib |
| 102 | `lnCellSetLib(int ci, int lib)` | ---- the state: the factory's, the flash's ---- | lnSlotStore, rack_mparam_count, rack_mparam_reset |
| 111 | `lnCellReset(int ci)` | B3: its factory values, the page kept | lnSlot, lnSlotStore, rack_mparam_count, rack_mparam_reset |
| 116 | `lnFactory()` | every cell off with the factory's chain, +12 dB, the levels at 100 %, centred | lnCellSetLib |
| 122 | `lnEnsure()` | the first time: the flash's state, else the factory's | begin, grvClamp, lnCellSetLib, lnFactory, lnPages |
| 140 | `lnSave()` |  | begin |
| 146 | `lnDirty()` |  | millis |
| 149 | `lnApply()` | ---- the engine ---- | audioLinesLine, audioLinesSet, codec_es8388_dual |
| 159 | `lnPost(int ci)` | the cell's module and values to the engine, on or off as it stands (false: no memory for it, left off) | audioLibFxSet, lnCellTitle, lnSlot, msgShow |
| 171 | `lnStereoKind(int lib)` | Its CPU share for the check at its switch-on: F3's measures (kFxCostUs[]: the master's, stereo); |  |
| 174 | `lnCost(int ci)` |  | lnLib, lnStereoKind |
| 182 | `lnCpuOk(int ci)` |  | audioLoad, fxLoadMax, lnCost, msgShow |
| 191 | `lnPick(int ci)` |  | lnLoadKnobs |
| 192 | `lnToggle(int ci)` | a key: its cell picked and switched on / off | lnCpuOk, lnDirty, lnPick, lnPost |
| 201 | `lnPickMove(int dx, int dy)` | the joystick: X a column (past the edge the next / previous row), Y a row | lnPick |
| 207 | `lnMute(int c)` |  | lnApply, lnDirty, msgShow |
| 212 | `lnMixReset()` |  | lnApply, lnDirty, lnLoadKnobs, msgShow |
| 218 | `lnListNext(int at, int d)` | ---- B2's list: the library's modules (RAND left out: no sound) ---- |  |
| 222 | `lnListOpen()` |  | lnLib |
| 223 | `lnListMove(int d)` |  | abs, lnListNext |
| 224 | `lnListPick()` | the module picked into the cell, at its factory values (on again if it was, the CPU checked) | lnCellSetLib, lnCellTitle, lnCpuOk, lnDirty, lnLib, lnLoadKnobs, lnPost, msgShow |
| 236 | `lnFactoryAll()` | F4 held (rsWhat() / rsDo()): every cell off with the factory's chain, the gains, levels and balances back | audioLibFxSet, lnApply, lnDirty, lnFactory, lnLoadKnobs |
| 244 | `lnLabels()` |  | djRecording, fxParamName, lnLib, lnMp, rack_mparam_label |
| 252 | `lnEnter(uint8_t prev)` |  | audioInputSetMonitor, lnApply, lnDirty, lnEnsure, lnFactory, lnLoadKnobs, lnPost |
| 268 | `lnExit(uint8_t next)` |  | audioLibFxSet, audioLinesSet, codec_es8388_input, djRecToggle, djRecording, lnSave |
| 277 | `lnPlay()` | F1 / PLAY | lnApply, msgShow |
| 278 | `lnButton(uint8_t btn, bool pressed)` | F2 REC, F4 the MIX page (F1: lnPlay(); F3: the FX, fxTriggerBtn()) | djRecToggle, lnLoadKnobs |
| 284 | `lnKey(uint8_t row, uint8_t col, bool pressed)` | the 4 x 4 from its top-left key (as DUO's): the left half line A's cells, the right half B's, each half in reading order |  |
| 289 | `lnFmtVal(int i, char* out, size_t n)` | K1+i's value as the screen writes it (the MIX page's, or the cell picked's) | abs, lnMp, lnSlot, rack_mparam_format |
| 303 | `lnPotLive(int i, char* out, size_t n, float* norm)` |  | lnEnumN, lnFmtVal, lnMp, potEnum |
| 311 | `lnPots()` |  | applyFxPots, dlSyncEdited, grvClamp, lnApply, lnDirty, lnEnumN, lnLoadKnobs, lnMp +4 |
| 354 | `lnEnc(int ea, int eb)` | HWV2's encoders: A's / B's gain (the list open: its cursor) | abs, grvClamp, lnApply, lnDirty, lnListMove, msgShow |
| 365 | `lnPush(int c)` | encoder A's / B's push: mute A / B (the list open: B picks, A cancels) | lnListPick, lnMute |
| 369 | `lnModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | lnCellReset, lnCellTitle, lnDirty, lnListOpen, lnListPick, lnLoadKnobs, lnMixReset, lnMute +3 |
| 393 | `lnTick()` |  | audioLinesClip, audioLinesPeak, djRecDrain, joyStepY, lnListMove, lnPickMove, lnSave, lnToggle +1 |
| 418 | `lnLed(uint8_t hue, uint8_t sat, uint8_t val)` | (the strips show code (r, g, b) as (g, b, r): noteLedColour()'s note) |  |
| 422 | `lnLeds()` | a cell on: its line's colour (A orange, B cyan; a muted line red), off: dim, the cell picked white | crdToIdx, lnLed |
| 436 | `lnDraw(char* buf, size_t bufN)` |  | abs, colRect, keyCell, lnCellName, lnCellTitle, lnFmtVal, lnLib, lnMp +2 |
| 542 | `simtLines(int k)` | The runner's metrics (simtLines()): 0 ECOUTE, 1 / 2 A's / B's gain (dB), 3 / 4 their PGA (dB), 5 / 6 muted, 7 the cell picked, 8 the MIX page, 9 the list ope... | audioLinesStereo, lnEnsure, lnLib, lnPages |

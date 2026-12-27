# src/main.cpp § DISPLAY

src/main.cpp, lines 11167-14409, 15 functions.

> Compact float for 4x6 font: ≤5 chars ("8.0k", "300", "15.5", "0.50")

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (36), [include/grv_color.h](./include_grv_color_h.md) (35), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (25), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (24), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (21), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (19), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (18), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (14), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (12), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (10), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (7), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (7)

Called from: [src/modes/dj.inc](./src_modes_dj_inc.md) (15), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (11), [src/modes/duo.inc](./src_modes_duo_inc.md) (11), [src/modes/loop.inc](./src_modes_loop_inc.md) (9), [src/modes/micro.inc](./src_modes_micro_inc.md) (8), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (8), [src/modes/grain.inc](./src_modes_grain_inc.md) (4), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (3), [src/menu_game.inc](./src_menu_game_inc.md) (3), [src/auto_rec.inc](./src_auto_rec_inc.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 11167 | `potGridPos(uint8_t potIdx, int &col, int &row)` | Screen slot (col,row in a 2x2 grid) that matches where a pot PHYSICALLY sits on the board, so a slider on the OLED is under the same corner as the knob that ... |  |
| 11214 | `drawClearAsk()` | Generic P4-P7 value popup — drawn over whatever was already drawn this frame, for POT_POPUP_HOLD_MS after the last pot touch (see potPopupShow(), called from... | colBgRect, colRect, dxCurPat, geCurPat, mpCurPat, pyCurPat, rkCurPat, srCurPat |
| 11247 | `drawBigPopup()` |  | colBgRect, colRect, indusPlate, millis, uiIndus |
| 11261 | `drawMsg()` |  | abs, colBgPx, colBgRect, colRect, drawBigPopup, drawClearAsk, millis, min +1 |
| 11313 | `waveMark(bool hw, int x, int y, int h, uint8_t col, bool dotted = ...)` | A vertical mark over a painted waveform (a beat, a cue, the playhead): on the canvas in its colour, else in u8g2 (xorPh: the playhead) | colBgPx |
| 11318 | `keyCell(int c, int y, uint8_t icon, const char* txt, bool on, uin...)` | One cell of the keys' grid (32 x 8, a tile row): its icon (0 none, 1 play, 2 pause, 3 to the start) and text, lit (inverted) when on | colRect |
| 11332 | `fKeysDraw(int y, const char* const txt[4], const bool on[4])` | F1-F4 as rounded buttons (DJ, DUO: the owner, 2026-12-02, "sépare les F1-4 des 16 touches"): each its "Fn" tag inverted and its action, the whole button lit ... | colRect |
| 11353 | `potAcc(int pot, int key)` | The pot popup's values, live (2026-11-24, the owner: "quand on change de drums, je veux reset la valeur du potard à la valeur du nouveau drums"): in the mode... |  |
| 11359 | `potLiveMs(char* out, size_t n, float ms)` |  | djPotLive, duoPotLive, gePotLive, hcPotLive, lnPotLive, lpPotLive, micPotLive, noPotLive +2 |
| 11372 | `potLive(int i, char* out, size_t n, float* norm)` |  | anyFxActive, audioFeKnobValue, djPotLive, dr2DecFromCode, dr2DecToPot, drumVolStr, duoPotLive, dxPotLive +24 |
| 11472 | `potPopupOnScreen()` | K1-K4's values already on the mode's screen: no popup over them (2026-12-22, the owner: "éviter la redondance de pop up de réglage de K1-4, si les infos sont... | fm1IsKit, fm1Kit |
| 11485 | `simtPotPopup()` | The runner's `potpopup`: 1 while the K popup shows (HWV2: not over the mode's own values). | millis, potPopupOnScreen |
| 11492 | `drawPotPopup()` |  | colBgRect, colRect, ctrlLabelsFor, drawMsg, millis, modeAccent, potGridPos, potLive +1 |
| 11616 | `menuItemAppMode(MenuItem it)` | The mode a menu item opens, for its colour: the mode whose name is the item's label (kModes[]), cached; |  |
| 11631 | `drawScreen(bool blockWait)` |  | abs, arDraw, audioApplyGranular2Splits, audioComputeGranular2Slices, audioDJComputeWaveform, audioDJGetChunkGen, audioDJGetChunkProgressFrac, audioDJGetDecodedFrames +105 |

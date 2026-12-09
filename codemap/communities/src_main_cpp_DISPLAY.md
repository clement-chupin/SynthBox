# src/main.cpp § DISPLAY

src/main.cpp, lines 10335-14251, 16 functions.

> Compact float for 4x6 font: ≤5 chars ("8.0k", "300", "15.5", "0.50")

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (33), [include/grv_color.h](./include_grv_color_h.md) (31), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (31), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (25), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (21), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (17), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (14), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (12), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (11), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (10), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (10), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (10)

Called from: [src/modes/dj.inc](./src_modes_dj_inc.md) (16), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (12), [src/modes/duo.inc](./src_modes_duo_inc.md) (12), [src/modes/loop.inc](./src_modes_loop_inc.md) (11), [src/modes/micro.inc](./src_modes_micro_inc.md) (8), [src/modes/grain.inc](./src_modes_grain_inc.md) (5), [src/modes/beat.inc](./src_modes_beat_inc.md) (4), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (4), [src/menu_game.inc](./src_menu_game_inc.md) (3), [src/auto_rec.inc](./src_auto_rec_inc.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10335 | `drawXBMScaled2x(int16_t x0, int16_t y0, const uint8_t* xbm, uint8_t srcW,...)` | Draw XBM sprite at 2× scale (each source pixel → 2×2 box) |  |
| 10351 | `drawPkmnTypeIcon(int16_t cx, int16_t cy, PokemonType type)` | Draw a small type icon at (cx,cy) center for Pokémon display (16×16 box) |  |
| 10428 | `potGridPos(uint8_t potIdx, int &col, int &row)` | Screen slot (col,row in a 2x2 grid) that matches where a pot PHYSICALLY sits on the board, so a slider on the OLED is under the same corner as the knob that ... |  |
| 10475 | `drawClearAsk()` | Generic P4-P7 value popup — drawn over whatever was already drawn this frame, for POT_POPUP_HOLD_MS after the last pot touch (see potPopupShow(), called from... | colBgRect, colRect, dxCurPat, pyCurPat, srCurPat |
| 10507 | `drawBigPopup()` |  | colBgRect, colRect, indusPlate, millis, uiIndus |
| 10521 | `drawMsg()` |  | colBgRect, colRect, drawBigPopup, drawClearAsk, millis, uiIndus |
| 10541 | `wavePaint(bool hw, int x0, int y, int n, int h, const uint8_t* v, i...)` | ---- a waveform in colour (2026-12-02, the owner on DJ's: "augmenter le contraste [...] ajouter des couleurs [...] ça ressemble à un gros paté"): on HWV2 pai... | colBgPx |
| 10559 | `waveMark(bool hw, int x, int y, int h, uint8_t col, bool dotted = ...)` | A vertical mark over a painted waveform (a beat, a cue, the playhead): on the canvas in its colour, else in u8g2 (xorPh: the playhead) | colBgPx |
| 10564 | `keyCell(int c, int y, uint8_t icon, const char* txt, bool on, uin...)` | One cell of the keys' grid (32 x 8, a tile row): its icon (0 none, 1 play, 2 pause, 3 to the start) and text, lit (inverted) when on | colRect |
| 10578 | `fKeysDraw(int y, const char* const txt[4], const bool on[4])` | F1-F4 as rounded buttons (DJ, DUO: the owner, 2026-12-02, "sépare les F1-4 des 16 touches"): each its "Fn" tag inverted and its action, the whole button lit ... | colRect |
| 10599 | `potAcc(int pot, int key)` | The pot popup's values, live (2026-11-24, the owner: "quand on change de drums, je veux reset la valeur du potard à la valeur du nouveau drums"): in the mode... |  |
| 10605 | `potLiveMs(char* out, size_t n, float ms)` |  | djPotLive, duoPotLive, lpPotLive, micPotLive, moPotLive, noPotLive, slPotLive, srPotLive |
| 10618 | `potLive(int i, char* out, size_t n, float* norm)` |  | anyFxActive, btPotLive, djPotLive, dr2DecFromCode, dr2DecToPot, drumVolStr, duoPotLive, dxPotLive +13 |
| 10695 | `drawPotPopup()` |  | colBgRect, colRect, ctrlLabelsFor, drawMsg, millis, modeAccent, potGridPos, potLive |
| 10816 | `menuItemAppMode(MenuItem it)` | The mode a menu item opens, for its colour: the mode whose name is the item's label (kModes[]), cached; |  |
| 10831 | `drawScreen(bool blockWait)` |  | abs, audioApplyGranular2Splits, audioComputeGranular2Slices, audioDJComputeWaveform, audioDJGetChunkGen, audioDJGetChunkProgressFrac, audioDJGetDecodedFrames, audioDJGetGrainAmount +109 |

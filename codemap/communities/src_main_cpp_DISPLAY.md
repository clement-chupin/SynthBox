# src/main.cpp § DISPLAY

src/main.cpp, lines 11545-15728, 16 functions.

> Compact float for 4x6 font: ≤5 chars ("8.0k", "300", "15.5", "0.50")

Calls into: [include/grv_color.h](./include_grv_color_h.md) (37), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (36), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (36), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (31), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (21), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (17), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (14), [src/main.cpp § ALEA — DRUMS with random SD samples (the owner, 2026-11-21)](./src_main_cpp_ALEA_DRUMS_with_random_SD_samples_the_owner_2026_11_21.md) (13), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (12), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (12), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (11), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (10)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (32), [src/modes/dj.inc](./src_modes_dj_inc.md) (16), [src/modes/duo.inc](./src_modes_duo_inc.md) (12), [src/modes/loop.inc](./src_modes_loop_inc.md) (11), [src/modes/micro.inc](./src_modes_micro_inc.md) (8), [src/modes/grain.inc](./src_modes_grain_inc.md) (5), [src/modes/beat.inc](./src_modes_beat_inc.md) (4), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (4), [src/menu_game.inc](./src_menu_game_inc.md) (3), [src/auto_rec.inc](./src_auto_rec_inc.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 11545 | `drawXBMScaled2x(int16_t x0, int16_t y0, const uint8_t* xbm, uint8_t srcW,...)` | Draw XBM sprite at 2× scale (each source pixel → 2×2 box) |  |
| 11561 | `drawPkmnTypeIcon(int16_t cx, int16_t cy, PokemonType type)` | Draw a small type icon at (cx,cy) center for Pokémon display (16×16 box) |  |
| 11638 | `potGridPos(uint8_t potIdx, int &col, int &row)` | Screen slot (col,row in a 2x2 grid) that matches where a pot PHYSICALLY sits on the board, so a slider on the OLED is under the same corner as the knob that ... |  |
| 11685 | `drawClearAsk()` | Generic P4-P7 value popup — drawn over whatever was already drawn this frame, for POT_POPUP_HOLD_MS after the last pot touch (see potPopupShow(), called from... | alCurPat, colBgRect, colRect, dxCurPat, mcCurPat, mtCurPat, srCurPat, tgCurPat +1 |
| 11717 | `drawBigPopup()` |  | colBgRect, colRect, indusPlate, millis, uiIndus |
| 11731 | `drawMsg()` |  | colBgRect, colRect, drawBigPopup, drawClearAsk, millis, uiIndus |
| 11751 | `wavePaint(bool hw, int x0, int y, int n, int h, const uint8_t* v, i...)` | ---- a waveform in colour (2026-12-02, the owner on DJ's: "augmenter le contraste [...] ajouter des couleurs [...] ça ressemble à un gros paté"): on HWV2 pai... | colBgPx |
| 11769 | `waveMark(bool hw, int x, int y, int h, uint8_t col, bool dotted = ...)` | A vertical mark over a painted waveform (a beat, a cue, the playhead): on the canvas in its colour, else in u8g2 (xorPh: the playhead) | colBgPx |
| 11774 | `keyCell(int c, int y, uint8_t icon, const char* txt, bool on, uin...)` | One cell of the keys' grid (32 x 8, a tile row): its icon (0 none, 1 play, 2 pause, 3 to the start) and text, lit (inverted) when on | colRect |
| 11788 | `fKeysDraw(int y, const char* const txt[4], const bool on[4])` | F1-F4 as rounded buttons (DJ, DUO: the owner, 2026-12-02, "sépare les F1-4 des 16 touches"): each its "Fn" tag inverted and its action, the whole button lit ... | colRect |
| 11808 | `potAcc(int pot, int key)` | The pot popup's values, live (2026-11-24, the owner: "quand on change de drums, je veux reset la valeur du potard à la valeur du nouveau drums"): in the mode... |  |
| 11814 | `potLiveMs(char* out, size_t n, float ms)` |  | djPotLive, duoPotLive, lpPotLive, mcPotLive, micPotLive, moPotLive, mtPotLive, noPotLive +2 |
| 11827 | `potLive(int i, char* out, size_t n, float* norm)` |  | alLenMs, alStepLen, alStepPitch, alStepVol, anyFxActive, btPotLive, djPotLive, dr2DecFromCode +18 |
| 11945 | `drawPotPopup()` |  | colBgRect, colRect, ctrlLabelsFor, drawMsg, millis, modeAccent, potGridPos, potLive |
| 12066 | `menuItemAppMode(MenuItem it)` | The mode a menu item opens, for its colour: the mode whose name is the item's label (kModes[]), cached; |  |
| 12081 | `drawScreen(bool blockWait)` |  | abs, alFileName, alLenMs, alPatLen, alPlayed, alStepLen, alStepPitch, alStepVol +128 |

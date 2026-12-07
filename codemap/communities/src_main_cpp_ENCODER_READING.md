# src/main.cpp § ENCODER READING

src/main.cpp, lines 10930-11490, 25 functions.

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (26), [src/project.inc](./src_project_inc.md) (16), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (15), [src/modes/micro.inc](./src_modes_micro_inc.md) (7), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (7), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (6), [src/modes/duo.inc](./src_modes_duo_inc.md) (6), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (6), [src/modes/dj.inc](./src_modes_dj_inc.md) (6), [src/scale_menu.inc](./src_scale_menu_inc.md) (6), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (6), [include/grv_color.h](./include_grv_color_h.md) (6)

Called from: [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (6), [src/modes/metal.inc](./src_modes_metal_inc.md) (4), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/menu_game.inc](./src_menu_game_inc.md) (3), [src/modes/noise.inc](./src_modes_noise_inc.md) (3), [src/main.cpp § GLOBAL / LOCAL VOLUME](./src_main_cpp_GLOBAL_LOCAL_VOLUME.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/modes/mod.inc](./src_modes_mod_inc.md) (2), [src/modes/siren.inc](./src_modes_siren_inc.md) (2), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1), [src/menu_games.inc](./src_menu_games_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10930 | `potEnum(int n)` |  | potLive |
| 10949 | `hwv2KTarget(int i)` | K1..K4's value, 0..1 | potLive |
| 10958 | `hwv2MacroTarget(int m)` | R1..R3's value, 0..1 |  |
| 10972 | `hwv2Banner(const char* lab, const char* val, float bar)` |  | millis, overlayFxToggle |
| 10980 | `hwv2MacroApply(int m, float pos)` |  | applyFxEffect, hwv2Banner, overlayFxToggle |
| 11018 | `hwv2PatSi()` | HWV2's encoders outside the menu (the owner, 2026-12-01: "encodeur A pour le bpm avec retour au menu principal via le clic, encodeur B pour sélectionner une ... |  |
| 11035 | `hwv2PatStep(int d)` |  | fm1PatSelect, mcPatStep, mixPatStep, msgShow, mtPatStep, seqPatSelect, tgEnsure, tgQueue |
| 11066 | `hwv2Fm1Inst()` | FM1 / FM2 (the owner, 2026-12-03: "pour FM1 et FM2, je veux que l'encodeur B serve à changer l'instrument, et B1-3 les patternes"): encoder B turned = the in... |  |
| 11067 | `fm1InstStep(int d)` |  | audioFeAllOff, feApplySound, fm1CatName, fm1Name, msgShow |
| 11073 | `hwv2Short8()` | a sequencer whose pattern is 8 steps: its keys show it whole (B1's 9-16 hidden) | djEnc, djModeBtn, djPush, duoEnc, duoModeBtn, duoPush, irActive, irBrowserLineSel +20 |
| 11100 | `hwv2SdBrowserLines()` | A file browser on screen (the shared sdFiles[] list): its visible lines, 0 = none. |  |
| 11113 | `hwv2SdCursorMove(int d, int lines)` |  |  |
| 11118 | `hwv2PotsToAccum()` |  | abs, bpmToPot, djEnc, duoEnc, fm1ClearAskClose, fm1InstStep, grvClamp, hwv2Banner +21 |
| 11211 | `hwv2DrawBanner()` |  | colRect, millis |
| 11223 | `hwv2KnobLeds(float* kv, uint8_t* caught)` | The knobs' LEDs (ledUpdateTask): VOLUME its position; |  |
| 11233 | `hwv2LayoutFor(AppMode m)` | The 4 x 4's layout per mode (include/board_hwv2.h). | fm1IsKit |
| 11250 | `hwv2ColsUsesHalf(AppMode m)` | B1..B3, the three buttons beside PLAY: the current mode's (the owner, 2026-11-30: "je n'aime pas que B1, B2, B3 soient des raccourcis [...] dans un mode, les... |  |
| 11258 | `hwv2FoldAltName(AppMode m, bool alt)` |  | trPageNext, trShownPage |
| 11271 | `hwv2ModeBtn(int i, char* lbl, size_t n, bool act)` | button i's label in the current mode (false: it does nothing here); | djModeBtn, duoModeBtn, fm1ClearAskClose, fm1ClearAskOpen, hwv2ColsUsesHalf, hwv2Fm1Inst, hwv2FoldAltName, hwv2Layout +19 |
| 11310 | `hwv2QuickTick()` |  | audioAllNotesOff, djPush, duoPush, fm1ClearAskClose, fm1ClearAskOpen, fm1NextCategory, hold, hwv2ButtonHeld +25 |
| 11397 | `modeAccent(AppMode m)` | The status strip under the modes' 128 x 128 (rows 128..159 of the TFT), drawn by the display task just before it sends a frame: the page the 4 x 4 shows (A =... | indusColTheme, indusStrip |
| 11421 | `hwv2ColTheme()` | Before a frame is sent (the display task): the tiles the drawing left unset get the theme, the mode's colour on its header's row (8 rows: its title), white o... | colFillUnset, indusColTheme, modeAccent, uiIndus |
| 11427 | `hwv2FullScreen()` |  |  |
| 11428 | `hwv2DrawStrip()` |  | bpmF, colRect, hwv2ColTheme, hwv2ModeBtn, indusStrip, modeAccent, uiIndus |
| 11455 | `readPots()` |  | hwv2PotsToAccum |

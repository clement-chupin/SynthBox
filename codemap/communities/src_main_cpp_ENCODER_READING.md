# src/main.cpp § ENCODER READING

src/main.cpp, lines 10303-11266, 32 functions.

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (40), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (22), [include/grv_color.h](./include_grv_color_h.md) (22), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (21), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (20), [src/project.inc](./src_project_inc.md) (16), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (9), [src/modes/onde.inc](./src_modes_onde_inc.md) (8), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (8), [src/beat_menu.inc](./src_beat_menu_inc.md) (8), [src/modes/photo.inc](./src_modes_photo_inc.md) (8), [src/modes/micro.inc](./src_modes_micro_inc.md) (7)

Called from: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (9), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (7), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (6), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (5), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (4), [src/modes/serum.inc](./src_modes_serum_inc.md) (4), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (3), [src/menu_game.inc](./src_menu_game_inc.md) (3), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (3), [src/modes/noise.inc](./src_modes_noise_inc.md) (3), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10303 | `potEnum(int n)` |  | grPotLive, grPush, potLive |
| 10325 | `hwv2KTarget(int i)` | K1..K4's value, 0..1 | potLive |
| 10336 | `midiRKnob(int m, float pos)` | MIDI (2026-12-14, the owner: "je veux que R1-3 ne soit pas utilisé pour leurs effets habituels mais pour le midi"): R1-R3 send the CC page's first three (mid... | hwv2Banner, midiCC |
| 10350 | `hwv2MacroTarget(int m)` | R1..R3's value, 0..1 | hwv2KnobPos |
| 10365 | `hwv2Banner(const char* lab, const char* val, float bar)` |  | millis |
| 10372 | `hwv2BannerHide()` |  | fxSysToggle |
| 10374 | `hwv2MacroApply(int m, float pos)` |  | applyFxSys, fxSysToggle, hwv2Banner, midiRKnob |
| 10413 | `hwv2PatSi()` | HWV2's encoders outside the menu (the owner, 2026-12-01: "encodeur A pour le bpm avec retour au menu principal via le clic, encodeur B pour sélectionner une ... |  |
| 10434 | `hwv2PatStep(int d)` |  | dxPatStep, fm1PatSelect, gePatStep, mixPatStep, mpPatStep, msgShow, pyPatStep, seqPatSelect |
| 10463 | `hwv2Fm1Inst()` | FM1 / FM2 (the owner, 2026-12-03: "pour FM1 et FM2, je veux que l'encodeur B serve à changer l'instrument, et B1-3 les patternes"): encoder B turned = the in... |  |
| 10464 | `fm1InstStep(int d)` |  | audioFeAllOff, feApplySound, fm1CatName, fm1Name, msgShow |
| 10470 | `hwv2Short8()` | a sequencer whose pattern is 8 steps: its keys show it whole (B1's 9-16 hidden) | djEnc, djModeBtn, djPush, duoEnc, duoModeBtn, duoPush, geModeBtn, grEnc +30 |
| 10509 | `hwv2SdBrowserLines()` | A file browser on screen (the shared sdFiles[] list): its visible lines, 0 = none. |  |
| 10522 | `hwv2SdCursorMove(int d, int lines)` |  |  |
| 10527 | `hwv2PotsToAccum()` |  | abs, arEnc, arIsOpen, bmEnc, bmIsOpen, bpmToPot, djEnc, duoEnc +38 |
| 10675 | `hwv2DrawBanner()` |  | colRect, millis |
| 10687 | `hwv2KnobLeds(float* kv, uint8_t* caught)` | The knobs' LEDs (ledUpdateTask): VOLUME its position; |  |
| 10697 | `hwv2LayoutFor(AppMode m)` | The 4 x 4's layout per mode (include/board_hwv2.h). | fm1IsKit, rackFocusKind, slPitchOn |
| 10716 | `hwv2ColsUsesHalf(AppMode m)` | B1..B3, the three buttons beside PLAY: the current mode's (the owner, 2026-11-30: "je n'aime pas que B1, B2, B3 soient des raccourcis [...] dans un mode, les... |  |
| 10724 | `hwv2FoldAltName(AppMode m, bool alt)` |  |  |
| 10737 | `midiModeBtn(int i, char* lbl, size_t n, bool act)` | button i's label in the current mode (false: it does nothing here); | midiAllNotesOff, midiCC, midiPitchBend |
| 10760 | `hwv2ModeBtn(int i, char* lbl, size_t n, bool act)` |  | applyFxEffect, audioSetEnvelope, djModeBtn, duoModeBtn, dxModeBtn, flModeBtn, fm1ClearAskClose, fm1ClearAskOpen +41 |
| 10857 | `hwv2QuickTick()` |  | arClose, arIsOpen, arPushB, audioAllNotesOff, bmClose, bmIsOpen, bmPushB, bmTapIn +43 |
| 10975 | `modeAccent(AppMode m)` | The status strip under the modes' 128 x 128 (rows 128..159 of the TFT), drawn by the display task just before it sends a frame: the page the 4 x 4 shows (A =... | indusColTheme, indusStrip |
| 11005 | `hwv2ColTheme()` | Before a frame is sent (the display task): the strips the drawing left unset get the theme, the mode's colour on its header's rows (10: its title and the lin... | colFillUnset, indusColTheme, modeAccent, uiIndus |
| 11011 | `hwv2FullScreen()` |  | phShowing |
| 11015 | `hwv2BattIcon(int x, int y)` | The battery in the menus (2026-12-08, the owner: "une icone indiquant le niveau de la batterie sur l'ecran dans les menu, mais pas touché aux modes"): an ico... | colRect, grvClamp, millis |
| 11028 | `hwv2FRow()` |  | colRect, ctrlLabelsFor |
| 11043 | `hwv2DrawStrip()` |  | bpmF, colFillUnset, colRect, hwv2BattIcon, hwv2ColTheme, hwv2FRow, hwv2ModeBtn, indusStrip +2 |
| 11114 | `seqRollDraw(const SeqRollView& v, NoteF nt, LenF ln)` |  | arpOn, colRect, grvClamp, max, min |
| 11211 | `fmDrawSeqRoll()` |  | fm1CurLen, fm1IsKit, fm1ShownPage, seqRollDraw |
| 11223 | `readPots()` |  | hwv2PotsToAccum |

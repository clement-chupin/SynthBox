# src/main.cpp § CONTROL LABELS (simulator/terminal legend)

src/main.cpp, lines 6439-7349, 36 functions.

> P1 (pots[0]) and P3 (pots[2]) are Volume and BPM for every mode without exception (see loop(): "Pot 0 = Volume (always)" / "Pot 2 (P3) = BPM (global, always)", both applied unconditionally before the per-mode switch even runs) — always printed as such below. Everything else is mode-specific and catalogued here per-mode instead of duplicating a separate label table in the simulator: the simulator has no font renderer to draw on-screen text with anyway, so this legend is meant to be read off the terminal/debug console it already prints to (see winOpenDebugConsole() on Windows) — one source of truth (this switch mirrors the actual pot/button dispatch

Calls into: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (62), [ritual/core/rack.c](./ritual_core_rack_c.md) (61), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (25), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (23), [include/grv_color.h](./include_grv_color_h.md) (23), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (16), [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (13), [src/felucca_host.c](./src_felucca_host_c.md) (13), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4)

Called from: [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (29), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (10), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (6), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (5), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (5), [src/modes/life.inc](./src_modes_life_inc.md) (5), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (5), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (5), [src/modes/siren.inc](./src_modes_siren_inc.md) (5), [src/modes/beat.inc](./src_modes_beat_inc.md) (4), [src/modes/dj.inc](./src_modes_dj_inc.md) (4), [src/modes/duo.inc](./src_modes_duo_inc.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6439 | `fxParamName(uint8_t p)` | Real parameter name of the currently-selected FX's slot p (0-3), matching exactly what the pot-dispatch code itself checks (fxList[fxSelected].paramNames[p])... |  |
| 6443 | `anyFxActive()` |  |  |
| 6451 | `rackFamCol(module_type_t t)` | MODE_RACK's screen (redone 2026-12-09, the owner: "améliorer l'ergonomie de RACK [...] limiter le pop up de paramètres vu qu'ils sont déjà affichés"; |  |
| 6457 | `rackCellName(const rack_t *r, int sl, char *out, size_t n)` |  | rack_instance, rack_type_code |
| 6461 | `rackLfoAt(int shape, float ph)` | The modulator's picture: its wave at its depth, a dot at its phase (its rate, free running), the rate written. |  |
| 6469 | `rackDrawModulePic(const rack_t *r, int sel, gui_rect_t box)` |  | colRect, draw_comb, draw_eg_graph, draw_engine_preview, draw_env, draw_filter, draw_fx_module, draw_mi_preview +13 |
| 6516 | `rackDrawLinks(const rack_t *r, int sel, int y)` | Its links, two lines: a modulator's targets with their depth, else the modulators reaching it. | colRect, draw_algo, put, rackCellName, rack_cable_format, rack_can_target, rack_depth_format, rack_find +3 |
| 6557 | `rackDrawSynth(const rack_t *r, gui_rect_t box)` | The lower half on the FM / STRINGS cell: the DX7 algorithm's diagram (his ui_graphs.c), the Strings' amp envelope. | audioRackParams, draw_algo, draw_env, synth_type_is_fm |
| 6569 | `rackDrawMenu(const rack_t *r, int y)` | The module menu (AJOUT): the families as tabs (JX), the chosen family's modules as a list (JY / encoder B), from y. | colRect, rackFamAt, rackMenuFams, rackMenuItems, rack_type_code, rack_type_name |
| 6602 | `rackKnobCell(int p, int y, const char *lab, const char *val, float nor...)` | One of K1-K4's cells: its label in the knob's colour, the value, a gauge; | colRect, millis |
| 6614 | `rackParamModulated(const rack_t *r, int sl, int i)` | a modulation on value i (matched by its short name) | drawBtnRow, rack_can_target, rack_mparam_label, rack_param_count, rack_param_name |
| 6626 | `rackDrawScreen()` |  | audioRack, colRect, drawBtnRow, gui_rect, rackCellName, rackDrawLinks, rackDrawMenu, rackDrawModulePic +35 |
| 6771 | `rackNormalizeParaEnv(rack_t *r)` | MODE_RACK helpers that need the pots (see RACK STATE above) A heavy FX (delay, reverb...) always runs once on the sum of a branch's voices. | rack_shared_start |
| 6777 | `rackPotsPickup()` |  |  |
| 6780 | `rackLoadPreset(int i)` | Replaces the whole rack with factory rack `i`, keeping the GENERAL settings (voices, volume...); | audioRack, audioRackAllNotesOff, audioRackApply, free, msgShow, rackNormalizeParaEnv, rackPotsPickup, smpBigAlloc |
| 6799 | `rackSetType(uint8_t type)` | The rack's synth type (SYNTH_FM / SYNTH_STRINGS / SYNTH_MODULAR, proposition 08): a reload; | audioRack, audioRackAllNotesOff, audioRackApply, msgShow, potPopupReset, qRackFmMax, qRackStrMax, rackPotsPickup +3 |
| 6814 | `rackInsertPicked()` |  | audioRack, audioRackApply, hwv2Banner, msgShow, potEnum, rackLoadPreset, rackNormalizeParaEnv, rackPotsPickup +7 |
| 6848 | `rackCursorTo(const rack_t *r, int sl)` | The cursor on slot sl (its row, its place there). | rackClampCursor, rackRowSlots |
| 6856 | `rackLinkStart(rack_t *r, int sl)` |  | audioRackApply, msgShow, rackNormalizeParaEnv, rackPotsPickup, rackRowSlots, rack_can_target, rack_insert_row |
| 6873 | `rackLinkEnd(rack_t *r)` |  | audioRackApply, rackClampCursor, rackCursorTo, rackNormalizeParaEnv, rackPotsPickup, rack_delete, rack_find, rack_mod_targets |
| 6884 | `rackLinkRemove(rack_t *r, int src, int lk)` |  | rack_cable_remove, rack_target_remove |
| 6889 | `rackLinkPots(rack_t *r, int tsl)` | K1-K4 in LIER on target tsl: a first step links the parameter (its default depth), the next ones set the depth. | audioRackApply, millis, msgShow, rackLinkFind, rackLinkRemove, rackLinkTargets, rackVpSteps, rack_cable_adjust +4 |
| 6917 | `rackUnlinkLast(rack_t *r)` | B3 in LIER: the link last turned removed. | audioRackApply, msgShow, rackLinkFind, rackLinkRemove, rackLinkTargets, rack_find |
| 6927 | `rackOpenMenu(const rack_t *r, bool presets)` |  | rackSynthSel |
| 6934 | `rackModeBtn(int i, char *lbl, size_t n, bool act)` | HWV2's B1-B3 in RACK (2026-12-09): B1 AJOUT (the menu; | audioRack, audioRackApply, rackClampCursor, rackInsertPicked, rackK4Target, rackLinkEnd, rackLinkStart, rackNormalizeParaEnv +6 |
| 6967 | `rackEnc(int eb)` | Encoder B in RACK: the sequence's pattern (2026-12-10; | abs, audioRack, grvClamp, rackMenuItems, rkPatStep |
| 6979 | `rackPushB()` | Encoder B pushed: the next page of K1-K4 (wrapping); | audioRack, hwv2Banner, potPopupReset, rackInsertPicked, rackPageCount, rackPotsPickup |
| 6993 | `rackOctave(int d)` |  | hwv2Banner, potPopupShow, setOctave |
| 7003 | `rackPotLive(int i, char *out, size_t n, float *norm)` | K1-K4's places for HWV2's catch: the page's values. | audioRack, ctrlLabelsForLogical, hwv2KnobPos, mixPotName, potEnum, rackEnumCount, rackPageParam, rackParamNorm +8 |
| 7037 | `ctrlLabelsFor(AppMode m)` | The labels by physical button (btnMap()). | btnMap, ctrlLabelsForLogical |
| 7044 | `ctrlLabelsForLogical(AppMode m)` |  | anyFxActive, audioRack, fe_inst_engine, fe_knob_label, fm1IsKit, fm1Kit, fxParamName, mixPotName +9 |
| 7242 | `drumScreenColors(uint8_t sp, int curStep, bool rec)` | DRUMS / TRIG's screen colours: the 16 steps in the picked part's colour, the playing one white; | colRect |
| 7250 | `drawBtnRow(AppMode m, int y)` |  | ctrlLabelsFor |
| 7279 | `updateSimCtrlLabels(AppMode m)` | Same-process mirror for the simulator's on-screen pot/button labels (see sim_window.cpp) — reads this struct directly rather than re-parsing the terminal pri... | ctrlLabelsFor |
| 7289 | `printCtrlLabels(AppMode m)` |  | ctrlLabelsFor, updateSimCtrlLabels |
| 7312 | `ambApplyPreset(uint8_t idx)` | Pushes one of config.h's kAmbientPresets[] into the live amb* state + the audio engine — mirrors mod2AlgoApply()'s reset-then-push shape. | audioModularSetEnvelope, audioModularSetFilter, audioModularSetTable, audioModularSetWtPos, drawScreen, feluAlgoApply, mod2AlgoApply, presetApply |

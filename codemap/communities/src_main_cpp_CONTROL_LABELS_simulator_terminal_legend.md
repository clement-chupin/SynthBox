# src/main.cpp § CONTROL LABELS (simulator/terminal legend)

src/main.cpp, lines 6420-7594, 57 functions.

> P1 (pots[0]) and P3 (pots[2]) are Volume and BPM for every mode without exception (see loop(): "Pot 0 = Volume (always)" / "Pot 2 (P3) = BPM (global, always)", both applied unconditionally before the per-mode switch even runs) — always printed as such below. Everything else is mode-specific and catalogued here per-mode instead of duplicating a separate label table in the simulator: the simulator has no font renderer to draw on-screen text with anyway, so this legend is meant to be read off the terminal/debug console it already prints to (see winOpenDebugConsole() on Windows) — one source of truth (this switch mirrors the actual pot/button dispatch

Calls into: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (74), [ritual/core/rack.c](./ritual_core_rack_c.md) (68), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (35), [src/felucca_host.c](./src_felucca_host_c.md) (21), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (21), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (18), [include/grv_color.h](./include_grv_color_h.md) (18), [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (15), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (11), [src/main.cpp](./src_main_cpp.md) (10), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (9), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (8)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (25), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (24), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (9), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (8), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (5), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (5), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (5), [src/modes/onde.inc](./src_modes_onde_inc.md) (5), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (5), [src/modes/serum.inc](./src_modes_serum_inc.md) (5), [src/modes/siren.inc](./src_modes_siren_inc.md) (5), [src/arp_menu.inc](./src_arp_menu_inc.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6420 | `fxParamName(uint8_t p)` | Real parameter name of the currently-selected FX's slot p (0-3), matching exactly what the pot-dispatch code itself checks (fxList[fxSelected].paramNames[p])... |  |
| 6424 | `anyFxActive()` |  |  |
| 6432 | `rackFamCol(module_type_t t)` | MODE_RACK's screen (redone 2026-12-09, the owner: "améliorer l'ergonomie de RACK [...] limiter le pop up de paramètres vu qu'ils sont déjà affichés"; |  |
| 6438 | `rackCellName(const rack_t *r, int sl, char *out, size_t n)` |  | rack_instance, rack_type_code |
| 6442 | `rackLfoAt(int shape, float ph)` | The modulator's picture: its wave at its depth, a dot at its phase (its rate, free running), the rate written. | draw_algo |
| 6453 | `rackMpLabel(const rack_slot_t *s, int i)` | A module's value name / text: rack.c's, except F1 (FM1 in the rack, 2026-12-11), whose knobs are its instrument's (their own names and values) and whose inst... | fe_inst_count, fe_inst_engine, fe_knob_label, grvClamp, rack_slot_mparam_label |
| 6458 | `rackMpFormat(const rack_slot_t *s, int i, char *out, int n)` |  | fe_inst_count, fe_inst_engine, fe_knob_range, grvClamp, rack_mparam_format |
| 6468 | `rackDrawModulePic(const rack_t *r, int sel, gui_rect_t box)` |  | colRect, draw_algo, draw_comb, draw_eg_graph, draw_engine_preview, draw_env, draw_filter, draw_fx_module +21 |
| 6559 | `rackDrawLinks(const rack_t *r, int sel, int y)` | Its links, two lines: a modulator's targets with their depth, else the modulators reaching it. | colRect, put, rackCellName, rackEnvIsAmp, rack_cable_format, rack_can_target, rack_depth_format, rack_find +3 |
| 6601 | `rackDrawSynth(const rack_t *r, gui_rect_t box)` | The lower half on the FM / STRINGS cell: the DX7 algorithm's diagram (his ui_graphs.c), the Strings' amp envelope. | audioRackParams, draw_algo, draw_env, synth_type_is_fm |
| 6618 | `rkRateIdx()` |  | audioSampleRate |
| 6620 | `rackSlotCost(const rack_t *r, int i)` | A module's cost in 1/10000 of the block, at slot `i` of `r` (its place says per voice or shared). | grvClamp, rack_is_mode_module, rack_slot_is_shared, rkRateIdx, synth_config_voices |
| 6641 | `rackTypeCost(const rack_t *r, module_type_t t, int row)` | What a type would cost added on `row` (the add menu): row M or a heavy FX once, else per voice. | rack_is_mode_module, rack_is_modulator, rack_type_shared_only, rkRateIdx, synth_config_voices |
| 6652 | `rackRowExcited(const rack_t *r, int row)` | A branch with processors and no source plays its exciter (rack_graph.cpp, src/grv_exciter.h): per voice. | rack_is_mode_module, rack_slot_is_audio |
| 6662 | `rackTotalCost(const rack_t *r)` |  | rackModular, rackRowExcited, rackSlotCost, rkRateIdx, synth_config_voices, synth_type_is_fm |
| 6671 | `rackDollars(int cost)` | 1/10000 of the block -> dollars (rounded, at least 1 for anything that costs). | rkRateIdx |
| 6677 | `rackPriceCol(int d)` |  |  |
| 6679 | `rackDrawMenu(const rack_t *r, int y)` | The module menu (AJOUT): the families as tabs (JX), the chosen family's modules as a list (JY / encoder B), from y. | colRect, rackDollars, rackFamAt, rackMenuFams, rackMenuItems, rackTypeCost, rack_type_code, rack_type_name |
| 6717 | `rackKnobCell(int p, int y, const char *lab, const char *val, float nor...)` | One of K1-K4's cells: its label in the knob's colour, the value, a gauge; | colRect, millis |
| 6729 | `rackParamModulated(const rack_t *r, int sl, int i)` | a modulation on value i (matched by its short name) | drawBtnRow, rack_can_target, rack_mparam_label, rack_param_count, rack_param_name |
| 6741 | `rackDrawScreen()` |  | audioRack, colRect, drawBtnRow, gui_rect, rackCellName, rackDollars, rackDrawLinks, rackDrawMenu +46 |
| 6915 | `rackNormalizeParaEnv(rack_t *r)` | MODE_RACK helpers that need the pots (see RACK STATE above) A heavy FX (delay, reverb...) always runs once on the sum of a branch's voices. | rack_shared_start |
| 6921 | `rackPotsPickup()` |  |  |
| 6924 | `rackLoadPreset(int i)` | Replaces the whole rack with factory rack `i`, keeping the GENERAL settings (voices, volume...); | audioRack, audioRackAllNotesOff, audioRackApply, free, msgShow, rackNormalizeParaEnv, rackPotsPickup, smpBigAlloc |
| 6943 | `rackSetType(uint8_t type)` | The rack's synth type (SYNTH_FM / SYNTH_STRINGS / SYNTH_MODULAR, proposition 08): a reload; | audioRack, audioRackAllNotesOff, audioRackApply, msgShow, potPopupReset, qRackFmMax, qRackStrMax, rackPotsPickup +3 |
| 6959 | `rackDxSync(rack_slot_t *s)` | A DX module's Algo and Fb from its patch (at its insertion and when Ptch moves: they are the patch's own until turned). | grvClamp |
| 6965 | `rackF1Sync(rack_slot_t *s)` | RACK's F1 (FM1 as a shared source, 2026-12-11): a new instrument brings its own knob values (0..1 of each knob's range) | fe_inst_count, fe_inst_engine, fe_inst_knob, fe_knob_range, grvClamp |
| 6974 | `rackCapVoices(rack_t *r)` | A DX7 voice costs ~0.1 of the block on the board (FM 4 voices 0.61, 6 0.77): one DX module, the FM type's cap; | qRackFmMax, rackSynthDelete |
| 6984 | `rackPresetSource(module_type_t t)` | PRESET's FM / STRINGS (2026-12-11, the owner: "que les FM DX7, STR [...] se comportent comme un osc"): a modular rack whose row 1 is that source alone (rows ... | audioRack, audioRackApply, msgShow, rackCapVoices, rackDxSync, rackF1Sync, rackNormalizeParaEnv, rackPotsPickup +3 |
| 6999 | `rackSynthDelete(rack_t *r)` | The FM / STRINGS cell deleted as a module (2026-12-11, the owner: "les preset FM et STR soit considéré comme un osc, qu'on puisse le supprimer comme n'import... | audioRackAllNotesOff, rackNormalizeParaEnv, rackSetType, rack_delete |
| 7005 | `rackInsertPicked()` |  | audioRack, audioRackApply, hwv2Banner, hwv2BannerHide, msgShow, potEnum, rackCapVoices, rackDxSync +13 |
| 7047 | `octStepShow()` | F4's octave in the note modes, shown (2026-12-25, the owner: "dans FM1, via F4, on ne vois pas sur quelle octave on est réglé") | hwv2Banner, nextOctave, potPopupShow |
| 7057 | `rackCursorTo(const rack_t *r, int sl)` | The cursor on slot sl (its row, its place there). | rackClampCursor, rackRowSlots |
| 7065 | `rackLinkStart(rack_t *r, int sl)` |  | audioRackApply, msgShow, rackNormalizeParaEnv, rackPotsPickup, rackRowSlots, rack_can_target, rack_insert_row |
| 7082 | `rackLinkEnd(rack_t *r)` |  | audioRackApply, rackClampCursor, rackCursorTo, rackNormalizeParaEnv, rackPotsPickup, rack_delete, rack_find, rack_mod_targets |
| 7093 | `rackLinkRemove(rack_t *r, int src, int lk)` |  | rack_cable_remove, rack_target_remove |
| 7098 | `rackLinkPots(rack_t *r, int tsl)` | K1-K4 in LIER on target tsl: a first step links the parameter (its default depth), the next ones set the depth. | audioRackApply, millis, msgShow, rackLinkFind, rackLinkRemove, rackLinkTargets, rackVpSteps, rack_cable_adjust +4 |
| 7126 | `rackUnlinkLast(rack_t *r)` | B3 in LIER: the link last turned removed. | audioRackApply, msgShow, rackLinkFind, rackLinkRemove, rackLinkTargets, rackPageStep, rack_find |
| 7137 | `rackOpenMenu(const rack_t *r, bool presets)` |  | rackSynthSel |
| 7144 | `rackModeBtn(int i, char *lbl, size_t n, bool act)` | HWV2's B1-B3 in RACK (2026-12-09): B1 AJOUT (the menu; | audioRack, audioRackApply, msgShow, rackClampCursor, rackInsertPicked, rackK4Target, rackLinkEnd, rackLinkStart +10 |
| 7183 | `rackBtnHold(int, bool)` | B1-B3 held in RACK: nothing (B3 held asked to delete for a day; |  |
| 7185 | `rackEnc(int eb)` | Encoder B in RACK: the sequence's pattern (2026-12-10; | abs, audioRack, grvClamp, rackMenuItems, rkPatStep |
| 7198 | `rackPushB()` | Encoder B pushed in the menu: the item picked (loaded / added). | audioRack, rackInsertPicked |
| 7205 | `rackPageStep(int d)` | The page of K1-K4, d pages on (wrapping). | audioRack, hwv2Banner, potPopupReset, potPopupShow, rackPageCount, rackPotsPickup, setOctave |
| 7229 | `rackModeOf(int t)` | F4 (HWV2, 2026-12-19, the owner: "accéder à leurs interfaces via le mode RACK, via le bouton F4"): on a GrvEP mode placed in the rack, that mode opens (as fr... |  |
| 7238 | `rackFocusKind()` |  | audioRack, rackSelSlot |
| 7246 | `rackF4()` |  | audioRack, hwv2Banner, rackModeOf, rackSelSlot |
| 7262 | `rkModeNotes()` | RACK's notes (the keys, its sequencer, the chords, MIDI): its graph, and the GrvEP note modes placed in it (FM1 / DX7: their own instrument, the mode itself; | audioRack |
| 7268 | `rkNoteOn(uint8_t note, float vel)` |  | audioRackNoteOn, fmNoteOn, grvClamp, rkModeNotes |
| 7273 | `rkNoteOff(uint8_t note)` |  | audioRackNoteOff, fmNoteOff, rkModeNotes |
| 7279 | `rackPotLive(int i, char *out, size_t n, float *norm)` | K1-K4's places for HWV2's catch: the page's values. | audioRack, ctrlLabelsForLogical, hwv2KnobPos, mixPotName, potEnum, rackEnumCount, rackFocusKind, rackMpFormat +11 |
| 7315 | `ctrlLabelsFor(AppMode m)` | The labels by physical button (btnMap()). | btnMap, ctrlLabelsForLogical |
| 7322 | `ctrlLabelsForLogical(AppMode m)` |  | anyFxActive, audioRack, fe_inst_engine, fe_knob_label, fm1IsKit, fm1Kit, fmKnobLabel, fxParamName +14 |
| 7493 | `drawBtnRow(AppMode m, int y)` | Positional B1-B4 row — no "B1=" prefixes, left-to-right slot position IS the label (always exactly 4 physical buttons). | ctrlLabelsFor |
| 7522 | `updateSimCtrlLabels(AppMode m)` | Same-process mirror for the simulator's on-screen pot/button labels (see sim_window.cpp) — reads this struct directly rather than re-parsing the terminal pri... | ctrlLabelsFor |
| 7532 | `printCtrlLabels(AppMode m)` |  | ctrlLabelsFor, updateSimCtrlLabels |
| 7555 | `ambApplyPreset(uint8_t idx)` | Pushes one of config.h's kAmbientPresets[] into the live amb* state + the audio engine — mirrors mod2AlgoApply()'s reset-then-push shape. | audioModularSetEnvelope, audioModularSetFilter, audioModularSetTable, audioModularSetWtPos, drawScreen |

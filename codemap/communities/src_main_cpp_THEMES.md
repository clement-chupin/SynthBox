# src/main.cpp § THEMES

src/main.cpp, lines 3257-3873, 52 functions.

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (24), [src/main.cpp](./src_main_cpp.md) (16), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (12), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (6), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (6), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (6), [ritual/core/dx7.c](./ritual_core_dx7_c.md) (5), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (4), [src/modes/hpcal.inc](./src_modes_hpcal_inc.md) (4), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (3)

Called from: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (74), [src/modes/param.inc](./src_modes_param_inc.md) (56), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (29), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (5), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (5), [src/beat_menu.inc](./src_beat_menu_inc.md) (4), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (4), [src/arp_menu.inc](./src_arp_menu_inc.md) (3), [src/auto_rec.inc](./src_auto_rec_inc.md) (3), [src/modes/param_eq.inc](./src_modes_param_eq_inc.md) (3), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/scale_menu.inc](./src_scale_menu_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3257 | `grvThemeScan()` | the built-in ones, then /THEMES's folders holding a theme.txt |  |
| 3279 | `grvNavByName(const char* v)` | The navigations by name (a theme.txt's NAV= or BASE=; |  |
| 3291 | `grvThemeBase(const char* name)` | A card theme's base (its theme.txt's BASE=MINIMALISTE / STANDARD / INDUSTRIEL): the menus and the chrome it is drawn on (g_set.ui) | grvNavByName |
| 3312 | `grvThemeApply(const char* name)` |  | menuLayDefault, menuLayParse, menuTabCount, smpBigAlloc, thSpritesLoad, uiIndus |
| 3370 | `grvBrightPct()` |  |  |
| 3371 | `grvBrightKeysPct()` |  |  |
| 3372 | `grvBrightPotsPct()` |  |  |
| 3375 | `grvSettingsApplyBright()` | The brightness: the screen (HWV2: its colours scaled, the backlight has no control; | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct |
| 3389 | `grvOutMode()` | The outputs (2026-12-02, the owner: "booster la sortie jack, et avec la possibilité de désactiver l'un ou l'autre dans le menu paramètre"): g_set.pad[0] = 0 ... |  |
| 3390 | `grvJackBoost()` |  |  |
| 3393 | `grvSettingsApplyOutputs()` |  | audioOutEqSet, audioSetJackBoostDb, audioSetMonoOut, audioSpkEqSpeaker, codec_es8388_outputs, digitalWrite, grvJackBoost, grvOutMode +1 |
| 3412 | `grvSettingsLoad(bool applyBoot)` |  | begin, grvClamp, grvSettingsApplyBright, grvSettingsApplyOutputs, grvSettingsApplyQuality, grvThemeApply, hcProtRefit, hcSave +1 |
| 3480 | `grvSettingsSave()` |  | begin, hcProtRefit, hcSave |
| 3487 | `grvSettingsChanged()` |  | millis |
| 3488 | `grvSettingsTick()` |  | audioSampleRate, audioSetSampleRate, grvSettingsSave, millis, msgShow, qSampleRate |
| 3517 | `rackModular(const rack_t *r)` | Voice caps measured on the board (2026-11-24, a chord of as many notes, render load: idle ~0.22): FM 1 voice 0.35, 4 0.61, 6 0.77, 8 0.94 (60-70 late blocks ... | synth_type_is_rack |
| 3519 | `rackSynthSel(const rack_t *r)` | The synth cell is selected: a non-modular type, the cursor on rows 1-2. | rackModular |
| 3520 | `rackSynthPages(const rack_t *r)` |  | synth_type_is_fm |
| 3524 | `rackSynthItem(const rack_t *r, int page, int p)` |  | rackSynthPages, synth_type_is_fm |
| 3528 | `rackSynthLabel(RackSynItem it)` |  | dx7_value_label, param_label, synth_config_label |
| 3536 | `rackSynthFormat(const rack_t *r, RackSynItem it, char *out, size_t n)` |  | audioRackParams, dx7_value_format, param_format, synth_config_format |
| 3556 | `rackVpPos(int k, int key, float cur, float d)` | A pot at `v` (0..1), last seen at `*last`: a continuous value follows it, a list steps once per 6% of travel (as a module's). |  |
| 3562 | `rackVpSteps(int k, int key, float d, float per)` |  |  |
| 3570 | `rackSynthNorm(rack_t *r, RackSynItem it)` |  | audioRackParams, dx7_value_get, param_norm |
| 3579 | `rackSynthPot(rack_t *r, RackSynItem it, int p, float d)` | Pot P4+p (its rawDelta `d`) on the FM / STRINGS cell's item `it`: true if the value changed. | audioRackParams, dx7_load_factory, dx7_value_set, param_adjust, param_is_continuous, param_set_norm, qRackFmMax, qRackStrMax +6 |
| 3615 | `rackSynthName(const rack_t *r)` |  | synth_type_is_fm |
| 3618 | `rackRowSlots(const rack_t *r, int row, int *out)` | The slot indexes of `row`, in slot order (a row is the global order filtered by row). |  |
| 3623 | `rackSelSlot(const rack_t *r)` |  | rackRowSlots, rackSynthSel |
| 3628 | `rackClampCursor(const rack_t *r)` |  | rackModular, rackRowSlots |
| 3636 | `rackMenuFams(const rack_t *)` | + PRESET |  |
| 3638 | `rackFamAt(int pos)` | The menu's tabs in their order on screen: HWV2 has PRESET first (2026-12-10, B1 = the presets, then the modules), HWV1 last. |  |
| 3645 | `rackFamPos(int fam)` |  |  |
| 3652 | `rackMenuItems(const rack_t *, int fam)` |  |  |
| 3658 | `rackK4Target(const rack_t *r, int sl)` | K4 = a modulator's target on HWV2 (2026-12-10, the owner: "je ne veux pas du menu B2 lier pour LFO, je veux que ça puisse se faire via le K4"): a value of it... | rack_is_modulator |
| 3667 | `rackSourceBefore(const rack_t *r, int sl)` | A source (OSC, sampler) before slot `sl` in its row: an OSC there may multiply it (MP_OC_COMB). | bpmF |
| 3679 | `dlSyncPin(rack_slot_t *s)` | The values a module's pages show (K1-K4, four a page), in order (2026-12-09, the owner: "un système modulaire ergonomique"): an OSC's most used first, and wh... | bpmF, rack_delay_sync_units |
| 3688 | `dlSyncEdited(rack_slot_t *s, int i)` | After a value of a Delay moved: Time by hand -> the Sync off; | dlSyncPin |
| 3694 | `rackMpOrder(module_type_t t, uint8_t *ord)` | A module's values in the order its pages show them: rack.c's, except the Delay's Sync next to its Time (2026-12-23). | rack_mparam_count |
| 3704 | `rackParamList(const rack_t *r, int sl, uint8_t *out)` |  | rackK4Target, rackMpOrder, rackSourceBefore, rack_mod_targets, rack_mparam_count, rack_wave_id |
| 3737 | `rackPageParam(const rack_t *r, int sl, int p)` | Value K1+p of the current page: its index in slot.v[], -1 none. | rackParamList |
| 3743 | `rackEnumCount(const rack_slot_t *s, int i)` | An enumeration's number of values (they are stored as their index, from 0). | rack_mparam_adjust |
| 3750 | `rackParamNorm(const rack_slot_t *s, int i)` |  | rackEnumCount, rack_mparam_is_continuous, rack_mparam_norm |
| 3767 | `rackLinkTargets(const rack_t *r, int tsl, uint8_t *out)` | the target's parameters a modulation can reach | rack_depth_unit, rack_param_count |
| 3774 | `rackLinkFind(const rack_t *r, int src, int tsl, int param)` | The link from modulator `src` to (tsl, param): -1 its first target, k >= 0 cable k, -2 none. |  |
| 3782 | `rackLinkFormat(const rack_t *r, int src, int lk, char *out, int n)` |  | rackFocusKind, rack_cable_format, rack_depth_format, rfDrumName, rfExit, rfFmt, rfKey, rfLabel +6 |
| 3801 | `rackPageCount(const rack_t *r)` |  | rackFocusKind, rackLinkTargets, rackParamList, rackSelSlot, rackSynthPages, rackSynthSel, rfPages |
| 3815 | `rackTargets(const rack_t *r, int self, uint8_t *ids, uint8_t *params,...)` | What P2 sweeps for a modulator: every modulation target of every other module. | rack_param_count |
| 3825 | `rackTgtList(const rack_t *r, int sl, uint8_t *ids, uint8_t *prm, int max)` | K4's target list (RACK_P_TGT): 0 none, then every parameter of another module a modulation reaches (rack_mod_can, a unit of depth). | rack_depth_unit, rack_mod_can, rack_param_count |
| 3836 | `rackTgtCur(const rack_t *r, int sl, const uint8_t *ids, const uint8_...)` |  |  |
| 3844 | `rackEnvIsAmp(const rack_t *r, int sl)` | An ENV with no target on row 1 / 2 (the first such one of its row) is that row's amp envelope (rack_graph.cpp, 2026-12-25): its DEST reads VOLUME, not AUCUNE | rack_mod_targets |
| 3850 | `rackTgtFormat(const rack_t *r, int sl, char *out, size_t no, float *norm)` | returns the list's size (with none) | rackEnvIsAmp, rackTgtCur, rackTgtList, rack_find, rack_instance, rack_param_name, rack_type_code |
| 3862 | `rackTgtStep(rack_t *r, int sl, int d)` |  | grvClamp, rackTgtCur, rackTgtList, rack_find, rack_set_target |

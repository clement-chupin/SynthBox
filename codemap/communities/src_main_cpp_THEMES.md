# src/main.cpp § THEMES

src/main.cpp, lines 3613-4149, 48 functions.

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (20), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (6), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (6), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (6), [ritual/core/dx7.c](./ritual_core_dx7_c.md) (5), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (3), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (3), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (3), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (2), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (2)

Called from: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (62), [src/modes/param.inc](./src_modes_param_inc.md) (56), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (22), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1), [src/scale_menu.inc](./src_scale_menu_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3613 | `grvThemeScan()` | the built-in ones, then /THEMES's folders holding a theme.txt |  |
| 3635 | `grvNavByName(const char* v)` | The navigations by name (a theme.txt's NAV= or BASE=; |  |
| 3647 | `grvThemeBase(const char* name)` | A card theme's base (its theme.txt's BASE=MINIMALISTE / STANDARD / INDUSTRIEL): the menus and the chrome it is drawn on (g_set.ui) | grvNavByName |
| 3668 | `grvThemeApply(const char* name)` |  | menuLayDefault, menuLayParse, menuTabCount, smpBigAlloc, thSpritesLoad, uiIndus |
| 3726 | `grvBrightPct()` |  |  |
| 3727 | `grvBrightKeysPct()` |  |  |
| 3728 | `grvBrightPotsPct()` |  |  |
| 3731 | `grvSettingsApplyBright()` | The brightness: the screen (HWV2: its colours scaled, the backlight has no control; | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct |
| 3745 | `grvOutMode()` | The outputs (2026-12-02, the owner: "booster la sortie jack, et avec la possibilité de désactiver l'un ou l'autre dans le menu paramètre"): g_set.pad[0] = 0 ... |  |
| 3746 | `grvJackBoost()` |  |  |
| 3748 | `grvSettingsApplyOutputs()` |  | audioSetJackBoostDb, codec_es8388_outputs, digitalWrite, grvJackBoost, grvOutMode, grvThemeApply |
| 3757 | `grvSettingsLoad(bool applyBoot)` |  | begin, grvSettingsApplyBright, grvSettingsApplyOutputs, grvSettingsApplyQuality, grvThemeApply, scaleApplySettings |
| 3791 | `grvSettingsSave()` |  | begin |
| 3796 | `grvSettingsChanged()` |  | millis |
| 3797 | `grvSettingsTick()` |  | audioSampleRate, audioSetSampleRate, grvSettingsSave, millis, msgShow, qSampleRate |
| 3828 | `rackModular(const rack_t *r)` |  | synth_type_is_rack |
| 3830 | `rackSynthSel(const rack_t *r)` | The synth cell is selected: a non-modular type, the cursor on rows 1-2. | rackModular |
| 3831 | `rackSynthPages(const rack_t *r)` |  | synth_type_is_fm |
| 3835 | `rackSynthItem(const rack_t *r, int page, int p)` |  | rackSynthPages, synth_type_is_fm |
| 3839 | `rackSynthLabel(RackSynItem it)` |  | dx7_value_label, param_label, synth_config_label |
| 3847 | `rackSynthFormat(const rack_t *r, RackSynItem it, char *out, size_t n)` |  | audioRackParams, dx7_value_format, param_format, synth_config_format |
| 3867 | `rackVpPos(int k, int key, float cur, float d)` | A pot at `v` (0..1), last seen at `*last`: a continuous value follows it, a list steps once per 6% of travel (as a module's). |  |
| 3873 | `rackVpSteps(int k, int key, float d, float per)` |  |  |
| 3881 | `rackSynthNorm(rack_t *r, RackSynItem it)` |  | audioRackParams, dx7_value_get, param_norm |
| 3890 | `rackSynthPot(rack_t *r, RackSynItem it, int p, float d)` | Pot P4+p (its rawDelta `d`) on the FM / STRINGS cell's item `it`: true if the value changed. | audioRackParams, dx7_load_factory, dx7_value_set, param_adjust, param_is_continuous, param_set_norm, qRackFmMax, qRackStrMax +6 |
| 3926 | `rackSynthName(const rack_t *r)` |  | synth_type_is_fm |
| 3929 | `rackRowSlots(const rack_t *r, int row, int *out)` | The slot indexes of `row`, in slot order (a row is the global order filtered by row). |  |
| 3934 | `rackSelSlot(const rack_t *r)` |  | rackRowSlots, rackSynthSel |
| 3939 | `rackClampCursor(const rack_t *r)` |  | rackModular, rackRowSlots |
| 3947 | `rackMenuFams(const rack_t *)` | + PRESET |  |
| 3949 | `rackFamAt(int pos)` | The menu's tabs in their order on screen: HWV2 has PRESET first (2026-12-10, B1 = the presets, then the modules), HWV1 last. |  |
| 3956 | `rackFamPos(int fam)` |  |  |
| 3963 | `rackMenuItems(const rack_t *, int fam)` |  |  |
| 3969 | `rackK4Target(const rack_t *r, int sl)` | K4 = a modulator's target on HWV2 (2026-12-10, the owner: "je ne veux pas du menu B2 lier pour LFO, je veux que ça puisse se faire via le K4"): a value of it... | rack_is_modulator |
| 3978 | `rackSourceBefore(const rack_t *r, int sl)` | A source (OSC, sampler) before slot `sl` in its row: an OSC there may multiply it (MP_OC_COMB). |  |
| 3986 | `rackParamList(const rack_t *r, int sl, uint8_t *out)` | The values a module's pages show (K1-K4, four a page), in order (2026-12-09, the owner: "un système modulaire ergonomique"): an OSC's most used first, and wh... | rackK4Target, rackSourceBefore, rack_mod_targets, rack_mparam_count, rack_wave_id |
| 4013 | `rackPageParam(const rack_t *r, int sl, int p)` | Value K1+p of the current page: its index in slot.v[], -1 none. | rackParamList |
| 4019 | `rackEnumCount(const rack_slot_t *s, int i)` | An enumeration's number of values (they are stored as their index, from 0). | rack_mparam_adjust |
| 4026 | `rackParamNorm(const rack_slot_t *s, int i)` |  | rackEnumCount, rack_mparam_is_continuous, rack_mparam_norm |
| 4043 | `rackLinkTargets(const rack_t *r, int tsl, uint8_t *out)` | the target's parameters a modulation can reach | rack_depth_unit, rack_param_count |
| 4050 | `rackLinkFind(const rack_t *r, int src, int tsl, int param)` | The link from modulator `src` to (tsl, param): -1 its first target, k >= 0 cable k, -2 none. |  |
| 4058 | `rackLinkFormat(const rack_t *r, int src, int lk, char *out, int n)` |  | rack_cable_format, rack_depth_format |
| 4063 | `rackPageCount(const rack_t *r)` |  | rackLinkTargets, rackParamList, rackSelSlot, rackSynthPages, rackSynthSel |
| 4076 | `rackTargets(const rack_t *r, int self, uint8_t *ids, uint8_t *params,...)` | What P2 sweeps for a modulator: every modulation target of every other module. | rack_param_count |
| 4086 | `rackTgtList(const rack_t *r, int sl, uint8_t *ids, uint8_t *prm, int max)` | K4's target list (RACK_P_TGT): 0 none, then every parameter of another module a modulation reaches (rack_mod_can, a unit of depth). | rack_depth_unit, rack_mod_can, rack_param_count |
| 4097 | `rackTgtCur(const rack_t *r, int sl, const uint8_t *ids, const uint8_...)` |  |  |
| 4103 | `rackTgtFormat(const rack_t *r, int sl, char *out, size_t no, float *norm)` | returns the list's size (with none) | rackTgtCur, rackTgtList, rack_find, rack_instance, rack_param_name, rack_type_code |
| 4115 | `rackTgtStep(rack_t *r, int sl, int d)` |  | grvClamp, rackTgtCur, rackTgtList, rack_find, rack_set_target |

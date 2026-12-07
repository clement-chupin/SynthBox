# src/main.cpp § THEMES

src/main.cpp, lines 3609-3989, 33 functions.

Calls into: [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (6), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (6), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (6), [ritual/core/dx7.c](./ritual_core_dx7_c.md) (5), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (3), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (3), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (3), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (2), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (2), [ritual/core/rack.c](./ritual_core_rack_c.md) (2)

Called from: [src/modes/param.inc](./src_modes_param_inc.md) (56), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (15), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (10), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (9), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1), [src/scale_menu.inc](./src_scale_menu_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3609 | `grvThemeScan()` | the built-in ones, then /THEMES's folders holding a theme.txt |  |
| 3631 | `grvNavByName(const char* v)` | The navigations by name (a theme.txt's NAV= or BASE=; |  |
| 3643 | `grvThemeBase(const char* name)` | A card theme's base (its theme.txt's BASE=MINIMALISTE / STANDARD / INDUSTRIEL): the menus and the chrome it is drawn on (g_set.ui) | grvNavByName |
| 3664 | `grvThemeApply(const char* name)` |  | menuLayDefault, menuLayParse, menuTabCount, smpBigAlloc, thSpritesLoad, uiIndus |
| 3722 | `grvBrightPct()` |  |  |
| 3723 | `grvBrightKeysPct()` |  |  |
| 3724 | `grvBrightPotsPct()` |  |  |
| 3727 | `grvSettingsApplyBright()` | The brightness: the screen (HWV2: its colours scaled, the backlight has no control; | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct |
| 3741 | `grvOutMode()` | The outputs (2026-12-02, the owner: "booster la sortie jack, et avec la possibilité de désactiver l'un ou l'autre dans le menu paramètre"): g_set.pad[0] = 0 ... |  |
| 3742 | `grvJackBoost()` |  |  |
| 3744 | `grvSettingsApplyOutputs()` |  | audioSetJackBoostDb, codec_es8388_outputs, digitalWrite, grvJackBoost, grvOutMode, grvThemeApply |
| 3753 | `grvSettingsLoad(bool applyBoot)` |  | begin, grvSettingsApplyBright, grvSettingsApplyOutputs, grvSettingsApplyQuality, grvThemeApply, scaleApplySettings |
| 3787 | `grvSettingsSave()` |  | begin |
| 3792 | `grvSettingsChanged()` |  | millis |
| 3793 | `grvSettingsTick()` |  | audioSampleRate, audioSetSampleRate, grvSettingsSave, millis, msgShow, qSampleRate |
| 3824 | `rackModular(const rack_t *r)` |  | synth_type_is_rack |
| 3826 | `rackSynthSel(const rack_t *r)` | The synth cell is selected: a non-modular type, the cursor on rows 1-2. | rackModular |
| 3827 | `rackSynthPages(const rack_t *r)` |  | synth_type_is_fm |
| 3831 | `rackSynthItem(const rack_t *r, int page, int p)` |  | rackSynthPages, synth_type_is_fm |
| 3835 | `rackSynthLabel(RackSynItem it)` |  | dx7_value_label, param_label, synth_config_label |
| 3843 | `rackSynthFormat(const rack_t *r, RackSynItem it, char *out, size_t n)` |  | audioRackParams, dx7_value_format, param_format, synth_config_format |
| 3863 | `rackVpPos(int k, int key, float cur, float d)` | A pot at `v` (0..1), last seen at `*last`: a continuous value follows it, a list steps once per 6% of travel (as a module's). |  |
| 3869 | `rackVpSteps(int k, int key, float d, float per)` |  |  |
| 3877 | `rackSynthNorm(rack_t *r, RackSynItem it)` |  | audioRackParams, dx7_value_get, param_norm |
| 3886 | `rackSynthPot(rack_t *r, RackSynItem it, int p, float d)` | Pot P4+p (its rawDelta `d`) on the FM / STRINGS cell's item `it`: true if the value changed. | audioRackParams, dx7_load_factory, dx7_value_set, param_adjust, param_is_continuous, param_set_norm, qRackFmMax, qRackStrMax +6 |
| 3922 | `rackSynthName(const rack_t *r)` |  | synth_type_is_fm |
| 3925 | `rackRowSlots(const rack_t *r, int row, int *out)` | The slot indexes of `row`, in slot order (a row is the global order filtered by row). |  |
| 3930 | `rackSelSlot(const rack_t *r)` |  | rackRowSlots, rackSynthSel |
| 3935 | `rackClampCursor(const rack_t *r)` |  | rackModular, rackRowSlots |
| 3943 | `rackMenuFams(const rack_t *)` | + PRESET |  |
| 3944 | `rackMenuItems(const rack_t *, int fam)` |  |  |
| 3947 | `rackPageCount(const rack_t *r)` |  | rackSelSlot, rackSynthPages, rackSynthSel, rack_mparam_count |
| 3954 | `rackTargets(const rack_t *r, int self, uint8_t *ids, uint8_t *params,...)` | What P2 sweeps for a modulator: every modulation target of every other module. | rack_param_count |

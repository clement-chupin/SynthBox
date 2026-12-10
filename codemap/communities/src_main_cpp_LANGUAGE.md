# src/main.cpp § LANGUAGE

src/main.cpp, lines 3485-3612, 15 functions.

> The UI in English (2026-12-01, the owner: "un paramètre de langue, avec actuellement uniquement FR et EN"): include/oled.h's GrvTrDisplay hands every string drawn / measured to grvTr() while g_grvLang is 1: the phrases of src/lang_en.inc first (whole words, case-insensitive), then each word through its dictionary (a binary search), in the word's own case style (UPPER, Capitalized, lower); "L'" / "D'" before an unknown word are dropped. Unknown words (names, English already) pass as they are. 8 buffers in turn: the display task (the strip) and loop() may both translate.

Calls into: [src/scale_menu.inc](./src_scale_menu_inc.md) (9), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (4), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (4), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (4), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (3), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (3), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (1)

Called from: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (7), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/modes/param.inc](./src_modes_param_inc.md) (3), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3485 | `trUp(char c)` |  |  |
| 3486 | `trWordCh(char c)` |  |  |
| 3487 | `trCmpN(const char* a, const char* key, int n)` | a (n chars, any case) against an uppercase key | trUp |
| 3495 | `trWord(const char* w, int n)` |  | trCmpN |
| 3504 | `grvTr(const char* s)` |  | put, scaleApplySettings, scaleNoteMode, smClose, smDraw, smEnc, smIsOpen, smOpen +5 |
| 3570 | `uiGame()` |  |  |
| 3571 | `uiIndus()` |  |  |
| 3572 | `uiGameAny()` | a game: the hero, the iris |  |
| 3573 | `uiRowNav()` | one row |  |
| 3577 | `qFxLoadMax()` | The quality profile: what each one changes (the screen of MODE_PARAM says it too). |  |
| 3578 | `qRackFmMax()` |  |  |
| 3579 | `qRackStrMax()` |  |  |
| 3580 | `qSampleRate()` |  |  |
| 3582 | `bpmToPot(int b)` | P3's value for a BPM (loop() maps it back: 40 + v^2 x 560), so the first pass keeps the BPM set at boot / by PARAM. |  |
| 3587 | `grvSettingsApplyQuality()` |  | audioSampleRate, audioSetQuality, audioSetSampleRate, menuLayDefault, menuLayParse, menuTabCount, millis, qSampleRate +1 |

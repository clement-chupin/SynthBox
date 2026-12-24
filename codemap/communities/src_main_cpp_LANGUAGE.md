# src/main.cpp § LANGUAGE

src/main.cpp, lines 3006-3197, 15 functions.

> The UI in English (2026-12-01, the owner: "un paramètre de langue, avec actuellement uniquement FR et EN"): include/oled.h's GrvTrDisplay hands every string drawn / measured to grvTr() while g_grvLang is 1: the phrases of src/lang_en.inc first (whole words, case-insensitive), then each word through its dictionary (a binary search), in the word's own case style (UPPER, Capitalized, lower); "L'" / "D'" before an unknown word are dropped. Unknown words (names, English already) pass as they are. 8 buffers in turn: the display task (the strip) and loop() may both translate.

Calls into: [src/scale_menu.inc](./src_scale_menu_inc.md) (18), [src/beat_menu.inc](./src_beat_menu_inc.md) (14), [src/arp_menu.inc](./src_arp_menu_inc.md) (11), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (4), [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (4), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (4), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (3), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (3), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (1), [src/modes/micro.inc](./src_modes_micro_inc.md) (1), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (7), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/modes/param.inc](./src_modes_param_inc.md) (3), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3006 | `trUp(char c)` |  |  |
| 3007 | `trWordCh(char c)` |  |  |
| 3008 | `trCmpN(const char* a, const char* key, int n)` | a (n chars, any case) against an uppercase key | trUp |
| 3016 | `trWord(const char* w, int n)` |  | trCmpN |
| 3026 | `grvTr(const char* s)` |  | arClose, arDraw, arEnc, arIsOpen, arOpen, arPushB, arTick, arpKey +41 |
| 3155 | `uiGame()` |  |  |
| 3156 | `uiIndus()` |  |  |
| 3157 | `uiGameAny()` | a game: the hero, the iris |  |
| 3158 | `uiRowNav()` | one row |  |
| 3162 | `qFxLoadMax()` | The quality profile: what each one changes (the screen of MODE_PARAM says it too). |  |
| 3163 | `qRackFmMax()` |  |  |
| 3164 | `qRackStrMax()` |  |  |
| 3165 | `qSampleRate()` | (ECO 16 kHz since 2026-12-20) |  |
| 3167 | `bpmToPot(int b)` | P3's value for a BPM (loop() maps it back: 40 + v^2 x 560), so the first pass keeps the BPM set at boot / by PARAM. |  |
| 3172 | `grvSettingsApplyQuality()` |  | audioSampleRate, audioSetQuality, audioSetSampleRate, menuLayDefault, menuLayParse, menuTabCount, millis, qSampleRate +1 |

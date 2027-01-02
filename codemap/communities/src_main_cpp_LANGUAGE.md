# src/main.cpp § LANGUAGE

src/main.cpp, lines 3089-3333, 22 functions.

> The UI in English (2026-12-01, the owner: "un paramètre de langue, avec actuellement uniquement FR et EN"): include/oled.h's GrvTrDisplay hands every string drawn / measured to grvTr() while g_grvLang is 1: the phrases of src/lang_en.inc first (whole words, case-insensitive), then each word through its dictionary (a binary search), in the word's own case style (UPPER, Capitalized, lower); "L'" / "D'" before an unknown word are dropped. Unknown words (names, English already) pass as they are. 8 buffers in turn: the display task (the strip) and loop() may both translate.

Calls into: [src/scale_menu.inc](./src_scale_menu_inc.md) (18), [src/beat_menu.inc](./src_beat_menu_inc.md) (16), [src/arp_menu.inc](./src_arp_menu_inc.md) (11), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (6), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (4), [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (4), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (4), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (3), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (1), [src/modes/micro.inc](./src_modes_micro_inc.md) (1), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/project.inc](./src_project_inc.md) (10), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (7), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (7), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (6), [src/modes/param.inc](./src_modes_param_inc.md) (5), [src/modes/micro.inc](./src_modes_micro_inc.md) (4), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (4), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/modes/dj.inc](./src_modes_dj_inc.md) (3), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3089 | `trUp(char c)` |  |  |
| 3090 | `trWordCh(char c)` |  |  |
| 3091 | `trCmpN(const char* a, const char* key, int n)` | a (n chars, any case) against an uppercase key | trUp |
| 3099 | `trWord(const char* w, int n)` |  | trCmpN |
| 3109 | `grvTr(const char* s)` |  | put, trUp, trWord, trWordCh |
| 3192 | `recFmtCh()` | The WAVs' format (2026-12-25, the owner: "je veux pouvoir régler l'enregistrement des .wav, en mono ou stéréo, et en khz dans le menu param"): every take of ... |  |
| 3193 | `recFmtRate()` |  | audioSampleRate |
| 3195 | `recWavOpen(RecWav& w, const char* p, bool live, bool mono = false)` | a take's file at that format; | audioSampleRate, begin, recFmtCh, recFmtRate |
| 3210 | `recDir(char* o, size_t n)` |  |  |
| 3213 | `recBase(const char* p)` |  |  |
| 3216 | `recIsOutTake(const char* p)` | A take of the OUTPUT (REC's PRISE / BOUCLE, a track, the older audio.wav / master.wav): replayed at the level it was heard; | recBase |
| 3223 | `prjBrowseSeed(uint32_t& seen, char* o, size_t n, bool slash = false)` | The browsers' first folder after a change of project: its own when it holds sounds (true once per change and per browser: `seen`) | arClose, arDraw, arEnc, arIsOpen, arOpen, arPushB, arTick, arpKey +40 |
| 3291 | `uiGame()` |  |  |
| 3292 | `uiIndus()` |  |  |
| 3293 | `uiGameAny()` | a game: the hero, the iris |  |
| 3294 | `uiRowNav()` | one row |  |
| 3298 | `qFxLoadMax()` | The quality profile: what each one changes (the screen of MODE_PARAM says it too). |  |
| 3299 | `qRackFmMax()` |  |  |
| 3300 | `qRackStrMax()` |  |  |
| 3301 | `qSampleRate()` | (ECO 16 kHz since 2026-12-20) |  |
| 3303 | `bpmToPot(int b)` | P3's value for a BPM (loop() maps it back: 40 + v^2 x 560), so the first pass keeps the BPM set at boot / by PARAM. |  |
| 3308 | `grvSettingsApplyQuality()` |  | audioSampleRate, audioSetQuality, audioSetSampleRate, menuLayDefault, menuLayParse, menuTabCount, millis, qSampleRate +1 |

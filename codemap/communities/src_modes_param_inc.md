# src/modes/param.inc

src/modes/param.inc, lines 42-422, 23 functions.

> MODE_PARAM: the general settings (2026-11-27, the owner: "un mode paramètre permettant de régler des paramètres généraux comme le BPM par défaut, le volume par défaut, la qualité audio par défaut, l'interface graphique par défaut"). A mode of src/modes/ (proposition 05). The values themselves (GrvSettings g_set, their load / save in the flash, what the quality profile changes) are main.cpp's "GENERAL SETTINGS" block. Eight cards, 5 shown (the list scrolls): BPM, VOLUME (at boot), QUALITE (ECO / NORMAL / HAUTE, at once), THEME (at once), then (2026-12-01, the owner: "diviser en 3 paramètres le paramètre de luminosité") LUM ECRAN, LED TOUCHES, LED POTARDS (10..100 %, at once), and LANGUE (FR / EN, at once: grvTr()).

Calls into: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (56), [src/modes/param_eq.inc](./src_modes_param_eq_inc.md) (19), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (5), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (3), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (2), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (2), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (47), [src/hw_test.cpp](./src_hw_test_cpp.md) (7)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 42 | `parRateStr(uint32_t hz, char* o, size_t n)` | 44100 -> "44.1 kHz", 32000 -> "32 kHz" |  |
| 54 | `parFmt(int k, char* o, size_t n)` |  | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, parRateStr |
| 72 | `parThemeN()` | the built-in themes, then the card's |  |
| 73 | `parThemeIdx()` | the current one in that list |  |
| 77 | `parThemeSet(int i)` |  | grvThemeApply, grvThemeBase, parThemeN |
| 84 | `parStep(int d, bool big)` | One step of the picked card's value (big: the joystick held a while, x5 on BPM / volume). | audioSetMonoOut, grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, grvSettingsApplyBright, grvSettingsApplyOutputs +7 |
| 108 | `parLabels()` |  |  |
| 111 | `parEnter(uint8_t prev)` |  | grvThemeScan |
| 112 | `parExit(uint8_t next)` |  | grvSettingsSave, peClose |
| 113 | `parButton(uint8_t btn, bool pressed)` |  | audioSetMonoOut, bpmToPot, grvSettingsApplyBright, grvSettingsApplyOutputs, grvSettingsApplyQuality, grvSettingsChanged, msgShow, parThemeSet +2 |
| 141 | `parKey(uint8_t row, uint8_t col, bool pressed)` | (no sound here, but in the EQ pages) | peIsOpen, peKey |
| 142 | `parPots()` |  | parStep, peIsOpen, peLineStep, peStep |
| 156 | `parTick()` |  | grvSettingsTick, hwv2EncPushHeld, hwv2JoyPushHeld, millis, parStep, peClose, peIsOpen, peLineStep +2 |
| 183 | `parIcon(int k, int x, int y)` | The cards' icons (16 x 16 at x, y), animated: the metronome swings at the default tempo, the speaker's waves follow the volume, the quality's bars, the inter... | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, millis |
| 282 | `parDraw(char* buf, size_t bufN)` |  | audioSampleRate, drawBtnRow, grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, parFmt +6 |
| 366 | `parLeds()` |  |  |
| 370 | `simtParam(int k)` | The runner's metrics (simtParam()): 0 the card (1-based), 1 BPM, 2 volume %, 3 quality, 4 interface, 5 the menu's tab / land, 6 the menu's item (1-based, 0 o... | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, menuCols, parThemeIdx, peMetric +2 |
| 399 | `simtRecFmt(int ch, int hz)` | the runner's "recfmt CH HZ" (the nearest rate of kRecRates[]) | abs |
| 407 | `simtMonoOut(int on, bool save)` | The runner's / the bridge's "monoout 0/1" (PARAM's CANAUX AUDIO): save false = the output only, the owner's setting untouched (the bridge; | audioSetMonoOut |
| 412 | `simtSettingsReload()` |  | grvSettingsLoad |
| 413 | `simtSetUi(int ui)` |  | grvThemeApply |
| 416 | `simtUiKeep(bool restore)` | The board bridge: the owner's navigation / theme kept at a test's first "ui" (restore false), put back at its "end" (restore true). | grvThemeApply |
| 421 | `simtSetTheme(const char* name)` |  | grvThemeApply, grvThemeBase |

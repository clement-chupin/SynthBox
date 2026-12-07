# src/modes/param.inc

src/modes/param.inc, lines 35-317, 20 functions.

> MODE_PARAM: the general settings (2026-11-27, the owner: "un mode paramètre permettant de régler des paramètres généraux comme le BPM par défaut, le volume par défaut, la qualité audio par défaut, l'interface graphique par défaut"). A mode of src/modes/ (proposition 05). The values themselves (GrvSettings g_set, their load / save in the flash, what the quality profile changes) are main.cpp's "GENERAL SETTINGS" block. Eight cards, 5 shown (the list scrolls): BPM, VOLUME (at boot), QUALITE (ECO / NORMAL / HAUTE, at once), THEME (at once), then (2026-12-01, the owner: "diviser en 3 paramètres le paramètre de luminosité") LUM ECRAN, LED TOUCHES, LED POTARDS (10..100 %, at once), and LANGUE (FR / EN, at once: grvTr()).

Calls into: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (56), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (4), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (2), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (21), [src/hw_test.cpp](./src_hw_test_cpp.md) (5)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 35 | `parFmt(int k, char* o, size_t n)` |  | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode |
| 49 | `parThemeN()` | the built-in themes, then the card's |  |
| 50 | `parThemeIdx()` | the current one in that list |  |
| 54 | `parThemeSet(int i)` |  | grvThemeApply, grvThemeBase, parThemeN |
| 61 | `parStep(int d, bool big)` | One step of the picked card's value (big: the joystick held a while, x5 on BPM / volume). | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, grvSettingsApplyBright, grvSettingsApplyOutputs, grvSettingsApplyQuality +5 |
| 81 | `parLabels()` |  |  |
| 84 | `parEnter(uint8_t prev)` |  | grvThemeScan |
| 85 | `parExit(uint8_t next)` |  | grvSettingsSave |
| 86 | `parButton(uint8_t btn, bool pressed)` |  | bpmToPot, grvSettingsApplyBright, grvSettingsApplyOutputs, grvSettingsApplyQuality, grvSettingsChanged, msgShow, parThemeSet |
| 109 | `parKey(uint8_t row, uint8_t col, bool pressed)` | (no sound here) |  |
| 110 | `parPots()` |  | parStep |
| 118 | `parTick()` |  | grvSettingsTick, millis, parStep |
| 136 | `parIcon(int k, int x, int y)` | The cards' icons (16 x 16 at x, y), animated: the metronome swings at the default tempo, the speaker's waves follow the volume, the quality's bars, the inter... | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, millis |
| 207 | `parDraw(char* buf, size_t bufN)` |  | drawBtnRow, grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, parFmt, parIcon +2 |
| 280 | `parLeds()` |  |  |
| 284 | `simtParam(int k)` | The runner's metrics (simtParam()): 0 the card (1-based), 1 BPM, 2 volume %, 3 quality, 4 interface, 5 the menu's tab / land, 6 the menu's item (1-based, 0 o... | grvBrightKeysPct, grvBrightPct, grvBrightPotsPct, grvJackBoost, grvOutMode, menuCols, parThemeIdx |
| 307 | `simtSettingsReload()` |  | grvSettingsLoad |
| 308 | `simtSetUi(int ui)` |  | grvThemeApply |
| 311 | `simtUiKeep(bool restore)` | The board bridge: the owner's navigation / theme kept at a test's first "ui" (restore false), put back at its "end" (restore true). | grvThemeApply |
| 316 | `simtSetTheme(const char* name)` |  | grvThemeApply, grvThemeBase |

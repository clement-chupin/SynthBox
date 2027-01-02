# src/main.cpp § MENU

src/main.cpp, lines 8535-8751, 10 functions.

> MENU_RESET (2026-12-22, the owner: "un mode RESET, qui, quand clique dessus, redémarre le synthé"): the settings waiting for their debounced save written, a screen, then the restart. The simulator starts itself again (the test runner only counts: g_resetCount).

Calls into: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (55), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (19), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (4), [src/menu_game.inc](./src_menu_game_inc.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (3), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/skin_indus.inc](./src_skin_indus_inc.md) (2), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (1), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/menu_styles.inc](./src_menu_styles_inc.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (6), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1), [src/modes/transfer.inc](./src_modes_transfer_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8535 | `grvRestart(const char* title = "RESET", const char* text = "REDEMARR...)` |  | delay, drawScreen, grvSettingsSave, msgShow |
| 8556 | `dispatchMenuItem(MenuItem item)` |  | fmOpen, grvRestart, prjBrowseSeed, psMenuPicked, sdListDir, switchMode |
| 8627 | `selectMenuItem()` |  | dispatchMenuItem, gmDraw, gmMapMove, gmMenuPoll, indusMenuDraw, indusPlate, menuCatItem, menuCatSize +4 |
| 8653 | `menuMove(int dx, int dy)` |  | gmMapMove, menuCatSize, menuCols, uiGameAny, uiRowNav |
| 8687 | `menuTabStep(int d)` | Previous / next tab (P2; B3/B4 on the tab bar), stopping at the first and last tab like the joystick (the owner 2026-11-02). | menuCatSize |
| 8695 | `menuItemStep(int d)` | Previous / next mode of the tab in reading order, wrapping (P3; | menuCatSize, menuCols |
| 8703 | `menuBack()` | B1 / the red key: back to the tab bar (never closes the menu: a mode is left by picking one). |  |
| 8709 | `menuKeyAt(uint8_t row, uint8_t col)` | The lit cross on the note keys while the menu is open (code row 0 = physical bottom, code col 7 = physical left): the cross on the left (its centre = enter /... |  |
| 8719 | `menuKeyEvent(uint8_t row, uint8_t col, bool down)` |  | drawScreen, menuBack, menuKeyAt, menuMove, selectMenuItem |
| 8733 | `menuPotTick()` | P2 = tabs, P3 = modes of the tab: one step per ~1/12 turn (they are endless encoders, read as rawDelta). | drawScreen, menuItemStep, menuTabStep |

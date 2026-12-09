# src/main.cpp § MENU

src/main.cpp, lines 8993-9188, 9 functions.

Calls into: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (58), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (19), [src/menu_game.inc](./src_menu_game_inc.md) (4), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (2), [src/skin_indus.inc](./src_skin_indus_inc.md) (2), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/menu_styles.inc](./src_menu_styles_inc.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (6), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8993 | `dispatchMenuItem(MenuItem item)` |  | fmOpen, sdListDir, switchMode |
| 9065 | `selectMenuItem()` |  | dispatchMenuItem, gmDraw, gmMapMove, gmMenuPoll, indusMenuDraw, indusPlate, menuCatItem, menuCatSize +3 |
| 9090 | `menuMove(int dx, int dy)` |  | gmMapMove, menuCatSize, menuCols, uiGameAny, uiRowNav |
| 9124 | `menuTabStep(int d)` | Previous / next tab (P2; B3/B4 on the tab bar), stopping at the first and last tab like the joystick (the owner 2026-11-02). | menuCatSize |
| 9132 | `menuItemStep(int d)` | Previous / next mode of the tab in reading order, wrapping (P3; | menuCatSize, menuCols |
| 9140 | `menuBack()` | B1 / the red key: back to the tab bar (never closes the menu: a mode is left by picking one). |  |
| 9146 | `menuKeyAt(uint8_t row, uint8_t col)` | The lit cross on the note keys while the menu is open (code row 0 = physical bottom, code col 7 = physical left): the cross on the left (its centre = enter /... |  |
| 9156 | `menuKeyEvent(uint8_t row, uint8_t col, bool down)` |  | drawScreen, menuBack, menuKeyAt, menuMove, selectMenuItem |
| 9170 | `menuPotTick()` | P2 = tabs, P3 = modes of the tab: one step per ~1/12 turn (they are endless encoders, read as rawDelta). | drawScreen, menuItemStep, menuTabStep |

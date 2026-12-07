# src/menu_styles.inc

src/menu_styles.inc, lines 11-141, 5 functions.

> Two more navigations of the main menu (2026-12-05, the owner: "une manière de naviguer différente aussi"; picked: a vertical list, a carousel, the grid with 2 / 3 / 4 columns): g_set.ui == UI_LIST / UI_CAROUSEL, a theme's NAV=LISTE / CARROUSEL. The state is every menu's (menuCategory, menuOnTabBar, menuRow / menuCol); menuMove() gives the moves (the list: up / down, right enters, left goes back; the carousel: left / right turn it, wrapping, down enters, up goes back), menuCols() 1 / every mode on one row. Icons: the theme's sprites (mode_<label>, onglet_<name>), else menu_game.inc's glyphs and logos.

Calls into: [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (15), [include/grv_color.h](./include_grv_color_h.md) (15), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (11), [src/menu_game.inc](./src_menu_game_inc.md) (10), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1)

Called from: [src/main.cpp § MENU](./src_main_cpp_MENU.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 11 | `msItemCol(MenuItem it)` |  | menuItemAppMode, modeAccent |
| 20 | `msDrawList(unsigned long t)` | ---- the list: rows of 20 (icon, name, a count or an arrow), the chosen one filled with its colour | colBgRect, colRect, gmGlyph, gmLandCol, gmLandName, gmLogo, menuCatItem, menuCatSize +4 |
| 72 | `msCard(int cx, int cy, int w, int h, bool big, int idx, bool tab...)` | ---- the carousel: the chosen one big in the middle, its neighbours smaller on each side, turning | colBgRRect, colRect, gmGlyph, gmLandCol, gmLandShort, gmLogo, menuCatItem, msItemCol +2 |
| 91 | `msDrawCarousel(unsigned long t)` |  | abs, colBgDisc, colBgVGrad, colRect, gmLandCol, menuCatSize, menuTabName, msCard |
| 134 | `msDraw()` |  | colBgBegin, millis, msDrawCarousel, msDrawList |

# src/menu_game.inc

src/menu_game.inc, lines 28-650, 18 functions.

> The game interface of the main menu (2026-11-27, the owner: "une interface graphique organisée différemment, plus visuelle, avec des logos, des animations, et une méthode de navigation entre les menus comme un jeu vidéo"; picked in MODE_PARAM, g_set.ui == UI_GAME). Included at the end of main.cpp. A world map: each tab of the classic menu is a land (an island with its animated logo: the house = the recent modes, SYNTHE, SAMPLES, GENERATIF, SEQUENCES, ATELIER), joined to the house by paths; a little character walks to the land the joystick points at (gmMapMove(): the nearest land in that direction). The click (or B2, the cross's centre) enters the land: a village whose houses are its modes (an icon each), the character walking from door to door; the click

Calls into: [include/grv_color.h](./include_grv_color_h.md) (77), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (49), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (22), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (6), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/menu_games.inc](./src_menu_games_inc.md) (3)

Called from: [src/menu_games.inc](./src_menu_games_inc.md) (48), [src/menu_styles.inc](./src_menu_styles_inc.md) (10), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 28 | `gmLandPos(int c, int& x, int& y)` | Where each tab sits on a game's map (the navigation g_set.ui, the theme's tab count): the world map's islands (the factory 6 as before, else the recents in t... |  |
| 58 | `gmLandName(int c)` |  | menuTabName |
| 59 | `gmLandShort(int c)` |  | gmLandCol, menuTabName |
| 62 | `gmMapMove(int dx, int dy)` |  | gmLandPos |
| 88 | `gmLogo(int cat, int cx, int cy, unsigned long t)` | ---- the lands' logos (about 18 x 18 around cx, cy), in the current draw colour; |  |
| 140 | `gmGlyph(MenuItem it, int cx, int cy, unsigned long t)` | ---- the modes' icons (about 11 x 9 around cx, cy) | abs, min |
| 293 | `gmHero(int x, int y, bool walking, unsigned long t)` | The character, its feet at (x, y): a cap, a head, arms, legs walking or a breath when it stands. |  |
| 304 | `gmWalk(float tx, float ty, unsigned long now, bool snap)` | The character walks towards (tx, ty), at the screen's own rate (dt from the last frame). |  |
| 320 | `gmLandCol(int c)` | Each land's colour on the colour screen (include/grv_color.h; | menuItemAppMode, modeAccent |
| 326 | `gmDrawMap(unsigned long t)` |  | colFillUnset, colRect, gmHero, gmLandCol, gmLandName, gmLandPos, gmLandShort, gmLogo +1 |
| 378 | `gmDrawLand(unsigned long t)` |  | colRect, gmGlyph, gmHero, gmLandCol, gmLandName, gmLogo, menuCatItem, menuCatSize +3 |
| 437 | `gmHeroHw(int x, int y, bool walking, unsigned long t)` | The character, in colour (7 x 11, feet at x, y): a red cap, an orange coat, two frames of walking. | colBgPx, colBgSprite, thHero |
| 448 | `gmBgRoof(int ax, int ay, int x0, int x1, int by, uint8_t c)` | A filled triangle on the canvas (a roof), apex (ax, ay), base from (x0, by) to (x1, by). | colBgPx |
| 456 | `gmDrawMapHw(unsigned long t)` |  | colBgDisc, colBgDither, colBgPx, colBgRRect, colBgRect, colBgVGrad, colRect, gmHeroHw +8 |
| 529 | `gmDrawLandHw(unsigned long t)` |  | colBgDisc, colBgDither, colBgRRect, colBgRect, colBgVGrad, colRect, gmBgRoof, gmGlyph +12 |
| 593 | `gmIris(unsigned long t)` |  | colBgRect |
| 610 | `gmMenuPoll()` | A new view (the menu opened, a land entered or left): its time, for the iris, and the character put in place. | millis |
| 615 | `gmDraw()` |  | colBgBegin, gdDraw, gdTarget, gmDrawLand, gmDrawLandHw, gmDrawMap, gmDrawMapHw, gmIris +5 |

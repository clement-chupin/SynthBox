# src/menu_games.inc

src/menu_games.inc, lines 9-426, 28 functions.

> Four games after the world map (2026-12-05, the owner: "j'aime bien le mode jeu vidéo, j'aimerais pouvoir faire différents modes inspirés de celui-ci"; picked: DONJON, PLATEFORME, ESPACE, PLATEAU / METRO). Included by menu_game.inc, HWV2 only (the colour canvas). Same state as every menu (menuCategory = the tab, menuOnTabBar = on the map, menuRow / menuCol = the mode); only the drawing, the hero's place and the moves differ (gmLandPos() / gmMapMove() for the maps, menuMove()'s one row for the platforms, space and board). Every element looks for the theme's sprite first (theme_sprites.inc; the names: docs/themes/README.md), else draws its own.

Calls into: [include/grv_color.h](./include_grv_color_h.md) (156), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (108), [src/menu_game.inc](./src_menu_game_inc.md) (48), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (27), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (20), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/menu_game.inc](./src_menu_game_inc.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9 | `gdBanner(const char* txt, uint8_t bg)` | ---- shared pieces | colBgRect, colRect |
| 16 | `gdLabel(int cx, int base, const char* s, uint8_t fg, bool plate)` | a 4x6 label centred on cx, its baseline at base | colBgRRect, colRect |
| 23 | `gdTabTitle(char* b, size_t n)` |  | gmLandName, menuCatSize |
| 27 | `gdIcon(MenuItem it, int cx, int cy, uint8_t fg, unsigned long t)` | a mode's icon: the theme's sprite, else the glyph | colRect, gmGlyph, thModeIcon |
| 32 | `gdLogo(int tab, int cx, int cy, uint8_t fg, unsigned long t)` | a tab's logo | colRect, gmLogo, thTabIcon |
| 37 | `gdHash(uint32_t x)` |  |  |
| 38 | `gdStars(unsigned long t, int y0, int y1)` | a starfield, twinkling | colBgPx, gdHash |
| 48 | `gdEase(float cur, float target, unsigned long now, unsigned long...)` | an eased value towards its target (the cameras): the screen's own rate |  |
| 57 | `gdDungeonMap(unsigned long t)` | ==== DONJON: rooms on a grid, joined by corridors; | colBgDither, colBgPx, colBgRect, gdBanner, gdLabel, gdLogo, gdTabTitle, gmHeroHw +4 |
| 88 | `gdChest(int cx, int by, bool open, unsigned long t)` | a chest, its bottom centre at (cx, by) | colBgDither, colBgPx, colBgRect, thSprFeet |
| 101 | `gdDungeonRoom(unsigned long t)` |  | colBgDisc, colBgDither, colBgPx, colBgRRect, colBgRect, colRect, gdChest, gdIcon +8 |
| 141 | `gdSky(int y0, int y1)` | ==== PLATEFORME: the levels along a winding road; | colBgVGrad |
| 142 | `gdCloud(int x, int y)` |  | colBgDisc, colBgRect, thSprC |
| 146 | `gdPlatMap(unsigned long t)` |  | colBgDisc, colBgDither, colBgRRect, colBgRect, gdBanner, gdCloud, gdLabel, gdLogo +7 |
| 176 | `gdPipe(int x, int top, int ground, bool sel)` |  | colBgRect, thSprFeet |
| 184 | `gdPlatLevel(unsigned long t)` |  | colBgDisc, colBgPx, colBgRect, gdBanner, gdCloud, gdEase, gdIcon, gdLabel +8 |
| 220 | `gdShip(int x, int y, bool left, bool moving, unsigned long t)` | ==== ESPACE: the planets around the station; | colBgPx, colBgRect, thHero |
| 228 | `gdPlanet(int x, int y, int r, uint8_t c, bool ring)` |  | colBgDisc, colBgDither, colBgPx |
| 239 | `gdSpaceMap(unsigned long t)` |  | colBgDisc, colBgDither, colBgPx, colBgRRect, colBgRect, gdBanner, gdLabel, gdLogo +8 |
| 269 | `gdMoonPos(int i, int n, float rot, int& x, int& y, float& depth)` |  |  |
| 274 | `gdSpacePlanet(unsigned long t)` |  | colBgDisc, colBgDither, colBgRRect, colBgRect, colRect, gdBanner, gdEase, gdIcon +12 |
| 310 | `gdPawn(int x, int y, unsigned long t)` | ==== PLATEAU / METRO: the tabs as a board game's squares in a snake; | colBgDisc, colBgPx, colBgRect, thHero |
| 317 | `gdDie(int x, int y, int v, unsigned long t)` | a die showing v (1..6) | colBgRRect, colBgRect |
| 324 | `gdBoardMap(unsigned long t)` |  | abs, colBgDither, colBgRRect, colBgRect, colRect, gdBanner, gdDie, gdLabel +7 |
| 351 | `gdTrain(int x, int y, unsigned long t)` | the train, its centre on the line at (x, y) | colBgPx, colBgRRect, colBgRect, thSprC |
| 358 | `gdBoardLine(unsigned long t)` |  | colBgDisc, colBgRRect, colBgRect, gdBanner, gdEase, gdIcon, gdLabel, gdTrain +5 |
| 390 | `gdTarget(float& tx, float& ty)` | ---- the hero's place (gmDraw(): it walks there) and the drawing, by game | gdMoonPos, gmLandPos, menuCatSize, menuColW |
| 416 | `gdDraw(unsigned long t)` |  | colBgRect, gdBoardLine, gdBoardMap, gdDungeonMap, gdDungeonRoom, gdPlatLevel, gdPlatMap, gdSpaceMap +1 |

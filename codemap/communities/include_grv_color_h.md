# include/grv_color.h

include/grv_color.h, lines 48-112, 16 functions.

> HWV2's colour screen (the owner, 2026-11-29: "refonte couleur complète"). The modes still draw in 1 bit with u8g2 (every screen of the first board stays as it is); this layer gives each 8 x 8 tile of the 128 x 160 screen its two colours, a foreground (the pixels drawn) and a background (the rest), from a palette of 16. 16 x 20 tiles: 320 bytes, no colour frame buffer (a 128 x 160 RGB565 frame is 40 KB, and the PSRAM has ~60 KB left after boot: structure/RAM_BUDGET.md). How it is used: drawScreen() clears the tiles to "unset" (0) with the frame; a mode's drawing colours its own parts with colRect() (a grid cell, a selected item, a bar); what stays unset gets the mode's theme when the frame is sent (colTheme(), the display task): the header in the mode's colour, the rest white on black. Popups colour themselves last. On the first board (no GRVEP_HWV2) every

Called from: [src/menu_games.inc](./src_menu_games_inc.md) (156), [src/menu_game.inc](./src_menu_game_inc.md) (77), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (37), [src/skin_indus.inc](./src_skin_indus_inc.md) (28), [src/modes/dj.inc](./src_modes_dj_inc.md) (21), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (20), [src/modes/micro.inc](./src_modes_micro_inc.md) (17), [src/menu_styles.inc](./src_menu_styles_inc.md) (15), [src/project.inc](./src_project_inc.md) (14), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (12), [src/modes/duo.inc](./src_modes_duo_inc.md) (10), [src/modes/loop.inc](./src_modes_loop_inc.md) (10)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 48 | `grvRgb565(uint32_t rgb)` |  | colClear, colFillUnset, colRect |
| 58 | `colTile(int tx, int ty, uint8_t* fg, uint8_t* bg)` | The colours a tile is painted with (unset counts as white on black). | colBgBegin |
| 70 | `colBgPx(int x, int y, uint8_t c)` |  |  |
| 75 | `colBgGet(int x, int y)` | (no canvas of the screen's own: the theme's background, if any) | colBgDisc, colBgDither, colBgRRect, colBgRect, colBgSprite, colBgVGrad |
| 89 | `colPixel(int x, int y, bool on)` | The colour a pixel is shown in (the board's panel, the simulator's window, the runner's "screen ppm"). | colBgGet, colTile |
| 100 | `colClear()` |  |  |
| 101 | `colRect(int, int, int, int, uint8_t, uint8_t = GC_UNSET)` |  |  |
| 102 | `colFillUnset(int, int, uint8_t, uint8_t)` |  |  |
| 103 | `colBgBegin()` |  |  |
| 104 | `colBgPx(int, int, uint8_t)` |  |  |
| 105 | `colBgRect(int, int, int, int, uint8_t)` |  |  |
| 106 | `colBgDisc(int, int, int, uint8_t)` |  |  |
| 107 | `colBgRRect(int, int, int, int, int, uint8_t)` |  |  |
| 108 | `colBgDither(int, int, int, int, uint8_t, int)` |  |  |
| 109 | `colBgVGrad(int, int, int, int, uint8_t, uint8_t)` |  |  |
| 110 | `colBgSprite(int, int, const char* const*, int, const uint8_t*)` |  |  |

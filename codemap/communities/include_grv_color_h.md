# include/grv_color.h

include/grv_color.h, lines 47-116, 16 functions.

> HWV2's colour screen (the owner, 2026-11-29: "refonte couleur complète"). The modes still draw in 1 bit with u8g2 (every screen of the first board stays as it is); this layer gives each 4 x 1 strip of the 128 x 160 screen its two colours, a foreground (the pixels drawn) and a background (the rest), from a palette of 16. 32 x 160 strips: 5 KB of PSRAM (taken at the first frame), no colour frame buffer (a 128 x 160 RGB565 frame is 40 KB, and the PSRAM has ~55 KB left after boot: structure/RAM_BUDGET.md). Until 2026-12-08 the cells were the 8 x 8 tiles (320 bytes): a colRect() off the tiles' grid, or two elements in one tile, coloured whole tiles past its element (the owner: "les couleurs des textes ont tendances à baver, on dirait que la case de la couleur dépasse de celle de son texte"). A strip is exact in height (rows of text 6 or 7 px apart no longer take their neighbour's colour) a...

Calls into: [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (1)

Called from: [src/menu_games.inc](./src_menu_games_inc.md) (156), [src/menu_game.inc](./src_menu_game_inc.md) (77), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (31), [src/skin_indus.inc](./src_skin_indus_inc.md) (28), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (23), [src/project.inc](./src_project_inc.md) (22), [src/modes/dj.inc](./src_modes_dj_inc.md) (21), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (21), [src/modes/micro.inc](./src_modes_micro_inc.md) (17), [src/modes/grain.inc](./src_modes_grain_inc.md) (16), [src/menu_styles.inc](./src_menu_styles_inc.md) (15), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (12)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 47 | `colAttr(int x, int y)` | the theme's); nullptr until the first colClear() (no PSRAM at static init) |  |
| 56 | `grvRgb565(uint32_t rgb)` |  | colBgBegin, colClear, colFillUnset, colRect, colTileSum |
| 74 | `colBgPx(int x, int y, uint8_t c)` |  |  |
| 79 | `colBgGet(int x, int y)` | (no canvas of the screen's own: the theme's background, if any) | colBgDisc, colBgDither, colBgRRect, colBgRect, colBgSprite, colBgVGrad |
| 93 | `colPixel(int x, int y, bool on)` | The colour a pixel is shown in (the board's panel, the simulator's window, the runner's "screen ppm"). | colAttr, colBgGet |
| 104 | `colClear()` |  |  |
| 105 | `colRect(int, int, int, int, uint8_t, uint8_t = GC_UNSET)` |  |  |
| 106 | `colFillUnset(int, int, uint8_t, uint8_t)` |  |  |
| 107 | `colBgBegin()` |  |  |
| 108 | `colBgPx(int, int, uint8_t)` |  |  |
| 109 | `colBgRect(int, int, int, int, uint8_t)` |  |  |
| 110 | `colBgDisc(int, int, int, uint8_t)` |  |  |
| 111 | `colBgRRect(int, int, int, int, int, uint8_t)` |  |  |
| 112 | `colBgDither(int, int, int, int, uint8_t, int)` |  |  |
| 113 | `colBgVGrad(int, int, int, int, uint8_t, uint8_t)` |  |  |
| 114 | `colBgSprite(int, int, const char* const*, int, const uint8_t*)` |  |  |

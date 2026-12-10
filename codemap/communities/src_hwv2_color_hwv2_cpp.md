# src/hwv2/color_hwv2.cpp

src/hwv2/color_hwv2.cpp, lines 47-146, 11 functions.

> HWV2's colour layer (include/grv_color.h): the tiles' colours, shared by the board and the simulator.

Calls into: [include/grv_color.h](./include_grv_color_h.md) (12), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2)

Called from: [src/menu_games.inc](./src_menu_games_inc.md) (108), [src/menu_game.inc](./src_menu_game_inc.md) (49), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (25), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (23), [src/skin_indus.inc](./src_skin_indus_inc.md) (22), [src/project.inc](./src_project_inc.md) (21), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (19), [src/modes/micro.inc](./src_modes_micro_inc.md) (17), [src/menu_styles.inc](./src_menu_styles_inc.md) (15), [src/modes/grain.inc](./src_modes_grain_inc.md) (14), [src/modes/beat.inc](./src_modes_beat_inc.md) (11), [src/modes/dj.inc](./src_modes_dj_inc.md) (11)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 47 | `colClear()` |  | heap_caps_malloc |
| 59 | `colTileSum(int tx, int ty)` |  |  |
| 66 | `colBgBegin()` |  | heap_caps_malloc |
| 79 | `colBgRect(int x, int y, int w, int h, uint8_t c)` |  | colBgPx |
| 83 | `colBgDisc(int cx, int cy, int r, uint8_t c)` |  | colBgPx |
| 87 | `colBgRRect(int x, int y, int w, int h, int r, uint8_t c)` |  | colBgPx |
| 94 | `colBgDither(int x, int y, int w, int h, uint8_t c, int level)` |  | colBgPx |
| 99 | `colBgVGrad(int x, int y, int w, int h, uint8_t top, uint8_t bot)` |  | colBgPx |
| 110 | `colBgSprite(int x, int y, const char* const* rows, int n, const uint8...)` |  | colBgPx |
| 116 | `colRect(int x, int y, int w, int h, uint8_t fg, uint8_t bg)` |  |  |
| 133 | `colFillUnset(int y0, int y1, uint8_t fg, uint8_t bg)` | rows y0..y1, exact |  |

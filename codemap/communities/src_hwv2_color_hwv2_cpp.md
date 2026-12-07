# src/hwv2/color_hwv2.cpp

src/hwv2/color_hwv2.cpp, lines 47-125, 10 functions.

> HWV2's colour layer (include/grv_color.h): the tiles' colours, shared by the board and the simulator.

Calls into: [include/grv_color.h](./include_grv_color_h.md) (12), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/menu_games.inc](./src_menu_games_inc.md) (108), [src/menu_game.inc](./src_menu_game_inc.md) (49), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (31), [src/skin_indus.inc](./src_skin_indus_inc.md) (22), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (18), [src/modes/micro.inc](./src_modes_micro_inc.md) (17), [src/menu_styles.inc](./src_menu_styles_inc.md) (15), [src/project.inc](./src_project_inc.md) (13), [src/modes/dj.inc](./src_modes_dj_inc.md) (11), [src/modes/loop.inc](./src_modes_loop_inc.md) (10), [src/modes/input.inc](./src_modes_input_inc.md) (7), [src/modes/machine.inc](./src_modes_machine_inc.md) (7)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 47 | `colClear()` |  |  |
| 49 | `colBgBegin()` |  | heap_caps_malloc |
| 62 | `colBgRect(int x, int y, int w, int h, uint8_t c)` |  | colBgPx |
| 66 | `colBgDisc(int cx, int cy, int r, uint8_t c)` |  | colBgPx |
| 70 | `colBgRRect(int x, int y, int w, int h, int r, uint8_t c)` |  | colBgPx |
| 77 | `colBgDither(int x, int y, int w, int h, uint8_t c, int level)` |  | colBgPx |
| 82 | `colBgVGrad(int x, int y, int w, int h, uint8_t top, uint8_t bot)` |  | colBgPx |
| 93 | `colBgSprite(int x, int y, const char* const* rows, int n, const uint8...)` |  | colBgPx |
| 99 | `colRect(int x, int y, int w, int h, uint8_t fg, uint8_t bg)` |  |  |
| 113 | `colFillUnset(int y0, int y1, uint8_t fg, uint8_t bg)` |  |  |

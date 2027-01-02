# src/hwv2/color_hwv2.cpp

src/hwv2/color_hwv2.cpp, lines 50-150, 11 functions.

> HWV2's colour layer (include/grv_color.h): the tiles' colours, shared by the board and the simulator.

Calls into: [include/grv_color.h](./include_grv_color_h.md) (12), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2)

Called from: [src/menu_games.inc](./src_menu_games_inc.md) (108), [src/menu_game.inc](./src_menu_game_inc.md) (49), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (25), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (22), [src/skin_indus.inc](./src_skin_indus_inc.md) (22), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (21), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (18), [src/modes/micro.inc](./src_modes_micro_inc.md) (17), [src/menu_styles.inc](./src_menu_styles_inc.md) (15), [src/modes/grain.inc](./src_modes_grain_inc.md) (14), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (13), [src/modes/onde.inc](./src_modes_onde_inc.md) (12)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 50 | `colClear()` |  | heap_caps_malloc |
| 63 | `colTileSum(int tx, int ty)` |  |  |
| 70 | `colBgBegin()` |  | heap_caps_malloc |
| 83 | `colBgRect(int x, int y, int w, int h, uint8_t c)` |  | colBgPx |
| 87 | `colBgDisc(int cx, int cy, int r, uint8_t c)` |  | colBgPx |
| 91 | `colBgRRect(int x, int y, int w, int h, int r, uint8_t c)` |  | colBgPx |
| 98 | `colBgDither(int x, int y, int w, int h, uint8_t c, int level)` |  | colBgPx |
| 103 | `colBgVGrad(int x, int y, int w, int h, uint8_t top, uint8_t bot)` |  | colBgPx |
| 114 | `colBgSprite(int x, int y, const char* const* rows, int n, const uint8...)` |  | colBgPx |
| 120 | `colRect(int x, int y, int w, int h, uint8_t fg, uint8_t bg)` |  |  |
| 137 | `colFillUnset(int y0, int y1, uint8_t fg, uint8_t bg)` | rows y0..y1, exact |  |

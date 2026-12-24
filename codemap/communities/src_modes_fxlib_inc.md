# src/modes/fxlib.inc

src/modes/fxlib.inc, lines 13-136, 18 functions.

Calls into: [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (7), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (3), [include/grv_color.h](./include_grv_color_h.md) (3), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (2), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (2), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [ritual/core/rack.c](./ritual_core_rack_c.md) (2), [src/main.cpp § GLOBALS](./src_main_cpp_GLOBALS.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/Leds.cpp](./src_Leds_cpp.md) (1), [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (1), [simulator/sim_leds.cpp](./simulator_sim_leds_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (5), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `flSet(int cell, int fx)` | the library's fx into a cell (the cell's FX off first, its new module at its factory values) | fxCellSetLib, grvSettingsChanged, overlayFxToggle |
| 20 | `flStep(int d)` | the cell's FX: the library's next / previous | flSet, fxLibOf |
| 26 | `flCellStep(int d)` |  |  |
| 29 | `flCellMoveX(int d)` | JX: a column, in reading order (2026-12-23, the owner: "on reste coincé sur la même ligne": +-4 wrapped within the row): past the row's end the next row's fi... |  |
| 36 | `flEnter(uint8_t prev)` |  |  |
| 37 | `flB1()` |  | flSet, grvSettingsChanged, msgShow |
| 44 | `flB2()` |  |  |
| 45 | `flB3()` |  | overlayFxToggle |
| 46 | `flButton(uint8_t btn, bool pressed)` | the old buttons (HWV1's B1 B2 B4) | flB1, flB2, flB3 |
| 50 | `flModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | flB1, flB2, flB3 |
| 55 | `flKey(uint8_t row, uint8_t col, bool pressed)` |  |  |
| 60 | `flEnc(int ea, int eb)` |  | flCellStep, flStep |
| 61 | `flPots()` |  |  |
| 62 | `flTick()` |  | flCellMoveX, flStep, joyStepY, millis |
| 71 | `flLabels()` |  |  |
| 78 | `flLeds()` |  | crdToIdx, fxLibOf |
| 89 | `flDraw(char* buf, size_t bufN)` |  | colRect, fxLibOf, rack_mparam_count, rack_mparam_label |
| 127 | `simtFxLib(int k)` | The runner's metrics: 0 the cell picked, 1 its FX (the library's index), 2 the library's size, 3 USINE asked | fxLibOf |

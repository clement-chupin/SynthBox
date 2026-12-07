# simulator/sim_hwv2.cpp

simulator/sim_hwv2.cpp, lines 12-35, 7 functions.

> sim_hwv2.cpp — the simulator built as HWV2 (phase 1b of structure/HWV2_PLAN.md): replaces sim_keyboard.cpp. The mapping itself (the page, the virtual grid, the encoders, the knobs) is the board's own, src/hwv2/hwv2_map.cpp; this file is the board's scan task's stand-in: the window (sim_window_hwv2.cpp) and the test runner (sim_test.cpp's hw* verbs) call hwv2In*() as the scan task would.

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [simulator/sim_window.cpp](./simulator_sim_window_cpp.md) (11), [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 12 | `setupKeyboard()` |  | hwv2InBattery, hwv2InKnob |
| 18 | `pollKeyboard()` |  |  |
| 19 | `recoverKeyboard()` |  |  |
| 20 | `readTcaGpios()` |  |  |
| 21 | `kbdGetStats(uint32_t& n, uint32_t& maxMs)` |  |  |
| 24 | `simKeyPress(uint8_t row, uint8_t col, bool pressed)` | A key of the virtual grid, as the first board's simulator gives it (sim_state.h) | hwv2SetKey |
| 29 | `audio_out_peak()` |  | abs |

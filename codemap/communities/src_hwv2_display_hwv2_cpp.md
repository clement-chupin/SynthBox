# src/hwv2/display_hwv2.cpp

src/hwv2/display_hwv2.cpp, lines 26-197, 12 functions.

> HWV2's screen: a GMT177-10, 1.77" 128 x 160 TFT (ST7735S family) on SPI2 with DMA at 15 MHz (CS tied low, no reset line on rev A). The panel's setup and its tile sending are ported from the friend's framework/boards/hwv2/display_panel.cpp (2026-11-23). Phase 1 (structure/HWV2_PLAN.md): GrvEP's modes draw in 1 bit with u8g2, as on the OLED; this file paints that frame in two colours per band (the modes' 128 x 128 in white, the status strip below it in the strip's colour) and sends only the 8 x 8 tiles that changed since the last frame. A full frame is 41 KB, ~22 ms at 15 MHz (the OLED: ~47 ms); the display task sleeps through the DMA.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (12), [include/grv_color.h](./include_grv_color_h.md) (4), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (2)

Called from: [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/oled.cpp](./src_oled_cpp.md) (2), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 26 | `psCalloc(size_t n)` |  |  |
| 27 | `bgSum(int tx, int ty)` |  |  |
| 39 | `send(const void* data, size_t bytes)` |  |  |
| 46 | `command(uint8_t c, const uint8_t* data = nullptr, size_t bytes = 0)` |  | digitalWrite, send |
| 53 | `window(int tx, int ty, int count)` |  | command |
| 62 | `sendTiles(const uint8_t* frame, int tx, int ty, int count)` |  | colAttr, colPixel, grvRgb565, send, window |
| 92 | `displayCb(u8x8_t* u8x8, uint8_t msg, uint8_t, void*)` |  |  |
| 107 | `GrvDisplayHwv2::GrvDisplayHwv2() : U8G2()` |  |  |
| 114 | `panelSetup(bool reset)` | The controller's setup (the friend's 096222f, 2026-11-25). | command, delay, sendTiles |
| 132 | `hwv2DisplaySetupAgain()` | At a start from the power switch the panel ignores its first setup (a white screen; | panelSetup |
| 134 | `hwv2DisplayInit()` |  | delay, digitalWrite, panelSetup, pinMode, psCalloc |
| 170 | `hwv2DisplaySend(const uint8_t* frame)` |  | bgSum, colTileSum, sendTiles |

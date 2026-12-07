# src/modes/noise.inc

src/modes/noise.inc, lines 36-288, 24 functions.

> MODE_NOISE — a coloured noise to test the screen (2026-12-03, the owner: "un mode qui affiche un noise coloré réglable en taille, en couleur, en forme, en vitesse d'évolution afin de tester les capacités de l'écran"). The 128 x 128 above the strip painted on the colour canvas (include/grv_color.h: the 16 colours of the palette, pixel by pixel; the gradients dithered between them), u8g2 drawing only the info line. K1 the grain (1..16 px), K2 the palette, K3 the shape, K4 the speed; the keys: rows 1-2 the 8 shapes, rows 3-4 the 8 palettes. B1 the info line (with the frames a second the panel receives and the share of its tiles sent: what the SPI keeps up with), B2 a new draw, B3 freeze. Nothing here makes a sound. On the first board (1-bit OLED): a pixel lit where the colour's index is odd.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [include/grv_color.h](./include_grv_color_h.md) (8), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (5), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp](./src_main_cpp.md) (1), [src/Leds.cpp](./src_Leds_cpp.md) (1), [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (1), [simulator/sim_leds.cpp](./simulator_sim_leds_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (7), [src/hw_test.cpp](./src_hw_test_cpp.md) (6), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 36 | `noRand()` |  |  |
| 37 | `noCellsW()` |  |  |
| 38 | `noCellsH()` |  |  |
| 39 | `noRandCol()` |  | noRand |
| 40 | `noFillCells()` |  | noRandCol |
| 41 | `noFillLat(int8_t* l)` |  | noRand |
| 42 | `noRedraw()` |  | noFillCells, noFillLat |
| 44 | `noLabels()` |  |  |
| 45 | `noEnter(uint8_t prev)` |  | millis, noRedraw, smpBigAlloc |
| 52 | `noButton(uint8_t btn, bool pressed)` |  |  |
| 53 | `noModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (hwv2ModeBtn()) | noRedraw |
| 60 | `noKey(uint8_t row, uint8_t col, bool pressed)` |  | msgShow, noFillCells |
| 66 | `noFmt(int i, char* out, size_t n, float* norm)` |  | potEnum |
| 74 | `noPotLive(int i, char* out, size_t n, float* norm)` |  | noFmt |
| 75 | `noPots()` |  | grvClamp, noFillCells, potAcc |
| 92 | `noTick()` |  |  |
| 96 | `noAvgRgb(int x0, int y0, int w, int h)` | The keys and the knobs show the screen (the owner: "la couleur des potards et des touches synchro avec le noise de l'écran"): each key the average colour of ... | colBgGet, max |
| 114 | `noLedsCompute()` | (computed by noDraw() once the canvas is painted: the LEDs' task read it while the frame was cleared and repainted, the keys blinked even frozen, 2026-12-03) | noAvgRgb |
| 125 | `noLeds()` |  | crdToIdx |
| 146 | `noGrad(int v, int x, int y)` | a value 0..255 through the palette, dithered (4 x 4 Bayer) between its neighbouring colours | min |
| 154 | `noSin(int a)` | a in 1/256 of a turn, -127..127 |  |
| 160 | `noPx(int x, int y, uint8_t c)` |  | colBgPx |
| 168 | `noDraw(char* buf, size_t bufN)` |  | abs, colBgBegin, colBgRect, colRect, millis, noCellsH, noCellsW, noFillLat +6 |
| 272 | `simtNoise(int k)` | the runner's noise* metrics |  |

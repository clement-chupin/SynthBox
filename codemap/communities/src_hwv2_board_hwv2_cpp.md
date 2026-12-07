# src/hwv2/board_hwv2.cpp

src/hwv2/board_hwv2.cpp, lines 56-270, 18 functions.

> HWV2 (the friend's GRV-mini) under GrvEP: the keyboard.h API (src/keyboard.cpp's, for the TCA8418 of the first board) and the board's other inputs, phase 1 of structure/HWV2_PLAN.md (include/board_hwv2.h says what stands in for what). One scan task on core 0 (priority 8, as keyboard.cpp's): every 5 ms the key scanner on I2C (a CH32V006 at 0x42: the 20 keys, the two encoders and their pushes, an 8-byte frame with a check byte), every 10 ms the analog mux (the 8 pots, the joystick, PLAY / B1-B3, the joystick's push), every 100 ms the power switch + battery (channel 7). The reading of the scanner, the mux and the I2C bus recovery are ported from the friend's framework/boards/hwv2/input_esp32.cpp (2026-11-23). What they map to (the page, the virtual 5 x 8 grid, the encoders' detents) is src/hwv2/hwv2_map.cpp's, shared with the simulator: this file only reads the hardware and feeds it (hwv...

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (40), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (10), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (2)

Called from: [src/modes/input.inc](./src_modes_input_inc.md) (7), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 56 | `scannerRead(uint8_t* f)` |  |  |
| 63 | `scanScanner()` |  | hwv2InEncDetents, hwv2InScannerBit, scannerRead |
| 96 | `muxRead(uint8_t ch, int reads)` |  | analogRead, delayMicroseconds, digitalWrite |
| 109 | `knobNorm(float raw)` |  |  |
| 118 | `scanAnalog()` | A read of the ADC costs ~50 us (adc_oneshot_read() waits for it): this scan made 60 every 10 ms, a third of core 0 (measured 2026-12-07 with the bridge's "cp... | hwv2InButton, hwv2InJoy, hwv2InJoyPush, hwv2InKnob, knobNorm, muxRead |
| 149 | `scanSensors()` |  | delayMicroseconds, digitalWrite, hwv2InBattery, muxRead |
| 163 | `applyInjected()` | ---- injected keys (the USB test bridge, src/hw_test.cpp): applied on this task, as real ones ---- | hwv2SetKey |
| 172 | `scanTask(void*)` |  | micros, pollKeyboard, scanAnalog, scanSensors, vTaskDelayUntil, xTaskGetTickCount |
| 188 | `i2cRecover()` | A reset restarts the ESP32 alone: the scanner and the codec stay powered, and one caught in the middle of a byte holds SDA low. | delayMicroseconds, digitalRead, digitalWrite, pinMode |
| 215 | `setupKeyboard()` | ---- keyboard.h ---- | analogReadResolution, begin, delayMicroseconds, hwv2InKnob, i2cRecover, knobNorm, muxRead, pinMode +1 |
| 239 | `pollKeyboard()` |  | applyInjected, millis, scanScanner |
| 248 | `recoverKeyboard()` |  |  |
| 249 | `readTcaGpios()` |  |  |
| 251 | `kbdGetStats(uint32_t& n, uint32_t& maxMs)` |  |  |
| 253 | `kbdInject(uint8_t row, uint8_t col, bool down)` |  |  |
| 262 | `hwv2ScanCost(uint32_t* keys, uint32_t* analog, uint32_t* sens)` | The scan task's cost since the last call: us a pass of 5 ms for the scanner, the mux, the sensors |  |
| 267 | `hwv2MuxRaw(int ch)` |  |  |
| 268 | `hwv2ScannerRaw()` | the scanner's inputs as last read (bit row * 4 + col, 20 / 21 the encoders' pushes) |  |

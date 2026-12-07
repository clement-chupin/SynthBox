# src/keyboard.cpp

src/keyboard.cpp, lines 44-325, 16 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (18), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (4)

Called from: [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 44 | `tcaReadReg(uint8_t reg)` |  | write |
| 57 | `tcaWriteReg(uint8_t reg, uint8_t val)` |  | write |
| 65 | `enqueueEvent(uint8_t row, uint8_t col, bool pressed)` |  |  |
| 74 | `applyTcaConfig()` |  | tcaWriteReg |
| 84 | `releaseAllKeys()` |  | enqueueEvent |
| 97 | `recoverI2CBus()` | I2C bus recovery: bit-bang 9 SCL pulses to release a slave holding SDA low, then send a STOP, reinit Wire1, and reinit the TCA8418. | applyTcaConfig, begin, delayMicroseconds, digitalRead, digitalWrite, pinMode, releaseAllKeys, tcaWriteReg +1 |
| 134 | `kbdPollTask(void* arg)` |  | pollKeyboard, vTaskDelayUntil, xTaskGetTickCount |
| 145 | `setupKeyboard()` |  | applyTcaConfig, begin, delay, tcaReadReg, tcaWriteReg |
| 186 | `readTcaGpios()` |  | tcaReadReg |
| 193 | `getNextKeyEvent(uint8_t &row, uint8_t &col, bool &pressed)` |  |  |
| 203 | `recoverKeyboard()` |  | recoverI2CBus |
| 212 | `kbdInject(uint8_t row, uint8_t col, bool down)` | The hardware test bridge (src/hw_test.cpp): a key press / release injected from loop(), applied here on the keyboard task as a real one (keyState, the loop()... |  |
| 220 | `applyInjected(uint32_t now)` |  | enqueueEvent |
| 234 | `pollKeyboard()` |  | applyInjected, applyTcaConfig, enqueueEvent, millis, recoverI2CBus, tcaReadReg, tcaWriteReg |
| 315 | `kbdGetStats(uint32_t& pollCount, uint32_t& maxIntervalMs)` | Returns accumulated poll stats since the last call, then resets them. |  |
| 323 | `setNoteKeyCallback(NoteKeyCallback cb)` |  |  |

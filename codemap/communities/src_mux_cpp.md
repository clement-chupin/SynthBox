# src/mux.cpp

src/mux.cpp, lines 3-37, 3 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (15)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3 | `Multiplexer::Multiplexer(uint8_t PIN_s0, uint8_t PIN_s1, uint8_t PIN_s2, uint8_t P...)` |  | pinMode |
| 19 | `Multiplexer::getValue(uint8_t addr)` |  | analogRead, digitalWrite |
| 28 | `Multiplexer::dRead(uint8_t addr)` |  | digitalRead, digitalWrite |

# src/modes/lanim.inc

src/modes/lanim.inc, lines 7-132, 5 functions.

> MODE_LANIM: LED animations (flash, rainbow, chase, noise, organic), pot-controlled. A mode of src/modes/ (proposition 05), included at the end of main.cpp (mode_table.inc has its hooks).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (9), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 7 | `lanimLabels()` |  |  |
| 16 | `lanimButton(uint8_t btn, bool pressed)` |  |  |
| 22 | `lanimDraw(char* buf, size_t bufN)` |  | drawBtnRow, potGridPos |
| 53 | `lanimLeds()` |  | max, millis, random |
| 128 | `lanimKey(uint8_t row, uint8_t col, bool pressed)` |  |  |

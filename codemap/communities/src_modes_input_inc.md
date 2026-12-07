# src/modes/input.inc

src/modes/input.inc, lines 8-140, 11 functions.

> MODE_INPUT — every control's name and state, live (2026-11-30, the owner: "un mode qui me permette de debug les input, savoir le nom de tous les contrôles"). HWV2: the 4 x 4, F1-F4, PLAY / B1-B3, the encoders and their pushes, the joystick and its push, the 8 knobs, and the mux's raw readings of the buttons; the last control that changed is named in the header and on the serial port ("[IN] ..."). Nothing here makes a sound: the keys do nothing, R1-R3 are only shown (hwv2PotsToAccum()), the click is only shown. PLAY held = the menu, as everywhere. F1-F4 still act as B1-B4 (play...). On the first board: its grid and pots only.

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (30), [src/hwv2/board_hwv2.cpp](./src_hwv2_board_hwv2_cpp.md) (7), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8 | `inEvent(const char* fmt, ...)` |  |  |
| 15 | `inLabels()` |  |  |
| 16 | `inEnter(uint8_t prev)` |  |  |
| 17 | `inButton(uint8_t btn, bool pressed)` |  |  |
| 18 | `inKey(uint8_t row, uint8_t col, bool pressed)` |  |  |
| 19 | `inPots()` |  |  |
| 20 | `inLeds()` |  |  |
| 27 | `inTick()` | what changed since the last pass: named in the header and on the serial port | abs, hwv2ButtonHeld, hwv2EncPushHeld, hwv2EncTotal, hwv2FnHeld, hwv2JoyPushHeld, hwv2JoyRaw, hwv2KnobPos +3 |
| 65 | `inDraw(char* buf, size_t bufN)` |  | colRect, hwv2ButtonHeld, hwv2EncPushHeld, hwv2EncTotal, hwv2FnHeld, hwv2JoyPushHeld, hwv2JoyRaw, hwv2KnobPos +2 |
| 121 | `inTick()` |  | inEvent |
| 128 | `inDraw(char* buf, size_t bufN)` |  |  |

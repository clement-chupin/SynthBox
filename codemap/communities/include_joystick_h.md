# include/joystick.h

include/joystick.h, lines 13-142, 10 functions.

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (12), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (7)

Called from: [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `oled_prepare()` |  |  |
| 28 | `setupJoystick()` |  |  |
| 29 | `joystickCalibration()` |  | delay, hwv2JoyRaw |
| 41 | `hwv2JoyScaled(int raw, int cal)` |  |  |
| 45 | `getJoyX()` |  | hwv2JoyRaw, hwv2JoyScaled |
| 46 | `getJoyY()` |  | hwv2JoyRaw, hwv2JoyScaled |
| 48 | `setupJoystick()` |  | pinMode |
| 57 | `joystickCalibration()` |  | analogRead, oled_prepare |
| 97 | `getJoyX()` |  | analogRead |
| 119 | `getJoyY()` |  | analogRead |

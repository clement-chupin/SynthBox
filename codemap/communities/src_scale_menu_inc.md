# src/scale_menu.inc

src/scale_menu.inc, lines 14-98, 12 functions.

Calls into: [src/NoteMap.cpp](./src_NoteMap_cpp.md) (5), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (4), [include/grv_color.h](./include_grv_color_h.md) (4), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (3), [src/main.cpp](./src_main_cpp.md) (2), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (1), [src/main.cpp § GLOBALS](./src_main_cpp_GLOBALS.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (9), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (5), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 14 | `scaleNoteMode(AppMode m)` | The modes whose keys play notes through NoteMap (FM1 / FM2 but not a kit: its keys are sounds) | fm1IsKit |
| 21 | `smIsOpen()` |  |  |
| 22 | `smOpen()` |  |  |
| 23 | `smClose()` |  |  |
| 25 | `scaleApplySettings()` | The settings -> NoteMap (boot, and each change) | setRoot, setScale |
| 29 | `smChange(int d)` |  | grvSettingsChanged, scaleApplySettings |
| 36 | `smEnc(int ea, int eb)` |  | grvClamp, smChange |
| 40 | `smPushB()` |  | smChange |
| 41 | `smTick()` | loop(): the joystick, Y the line, X the value (repeated while held, as joyStepY()) | grvClamp, joyStepY, millis, smChange |
| 51 | `smDraw()` | drawScreen(), over the mode | colRect, noteNameOf, scaleInterval, scaleLongName, scaleSizeOf |
| 87 | `simtScale(int what)` | Tests (the simulator's runner, the board's bridge): 0 the scale, 1 the tonic, 2 the panel open, 3 its line |  |
| 89 | `simtPadNote(int r, int c)` | The note HWV2's key (row, col of the 4 x 4, from its top-left) plays in the current layout (-1: no board of 20 keys) | getMidiNote, hwv2Layout, hwv2PadToGrid, hwv2Page |

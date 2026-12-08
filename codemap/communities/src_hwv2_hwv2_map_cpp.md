# src/hwv2/hwv2_map.cpp

src/hwv2/hwv2_map.cpp, lines 23-212, 41 functions.

> HWV2 under GrvEP, the part shared by the board and the simulator (phase 1b of structure/HWV2_PLAN.md): how the board's inputs map onto GrvEP's virtual 5 x 8 key grid, 4 buttons and 7 pots (include/board_hwv2.h has the table). The board's scan task (src/hwv2/board_hwv2.cpp) and the simulator's window / test runner (simulator/sim_hwv2.cpp) both feed it through hwv2In*(); main.cpp reads it through keyboard.h's queue and board_hwv2.h's getters. Nothing here touches the hardware.

Calls into: [src/NoteMap.cpp](./src_NoteMap_cpp.md) (1)

Called from: [src/modes/input.inc](./src_modes_input_inc.md) (30), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (26), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (25), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (21), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (18), [src/hw_test.cpp](./src_hw_test_cpp.md) (14), [simulator/sim_capi.cpp](./simulator_sim_capi_cpp.md) (13), [include/joystick.h](./include_joystick_h.md) (12), [src/hwv2/board_hwv2.cpp](./src_hwv2_board_hwv2_cpp.md) (10), [simulator/sim_hwv2.cpp](./simulator_sim_hwv2_cpp.md) (4), [src/scale_menu.inc](./src_scale_menu_inc.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 23 | `enqueue(uint8_t r, uint8_t c, bool down)` |  |  |
| 51 | `hwv2SetKey(uint8_t r, uint8_t c, bool down)` |  | enqueue |
| 59 | `hwv2InPad(int row, int col, bool down)` | ---- inputs ---- | hwv2PadToGrid, hwv2SetKey |
| 85 | `hwv2NotesStride()` | The layouts (board_hwv2.h). | scaleSizeOf |
| 86 | `notesIdx(int r, int c)` |  | hwv2NotesStride |
| 87 | `hwv2PadToGrid(int pg, int lay, int r, int c, int* vr, int* vc)` |  | notesIdx |
| 98 | `hwv2GridToPad(int vr, int vc, int* r, int* c)` |  | hwv2NotesStride |
| 120 | `hwv2PageOf(int vr, int vc)` |  |  |
| 125 | `hwv2Layout()` |  |  |
| 126 | `hwv2SetLayout(int lay)` |  |  |
| 135 | `hwv2InFn(int f, bool down)` | The function row F1..F4 = the first board's B1..B4 (the owner, 2026-11-29: "ce que tu appelles F1-4 se comporte comme B1-4"; | hwv2SetKey |
| 141 | `hwv2InScannerBit(int bit, bool down)` |  | hwv2InFn, hwv2InPad |
| 148 | `hwv2InButton(int b, bool down)` |  |  |
| 154 | `hwv2InEncDetents(int e, int n)` |  |  |
| 155 | `hwv2InEncPush(int e, bool down)` |  |  |
| 157 | `hwv2InKnob(int k, float pos)` |  |  |
| 158 | `hwv2TestKnob(int k, float pos)` | (src/hw_test.cpp's "knob"; pos < 0: given back to the pot) |  |
| 163 | `hwv2InJoy(int x, int y)` |  |  |
| 164 | `hwv2InJoyPush(bool down)` |  |  |
| 165 | `hwv2InBattery(uint16_t raw, uint16_t mv)` |  |  |
| 167 | `hwv2InReleaseAll()` |  | hwv2InButton, hwv2InFn, hwv2InPad |
| 175 | `getNextKeyEvent(uint8_t& row, uint8_t& col, bool& pressed)` | ---- keyboard.h (the queue's consumer side) ---- |  |
| 181 | `setNoteKeyCallback(NoteKeyCallback cb)` |  |  |
| 184 | `hwv2Page()` | ---- board_hwv2.h ---- |  |
| 185 | `hwv2SetPage(int p)` |  |  |
| 186 | `hwv2FnHeld(int f)` |  |  |
| 187 | `hwv2ButtonHeld(int b)` |  |  |
| 188 | `hwv2QuickTake()` |  |  |
| 189 | `hwv2EncPushHeld(int e)` |  |  |
| 190 | `hwv2JoyPushHeld()` |  |  |
| 191 | `hwv2EncTotal(int e)` |  |  |
| 192 | `hwv2PadHeld(int r, int c)` |  |  |
| 193 | `hwv2KnobPos(int k)` |  |  |
| 194 | `hwv2EncTake(int e)` |  |  |
| 198 | `hwv2ClickHeld()` | (encoder A's push: the menu, main.cpp) |  |
| 199 | `hwv2MuxRaw(int)` |  |  |
| 201 | `hwv2JoyRaw(int axis)` | As the board's scan gives it once inverted (rev A's axes read reversed): the first board's simulated ADC (hal/Arduino.h's analogRead). |  |
| 206 | `hwv2ClickHeld()` |  |  |
| 207 | `hwv2JoyRaw(int axis)` |  |  |
| 209 | `hwv2BattRaw()` |  |  |
| 210 | `hwv2BattMv()` |  |  |

# src/hwv2/leds_hwv2.cpp

src/hwv2/leds_hwv2.cpp, lines 19-69, 3 functions.

> HWV2's LEDs (the board and the simulator): which LED of the chain is under which key of the virtual grid, and the LEDs the first board did not have (the function row, the pots', the VU meter). Moved from src/Leds.cpp for phase 1b (structure/HWV2_PLAN.md).

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (2), [src/audio_out_esp32.cpp](./src_audio_out_esp32_cpp.md) (2), [simulator/sim_hwv2.cpp](./simulator_sim_hwv2_cpp.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (32), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1), [src/modes/duo.inc](./src_modes_duo_inc.md) (1), [src/modes/life.inc](./src_modes_life_inc.md) (1), [src/modes/loop.inc](./src_modes_loop_inc.md) (1), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (1), [src/modes/machine.inc](./src_modes_machine_inc.md) (1), [src/modes/metal.inc](./src_modes_metal_inc.md) (1), [src/modes/micro.inc](./src_modes_micro_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 19 | `crdToIdx(int x, int y)` | x = (4 - row) * 8 + (7 - col) of the virtual grid (row 4 = the old function buttons, rows 3..0 the note rows from the top). | audio_out_peak, hwv2GridToPad |
| 31 | `seen(uint8_t r, uint8_t g, uint8_t b)` | A colour as it is SEEN (the strip's BGR order shows code (r, g, b) as (g, b, r): see setup_leds()). |  |
| 34 | `hwv2LedsBoard(const float* kv, uint8_t caught)` | The function row shows the page (F1 page A, F2 page B), the pots their values (K1-K4 amber, the volume white, R1-R3 off while free), the VU meter the output ... | audio_out_peak, hwv2FnHeld, millis, seen |

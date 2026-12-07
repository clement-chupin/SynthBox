# simulator/sim_leds.cpp

simulator/sim_leds.cpp, lines 24-66, 4 functions.

> sim_leds.cpp — replaces Leds.cpp in simulator build LED colors are stored in g_simLeds[]; SDL reads them via g_ledsDirty flag.

Called from: [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (31), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1), [src/modes/duo.inc](./src_modes_duo_inc.md) (1), [src/modes/life.inc](./src_modes_life_inc.md) (1), [src/modes/loop.inc](./src_modes_loop_inc.md) (1), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (1), [src/modes/machine.inc](./src_modes_machine_inc.md) (1), [src/modes/metal.inc](./src_modes_metal_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 24 | `simLedsShow(const CRGB* leds, int count)` | Called by FastLED.show() |  |
| 30 | `setup_leds()` |  |  |
| 37 | `test_leds()` |  |  |
| 42 | `crdToIdx(int x, int y)` |  |  |

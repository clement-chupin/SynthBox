# src/main.cpp § GLOBALS

src/main.cpp, lines 108-183, 1 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/hw_test.cpp](./src_hw_test_cpp.md) (1)

Called from: [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (2), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (2), [src/arp_menu.inc](./src_arp_menu_inc.md) (1), [src/beat_menu.inc](./src_beat_menu_inc.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/scale_menu.inc](./src_scale_menu_inc.md) (1), [src/modes/fxlib.inc](./src_modes_fxlib_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 108 | `joyStepY(uint32_t& next)` | The joystick's Y as a list's steps, as encoder B turned (2026-12-05, the owner: "une redondance pour la navigation entre l'encodeur B et le joystick"): -1 up... | hwTestPoll, millis |

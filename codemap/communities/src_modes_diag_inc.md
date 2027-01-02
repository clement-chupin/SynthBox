# src/modes/diag.inc

src/modes/diag.inc, lines 4-92, 2 functions.

> MODE_BATTERY ("BATT", the menu's ABOUT) and MODE_SYSINFO ("DIAG", the menu's SD): the battery and the system's state (RAM, stacks, load, boot failures: proposition 06). Modes of src/modes/ (proposition 05), included at the end of main.cpp.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (4), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (2), [src/main.cpp § BOOT CHECKS (proposition 06)](./src_main_cpp_BOOT_CHECKS_proposition_06.md) (2), [src/crash_log.inc](./src_crash_log_inc.md) (2), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4 | `battDraw(char* buf, size_t bufN)` |  | hwv2BattMv, hwv2BattRaw |
| 36 | `diagDraw(char* buf, size_t bufN)` |  | audioCmdDrops, audioLoad, audioLoadFast, bootError, crashLastLine, heap_caps_get_free_size, heap_caps_get_largest_free_block, heap_caps_get_minimum_free_size +3 |

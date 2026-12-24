# src/crash_log.inc

src/crash_log.inc, lines 16-80, 4 functions.

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (1)

Called from: [src/modes/diag.inc](./src_modes_diag_inc.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16 | `crashReasonName(int r)` |  |  |
| 29 | `crashTestAbort()` | the bridge's "crashtest" (src/hw_test.cpp) | abort, flush |
| 37 | `crashLogBoot()` |  | bigPopupShow, crashReasonName, heap_caps_free, heap_caps_malloc, write |
| 79 | `crashLastLine()` |  |  |

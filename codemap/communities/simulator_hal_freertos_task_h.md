# simulator/hal/freertos/task.h

simulator/hal/freertos/task.h, lines 42-126, 11 functions (vendored: keep changes minimal and marked).

> FreeRTOS task API → pthreads

Called from: [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (9), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (5), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [src/keyboard.cpp](./src_keyboard_cpp.md) (4), [src/modes/diag.inc](./src_modes_diag_inc.md) (4), [src/main.cpp § USB MASS STORAGE STATE (MODE_USB)](./src_main_cpp_USB_MASS_STORAGE_STATE_MODE_USB.md) (3), [src/audio_out_esp32.cpp](./src_audio_out_esp32_cpp.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2), [src/hwv2/board_hwv2.cpp](./src_hwv2_board_hwv2_cpp.md) (2), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (1), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 42 | `uxTaskGetStackHighWaterMark(TaskHandle_t)` | no stack to measure here |  |
| 43 | `vTaskDelay(uint32_t ticks)` |  |  |
| 44 | `vTaskDelayUntil(uint32_t* prev, uint32_t inc)` |  |  |
| 48 | `vTaskDelete(TaskHandle_t)` |  |  |
| 49 | `xTaskGetTickCount()` |  |  |
| 54 | `taskYIELD()` |  |  |
| 66 | `taskENTER_CRITICAL(portMUX_TYPE* mux)` | portMUX_TYPE/taskENTER_CRITICAL(&mux)/taskEXIT_CRITICAL(&mux) — real ESP-IDF (this project's actual hardware target) requires the pointer-to-mutex form (the ... |  |
| 67 | `taskEXIT_CRITICAL(portMUX_TYPE* mux)` |  |  |
| 80 | `simTaskNotifyFor(pthread_t t)` |  |  |
| 97 | `xTaskNotifyGive(TaskHandle_t h)` |  | simTaskNotifyFor |
| 106 | `ulTaskNotifyTake(int clearOnExit, uint32_t ticksToWait)` |  | simTaskNotifyFor |

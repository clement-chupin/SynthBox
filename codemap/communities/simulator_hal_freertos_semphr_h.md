# simulator/hal/freertos/semphr.h

simulator/hal/freertos/semphr.h, lines 18-85, 8 functions (vendored: keep changes minimal and marked).

> FreeRTOS semaphore/mutex → pthreads

Called from: [src/project.inc](./src_project_inc.md) (4), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (3), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (1), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1), [src/main.cpp § AUDIO EVENT BRIDGE](./src_main_cpp_AUDIO_EVENT_BRIDGE.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 18 | `xSemaphoreCreateMutex()` |  |  |
| 26 | `xSemaphoreCreateBinary()` |  |  |
| 34 | `xSemaphoreCreateCounting(int maxCount, int initCount)` |  |  |
| 42 | `xSemaphoreTake(SemaphoreHandle_t s, uint32_t wait)` |  |  |
| 62 | `xSemaphoreGive(SemaphoreHandle_t s)` |  |  |
| 72 | `xSemaphoreGiveFromISR(SemaphoreHandle_t s, int*)` |  | xSemaphoreGive |
| 75 | `xSemaphoreTakeFromISR(SemaphoreHandle_t s, int*)` |  | xSemaphoreTake |
| 79 | `vSemaphoreDelete(SemaphoreHandle_t s)` |  |  |

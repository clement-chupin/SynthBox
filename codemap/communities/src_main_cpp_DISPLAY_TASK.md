# src/main.cpp § DISPLAY TASK

src/main.cpp, lines 15672-15708, 1 functions.

> sendBuffer() blocks ~47ms on I2C. Running it on Core 0 keeps Core 1 (physics/audio) free. Main loop fills the u8g2 buffer (< 1ms) then wakes this task; display latency ≤ 100ms, but the physics tick runs uninterrupted at 10ms throughout.

Calls into: [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/hwv2/display_hwv2.cpp](./src_hwv2_display_hwv2_cpp.md) (1), [simulator/hal/freertos/semphr.h](./simulator_hal_freertos_semphr_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 15672 | `displayTask(void*)` | sendBuffer() blocks ~47ms on I2C. | hwv2ColTheme, hwv2DisplaySend, hwv2DrawStrip, hwv2FullScreen, pjCaptureFrame, ulTaskNotifyTake, xSemaphoreGive |

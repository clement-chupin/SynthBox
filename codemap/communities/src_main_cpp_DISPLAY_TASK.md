# src/main.cpp § DISPLAY TASK

src/main.cpp, lines 14541-14580, 1 functions.

> sendBuffer() blocks ~47ms on I2C. Running it on Core 0 keeps Core 1 (physics/audio) free. Main loop fills the u8g2 buffer (< 1ms) then wakes this task; display latency ≤ 100ms, but the physics tick runs uninterrupted at 10ms throughout.

Calls into: [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/modes/photo.inc](./src_modes_photo_inc.md) (2), [src/beat_menu.inc](./src_beat_menu_inc.md) (2), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1), [src/hwv2/display_hwv2.cpp](./src_hwv2_display_hwv2_cpp.md) (1), [simulator/hal/freertos/semphr.h](./simulator_hal_freertos_semphr_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 14541 | `displayTask(void*)` | sendBuffer() blocks ~47ms on I2C. | hwv2ColTheme, hwv2DisplaySend, hwv2DrawStrip, hwv2FullScreen, noteKeyLeds, noteLedMode, phShowing, pjCaptureFrame +3 |

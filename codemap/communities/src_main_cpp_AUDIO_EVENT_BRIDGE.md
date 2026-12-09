# src/main.cpp § AUDIO EVENT BRIDGE

src/main.cpp, lines 15234-15253, 2 functions.

> kbdEventBridge runs on Core 0 (kbdPollTask, priority 8). It only enqueues the event and wakes the LED task — no AMY calls here. AMY calls happen in audioHandlerTask (Core 1, priority 22) to avoid racing with AMY render (Core 0, priority 23) which preempts Core-0 tasks mid-write. Physics-triggered notes (EXP2 bounces etc.) use s_noteDirectQueue so the main loop never blocks on amy_queue_lock while AMY render holds it.

Calls into: [simulator/hal/freertos/queue.h](./simulator_hal_freertos_queue_h.md) (2), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (1), [simulator/hal/freertos/semphr.h](./simulator_hal_freertos_semphr_h.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § EXP2 HELPERS](./src_main_cpp_EXP2_HELPERS.md) (3), [src/modes/life.inc](./src_modes_life_inc.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 15234 | `audioPostNote(uint8_t note, float vel)` | Non-blocking: post a note-on/off from physics (main loop, Core 1). | xQueueSend |
| 15240 | `kbdEventBridge(uint8_t row, uint8_t col, bool pressed)` |  | xQueueSend, xSemaphoreGive, xTaskNotifyGive |

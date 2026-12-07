# simulator/hal/freertos/queue.h

simulator/hal/freertos/queue.h, lines 25-129, 10 functions (vendored: keep changes minimal and marked).

> FreeRTOS queue → mutex + condvar + circular buffer

Calls into: [engine/core/heap.cpp](./engine_core_heap_cpp.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (6), [src/main.cpp § AUDIO EVENT BRIDGE](./src_main_cpp_AUDIO_EVENT_BRIDGE.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 25 | `xQueueCreate(size_t length, size_t itemSize)` |  |  |
| 36 | `xQueueSend(QueueHandle_t q, const void* item, uint32_t wait)` |  |  |
| 51 | `xQueueSendToFront(QueueHandle_t q, const void* item, uint32_t wait)` |  |  |
| 66 | `xQueueReceive(QueueHandle_t q, void* item, uint32_t wait)` |  |  |
| 92 | `xQueueReceiveFromISR(QueueHandle_t q, void* item, int* wake)` |  | xQueueReceive |
| 97 | `uxQueueMessagesWaiting(QueueHandle_t q)` |  |  |
| 104 | `uxQueueSpacesAvailable(QueueHandle_t q)` |  |  |
| 111 | `vQueueDelete(QueueHandle_t q)` |  | free |
| 119 | `xQueueSendToBack(QueueHandle_t q, const void* item, uint32_t wait)` |  | xQueueSend |
| 123 | `xQueueReset(QueueHandle_t q)` |  |  |

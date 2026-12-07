# simulator/hal/U8g2lib.h

simulator/hal/U8g2lib.h, lines 13-133, 2 functions (vendored: keep changes minimal and marked).

> U8g2lib HAL stub for GrvEP simulator Uses the real u8g2 C library for rendering, but with null I2C callbacks. The framebuffer lives in RAM; SDL reads it via getBufferPtr().

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (2), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `u8x8_byte_null(u8x8_t*, uint8_t, uint8_t, void*)` | Null byte-send callback — does nothing (buffer stays in RAM) u8x8_msg_cb signature: (u8x8_t*, uint8_t msg, uint8_t arg_int, void* arg_ptr) |  |
| 15 | `u8x8_gpio_delay_null(u8x8_t*, uint8_t, uint8_t, void*)` | GPIO/delay callback has same signature | begin |

# simulator/hal/esp_partition.h

simulator/hal/esp_partition.h, lines 30-52, 5 functions (vendored: keep changes minimal and marked).

> esp_partition stubs for GrvEP simulator — all operations return NULL/error

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (6), [src/modes/transfer.inc](./src_modes_transfer_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 30 | `esp_partition_find_first(int, int, const char*)` |  |  |
| 33 | `esp_partition_read(const esp_partition_t*, size_t, void*, size_t)` |  |  |
| 36 | `esp_partition_write(const esp_partition_t*, size_t, const void*, size_t)` |  |  |
| 39 | `esp_partition_erase_range(const esp_partition_t*, size_t, size_t)` |  |  |
| 46 | `esp_partition_munmap(esp_partition_mmap_handle_t)` |  |  |

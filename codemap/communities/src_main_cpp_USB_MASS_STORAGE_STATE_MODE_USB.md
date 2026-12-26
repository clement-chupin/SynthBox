# src/main.cpp § USB MASS STORAGE STATE (MODE_USB)

src/main.cpp, lines 1305-1396, 5 functions.

> Exposes the SD card as a normal USB drive on the PC — see USBMSC's own setup in setup() and usbMscTryEnter()/the MODE_USB switchMode() hooks below for the full design. While usbMscActive, NOTHING in this app may touch SD (the PC's own FAT driver is the only thing allowed to interpret the filesystem) — gated at every call site that could otherwise fire: loop()'s audioDJTick()/audioSSTick() (background grain-decode/pcm16-cache-build) and the SD hot-swap poll.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/hwv2/sd_diag.cpp](./src_hwv2_sd_diag_cpp.md) (4), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1305 | `usbMscRawRead(uint8_t* b, uint32_t sec)` | Raw sector I/O straight through the SAME SD handle this app already mounts via SD.begin() — SD.readRAW()/writeRAW() bypass FatFs entirely (see SD.cpp), so th... | vTaskDelay |
| 1309 | `usbMscLogFail(const char* op, uint32_t lba, uint32_t off, uint32_t len,...)` |  | grvSdReadSectors, grvSdWriteSectors, millis |
| 1320 | `usbMscRead(uint32_t lba, uint32_t offset, void *buffer, uint32_t buf...)` |  | grvSdReadSectors, min, usbMscLogFail, usbMscRawRead, vTaskDelay |
| 1355 | `usbMscWrite(uint32_t lba, uint32_t offset, uint8_t *buffer, uint32_t ...)` |  | grvSdWriteSectors, min, usbMscLogFail, usbMscRawRead, vTaskDelay |
| 1378 | `usbMscStartStop(uint8_t power_condition, bool start, bool load_eject)` |  |  |

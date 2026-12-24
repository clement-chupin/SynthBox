# src/hwv2/sd_diag.cpp

src/hwv2/sd_diag.cpp, lines 21-134, 9 functions.

> HWV2's card, diagnostics for the board bridge (proposition 21, 2026-12-04: writes fail with EIO after ~32 KB). Arduino's SD_MMC keeps its sdmmc_card_t private: reached here only, to send CMD13 (the card's status register) and to time a raw write of a sector's own content.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (12)

Called from: [src/hw_test.cpp](./src_hw_test_cpp.md) (7), [src/main.cpp § USB MASS STORAGE STATE (MODE_USB)](./src_main_cpp_USB_MASS_STORAGE_STATE_MODE_USB.md) (4), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 21 | `grvSdStatus()` | The card's status register (R1: bit 26 WP_VIOLATION, 25 LOCK, 19 ERROR, 22 CC_ERROR, 21 CARD_ECC_FAILED, 12..9 the state, 8 READY_FOR_DATA), or the transacti... |  |
| 33 | `grvSdRewrite(uint32_t sector)` | A raw sector read and written back unchanged (its content stays the same): the driver's own error code (0 = written). | heap_caps_free |
| 44 | `grvSdPullups()` | The internal pull-ups on CMD and D0..D3 (the friend's firmware sets SDMMC_SLOT_FLAG_INTERNAL_PULLUP; |  |
| 50 | `grvSdFatDiag(char* out, size_t n)` | FatFs itself (no VFS): the volume (type 3 FAT32 / 4 exFAT, sectors per cluster, clusters, FSINFO's free count and last cluster), then f_getfree (a full FAT s... | heap_caps_free, heap_caps_malloc |
| 72 | `grvSdFatScan(char* out, size_t n)` | The whole first FAT read (read only), its invalid entries counted: 1 (FatFs's internal error), a pointer past the volume, and where they are; | heap_caps_free |
| 103 | `grvSdStable(uint32_t fatOff, int reps, char* out, size_t n)` | The same 8 sectors read `reps` times (from the first FAT + `fatOff` sectors, read only): the reads that differ from the first one, the bits that differ in al... | heap_caps_free |
| 124 | `grvSdReadSectors(void* buf, uint32_t sector, uint32_t count)` | MODE_USB's fast path (2026-12-23, the owner: "accélère le mode USB"): a run of whole sectors in one multi-block command (CMD18 / CMD25) instead of a command ... |  |
| 128 | `grvSdWriteSectors(const void* buf, uint32_t sector, uint32_t count)` |  |  |
| 132 | `grvSdCardSectors()` |  |  |

# src/usb_trim.c

src/usb_trim.c, lines 16-29, 7 functions.

> USB classes the synth never offers, taken out of the link (2026-12-27: the internal RAM). The framework's prebuilt TinyUSB (libarduino_tinyusb.a) links every class driver, each with its static DMA buffers in internal RAM: the network card (NCM, 6.4 KB), firmware download (DFU, 4 KB), the audio card (6.2 KB) sat there for nothing, while the files on the card failed for want of a few KB. The same functions defined here come first in the link, so those archive members are not taken. Their open() claims no interface (0), as the real ones did with GrvEP's descriptors (CDC, MIDI, MSC): the enumeration is the same.

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16 | `netd_xfer_cb(uint8_t rhport, uint8_t ep, int result, uint32_t n)` |  |  |
| 20 | `audiod_xfer_cb(uint8_t rhport, uint8_t ep, int result, uint32_t n)` |  |  |
| 21 | `audiod_xfer_isr(uint8_t rhport, uint8_t ep, int result, uint32_t n)` |  |  |
| 22 | `audiod_sof_isr(uint8_t rhport, uint32_t frame)` |  |  |
| 24 | `tud_audio_n_read(uint8_t f, void *b, uint16_t n)` | (the Arduino USB library's USBAudioCard.cpp is linked whether it is used or not: what it calls) |  |
| 25 | `tud_audio_n_write(uint8_t f, const void *b, uint16_t n)` |  |  |
| 26 | `tud_audio_buffer_and_schedule_control_xfer(uint8_t rhport, const void *req, void *d, uint16_t n)` |  |  |

// USB classes the synth never offers, taken out of the link (2026-12-27: the internal RAM). The framework's prebuilt TinyUSB
// (libarduino_tinyusb.a) links every class driver, each with its static DMA buffers in internal RAM: the network card (NCM, 6.4 KB),
// firmware download (DFU, 4 KB), the audio card (6.2 KB) sat there for nothing, while the files on the card failed for want of a few KB.
// The same functions defined here come first in the link, so those archive members are not taken. Their open() claims no interface (0), as
// the real ones did with GrvEP's descriptors (CDC, MIDI, MSC): the enumeration is the same.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <stdbool.h>
#include <stdint.h>
#define TRIM_DRIVER(p)                                                                                                     \
    void p##_init(void) {}                                                                                                  \
    bool p##_deinit(void) { return true; }                                                                                   \
    void p##_reset(uint8_t rhport) { (void)rhport; }                                                                         \
    uint16_t p##_open(uint8_t rhport, const void *itf, uint16_t max_len) { (void)rhport; (void)itf; (void)max_len; return 0; } \
    bool p##_control_xfer_cb(uint8_t rhport, uint8_t stage, const void *req) { (void)rhport; (void)stage; (void)req; return false; }
TRIM_DRIVER(netd)
bool netd_xfer_cb(uint8_t rhport, uint8_t ep, int result, uint32_t n) { (void)rhport; (void)ep; (void)result; (void)n; return false; }
TRIM_DRIVER(dfu_moded)
#if !GRVEP_USB_AUDIO_CARD
TRIM_DRIVER(audiod)
bool audiod_xfer_cb(uint8_t rhport, uint8_t ep, int result, uint32_t n) { (void)rhport; (void)ep; (void)result; (void)n; return false; }
bool audiod_xfer_isr(uint8_t rhport, uint8_t ep, int result, uint32_t n) { (void)rhport; (void)ep; (void)result; (void)n; return false; }
void audiod_sof_isr(uint8_t rhport, uint32_t frame) { (void)rhport; (void)frame; }
// (the Arduino USB library's USBAudioCard.cpp is linked whether it is used or not: what it calls)
uint16_t tud_audio_n_read(uint8_t f, void *b, uint16_t n) { (void)f; (void)b; (void)n; return 0; }
uint16_t tud_audio_n_write(uint8_t f, const void *b, uint16_t n) { (void)f; (void)b; (void)n; return 0; }
bool tud_audio_buffer_and_schedule_control_xfer(uint8_t rhport, const void *req, void *d, uint16_t n) { (void)rhport; (void)req; (void)d; (void)n; return false; }
#endif
#endif

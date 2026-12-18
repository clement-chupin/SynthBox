// HWV2's screen: a GMT177-10, 1.77" 128 x 160 TFT (ST7735S family) on SPI2 with DMA at 15 MHz (CS tied low, no reset line on rev A).
// The panel's setup and its tile sending are ported from the friend's framework/boards/hwv2/display_panel.cpp (2026-11-23).
//
// Phase 1 (structure/HWV2_PLAN.md): GrvEP's modes draw in 1 bit with u8g2, as on the OLED; this file paints that frame in two colours per
// band (the modes' 128 x 128 in white, the status strip below it in the strip's colour) and sends only the 8 x 8 tiles that changed since the
// last frame. A full frame is 41 KB, ~22 ms at 15 MHz (the OLED: ~47 ms); the display task sleeps through the DMA.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR) && defined(GRVEP_HWV2)
#include <Arduino.h>
#include <driver/spi_master.h>
#include "HWConfig.h"
#include "oled.h"
#include "grv_color.h"

namespace {
constexpr int kW = 128, kH = 160, kTilesX = kW / 8, kTilesY = kH / 8;
constexpr int kStripTileRow = 128 / 8;          // the tile rows from here down are the status strip
constexpr int kClockHz = 15000000;              // the ST7735S's write limit
constexpr uint8_t kMadctl = 0x00;               // upright as mounted, RGB order (0x08 swaps red and blue)
// RGB565 colours (the controller reads the high byte first: swapped when sent)

uint8_t frameBuf[kW * kTilesY];                 // u8g2's frame (vertical bytes, a tile row = 128 bytes)
// (in PSRAM since 2026-12-10: the internal RAM fell to ~11 KB, files on the card could no longer open; the display task only compares them)
uint8_t* shown = nullptr;                       // what the panel shows
uint32_t (*shownAttr)[kTilesX] = nullptr;       // ...and in which colours (a checksum of its strips, include/grv_color.h)
uint32_t (*shownBg)[kTilesX] = nullptr;         // ...and its canvas (a checksum a tile; 0: no canvas)
void* psCalloc(size_t n) { void* p = heap_caps_calloc(1, n, MALLOC_CAP_SPIRAM); return p ? p : calloc(1, n); }
uint32_t bgSum(int tx, int ty) {
    if (g_colPhotoOn) return ((g_colPhotoGen * 2654435761u) ^ (uint32_t)(ty * 16 + tx) * 40503u) | 1;   // (MEDIA's photo)
    const uint8_t* src = g_colBgOn ? g_colBg : g_colThemeBg;
    if (!src) return 0;
    uint32_t h = 2166136261u;
    for (int j = 0; j < 8; j++) for (int i = 0; i < 4; i++) h = (h ^ src[(ty * 8 + j) * 64 + tx * 4 + i]) * 16777619u;
    return h | 1;
}
bool shownValid = false;
spi_device_handle_t lcd = nullptr;
DMA_ATTR uint16_t pixels[kW * 8];               // a row of tiles, what the DMA reads (internal RAM)

void send(const void* data, size_t bytes) {
    spi_transaction_t t = {};
    t.length = bytes * 8;
    t.tx_buffer = data;
    spi_device_transmit(lcd, &t);
}

void command(uint8_t c, const uint8_t* data = nullptr, size_t bytes = 0) {
    digitalWrite(LCD_DC, LOW);
    send(&c, 1);
    digitalWrite(LCD_DC, HIGH);
    if (bytes) send(data, bytes);
}

void window(int tx, int ty, int count) {
    const int x0 = tx * 8, x1 = x0 + count * 8 - 1, y0 = ty * 8, y1 = y0 + 7;
    const uint8_t cols[4] = {(uint8_t)(x0 >> 8), (uint8_t)x0, (uint8_t)(x1 >> 8), (uint8_t)x1};
    const uint8_t rows[4] = {(uint8_t)(y0 >> 8), (uint8_t)y0, (uint8_t)(y1 >> 8), (uint8_t)y1};
    command(0x2A, cols, 4);                     // CASET
    command(0x2B, rows, 4);                     // RASET
    command(0x2C);                              // RAMWR
}

void sendTiles(const uint8_t* frame, int tx, int ty, int count) {
    window(tx, ty, count);
    uint16_t pal[GC_COUNT];                     // the palette as the panel reads it
    const uint32_t pct = g_grvBrightPct > 100 ? 100 : g_grvBrightPct;   // the brightness (MODE_PARAM): each component scaled
    for (int i = 0; i < GC_COUNT; i++) {
        const uint32_t c = g_grvPal[i];
        const uint32_t r = ((c >> 16) & 255) * pct / 100, g = ((c >> 8) & 255) * pct / 100, b = (c & 255) * pct / 100;
        pal[i] = __builtin_bswap16(grvRgb565((r << 16) | (g << 8) | b));
    }
    const uint8_t* src = frame + ty * kW + tx * 8;
    uint16_t* out = pixels;
    if (g_colPhotoOn) {                         // a photo under the drawing (MEDIA): its pixels where nothing is drawn
        for (int bit = 0; bit < 8; bit++)
            for (int x = 0; x < count * 8; x++) {
                const int px = tx * 8 + x, py = ty * 8 + bit;
                const bool on = (src[x] >> bit) & 1;
                if (on || (colAttr(px, py) >> 4)) { *out++ = pal[colPixel(px, py, on)]; continue; }
                uint16_t p = g_colPhoto[py * kW + px];
                if (pct < 100) {
                    const uint32_t r = ((p >> 11) & 31) * pct / 100, g = ((p >> 5) & 63) * pct / 100, b = (p & 31) * pct / 100;
                    p = (uint16_t)(r << 11 | g << 5 | b);
                }
                *out++ = __builtin_bswap16(p);
            }
    } else
    for (int bit = 0; bit < 8; bit++)           // each pixel's colour: its tile's, the canvas's (include/grv_color.h, colPixel())
        for (int x = 0; x < count * 8; x++) *out++ = pal[colPixel(tx * 8 + x, ty * 8 + bit, (src[x] >> bit) & 1)];
    send(pixels, (size_t)(count * 8 * 8) * sizeof pixels[0]);
}

uint8_t displayCb(u8x8_t* u8x8, uint8_t msg, uint8_t, void*) {
    static const u8x8_display_info_t info = {
        /* chip_enable_level = */ 0, /* chip_disable_level = */ 1,
        /* post_chip_enable_wait_ns = */ 0, /* pre_chip_disable_wait_ns = */ 0, /* reset_pulse_width_ms = */ 0, /* post_reset_wait_ms = */ 0,
        /* sda_setup_time_ns = */ 0, /* sck_pulse_width_ns = */ 0, /* sck_clock_hz = */ kClockHz, /* spi_mode = */ 0,
        /* i2c_bus_clock_100kHz = */ 0, /* data_setup_time_ns = */ 0, /* write_pulse_width_ns = */ 0,
        /* tile_width = */ kTilesX, /* tile_height = */ kTilesY,
        /* default_x_offset = */ 0, /* flipmode_x_offset = */ 0,
        /* pixel_width = */ kW, /* pixel_height = */ kH
    };
    if (msg == U8X8_MSG_DISPLAY_SETUP_MEMORY) u8x8_d_helper_display_setup_memory(u8x8, &info);
    return 1;                                   // the rest (init, power, tiles) is this file's own, through SPI
}
}  // namespace

GrvDisplayHwv2::GrvDisplayHwv2() : U8G2() {
    u8g2_SetupDisplay(&u8g2, displayCb, u8x8_cad_empty, u8x8_byte_empty, u8x8_dummy_cb);
    u8g2_SetupBuffer(&u8g2, frameBuf, kTilesY, u8g2_ll_hvline_vertical_top_lsb, &u8g2_cb_r0);
}

// The controller's setup (the friend's 096222f, 2026-11-25). reset: a software reset first (the ESP32 can restart while the panel stays
// powered); without it, SLPOUT / DISPON do nothing on a panel already set up and the rest rewrites what is there.
static void panelSetup(bool reset) {
    const uint8_t pixelFormat = 0x05;           // 16 bits a pixel
    if (reset) { command(0x01); delay(150); }   // SWRESET
    command(0x11); delay(120);                  // SLPOUT
    command(0x3A, &pixelFormat, 1);             // COLMOD
    command(0x36, &kMadctl, 1);                 // MADCTL
    command(0x20);                              // INVOFF
    command(0x13);                              // NORON
    memset(frameBuf, 0, sizeof frameBuf);
    for (int ty = 0; ty < kTilesY; ty++) sendTiles(frameBuf, 0, ty, kTilesX);   // the panel's memory at power-on is noise
    memcpy(shown, frameBuf, (size_t)kW * kTilesY);
    shownValid = false;                         // the next frame is sent whole
    command(0x29);                              // DISPON
}

// At a start from the power switch the panel ignores its first setup (a white screen; the transfers end without error), and the same
// setup sent later takes (the friend, 2026-11-25): sent again at the end of setup(), without the reset (no flash on a panel that took it).
// Called before the display task runs.
void hwv2DisplaySetupAgain() { if (lcd) panelSetup(false); }

void hwv2DisplayInit() {
    if (!shown) {
        shown = (uint8_t*)psCalloc((size_t)kW * kTilesY);
        shownAttr = (uint32_t (*)[kTilesX])psCalloc(sizeof(uint32_t) * kTilesY * kTilesX);
        shownBg = (uint32_t (*)[kTilesX])psCalloc(sizeof(uint32_t) * kTilesY * kTilesX);
    }
    delay(100);                                 // the panel's supply left to settle before the first clock edge (the friend's kStartDelayMs)
    pinMode(LCD_DC, OUTPUT);
    digitalWrite(LCD_DC, HIGH);
    spi_bus_config_t bus = {};
    bus.mosi_io_num = LCD_SDA;
    bus.sclk_io_num = LCD_SCK;
    bus.miso_io_num = -1;
    bus.quadwp_io_num = -1;
    bus.quadhd_io_num = -1;
    bus.max_transfer_sz = sizeof pixels;
    spi_device_interface_config_t dev = {};
    dev.clock_speed_hz = kClockHz;
    dev.mode = 0;
    dev.spics_io_num = -1;
    dev.queue_size = 1;
    if (spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO) != ESP_OK || spi_bus_add_device(SPI2_HOST, &dev, &lcd) != ESP_OK) {
        Serial.println("[LCD] the SPI bus did not start");
        lcd = nullptr;
        return;
    }
#if LCD_RST >= 0
    pinMode(LCD_RST, OUTPUT);
    digitalWrite(LCD_RST, LOW); delay(10);
    digitalWrite(LCD_RST, HIGH); delay(120);
#endif
    panelSetup(true);
    Serial.println("[LCD] 128 x 160 TFT ready");
}

volatile uint32_t g_hwv2Frames = 0, g_hwv2Tiles = 0;   // frames sent, tiles sent (MODE_NOISE's frames a second)
void hwv2DisplaySend(const uint8_t* frame) {
    if (!lcd) return;
    g_hwv2Frames++;
    static uint8_t sentPct = 100;
    if (sentPct != g_grvBrightPct) { sentPct = g_grvBrightPct; shownValid = false; }   // a new brightness: the whole frame again
    static uint8_t sentGen = 0;
    if (sentGen != g_grvThemeGen) { sentGen = g_grvThemeGen; shownValid = false; }    // a new theme too
    for (int ty = 0; ty < kTilesY; ty++) {
        const uint8_t* row = frame + ty * kW;
        const uint8_t* old = shown + ty * kW;
        int tx = 0;
        while (tx < kTilesX) {
            auto same = [&](int t) { return shownValid && !memcmp(row + t * 8, old + t * 8, 8) && shownAttr[ty][t] == colTileSum(t, ty)
                                            && shownBg[ty][t] == bgSum(t, ty); };
            if (same(tx)) { tx++; continue; }
            int end = tx + 1;                   // a run of changed tiles; one unchanged tile inside it is sent too (cheaper than 3 commands)
            while (end < kTilesX && (!same(end) || (end + 1 < kTilesX && !same(end + 1)))) end++;
            sendTiles(frame, tx, ty, end - tx);
            g_hwv2Tiles += (uint32_t)(end - tx);
            tx = end;
        }
    }
    memcpy(shown, frame, (size_t)kW * kTilesY);
    for (int ty = 0; ty < kTilesY; ty++) for (int tx = 0; tx < kTilesX; tx++) { shownBg[ty][tx] = bgSum(tx, ty); shownAttr[ty][tx] = colTileSum(tx, ty); }
    shownValid = true;
}
#endif

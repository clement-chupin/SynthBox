#pragma once
#include <Arduino.h>
#include "HWConfig.h"
#include "U8g2lib.h"
#include "Wire.h"

#if defined(GRVEP_HWV2) && !defined(SIMULATOR)
// HWV2's 128 x 160 colour TFT (src/hwv2/display_hwv2.cpp): u8g2 draws into a 1-bit 128 x 160 frame, as on the OLED; the display task
// paints it in colour and sends the changed tiles over SPI with DMA. The modes still draw on the top 128 x 128; rows 128..159 are the
// board's status strip (hwv2DrawStrip(), main.cpp).
class GrvDisplayHwv2 : public U8G2 {
public:
    GrvDisplayHwv2();
};
#define GRV_OLED_BASE GrvDisplayHwv2
void hwv2DisplaySend(const uint8_t* frame);
extern volatile uint32_t g_hwv2Frames, g_hwv2Tiles;   // frames / 8 x 8 tiles sent to the panel (MODE_NOISE)
#else
#define GRV_OLED_BASE U8G2_SH1107_128X128_F_HW_I2C
#endif
// The language (2026-12-01, the owner: "un paramètre de langue, avec actuellement uniquement FR et EN"): every text is drawn through
// drawStr() / getStrWidth(), so the display translates there (grvTr(), main.cpp's "LANGUAGE" block: phrases, then word by word), and
// every mode follows without its own strings changed. 0 FR (as written), 1 EN.
extern uint8_t g_grvLang;
const char* grvTr(const char* s);
template <class B> class GrvTrDisplay : public B {
public:
    using B::B;
    template <class X, class Y> auto drawStr(X x, Y y, const char* s) { return B::drawStr(x, y, g_grvLang ? grvTr(s) : s); }
    auto getStrWidth(const char* s) { return B::getStrWidth(g_grvLang ? grvTr(s) : s); }
};
#define GRV_OLED_T GrvTrDisplay<GRV_OLED_BASE>
#define GRV_SCREEN_W 128
#ifdef GRVEP_HWV2
#define GRV_SCREEN_H 160
#else
#define GRV_SCREEN_H 128
#endif

extern GRV_OLED_T oled;
void setupOled();

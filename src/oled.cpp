#include "oled.h"
#include <Wire.h>

#ifdef GRVEP_HWV2
GRV_OLED_T oled;                // its panel is set up by setupOled() (src/hwv2/display_hwv2.cpp)
void hwv2DisplayInit();
#else
GRV_OLED_T oled(U8G2_R0, U8X8_PIN_NONE, OLEDSCL, OLEDSDA);
#endif

void setupOled()
{
#ifdef GRVEP_HWV2
    oled.begin();
    hwv2DisplayInit();
#else
    oled.begin();
    Wire.setClock(400000);  // 400kHz → ~47ms/frame (was 190ms at 100kHz default)
    oled.sendF("ca", 0xD3, -32);
#endif
    oled.clearBuffer();
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(10, 60, "GrvEP-FUSION...");
#ifdef GRVEP_HWV2
    hwv2DisplaySend(oled.getBufferPtr());
#else
    oled.sendBuffer();
#endif
}

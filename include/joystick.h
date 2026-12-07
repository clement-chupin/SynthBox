#pragma once
#include <Arduino.h>
#include "HWConfig.h"
#include "U8g2lib.h"

#include "oled.h"
extern void oled_prepare();

//define Y_NEG and X_NEG to invert the X/Y joystick controls
//#define Y_NEG
//#define X_NEG

void oled_prepare()
{
  oled.setFont(u8g2_font_6x10_tf);
  oled.setFontRefHeightExtendedText();
  oled.setDrawColor(1);
  oled.setFontPosTop();
  oled.setFontDirection(0);
}

#ifdef GRVEP_HWV2
// HWV2: the joystick is on the analog mux, read by the board's scan task (src/hwv2/board_hwv2.cpp; the simulator: src/hwv2/hwv2_map.cpp);
// same scale as below (about +-64).
#include "board_hwv2.h"
int calX = 2048, calY = 2048;
int rawX, rawY;
void setupJoystick() {}
void joystickCalibration()
{
    int sx = 0, sy = 0;
#ifdef SIMULATOR
    for (int i = 0; i < 8; i++) { sx += hwv2JoyRaw(0); sy += hwv2JoyRaw(1); }   // (no wait: the runner's boot timeline stays the first board's)
#else
    for (int i = 0; i < 8; i++) { sx += hwv2JoyRaw(0); sy += hwv2JoyRaw(1); delay(12); }
#endif
    sx /= 8; sy /= 8;
    if (sx > 2048 - 192 && sx < 2048 + 192) calX = sx; else Serial.printf("[JOY] X rests at %d: damaged or held at boot, 2048 used\n", sx);
    if (sy > 2048 - 192 && sy < 2048 + 192) calY = sy; else Serial.printf("[JOY] Y rests at %d: damaged or held at boot, 2048 used\n", sy);
}
static int hwv2JoyScaled(int raw, int cal) {
    const float f = raw <= cal ? (4096 - cal) / 2048.0f : cal / 2048.0f;
    return (int)((raw - cal) * f) / 32;
}
int getJoyX() { rawX = hwv2JoyRaw(0); return hwv2JoyScaled(rawX, calX); }
int getJoyY() { rawY = hwv2JoyRaw(1); return hwv2JoyScaled(rawY, calY); }
#else
void setupJoystick()
{
    pinMode(JOYY, INPUT);
    pinMode(JOYX, INPUT);
}

int calX, calY;
int rawX, rawY;
float xFactP, xFactN, yFactP, yFactN;
void joystickCalibration()
{
    bool err = false;
    int xOff = analogRead(JOYX);
    int yOff = analogRead(JOYY);
    rawX = xOff;
    rawY = yOff;

    if (xOff > (2048 - 192) && xOff < (2048 + 192))
    {
        calX = xOff;
        xFactP = (xOff / 2048.0f);
        xFactN = ((4096 - xOff) / 2048.0f);
    }
    else
    {
        oled_prepare();
        oled.drawStr(10, 10, "JoyStick damaged ?");
        oled.drawStr(10, 20, "let go of JoyStick");
        oled.drawStr(10, 30, "and reboot");
        err = true;
    }

    if (yOff > (2048 - 192) && yOff < (2048 + 192))
    {
        calY = yOff;
        yFactP = (yOff / 2048.0f);
        yFactN = ((4096 - yOff) / 2048.0f);
    }
    else
    {
        oled_prepare();
        oled.drawStr(10, 10, "JoyStick damaged ?");
        oled.drawStr(10, 20, "let go of JoyStick");
        oled.drawStr(10, 30, "and reboot");
        err = true;
    }
    oled.sendBuffer();
}

int getJoyX()
{
    rawX = analogRead(JOYX);
    if (rawX <= calX)
    {
        #ifdef X_NEG
        return -((rawX - calX) * xFactN) / 32;
        #endif
        #ifndef X_NEG
        return ((rawX - calX) * xFactN) / 32;
        #endif
    }
    else
    {
        #ifdef X_NEG
        return -((rawX - calX) * xFactP) / 32;
        #endif
        #ifndef X_NEG
        return ((rawX - calX) * xFactP) / 32;
        #endif
    }
}
int getJoyY()
{
    rawY = analogRead(JOYY);
    if (rawY <= calY)
    {
#ifdef Y_NEG
        return -((rawY - calY) * yFactN) / 32;
#endif
#ifndef Y_NEG
        return ((rawY - calY) * yFactN) / 32;
#endif
    }
    else
    {
#ifdef Y_NEG
return -((rawY - calY) * yFactP) / 32;
#endif
#ifndef Y_NEG
return ((rawY - calY) * yFactP) / 32;
#endif
    }
}
#endif  // GRVEP_HWV2

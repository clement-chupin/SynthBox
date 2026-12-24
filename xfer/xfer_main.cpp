// GRV-mini's transfer firmware (2026-12-23, the owner: "fais le firmware de transfert sur app1, un seul .bin à flasher").
// A second, small program in the app1 partition: the synth (app0) has no Wi-Fi linked in (it costs ~33 KB of internal RAM the synth does
// not have); its WIFI mode (src/modes/transfer.inc) makes app1 the next boot and restarts. This program puts app0 back as the next boot
// at once (any reset, a crash or the power switch, returns to the synth), opens the access point and the web page (src/hwv2/wifi_xfer.cpp),
// shows the network's name, its password and the page's address, and restarts into the synth on B3, encoder A's push or PLAY.
// Built by env:hwv2-xfer (platformio.ini); env:hwv2 builds it first and puts it at app1's offset in the upload and in firmware.factory.bin
// (extra_scripts/xfer_image.py). The card's side of the transfers is the synth's own (src/xfer_card.inc).
#include <Arduino.h>
#include <esp_ota_ops.h>
#include <esp_partition.h>
#include <esp_heap_caps.h>
#include "HWConfig.h"
#include "oled.h"
#include "Leds.h"
#include "keyboard.h"
#include "board_hwv2.h"
#include "grv_color.h"
#include "grv_sd.h"
#include "sd_reserve.h"
#include "NoteMap.h"

// What the shared board files expect from the synth's main.cpp
NoteMap noteMap;
CRGB leds[NUM_LEDS];
uint8_t g_grvLang = 0;
const char* grvTr(const char* s) { return s; }

static void* xfAlloc(size_t n) { void* p = heap_caps_malloc(n, MALLOC_CAP_SPIRAM); return p ? p : malloc(n); }
#define XF_ALLOC(n) xfAlloc(n)
#include "../src/xfer_card.inc"

static void xfBootApp0() {   // the next boot: the synth
    const esp_partition_t* app0 = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_0, nullptr);
    if (app0) {
        const esp_err_t e = esp_ota_set_boot_partition(app0);
        Serial.printf("[XFER] next boot: app0 (%s)\n", e == ESP_OK ? "ok" : esp_err_to_name(e));
    }
}

static void xfDrawFrame(const char* bigMsg) {
    oled.clearBuffer();
    colClear();
    if (bigMsg) {
        oled.setFont(u8g2_font_6x10_tf);
        oled.drawStr((128 - oled.getStrWidth(bigMsg)) / 2, 76, bigMsg);
        colRect(0, 66, 128, 14, GC_CYAN);
    } else {
        xfDrawPage();
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawHLine(0, 138, 128);
        oled.drawStr(2, 148, s_xf.on ? "B1 COUPER LE WI-FI" : "B1 RALLUMER LE WI-FI");
        oled.drawStr(2, 157, "B3 / A POUSSE : RETOUR SYNTHE");
        colRect(0, 140, 128, 20, GC_GREY);
    }
    colFillUnset(0, 160, GC_WHITE, GC_BLACK);
    hwv2DisplaySend(oled.getBufferPtr());
}

static void xfLeave() {
    Serial.println("[XFER] back to the synth");
    xfStop();
    xfDrawFrame("RETOUR AU SYNTHE");
    FastLED.clear(true);
    delay(300);
    esp_restart();   // (app0 is the next boot since this program started)
}

void setup() {
    pinMode(PWR_ON_EN, OUTPUT); digitalWrite(PWR_ON_EN, HIGH);
    pinMode(SPK_SD, OUTPUT);    digitalWrite(SPK_SD, HIGH);   // the speaker's amplifier shut down: no sound here
    Serial.begin(115200);
    Serial.println("=== GRV-mini TRANSFER (app1) ===");
    xfBootApp0();
    setup_leds();
    setupKeyboard();
    setupOled();
    { extern void hwv2DisplaySetupAgain(); hwv2DisplaySetupAgain(); }
    xfDrawFrame("WI-FI...");
    SD_MMC.setPins(SD_CLK, SD_CMD, SD_D0, SD_D1, SD_D2, SD_D3);
    if (!SD_MMC.begin("/sd", false, false, 20000, 6)) Serial.println("[XFER] no card");
    xfStart();
    if (s_xf.on) Serial.printf("[XFER] network %s  password %s  page http://%s\n", s_xf.ssid, s_xf.pass, s_xf.ip);
    else Serial.printf("[XFER] Wi-Fi refused: %s\n", s_xf.err);
    Serial.printf("[XFER] internal free %u, PSRAM free %u\n", (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
}

void loop() {
    static uint32_t drawAt = 0, pwrLowSince = 0;
    static bool aWas = true, playWas = true, battSeen = false;
    static char line[24];
    static int lineN = 0;
    uint8_t r, c; bool p;
    while (getNextKeyEvent(r, c, p)) {}   // (the keys do nothing here)
    const int q = hwv2QuickTake();
    if (q & 1) { if (s_xf.on) xfStop(); else xfStart(); drawAt = 0; }
    const bool aPush = hwv2EncPushHeld(0), play = hwv2ButtonHeld(0);
    if ((q & 4) || (aPush && !aWas) || (play && !playWas)) xfLeave();
    aWas = aPush; playWas = play;
    while (Serial.available()) {   // the serial port: "xfexit" leaves, "xfscan" lists the networks heard (the USB test bridge)
        const int ch = Serial.read();
        if (ch == '\n' || ch == '\r') { line[lineN] = 0; if (strstr(line, "xfexit")) xfLeave();
                                          if (strstr(line, "xfscan")) xfWifiScanPrint();
                                          lineN = 0; }
        else if (lineN < (int)sizeof line - 1) line[lineN++] = (char)ch;
    }
    // the power switch (as the synth's loop(): switched off, the battery channel reads 0 V)
    const float vb = hwv2BattMv() * (11.065f / 3300.0f);
    if (vb > 4.0f) { battSeen = true; pwrLowSince = 0; }
    else if (battSeen) { if (!pwrLowSince) pwrLowSince = millis() | 1; else if (millis() - pwrLowSince >= 250) digitalWrite(PWR_ON_EN, LOW); }
    if (millis() - drawAt >= 150) {
        drawAt = millis();
        xfDrawFrame(nullptr);
        const bool busy = s_xf.curTotal != 0;
        for (int i = 0; i < NUM_LEDS; i++) leds[i] = !s_xf.on ? CRGB(0, 0, 0) : busy ? CHSV((uint8_t)(millis() / 6 + i * 12), 200, 90) : CRGB(0, 4, 8);
        FastLED.show();
    }
    vTaskDelay(pdMS_TO_TICKS(10));
}

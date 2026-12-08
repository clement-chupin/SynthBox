// sim_capi.cpp — the HWV2 simulator's core as a shared library (libgrvsim.so / grvsim.dll), for tools/grvsim.py (2026-12-08, the owner:
// "un simulateur sous la même forme [que les vidéos] [...] sous la forme d'un script python"): the firmware's setup() / loop() on their
// own thread and the sound through miniaudio (audioInit() starts it), as grvep_sim does; Python draws the board (simulator/skin/) and
// sends the controls. Built by `cmake --build build_hwv2 --target grvsim` (tools/grvsim.py does it when the library is missing).
// Every input goes through the board's own mapping (src/hwv2/hwv2_map.cpp, hwv2In*()), as sim_window_hwv2.cpp does.
#include "sim_state.h"
#include "../include/HWConfig.h"
#include "../include/board_hwv2.h"
#include "../include/grv_color.h"
#include "hal/U8g2lib.h"
#include "hal/FastLED.h"
#include "../include/Leds.h"

#include <pthread.h>
#include <unistd.h>
#include <cstdint>
#include <cstring>

#if defined(_WIN32)
#define GRV_API extern "C" __declspec(dllexport)
#else
#define GRV_API extern "C" __attribute__((visibility("default")))
#endif

void setup();
void loop();
extern U8G2_SH1107_128X128_F_HW_I2C oled;
extern CRGB g_simLeds[NUM_LEDS];

namespace {
volatile bool s_run = false, s_started = false;
void* arduinoThread(void*) {
    setup();
    s_started = true;
    while (s_run) { loop(); usleep(1000); }
    return nullptr;
}
}

GRV_API int grv_start() {                         // setup() then loop() on their thread; 1 once started
    if (s_run) return 1;
    s_run = true;
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    const int r = pthread_create(&tid, &attr, arduinoThread, nullptr);
    pthread_attr_destroy(&attr);
    return r == 0;
}
GRV_API int  grv_ready() { return s_started ? 1 : 0; }
GRV_API void grv_stop() { s_run = false; }

// The screen: 128 x 160 pixels, 0xRRGGBB each (the panel's colours: include/grv_color.h)
GRV_API void grv_screen(uint32_t* out) {
    const uint8_t* buf = oled.getBufferPtr();
    if (!buf || !out) return;
    for (int ty = 0; ty < 20; ty++)
        for (int x = 0; x < 128; x++) {
            const uint8_t byte = buf[ty * 128 + x];
            for (int bit = 0; bit < 8; bit++) out[(ty * 8 + bit) * 128 + x] = g_grvPal[colPixel(x, ty * 8 + bit, (byte >> bit) & 1)] & 0xFFFFFF;
        }
}
// The chain's LEDs as coded (r, g, b each; the board shows (g, b, r): tools/grvsim.py's seen(), as grvanim.py)
GRV_API int grv_leds(uint8_t* out) {
    for (int i = 0; i < NUM_LEDS; i++) { out[i * 3] = g_simLeds[i].r; out[i * 3 + 1] = g_simLeds[i].g; out[i * 3 + 2] = g_simLeds[i].b; }
    return NUM_LEDS;
}
// The controls
GRV_API void  grv_pad(int r, int c, int down) { hwv2InPad(r, c, down != 0); }
GRV_API void  grv_fn(int f, int down) { hwv2InFn(f, down != 0); }
GRV_API void  grv_button(int b, int down) { hwv2InButton(b, down != 0); }   // 0 PLAY, 1..3 B1..B3
GRV_API void  grv_knob(int k, float v) { hwv2InKnob(k, v < 0 ? 0 : v > 1 ? 1 : v); }   // 0 VOLUME, 1..4 K1..K4, 5..7 R1..R3
GRV_API float grv_knob_pos(int k) { return hwv2KnobPos(k); }
GRV_API void  grv_enc(int e, int detents) { hwv2InEncDetents(e, detents); }
GRV_API void  grv_enc_push(int e, int down) { hwv2InEncPush(e, down != 0); }
GRV_API int   grv_enc_total(int e) { return hwv2EncTotal(e); }
GRV_API void  grv_joy(float x, float y, int click) { g_simJoyX = x; g_simJoyY = y; g_simJoySW = click != 0; }
GRV_API void  grv_release_all() { hwv2InReleaseAll(); g_simJoyX = g_simJoyY = 0; g_simJoySW = false; }
// What is held (drawn as held)
GRV_API int grv_pad_held(int r, int c) { return hwv2PadHeld(r, c) ? 1 : 0; }
GRV_API int grv_fn_held(int f) { return hwv2FnHeld(f) ? 1 : 0; }
GRV_API int grv_button_held(int b) { return hwv2ButtonHeld(b) ? 1 : 0; }
GRV_API int grv_enc_push_held(int e) { return hwv2EncPushHeld(e) ? 1 : 0; }

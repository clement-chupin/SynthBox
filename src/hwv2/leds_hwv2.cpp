// HWV2's LEDs (the board and the simulator): which LED of the chain is under which key of the virtual grid, and the LEDs the first board
// did not have (the function row, the pots', the VU meter). Moved from src/Leds.cpp for phase 1b (structure/HWV2_PLAN.md).
#ifdef GRVEP_HWV2
#include <Arduino.h>
#include "Leds.h"
#include "board_hwv2.h"
#include "grv_color.h"

// HWV2: the chain's LED under each key, rows from the top (the function row first, then the 4 x 4), from the friend's hwv2_leds.cpp.
static const int8_t kHwv2KeyLeds[5][4] = {
    {12, 13, 14, 15},
    {22, 21, 20, 19},
    {23, 24, 25, 26},
    {30, 29, 28, 27},
    {31, 32, 33, 34},
};
// x = (4 - row) * 8 + (7 - col) of the virtual grid (row 4 = the old function buttons, rows 3..0 the note rows from the top). A key the 4 x 4
// does not show (the other page, or an old function button: HWV2's buttons have no LED) lands on leds[NUM_LEDS], which no LED shows.
int crdToIdx(int x, int y)
{
    (void)y;
    if (x < 0 || x >= KBD_GRID_IDX) return NUM_LEDS;
    const int row = 4 - x / 8, col = 7 - x % 8;
    int r, c;
    if (row >= 4 || !hwv2GridToPad(row, col, &r, &c)) return NUM_LEDS;
    return kHwv2KeyLeds[1 + r][c];
}

int audio_out_peak();
// A colour as it is SEEN (the strip's BGR order shows code (r, g, b) as (g, b, r): see setup_leds()).
static inline CRGB seen(uint8_t r, uint8_t g, uint8_t b) { return CRGB(b, r, g); }
// The function row shows the page (F1 page A, F2 page B), the pots their values (K1-K4 amber, the volume white, R1-R3 off while free),
// the VU meter the output (green, orange, red; the friend's thresholds: -36, -24, -15, -9, -4, -1 dBFS).
void hwv2LedsBoard(const float* kv, uint8_t caught)
{
    // F1..F4 = B1..B4 (play, rec, FX, pattern): each its colour, dim, bright while held
    static const uint8_t kFn[4][3] = {{0, 255, 60}, {255, 40, 40}, {60, 120, 255}, {255, 200, 0}};
    for (int f = 0; f < 4; f++) {
        const float b = hwv2FnHeld(f) ? 0.8f : 0.06f;
        leds[12 + f] = seen((uint8_t)(kFn[f][0] * b), (uint8_t)(kFn[f][1] * b), (uint8_t)(kFn[f][2] * b));
    }
    static const int kKnobLed[HWV2_KNOBS] = {4, 3, 2, 1, 0, 18, 16, 17};   // VOLUME, K1..K4, R1..R3
    for (int k = 0; k < HWV2_KNOBS; k++) {
        const float v = kv ? kv[k] : -1.0f;
        if (v < 0 && !((g_hwv2KnobRgbMask >> k) & 1)) { leds[kKnobLed[k]] = CRGB::Black; continue; }
        // caught: 30..210 with the value; not yet: a dim glow (the knob does nothing until it reaches its value)
        float b = ((caught >> k) & 1 ? (30 + 180 * (v > 1 ? 1 : v)) / 255.0f : 6 / 255.0f) * g_grvKnobLedMul;
        if (b > 1.0f) b = 1.0f;
        uint32_t c = kGrvPalette[kGrvKnobCol[k]];   // the knob's colour, as the screen shows what it changes (include/grv_color.h)
        if ((g_hwv2KnobRgbMask >> k) & 1) {         // the mode's own (NOISE: the screen's colours), bright, dimmer until caught
            c = g_hwv2KnobRgb[k];
            b = ((caught >> k) & 1 ? 0.9f : 0.3f) * g_grvKnobLedMul;
            if (b > 1.0f) b = 1.0f;
        }
        leds[kKnobLed[k]] = seen((uint8_t)(((c >> 16) & 255) * b), (uint8_t)(((c >> 8) & 255) * b), (uint8_t)((c & 255) * b));
    }
    static float level = 0;
    static uint32_t lastMs = 0;
    const uint32_t now = millis();
    if (now - lastMs >= 20) { lastMs = now; level *= 0.93f; }
    const int pk = audio_out_peak();
    if (pk > level) level = (float)pk;
    static const int kThr[6] = {519, 2063, 5827, 11627, 20674, 29204};
    static const CRGB kVu[6] = {seen(0, 128, 0), seen(0, 128, 0), seen(0, 128, 0), seen(128, 50, 0), seen(128, 50, 0), seen(128, 0, 0)};
    for (int i = 0; i < 6; i++) leds[10 - i] = level >= kThr[i] ? kVu[i] : CRGB::Black;   // LED 10 = the bottom of the meter
    leds[11] = CRGB::Black;
}
#endif

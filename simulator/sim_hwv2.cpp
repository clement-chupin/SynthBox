// sim_hwv2.cpp — the simulator built as HWV2 (phase 1b of structure/HWV2_PLAN.md): replaces sim_keyboard.cpp. The mapping itself
// (the page, the virtual grid, the encoders, the knobs) is the board's own, src/hwv2/hwv2_map.cpp; this file is the board's scan task's
// stand-in: the window (sim_window_hwv2.cpp) and the test runner (sim_test.cpp's hw* verbs) call hwv2In*() as the scan task would.
#include "../include/keyboard.h"
#include "../include/board_hwv2.h"
#include "sim_state.h"
#include <cstdlib>

extern "C" int16_t output_ring[];   // audio_out_miniaudio.c: what just played (interleaved stereo)
#define SIM_OUTPUT_RING_LENGTH 2048

void setupKeyboard() {
    // A battery at 7.4 V (2 cells), as the scan task reads it on mux channel 7 (3300 mV = 11.065 V): main.cpp's power check sees one
    hwv2InBattery(2740, (uint16_t)(7.4f * 3300.0f / 11.065f));
    for (int k = 0; k < HWV2_KNOBS; k++) hwv2InKnob(k, 0.5f);
    hwv2InKnob(0, 0.5916f);         // VOLUME at unity (2 x pos^2 = 0.7, kVolUnity): the master volume is always the knob's (main.cpp's hwv2PotsToAccum())
}
void pollKeyboard() {}
void recoverKeyboard() {}
uint8_t readTcaGpios() { return 0; }
void kbdGetStats(uint32_t& n, uint32_t& maxMs) { n = 0; maxMs = 0; }

// A key of the virtual grid, as the first board's simulator gives it (sim_state.h)
void simKeyPress(uint8_t row, uint8_t col, bool pressed) { hwv2SetKey(row, col, pressed); }

// The output's peak since the last call (the VU meter, src/hwv2/leds_hwv2.cpp), from what the sound card was given (the test runner
// renders offline, without the ring: 0 there).
int g_simTestPeak = 0;   // the test runner's blocks since the last call (sim_test.cpp's step(): it renders offline, the ring stays empty)
int audio_out_peak() {
    int pk = g_simTestPeak;
    g_simTestPeak = 0;
    for (int i = 0; i < SIM_OUTPUT_RING_LENGTH; i++) { const int v = abs((int)output_ring[i]); if (v > pk) pk = v; }
    return pk;
}

#pragma once
// MODE_BAUD's presets: Baud Girl's FM-1+VA "Virtual Analog pack" (presets 113..128 on the FM-1), as the Device Manager
// publishes it (https://baudgirl.com/fm1/presets/fm1-va-presets.syx), decoded with tools/baudgirl_va_decode.py.
// Values are the preset's own (0..100 unless noted). Read with certainty: the name, Waveform (record byte 19), Super
// (20), Detune (21), Drift (22), Cutoff (23), Mono (58), the amplitude envelope (operator 6's DX7 EG: rates R1..R4,
// levels L1..L4), Level (operator 6's output level, 0..99) and Velocity to Level (0..7). A record byte with bit 7
// set is a filter / oscillator row the preset sets; one without is unset (the filter Off when Cutoff is unset).
// GrvEP's own reading, not published (Baud Girl's firmware is closed): bytes 24..26 = Resonance, Envelope, Type,
// 45..51 = Sub, Noise, Decay, PWM, Velocity, Key Tracking, Shape. Only SUPERSAW and ACID 303 set those rows.
// The presets' effects (reverb, delay, chorus...) are not carried: MODE_BAUD plays through GrvEP's own FX chain.
#include <stdint.h>

typedef struct {
    const char *name;
    uint8_t wave;                     // 1 Sine, 2 Saw, 3 Tri, 4 Square
    uint8_t super, detune, drift, sub, noise, pwm;
    int8_t  cut;                      // 0..100 (20 Hz .. 20 kHz), -1 = the filter Off
    uint8_t res, type, fenv, fdec, shape, vel, ktr;   // type: 0 LP12, 1 LP24, 2 BP, 3 HP; ktr 0 / 33 / 67 / 100
    uint8_t rate[4], level[4];        // amplitude envelope (DX7 EG, 0..99)
    uint8_t out, vsens, mono;         // Level 0..99, Velocity to Level 0..7, Mono
} baud_preset_t;

static const baud_preset_t BAUD_PRESETS[] = {
    {"SUPERSAW", 2, 78, 62, 0, 0, 0, 0, 72, 25, 1, 0, 40, 0, 0, 0, {99, 62, 38, 52}, {99, 92, 84, 0}, 85, 0, 0},
    {"ACID 303", 2, 0, 50, 0, 0, 0, 0, 20, 88, 1, 55, 60, 70, 100, 0, {99, 40, 30, 80}, {99, 80, 0, 0}, 89, 3, 1},
    {"SQR LEAD", 4, 34, 30, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 70, 52, 60}, {99, 90, 80, 0}, 89, 0, 0},
    {"SINE SUB", 1, 0, 50, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 55, 40, 70}, {99, 94, 88, 0}, 82, 0, 0},
    {"GLASS", 1, 58, 70, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {92, 48, 34, 46}, {99, 80, 62, 0}, 81, 0, 0},
    {"SAW BASS", 2, 22, 26, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 78, 58, 66}, {99, 86, 70, 0}, 99, 3, 0},
    {"WIDE BRASS", 2, 88, 72, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {70, 52, 40, 50}, {99, 90, 82, 0}, 80, 0, 0},
    {"SOFT KEYS", 3, 44, 38, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {86, 56, 42, 58}, {99, 84, 68, 0}, 99, 0, 0},
    {"BUZZ ORGAN", 4, 72, 56, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 82, 74, 44}, {99, 96, 94, 0}, 73, 0, 0},
    {"SWEEP PAD", 2, 92, 84, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {30, 34, 28, 34}, {99, 86, 74, 0}, 69, 0, 0},
    {"HARD SYNC", 4, 18, 16, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 90, 66, 72}, {99, 82, 60, 0}, 99, 1, 0},
    {"AIR", 1, 84, 90, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {26, 30, 26, 30}, {99, 78, 66, 0}, 73, 0, 0},
    {"PLUCK", 2, 48, 40, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 92, 70, 78}, {99, 70, 40, 0}, 99, 2, 0},
    {"FAT FIFTHS", 2, 82, 78, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {88, 58, 44, 52}, {99, 88, 78, 0}, 85, 1, 0},
    {"BELL TONE", 1, 40, 64, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 44, 30, 40}, {99, 74, 52, 0}, 81, 0, 0},
    {"DEEP DRONE", 3, 70, 52, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {24, 26, 22, 28}, {99, 92, 88, 0}, 72, 1, 0},
};
#define BAUD_PRESET_COUNT ((int)(sizeof BAUD_PRESETS / sizeof BAUD_PRESETS[0]))

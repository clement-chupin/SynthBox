// SERUM's parameters (GrvEP, 2026-12-22): shared by its engine (src/serum_dsp.inc, the audio thread) and its mode
// (src/modes/serum.inc, the UI). Every value is a 0..1 float (a knob's travel); the engine maps it. 11 pages of 4 = K1-K4.
#pragma once
#include <stdint.h>

enum SeParam : uint8_t {
    // SON: the four that matter most
    SE_FM, SE_TABLE, SE_CUT, SE_RESO,
    // OPERATEURS: the algorithm, op 4's feedback, ops 2-3's ratios (op 1 is the carrier at 1)
    SE_ALGO, SE_FB, SE_RAT2, SE_RAT3,
    // OPERATEURS 2: op 4's ratio, ops 2-4's levels (a modulator's: its index; a carrier's: its mix)
    SE_RAT4, SE_LVL2, SE_LVL3, SE_LVL4,
    // TABLES: each operator's wavetable position (0 SINE .. 7 METAL, between two tables a morph)
    SE_WT1, SE_WT2, SE_WT3, SE_WT4,
    // FILTRE
    SE_FTYPE, SE_DRIVE, SE_FENV, SE_KEYTRK,
    // AMPLI (envelope 1)
    SE_A1, SE_D1, SE_S1, SE_R1,
    // ENV 2 (the modulation envelope)
    SE_A2, SE_D2, SE_S2, SE_R2,
    // LFO (shared by the voices, free or on the tempo)
    SE_L1RATE, SE_L1SHAPE, SE_L2RATE, SE_L2SHAPE,
    // MATRICE A / B: bipolar amounts (0.5 = none)
    SE_E2FM, SE_E2WT, SE_L1FM, SE_L1WT,
    SE_L1PIT, SE_L2CUT, SE_L2FM, SE_VELFM,
    // JEU
    SE_MONO, SE_GLIDE, SE_DETUNE, SE_LEVEL,
    SE_NP
};
#define SE_PAGES (SE_NP / 4)

#define SE_ALGOS 8
#define SE_FTYPES 4          // LP BP HP OFF
#define SE_LFO_SHAPES 6      // SIN TRI DENT CARRE HASARD LISSE
#define SE_LFO_RATES 16
#define SE_RATIOS 20
// The operators' ratios (non-integer ones for the metallic sounds)
static const float kSeRatio[SE_RATIOS] = {0.25f, 0.5f, 0.75f, 1.0f, 1.41f, 1.5f, 2.0f, 2.5f, 2.76f, 3.0f,
                                          3.5f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 11.0f, 13.0f, 16.0f};
// The LFOs' rates: 9 on the tempo (in beats a cycle, negative), then free (Hz)
static const float kSeLfoRate[SE_LFO_RATES] = {-32.0f, -16.0f, -8.0f, -4.0f, -2.0f, -1.0f, -0.5f, -0.25f, -0.125f,
                                               0.1f, 0.3f, 1.0f, 2.0f, 4.0f, 8.0f, 16.0f};
static inline int seEnumOf(float v, int n) { int i = (int)(v * (float)n); return i < 0 ? 0 : (i >= n ? n - 1 : i); }
static constexpr inline float seEnumNorm(int i, int n) { return ((float)i + 0.5f) / (float)n; }

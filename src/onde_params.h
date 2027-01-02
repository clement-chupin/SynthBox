// ONDE's parameters (GrvEP, 2026-12-31): shared by its engine (src/onde_dsp.inc, the audio thread), its mode and its screen
// (src/modes/onde.inc). Every value is a 0..1 float (a knob's travel). 4 a module = K1-K4.
#pragma once
#include <stdint.h>
enum OdParam : uint8_t {
    OD_SHAPE, OD_WARP, OD_PW, OD_OCT,              // OSC 1: triangle > saw > square > pulse; the phase bent; the pulse's width; its octave
    OD_SHAPE2, OD_INT, OD_DET, OD_MIX,             // OSC 2: its shape, its interval, its detune, osc 1 <> osc 2
    OD_SYNC, OD_FM, OD_RING, OD_NOISE,             // MELANGE: osc 2 synced to osc 1, osc 1 into osc 2's pitch (linear FM), the ring, the noise
    OD_FOLD, OD_BIAS, OD_CURVE, OD_E2FOLD,         // PLI: how many folds, the offset, the curve folded on, the envelope on the fold
    OD_CUT, OD_RESO, OD_E2CUT, OD_HPF,             // FILTRE: the 24 dB ladder, the envelope on it, the 6 dB high-pass
    OD_A, OD_D, OD_S, OD_R,                        // ENVELOPPE
    OD_MSHAPE, OD_MRATE, OD_M2PIT, OD_M2CUT,       // MODULATION: its shape, its rate, to the pitch / the cutoff
    OD_M2FOLD, OD_M2PW, OD_M2WARP, OD_KEYTRK,      // MOD 2: to the fold, the width, the warp; the cutoff follows the keys
    OD_MONO, OD_GLIDE, OD_SPRING, OD_LEVEL,        // JEU: mono / 4 voices, the glide, the spring reverb, the level
    OD_NP
};
#define OD_CURVES 8        // the wavetables of SERUM (src/serum_tables.h) read as folding curves: SIN TRI SAW SQR PULS ORG VOX MTL
#define OD_MSHAPES 5       // SIN TRI SAW SQR S&H
#define OD_INTS 49         // -24 .. +24 semitones
#define OD_OCTS 5          // -2 .. +2
static inline int odEnumOf(float v, int n) { int i = (int)(v * (float)n); return i < 0 ? 0 : (i >= n ? n - 1 : i); }
static constexpr inline float odEnumNorm(int i, int n) { return ((float)i + 0.5f) / (float)n; }
// The wave itself, one sample at phase p (0..1): the engine's shapes without their anti-aliasing (the screen's; the engine's is the same law)
static inline float odWarp(float p, float w) {                    // the phase's middle moved: w -1..1
    const float d = 0.5f + 0.47f * w;
    return p < d ? p * 0.5f / d : 0.5f + (p - d) * 0.5f / (1.0f - d);
}
static inline float odShape(float p, float sh, float pw) {
    const float tri = p < 0.25f ? 4.0f * p : p < 0.75f ? 2.0f - 4.0f * p : 4.0f * p - 4.0f;
    const float saw = p < 0.5f ? 2.0f * p : 2.0f * p - 2.0f;      // (rises through 0 at p = 0, as the triangle)
    const float sq = p < pw ? 1.0f : -1.0f;
    const float s = sh * 2.0f;
    return s < 1.0f ? tri + (saw - tri) * s : saw + (sq - saw) * (s - 1.0f);
}
static inline float odFoldGain(float f) { return 0.25f * (1.0f + 11.0f * f * f); }   // cycles of the curve crossed by a full-scale wave / 2

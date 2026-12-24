# src/serum_dsp.inc

src/serum_dsp.inc, lines 45-323, 24 functions.

Calls into: [src/serum_params.h](./src_serum_params_h.md) (7), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (1)

Called from: [src/modes/serum.inc](./src_modes_serum_inc.md) (10), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 45 | `seRand()` |  |  |
| 46 | `seBip(float v)` | a matrix amount: -1..+1 |  |
| 47 | `seCurve(float a)` | finer near 0 |  |
| 48 | `seTime(float v, float lo, float hi)` |  |  |
| 49 | `seClamp(float x, float lo, float hi)` |  |  |
| 53 | `seExp2(float x)` | A wavetable read at a phase (a 32-bit fraction of a cycle: it wraps by itself), the table t0 and the morph tf towards t0 + 1 2^x and tan(x) without libm (its... |  |
| 61 | `seTan(float x)` |  |  |
| 65 | `seWave(uint32_t ph, const float *a, const float *b, float tf)` |  |  |
| 73 | `sePh(float cycles)` | a modulation (cycles, +-128) as a phase offset |  |
| 74 | `seSoftClip(float x)` | a cubic soft clip, flat past +-1.5 (no division) | seClamp |
| 79 | `seStart(uint8_t note, float vel)` |  | load |
| 109 | `seStop(uint8_t note)` |  |  |
| 125 | `seVoiceRender(SeVoice &v, float *L, float *R, int n, const float *ctl, ...)` | One voice over n samples (n a multiple of kSeSub), into L / R (floats) | load, seBip, seClamp, seCurve, seEnumOf, seExp2, sePh, seSoftClip +2 |
| 223 | `seLfoValue(int k, int shape)` | An LFO's value at its phase, its S&H values | metSinT |
| 235 | `serumRender(q15 *outL, q15 *outR, int n)` |  | load, seEnumOf, seLfoValue, seRand, seStart, seStop, seTime, seVoiceRender |
| 304 | `audioSerumNote(uint8_t note, uint8_t vel, bool on)` |  |  |
| 310 | `audioSerumAllOff()` |  |  |
| 316 | `audioSerumSetPatch(const float *p)` |  |  |
| 317 | `audioSerumSetParam(int i, float v)` |  |  |
| 318 | `audioSerumJoy(float bendSemis, float wheel)` |  |  |
| 319 | `audioSerumSounding()` |  | load |
| 320 | `audioSerumSetCap(int n)` |  |  |
| 321 | `audioSerumCap()` |  | load |
| 322 | `audioSerumMaxVoices()` |  |  |

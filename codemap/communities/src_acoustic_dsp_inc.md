# src/acoustic_dsp.inc

src/acoustic_dsp.inc, lines 64-595, 24 functions.

> ACOUSTIC: DRUMS2's realistic drums (2026-12-22, the owner: "un mode DRUMS2, comme DRUMS, mais avec des drums beaucoup plus réalistes que DRUMS qui sonne un peu cheap"; picked: physical synthesis, a mode of its own). GrvEP's own modal synthesis, no sample, no third-party code: a drum is the sum of its body's modes (decaying sines at the inharmonic ratios of a membrane, a bar, a bell...) struck by an exciter (the stick or the beater: a click and a noise burst whose brightness follows the velocity), and what rattles with it (a snare's wires: noise whose level follows the head's energy). Cymbals are noise through resonant band-passes over six detuned squares (their metal), their brightness falling with their level. Each hit varies a little (pitch, level, the strike), as a real hit does; each drum has its place in the stereo (the drummer's view) and a share of a small stereo room (a 4-line...

Calls into: [src/metal_sophie.inc](./src_metal_sophie_inc.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (1)

Called from: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (4), [src/hw_test.cpp](./src_hw_test_cpp.md) (2), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (2), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 64 | `acNoise(uint32_t &s)` |  |  |
| 65 | `acRand(uint32_t &s)` | 0..1 | acNoise |
| 66 | `acSin(float ph)` |  | metSinT |
| 67 | `acDecayMul(float sec)` | -60 dB after sec |  |
| 72 | `acSvfF(float fc)` |  |  |
| 73 | `acSvf(float &L, float &B, float f, float q, float x, int out)` | 0 LP 1 BP 2 HP |  |
| 80 | `acNz(uint32_t &s)` |  | acNoise |
| 83 | `acPan(int model, float tune)` | the stereo place of a drum (the drummer's view: the hats on the left, the ride and the floor tom on the right) |  |
| 97 | `acAddMode(AcVoice *v, float hz, float a, float sec)` |  | acDecayMul |
| 104 | `acCymbal(uint8_t model)` | RIDE, CRASH |  |
| 109 | `acTrigger(const AcVoice &nv)` | (2026-12-22, the board: a hit's setup took up to 550 us on the audio task, 1.4 ms for a step's few hits: its ~14 KB of code and libm's expf / sinf cold in th... | acCymbal, acDecayMul |
| 141 | `acPrepare(AcVoice *v, uint8_t pad, float vel, float tuneOfs, float ...)` | The new voice (any thread: reads the pad's patch, writes only *v and the shared draw g_acRng) | acAddMode, acDecayMul, acNoise, acPan, acRand, acSvfF |
| 302 | `acSoft(float x, float b)` | (2026-12-22, the board: 5-7 voices took 0.70-0.83 of the block) Each voice is rendered over the whole block from a local copy, the model a constant (acBlock<... | acNz, acRand, acSin, acSvf |
| 398 | `acBlockT(AcVoice &g, float *sl, float *sr, float *rin, int n)` |  |  |
| 414 | `acBlock(AcVoice &v, float *sl, float *sr, float *rin, int n)` |  |  |
| 431 | `acRoomEnsure()` | the UI thread (audioAcouSetPad()): never the audio's | heap_caps_malloc |
| 444 | `acousticRender(q15 *L, q15 *R, int n)` | added into L / R | acBlock, acCymbal, acDecayMul, acTrigger, load |
| 551 | `audioAcouSetPad(uint8_t pad, const MachinePatch &p)` | the UI thread | acRoomEnsure, free |
| 575 | `audioAcouHit(uint8_t pad, float velocity, float tuneOfs, float decayMul)` |  | acPrepare |
| 584 | `audioAcouChoke(uint8_t pad, float fadeMs)` |  |  |
| 591 | `audioAcouSetCap(int n)` |  |  |
| 592 | `audioAcouCap()` |  | load |
| 593 | `audioAcouMaxVoices()` |  |  |
| 594 | `audioAcouSounding()` |  | load |

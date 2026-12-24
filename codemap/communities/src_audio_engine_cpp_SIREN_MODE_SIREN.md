# src/audio_engine.cpp § SIREN (MODE_SIREN)

src/audio_engine.cpp, lines 3074-3283, 13 functions.

> A dub siren (2026-11-27, the owner: "un SIREN, qui serait comme un drums, mais avec des FX avec delay et reverb [...] une siren de dub"), after the DIY / open-source ones' common design (a 555 or a microcontroller oscillator, its pitch swept by a slow LFO, a held trigger, a tape / bucket-brigade delay pushed to self-oscillation, a spring reverb), written here: kSirenVoices voices (an oscillator, its pitch = base + LFO x depth + a rise while held, a fall over the release, a linear attack and an exponential release), then the bus's own feedback delay (half rate, its time slewed: turned while it echoes, the echoes bend like a tape's) and a small reverb (Freeverb's comb + all-pass structure, 4 + 2 a side). Its own mixer bus (MIX_SIREN), before the master FX like the other voices. The UI posts a voice's parameters and its gate (audioSirenSet()); the audio thread picks them up at a block's ...

Calls into: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (5), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/modes/siren.inc](./src_modes_siren_inc.md) (10), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/machine_dsp.inc](./src_machine_dsp_inc.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3074 | `sirOsc(uint8_t wave, float t, float dt)` |  | polyBlep |
| 3085 | `sirExp2(float x)` | 2^x without libm (the voices' control step, from the flash: expf / exp2f / cosf cost more than the oscillator), 0.4 cent at most |  |
| 3094 | `sirLfo(SirenVoice &v)` | 0..1 |  |
| 3107 | `sirControl(SirenVoice &v)` | One control step of a voice: its pitch (inc) and level targets for the next kSirenCtl samples. | load, sirExp2, sirLfo |
| 3129 | `sirSync()` |  | load |
| 3145 | `sirClamp(float x)` | (fminf / fmaxf: libm calls here) |  |
| 3150 | `sirenRender(q15 *L, q15 *R, int n)` | The siren's bus into L / R (q15): the voices, the delay, the reverb. | load, sirClamp, sirControl, sirOsc, sirSync, srK |
| 3235 | `sirenAlloc()` | audioInit(), before the arena: the delay line and the reverb's | heap_caps_malloc |
| 3252 | `audioSirenSet(uint8_t voice, const SirenParams &p, bool gate, bool trigger)` |  |  |
| 3260 | `audioSirenJoy(float bendSemis, float lfoMul)` |  |  |
| 3264 | `audioSirenFx(float delayMs, float feedback, float tone, float reverb)` |  |  |
| 3270 | `audioSetQuality(uint8_t q)` |  | metalSetHalfRate, metalSetVoices |
| 3271 | `audioSirenSounding()` |  | load |

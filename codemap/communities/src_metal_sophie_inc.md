# src/metal_sophie.inc

src/metal_sophie.inc, lines 43-435, 21 functions.

> MODE_METAL's sound: SOPHIE, a metallic FM percussion synthesizer, ported from Matt Estela's "Sophie for Schwung" (https://github.com/mestela/schwung-sophie, src/dsp/sophie.c, MIT; its PIPE / BOOM models and smooth feedback come from soejrd/digisophie, MIT). Included by audio_engine.cpp ("METAL" section); the UI side is src/modes/metal.inc. MIT License Copyright (c) 2026 Matt Estela Copyright (c) 2026 digisophie contributors Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [src/modes/metal.inc](./src_modes_metal_inc.md) (3), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (2), [src/machine_dsp.inc](./src_machine_dsp_inc.md) (2), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `metClamp(float x, float lo, float hi)` |  |  |
| 46 | `metRecip(float d)` | GrvEP: 1 / d (d >= 1) without a division (the S3's FPU has none: a software routine a call), a bit-trick guess + 3 Newton steps (relative error < 1e-6 here) |  |
| 53 | `metSoft(float x)` | soft_clip(): x / (1 + /x/) | metRecip |
| 54 | `metSinT(float rad)` | GrvEP: sinf() from the table (any argument above -2^16 rad) |  |
| 61 | `metWrap(float x)` | wrap_phase() |  |
| 66 | `metWrapC(float x)` | wrap_continuous(), GrvEP: no floorf / division (x >= 0 here) |  |
| 70 | `metXor(uint32_t *s)` |  |  |
| 76 | `metNoise(uint32_t *s)` |  | metXor |
| 105 | `metK(float c, bool half)` | GrvEP: a one-pole's per-sample coefficient for a voice at half the rate (the same time constant: 1 - (1 - c)^2) |  |
| 120 | `metAllocate(int pad)` | GrvEP (2026-12-02, the owner: "un kick avec un gros delay [...] si je le joue 4 fois de suite, ça fait un gros grésillement"): a pad hit again takes its own ... | load |
| 131 | `metTrigger(int pad_index, int note, float vel, float tuneOfs, float ...)` | trigger_voice() | load, metAllocate, metClamp, metNoise, metSoft, metXor |
| 183 | `metControl(MetVoice *v)` | GrvEP: render_voice()'s slowly moving values, every kMetCtl samples | metClamp, metSinT |
| 224 | `metRenderVoice(MetVoice *v, int16_t *dly)` | render_voice() | metClamp, metControl, metK, metNoise, metSinT, metSoft, metWrap, metWrapC |
| 369 | `metalRender(q15 *L, q15 *R, int n)` |  | load, metRenderVoice, metTrigger |
| 399 | `metalRate()` | The rate's coefficients (audioInit(), and at a change of rate: GrvEP's ECO, every voice stopped) |  |
| 412 | `metalAlloc()` | audioInit(), before the arena: the voices' Ring delays (~18 KB) and the sine table | heap_caps_malloc, metalRate |
| 424 | `audioMetalSetPad(uint8_t pad, const MetalPatch &p)` |  |  |
| 425 | `audioMetalHit(uint8_t pad, float velocity, float tuneOfs, float decayMul)` |  |  |
| 432 | `metalSetHalfRate(bool half)` |  |  |
| 433 | `metalSetVoices(int n)` |  |  |
| 434 | `audioMetalSounding()` |  | load |

# src/metal_sophie.inc

src/metal_sophie.inc, lines 43-518, 30 functions.

> MODE_METAL's sound: SOPHIE, a metallic FM percussion synthesizer, ported from Matt Estela's "Sophie for Schwung" (https://github.com/mestela/schwung-sophie, src/dsp/sophie.c, MIT; its PIPE / BOOM models and smooth feedback come from soejrd/digisophie, MIT). Included by audio_engine.cpp ("METAL" section); the UI side is src/modes/metal.inc. MIT License Copyright (c) 2026 Matt Estela Copyright (c) 2026 digisophie contributors Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/modes/mpc.inc](./src_modes_mpc_inc.md) (9), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (8), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (4), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (2), [src/machine_dsp.inc](./src_machine_dsp_inc.md) (2), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (2), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (2), [src/acoustic_dsp.inc](./src_acoustic_dsp_inc.md) (1), [src/serum_dsp.inc](./src_serum_dsp_inc.md) (1)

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
| 110 | `metK(float c, bool half)` | GrvEP: a one-pole's per-sample coefficient for a voice at half the rate (the same time constant: 1 - (1 - c)^2) |  |
| 130 | `metKeep(const MetVoice &v)` | GrvEP (2026-12-02, the owner: "un kick avec un gros delay [...] si je le joue 4 fois de suite, ça fait un gros grésillement"): a pad hit again takes its own ... |  |
| 131 | `metLive(int *weakest)` | the voices sounding and not fading out; *weakest = the least worth keeping of them | metKeep |
| 142 | `metAllocate(int pad)` |  | load, metLive |
| 157 | `metTrigger(int pad_index, int note, float vel, float tuneOfs, float ...)` | trigger_voice() | load, metAllocate, metClamp, metNoise, metSoft, metXor |
| 212 | `metControl(MetVoice *v)` | GrvEP: render_voice()'s slowly moving values, every kMetCtl samples | metClamp, metSinT |
| 253 | `metRenderVoice(MetVoice *v, int16_t *dly)` | render_voice() | metClamp, metControl, metK, metNoise, metSinT, metSoft, metWrap, metWrapC |
| 399 | `metalRender(q15 *L, q15 *R, int n)` |  | load, metClamp, metLive, metRenderVoice, metTrigger |
| 448 | `metalRate()` | The rate's coefficients (audioInit(), and at a change of rate: GrvEP's ECO, every voice stopped) |  |
| 461 | `metPsram(size_t bytes)` | PSRAM, else internal RAM; zeroed |  |
| 469 | `metalAlloc()` | audioInit(), before the arena: the voices' Ring delays (~18 KB), the sine table, the pads' patches | heap_caps_malloc, metPsram, metalRate |
| 483 | `audioMetalSetPad(uint8_t pad, const MetalPatch &p)` |  |  |
| 487 | `audioMetalSetPadHold(uint8_t pad, float sus, float sec, bool keep)` | GrvEP: a pad that holds (MPC's open charley, the owner: "allonge la HAT tant que la touche est tenue"): its voices' level stops at `sus` (0 = off), then fade... |  |
| 493 | `audioMetalHit(uint8_t pad, float velocity, float tuneOfs, float decayMul)` |  |  |
| 500 | `audioMetalChoke(uint8_t pad, float fadeMs)` |  |  |
| 507 | `metalSetHalfRate(bool half)` |  |  |
| 508 | `metalSetCap(int n)` |  |  |
| 509 | `metalCap()` |  | load |
| 510 | `metalMaxVoices()` |  | load |
| 511 | `metalSetVoices(int n)` |  |  |
| 512 | `audioMetalSounding()` |  | load |
| 513 | `audioMetalPadAmp(uint8_t pad)` | GrvEP (tests): the loudest envelope of the voices sounding engine pad `pad` (0: none) |  |

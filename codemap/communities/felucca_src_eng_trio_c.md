# felucca/src/eng_trio.c

felucca/src/eng_trio.c, lines 68-374, 8 functions (vendored: keep changes minimal and marked).

> SPDX-License-Identifier: MIT Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */ TRIO: three oscillators with ring modulation and hard sync into a 12 dB/oct multimode filter, in the style of the sound chips of early 8-bit home computers. Felucca's own design. Oscillators: triangle, saw, pulse (PW), pitched noise (a new random value 16 times a cycle) and two combined waves (saw AND triangle, pulse AND saw: the bitwise AND of the 16-bit waves, as such chips mix two waveforms). WAVE picks one of 16 sets: the three waves, their

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (15), [engine/dsp/osc.h](./engine_dsp_osc_h.md) (3), [felucca/src/fe_tables.h](./felucca_src_fe_tables_h.md) (1), [felucca/src/fe_tables_16k.h](./felucca_src_fe_tables_16k_h.md) (1), [felucca/src/fe_tables_32k.h](./felucca_src_fe_tables_32k_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 68 | `trio_blep(int32_t j, int32_t x, int32_t g, int32_t *cr)` |  |  |
| 76 | `trio_frac(uint32_t past, uint32_t inc)` |  |  |
| 94 | `trio_st(uint32_t ph)` |  |  |
| 95 | `trio_ps(uint32_t ph, const trio_pw_t *q)` |  |  |
| 101 | `trio_naive(uint32_t w, uint32_t ph, const trio_pw_t *q)` |  | noise32, osc_tri, trio_blep, trio_frac, trio_ps, trio_st |
| 247 | `trio_inc(int32_t pitch16, int32_t semi, int32_t ct, int32_t fine)` |  | cents_inc |
| 252 | `trio_note_on(track_t *t, voice_t *v)` |  |  |
| 267 | `trio_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` |  | clamp, noise32, pitch_inc, shl, soft_knee, trio_inc, voice_amp |

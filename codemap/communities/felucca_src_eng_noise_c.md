# felucca/src/eng_noise.c

felucca/src/eng_noise.c, lines 45-274, 5 functions (vendored: keep changes minimal and marked).

> SPDX-License-Identifier: MIT Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */ NOISE: from analog-style noise to shift-register noise, through a resonant filter. MODE picks the source: ANLG  xorshift white noise, plus random impulses (DENS: their density, 0 = none) DUST  the impulses only: crackle, drops (through a resonant filter) LFSR  a long shift register (LEN: 23 down to 7 bits) clocked CLK semitones above the key

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (18), [felucca/src/fe_tables.h](./felucca_src_fe_tables_h.md) (1), [felucca/src/fe_tables_16k.h](./felucca_src_fe_tables_16k_h.md) (1), [felucca/src/fe_tables_32k.h](./felucca_src_fe_tables_32k_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 45 | `noise_desc(const track_t *t, uint32_t k)` |  |  |
| 58 | `noise_inc(int32_t p)` |  | clamp, pitch_inc |
| 69 | `isqrt32(uint32_t x)` |  |  |
| 86 | `noise_note_on(track_t *t, voice_t *v)` |  |  |
| 99 | `noise_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` |  | clamp, isqrt32, mul_wrap, mulq15, noise32, noise_inc, shl, soft_knee +1 |

# felucca/src/dsp.c

felucca/src/dsp.c, lines 64-212, 18 functions (vendored: keep changes minimal and marked).

> SPDX-License-Identifier: MIT Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */ Shared DSP building blocks for the Felucca engines (all fixed point). Voice output convention: add sample * amp to out[], where a full-scale oscillator at amp = 1.0 (Q15 32767) contributes VOICE_FS. */

Calls into: [felucca/src/fe_tables.h](./felucca_src_fe_tables_h.md) (1), [felucca/src/fe_tables_16k.h](./felucca_src_fe_tables_16k_h.md) (1), [felucca/src/fe_tables_32k.h](./felucca_src_fe_tables_32k_h.md) (1)

Called from: [felucca/src/eng_analog.c](./felucca_src_eng_analog_c.md) (35), [src/baud_va.inc](./src_baud_va_inc.md) (19), [felucca/src/eng_noise.c](./felucca_src_eng_noise_c.md) (18), [felucca/src/eng_trio.c](./felucca_src_eng_trio_c.md) (15), [felucca/src/eng_wheel.c](./felucca_src_eng_wheel_c.md) (14), [felucca/src/eng_phase.c](./felucca_src_eng_phase_c.md) (10), [felucca/src/eng_lofi.c](./felucca_src_eng_lofi_c.md) (7), [src/felucca_host.c](./src_felucca_host_c.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 64 | `mulq15(int32_t a, int32_t b)` |  |  |
| 66 | `mulq16(int32_t a, uint32_t k)` |  |  |
| 70 | `clamp(int32_t v, int32_t lo, int32_t hi)` |  |  |
| 74 | `mul_wrap(int32_t a, int32_t b)` |  |  |
| 75 | `shl(int32_t x, uint32_t n)` |  |  |
| 78 | `sine_i(uint32_t ph)` |  |  |
| 84 | `osc_sine(uint32_t ph)` |  | sine_i |
| 87 | `blep(uint32_t ph, uint32_t inc)` |  |  |
| 104 | `osc_saw(uint32_t ph, uint32_t inc)` |  | blep |
| 109 | `osc_pulse(uint32_t ph, uint32_t inc, uint32_t pw)` |  | osc_saw |
| 114 | `osc_tri(uint32_t ph)` |  |  |
| 122 | `softclip(int32_t x)` |  |  |
| 133 | `noise32(int32_t *st)` |  | clamp |
| 164 | `tsvf_lp(const tsvf_t *c, int32_t in, int32_t *ic1, int32_t *ic2)` |  | clamp |
| 181 | `amp_at(const vmod_t *m, uint32_t i)` |  |  |
| 189 | `voice_amp(int32_t s, const vmod_t *m, uint32_t i)` |  | amp_at, mulq15 |
| 195 | `soft_knee(int32_t y, int32_t k)` |  | softclip |
| 206 | `cents_inc(int32_t pitch16, int32_t ct, int32_t fine)` |  | clamp, pitch_inc |

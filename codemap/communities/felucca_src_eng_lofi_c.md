# felucca/src/eng_lofi.c

felucca/src/eng_lofi.c, lines 50-242, 5 functions (vendored: keep changes minimal and marked).

> SPDX-License-Identifier: MIT Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */ Chip voice: pulse/triangle/saw/noise/wave RAM, quantised amplitude and a held (downsampled) output; SWEEP bends the pitch down after note-on. WAVE = WRAM plays a 32-sample, 4-bit wave table, read step-wise (no interpolation); DUTY then picks one of 16 built-in tables (DUTY / 8, shown as "WAV#" with its name). CHIP = STEP: a 4-bit stepped volume envelope with a frame-clock divider replaces the

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (7), [felucca/src/fe_tables.h](./felucca_src_fe_tables_h.md) (1), [felucca/src/fe_tables_16k.h](./felucca_src_fe_tables_16k_h.md) (1), [felucca/src/fe_tables_32k.h](./felucca_src_fe_tables_32k_h.md) (1), [engine/dsp/osc.h](./engine_dsp_osc_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 50 | `lofi_desc(const track_t *t, uint32_t k)` |  |  |
| 65 | `step_period(int32_t b)` |  |  |
| 67 | `lofi_note_on(track_t *t, voice_t *v)` |  | step_period |
| 83 | `lofi_amp(track_t *t, voice_t *v, int32_t adsr)` |  | step_period |
| 119 | `lofi_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` |  | clamp, mulq15, osc_sine, osc_tri, pitch_inc, shl, voice_amp |

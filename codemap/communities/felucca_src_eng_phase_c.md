# felucca/src/eng_phase.c

felucca/src/eng_phase.c, lines 31-296, 6 functions (vendored: keep changes minimal and marked).

> SPDX-License-Identifier: MIT Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */ PHASE: phase distortion. Felucca's own design. Waveforms: a -cos table read through a bent phase whose bend is DCW (SAW, SQR, PLS, DSIN, SPLS), or a sine windowed by a saw, a triangle or a trapezoid whose pitch rises with DCW (RSAW, RTRI, RTRP). WAVE2 alternates with WAVE every other cycle. A second line (DTN) can be mixed or ring-modulated; SUB adds a sine an octave down. ENV moves DCW with the voice's envelope.

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (10), [felucca/src/fe_tables.h](./felucca_src_fe_tables_h.md) (1), [felucca/src/fe_tables_16k.h](./felucca_src_fe_tables_16k_h.md) (1), [felucca/src/fe_tables_32k.h](./felucca_src_fe_tables_32k_h.md) (1), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 31 | `pd_slope(uint32_t span, uint32_t len)` |  |  |
| 33 | `pd_setup(pd_t *b, uint32_t w, uint32_t dcw)` |  | pd_slope |
| 74 | `pd_wave(const pd_t *b, uint32_t ph)` |  |  |
| 125 | `phase_note_on(track_t *t, voice_t *v)` |  |  |
| 141 | `pd_fold_gain(uint32_t fold, uint32_t inc)` |  | cents_inc, clamp, mulq15, osc_sine, pd_setup, pd_wave, pitch_inc, sine_i +2 |
| 252 | `phase_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` |  |  |

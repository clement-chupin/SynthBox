# felucca/src/eng_analog.c

felucca/src/eng_analog.c, lines 22-238, 4 functions (vendored: keep changes minimal and marked).

> SPDX-License-Identifier: MIT Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */ ANALOG: two band-limited oscillators (saw / square / tri / sine / PWM), noise, drive and a trapezoidal state-variable filter: low-pass, or (1.5, TYPE) band-pass / high-pass. WAVE SYNC and SUB (#104, appended: WAVE 0..4 play as they always did) are two more oscillator pairs (analog_osc_x): SYNC  OSC 2 a saw hard-synced to OSC 1 (a saw): it restarts with OSC 1's every cycle, band-limited at the restart (polyBLEP scaled by the step the restart makes). DTN (shown SYNC) sets OSC 2 above OSC 1, 3/16 semitone a step (127: +23.8 semitones), and the SHP routings sweep it (ENV DEST / LFO DEST SHP, the matrix's SHP: 3/16

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (35), [engine/dsp/osc.h](./engine_dsp_osc_h.md) (10), [felucca/src/fe_tables.h](./felucca_src_fe_tables_h.md) (1), [felucca/src/fe_tables_16k.h](./felucca_src_fe_tables_16k_h.md) (1), [felucca/src/fe_tables_32k.h](./felucca_src_fe_tables_32k_h.md) (1)

Called from: [src/baud_va.inc](./src_baud_va_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 22 | `analog_tap(const tsvf_t *c, int32_t k, int32_t in, int32_t *ic1, int...)` |  | clamp |
| 35 | `analog_desc(const track_t *t, uint32_t k)` |  |  |
| 44 | `analog_note_on(track_t *t, voice_t *v)` |  | analog_tap, blep, cents_inc, clamp, mulq15, noise32, osc_pulse, osc_saw +7 |
| 192 | `analog_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` |  |  |

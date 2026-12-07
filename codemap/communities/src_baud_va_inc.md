# src/baud_va.inc

src/baud_va.inc, lines 33-177, 5 functions.

> MODE_BAUD's Virtual Analog engine: GrvEP's own, written after Baud Girl's FM-1+VA manual (section 5, "Virtual Analog Presets"; the firmware is closed), in the Felucca-Engines' engine_t form so felucca_host.c plays it like the six others, with their DSP helpers (dsp.c: polyBLEP oscillators, Simper's trapezoidal SVF). Included by felucca_host.c after the engines, never compiled alone. Oscillator: Waveform (Sine / Saw / Tri / Square); Super adds six copies around it and Detune spreads them (a supersaw); Drift detunes each note a little (wilder in the top half, as the manual says); Sub a square an octave down; Noise; PWM sweeps the Square's width. Filter: LP12 / LP24 (two SVFs) / BP / HP, Cutoff 20 Hz .. 20 kHz,

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (19), [engine/dsp/osc.h](./engine_dsp_osc_h.md) (4), [felucca/src/eng_analog.c](./felucca_src_eng_analog_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 33 | `va_rate_ms(int r)` |  |  |
| 40 | `va_note_on(track_t *t, voice_t *v)` |  | noise32 |
| 58 | `va_done(track_t *t, voice_t *v)` |  |  |
| 61 | `va_wave(uint32_t ph, uint32_t inc, uint32_t pw)` |  | osc_pulse, osc_saw, osc_sine, osc_tri |
| 71 | `va_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` |  | analog_tap, cents_inc, mulq15, noise32, osc_pulse, sine_i, soft_knee, tsvf_lp +2 |

# engine/dsp/osc.h

engine/dsp/osc.h, lines 14-64, 5 functions (vendored: keep changes minimal and marked).

> Band-limited oscillator waveforms (ADR-015): PolyBLEP for steps (saw, pulse) and PolyBLAMP for slope corners (triangle). `t` is the phase (2^32 = one cycle) and `dt` the per-sample increment, both unsigned, so audio-rate pitch modulation just changes dt every sample. Outputs are q15. The correction is a 2-sample-wide polynomial around each discontinuity; the only division happens inside that window (at most twice per cycle).

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (3)

Called from: [felucca/src/eng_analog.c](./felucca_src_eng_analog_c.md) (10), [src/baud_va.inc](./src_baud_va_inc.md) (4), [felucca/src/eng_trio.c](./felucca_src_eng_trio_c.md) (3), [felucca/src/eng_lofi.c](./felucca_src_eng_lofi_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 14 | `blep_q15(uint32_t t, uint32_t dt)` | Residual of a unit-height step at phase 0 (to subtract for a falling step of size 2, add for a rising one), Q15 in [-1, 0] after the step and [0, 1] before it. |  |
| 29 | `osc_saw(uint32_t t, uint32_t dt)` | Rising saw (-1 .. +1): naive minus the step residual. | blep_q15, sat16 |
| 36 | `osc_pulse(uint32_t t, uint32_t dt, uint32_t pw)` | Pulse with the falling edge at phase `pw` (threshold, 2^32 * duty). | blep_q15, sat16 |
| 43 | `blamp_q15(uint32_t t, uint32_t dt)` | Corner residual (Q15) for a slope change at phase 0: s' * (1-/x/)^3 / 6 where s' is the slope change per sample and x the distance to the corner in samples (... |  |
| 57 | `osc_tri(uint32_t t, uint32_t dt)` | Triangle (+1 at phase 0, -1 at phase 0.5) with corner correction. | blamp_q15, sat16 |

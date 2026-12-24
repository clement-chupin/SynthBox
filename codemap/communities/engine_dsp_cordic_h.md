# engine/dsp/cordic.h

engine/dsp/cordic.h, lines 16-63, 4 functions (vendored: keep changes minimal and marked).

> Vectoring CORDIC: magnitude and phase of a complex bin with shifts and adds only (no multiply, no divide, no atan2): about 6 cycles per iteration. Phase is a uint32 turn fraction (2^32 = 2 pi), the same unit as the oscillator phase, so it feeds sine() directly and phase differences wrap for free.

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (2), [engine/dsp/phase.h](./engine_dsp_phase_h.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16 | `cordic_polar(int32_t x, int32_t y, uint32_t &phase, uint32_t &mag)` | x, y: int16-range components. |  |
| 37 | `cordic_bins_scratch()` | cordic_polar of bins 0..n-1 (n <= 260): fn(k, phase, mag) for each, the same values. |  |
| 39 | `cordic_polar_bins(const int16_t *re, const int16_t *im, int n, Fn &&fn)` |  | cordic_bins_scratch, cordic_polar |
| 56 | `polar_to_rect(uint32_t mag, uint32_t phase, int16_t &re, int16_t &im)` | Inverse: mag * (cos phase, sin phase), saturated to int16. | sat16, sine |

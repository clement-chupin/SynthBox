# engine/dsp/interp.h

engine/dsp/interp.h, lines 10-34, 2 functions (vendored: keep changes minimal and marked).

> Interpolation for q15 samples. `frac` is an unsigned 16-bit fraction (0..65535 = 0..1). Used by delay lines, wavetables and the sampler.

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10 | `lerp15(q15 a, q15 b, uint32_t frac)` | Linear: a + (b - a) * frac |  |
| 19 | `hermite15(q15 y0, q15 y1, q15 y2, q15 y3, uint32_t frac)` | 4-point, 3rd-order Hermite between y1 and y2 (y0, y3 are the neighbours). | sat16 |

# engine/dsp/util.h

engine/dsp/util.h, lines 43-54, 2 functions (vendored: keep changes minimal and marked).

> Small audio utilities: noise, DC blocker, soft clipper.

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `softclip15(q15 x)` | Cubic soft clipper y = 1.5 x - 0.5 x^3 on [-1, 1], flat (unity limit) outside. | sat16 |
| 51 | `hardclip15(int32_t x)` | Clamp to the q15 range (a "hard clip" on a wider accumulator). | sat16 |

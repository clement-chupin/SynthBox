# engine/dsp/block.h

engine/dsp/block.h, lines 13-119, 22 functions (vendored: keep changes minimal and marked).

> Block (vector) kernels on q15 buffers. Portable reference implementations: the loops are written so that a platform layer can later replace them with SIMD (ESP32-S3 PIE / esp-dsp) behind the same names. All buffers are kBlock frames unless `n` is given. dst may alias a source (in-place is allowed).

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (7)

Called from: [engine/core/engine.cpp](./engine_core_engine_cpp.md) (10)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `pairs_ok(const void *p, int n)` | dst[0 .. n) = v: two samples a 32-bit store when dst is 4-byte aligned (the plan's blocks are: 16), else one at a time. |  |
| 14 | `q15_pair(q15 v)` |  |  |
| 15 | `block_fill(q15 *dst, q15 v, int n = kBlock)` |  | pairs_ok, q15_pair |
| 24 | `block_clear(q15 *dst, int n = kBlock)` |  | block_fill |
| 25 | `block_copy(q15 *dst, const q15 *src, int n = kBlock)` |  |  |
| 27 | `block_add(q15 *dst, const q15 *a, const q15 *b, int n = kBlock)` |  | add15 |
| 28 | `block_mul(q15 *dst, const q15 *a, const q15 *b, int n = kBlock)` |  | mul15 |
| 31 | `block_acc(q15 *dst, const q15 *src, int n = kBlock)` | dst += src (mixing bus accumulate) | add15 |
| 34 | `block_gain(q15 *dst, const q15 *src, q15 g, int n = kBlock)` | dst = src * g (constant gain, q15) | mul15 |
| 37 | `block_mac(q15 *dst, const q15 *src, q15 g, int n = kBlock)` | dst += src * g | add15, mul15 |
| 46 | `q15_to_f_c(q15 x)` | The two signal types (ADR-050 step 2, module.h Sig): float = q15 / 32768. |  |
| 47 | `f_to_q15_c(float x)` |  |  |
| 57 | `q15_to_f(q15 x)` |  |  |
| 63 | `f_to_q15(float x)` | (ROUND.S gives full scale for NaN: OEQ.S / MOVF make it 0, as the portable one) |  |
| 71 | `block_q15_to_f(float *dst, const q15 *src, int n = kBlock)` | The blocks, each loop whole in assembly: the zero-overhead LOOP (the compiler gives it up around an inline instruction), 5 and 8 instructions a sample. |  |
| 85 | `block_f_to_q15(q15 *dst, const float *src, int n = kBlock)` |  |  |
| 104 | `q15_to_f(q15 x)` |  | q15_to_f_c |
| 105 | `f_to_q15(float x)` |  | f_to_q15_c |
| 106 | `block_q15_to_f(float *dst, const q15 *src, int n = kBlock)` |  | q15_to_f |
| 107 | `block_f_to_q15(q15 *dst, const float *src, int n = kBlock)` |  | f_to_q15 |
| 109 | `block_copy_f(float *dst, const float *src, int n = kBlock)` |  |  |
| 112 | `block_peak(const q15 *src, int n = kBlock)` | Peak absolute value (metering, tests). | sat16 |

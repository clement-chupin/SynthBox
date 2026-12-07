# engine/dsp/block.h

engine/dsp/block.h, lines 10-33, 8 functions (vendored: keep changes minimal and marked).

> Block (vector) kernels on q15 buffers. Portable reference implementations: the loops are written so that a platform layer can later replace them with SIMD (ESP32-S3 PIE / esp-dsp) behind the same names. All buffers are kBlock frames unless `n` is given. dst may alias a source (in-place is allowed).

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (7)

Called from: [engine/core/engine.cpp](./engine_core_engine_cpp.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10 | `block_clear(q15 *dst, int n = kBlock)` |  |  |
| 11 | `block_copy(q15 *dst, const q15 *src, int n = kBlock)` |  |  |
| 13 | `block_add(q15 *dst, const q15 *a, const q15 *b, int n = kBlock)` |  | add15 |
| 14 | `block_mul(q15 *dst, const q15 *a, const q15 *b, int n = kBlock)` |  | mul15 |
| 17 | `block_acc(q15 *dst, const q15 *src, int n = kBlock)` | dst += src (mixing bus accumulate) | add15 |
| 20 | `block_gain(q15 *dst, const q15 *src, q15 g, int n = kBlock)` | dst = src * g (constant gain, q15) | mul15 |
| 23 | `block_mac(q15 *dst, const q15 *src, q15 g, int n = kBlock)` | dst += src * g | add15, mul15 |
| 26 | `block_peak(const q15 *src, int n = kBlock)` | Peak absolute value (metering, tests). | sat16 |

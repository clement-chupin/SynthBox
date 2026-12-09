# engine/dsp/q.h

engine/dsp/q.h, lines 23-91, 24 functions (vendored: keep changes minimal and marked).

> Fixed-point primitives (ADR-002): audio signals are q15 (int16), internal state/accumulators are q31 / int64. All helpers saturate where noted and round to nearest. Pure integer, no FPU needed. Formats used by the engine: q15  : Q0.15, range [-1, 1)           audio buffers, levels, gains q31  : Q0.31, range [-1, 1)           filter state, envelopes, delay feedback paths u32 phase: 2^32 = one cycle           oscillators / LFOs (wrap naturally) coefficients with range > 1 use "mulq(a, b, shift)" with an explicit Q format (see mulq).

Called from: [engine/dsp/svf.h](./engine_dsp_svf_h.md) (17), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (13), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (7), [engine/dsp/block.h](./engine_dsp_block_h.md) (7), [engine/dsp/osc.h](./engine_dsp_osc_h.md) (3), [engine/dsp/cordic.h](./engine_dsp_cordic_h.md) (2), [engine/dsp/util.h](./engine_dsp_util_h.md) (2), [engine/dsp/interp.h](./engine_dsp_interp_h.md) (1), [engine/modules/builtin.h](./engine_modules_builtin_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 23 | `sat16(int32_t x)` |  |  |
| 24 | `sat32(int64_t x)` |  |  |
| 27 | `add15(q15 a, q15 b)` |  | sat16 |
| 28 | `sub15(q15 a, q15 b)` |  | sat16 |
| 29 | `neg15(q15 a)` |  | sat16 |
| 31 | `mul15n(q15 a, q15 b)` | mul15 without the saturation, for a gain b in [-32767, 32767] (any /gain/ < 1): the product cannot leave the q15 range, so the two compares go. |  |
| 32 | `mul15(q15 a, q15 b)` | -1 * -1 saturates | sat16 |
| 36 | `mulh(int32_t a, int32_t b)` | High 32 bits of a 32 x 32 signed product: one multiply instruction (MULSH on Xtensa, 5 cycles measured), no 64-bit shifts or adds. |  |
| 38 | `shl_sat(int32_t v, int n)` | v << n, saturated to 32 bits. |  |
| 45 | `add31(q31 a, q31 b)` | 32-bit saturating add / sub: the overflow builtin and a select, instead of a 64-bit add and two 64-bit compares. |  |
| 49 | `sub31(q31 a, q31 b)` |  |  |
| 53 | `neg31(q31 a)` |  | sat32 |
| 55 | `mul31(q31 a, q31 b)` | Truncating (floor) rather than rounded: half a Q31 LSB of bias, far below anything a 16-bit signal can show; | mulh, shl_sat |
| 58 | `to31(q15 x)` |  |  |
| 60 | `to15(q31 x)` | Round to nearest: (x + 2^15) >> 16 without the 64-bit add (x >> 16 plus the bit just below it); | sat16 |
| 63 | `mul31_15(q31 a, q15 b)` | q15 x q31 -> q31 (state update with an audio-rate input) | mulq, sat32 |
| 68 | `mulq(q31 a, q31 b, int shift)` |  | sat32 |
| 73 | `q15_from_float(float f)` |  | sat16 |
| 74 | `q31_from_float(double f)` |  | sat32 |
| 79 | `q31_from_f(float f)` | (single precision, for what runs on the audio thread when a value changes: set_param. |  |
| 83 | `q15_to_float(q15 x)` |  |  |
| 84 | `q31_to_double(q31 x)` |  |  |
| 87 | `clamp_i32(int32_t x, int32_t lo, int32_t hi)` |  |  |
| 88 | `abs15(q15 a)` |  | neg15 |

# engine/dsp/svf.h

engine/dsp/svf.h, lines 23-164, 13 functions (vendored: keep changes minimal and marked).

> Zero-delay-feedback (TPT) state-variable filter, fixed point (ADR-014). One 2-pole section gives LP, BP, HP and notch from the same two integrators; N sections cascade into 12..48 dB/oct. Number formats: signal / state   int32 Q28 (1.0 = 2^28, range +-8: resonance headroom; beyond that the state saturates, which acts as a limiter instead of wrapping) g = tan(pi fc/fs) unsigned Q4.28   (table, no float) k = 1/Q          Q3.29, k in (0, 4)

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (17)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (11)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 23 | `svf_in(q15 x)` | q15 -> Q28 |  |
| 24 | `svf_out(int32_t y)` | Q28 -> q15 | sat16 |
| 27 | `svf_g(uint32_t inc)` | g = tan(pi * fc / fs) from the cutoff phase increment (fc/fs * 2^32). |  |
| 36 | `svf_recip_q26(uint32_t d)` | 1/D for D = d / 2^26 in [1, 64): returns Q31 (clamped to 2^31 - 1). |  |
| 54 | `svf_coef(uint32_t g, int32_t k)` |  | svf_recip_q26 |
| 69 | `sat_q28(int64_t v)` |  |  |
| 74 | `svf_kmul(int32_t k, int32_t x)` | k * x for k in Q3.29 and x in Q28 -> Q28 (saturated). | mulh, shl_sat |
| 80 | `svf_tick(const SvfCoef &c, SvfState &s, int32_t x, int32_t &lp, in...)` | One sample. x, lp, bp, hp are Q28. | add31, mulh, shl_sat, sub31, svf_kmul |
| 97 | `svf_coef_f(uint32_t g_q28, int32_t k_q29)` |  |  |
| 111 | `svf_coef_batch(float g, const float *k, int n, SvfCoefF *c)` | Float coefficients for n sections that share one g (tan, 0..~6) and have their own 1/Q (k[]): the per-sample path of the filter module. |  |
| 136 | `svf_to_float(const SvfCoef &c)` | Float copy of an integer coefficient set (the integer routine stays the one that computes them: cheaper than a float divide on the ESP32). |  |
| 146 | `svf_out_f(float y)` | float (1.0 = full scale) -> q15, rounded and saturated, without a library call. |  |
| 152 | `svf_tick_f(const SvfCoefF &c, SvfStateF &s, float x, float &lp, floa...)` |  |  |

# engine/dsp/phase.h

engine/dsp/phase.h, lines 18-78, 7 functions (vendored: keep changes minimal and marked).

> Phase, pitch and exponential mapping (ADR-006). phase      : uint32, 2^32 = one cycle, wraps naturally pitch      : int32 in 1/256 semitone, MIDI note n = n * 256 (A4 = 69 * 256) exp domain : int32 in Q16 octaves (65536 = one octave), the common "log" parameter space

Called from: [engine/dsp/cordic.h](./engine_dsp_cordic_h.md) (2), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (1), [ritual/platform/engine/dx7_convert.cpp](./ritual_platform_engine_dx7_convert_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 18 | `hz_to_inc(float hz)` | Phase increment for a frequency (control rate / init: uses float). |  |
| 22 | `inc_to_hz(uint32_t inc)` |  |  |
| 25 | `inc_a4()` | A4 (440 Hz) increment: the base for pitch_to_inc. | hz_to_inc |
| 29 | `exp2_scale(uint32_t base, int32_t x)` | base * 2^(x / 65536), x in Q16 octaves. |  |
| 44 | `pitch_to_inc(int32_t pitch, uint32_t a4_inc)` | Phase increment of a pitch given in 1/256 semitone. | exp2_scale |
| 58 | `pitch_line(int32_t p0, int32_t pm, int32_t pe, int n, uint32_t a4_in...)` | The increments of a block whose pitch only slow sources move (ADR-050): a straight line from the first sample's pitch p0 to the last one's pe (*inc at the fi... | pitch_to_inc |
| 70 | `sine(uint32_t phase)` | One cycle of sine, q15, 1024-entry table + linear interpolation (about -90 dB distortion). |  |

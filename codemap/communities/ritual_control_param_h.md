# ritual/control/param.h

ritual/control/param.h, lines 54-161, 12 functions (vendored: keep changes minimal and marked).

> A parameter as a control sees it: its range, how it moves, how it is written. One descriptor for every app's values (the Ritual Machine's sound, rack modules and sequencer; SynthLab's synths, which SynthLab Studio edits; TechnoGen's track values), and the functions that move, place and write a value from it (pdesc_*). Portable C (header only: static inline), usable from C++. static const param_desc_t cutoff = {"Cutoff", 40, 16000, 1200, "Hz", PARAM_LOG};        // the fields after `curve` are optional curve: PARAM_LIN    a float, moved by `step` (added)

Called from: [ritual/core/rack.c](./ritual_core_rack_c.md) (7), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (7), [ritual/core/fine_step.h](./ritual_core_fine_step_h.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 54 | `pdesc_clamp(const param_desc_t *d, float v)` |  |  |
| 55 | `pdesc_is_value(const param_desc_t *d)` |  |  |
| 57 | `pdesc_is_continuous(const param_desc_t *d)` | A knob can sweep it: every value but a choice (and a title). |  |
| 59 | `pdesc_choices(const param_desc_t *d)` | How many values it has: INT and ENUM, max - min + 1; |  |
| 62 | `pdesc_log_scale(const param_desc_t *d)` |  |  |
| 65 | `pdesc_fine_lin(float step, int decimals)` | The fine step of a LIN step (never finer than the `decimals` shown, nor coarser than the step) and of a LOG factor. |  |
| 69 | `pdesc_fine_log(float factor)` |  |  |
| 72 | `pdesc_step(const param_desc_t *d, float v, int dir, bool fine)` | The value `dir` steps away (+ up, - down; | pdesc_clamp, pdesc_fine_lin, pdesc_fine_log, pdesc_log_scale |
| 98 | `pdesc_detents(const param_desc_t *d, float v, int detents)` | The value `detents` of an encoder away, the range in 100 detents (SynthLab's encoder B): LIN in equal steps, snapped to them; | pdesc_clamp |
| 111 | `pdesc_to_norm(const param_desc_t *d, float v)` | Its 0..1 position along the range (LOG: along its logarithm). | pdesc_log_scale |
| 118 | `pdesc_from_norm(const param_desc_t *d, float n)` | The value at a 0..1 position, rounded to the precision its text shows, clamped. | pdesc_clamp, pdesc_log_scale |
| 130 | `pdesc_format(const param_desc_t *d, float v, char *out, size_t size)` | The value as text, in the descriptor's style (above). |  |

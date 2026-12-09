# ritual/core/fine_step.h

ritual/core/fine_step.h, lines 18-25, 3 functions (vendored: keep changes minimal and marked).

> Fine steps (ACT_VALUE_FINE, user 2026-10-07): while g_fine_step is set, one step of a linear parameter is 1 / FINE_STEP_DIV of its normal step, but never finer than the decimals it shows (semitones, cents, ms stay whole: 5 % -> 1 %, 1 st stays 1 st), and one step of a logarithmic parameter multiplies by the FINE_STEP_DIV-th root of its factor (synth_params.c, rack.c). Enumerations, FM values and the sequencer keep their steps. The app sets it around one fine action only (app/app_actions.c).

Calls into: [ritual/control/param.h](./ritual_control_param_h.md) (2)

Called from: [ritual/core/rack.c](./ritual_core_rack_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 18 | `fine_lin_step(float step, int decimals)` | (the formulas are the library's: framework/control/param.h, pdesc_fine_lin / pdesc_fine_log; | pdesc_fine_lin |
| 19 | `fine_log_step(float factor)` |  | pdesc_fine_log |
| 20 | `fine_int_step(int step)` |  |  |

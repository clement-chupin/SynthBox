# ritual/core/fine_step.h

ritual/core/fine_step.h, lines 16-27, 3 functions (vendored: keep changes minimal and marked).

> Fine steps (ACT_VALUE_FINE, user 2026-10-07): while g_fine_step is set, one step of a linear parameter is 1 / FINE_STEP_DIV of its normal step, but never finer than the decimals it shows (semitones, cents, ms stay whole: 5 % -> 1 %, 1 st stays 1 st), and one step of a logarithmic parameter multiplies by the FINE_STEP_DIV-th root of its factor (synth_params.c, rack.c). Enumerations, FM values and the sequencer keep their steps. The app sets it around one fine action only (app/app_actions.c).

Called from: [ritual/core/rack.c](./ritual_core_rack_c.md) (4), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16 | `fine_lin_step(float step, int decimals)` |  |  |
| 21 | `fine_log_step(float factor)` |  |  |
| 22 | `fine_int_step(int step)` |  |  |

# ritual/core/dx7.c

ritual/core/dx7.c, lines 6-221, 22 functions (vendored: keep changes minimal and marked).

Called from: [ritual/core/dx7.h](./ritual_core_dx7_h.md) (17), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (5), [engine/modules/fx2_modules.cpp](./engine_modules_fx2_modules_cpp.md) (3), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (2), [src/grv_drive.h](./src_grv_drive_h.md) (1), [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (1), [ritual/platform/engine/dx7_convert.cpp](./ritual_platform_engine_dx7_convert_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6 | `dx7_load_factory(dx7_patch_t *p, int index)` |  |  |
| 11 | `dx7_amp(int level)` |  |  |
| 12 | `dx7_env_value(int level)` |  |  |
| 16 | `clampi(int v, int lo, int hi)` |  |  |
| 18 | `dx7_op_adjust(dx7_patch_t *p, int op, dx7_op_param_t id, int dir)` |  | clampi |
| 58 | `dx7_op_label(dx7_op_param_t id)` |  |  |
| 63 | `dx7_op_format(const dx7_patch_t *p, int op, dx7_op_param_t id, char *ou...)` |  |  |
| 80 | `dx7_eg_adjust(dx7_patch_t *p, int op, int point, dx7_eg_field_t field, ...)` |  | clampi |
| 98 | `dx7_eg_format(const dx7_patch_t *p, int op, int point, dx7_eg_field_t f...)` |  |  |
| 107 | `dx7_algorithm_adjust(dx7_patch_t *p, int dir)` |  | clampi |
| 114 | `dx7_feedback_adjust(dx7_patch_t *p, int dir)` |  |  |
| 124 | `dx7_feedback_format(const dx7_patch_t *p, char *out, size_t n)` |  |  |
| 131 | `dx7_value_valid(int op, int v)` |  |  |
| 136 | `dx7_value_adjust(dx7_patch_t *p, int op, int v, int dir)` |  | dx7_algorithm_adjust, dx7_eg_adjust, dx7_feedback_adjust, dx7_op_adjust, dx7_value_valid |
| 144 | `dx7_value_format(const dx7_patch_t *p, int op, int v, char *out, size_t n)` |  | dx7_eg_format, dx7_feedback_format, dx7_op_format, dx7_value_valid |
| 152 | `dx7_value_label(int op, int v)` |  | dx7_value_valid |
| 159 | `clampf(float x)` |  |  |
| 164 | `time_at(int i)` | Envelope time at knob position i of TIME_STEPS: log-like up to 60 s, but at least 1 ms more per position (times are whole ms, so a pure log scale gave the sa... |  |
| 167 | `time_pos(uint32_t t)` | the position whose time is nearest to t, as 0..1 | time_at |
| 175 | `dx7_value_get(const dx7_patch_t *p, int op, int v)` | Fixed frequency: 0 = Off, then 1 Hz .. | clampf, dx7_value_valid, time_pos |
| 190 | `dx7_value_set(dx7_patch_t *p, int op, int v, float x)` |  | clampf, dx7_value_valid, time_at |
| 211 | `dx7_value_steps(int op, int v)` |  |  |

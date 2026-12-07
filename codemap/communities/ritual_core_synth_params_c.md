# ritual/core/synth_params.c

ritual/core/synth_params.c, lines 64-131, 7 functions (vendored: keep changes minimal and marked).

Calls into: [ritual/core/fine_step.h](./ritual_core_fine_step_h.md) (2)

Called from: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (6), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 64 | `synth_params_default(synth_params_t *p)` |  |  |
| 77 | `param_adjust(synth_params_t *p, param_id_t id, int dir)` |  | fine_lin_step, fine_log_step |
| 98 | `param_is_continuous(param_id_t id)` | Continuous access (knobs): a linear value as 0..1 of min..max, a logarithmic one as 0..1 of log(min)..log(max). |  |
| 100 | `param_norm(const synth_params_t *p, param_id_t id)` |  |  |
| 108 | `param_set_norm(synth_params_t *p, param_id_t id, float n)` |  |  |
| 121 | `param_label(param_id_t id)` |  |  |
| 123 | `param_format(const synth_params_t *p, param_id_t id, char *out, size_t n)` |  |  |

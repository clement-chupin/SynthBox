# ritual/core/synth_params.c

ritual/core/synth_params.c, lines 67-130, 10 functions (vendored: keep changes minimal and marked).

Calls into: [ritual/control/param.h](./ritual_control_param_h.md) (7)

Called from: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (6), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1), [engine/mi/plaits/dsp/engine/engine.h](./engine_mi_plaits_dsp_engine_engine_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 67 | `synth_params_default(synth_params_t *p)` |  |  |
| 81 | `param_reset(synth_params_t *p, param_id_t id)` |  | synth_params_default |
| 93 | `get(const synth_params_t *p, const desc_t *t)` | The value of a parameter (an enumeration's byte as a float), and its store (false: it was already that value). |  |
| 97 | `put(synth_params_t *p, const desc_t *t, float v)` |  | get |
| 105 | `param_adjust(synth_params_t *p, param_id_t id, int dir)` |  | get, pdesc_step, put |
| 112 | `param_is_continuous(param_id_t id)` | Continuous access (knobs): a linear value as 0..1 of min..max, a logarithmic one as 0..1 of log(min)..log(max). | pdesc_is_continuous |
| 114 | `param_norm(const synth_params_t *p, param_id_t id)` |  | get, pdesc_is_continuous, pdesc_to_norm |
| 119 | `param_set_norm(synth_params_t *p, param_id_t id, float n)` |  | pdesc_from_norm, pdesc_is_continuous, put |
| 124 | `param_label(param_id_t id)` |  |  |
| 126 | `param_format(const synth_params_t *p, param_id_t id, char *out, size_t n)` |  | get, pdesc_format |

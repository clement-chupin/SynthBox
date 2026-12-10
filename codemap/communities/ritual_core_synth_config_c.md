# ritual/core/synth_config.c

ritual/core/synth_config.c, lines 13-109, 9 functions (vendored: keep changes minimal and marked).

Calls into: [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (4), [ritual/core/dx7.c](./ritual_core_dx7_c.md) (2)

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (4), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [ritual/core/rack.c](./ritual_core_rack_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `synth_config_init(synth_config_t *c)` |  | dx7_load_factory |
| 31 | `synth_type_name(synth_type_t t)` |  |  |
| 32 | `synth_config_label(cfg_param_id_t id)` |  |  |
| 34 | `synth_config_voices(const synth_config_t *c)` |  | synth_type_is_strings |
| 35 | `synth_config_is_mono(const synth_config_t *c)` |  | synth_type_is_strings |
| 36 | `synth_config_speaker_pct(const synth_config_t *c)` |  |  |
| 37 | `synth_config_glide_ms(const synth_config_t *c)` |  | synth_config_is_mono |
| 39 | `synth_config_adjust(synth_config_t *c, cfg_param_id_t id, int dir)` |  | dx7_load_factory, synth_type_is_strings |
| 95 | `synth_config_format(const synth_config_t *c, cfg_param_id_t id, char *out, si...)` |  | synth_config_speaker_pct, synth_config_voices |

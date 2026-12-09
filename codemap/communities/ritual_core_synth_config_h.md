# ritual/core/synth_config.h

ritual/core/synth_config.h, lines 63-76, 3 functions (vendored: keep changes minimal and marked).

> General synth settings (the GENERAL tab of the menu): which engine builds the sound, voice count, master volume. Stored inside rack_t so the audio layer receives it with the rack (the effects are row M of the rack, ADR-041). Edited through the same adjust / label / format shape as the other parameter sets.

Calls into: [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (4)

Called from: [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (7), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (6), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (3), [ritual/core/rack.c](./ritual_core_rack_c.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 63 | `synth_type_is_fm(uint8_t t)` | dir = +1 / -1. Returns whether anything changed and whether the synth must be rebuilt. |  |
| 64 | `synth_type_is_strings(uint8_t t)` |  |  |
| 65 | `synth_type_is_rack(uint8_t t)` | built from the module rack (branches; every type has row M) | synth_config_glide_ms, synth_config_is_mono, synth_config_speaker_pct, synth_config_voices |

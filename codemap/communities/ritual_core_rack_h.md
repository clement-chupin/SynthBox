# ritual/core/rack.h

ritual/core/rack.h, lines 142-338, 1 functions (vendored: keep changes minimal and marked).

> The synth "rack": an ordered list of module slots the user builds on screen. Pure data + rules (no drawing, no audio). The audio engine will compile it later. Signal rules (left to right): - Audio modules (OSC, FILTER, SAT) form ONE serial chain in slot order, skipping modulators. Each audio module's input is the previous audio module's output and its output goes to the next audio module, or to the OUT at the end of the rack. - A source (OSC, SM = sampler) ADDS its signal to the running chain; a processor (FILTER, SAT)

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (89)

Called from: [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (3), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (1), [ritual/core/rack.c](./ritual_core_rack_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 142 | `rack_is_mode_module(int t)` | GrvEP-fusion (2026-12-19): a GrvEP mode as a module (FM1, DX7, DRUMS, MPC, SIREN): the mode itself (its sound, patterns, sequencer), its output taken into th... | rack_add_loose, rack_add_m, rack_audio_can, rack_audio_connect, rack_audio_ins, rack_audio_next, rack_audio_outs, rack_audio_prev +81 |

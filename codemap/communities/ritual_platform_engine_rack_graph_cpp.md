# ritual/platform/engine/rack_graph.cpp

ritual/platform/engine/rack_graph.cpp, lines 308-1298, 3 functions (vendored: keep changes minimal and marked).

Calls into: [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (36), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (25), [ritual/core/rack.c](./ritual_core_rack_c.md) (25), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (9), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (7), [ritual/core/rack.h](./ritual_core_rack_h.md) (4), [ritual/platform/engine/dx7_convert.cpp](./ritual_platform_engine_dx7_convert_cpp.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (2)

Called from: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 308 | `rack_fx_node(const rack_slot_t &s, NodeDesc *n)` | GrvEP-fusion (2026-12-19, the FX library: F3's grid plays the rack's FX modules on GrvEP's master chain): an FX module's stereo engine type (-1: none) and it... |  |
| 316 | `rack_fx_node_mono(const rack_slot_t &s, NodeDesc *n)` | GrvEP-fusion (2026-12-23, F3's cells are RACK's modules): a mono module's engine type for ONE channel of GrvEP's master chain (two instances, L and R) and it... |  |
| 345 | `pads_graph_build(const rack_t &fx, const synth_config_t &cfg, const Regist...)` | The Pads section: Pads (buses Dry / A / B / C) -> the chains in the routing's order -> MasterOut. | dx7_convert, feed, max, min, rack_audio_reaches, rack_depth_index, rack_find, rack_is_fx +13 |

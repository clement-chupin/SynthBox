# ritual/platform/engine/rack_graph.cpp

ritual/platform/engine/rack_graph.cpp, lines 249-1097, 1 functions (vendored: keep changes minimal and marked).

Calls into: [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (32), [ritual/core/rack.c](./ritual_core_rack_c.md) (24), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (22), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (2), [ritual/platform/engine/dx7_convert.cpp](./ritual_platform_engine_dx7_convert_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 249 | `pads_graph_build(const rack_t &fx, const synth_config_t &cfg, const Regist...)` | The Pads section: Pads (buses Dry / A / B / C) -> the chains in the routing's order -> MasterOut. | dx7_convert, feed, max, min, rack_audio_reaches, rack_depth_index, rack_find, rack_is_fx +12 |

# ritual/platform/engine/rack_graph.cpp

ritual/platform/engine/rack_graph.cpp, lines 213-844, 1 functions (vendored: keep changes minimal and marked).

Calls into: [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (32), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (24), [ritual/core/rack.c](./ritual_core_rack_c.md) (13), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (5), [src/hw_test.cpp](./src_hw_test_cpp.md) (2), [ritual/platform/engine/dx7_convert.cpp](./ritual_platform_engine_dx7_convert_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 213 | `pads_graph_build(const rack_t &fx, const synth_config_t &cfg, const Regist...)` | The Pads section: Pads (buses Dry / A / B / C) -> the chains in the routing's order -> MasterOut. | dx7_convert, feed, rack_find, rack_is_fx, rack_ms_const, rack_ms_target_ok, rack_shared_start, rack_slot_is_audio +6 |

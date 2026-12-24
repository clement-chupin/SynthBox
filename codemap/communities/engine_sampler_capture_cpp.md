# engine/sampler/capture.cpp

engine/sampler/capture.cpp, lines 5-103, 7 functions (vendored: keep changes minimal and marked).

Called from: [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (25), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (11), [src/grv_input_in.h](./src_grv_input_in_h.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1), [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5 | `capture_tap()` |  |  |
| 10 | `CaptureTap::arm(q15 threshold, bool at_bar, uint32_t limit)` |  |  |
| 22 | `CaptureTap::arm_seq(q15 tail_threshold, uint32_t tail_quiet, uint32_t tail_max)` |  |  |
| 37 | `CaptureTap::stop()` |  | load |
| 42 | `CaptureTap::reset()` |  |  |
| 47 | `CaptureTap::feed(const q15 *l, const q15 *r, int n, const Transport *t, co...)` |  | load |
| 94 | `CaptureTap::take(q15 *dst, uint32_t max)` |  | load |

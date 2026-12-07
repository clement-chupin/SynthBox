# engine/sampler/capture.cpp

engine/sampler/capture.cpp, lines 5-71, 6 functions (vendored: keep changes minimal and marked).

Called from: [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (24), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (11), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1), [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5 | `capture_tap()` |  |  |
| 10 | `CaptureTap::arm(q15 threshold, bool at_bar, uint32_t limit)` |  |  |
| 20 | `CaptureTap::stop()` |  | load |
| 25 | `CaptureTap::reset()` |  |  |
| 30 | `CaptureTap::feed(const q15 *l, const q15 *r, int n, const Transport *t)` |  | load |
| 62 | `CaptureTap::take(q15 *dst, uint32_t max)` |  | load |

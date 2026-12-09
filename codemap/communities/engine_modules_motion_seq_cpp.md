# engine/modules/motion_seq.cpp

engine/modules/motion_seq.cpp, lines 6-77, 2 functions (vendored: keep changes minimal and marked).

Calls into: [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (2), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (1), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (1), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (1), [engine/modules/motion_seq.h](./engine_modules_motion_seq_h.md) (1)

Called from: [engine/modules/motion_seq.h](./engine_modules_motion_seq_h.md) (2), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6 | `motion_lane_value_q16(const MotionBlob &b, int lane, int steps, uint32_t pos_q16)` |  | motion_steps, process, reset, set_blob, type_of |
| 74 | `register_motion_module(Registry &r)` |  |  |

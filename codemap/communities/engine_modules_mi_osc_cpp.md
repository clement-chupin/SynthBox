# engine/modules/mi_osc.cpp

engine/modules/mi_osc.cpp, lines 102-270, 6 functions (vendored: keep changes minimal and marked).

> The Mutable Instruments model oscillator (mi_osc.h, ADR-039): an adapter between our module interface (q15 blocks, our pitch units, a gate input) and the Braids / Plaits algorithms in src/engine/mi. Only the selected model's object lives in the voice: Braids' MacroOscillator or one Plaits engine, built in place in `store_` when the model changes (no allocation on the audio path; no rebuild of the graph).

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (13), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (2), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (2), [engine/sampler/sample_bank.cpp](./engine_sampler_sample_bank_cpp.md) (1), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (1), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (1)

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (3), [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (2), [src/grv_input_in.h](./src_grv_input_in_h.md) (1), [simulator/audio_out_web.c](./simulator_audio_out_web_c.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 102 | `mi_model_name(int model)` |  |  |
| 103 | `mi_model_percussive(int model)` |  | Init, Reset, alloc, init, process, reset, set_param |
| 174 | `MiOsc::process(const ProcessCtx &ctx, const Ports &p)` | SC_HOT (IRAM) with the Braids path of the digital models (MacroOscillator::Render / RenderDigital, DigitalOscillator::Render) and RenderVosim: on HWV2 a Vosi... | clamp_i32, mul15, q15_to_float, sat16 |
| 236 | `type_of()` |  |  |
| 238 | `register_mi_osc(Registry &r)` |  |  |
| 240 | `mi_render_preview(int model, q15 timbre, q15 morph, q15 harm, int32_t pitch...)` |  | mi_model_percussive, process, reset, set_param |

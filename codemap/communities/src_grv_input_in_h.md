# src/grv_input_in.h

src/grv_input_in.h, lines 19-56, 3 functions.

> The device's audio input in RACK's graph (2026-12-15, the owner: "Dans rack, je voudrai ajouter un module Input, qui est l'entrée audio du synthé"). GrvEP's own module, registered into the RACK engine by audio_engine.cpp (no change to the vendored engine), as ExtIn (grv_ext_in.h) for FM1: it plays the input (audioInputBlock()'s processed samples, MICRO's path: the codec's input / PGA set by the module's In / Gain, no gate, no monitor) on both outputs, scaled by its level (Q14: 16384 = x1, up to x2). The input arrives once per output block (64 frames), the engine renders 32 at a time: a small ring between them, the reader kept one engine block behind the writer (it jumps back there when the rack was not rendered, or the two clocks drifted).

Calls into: [engine/core/engine.cpp](./engine_core_engine_cpp.md) (2), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (1), [engine/sampler/sample_bank.cpp](./engine_sampler_sample_bank_cpp.md) (1), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (1), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (1), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1)

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 19 | `grvInputPush(const int16_t *s, int n)` |  | init, load, process, reset, set_param |
| 52 | `grvInputTypeOf()` |  |  |
| 53 | `registerGrvInput(Registry &r)` |  |  |

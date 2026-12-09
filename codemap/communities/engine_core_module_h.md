# engine/core/module.h

engine/core/module.h, lines 144-268, 6 functions (vendored: keep changes minimal and marked).

> Module interface (ADR-009). A module is a polymorphic object created in the engine Heap; the plan calls process() once per block through one virtual call. Signals are always q15 blocks of kBlock frames (ADR-010): audio, control and modulation use the same buffer type. Inputs come in two kinds: in[i]   signal inputs (never null: an unconnected input points at a silent buffer) mod[p]  modulation for parameter p: a q15 bipolar signal that is already the weighted sum of every cable connected to the parameter (depths applied by the plan), or nullptr when nothing is connected.

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (4), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (3), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (2), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (2), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (2), [engine/sampler/sample_bank.cpp](./engine_sampler_sample_bank_cpp.md) (1), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (1), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (1), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (1)

Called from: [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 144 | `slow_mod(const Ports &p, int j)` |  |  |
| 145 | `slow_in(const Ports &p, int k)` |  | begin |
| 194 | `mod_scaled_q8(int32_t v_q8, int32_t range)` | (a value scaled from a Q8 ramp: (v_q8 / 256) * range / 32768, exact for a whole v) | hit, init, process, reset, set_blob, set_param |
| 228 | `create_module(Memory &mem)` |  | free, init |
| 234 | `destroy_module(Heap &h, Module *m)` |  | free |
| 244 | `module_type_of()` |  | free, get |

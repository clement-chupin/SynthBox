# engine/core/module.h

engine/core/module.h, lines 130-157, 2 functions (vendored: keep changes minimal and marked).

> Module interface (ADR-009). A module is a polymorphic object created in the engine Heap; the plan calls process() once per block through one virtual call. Signals are always q15 blocks of kBlock frames (ADR-010): audio, control and modulation use the same buffer type. Inputs come in two kinds: in[i]   signal inputs (never null: an unconnected input points at a silent buffer) mod[p]  modulation for parameter p: a q15 bipolar signal that is already the weighted sum of every cable connected to the parameter (depths applied by the plan), or nullptr when nothing is connected.

Calls into: [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (1)

Called from: [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 130 | `create_module(Memory &mem)` |  | free, init |
| 136 | `destroy_module(Heap &h, Module *m)` |  | free, get |

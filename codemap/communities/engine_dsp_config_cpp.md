# engine/dsp/config.cpp

engine/dsp/config.cpp, lines 10-17, 1 functions (vendored: keep changes minimal and marked).

> GrvEP-fusion: the engine's rate, set at run time (engine/dsp/config.h).

Calls into: [engine/mi/braids/resources_sr.cpp](./engine_mi_braids_resources_sr_cpp.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10 | `set_sample_rate(int sr)` |  | braids_set_rate |

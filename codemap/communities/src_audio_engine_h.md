# src/audio_engine.h

src/audio_engine.h, lines 310-734, 1 functions.

> Core

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (109), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (68), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (43), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (12), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (5), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (3)

Called from: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 310 | `rack_instance(const rack_t *r, int slot)` | The module's number among those of its type (1-based: "FL2"), as GrvEP's RACK screen names them (upstream dropped its rack_instance() for "7 FL" names, 2026-... | audioApplyGranular2Splits, audioCalMeasureGet, audioCalMeasureHarm, audioCalMeasurePeakDb, audioCalMeasureStart, audioCalTone, audioCmdDrops, audioComputeGranular2Slices +231 |

# src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")

src/audio_engine.cpp, lines 3312-3391, 4 functions.

> The Felucca-Engines and the VA engine (felucca_host.c), voices of their own like the strum's, mixed in audioEngineRenderBlock() before the master FX. The host runs on the audio thread only: the UI's requests go through a small queue (single consumer; producers serialized by a mutex: loop() and audioHandlerTask both call here), applied at the start of a block. Rendered only while one of the two modes is open.

Calls into: [src/felucca_host.c](./src_felucca_host_c.md) (13), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (1)

Called from: [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (7), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3312 | `fePush(FeCmd c)` |  | load |
| 3327 | `feHostInit()` | The host of the rate (g_feEco: src/felucca_host_eco.c), made at its first use; | fe_init |
| 3332 | `feRateSwitch(bool toEco)` | the audio stopped (audioSetSampleRate()) | feHostInit, fe_all_off, fe_knob_set, fe_load_inst_hold, fe_part |
| 3344 | `feService()` | audio thread | buildDxGraph, fe_all_off, fe_knob_set, fe_load_inst_hold, fe_note_off, fe_note_on, fe_part, load |

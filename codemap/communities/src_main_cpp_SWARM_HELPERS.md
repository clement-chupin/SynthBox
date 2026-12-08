# src/main.cpp § SWARM HELPERS

src/main.cpp, lines 2555-2573, 3 functions.

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (3)

Called from: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2555 | `swarmApplyFx()` |  | audioSetChorus, audioSetDelay, audioSetReverb |
| 2560 | `swarmResetBoid(uint8_t i)` |  |  |
| 2567 | `swarmComputeNote(uint8_t boid)` |  |  |

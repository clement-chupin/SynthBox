# src/main.cpp § EXP2 HELPERS

src/main.cpp, lines 2491-2533, 3 functions.

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (4), [src/main.cpp § AUDIO EVENT BRIDGE](./src_main_cpp_AUDIO_EVENT_BRIDGE.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2491 | `exp2ApplyFx()` |  | audioSetChorus, audioSetDelay, audioSetReverb, audioSetWavefold |
| 2498 | `exp2ResetBall(uint8_t i)` |  | audioPostNote |
| 2513 | `exp2TriggerWall(uint8_t w, float impactVel)` |  | audioPostNote, millis |

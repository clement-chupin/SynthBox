# src/main.cpp § GRANULAR2 STATE

src/main.cpp, lines 1971-2060, 7 functions.

Calls into: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (4), [src/main.cpp § AUDIO EVENT BRIDGE](./src_main_cpp_AUDIO_EVENT_BRIDGE.md) (1)

Called from: [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (5), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/main.cpp § DJ MODE](./src_main_cpp_DJ_MODE.md) (1), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1971 | `gran2NumSamples()` |  |  |
| 1972 | `gran2NumSlices()` |  |  |
| 1974 | `gran2SeqStartHead()` |  | audioGranular2SampleLenMs, audioPlayGranular2, millis |
| 1994 | `gran2SqlStartHead()` |  | audioGranular2SampleLenMs, audioPlayGranular2, millis |
| 2012 | `sampleSqlStartHead()` |  | audioKeyLengthMs, audioKeyLoaded, audioPlayKey, millis |
| 2026 | `expComputeNote(float joyY)` | EXP: compute quantized MIDI note from joyY and active modifiers | abs |
| 2049 | `expApplyFx()` | EXP: apply FX state (call after expFxMask changes) | audioPostNote, audioSetChorus, audioSetDelay, audioSetReverb, audioSetWavefold |

# src/main.cpp § GEN HELPERS

src/main.cpp, lines 2573-2651, 5 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2573 | `genComputeNote(uint8_t col, uint8_t octave)` |  |  |
| 2578 | `genApplyVoice()` |  | audioSetEnvelope, audioSetFilter, audioSetShape |
| 2589 | `genRebuildEuclid()` | Bjorklund's algorithm: distributes `pulses` hits as evenly as possible over `steps` slots. |  |
| 2603 | `genStep()` | One generator tick: advances whichever generator is selected and returns the column to trigger, or -1 if this tick produces no note (EUCL's rests). | genRebuildEuclid, random |
| 2630 | `gran2KeyInfo(uint8_t row, uint8_t col, uint8_t& sampleIdx, uint8_t& sl...)` | Map (row, col) → (sampleIdx, sliceIdx, isReverse). |  |

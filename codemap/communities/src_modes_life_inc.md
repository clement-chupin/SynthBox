# src/modes/life.inc

src/modes/life.inc, lines 25-226, 12 functions.

> MODE_LIFE: Conway's Game of Life on the key grid (column = pitch, birth = note-on). A mode of src/modes/ (proposition 05): its state and every hook main.cpp calls through kModes[] (mode_table.inc). Included at the end of main.cpp: it sees all of main.cpp's statics, and nothing outside this file touches its own.

Calls into: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (4), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (4), [src/main.cpp § AUDIO EVENT BRIDGE](./src_main_cpp_AUDIO_EVENT_BRIDGE.md) (2), [src/Leds.cpp](./src_Leds_cpp.md) (1), [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (1), [simulator/sim_leds.cpp](./simulator_sim_leds_cpp.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 25 | `lifeComputeNote(uint8_t row, uint8_t col)` | col=keyboard column (0-7) → scale degree, row=keyboard row (0-3) → octave. |  |
| 31 | `lifeReseed(float density)` |  | random |
| 40 | `lifeStep()` | One Conway's-Game-of-Life simulation step, torus topology (wraps both axes so a small 4x8 grid has no permanently-dead border). | audioPostNote, lifeComputeNote |
| 78 | `lifeLabels()` |  | fxParamName |
| 84 | `lifeExit(uint8_t next)` |  | audioNoteOff, audioSetFilter, audioSetReverb |
| 94 | `lifeEnter(uint8_t prev)` |  | audioSetEnvelope, audioSetFilter, audioSetReverb, audioSetShape, lifeReseed, millis |
| 108 | `lifePlay()` |  |  |
| 116 | `lifeDraw(char* buf, size_t bufN)` |  | drawBtnRow |
| 146 | `lifeLeds()` |  | crdToIdx |
| 157 | `lifeKey(uint8_t row, uint8_t col, bool pressed)` |  |  |
| 165 | `lifeTick()` |  | bpmF, lifeStep, millis |
| 176 | `lifePots()` |  | applyFxPots, audioSetEnvelope, audioSetShape, lifeReseed, potPopupShow |

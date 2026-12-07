# src/main.cpp § NOOB STATE (MODE_NOOB)

src/main.cpp, lines 2176-2297, 6 functions.

> Generative melody: a free-running event stream (NOT a fixed step grid — see nooHistory[]'s own comment) whose events are re-rolled one at a time, AND immediately in full whenever any of the 4 pots or the scale mask is touched (nooReseed(), called from the pot handler and the key-grid handler below) — four pots shape the roll: density (how many events get a note), rhythm (note DURATION via gate length AND PLACEMENT via how irregular the gap until the next event is — see the 10ms tick block), shape (how far the melodic random walk can jump per re-rolled event, and how likely an event thickens into a stacked chord), variation (probability any given event re-rolls vs. repeats whatever was

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (9), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (5), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/main.cpp § MERGED TWIN MODES (NOOB, OMNI, X0X)](./src_main_cpp_MERGED_TWIN_MODES_NOOB_OMNI_X0X.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2176 | `nooApplyVoice()` | P2 now sweeps the FULL SYNTH instrument list (all SHAPE_COUNT shapes, same shapeNames[] used by MODE_SYNTH's own OVERLAY_INSTR browser) instead of a small cu... | audioSetEnvelope, audioSetFilter, audioSetShape |
| 2187 | `nooMidiNoteForDegree(int idx)` | Degree -> MIDI note through the NOOB-local scale picker (nooScaleRootSemi/ nooScaleVariation), NOT the shared noteMap's own scale (only its octave is reused,... |  |
| 2198 | `nooAllNotesOff()` | Note-offs every currently-sounding NOOB voice and frees the pool — used whenever something needs to fully silence NOOB (pause, mode exit), not just let gates... | audioNoteOff |
| 2208 | `nooTriggerVoice(uint8_t note, uint32_t offAtMs, uint8_t chordSize = 1)` | Assigns `note` to a free voice slot, or steals whichever is closest to expiring if the pool is full (NOO_POLY_MAX is a deliberately small slice of SYNTH_CH's... | audioNoteOff, audioNoteOn |
| 2245 | `nooGenerateEvent(NooEvent& e)` | Re-rolls one event in place: with probability nooDensity it becomes active. | random |
| 2266 | `nooReseed()` | Regenerates the whole rolling history fresh — used at mode-entry and whenever any pot or the scale mask is touched, so the effect is heard right away (nooNex... | ambApplyPreset, millis, nooGenerateEvent |

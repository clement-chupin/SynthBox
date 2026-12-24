# src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)

src/main.cpp, lines 707-906, 5 functions.

> Same 8 pads/sounds as DRUM2 (kDrum2Remap, drum2Pitch/Decay/Volume, playDrum) but a different pattern layout: 64 steps addressed as beat(0-3).step(0-3).micro(0-3) instead of a flat 0-63 index. Lets the 4×8 physical grid navigate the full 64-slot resolution via 3 stacked 4-key rows (beat / step / micro) rather than needing 64 keys directly. Musically: beat = quarter note, step = normal 16th-note (this is what BPM is tuned to, same rate as DRUM2's 16 steps), micro = 64th-note subdivision of one step. All 64 slots are independently audible — it's a real 64-step sequencer, just browsed hierarchically.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

Called from: [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (12), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 707 | `dr2T303ClearOtherNotes(uint8_t beat, uint8_t step, uint8_t micro, uint8_t except...)` | The T303 track is a single monophonic voice (like the real hardware) but dr2T303Vel[] is indexed by note, so nothing previously stopped two different notes f... |  |
| 739 | `dr2TriggerSynth(uint8_t noteIdx, float vel)` | Grid index -> MIDI note goes through the same NoteMap scale/octave settings the rest of the app uses (opened via B3 double-click, OVERLAY_SCALE_ARP — "simila... | audioNoteOn, getMidiNoteByIdx, millis |
| 745 | `dr2TriggerT303(uint8_t noteIdx, float vel)` |  | audioT303Init, audioT303NoteOff, audioT303NoteOn, getMidiNoteByIdx, millis |
| 760 | `dr2RecomputeActivePatFilled()` | Recomputes dr2PatFilled[dr2ActivePat] from the live buffers (all instruments) — call after any edit that might empty or fill the active pattern (placing/ cle... |  |
| 770 | `dr2RecordNearestSlot(uint8_t* outBeat, uint8_t* outStep, uint8_t* outMicro)` | Quantizes "now" to the nearest micro-slot (current or the next one, with proper beat/step/micro carry) for GEST2's B1-double-click live-record feature — same... | bpmF, millis, playDrum |

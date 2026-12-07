# src/main.cpp § GROOVE STATE (MODE_GROOVE)

src/main.cpp, lines 1004-1204, 5 functions.

> Unified sequencer: DRUM2's 8 pads (GRV_TRK_DRUM0..7) + one monophonic synth track (GRV_TRK_SYNTH) + one monophonic 303 track (GRV_TRK_303), all ticking off one shared clock but each with its own independent step position/length (polymetric — see grvLen[]). One track's full pattern is shown/edited across the ENTIRE 4x8 grid at a time (grvFocusTrack, cycled via joystick X) instead of DR2's beat.step.micro hierarchy — this "what you see is what you press" layout is the whole reason this mode exists.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (7), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (6), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2)

Called from: [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1004 | `grvTrackAudible(uint8_t t)` | True if the given track is currently audible under the mute/solo rules. |  |
| 1011 | `grvRecomputeActivePatFilled()` | Recomputes grvPatFilled[grvActivePat] from the live buffers — call after any edit that might empty or fill the active pattern. | playDrum |
| 1024 | `grvTriggerDrum(uint8_t pad, uint8_t step, unsigned long stepMs)` | Triggers one drum-track step: normal hit, 50%-probability gate, or a ratchet (deferred second hit at half the step interval, mirrors dr2's DBL handling at 10... | millis, playDrum, random |
| 1039 | `grvTriggerSynth(uint8_t step)` | Triggers the synth track's step (mirrors dr2TriggerSynth, 496-501, but reads GROOVE's own step data and applies ACC as a velocity boost like the 303/syseq al... | audioNoteOff, audioNoteOn, millis |
| 1053 | `grvTriggerT303(uint8_t step)` | Triggers the 303 track's step: accent (louder vel) or slide (pitch-bend glide from the previously-sounding note) — exact mirror of the 303S/SYSEQ/GEST2 share... | audioT303NoteOff, audioT303NoteOn, audioT303PitchBend, millis |

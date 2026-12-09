# src/main.cpp § SEQUENCER TRANSPORT

src/main.cpp, lines 9817-10948, 9 functions.

> The current mode's play / stop: B1 (short press) and the computer's MIDI Start / Stop share it. -1: this mode has no transport.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (36), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (20), [src/project.inc](./src_project_inc.md) (19), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (18), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (8), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (8), [src/midi_usb.cpp](./src_midi_usb_cpp.md) (7), [simulator/sim_midi.cpp](./simulator_sim_midi_cpp.md) (7), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (7), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (7), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (6), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (5)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (6)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9817 | `seqIsPlaying()` | The current mode's play / stop: B1 (short press) and the computer's MIDI Start / Stop share it. | midiClockOutRestart |
| 9831 | `seqTransportToggle(bool local)` | `local`: B1 (GrvEP is the master: tell the computer, MIDI Start / Stop), not the computer's own Start / Stop. | audioNoteOff, audioT303NoteOff, audioT303PitchBend, extClockActive, midiClockOutRestart, midiRealtime, millis, seqIsPlaying +1 |
| 9950 | `seqSetPlaying(bool play)` |  | seqIsPlaying, seqTransportToggle |
| 9964 | `smpKeyRC(int i, int& r, int& c)` |  |  |
| 9970 | `amPath(int fi)` |  |  |
| 9973 | `smpAutomap()` |  | amPath, audioClearAllKeys, audioLoadKey, isAudioFile, smpKeyRC |
| 10004 | `smpAutoRefill()` |  | amPath, audioKeyError, audioKeyLoaded, audioLoadKey, grvSdStatus, handleButtonLogical, ldEnc, ldLoad +16 |
| 10046 | `handleButton(uint8_t rawBtn, bool pressed)` |  | btnMap, fm1ClearAskClose, fxTriggerBtn, handleButtonLogical, millis, pjFnKey, pjIsOpen |
| 10075 | `handleButtonLogical(uint8_t btn, bool pressed)` |  | androidPickFolder, audioAllNotesOff, audioApplyGranular2Splits, audioClearAllKeys, audioDJIsLoaded, audioDJIsPlaying, audioDJPlayPause, audioDJSetReverse +73 |

# src/main.cpp § SEQUENCER TRANSPORT

src/main.cpp, lines 9319-10332, 9 functions.

> The current mode's play / stop: B1 (short press) and the computer's MIDI Start / Stop share it. -1: this mode has no transport.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (33), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (18), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (18), [src/project.inc](./src_project_inc.md) (15), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (9), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (9), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (8), [src/midi_usb.cpp](./src_midi_usb_cpp.md) (7), [simulator/sim_midi.cpp](./simulator_sim_midi_cpp.md) (7), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (6), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (5), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (5)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (6), [src/beat_menu.inc](./src_beat_menu_inc.md) (2), [src/modes/micro.inc](./src_modes_micro_inc.md) (2), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (2), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (1), [src/modes/onde.inc](./src_modes_onde_inc.md) (1), [src/modes/serum.inc](./src_modes_serum_inc.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9319 | `seqIsPlaying()` | The current mode's play / stop: B1 (short press) and the computer's MIDI Start / Stop share it. | midiClockOutRestart |
| 9332 | `seqTransportToggle(bool local)` | `local`: B1 (GrvEP is the master: tell the computer, MIDI Start / Stop), not the computer's own Start / Stop. | audioT303NoteOff, audioT303PitchBend, extClockActive, midiClockOutRestart, midiRealtime, millis, seqIsPlaying, synsNoteOff |
| 9442 | `seqSetPlaying(bool play)` |  | seqIsPlaying, seqTransportToggle |
| 9456 | `smpKeyRC(int i, int& r, int& c)` |  |  |
| 9462 | `amPath(int fi)` |  |  |
| 9465 | `smpAutomap()` |  | amPath, audioClearAllKeys, audioLoadKey, isAudioFile, smpKeyRC |
| 9496 | `smpAutoRefill()` |  | amPath, audioKeyError, audioKeyLoaded, audioLoadKey, flEnc, flModeBtn, grvSdStatus, handleButtonLogical +21 |
| 9543 | `handleButton(uint8_t rawBtn, bool pressed)` |  | arClose, arIsOpen, arOpen, arpModeOk, bmClose, bmF2Undo, bmIsOpen, bmMode +11 |
| 9629 | `handleButtonLogical(uint8_t btn, bool pressed)` |  | androidPickFolder, audioAllNotesOff, audioApplyGranular2Splits, audioClearAllKeys, audioDJIsLoaded, audioDJIsPlaying, audioDJPlayPause, audioDJSetReverse +73 |

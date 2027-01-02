# src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)

src/main.cpp, lines 1170-1307, 9 functions.

> One bank per sequencer: GEST's 8 slots (g_*Pats), the live buffers (drum2Seq*, s303s2*, syseq*, ss2*) holding the active one. Each sequencer's B4 (PAT/CLR): short = the next of the first SEQ_PATS_B4 patterns, held = clear the active one; GEST picks any of the 8. Picking a pattern first stores the live one in its slot, so an edit or a clear is kept (the owner, 2026-11-13). Slot 1 starts empty, 2-5 with the factory patterns (initGestPresets()), 6-8 empty.

Calls into: [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (3), [src/felucca_host.c](./src_felucca_host_c.md) (2), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (1), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (10), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (5), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (5), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/project.inc](./src_project_inc.md) (2), [src/modes/gest_song.inc](./src_modes_gest_song_inc.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1170 | `seqPatStore(uint8_t si)` |  | ss2PadUsed |
| 1201 | `synsFeLoad()` |  | audioFeLoad, fe_inst_count, fe_inst_name |
| 1205 | `synsNoteOn(uint8_t n, float v)` |  | audioFeNoteOn |
| 1206 | `synsNoteOff(uint8_t n)` |  | audioFeNoteOff |
| 1207 | `syseqSilence()` |  | synsNoteOff |
| 1212 | `seqPatLoad(uint8_t si)` | The active slot into the live buffers (an empty slot: silence), the 303 and SYNS picking up at the bar's position. | audioT303NoteOff, fmPatternRelease |
| 1245 | `seqPatSelect(uint8_t si, uint8_t pat)` |  | seqPatLoad, seqPatStore |
| 1251 | `seqPatNext(uint8_t si)` |  | msgShow, seqPatSelect |
| 1256 | `seqPatClear(uint8_t si)` |  | msgShow, seqPatLoad |

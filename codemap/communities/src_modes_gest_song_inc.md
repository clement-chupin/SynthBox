# src/modes/gest_song.inc

src/modes/gest_song.inc, lines 20-146, 12 functions.

Calls into: [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (3), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (2), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (1), [src/main.cpp § GLOBAL / LOCAL VOLUME](./src_main_cpp_GLOBAL_LOCAL_VOLUME.md) (1), [src/main.cpp](./src_main_cpp.md) (1), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (1), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (1), [include/grv_color.h](./include_grv_color_h.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (6), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 20 | `gestSongOn()` |  |  |
| 24 | `gestSetPat(uint8_t si, uint8_t p, bool atBar)` | a row's pattern, set now (stopped, or the transport's start) or at this bar's start (atBar: called from the shared tick at step 0, before dxStepTick(), which... | dxCurPat, dxGestQueueNow, dxGestSetNow, seqAbsStep, seqPatSelect |
| 34 | `gestSongApply(uint8_t idx, bool atBar)` |  | gestSetPat |
| 38 | `gestSongSnap(GestSongStep& s)` | the patterns playing now | gestActive |
| 44 | `gestSongBar()` | the shared tick, at each bar's start (drum2Step == 0, after g_seqBars++), in SONG and not drilled into a mode | gestSongApply, gestSongOn |
| 53 | `gestSongLoopTick()` | loop(), every mode: the song starts with the transport (step 0 is not ticked at the start), stops with it | gestSongApply, gestSongOn |
| 65 | `gestSongKey(uint8_t gr, uint8_t pat)` | a grid key (already picked by GEST's own code): the cursor's scene takes it | gestSongOn |
| 70 | `gestSongCursor(int d)` |  | gestSongApply, grvClamp |
| 75 | `gestSongEnc(int eb)` | encoder B in SONG: the cursor | gestSongCursor, gestSongOn |
| 80 | `gestSongModeBtn(int i, char* lbl, size_t n, bool act)` |  | gestSongApply, gestSongOn, gestSongSnap, msgShow |
| 118 | `gestSongDraw(int y0, int lines)` | the list under GEST's grid (y0: its top; | colRect |
| 136 | `simtGestSong(int k)` | the runner: 0 scenes, 1 the cursor + 1, 2 the scene playing + 1 (0: not running), 3 the cursor's bars, 4 the play mode (0 LOOP 1 LIVE 2 SONG) |  |

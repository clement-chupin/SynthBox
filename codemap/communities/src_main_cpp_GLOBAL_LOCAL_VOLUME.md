# src/main.cpp § GLOBAL / LOCAL VOLUME

src/main.cpp, lines 7623-7814, 9 functions.

> P1's target for the current context (see gVolGlobal). P1 is an endless encoder: its turn (rawDelta) moves the current target from wherever that target is, so switching context never jumps and nothing has to be caught (the owner did not want the soft pickup, 2026-11-02). GRVEP_POT_PICKUP=1 brings the pickup back for absolute pots with end stops: the pot then only takes over a target once it reaches the stored value.

Calls into: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (1), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1)

Called from: [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (6), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/modes/gest_song.inc](./src_modes_gest_song_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 7623 | `gestFilled(uint8_t si, uint8_t p)` | Row 0 (sequencer 0) is DRUMS's own bank (src/modes/drums2.inc, dxGest*()), the others GEST's (g_patFilled[], gestActPat[]). | dxPatFilled |
| 7624 | `gestActive(uint8_t si)` |  | dxCurPat |
| 7626 | `gestRowOfSi(uint8_t si)` |  |  |
| 7627 | `gestCols()` | the patterns the grid shows: 4 on HWV2's 4 x 4 (the owner: "une grille 4*4 uniquement"), the first board's 8 |  |
| 7639 | `gestDrillSeq()` | the sequencer (gestSeqVol[]'s index) of the mode drilled into from GEST, else -1 | fmSi |
| 7645 | `volTarget()` |  | gestDrillSeq, mixGainApply |
| 7659 | `modeBus(AppMode m)` | P1 in a mode that has its own track in the mixer (MODE_MASTER, audio_engine.h's MixBus) sets that track's gain, the same one as MASTER's line (mixGainStep(),... |  |
| 7675 | `volPotTick()` |  | audioSetOutputOpen, audioSetSampleVolume, audioSetT303Volume, audioSetVolume, gestDrillSeq, hwv2DrawBanner, millis, mixBusBanner +3 |
| 7734 | `drawVolPopup()` |  | gestDrillSeq, hwv2DrawBanner, millis, mixBusBanner, modeBus, volTarget |

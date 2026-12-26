# src/main.cpp § SS2 STATE

src/main.cpp, lines 1014-1169, 15 functions.

> SAMPS = DRUMS with 8 pads of samples (the owner, 2026-11-19: "pour SAMPL, comme pour DRUMS, on en ait que 8, on puisse placer des altérations (reverse, pitch random), et on puisse faire varier le son via les potards"): per pad and step 0 = off, else 1 + its alteration (SS2_NRM, SS2_REV, SS2_RND: a random pitch within ss2Rnd, SS2_P50: one time in two); row 1's key arms a pad's alteration (ss2PadAlt, cycled REV -> RND -> 50%), the steps then place it. P4-P7 = the selected pad's pitch, length (its decay), volume and RND range (relative: endless encoders).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (3), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (26), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (11), [src/project.inc](./src_project_inc.md) (7), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (5), [src/arp_menu.inc](./src_arp_menu_inc.md) (3), [src/beat_menu.inc](./src_beat_menu_inc.md) (3), [src/modes/micro.inc](./src_modes_micro_inc.md) (3), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (3), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1014 | `ss2Played()` |  |  |
| 1023 | `ss2DecayMs(uint8_t p)` | 30 ms .. 3 s |  |
| 1024 | `ss2Gain(uint8_t p)` |  |  |
| 1025 | `ss2PadUsed(uint8_t p)` |  | audioPlayKeyEx |
| 1038 | `ss2PlayPad(uint8_t pad, uint8_t alt, float vel)` | A pad played with an alteration (the steps, and row 1's key: the owner, 2026-11-19, "quand je clic sur l'altération, ça joue l'altération en question"); | audioPlayKeyEx, millis, random, ss2DecayMs, ss2Gain |
| 1079 | `seqStepPut(uint8_t (&note)[N], uint8_t (&len)[N], uint8_t (&vel)[N],...)` |  |  |
| 1100 | `seqStepRemapKeys(R (&keys)[ROWS][COLS], uint8_t step, const uint8_t (&perm...)` |  |  |
| 1108 | `seqStepRemapMask(uint8_t mask, const uint8_t (&perm)[N])` |  |  |
| 1129 | `fmSi(uint8_t t)` | its sequencer in the bank (gestActPat[], g_patFilled[]) |  |
| 1130 | `fmPatOf(uint8_t t)` |  | fmSi |
| 1147 | `seqAbsStep()` |  |  |
| 1148 | `fmLen(uint8_t t)` |  | fmSi |
| 1149 | `fmPos(uint8_t t)` |  | fmLen, seqAbsStep |
| 1150 | `fm1CurLen()` |  | fmLen, fmOct |
| 1153 | `fm1PosNow()` | A track's octave: the keyboard's (noteMap) for the one shown in FM1 / FM2, its own kept value for the other. | fmPatternRelease, fmPos, msgShow, potPopupShow |

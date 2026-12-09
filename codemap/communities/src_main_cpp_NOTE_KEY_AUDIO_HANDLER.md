# src/main.cpp § NOTE KEY AUDIO HANDLER

src/main.cpp, lines 16882-18240, 11 functions.

> ── MIDI + audio wrappers ───────────────────────────────────────────────────── Replace direct audioNoteOn/Off / audioT303NoteOn/Off / audioDrum2Hit calls with these so all playing modes emit USB MIDI alongside audio output.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (26), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (18), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (16), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (15), [src/midi_usb.cpp](./src_midi_usb_cpp.md) (13), [simulator/sim_midi.cpp](./simulator_sim_midi_cpp.md) (13), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (12), [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](./src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) (12), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (9), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (8), [src/main.cpp § ALEA — DRUMS with random SD samples (the owner, 2026-11-21)](./src_main_cpp_ALEA_DRUMS_with_random_SD_samples_the_owner_2026_11_21.md) (7), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (6)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (16), [src/main.cpp § GROOVE STATE (MODE_GROOVE)](./src_main_cpp_GROOVE_STATE_MODE_GROOVE.md) (2), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (1), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (1), [src/modes/beat.inc](./src_modes_beat_inc.md) (1), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16882 | `playNoteOn(uint8_t n, float v)` | ── MIDI + audio wrappers ───────────────────────────────────────────────────── Replace direct audioNoteOn/Off / audioT303NoteOn/Off / audioDrum2Hit calls wit... | audioNoteOn, midiNoteOn |
| 16886 | `playNoteOff(uint8_t n)` |  | audioNoteOff, midiNoteOff |
| 16890 | `playBassOn(uint8_t n, float v)` |  | audioT303NoteOn, midiNoteOn |
| 16894 | `playBassOff(uint8_t n)` |  | audioT303NoteOff, midiNoteOff |
| 16898 | `playI303On(uint8_t n, float v)` |  | audioT303NoteOn, midiNoteOn |
| 16902 | `playI303Off(uint8_t n)` |  | audioT303NoteOff, midiNoteOff |
| 16906 | `playDrum(uint8_t pi, float v, uint8_t pitch, float dec)` |  | audioDrum2Hit, midiDrum |
| 16917 | `drum2PlayMod(uint8_t pi, uint8_t mod, float vel, uint8_t pitch, float ...)` | DRUMS: one hit with its step alteration (0 NRM, 1 50%, 2 RND, 3 DBL), for the sequencer's step and the row-1 key that arms the alteration (it plays what it a... | millis, playDrum, random |
| 16940 | `drum2AltPopup(uint8_t pad, uint8_t mod)` |  | bigPopupShow |
| 16959 | `notePreviewSafeDuringFxOverlay()` | Called from audioHandlerTask (Core 1, priority 22). |  |
| 16975 | `handleNoteKeyAudio(uint8_t row, uint8_t col, bool pressed)` |  | alEnsure, alPatLen, alPickRequest, alPlay, alStepUnlock, applyFxEffect, audioApplyGranular2Splits, audioClockMs +102 |

# src/main.cpp § NOTE KEY AUDIO HANDLER

src/main.cpp, lines 15279-16462, 11 functions.

> ── MIDI + audio wrappers ───────────────────────────────────────────────────── Replace direct audioNoteOn/Off / audioT303NoteOn/Off / audioDrum2Hit calls with these so all playing modes emit USB MIDI alongside audio output.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (22), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (18), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (16), [src/midi_usb.cpp](./src_midi_usb_cpp.md) (13), [simulator/sim_midi.cpp](./simulator_sim_midi_cpp.md) (13), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (12), [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](./src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) (12), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (6), [src/main.cpp § GRANULAR2 STATE](./src_main_cpp_GRANULAR2_STATE.md) (5), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (5), [src/main.cpp § GROOVE STATE (MODE_GROOVE)](./src_main_cpp_GROOVE_STATE_MODE_GROOVE.md) (4)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (16), [src/main.cpp § GROOVE STATE (MODE_GROOVE)](./src_main_cpp_GROOVE_STATE_MODE_GROOVE.md) (2), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (1), [src/modes/beat.inc](./src_modes_beat_inc.md) (1), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (1), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 15279 | `playNoteOn(uint8_t n, float v)` | ── MIDI + audio wrappers ───────────────────────────────────────────────────── Replace direct audioNoteOn/Off / audioT303NoteOn/Off / audioDrum2Hit calls wit... | audioNoteOn, midiNoteOn |
| 15283 | `playNoteOff(uint8_t n)` |  | audioNoteOff, midiNoteOff |
| 15287 | `playBassOn(uint8_t n, float v)` |  | audioT303NoteOn, midiNoteOn |
| 15291 | `playBassOff(uint8_t n)` |  | audioT303NoteOff, midiNoteOff |
| 15295 | `playI303On(uint8_t n, float v)` |  | audioT303NoteOn, midiNoteOn |
| 15299 | `playI303Off(uint8_t n)` |  | audioT303NoteOff, midiNoteOff |
| 15303 | `playDrum(uint8_t pi, float v, uint8_t pitch, float dec)` |  | audioDrum2Hit, midiDrum |
| 15314 | `drum2PlayMod(uint8_t pi, uint8_t mod, float vel, uint8_t pitch, float ...)` | DRUMS: one hit with its step alteration (0 NRM, 1 50%, 2 RND, 3 DBL), for the sequencer's step and the row-1 key that arms the alteration (it plays what it a... | millis, playDrum, random |
| 15337 | `drum2AltPopup(uint8_t pad, uint8_t mod)` |  | bigPopupShow |
| 15356 | `notePreviewSafeDuringFxOverlay()` | Called from audioHandlerTask (Core 1, priority 22). |  |
| 15372 | `handleNoteKeyAudio(uint8_t row, uint8_t col, bool pressed)` |  | applyFxEffect, audioApplyGranular2Splits, audioClockMs, audioDJIsLoaded, audioDJSeek, audioFeNoteOff, audioFeNoteOn, audioKeyLengthMs +81 |

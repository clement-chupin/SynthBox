# src/main.cpp § DJ MODE

src/main.cpp, lines 1465-1743, 2 functions.

> Standalone/performance mode (structure/TEMPLATES.md §3 — no fixed B1-B4 convention required, though B1=FX is kept for consistency with the rest of the app). Two views: browsing (pick a track from the SD card, reusing the same sdFiles[]/sdListDir/ sdCursor machinery as MODE_SAMPLE/MODE_VID) and playing (waveform + transport once a track is loaded). The 4×8 key grid, once playing, doubles as 32 cue points — key N seeks to N/32 of the track, a discoverable way to "navigate inside" a long track without needing continuous joystick scrubbing (see audioDJSeek() for why continuous scrub isn't smooth on this engine — every seek is a real retrigger).

Calls into: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § GRANULAR2 STATE](./src_main_cpp_GRANULAR2_STATE.md) (1)

Called from: [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1465 | `djGateMode()` | B3 cycles the deck's play mode: 0 FWD, 1 REV (the usual transport), 2 FWD+, 3 REV+ — the "+" modes play only while a cue key is held (gate): pressing a key j... | djGateService |
| 1563 | `pkmnApply()` |  | audioAllNotesOff, audioSetEnvelope, audioSetFilter, audioSetShape, audioSetVolume, audioSetWavefold, expApplyFx |

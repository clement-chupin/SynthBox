# src/main.cpp § KEYBOARD LAYOUT

src/main.cpp, lines 3829-3937, 4 functions.

Calls into: [src/midi_usb.cpp](./src_midi_usb_cpp.md) (3), [simulator/sim_midi.cpp](./simulator_sim_midi_cpp.md) (3)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (8), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3829 | `pianoNote(uint8_t row, uint8_t col, uint8_t baseNote)` | Returns MIDI note for piano layout, or 0xFF if the key is silent |  |
| 3836 | `midiModeKeyNote(int row, int col)` | MODE_MIDI: the note key (row, col) sends (-1: none), its layout and octave (the keys' handler and its LEDs for the notes received) | getMidiNote, pianoNote |
| 3849 | `midiFeKnobOut(int k, float norm)` | FM1 / FM2's knobs and joystick out as MIDI (2026-12-04, the owner: "FM1 et MIDI sortie : envoyé les notes/potards/joystick joué"): K1-K4 as MODE_MIDI's P4-P7... | midiCC |
| 3857 | `midiFeJoyOut(float jx, float jy)` |  | midiCC, midiPitchBend |

# src/scale_menu.inc

src/scale_menu.inc, lines 27-362, 30 functions.

Calls into: [src/NoteMap.cpp](./src_NoteMap_cpp.md) (14), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (6), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (5), [include/grv_color.h](./include_grv_color_h.md) (5), [src/main.cpp](./src_main_cpp.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (3), [src/modes/serum.inc](./src_modes_serum_inc.md) (3), [src/modes/onde.inc](./src_modes_onde_inc.md) (3), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (3), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (2)

Called from: [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (18), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (12), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (12), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/modes/onde.inc](./src_modes_onde_inc.md) (6), [src/modes/serum.inc](./src_modes_serum_inc.md) (6), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/arp_menu.inc](./src_arp_menu_inc.md) (3), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (3), [src/beat_menu.inc](./src_beat_menu_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 27 | `scaleNoteMode(AppMode m)` | The modes whose keys play notes through NoteMap (FM1 / FM2 but not a kit: its keys are sounds) | fm1IsKit, slPitchOn |
| 39 | `smIsOpen()` |  |  |
| 41 | `smOpen()` | (one panel at a time) | arClose, bmClose |
| 42 | `smClose()` |  |  |
| 44 | `scaleApplySettings()` | The settings -> NoteMap (boot, and each change) | setRoot, setScale |
| 48 | `smChange(int d)` |  | grvClamp, grvSettingsChanged, scaleApplySettings |
| 57 | `smEnc(int ea, int eb)` |  | grvClamp, smChange |
| 61 | `smPushB()` | the next value (STRUM: +5, past 100 back to -100) | grvSettingsChanged, smChange |
| 65 | `smTick()` | loop(): the joystick, Y the line, X the value (repeated while held, as joyStepY()) | grvClamp, joyStepY, millis, scaleNoteMode, smChange |
| 78 | `smDraw()` | drawScreen(), over the mode | chordNameOf, chordNotes, colRect, noteNameOf, scaleInterval, scaleLongName, scaleSizeOf, smPlayedScan |
| 141 | `smPlayedScan()` | The notes held now (a chord key: the one pressed last; |  |
| 160 | `chordNameOf(const uint8_t* n, int k, char* out, size_t sz)` | A chord's name from its notes (the lowest = the root): C, Dm, G7, Bdim, Fmaj7, Asus4, Cadd9, E5...; | noteNameOf |
| 180 | `simtScale(int what)` | Tests (the simulator's runner, the board's bridge): 0 the scale, 1 the tonic, 2 the panel open, 3 its line |  |
| 182 | `simtPadNote(int r, int c)` | The note HWV2's key (row, col of the 4 x 4, from its top-left) plays in the current layout (-1: no board of 20 keys) | getMidiNote, hwv2Layout, hwv2PadToGrid, hwv2Page |
| 208 | `chordOn(AppMode m)` |  | fm1IsKit |
| 213 | `chordNotes(uint8_t note, uint8_t* out)` | The chord on a note of the keyboard, ascending (returns its size) | scaleInterval, scaleSizeOf |
| 230 | `chPlay(uint8_t mode, uint8_t t, uint8_t note, uint8_t vel, bool on)` |  | fmNoteOff, fmNoteOn, midiNoteOff, midiNoteOn, odNoteOff, odNoteOn, rkNoteOff, rkNoteOn +2 |
| 248 | `chordKeyOn(uint8_t row, uint8_t col, uint8_t note, uint8_t vel, uint...)` | A key pressed in a chord mode: its chord sounds (strummed), its notes in out (REC); | bpmF, chPlay, chordKeyOff, chordNotes, chordOn, millis |
| 271 | `chordKeyOff(uint8_t row, uint8_t col)` |  | chPlay |
| 278 | `chordKeyHeld(uint8_t row, uint8_t col)` |  |  |
| 279 | `chordTick()` | loop(): the strummed notes now due | chPlay, millis |
| 293 | `simtChord(int what, int r, int c)` | Tests: 0 the chord type, 1 the strum, 2 the notes key (r, c) holds sounding, 3 its chord's size (HWV2: the 4 x 4's key, from its top-left) | hwv2Layout, hwv2PadToGrid, hwv2Page |
| 306 | `fm1ChordRec(uint8_t row, uint8_t col, int n)` |  | grvClamp |
| 312 | `rkChordRec(uint8_t row, uint8_t col, int n)` |  | fm1ChordRec |
| 313 | `seChordRec(uint8_t row, uint8_t col, int n)` |  | fm1ChordRec |
| 314 | `chRecHas(uint8_t row, uint8_t col, int n, uint8_t note)` |  |  |
| 318 | `fm1ChordRelease(uint8_t row, uint8_t col)` |  | chRecHas, fm1RecordRelease |
| 329 | `rkChordRelease(uint8_t row, uint8_t col)` |  | chRecHas, rkRecordRelease |
| 340 | `seChordRelease(uint8_t row, uint8_t col)` | (SERUM's: RACK's on its sequencer, namespace serseq) | chRecHas, rkRecordRelease |
| 351 | `odChordRelease(uint8_t row, uint8_t col)` | (ONDE's: RACK's on its sequencer, namespace ondeseq) | chRecHas, rkRecordRelease |

# src/arp_menu.inc

src/arp_menu.inc, lines 43-383, 20 functions.

Calls into: [src/main.cpp](./src_main_cpp.md) (11), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (4), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (4), [include/grv_color.h](./include_grv_color_h.md) (4), [src/scale_menu.inc](./src_scale_menu_inc.md) (3), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (3), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (3), [src/modes/serum.inc](./src_modes_serum_inc.md) (2), [src/midi_usb.cpp](./src_midi_usb_cpp.md) (2), [simulator/sim_midi.cpp](./simulator_sim_midi_cpp.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (13), [src/hw_test.cpp](./src_hw_test_cpp.md) (12), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (11), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/beat_menu.inc](./src_beat_menu_inc.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/scale_menu.inc](./src_scale_menu_inc.md) (1), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `arpModeOk(AppMode m)` |  | fm1IsKit, rackFocusKind |
| 49 | `arpOn()` |  | arpModeOk |
| 55 | `arTgtOk()` | The arpeggiator's target (2026-12-22, the owner: "je veux que l'arpège reste actif même quand je sors du mode"): the last mode / track it played in (FM1 / DX... | fm1IsKit, rackFocusKind |
| 62 | `arIsOpen()` |  |  |
| 63 | `arClose()` |  |  |
| 64 | `arOpen()` | (one panel at a time) | bmClose, smClose |
| 66 | `arChange(int d)` |  | grvClamp, grvSettingsChanged |
| 84 | `arEnc(int ea, int eb)` |  | arChange, grvClamp |
| 88 | `arPushB()` |  | arChange, grvSettingsChanged |
| 95 | `arpKey(uint8_t row, uint8_t col, bool pressed)` | ---- the keys (the keys' task): true = the key went to the arpeggiator | arpOn, chordNotes, chordOn, fm1RecordPress, fm1RecordRelease, getMidiNote, grvClamp, rkRecordPress +1 |
| 174 | `arSound(uint8_t note, bool on)` | ---- the sound (loop()) | fmNoteOff, fmNoteOn, midiNoteOff, midiNoteOn, rkNoteOff, rkNoteOn, seNoteOff, seNoteOn |
| 180 | `arAllOff()` |  | arSound |
| 184 | `arStop()` |  | arAllOff |
| 194 | `arSeqTake(AppMode m, uint8_t t, uint8_t note, uint8_t lenSteps)` | The shown track's pattern (fmStepPlay(t) / rkStepPlay(), the shared tick): a step's note held by the arpeggiator for its length instead of sounding. | arTgtOk, seqAbsStep |
| 201 | `arRand()` |  |  |
| 203 | `arPick(const ArNote* h, int n, uint8_t* out)` | The notes of the arpeggio's next step (out), from the held set | arRand, grvClamp |
| 237 | `arpTick()` |  | arAllOff, arPick, arSound, arStop, arTgtOk, arpOn, bpmF, grvClamp +2 |
| 321 | `arTick()` | ---- the panel | arChange, arpModeOk, grvClamp, joyStepY, millis |
| 333 | `arDraw()` |  | colRect, noteNameOf |
| 376 | `simtArp(int what)` | Tests (runner, bridge): 0 open, 1 the mode, 2 the notes held, 3 the notes played since boot, 4 the line, 5 the last note, 6 the notes sounding, 7 the rate, 8... |  |

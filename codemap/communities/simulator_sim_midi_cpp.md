# simulator/sim_midi.cpp

simulator/sim_midi.cpp, lines 12-29, 15 functions.

> sim_midi.cpp — replaces midi_usb.cpp in simulator build (all no-ops)

Called from: [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (9), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/hw_test.cpp](./src_hw_test_cpp.md) (4), [src/main.cpp § KEYBOARD LAYOUT](./src_main_cpp_KEYBOARD_LAYOUT.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (3), [src/arp_menu.inc](./src_arp_menu_inc.md) (2), [src/scale_menu.inc](./src_scale_menu_inc.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 12 | `outMsg(uint8_t a, uint8_t b, uint8_t c)` |  |  |
| 13 | `chOf(uint8_t ch)` |  |  |
| 14 | `midiOutStats(uint32_t* n, uint32_t* last)` |  |  |
| 15 | `midiNoteOn(uint8_t n, uint8_t v, uint8_t ch)` |  | chOf, outMsg |
| 16 | `midiNoteOff(uint8_t n, uint8_t ch)` |  | chOf, outMsg |
| 17 | `midiAllNotesOff(uint8_t)` |  |  |
| 18 | `midiCC(uint8_t cc, uint8_t v, uint8_t ch)` |  | chOf, outMsg |
| 19 | `midiPitchBend(double v, uint8_t ch)` |  | chOf, outMsg |
| 20 | `midiDinBegin()` |  |  |
| 21 | `midiDinRead(uint8_t*, uint8_t*, uint8_t*)` |  |  |
| 22 | `midiDinStats(uint32_t* m, uint32_t* d)` |  |  |
| 23 | `midiDrum(uint8_t, uint8_t)` |  |  |
| 25 | `midiMMC(uint8_t cmd)` |  |  |
| 27 | `midiRealtime(uint8_t b)` |  |  |
| 28 | `midiReadPacket(midiEventPacket_t*)` |  |  |

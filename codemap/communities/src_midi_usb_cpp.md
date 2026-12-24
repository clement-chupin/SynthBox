# src/midi_usb.cpp

src/midi_usb.cpp, lines 16-147, 20 functions.

> MIDI goes out on USB and, on HWV2, on the TRS jacks (2026-12-04, the owner: "coté midi [...] on est 'usb et les ports jack"): a UART at 31250 baud. The IN jack reaches GPIO 38, its line inverted (found with the bridge's midiprobe / midisniff, 2026-12-03: it rests low); the OUT jack's GPIO is not known yet (HWV2_MIDI_TX -1: nothing sent on it). Every message sent goes to both (midiOut()).

Called from: [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (9), [src/hw_test.cpp](./src_hw_test_cpp.md) (8), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (4), [src/main.cpp § KEYBOARD LAYOUT](./src_main_cpp_KEYBOARD_LAYOUT.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/arp_menu.inc](./src_arp_menu_inc.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/scale_menu.inc](./src_scale_menu_inc.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16 | `midiDinBegin()` |  | begin |
| 21 | `dinWrite(const uint8_t* b, int n)` |  | write |
| 26 | `midiDinRead(uint8_t* st, uint8_t* d1, uint8_t* d2)` | The jack's bytes into whole messages (running status, real-time bytes at once, SysEx skipped). |  |
| 56 | `midiDinStats(uint32_t* msgs, uint32_t* dropped)` |  |  |
| 58 | `midiDinBegin()` |  |  |
| 59 | `midiDinRead(uint8_t*, uint8_t*, uint8_t*)` |  |  |
| 60 | `midiDinStats(uint32_t* msgs, uint32_t* dropped)` |  |  |
| 61 | `dinWrite(const uint8_t*, int)` |  |  |
| 75 | `outNote(uint8_t a, uint8_t b, uint8_t c)` |  |  |
| 76 | `midiOutStats(uint32_t* n, uint32_t* last)` |  |  |
| 77 | `chOf(uint8_t ch)` | 1..16 -> 0..15 |  |
| 79 | `midiNoteOn(uint8_t note, uint8_t vel, uint8_t ch)` |  | chOf, dinWrite, outNote |
| 87 | `midiNoteOff(uint8_t note, uint8_t ch)` |  | chOf, dinWrite, outNote |
| 95 | `midiAllNotesOff(uint8_t ch)` |  | chOf, dinWrite |
| 102 | `midiCC(uint8_t cc, uint8_t val, uint8_t ch)` |  | chOf, dinWrite, outNote |
| 110 | `midiPitchBend(double val, uint8_t ch)` |  | chOf, dinWrite, outNote |
| 120 | `midiDrum(uint8_t pad, uint8_t vel)` |  | midiNoteOff, midiNoteOn |
| 125 | `midiRealtime(uint8_t status)` |  | dinWrite |
| 132 | `midiMMC(uint8_t cmd)` |  | dinWrite |
| 143 | `midiReadPacket(midiEventPacket_t* pkt)` |  |  |

#pragma once
#include <stdint.h>

// MIDI channel assignments (1-indexed, GM-compatible)
#define MIDI_CH_SYNTH  1   // all melodic modes
#define MIDI_CH_BASS   2   // 303 / acid bass
#define MIDI_CH_DRUM  10   // drums (GM channel 10)

void midiNoteOn(uint8_t note, uint8_t vel, uint8_t ch);
void midiNoteOff(uint8_t note, uint8_t ch);
void midiAllNotesOff(uint8_t ch);
void midiCC(uint8_t cc, uint8_t val, uint8_t ch);
void midiPitchBend(double val, uint8_t ch);

// One-byte real-time message: 0xF8 clock, 0xFA start, 0xFB continue, 0xFC stop. Never blocks (dropped when the USB FIFO is full).
void midiRealtime(uint8_t status);
// MIDI Machine Control transport (SysEx F0 7F 7F 06 cmd F7, to every device): FL Studio's generic
// controller takes it as Play / Stop. cmd: 0x01 stop, 0x02 play, 0x06 record.
#define MMC_STOP   0x01
#define MMC_PLAY   0x02
#define MMC_RECORD 0x06
void midiMMC(uint8_t cmd);

// HWV2's MIDI jacks (a UART: IN on GPIO 38; OUT's pin unknown): started in setup(), polled by midiService() (one whole message each
// true: status, data 1, data 2; a real-time byte alone), counted for the bridge (midiDinStats()). Empty elsewhere.
void midiDinBegin();
bool midiDinRead(uint8_t* st, uint8_t* d1, uint8_t* d2);
void midiDinStats(uint32_t* msgs, uint32_t* dropped);
// Every message sent, counted, and the last one (status << 16 | d1 << 8 | d2): the tests
void midiOutStats(uint32_t* n, uint32_t* last);

// Pad 0-7 → GM drum note, channel 10 (noteOn + immediate noteOff)
void midiDrum(uint8_t pad, uint8_t vel);

#if CONFIG_TINYUSB_MIDI_ENABLED
#include "USB.h"
#include "USBMIDI.h"
bool midiReadPacket(midiEventPacket_t* pkt);
#endif

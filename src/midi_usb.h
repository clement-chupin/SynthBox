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

// Pad 0-7 → GM drum note, channel 10 (noteOn + immediate noteOff)
void midiDrum(uint8_t pad, uint8_t vel);

#if CONFIG_TINYUSB_MIDI_ENABLED
#include "USB.h"
#include "USBMIDI.h"
bool midiReadPacket(midiEventPacket_t* pkt);
#endif

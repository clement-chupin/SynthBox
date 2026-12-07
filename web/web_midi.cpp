// web_midi.cpp — replaces src/midi_usb.cpp in the web build (all no-ops).
// No USB MIDI in a browser — structure/WEB_SIMULATOR.md's own documented
// limitation. Identical to simulator/sim_midi.cpp.

#include "../src/midi_usb.h"
#include "hal/USB.h"
#include "hal/USBMIDI.h"

USBClass     USB;
USBMIDIClass USBMIDI;

void midiNoteOn(uint8_t, uint8_t, uint8_t)   {}
void midiNoteOff(uint8_t, uint8_t)            {}
void midiAllNotesOff(uint8_t)                 {}
void midiCC(uint8_t, uint8_t, uint8_t)        {}
void midiPitchBend(double, uint8_t)           {}
void midiDrum(uint8_t, uint8_t)               {}
void midiRealtime(uint8_t)                    {}
void midiMMC(uint8_t)                         {}
void midiDinBegin() {}
bool midiDinRead(uint8_t*, uint8_t*, uint8_t*) { return false; }
void midiDinStats(uint32_t* m, uint32_t* d)    { *m = *d = 0; }
void midiOutStats(uint32_t* n, uint32_t* l)    { *n = *l = 0; }
bool midiReadPacket(midiEventPacket_t*)        { return false; }

// sim_midi.cpp — replaces midi_usb.cpp in simulator build (all no-ops)

#include "../src/midi_usb.h"
#include "../simulator/hal/USB.h"
#include "../simulator/hal/USBMIDI.h"

USBClass    USB;
USBMIDIClass USBMIDI;

uint32_t g_simMidiNotesOut = 0;               // note-ons sent to the computer (the test runner's "notesout")
void midiNoteOn(uint8_t, uint8_t, uint8_t)   { g_simMidiNotesOut++; }
void midiNoteOff(uint8_t, uint8_t)            {}
void midiAllNotesOff(uint8_t)                 {}
void midiCC(uint8_t, uint8_t, uint8_t)        {}
void midiPitchBend(double, uint8_t)           {}
void midiDrum(uint8_t, uint8_t)               {}
int      g_simMidiMMC = -1;                    // last MMC command sent (the test runner's "mmc")
void midiMMC(uint8_t cmd)                     { g_simMidiMMC = cmd; }
uint32_t g_simMidiClockOut = 0;               // 0xF8 sent (the test runner's "clkout")
void midiRealtime(uint8_t b)                  { if (b == 0xF8) g_simMidiClockOut++; }
bool midiReadPacket(midiEventPacket_t*)        { return false; }

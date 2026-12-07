// sim_midi.cpp — replaces midi_usb.cpp in simulator build (all no-ops)

#include "../src/midi_usb.h"
#include "../simulator/hal/USB.h"
#include "../simulator/hal/USBMIDI.h"

USBClass    USB;
USBMIDIClass USBMIDI;

uint32_t g_simMidiNotesOut = 0;               // note-ons sent to the computer (the test runner's "notesout")
static uint32_t s_outN = 0, s_outLast = 0;    // every message sent and the last (the runner's midiout / midilast)
static void outMsg(uint8_t a, uint8_t b, uint8_t c) { s_outN++; s_outLast = (uint32_t)a << 16 | (uint32_t)b << 8 | c; }
static uint8_t chOf(uint8_t ch) { return (uint8_t)((ch ? ch - 1 : 0) & 15); }
void midiOutStats(uint32_t* n, uint32_t* last) { *n = s_outN; *last = s_outLast; }
void midiNoteOn(uint8_t n, uint8_t v, uint8_t ch) { g_simMidiNotesOut++; outMsg(0x90 | chOf(ch), n, v ? v : 1); }
void midiNoteOff(uint8_t n, uint8_t ch)       { outMsg(0x80 | chOf(ch), n, 0); }
void midiAllNotesOff(uint8_t)                 {}
void midiCC(uint8_t cc, uint8_t v, uint8_t ch) { outMsg(0xB0 | chOf(ch), cc, v); }
void midiPitchBend(double v, uint8_t ch)      { int x = (int)(v * 8191.0) + 8192; x = x < 0 ? 0 : x > 16383 ? 16383 : x; outMsg(0xE0 | chOf(ch), x & 127, x >> 7); }
void midiDinBegin() {}
bool midiDinRead(uint8_t*, uint8_t*, uint8_t*) { return false; }
void midiDinStats(uint32_t* m, uint32_t* d)    { *m = *d = 0; }
void midiDrum(uint8_t, uint8_t)               {}
int      g_simMidiMMC = -1;                    // last MMC command sent (the test runner's "mmc")
void midiMMC(uint8_t cmd)                     { g_simMidiMMC = cmd; }
uint32_t g_simMidiClockOut = 0;               // 0xF8 sent (the test runner's "clkout")
void midiRealtime(uint8_t b)                  { if (b == 0xF8) g_simMidiClockOut++; }
bool midiReadPacket(midiEventPacket_t*)        { return false; }

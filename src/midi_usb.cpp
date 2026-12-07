#include "midi_usb.h"

// MIDI goes out on USB and, on HWV2, on the TRS jacks (2026-12-04, the owner: "coté midi [...] on est 'usb et les ports jack"): a UART at
// 31250 baud. The IN jack reaches GPIO 38, its line inverted (found with the bridge's midiprobe / midisniff, 2026-12-03: it rests low);
// the OUT jack's GPIO is not known yet (HWV2_MIDI_TX -1: nothing sent on it). Every message sent goes to both (midiOut()).
#if defined(GRVEP_HWV2) && defined(ESP_PLATFORM) && !defined(SIMULATOR)
#define MIDI_DIN 1
#include <Arduino.h>
#ifndef HWV2_MIDI_RX
#define HWV2_MIDI_RX 38
#endif
#ifndef HWV2_MIDI_TX
#define HWV2_MIDI_TX -1
#endif
static bool s_dinOn = false;
void midiDinBegin() {
    Serial1.setRxBufferSize(512);
    Serial1.begin(31250, SERIAL_8N1, HWV2_MIDI_RX, HWV2_MIDI_TX, true);
    s_dinOn = true;
}
static void dinWrite(const uint8_t* b, int n) { if (s_dinOn && HWV2_MIDI_TX >= 0) Serial1.write(b, (size_t)n); }
// The jack's bytes into whole messages (running status, real-time bytes at once, SysEx skipped). The line gives a few 0x00 after a byte
// (breaks: 3 after every clock byte, 2026-12-04): a 0x00 right after a status, a real-time byte or another dropped 0x00 is dropped (a
// note 0 / a CC 0 right after its status is lost with them; to check with notes played into the jack).
static uint32_t s_dinMsgs = 0, s_dinDropped = 0;
bool midiDinRead(uint8_t* st, uint8_t* d1, uint8_t* d2) {
    static uint8_t run = 0, need = 0, got = 0, a = 0;
    static bool sysex = false, junkable = true;
    if (!s_dinOn) return false;
    while (Serial1.available()) {
        const uint8_t b = (uint8_t)Serial1.read();
        if (b >= 0xF8) { junkable = true; *st = b; *d1 = *d2 = 0; s_dinMsgs++; return true; }   // real-time: anywhere
        if (b == 0x00 && junkable) { s_dinDropped++; continue; }
        junkable = false;
        if (b & 0x80) {
            junkable = true;
            sysex = b == 0xF0;
            if (b >= 0xF0) { run = 0; if (b == 0xF1 || b == 0xF3) { run = b; need = 1; got = 0; } else if (b == 0xF2) { run = b; need = 2; got = 0; } continue; }
            run = b; got = 0;
            need = (b & 0xF0) == 0xC0 || (b & 0xF0) == 0xD0 ? 1 : 2;
            continue;
        }
        if (sysex || !run) continue;
        if (got == 0) {
            a = b; got = 1;
            if (need == 1) { *st = run; *d1 = a; *d2 = 0; got = 0; if (run >= 0xF0) run = 0; s_dinMsgs++; return true; }
            continue;
        }
        *st = run; *d1 = a; *d2 = b; got = 0;
        if (run >= 0xF0) run = 0;
        s_dinMsgs++;
        return true;
    }
    return false;
}
void midiDinStats(uint32_t* msgs, uint32_t* dropped) { *msgs = s_dinMsgs; *dropped = s_dinDropped; }
#else
void midiDinBegin() {}
bool midiDinRead(uint8_t*, uint8_t*, uint8_t*) { return false; }
void midiDinStats(uint32_t* msgs, uint32_t* dropped) { *msgs = *dropped = 0; }
static inline void dinWrite(const uint8_t*, int) {}
#endif

#if CONFIG_TINYUSB_MIDI_ENABLED
#include "USB.h"
#include "USBMIDI.h"
USBMIDI usbMIDI("GrvEP");
#endif

// GM drum notes for pads 0-7: Kick, Snare, ClosedHH, OpenHH, Clap, FloorTom, MidTom, Crash
// 2026-11-25: DRUM2's pads are KK1 SN1 CHH OHH, then the FX drums ZAP SWP BLP RIS (on GM percussion that is not a kit's)
static const uint8_t kDrumGM[8] = { 36, 38, 42, 46, 54, 56, 70, 75 };

static uint32_t s_outN = 0, s_outLast = 0;   // the messages sent (the tests': midiout / midilast)
static inline void outNote(uint8_t a, uint8_t b, uint8_t c) { s_outN++; s_outLast = (uint32_t)a << 16 | (uint32_t)b << 8 | c; }
void midiOutStats(uint32_t* n, uint32_t* last) { *n = s_outN; *last = s_outLast; }
static inline uint8_t chOf(uint8_t ch) { return (uint8_t)((ch ? ch - 1 : 0) & 15); }   // 1..16 -> 0..15

void midiNoteOn(uint8_t note, uint8_t vel, uint8_t ch) {
#if CONFIG_TINYUSB_MIDI_ENABLED
    usbMIDI.noteOn(note, vel ? vel : 1, ch);
#endif
    const uint8_t m[3] = {(uint8_t)(0x90 | chOf(ch)), (uint8_t)(note & 127), (uint8_t)((vel ? vel : 1) & 127)};
    outNote(m[0], m[1], m[2]);
    dinWrite(m, 3);
}
void midiNoteOff(uint8_t note, uint8_t ch) {
#if CONFIG_TINYUSB_MIDI_ENABLED
    usbMIDI.noteOff(note, 0, ch);
#endif
    const uint8_t m[3] = {(uint8_t)(0x80 | chOf(ch)), (uint8_t)(note & 127), 0};
    outNote(m[0], m[1], m[2]);
    dinWrite(m, 3);
}
void midiAllNotesOff(uint8_t ch) {
#if CONFIG_TINYUSB_MIDI_ENABLED
    for (int n = 0; n < 128; n++) usbMIDI.noteOff((uint8_t)n, 0, ch);
#endif
    const uint8_t m[3] = {(uint8_t)(0xB0 | chOf(ch)), 123, 0};   // (the jack: All Notes Off, not 128 note-offs at 31250 baud)
    dinWrite(m, 3);
}
void midiCC(uint8_t cc, uint8_t val, uint8_t ch) {
#if CONFIG_TINYUSB_MIDI_ENABLED
    usbMIDI.controlChange(cc, val, ch);
#endif
    const uint8_t m[3] = {(uint8_t)(0xB0 | chOf(ch)), (uint8_t)(cc & 127), (uint8_t)(val & 127)};
    outNote(m[0], m[1], m[2]);
    dinWrite(m, 3);
}
void midiPitchBend(double val, uint8_t ch) {
#if CONFIG_TINYUSB_MIDI_ENABLED
    usbMIDI.pitchBend(val, ch);
#endif
    int v = (int)(val * 8191.0) + 8192;
    v = v < 0 ? 0 : v > 16383 ? 16383 : v;
    const uint8_t m[3] = {(uint8_t)(0xE0 | chOf(ch)), (uint8_t)(v & 127), (uint8_t)(v >> 7)};
    outNote(m[0], m[1], m[2]);
    dinWrite(m, 3);
}
void midiDrum(uint8_t pad, uint8_t vel) {
    uint8_t gm = (pad < 8) ? kDrumGM[pad] : 36;
    midiNoteOn(gm, vel ? vel : 1, 10);
    midiNoteOff(gm, 10);
}
void midiRealtime(uint8_t status) {
#if CONFIG_TINYUSB_MIDI_ENABLED
    midiEventPacket_t p = {0x0F, status, 0, 0};   // CIN 0xF: a single byte
    usbMIDI.writePacket(&p);
#endif
    dinWrite(&status, 1);
}
void midiMMC(uint8_t cmd) {
#if CONFIG_TINYUSB_MIDI_ENABLED
    midiEventPacket_t a = {0x04, 0xF0, 0x7F, 0x7F};   // CIN 0x4: SysEx start / continue, 3 bytes
    midiEventPacket_t b = {0x07, 0x06, cmd, 0xF7};    // CIN 0x7: SysEx ends with 3 bytes
    usbMIDI.writePacket(&a);
    usbMIDI.writePacket(&b);
#endif
    const uint8_t m[6] = {0xF0, 0x7F, 0x7F, 0x06, cmd, 0xF7};
    dinWrite(m, 6);
}
#if CONFIG_TINYUSB_MIDI_ENABLED
bool midiReadPacket(midiEventPacket_t* pkt) {
    return usbMIDI.readPacket(pkt);
}
#endif

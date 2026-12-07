#pragma once
#include <Arduino.h>
#include "keyboard.h"

enum Scale : uint8_t {
    SCALE_CHROMATIC,
    SCALE_MAJOR,
    SCALE_MINOR,
    SCALE_PENTATONIC,
    SCALE_BLUES,
    SCALE_HARMONIC_MINOR,
    // 2026-12-07 (the owner: "choisir un scaling pour mon clavier"): appended, the first six keep their numbers (SCALE_ARP's keys)
    SCALE_PENTA_MAJOR,
    SCALE_DORIAN,
    SCALE_PHRYGIAN,
    SCALE_LYDIAN,
    SCALE_MIXOLYDIAN,
    SCALE_WHOLE_TONE,
    SCALE_COUNT
};

const char* scaleName(Scale s);
const char* scaleLongName(Scale s);       // the GAMME panel's name (French, as the screen's other words)
uint8_t scaleSizeOf(Scale s);             // its notes in an octave (12: chromatic)
uint8_t scaleInterval(Scale s, int deg);  // its degree's semitones above the tonic (deg 0..size-1)
const char* noteNameOf(int semi);         // C, C#, ... B

class NoteMap {
public:
    void setScale(Scale s);
    void nextScale();
    Scale getScale() const { return _scale; }

    void setRoot(uint8_t semi);            // the tonic, 0 = C .. 11 = B: every note shifted up by it
    uint8_t getRoot() const { return _root; }

    void setOctave(int8_t oct);
    void nextOctave();
    int8_t getOctave() const { return _octave; }

    uint8_t getMidiNote(uint8_t row, uint8_t col) const;
    uint8_t getMidiNoteByIdx(int idx) const;
    bool isNoteKey(uint8_t row, uint8_t col) const;
    bool isMenuKey(uint8_t row, uint8_t col) const;
    uint8_t getMenuButton(uint8_t row, uint8_t col) const;

private:
    Scale _scale = SCALE_CHROMATIC;
    int8_t _octave = 0;
    uint8_t _root = 0;
    void buildMap();
    uint8_t _noteMap[KBD_NOTE_ROWS][KBD_COLS] = {};
};

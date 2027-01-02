// ==================== GAMME: the keyboard's scale (2026-12-07) ====================
// The owner: "pour tous les modes où je joue des notes, j'aimerais pouvoir choisir un scaling pour mon clavier, accessible dans un menu en
// double cliquant sur FX". A panel over the mode (as the REC panel, src/project.inc): GAMME (NoteMap's 12 scales) and TONIQUE (C..B).
// The keys go on playing while it is open (to hear the scale). Encoder B turned / the joystick's Y = the line, A turned / the joystick's X
// = its value, B pushed = the next value; FX pressed again, A pushed or the menu close it. The choice is kept in the settings (g_set.scale /
// .root, the flash) and applies to every mode whose keys play NoteMap's notes. On HWV2 the 16 keys are 16 different notes of the scale (hwv2NotesStride()), no
// key lit for the scale (2026-12-07, the owner: "je ne veux pas de touches allumées ou redondantes").
// Included at the end of main.cpp.

static bool s_smOpen = false;
static uint8_t s_smCur = 0;   // 0 GAMME, 1 TONIQUE, 2 ACCORD, 3 STRUM
enum { SM_LINES = 4 };
static const char* const kChordName[CHORD_COUNT] = {"OFF", "TRIADE", "7EME", "SUS2", "SUS4", "ADD9", "6TE", "QUINTE", "OUVERT"};
enum { CH_MAX = 4 };
static int chordNotes(uint8_t note, uint8_t* out);
// What the keys play, shown in the panel (2026-12-12, the owner: "une fois le pop up de scale affiché, affiche l'accord / la note
// actuellement joué"): the last chord / notes, ">" while held
static uint8_t s_smPlay[8], s_smPlayN = 0; static bool s_smPlayHeld = false;
static int8_t s_chLastR = -1, s_chLastC = -1;   // the chord key pressed last (chordKeyOn())
static void smPlayedScan();
struct ChKey { uint8_t n, mode, track, vel; uint8_t note[CH_MAX]; uint32_t due[CH_MAX]; uint8_t sounding; };   // due 0: none pending
PSRAM_TABLE(s_chKey, ChKey[KBD_NOTE_ROWS][KBD_COLS]);   // (2026-12-22: PSRAM, the internal heap was ~10 KB)
#define s_chKey PSRAM_TAB(s_chKey)
static void chordNameOf(const uint8_t* n, int k, char* out, size_t sz);

// The modes whose keys play notes through NoteMap (FM1 / FM2 but not a kit: its keys are sounds)
static bool scaleNoteMode(AppMode m) {
    switch (m) {
        case MODE_FELUCA: return !fm1IsKit(fm1Inst);
        case MODE_RACK: case MODE_SERUM: case MODE_ONDE: case MODE_SYSEQ: case MODE_303S: case MODE_303S2: case MODE_STONE: case MODE_LIGHTPLAY: return true;
#ifdef GRVEP_HWV2
        case MODE_MIDI: return true;   // (2026-12-14: its keys in fourths and the GAMME, F3 twice)
#endif
        case MODE_SLICER: return slPitchOn();   // (PITCH PLAY)
        case MODE_GENE: return true;   // (its genes are degrees of the GAMME)
        default: return false;
    }
}
static bool smIsOpen() { return s_smOpen; }
static AppMode s_smMode = MODE_SAMPLE; static uint8_t s_smEd = 0;   // the mode it was opened in (FM1 / DX7: its track)
static void smOpen() { bmClose(); arClose(); s_smOpen = true; s_smCur = 0; s_smMode = currentMode; s_smEd = fmEd; }   // (one panel at a time)
static void smClose() { s_smOpen = false; }
// The settings -> NoteMap (boot, and each change)
static void scaleApplySettings() {
    noteMap.setScale((Scale)(g_set.scale < SCALE_COUNT ? g_set.scale : 0));
    noteMap.setRoot(g_set.root % 12);
}
static void smChange(int d) {
    if (!d) return;
    if (s_smCur == 0) g_set.scale = (uint8_t)(((int)g_set.scale + d % SCALE_COUNT + SCALE_COUNT) % SCALE_COUNT);
    else if (s_smCur == 1) g_set.root = (uint8_t)(((int)g_set.root + d % 12 + 12) % 12);
    else if (s_smCur == 2) g_set.chord = (uint8_t)(((int)g_set.chord + d % CHORD_COUNT + CHORD_COUNT) % CHORD_COUNT);
    else g_set.strum = (int8_t)grvClamp((int)g_set.strum + 5 * d, -100, 100);   // (5 % a detent)
    scaleApplySettings();
    grvSettingsChanged();
}
static void smEnc(int ea, int eb) {
    if (eb) s_smCur = (uint8_t)grvClamp((int)s_smCur + eb, 0, SM_LINES - 1);
    smChange(ea);
}
static void smPushB() {   // the next value (STRUM: +5, past 100 back to -100)
    if (s_smCur == 3 && g_set.strum >= 100) { g_set.strum = -100; grvSettingsChanged(); return; }
    smChange(1);
}
static void smTick() {   // loop(): the joystick, Y the line, X the value (repeated while held, as joyStepY())
    static uint32_t nY = 0, nX = 0;
    // closed by the menu, or as soon as its mode is left (2026-12-12, the owner: "si je sors du mode, sors également des menus F2 ou F3")
    if (s_smOpen && (menuOpen || currentMode != s_smMode || (currentMode == MODE_FELUCA && fmEd != s_smEd) || !scaleNoteMode(currentMode)))
        s_smOpen = false;
    if (!s_smOpen) { nY = nX = 0; return; }
    if (const int d = joyStepY(nY)) s_smCur = (uint8_t)grvClamp((int)s_smCur + d, 0, SM_LINES - 1);   // (down = the line below; 2026-12-18: it was inverted)
    const float jx = cachedJoyX / 64.0f;
    const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
    const uint32_t now = millis();
    if (!dx) nX = 0;
    else if (!nX || (int32_t)(now - nX) >= 0) { nX = now + (nX ? 150 : 350); smChange(dx); }
}
static void smDraw() {   // drawScreen(), over the mode
    if (!s_smOpen) return;
    const int x = 8, y = 22, w = 112, h = 106;
    smPlayedScan();
    oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
    oled.drawFrame(x, y, w, h);
    oled.drawBox(x, y, w, 12);
    oled.setFont(u8g2_font_6x10_tf);
    oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "GAMME"); oled.setDrawColor(1);
    const Scale sc = noteMap.getScale();
    char sb[8]; snprintf(sb, sizeof sb, g_set.strum ? "%+d%%" : "0%%", g_set.strum);
    const char* vals[SM_LINES] = {scaleLongName(sc), noteNameOf(noteMap.getRoot()), kChordName[g_set.chord < CHORD_COUNT ? g_set.chord : 0], sb};
    static const char* const kLines[SM_LINES] = {"GAMME", "TONIQUE", "ACCORD", "STRUM"};
    for (int i = 0; i < SM_LINES; i++) {
        const int ly = y + 24 + i * 12;
        if (i == s_smCur) { oled.drawBox(x + 2, ly - 9, w - 4, 11); oled.setDrawColor(0); }
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(x + 5, ly, kLines[i]);
        oled.setFont(u8g2_font_6x10_tf);
        oled.drawStr(x + w - 6 - oled.getStrWidth(vals[i]), ly, vals[i]);
        oled.setDrawColor(1);
    }
    // the scale's notes from the tonic; with a chord, the chord on the tonic
    oled.setFont(u8g2_font_5x7_tf);
    char b[48]; int n = 0;
    if (g_set.chord && g_set.chord < CHORD_COUNT) {
        uint8_t ch[CH_MAX];
        const int k = chordNotes((uint8_t)(60 + noteMap.getRoot()), ch);
        n += snprintf(b + n, sizeof b - n, "I:");
        for (int i = 0; i < k; i++) n += snprintf(b + n, sizeof b - n, " %s", noteNameOf(ch[i] % 12));
    } else {
        const int z = scaleSizeOf(sc);
        for (int d = 0; d < z && n < (int)sizeof b - 4; d++)
            n += snprintf(b + n, sizeof b - n, "%s%s", d ? (z > 7 ? "" : " ") : "", noteNameOf(noteMap.getRoot() + scaleInterval(sc, d)));
    }
    oled.drawStr(x + 4, y + 72, b);
    // what the keys play: the chord's name and its notes (a note alone: its name and octave)
    oled.drawFrame(x + 2, y + 76, w - 4, 13);
    if (s_smPlayN) {
        char nm[12] = "", nb[40]; int m = 0;
        if (s_smPlayN >= 2) chordNameOf(s_smPlay, s_smPlayN, nm, sizeof nm);
        else snprintf(nm, sizeof nm, "%s%d", noteNameOf(s_smPlay[0] % 12), s_smPlay[0] / 12 - 1);
        nb[0] = 0;
        if (s_smPlayN >= 2) for (int i = 0; i < s_smPlayN && m < (int)sizeof nb - 4; i++) m += snprintf(nb + m, sizeof nb - m, "%s%s", i ? " " : "", noteNameOf(s_smPlay[i] % 12));
        oled.setFont(u8g2_font_6x10_tf);
        oled.drawStr(x + 5, y + 86, s_smPlayHeld ? ">" : " ");
        oled.drawStr(x + 12, y + 86, nm[0] ? nm : "?");
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(x + w - 6 - oled.getStrWidth(nb), y + 85, nb);
    } else {
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(x + 6, y + 85, "JOUE UNE TOUCHE");
    }
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(x + 4, y + 100, "B:LIGNE A:VAL FX:FIN");
    colRect(x, y, w, h, GC_WHITE);                // (exact rows since the colours are 4 x 1 strips, 2026-12-08)
    colRect(x, y, w, 12, GC_VIOLET);
    colRect(x + 2, y + 24 + s_smCur * 12 - 9, w - 4, 11, GC_YELLOW);
    colRect(x, y + 65, w, 8, GC_CYAN);
    colRect(x + 2, y + 76, w - 4, 13, s_smPlayHeld ? GC_GREEN : GC_WHITE);
}

// The notes held now (a chord key: the one pressed last; else the note modes' held keys), kept as the last played once released
static void smPlayedScan() {
    uint8_t v[8]; int n = 0;
    if (s_chLastR >= 0 && s_chKey[s_chLastR][s_chLastC].n) {
        const ChKey& k = s_chKey[s_chLastR][s_chLastC];
        for (int i = 0; i < k.n && n < 8; i++) v[n++] = k.note[i];
    } else {
        for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
            if (s_chKey[r][c].n) { for (int i = 0; i < s_chKey[r][c].n && n < 8; i++) v[n++] = s_chKey[r][c].note[i]; continue; }
            if (activeNotes[r][c] && n < 8) v[n++] = activeNotes[r][c];
        }
    }
    s_smPlayHeld = n > 0;
    if (!n) return;   // (released: the last stays shown)
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && v[j] < v[j - 1]; j--) { const uint8_t t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; }
    int m = 0;
    for (int i = 0; i < n; i++) if (!m || v[i] != s_smPlay[m - 1]) s_smPlay[m++] = v[i];   // (sorted, no repeat)
    s_smPlayN = (uint8_t)m;
}
// A chord's name from its notes (the lowest = the root): C, Dm, G7, Bdim, Fmaj7, Asus4, Cadd9, E5...; "" if none fits
static void chordNameOf(const uint8_t* n, int k, char* out, size_t sz) {
    out[0] = 0;
    if (k < 2) return;
    uint16_t mask = 0;
    for (int i = 0; i < k; i++) mask |= (uint16_t)(1 << ((n[i] - n[0]) % 12));
    struct Q { uint16_t m; const char* s; };
    #define B(a) (1 << (a))
    static const Q kQ[] = {
        {B(0) | B(4) | B(7), ""}, {B(0) | B(3) | B(7), "m"}, {B(0) | B(3) | B(6), "dim"}, {B(0) | B(4) | B(8), "aug"},
        {B(0) | B(2) | B(7), "sus2"}, {B(0) | B(5) | B(7), "sus4"}, {B(0) | B(4) | B(7) | B(11), "maj7"}, {B(0) | B(4) | B(7) | B(10), "7"},
        {B(0) | B(3) | B(7) | B(10), "m7"}, {B(0) | B(3) | B(6) | B(10), "m7b5"}, {B(0) | B(3) | B(6) | B(9), "dim7"},
        {B(0) | B(3) | B(7) | B(11), "mMaj7"}, {B(0) | B(4) | B(7) | B(9), "6"}, {B(0) | B(3) | B(7) | B(9), "m6"},
        {B(0) | B(2) | B(4) | B(7), "add9"}, {B(0) | B(2) | B(3) | B(7), "madd9"}, {B(0) | B(5) | B(7) | B(10), "7sus4"},
        {B(0) | B(7), "5"}, {B(0) | B(4) | B(8) | B(10), "aug7"}, {B(0) | B(2) | B(6), "sus2b5"}, {B(0) | B(5) | B(6), "sus4b5"},
        {B(0) | B(4) | B(6), "b5"}, {B(0) | B(3) | B(6) | B(11), "dimMaj7"}};
    #undef B
    for (const Q& q : kQ) if (q.m == mask) { snprintf(out, sz, "%s%s", noteNameOf(n[0] % 12), q.s); return; }
}

// Tests (the simulator's runner, the board's bridge): 0 the scale, 1 the tonic, 2 the panel open, 3 its line
int simtScale(int what) { return what == 0 ? (int)noteMap.getScale() : what == 1 ? (int)noteMap.getRoot() : what == 2 ? (int)s_smOpen : (int)s_smCur; }
// The note HWV2's key (row, col of the 4 x 4, from its top-left) plays in the current layout (-1: no board of 20 keys)
int simtPadNote(int r, int c) {
#ifdef GRVEP_HWV2
    int vr, vc;
    hwv2PadToGrid(hwv2Page(), hwv2Layout(), r, c, &vr, &vc);
    return noteMap.getMidiNote((uint8_t)vr, (uint8_t)vc);
#else
    (void)r; (void)c; return -1;
#endif
}

// ==================== GAMME's chords and strum (2026-12-12) ====================
// The owner: "une option qui transforme les notes en chords, que chaque touche du clavier joue une multitude de note en même temps, que
// tous les accords soit dans une gamme harmonieuse définie par [...] Scale et Root", "un réglage de strum en % de bpm [...] de -100 à 100,
// afin de jouer dans un sens ou dans l'autre, ou tout en même temps à 0". ACCORD: the key's note is the chord's root, its other notes are
// the scale's degrees above it (stacked thirds of the scale: always in the GAMME / TONIQUE; the chromatic scale takes the major's degrees
// from the key's note). STRUM: the chord's notes one after the other over |strum| % of a beat (first to last), > 0 upwards, < 0 downwards.
// The polyphonic note modes only (chordOn(): FM1 / DX7 but not a kit, RACK); REC writes the chord's notes on the step (not the strum).
// A key holds its notes until released; a note two held chords share is cut only when the last of them lets it go (s_chRef).

// each chord's scale degrees above its root (the root, degree 0, first; -1 ends)
static const int8_t kChordDeg[CHORD_COUNT][5] = {
    {0, -1}, {0, 2, 4, -1}, {0, 2, 4, 6, -1}, {0, 1, 4, -1}, {0, 3, 4, -1},
    {0, 2, 4, 8, -1}, {0, 2, 4, 5, -1}, {0, 4, 7, -1}, {0, 4, 9, -1}};
static uint8_t s_chRef[4][128];   // [FM / RACK / SERUM]: the held chords sounding each note
static std::mutex s_chMtx;   // the keys' task and loop(): a note's on and off never cross (the plays are inside it)

static bool chordOn(AppMode m) {
    if (!g_set.chord || g_set.chord >= CHORD_COUNT) return false;
    return (m == MODE_FELUCA && !fm1IsKit(fm1Inst)) || m == MODE_RACK || m == MODE_SERUM || m == MODE_ONDE;
}
// The chord on a note of the keyboard, ascending (returns its size)
static int chordNotes(uint8_t note, uint8_t* out) {
    Scale sc = noteMap.getScale();
    int root = noteMap.getRoot();
    if (scaleSizeOf(sc) >= 12) { sc = SCALE_MAJOR; root = note % 12; }   // chromatic: the major chord of the key
    const int z = scaleSizeOf(sc);
    const int pc = ((note - root) % 12 + 12) % 12;
    int d = 0;
    for (int k = 0; k < z; k++) if (scaleInterval(sc, k) <= pc) d = k;   // (a note outside the scale: the degree below)
    const int base = note - scaleInterval(sc, d);                        // that octave's tonic
    int n = 0;
    for (int i = 0; i < 5 && kChordDeg[g_set.chord][i] >= 0 && n < CH_MAX; i++) {
        const int dd = d + kChordDeg[g_set.chord][i];
        const int v = base + 12 * (dd / z) + scaleInterval(sc, dd % z);
        if (v >= 0 && v < 128) out[n++] = (uint8_t)v;
    }
    return n;
}
static void chPlay(uint8_t mode, uint8_t t, uint8_t note, uint8_t vel, bool on) {
    uint8_t& ref = s_chRef[mode == MODE_ONDE ? 3 : mode == MODE_SERUM ? 2 : mode == MODE_RACK][note];
    if (on) {
        if (ref < 255) ref++;
        if (mode == MODE_RACK) { if (ref > 1) rkNoteOff(note); rkNoteOn(note, vel / 127.0f); }
        else if (mode == MODE_SERUM) { if (ref > 1) seNoteOff(note); seNoteOn(note, vel / 127.0f); }
        else if (mode == MODE_ONDE) { if (ref > 1) odNoteOff(note); odNoteOn(note, vel / 127.0f); }
        else { if (ref > 1) fmNoteOff(t, note); fmNoteOn(t, note, vel); midiNoteOn(note, vel, midiChannel); }
    } else {
        if (!ref) return;
        if (--ref) return;   // (another held chord still has it)
        if (mode == MODE_RACK) rkNoteOff(note);
        else if (mode == MODE_SERUM) seNoteOff(note);
        else if (mode == MODE_ONDE) odNoteOff(note);
        else { fmNoteOff(t, note); midiNoteOff(note, midiChannel); }
    }
}
// A key pressed in a chord mode: its chord sounds (strummed), its notes in out (REC); 0 = no chord
static int chordKeyOn(uint8_t row, uint8_t col, uint8_t note, uint8_t vel, uint8_t* out) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || !chordOn(currentMode)) return 0;
    chordKeyOff(row, col);   // (a key pressed again before its release was seen)
    const int n = chordNotes(note, out);
    if (n <= 0) return 0;
    const uint8_t v = (uint8_t)(n >= 3 ? vel * 3 / 4 : vel);   // (a chord no louder than a note played alone)
    const float span = fabsf((float)g_set.strum) / 100.0f * 60000.0f / bpmF();   // first to last note, ms
    const uint32_t now = millis();
    ChKey k = {};
    k.n = (uint8_t)n; k.mode = (uint8_t)currentMode; k.track = fmEd; k.vel = v;
    for (int i = 0; i < n; i++) {
        const int order = g_set.strum >= 0 ? i : n - 1 - i;   // (> 0: the lowest first)
        k.note[i] = out[i];
        const uint32_t dt = n > 1 ? (uint32_t)lrintf(span * order / (n - 1)) : 0;
        k.due[i] = dt ? now + dt : 0;
        if (!dt) k.sounding |= (uint8_t)(1 << i);
    }
    std::lock_guard<std::mutex> lk(s_chMtx);
    s_chKey[row][col] = k;
    s_chLastR = (int8_t)row; s_chLastC = (int8_t)col;
    for (int i = 0; i < n; i++) if (k.sounding & (1 << i)) chPlay(k.mode, k.track, k.note[i], v, true);
    return n;
}
static void chordKeyOff(uint8_t row, uint8_t col) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    std::lock_guard<std::mutex> lk(s_chMtx);
    const ChKey k = s_chKey[row][col];
    s_chKey[row][col].n = 0; s_chKey[row][col].sounding = 0;
    for (int i = 0; i < k.n; i++) if (k.sounding & (1 << i)) chPlay(k.mode, k.track, k.note[i], k.vel, false);
}
static bool chordKeyHeld(uint8_t row, uint8_t col) { return row < KBD_NOTE_ROWS && col < KBD_COLS && s_chKey[row][col].n; }
static void chordTick() {   // loop(): the strummed notes now due
    const uint32_t now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        if (!s_chKey[r][c].n) continue;
        uint8_t fire = 0;
        std::lock_guard<std::mutex> lk(s_chMtx);
        const ChKey k = s_chKey[r][c];
        for (int i = 0; i < k.n; i++)
            if (k.due[i] && (int32_t)(now - k.due[i]) >= 0) { fire |= (uint8_t)(1 << i); s_chKey[r][c].due[i] = 0; }
        s_chKey[r][c].sounding |= fire;
        for (int i = 0; i < k.n; i++) if (fire & (1 << i)) chPlay(k.mode, k.track, k.note[i], k.vel, true);
    }
}
// Tests: 0 the chord type, 1 the strum, 2 the notes key (r, c) holds sounding, 3 its chord's size (HWV2: the 4 x 4's key, from its top-left)
int simtChord(int what, int r, int c) {
    if (what == 0) return g_set.chord;
    if (what == 1) return g_set.strum;
#ifdef GRVEP_HWV2
    { int vr, vc; hwv2PadToGrid(hwv2Page(), hwv2Layout(), r, c, &vr, &vc); r = vr; c = vc; }
#endif
    if (r < 0 || r >= KBD_NOTE_ROWS || c < 0 || c >= KBD_COLS) return -1;
    if (what == 2) return __builtin_popcount(s_chKey[r][c].sounding);
    return s_chKey[r][c].n;
}
// REC of a chord: each of its notes written by the mode's own record (fm1RecordPress() / rkRecordPress()), which follows one slot a key;
// at the release the others get that slot's length, and the step entry's held count loses the extra presses
static uint8_t s_chRecN[KBD_NOTE_ROWS][KBD_COLS], s_chRecNote[KBD_NOTE_ROWS][KBD_COLS][CH_MAX];   // (the notes as written: without the octave)
static void fm1ChordRec(uint8_t row, uint8_t col, int n) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    s_chRecN[row][col] = (uint8_t)n;
    for (int i = 0; i < n && i < CH_MAX; i++)
        s_chRecNote[row][col][i] = (uint8_t)grvClamp((int)s_chKey[row][col].note[i] - 12 * noteMap.getOctave(), 1, 127);
}
static void rkChordRec(uint8_t row, uint8_t col, int n) { fm1ChordRec(row, col, n); }
static void seChordRec(uint8_t row, uint8_t col, int n) { fm1ChordRec(row, col, n); }
static bool chRecHas(uint8_t row, uint8_t col, int n, uint8_t note) {
    for (int i = 0; i < n && i < CH_MAX; i++) if (s_chRecNote[row][col][i] == note) return true;
    return false;
}
static void fm1ChordRelease(uint8_t row, uint8_t col) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const int n = s_chRecN[row][col]; s_chRecN[row][col] = 0;
    const Fm1Rec r = fm1RecKey[row][col];
    fm1RecordRelease(row, col);
    for (int i = 1; i < n && fm1StepHeld; i++) fm1StepHeld--;
    if (!r.on || n < 2) return;
    Fm1Step& st = fm1Pat[r.step];
    const uint8_t len = st.len[r.slot];
    for (int k = 0; k < FM1_POLY; k++) if (k != r.slot && st.note[k] && chRecHas(row, col, n, st.note[k])) st.len[k] = len;
}
static void rkChordRelease(uint8_t row, uint8_t col) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const int n = s_chRecN[row][col]; s_chRecN[row][col] = 0;
    const RkRecKey r = rkRecKey[row][col];
    rkRecordRelease(row, col);
    for (int i = 1; i < n && rkStepHeld; i++) rkStepHeld--;
    if (!r.on || n < 2 || !rkSeq) return;
    RkStep& st = rkSeq->st[rkCur][r.step];
    const uint8_t len = st.len[r.slot];
    for (int k = 0; k < RK_POLY; k++) if (k != r.slot && st.note[k] && chRecHas(row, col, n, st.note[k])) st.len[k] = len;
}
static void seChordRelease(uint8_t row, uint8_t col) {   // (SERUM's: RACK's on its sequencer, namespace serseq)
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const int n = s_chRecN[row][col]; s_chRecN[row][col] = 0;
    const serseq::RkRecKey r = serseq::rkRecKey[row][col];
    serseq::rkRecordRelease(row, col);
    for (int i = 1; i < n && serseq::rkStepHeld; i++) serseq::rkStepHeld--;
    if (!r.on || n < 2 || !serseq::rkSeq) return;
    serseq::RkStep& st = serseq::rkSeq->st[serseq::rkCur][r.step];
    const uint8_t len = st.len[r.slot];
    for (int k = 0; k < RK_POLY; k++) if (k != r.slot && st.note[k] && chRecHas(row, col, n, st.note[k])) st.len[k] = len;
}
static void odChordRelease(uint8_t row, uint8_t col) {   // (ONDE's: RACK's on its sequencer, namespace ondeseq)
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const int n = s_chRecN[row][col]; s_chRecN[row][col] = 0;
    const ondeseq::RkRecKey r = ondeseq::rkRecKey[row][col];
    ondeseq::rkRecordRelease(row, col);
    for (int i = 1; i < n && ondeseq::rkStepHeld; i++) ondeseq::rkStepHeld--;
    if (!r.on || n < 2 || !ondeseq::rkSeq) return;
    ondeseq::RkStep& st = ondeseq::rkSeq->st[ondeseq::rkCur][r.step];
    const uint8_t len = st.len[r.slot];
    for (int k = 0; k < RK_POLY; k++) if (k != r.slot && st.note[k] && chRecHas(row, col, n, st.note[k])) st.len[k] = len;
}

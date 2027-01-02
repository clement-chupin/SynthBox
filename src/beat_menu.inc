static uint32_t s_bmClicks = 0;   // the metronome's clicks (the runner's bmclicks)
// ==================== BEAT: the sequencers' length and groove (2026-12-12) ====================
// The owner: "pour tous les modes me permettant d'intéragir avec le séquenceur, je veux qu'un double clic sur F2 ouvre un menu de réglage
// de beat, avec le 16 - 32 - 64 step, mais aussi des réglages de swing me permettant d'accéder à des rythmiques beaucoup plus diverses.
// Je veux que ce sous menu se comporte pareil que celui de scale". A panel over the mode, as GAMME (src/scale_menu.inc): PAS (the current
// mode's pattern: 16 / 32 / 64, what the mode allows), GROOVE (a template of where each 16th of the bar falls), SWING (how much of the
// template: 0..100 %), HUMAIN (a random drift of each 16th, drawn again each bar). Encoder B turned / the joystick's Y = the line, A turned
// / the joystick's X = its value, B pushed = the next value; F2 pressed again or A pushed close it; the keys go on playing.
// F2 tapped in such a mode does its own job at once (REC...); a second short tap within 350 ms does it again (undone: REC back as it
// was) and opens the panel, as GAMME closes the FX grid its first tap opened: handleButton(). The second press counts at its release
// (held or with the joystick it is F2's own hold); a key, another button or an encoder detent between the taps cancels the window.
// GROOVE / SWING / HUMAIN are kept in the settings (g_set.groove / .swing / .human, the flash) and in projects; they move the shared
// clock's 16ths (main.cpp's shared tick: bmStepFactor()), so every sequencer on it follows (DRUMS adds its own grooves on top).
// Included at the end of main.cpp. HWV2 only for the double tap (the first board's buttons keep their own).

static bool s_bmOpen = false;
static uint8_t s_bmCur = 0;   // 0 PAS, 1 GROOVE, 2 SWING, 3 HUMAIN; in FM1 / DX7 / RACK (noteLedMode()) 4 COULEUR, 5 NOTES JOUEES, 6 A VENIR;
                              // DRUMS 4 POLY; then METRONOME, the last line in every mode (bmLineId())
#define BM_LINES 4
#define BM_LINES_MAX 10
enum { BL_METRO = 7, BL_OCT = 8, BL_TAP = 9 };   // (bmLineId(): the metronome's id, after the 7 others; TAP BPM before it, the note modes' OCTAVE before that)

// ==================== THE NOTE KEYS' LIGHTING (2026-12-16) ====================
// The owner: "supprimer le mode 303S [...] mais garder le mécanisme de touche qui s'illumine, réglable dans le menu double clic de F2 [...]
// régler la couleur en (nuance de vert, nuance de bleu, nuance de rouge, arc en ciel), et réglage de illumination entre 0 et 100% pour les
// notes actives et les notes qui vont être jouées". 303S's keys (the note playing bright, the pattern's notes dimmer) for the note
// sequencers: FM1 / DX7 (not a kit) and RACK. A key held: white; the note its pattern sounds now: ACTIVES %; a note the pattern holds
// (it will be played): A VENIR %; in green, blue, red, or a colour per note name (rainbow). g_set.ledCol / ledAct / ledNext, BEAT's lines 5-7.
static bool noteLedMode() {
    if (menuOpen || s_overlay != OVERLAY_NONE) return false;
    if (currentMode == MODE_FELUCA) return !fm1IsKit(fm1Inst);
    return currentMode == MODE_RACK || currentMode == MODE_SERUM || currentMode == MODE_ONDE;
}
static const char* const kNoteLedName[4] = {"VERT", "BLEU", "ROUGE", "ARC-EN-CIEL"};
static CRGB noteLedColour(uint8_t note, bool act) {
    const uint8_t pct = act ? g_set.ledAct : g_set.ledNext;
    if (!pct) return CRGB::Black;
    static const uint8_t kHue[3] = {96, 160, 0};
    const uint8_t hue = g_set.ledCol < 3 ? kHue[g_set.ledCol] : (uint8_t)((note % 12) * 256 / 12);
    const CRGB c = CHSV(hue, act ? 170 : 240, (uint8_t)((uint32_t)pct * 255 / 100));
    return CRGB(c.b, c.r, c.g);   // (both boards' strips show code (r, g, b) as (g, b, r): leds_hwv2.cpp's seen(), main.cpp's kShownRed; BLEU lit green, ROUGE blue, 2026-12-17)
}
static int s_nlAct = 0, s_nlNext = 0;   // (the runner: the keys lit last frame, sounding / to come)
static void noteKeyLeds() {
    static bool on[128], next[128];
    int na = 0, nn = 0;
    memset(on, 0, sizeof on); memset(next, 0, sizeof next);
    if (currentMode == MODE_FELUCA) {
        const uint8_t t = fmEd;
        const Fm1Step* P = fmPatOf(t);
        const int L = fmLen(t), oct = 12 * fmOct(t);
        for (int s = 0; s < L && s < FM1_STEPS; s++) for (int k = 0; k < FM1_POLY; k++)
            if (P[s].note[k]) { const int n = P[s].note[k] + oct; if (n > 0 && n < 128) next[n] = true; }
        if (drum2Playing) for (int i = 0; i < 16; i++) if (fmT[t].onNote[i]) on[fmT[t].onNote[i] & 127] = true;
    } else if (currentMode == MODE_SERUM) {   // (RACK's sequencer in namespace serseq)
        if (serseq::rkSeq) {
            const int L = serseq::rkLen(), oct = 12 * noteMap.getOctave();
            for (int s = 0; s < L; s++) for (int k = 0; k < RK_POLY; k++)
                if (serseq::rkSeq->st[serseq::rkCur][s].note[k]) { const int n = serseq::rkSeq->st[serseq::rkCur][s].note[k] + oct; if (n > 0 && n < 128) next[n] = true; }
            if (drum2Playing) for (int i = 0; i < 16; i++) if (serseq::rkOnNote[i]) on[serseq::rkOnNote[i] & 127] = true;
        }
    } else if (currentMode == MODE_ONDE) {   // (RACK's sequencer in namespace serseq)
        if (ondeseq::rkSeq) {
            const int L = ondeseq::rkLen(), oct = 12 * noteMap.getOctave();
            for (int s = 0; s < L; s++) for (int k = 0; k < RK_POLY; k++)
                if (ondeseq::rkSeq->st[ondeseq::rkCur][s].note[k]) { const int n = ondeseq::rkSeq->st[ondeseq::rkCur][s].note[k] + oct; if (n > 0 && n < 128) next[n] = true; }
            if (drum2Playing) for (int i = 0; i < 16; i++) if (ondeseq::rkOnNote[i]) on[ondeseq::rkOnNote[i] & 127] = true;
        }
    } else if (rkSeq) {
        const int L = rkLen(), oct = 12 * noteMap.getOctave();
        for (int s = 0; s < L; s++) for (int k = 0; k < RK_POLY; k++)
            if (rkSeq->st[rkCur][s].note[k]) { const int n = rkSeq->st[rkCur][s].note[k] + oct; if (n > 0 && n < 128) next[n] = true; }
        if (drum2Playing) for (int i = 0; i < 16; i++) if (rkOnNote[i]) on[rkOnNote[i] & 127] = true;
    }
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        const int li = (idx >= 0 && idx < KBD_GRID_IDX) ? crdToIdx(idx, 0) : -1;
        if (li < 0 || li >= NUM_LEDS) continue;
        const uint8_t n = noteMap.getMidiNote((uint8_t)r, (uint8_t)c) & 127;
        if (keyState[r][c])  leds[li] = CRGB(255, 255, 255);
        else if (on[n])      { leds[li] = noteLedColour(n, true);  na += (leds[li].r | leds[li].g | leds[li].b) != 0; }
        else if (next[n])    { leds[li] = noteLedColour(n, false); nn += (leds[li].r | leds[li].g | leds[li].b) != 0; }
        else                 leds[li] = CRGB::Black;   // (no key lit for the scale: test 40)
    }
    s_nlAct = na; s_nlNext = nn;
}

// DRUMS: a 5th line POLY (2026-12-18: the pattern's drums each their own length and base, src/modes/drums2.inc)
static bool bmPolyLine() { return currentMode == MODE_DRUMS2 || currentMode == MODE_ACOU; }
static bool bmPolyOn() { return currentMode == MODE_ACOU ? dx2::dxPolyOn() : dxPolyOn(); }
static void bmPolyToggle() { if (currentMode == MODE_ACOU) dx2::dxPolyToggle(); else dxPolyToggle(); }
static int bmN() { return (noteLedMode() ? 8 : bmPolyLine() ? BM_LINES + 1 : BM_LINES) + 2; }   // (+ TAP BPM + the METRONOME; the note modes + OCTAVE)
// a visible line's id: 0..6 as before (s_bmCur's numbers), the last line the METRONOME (2026-12-19, the owner: "Le réglage du métronome se fera
// dans le menu du F2 [...] dès qu'on peut rec, avec un réglage de volume, à 0% = désactivé")
// The note modes' OCTAVE (2026-12-19, the owner: "on intégrera la fonctionnalité d'octave dans F2 > Beat menu"): RACK's F4 opens a mode module's
// interface now; the keys' octave (noteMap) is set here in FM1 / DX7 / RACK, before the METRONOME
static int bmLineId(int i) { const int n = bmN(); return i == n - 1 ? BL_METRO : i == n - 2 ? BL_TAP : (noteLedMode() && i == n - 3) ? BL_OCT : i; }

// ==================== TAP BPM (2026-12-25) ====================
// The owner: "via le menu double clic F2, je veux accéder à un menu ''tap bpm'', permettant de détecter et caler l'instrument par rapport à
// un rythme tappé par l'utilisateur". The panel's line before the METRONOME: on it, encoder B pushed (at its press) or any of the 16 keys
// (eaten: no note) is a tap; A turned / JX the BPM by 1. The taps' tempo = the mean of the last intervals (8 taps at most; a pause over
// 2 s, or an interval off the others' mean by more than 40 %, starts a new series), the BPM set from the 3rd tap, folded into 40..300.
// The clock playing (not under the MIDI clock), each tap from the 3rd also puts the shared clock's nearest beat (a quarter) on the tap:
// the grid moved by the gap (g_clkHoldMs / drum2LastStepMs), so every sequencer on the shared clock follows the taps (the bar's 1 is not known: the beat only).
#define BM_TAPS 8
static uint32_t s_tapT[BM_TAPS];
static uint8_t s_tapN = 0;
static volatile uint32_t s_tapReq = 0;     // a tap asked by the keys' task (its time; loop()'s bmTick() does it)
static uint32_t s_tapLast = 0;             // the last tap (the screen: the series' count shown 2.5 s)
static uint32_t s_tapCount = 0;            // the taps since boot (the runner's bmtaps)
static int32_t s_tapShift = 0;             // the last phase correction (ms, the runner's bmtapshift)
static bool bmTapLine() { return s_bmOpen && bmLineId(s_bmCur) == BL_TAP; }
static void bmTapIn(uint32_t t) { if (!t) t = 1; s_tapReq = t; }   // (the keys' task: only the time)
static void bmTapDo(uint32_t t) {
    s_tapCount++;
    if (s_tapN && (t - s_tapT[s_tapN - 1] > 2000u || t - s_tapT[s_tapN - 1] < 100u)) {
        if (t - s_tapT[s_tapN - 1] < 100u) return;      // (a bounce)
        s_tapN = 0;                                      // (a pause: a new series)
    }
    if (s_tapN >= 2) {                                   // an interval far from the series' mean: a new series from the last tap
        const float mean = (float)(s_tapT[s_tapN - 1] - s_tapT[0]) / (float)(s_tapN - 1);
        const float iv = (float)(t - s_tapT[s_tapN - 1]);
        if (iv < mean * 0.6f || iv > mean * 1.4f) { s_tapT[0] = s_tapT[s_tapN - 1]; s_tapN = 1; }
    }
    if (s_tapN == BM_TAPS) { memmove(s_tapT, s_tapT + 1, sizeof s_tapT[0] * (BM_TAPS - 1)); s_tapN--; }
    s_tapT[s_tapN++] = t;
    s_tapLast = t;
    if (s_tapN < 3 || extClockActive()) return;
    float iv = (float)(s_tapT[s_tapN - 1] - s_tapT[0]) / (float)(s_tapN - 1);   // ms a beat
    float b = 60000.0f / iv;
    while (b > 300.0f) b *= 0.5f;
    while (b < 40.0f) b *= 2.0f;
    bpm = (uint16_t)lroundf(b);
    pots[2].value = bpmToPot(bpm);   // (as encoder A: loop()'s P3 block maps it back and re-syncs the delays)
    if (!drum2Playing) return;
    // the phase: the clock's beat nearest the tap put on it (the steps since the beat's start by their groove's lengths)
    const float st = 60000.0f / (float)bpm / 4.0f;
    float since = 0.0f;
    for (int k = (int)(drum2Step & 3) - 1, s = (int)drum2Step - 1; k >= 0; k--, s--) since += st * bmStepFactor(s & 15, 0.0f);
    const float beat = st * 4.0f;
    float err = (float)(int32_t)(t - drum2LastStepMs) + since;   // the tap after the clock's last beat (ms)
    while (err > beat * 0.5f) err -= beat;
    while (err <= -beat * 0.5f) err += beat;
    s_tapShift = (int32_t)lroundf(err);
    // late (the tap after the clock's beat): the next step waits that much more (g_clkHoldMs: drum2LastStepMs stays in the past, its readers
    // count from it); early: the grid moved sooner (the next step at once if due)
    if (s_tapShift > 0) g_clkHoldMs = (uint32_t)s_tapShift;
    else { g_clkHoldMs = 0; drum2LastStepMs -= (unsigned long)(-s_tapShift); }
}
static void bmOctStep(int d) { noteMap.setOctave((int8_t)grvClamp(noteMap.getOctave() + d, -2, 1)); }

// The grooves: each 16th of the bar's offset in 16ths at SWING 100 % (+ = late); a step stays after the one before it.
struct BmGroove { const char* name; float off[16]; };
static const BmGroove kBmGrooves[] = {
    {"DROIT",    {0}},
    {"SWING 16", {0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f}},                   // the odd 16ths late (MPC 75 % at 100)
    {"SWING 8",  {0, .33f, .67f, .83f, 0, .33f, .67f, .83f, 0, .33f, .67f, .83f, 0, .33f, .67f, .83f}}, // the off-beat 8th late, its 16ths between
    {"TRIOLET",  {0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f}},     // the 16ths as triplets (2 : 1)
    {"SHUFFLE",  {0, .25f, .67f, .83f, 0, .25f, .67f, .83f, 0, .25f, .67f, .83f, 0, .25f, .67f, .83f}}, // the 8ths as triplets, the 16ths in them
    {"PUSH",     {0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f}},             // the odd 16ths early: it rushes
    {"LAZY",     {0, .15f, 0, .15f, .35f, .15f, 0, .15f, 0, .15f, 0, .15f, .35f, .15f, 0, .15f}},     // laid back, the snare's 2 and 4 late
    {"DILLA",    {0, .45f, -.12f, .45f, .25f, .45f, -.12f, .45f, 0, .45f, -.12f, .45f, .25f, .45f, -.12f, .45f}},   // drunk: 16ths late, 8ths early
    {"SAMBA",    {0, .12f, -.08f, .1f, 0, .12f, -.08f, .1f, 0, .12f, -.08f, .1f, 0, .12f, -.08f, .1f}},   // uneven 16ths, the partido alto's lilt
};
#define BM_GROOVES ((uint8_t)(sizeof kBmGrooves / sizeof kBmGrooves[0]))
static float s_bmJit[16];   // HUMAIN: each 16th's drift (-1..1), drawn at each bar's start (the 1st 16th stays on the beat)

static bool bmIsOpen() { return s_bmOpen; }
static void bmClose() { s_bmOpen = false; }
static AppMode s_bmMode = MODE_SAMPLE; static uint8_t s_bmEd = 0;   // the mode it was opened in (FM1 / DX7: its track)
static void bmOpen() { if (smIsOpen()) smClose(); arClose(); s_bmOpen = true; s_bmCur = 0; s_bmMode = currentMode; s_bmEd = fmEd; }
// The modes that drive a sequencer: every one sets its length, groove, swing here (2026-12-18, the owner: "je veux un système unifié
// de séquenceur, que tous les séquenceurs puisse se régler via le double clic de F2"): the 16th sequencers (MF_SEQ, FM1 / DX7, RACK) in
// steps, MPC's loops in bars; POLY (a length a drum) and GEST (the rows' own) have no length of their own here.
static bool bmMode(AppMode m) {
    if (m == MODE_MASTER) return false;   // (its F keys are the mixer's)
    return (kModes[m].flags & MF_SEQ) || m == MODE_FELUCA || m == MODE_RACK || m == MODE_SLICER || m == MODE_MICRO;
}
// The length's unit in the current mode: 1 steps, 2 bars, 0 none (POLY, GEST...)
static int bmLenKind() {
    if (currentMode == MODE_MPC || currentMode == MODE_MPC2) return 2;
    if (currentMode == MODE_FELUCA) return 1;
    return seqCurLen() >= 0 ? 1 : 0;
}
// The current mode's pattern length (steps or bars; -1: none here) and its range
static int bmLenGet() {
    switch (currentMode) {
        case MODE_FELUCA: return fm1CurLen();
        case MODE_MPC: mpEnsure(); return mpMem ? mpLp().bars : -1;
        case MODE_MPC2: dx2::mpEnsure(); return dx2::mpMem ? dx2::mpLp().bars : -1;
        default: return seqCurLen();
    }
}
static int bmLenMax() {
    switch (currentMode) {
        case MODE_FELUCA: return FM1_STEPS;
        case MODE_RACK: case MODE_SERUM: case MODE_ONDE: return 128;
        case MODE_DRUMS2: case MODE_ACOU: return 64;
        case MODE_SLICER: return 64;
        case MODE_SIREN: return 64;
        case MODE_MICRO: return 64;
        case MODE_MPC: case MODE_MPC2: return 4;
        default: return 16;   // SAMPS, DRUM2
    }
}
static int bmLenMin() { return currentMode == MODE_DRUMS2 || currentMode == MODE_ACOU || currentMode == MODE_SIREN ? 8 : bmLenKind() == 2 ? 1 : 16; }   // (DRUMS: 8 at least; the bars 1; the others 16)
static const int kBmLen[] = {8, 16, 32, 64};
static const int kBmBars[] = {1, 2, 4, 8};
enum { BM_NLEN = 4 };
static inline const int* bmLens() { return bmLenKind() == 2 ? kBmBars : kBmLen; }
static bool bmLenOk(int L) { return L >= bmLenMin() && L <= bmLenMax(); }
static void bmLenStep(bool twice) { if (currentMode == MODE_FELUCA) fm1LenChange(twice); else seqLenChange(twice); }
static void bmLenSet(int target) {
    if (currentMode == MODE_MPC) { if (mpMem) mpLp().bars = (uint8_t)target; return; }
    if (currentMode == MODE_MPC2) { if (dx2::mpMem) dx2::mpLp().bars = (uint8_t)target; return; }   // (the events past it kept, hidden: back at x2)
    const bool q = g_autoReplay;
    g_autoReplay = true;   // (the length popups: not over the panel)
    for (int k = 0; k < 6 && bmLenGet() > 0 && bmLenGet() < target; k++) bmLenStep(true);
    for (int k = 0; k < 6 && bmLenGet() > target; k++) bmLenStep(false);
    g_autoReplay = q;
}
static void bmChange(int d) {
    if (!d) return;
    if (bmLineId(s_bmCur) == BL_METRO) { g_set.metro = (uint8_t)grvClamp((int)g_set.metro + 5 * d, 0, 100); grvSettingsChanged(); return; }
    if (bmLineId(s_bmCur) == BL_OCT) { bmOctStep(grvClamp(d, -3, 3)); return; }
    if (bmLineId(s_bmCur) == BL_TAP) {   // the BPM by 1, as encoder A outside the panel
        if (extClockActive()) return;
        bpm = (uint16_t)grvClamp((int)bpm + d, 40, 600); pots[2].value = bpmToPot(bpm); return;
    }
    if (s_bmCur == 4 && bmPolyLine()) { if ((d > 0) != bmPolyOn()) bmPolyToggle(); return; }
    switch (s_bmCur) {
        case 0: {   // PAS / MESURES: the lengths the mode allows among 8 / 16 / 32 / 64 (bars: 1 / 2 / 4 / 8) (2026-12-12, the owner: "si je
                    // passe de 8 à 16 STEP, je ne peux plus revenir à 8, dans DRUMS")
            const int cur = bmLenGet();
            if (cur < 0 || !bmLenKind()) return;
            const int* lens = bmLens();
            int i = 0; while (i < BM_NLEN - 1 && lens[i] < cur) i++;
            if (lens[i] != cur && d > 0) i--;             // (between two: its next is the one above)
            for (int k = i + d; k >= 0 && k < BM_NLEN; k += d)
                if (bmLenOk(lens[k])) { bmLenSet(lens[k]); return; }
            return;
        }
        case 1: g_set.groove = (uint8_t)(((int)g_set.groove + d % BM_GROOVES + BM_GROOVES) % BM_GROOVES); break;
        case 2: g_set.swing = (uint8_t)grvClamp((int)g_set.swing + 5 * d, 0, 100); break;
        case 4: g_set.ledCol = (uint8_t)(((int)g_set.ledCol + d % 4 + 4) % 4); break;
        case 5: g_set.ledAct = (uint8_t)grvClamp((int)g_set.ledAct + 5 * d, 0, 100); break;
        case 6: g_set.ledNext = (uint8_t)grvClamp((int)g_set.ledNext + 5 * d, 0, 100); break;
        default: g_set.human = (uint8_t)grvClamp((int)g_set.human + 5 * d, 0, 100); break;
    }
    grvSettingsChanged();
}
static void bmEnc(int ea, int eb) {
    if (eb) s_bmCur = (uint8_t)grvClamp((int)s_bmCur + eb, 0, bmN() - 1);
    bmChange(ea);
}
static void bmPushB() {
    if (bmLineId(s_bmCur) == BL_TAP) return;   // (a tap at the push's press: main.cpp)
    if (s_bmCur == 4 && bmPolyLine()) { bmPolyToggle(); return; }
    if (s_bmCur == 0) {   // PAS: the next length the mode allows, past the last back to the first (DRUMS 8 16 32 64 8)
        const int cur = bmLenGet();
        if (!bmLenKind()) return;
        const int* lens = bmLens();
        int next = -1, first = -1;
        for (int k = 0; k < BM_NLEN; k++) if (bmLenOk(lens[k])) { if (first < 0) first = lens[k]; if (next < 0 && lens[k] > cur) next = lens[k]; }
        if (cur >= 0 && first > 0) bmLenSet(next > 0 ? next : first);
        return;
    }
    if (bmLineId(s_bmCur) == BL_OCT) { noteMap.nextOctave(); return; }
    if (bmLineId(s_bmCur) == BL_METRO) {
        if (g_set.metro >= 100) { g_set.metro = 0; grvSettingsChanged(); return; }
        bmChange(1); return;
    }
    uint8_t* pc = s_bmCur == 2 ? &g_set.swing : s_bmCur == 3 ? &g_set.human : s_bmCur == 5 ? &g_set.ledAct : s_bmCur == 6 ? &g_set.ledNext : nullptr;
    if (pc && *pc >= 100) { *pc = 0; grvSettingsChanged(); return; }   // (at the top: back to 0)
    bmChange(1);
}
static void bmTick() {   // loop(): the joystick, Y the line, X the value (repeated while held); closed when the mode has no sequencer
    static uint32_t nY = 0, nX = 0;
    // closed by the menu, or as soon as its mode is left (2026-12-12, the owner: "si je sors du mode, sors également des menus F2 ou F3")
    if (s_bmOpen && (menuOpen || !bmMode(currentMode) || currentMode != s_bmMode || (currentMode == MODE_FELUCA && fmEd != s_bmEd))) s_bmOpen = false;
    if (!s_bmOpen) { nY = nX = 0; s_tapReq = 0; return; }
    if (const uint32_t t = s_tapReq) { s_tapReq = 0; bmTapDo(t); }
    if (s_bmCur >= bmN()) s_bmCur = (uint8_t)(bmN() - 1);
    if (const int d = joyStepY(nY)) s_bmCur = (uint8_t)grvClamp((int)s_bmCur + d, 0, bmN() - 1);   // (down = the line below; 2026-12-18: it was inverted)
    const float jx = cachedJoyX / 64.0f;
    const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
    const uint32_t now = millis();
    if (!dx) nX = 0;
    else if (!nX || (int32_t)(now - nX) >= 0) { nX = now + (nX ? 150 : 350); bmChange(dx); }
}
// Where 16th s falls (in 16ths, + = late): the groove x SWING, + HUMAIN's drift, + `joySwing` on the odd ones (the rhythm modes'
// joystick, as before)
static float bmOffset(int s, float joySwing) {
    s &= 15;
    const uint8_t g = g_set.groove < BM_GROOVES ? g_set.groove : 0;
    float o = kBmGrooves[g].off[s] * (float)g_set.swing * 0.01f;
    if (s) o += s_bmJit[s] * (float)g_set.human * 0.0012f;   // (100 %: +-0.12 of a 16th)
    if (s & 1) o += joySwing;
    return o;
}
// The shared clock: how long 16th `step` lasts, x a straight 16th (main.cpp's shared tick; DRUMS's own groove schedules with it)
static void bmNewBar() {   // the shared clock at each bar's start: HUMAIN's drifts drawn again
    static uint32_t rng = 0x2545F491u;
    for (int i = 1; i < 16; i++) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; s_bmJit[i] = (float)(rng % 2001u) * 0.001f - 1.0f; }
}
static float bmStepFactor(int step, float joySwing) {
    const int s = step & 15;
    const float n = s == 15 ? 0.0f : bmOffset(s + 1, joySwing);   // (the bar's next 1st 16th: on the beat)
    const float f = 1.0f + n - bmOffset(s, joySwing);
    return f < 0.1f ? 0.1f : (f > 1.9f ? 1.9f : f);
}
static void bmDraw() {   // drawScreen(), over the mode
    if (!s_bmOpen) return;
    const int n = bmN();
    const bool tight = n > BM_LINES + 2;                   // (the note keys' lines: a taller panel, tighter lines; ends above the strip)
    const int sp = tight ? 9 : 12;
    const int x = 8, y = tight ? 12 : 26, w = 112;
    const int ly0 = y + (tight ? 21 : 24), gy = ly0 + (n - 1) * sp + (tight ? 8 : 10), hy = gy + (tight ? 15 : 17), h = hy + (tight ? 3 : 5) - y;
    oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
    oled.drawFrame(x, y, w, h);
    oled.drawBox(x, y, w, 12);
    oled.setFont(u8g2_font_6x10_tf);
    oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "BEAT"); oled.setDrawColor(1);
    char v[BM_LINES_MAX][16];
    const int L = bmLenKind() ? bmLenGet() : -1;
    if (L >= 0) snprintf(v[0], sizeof v[0], "%d", L);
    else snprintf(v[0], sizeof v[0], "%s", (currentMode == MODE_POLYR || currentMode == MODE_DRUMS2 || currentMode == MODE_ACOU) ? "PAR DRUM" : "--");
    snprintf(v[1], sizeof v[1], "%s", kBmGrooves[g_set.groove < BM_GROOVES ? g_set.groove : 0].name);
    snprintf(v[2], sizeof v[2], "%d%%", g_set.swing);
    snprintf(v[3], sizeof v[3], "%d%%", g_set.human);
    if (bmPolyLine()) snprintf(v[4], sizeof v[4], "%s", bmPolyOn() ? "ON" : "OFF");
    else snprintf(v[4], sizeof v[4], "%s", kNoteLedName[g_set.ledCol & 3]);
    snprintf(v[5], sizeof v[5], "%d%%", g_set.ledAct);
    snprintf(v[6], sizeof v[6], "%d%%", g_set.ledNext);
    if (g_set.metro) snprintf(v[n - 1], sizeof v[0], "%d%%", g_set.metro); else snprintf(v[n - 1], sizeof v[0], "OFF");
    const char* kLines[BM_LINES_MAX] = {"PAS", "GROOVE", "SWING", "HUMAIN", "TOUCHES", "NOTES JOUEES", "NOTES A VENIR", "", "", ""};
    if (noteLedMode()) { kLines[n - 3] = "OCTAVE"; snprintf(v[n - 3], sizeof v[0], "%+d", noteMap.getOctave()); }
    kLines[n - 2] = "TAP BPM";
    const bool tapping = s_tapN && millis() - s_tapLast < 2500u;
    if (extClockActive()) snprintf(v[n - 2], sizeof v[0], "MIDI");
    else if (tapping) snprintf(v[n - 2], sizeof v[0], "%s%d %d", (millis() - s_tapLast < 120u) ? "*" : "", (int)s_tapN, (int)bpm);
    else snprintf(v[n - 2], sizeof v[0], "%d", (int)bpm);
    kLines[n - 1] = "METRONOME";
    kLines[0] = bmLenKind() == 2 ? "MESURES" : "PAS";
    if (bmPolyLine()) kLines[4] = "POLY";
    const int hl = tight ? sp - 2 : sp - 3;   // (the selection's top above the baseline)
    for (int i = 0; i < n; i++) {
        const int ly = ly0 + i * sp;
        if (i == s_bmCur) { oled.drawBox(x + 2, ly - hl, w - 4, sp - 1); oled.setDrawColor(0); }
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(x + 5, ly, kLines[i]);
        if (sp == 12) oled.setFont(u8g2_font_6x10_tf);
        oled.drawStr(x + w - 6 - oled.getStrWidth(v[i]), ly, v[i]);
        oled.setDrawColor(1);
    }
    // the bar's 16 16ths where they fall (the groove x SWING; HUMAIN not drawn)
    const int gx = x + 6, gw = w - 12;
    oled.drawHLine(gx, gy + 4, gw);
    for (int s = 0; s < 16; s++) {
        const float t = ((float)s + bmOffset(s, 0.0f)) / 16.0f;
        const int px = gx + (int)lroundf(t * (float)(gw - 1));
        oled.drawVLine(px, (s & 3) ? gy + 1 : gy - 2, (s & 3) ? 4 : 7);
    }
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(x + 4, hy, bmLineId(s_bmCur) == BL_TAP ? "B/TOUCHE:TAP F2:FIN" : "B:LIGNE A:VAL F2:FIN");
    colRect(x, y, w, h, GC_WHITE);
    colRect(x, y, w, 12, GC_ORANGE);
    colRect(x + 2, ly0 + s_bmCur * sp - hl, w - 4, sp - 1, GC_YELLOW);
    if (noteLedMode() && s_bmCur != 4) {   // (line 4 the colour line)   // the colour line in its colour
        static const uint8_t kGc[4] = {GC_GREEN, GC_BLUE, GC_RED, GC_VIOLET};
        colRect(x + 60, ly0 + 4 * sp - hl, w - 62, sp - 1, kGc[g_set.ledCol & 3]);
    }
    colRect(x, gy - 4, w, 10, GC_CYAN);
}

// F2's double tap (handleButton(), HWV2): the first tap's job undone before the panel opens. A toggle (REC) is done again; GEST's F2
// cycles three play modes (twice more).
static void bmF2Undo(uint8_t lb) {
    if (currentMode == MODE_JAM) { jmVaryUndo(); return; }   // (its variation: the one before)
    const int n = currentMode == MODE_GEST ? 2 : 1;
    for (int i = 0; i < n; i++) { handleButtonLogical(lb, true); handleButtonLogical(lb, false); }
}
// F2's double tap (handleButton(), HWV2): the window closes by itself (s_bmF2At in the past)
static void bmF2Tick() { if (s_bmF2At && (int32_t)(millis() - s_bmF2At) >= 0) s_bmF2At = 0; }

// Tests (the runner, the bridge): 0 open, 1 its line, 2 groove, 3 swing, 4 human, 5 the length, 6 a tap waiting, 7 the 1st 16th's length
int simtBeatMenu(int what) {
    switch (what) {
        case 0: return (int)s_bmOpen;
        case 1: return s_bmCur;
        case 2: return g_set.groove;
        case 3: return g_set.swing;
        case 4: return g_set.human;
        case 5: return bmLenGet();
        case 7: return (int)lroundf(bmStepFactor(0, 0.0f) * 1000.0f);   // the bar's 1st 16th's length (x 1000 of a straight one)
        case 8: return g_set.ledCol;
        case 9: return g_set.ledAct;
        case 10: return g_set.ledNext;
        case 11: return noteLedMode() ? s_nlAct : -1;
        case 12: return noteLedMode() ? s_nlNext : -1;
        case 13: return g_set.metro;
        case 14: return (int)s_bmClicks;
        case 15: return (int)s_tapCount;
        case 16: return s_tapShift;
        case 17: return bmTapLine() ? 1 : 0;
        default: return s_bmF2At ? 1 : 0;
    }
}


// the metronome (2026-12-19, the owner: "le réglage du métronome se fera dans le menu du F2 [...] avec un réglage de volume, à 0% =
// désactivé"): a click mixed into the output (audioMetroClick()), the 1 higher; g_set.metro the level
static void bmMetroClick(bool one) {
    if (!g_set.metro) return;
    s_bmClicks++;
    audioMetroClick(g_set.metro / 100.0f, one);   // (a beep mixed into the output since 2026-12-23: DRUMS's hat was inaudible)
}

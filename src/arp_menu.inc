// ==================== ARPEGE: the arpeggiator (2026-12-21) ====================
// The owner: "je veux rajouter une arpègiateur, régler par un menu accèder via un double clic de F4, similaire au menu de beat et menu de
// scale de F2 - F3". A panel over the mode (GAMME's / BEAT's twin): MODE (OFF HAUT BAS HAUT-BAS ALEA ORDRE ACCORD), VITESSE (1/4 .. 1/32,
// triplets), OCTAVES 1..4, GATE 10..100 % of a step, LATCH (the notes stay once the keys are released; a new press after all were
// released starts a new set). B turned / JY the line, A turned / JX the value, B pushed the next value, F4 / A pushed close it; the keys
// go on playing. Kept in the settings (g_set.arp*).
// The note modes only: FM1 / DX7 (not a kit) and RACK (not on a DRUMS / MPC / SIREN module). While MODE is not OFF the keys no longer
// sound themselves: they fill the held set (with GAMME's ACCORD: the key's chord), arpTick() (loop()) plays it on the tempo, aligned on
// the shared clock while it plays (free from the first key while stopped). REC: while playing the arpeggio's notes are written on the
// nearest step (their length from the gate); stopped, the keys are written at the cursor as usual (step entry).
// 2026-12-22 (the owner: "que les notes enregistrées soient celles de base, modifiées par l'arpègiateur ensuite"): REC writes the KEYS'
// notes (the base), live or step entry, never the arpeggio's; the shown track's pattern feeds the arpeggiator (arSeqTake() from
// fmStepPlay() / rkStepPlay(): each step's notes held for their length instead of sounding), so a recorded chord plays arpeggiated, and
// differently once the arpeggiator's settings change. Another mode shown, or the arpeggiator OFF, the pattern plays its notes as they are.
// Included at the end of main.cpp.

static const char* const kArpModeName[7] = {"OFF", "HAUT", "BAS", "HAUT-BAS", "ALEA", "ORDRE", "ACCORD"};
static const char* const kArpRateName[6] = {"1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32"};
static const float kArpRate16[6] = {4.0f, 2.0f, 4.0f / 3.0f, 1.0f, 2.0f / 3.0f, 0.5f};   // a step in 16ths
enum { AR_LINES = 5, AR_MAX = 32, AR_SND = 48 };

static bool s_arOpen = false;
static uint8_t s_arCur = 0;
static AppMode s_arMode = MODE_SAMPLE; static uint8_t s_arEd = 0;   // the panel's mode (FM1 / DX7: its track)
// the held set (the keys' task adds / removes, loop() reads): each note and the key it came from, in press order
struct ArNote { uint8_t note, row, col; };
static ArNote s_arHeld[AR_MAX]; static uint8_t s_arN = 0;
static uint8_t s_arKeys = 0;                                  // keys physically held
static bool s_arKeyOn[KBD_NOTE_ROWS][KBD_COLS];               // a key whose press went to the arpeggiator (its release too)
static uint8_t s_arKeyRecN[KBD_NOTE_ROWS][KBD_COLS];          // its notes written by REC (live or step entry)
static uint8_t s_arKeyRecNote[KBD_NOTE_ROWS][KBD_COLS][CH_MAX];   // (which: a chord's notes all get the key's length)
// the sequencer's notes it holds (loop() only): until = the shared step they end at
struct ArSeq { uint8_t note; uint32_t until; };
static ArSeq s_arSeq[AR_MAX]; static uint8_t s_arSeqN = 0;
static std::mutex s_arMtx;
// what plays (loop() only)
struct ArSnd { uint8_t note; uint32_t off; };
static ArSnd s_arSnd[AR_SND]; static uint8_t s_arSndN = 0;
static AppMode s_arRunMode = MODE_SAMPLE; static uint8_t s_arRunEd = 0; static bool s_arRun = false;
static int32_t s_arLastIdx = 0; static uint32_t s_arT0 = 0, s_arPos = 0, s_arHits = 0, s_arRng = 0x9E3779B9u;
static int s_arLastNote = -1, s_arPrevPick = -1;

static bool arpModeOk(AppMode m) {
    if (m == MODE_FELUCA) return !fm1IsKit(fm1Inst) && !fm1Browsing;
    if (m == MODE_RACK) return rackFocusKind() < 0;
    if (m == MODE_SERUM || m == MODE_ONDE) return true;
    return false;
}
static bool arpOn() { return g_set.arpMode && g_set.arpMode < 7 && arpModeOk(currentMode); }
// The arpeggiator's target (2026-12-22, the owner: "je veux que l'arpège reste actif même quand je sors du mode"): the last mode / track
// it played in (FM1 / DX7 / RACK); shown or not, it goes on arpeggiating that track's pattern and its latched notes in the background.
// Another arp mode / track takes it over at its first key (arpKey() asks, arpTick() switches: the old one's notes off).
static AppMode s_arTgtMode = MODE_COUNT; static uint8_t s_arTgtEd = 0;
static std::atomic<bool> s_arTakeReq{false}; static AppMode s_arTakeMode = MODE_COUNT; static uint8_t s_arTakeEd = 0;
static bool arTgtOk() {
    if (!g_set.arpMode || g_set.arpMode >= 7 || s_arTgtMode == MODE_COUNT) return false;
    if (s_arTgtMode == MODE_FELUCA) return !fm1IsKit(fmT[s_arTgtEd].inst);
    if (s_arTgtMode == MODE_RACK) return currentMode != MODE_RACK || rackFocusKind() < 0;
    if (s_arTgtMode == MODE_SERUM || s_arTgtMode == MODE_ONDE) return true;
    return false;
}
static bool arIsOpen() { return s_arOpen; }
static void arClose() { s_arOpen = false; }
static void arOpen() { smClose(); bmClose(); s_arOpen = true; s_arCur = 0; s_arMode = currentMode; s_arEd = fmEd; }   // (one panel at a time)

static void arChange(int d) {
    if (!d) return;
    switch (s_arCur) {
        case 0: g_set.arpMode = (uint8_t)(((int)g_set.arpMode + d % 7 + 7) % 7); break;
        case 1: g_set.arpRate = (uint8_t)(((int)g_set.arpRate + d % 6 + 6) % 6); break;
        case 2: g_set.arpOct = (uint8_t)grvClamp((int)g_set.arpOct + d, 1, 4); break;
        case 3: g_set.arpGate = (uint8_t)grvClamp((int)g_set.arpGate + 5 * d, 10, 100); break;
        default: g_set.arpLatch = g_set.arpLatch ? 0 : 1;
            if (!g_set.arpLatch) {   // latch off: the notes whose keys are up go
                std::lock_guard<std::mutex> lk(s_arMtx);
                int k = 0;
                for (int i = 0; i < s_arN; i++) if (s_arKeyOn[s_arHeld[i].row][s_arHeld[i].col]) s_arHeld[k++] = s_arHeld[i];
                s_arN = (uint8_t)k;
            }
            break;
    }
    grvSettingsChanged();
}
static void arEnc(int ea, int eb) {
    if (eb) s_arCur = (uint8_t)grvClamp((int)s_arCur + eb, 0, AR_LINES - 1);
    arChange(ea);
}
static void arPushB() {
    if (s_arCur == 2 && g_set.arpOct >= 4) { g_set.arpOct = 1; grvSettingsChanged(); return; }
    if (s_arCur == 3 && g_set.arpGate >= 100) { g_set.arpGate = 10; grvSettingsChanged(); return; }
    arChange(1);
}

// ---- the keys (the keys' task): true = the key went to the arpeggiator
static bool arpKey(uint8_t row, uint8_t col, bool pressed) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return false;
    if (!pressed) {
        if (!s_arKeyOn[row][col]) return false;
        std::lock_guard<std::mutex> lk(s_arMtx);
        s_arKeyOn[row][col] = false;
        if (s_arKeys) s_arKeys--;
        if (!g_set.arpLatch) {
            int k = 0;
            for (int i = 0; i < s_arN; i++) if (s_arHeld[i].row != row || s_arHeld[i].col != col) s_arHeld[k++] = s_arHeld[i];
            s_arN = (uint8_t)k;
        }
        const int rn = s_arKeyRecN[row][col];
        s_arKeyRecN[row][col] = 0;
        if (currentMode == MODE_SERUM) {   // (RACK's sequencer in namespace serseq)
            const serseq::RkRecKey r = serseq::rkRecKey[row][col];
            for (int i = 0; i < rn; i++) serseq::rkRecordRelease(row, col);
            if (r.on && rn > 1 && serseq::rkSeq) {
                serseq::RkStep& st = serseq::rkSeq->st[serseq::rkCur][r.step];
                for (int k = 0; k < RK_POLY; k++) for (int i = 0; i < rn; i++)
                    if (k != r.slot && st.note[k] && st.note[k] == s_arKeyRecNote[row][col][i]) st.len[k] = st.len[r.slot];
            }
        } else if (currentMode == MODE_ONDE) {
            const ondeseq::RkRecKey r = ondeseq::rkRecKey[row][col];
            for (int i = 0; i < rn; i++) ondeseq::rkRecordRelease(row, col);
            if (r.on && rn > 1 && ondeseq::rkSeq) {
                ondeseq::RkStep& st = ondeseq::rkSeq->st[ondeseq::rkCur][r.step];
                for (int k = 0; k < RK_POLY; k++) for (int i = 0; i < rn; i++)
                    if (k != r.slot && st.note[k] && st.note[k] == s_arKeyRecNote[row][col][i]) st.len[k] = st.len[r.slot];
            }
        } else if (currentMode == MODE_RACK) {
            const RkRecKey r = rkRecKey[row][col];
            for (int i = 0; i < rn; i++) rkRecordRelease(row, col);   // (step entry: as many releases as presses)
            if (r.on && rn > 1 && rkSeq) {   // live: the chord's other notes get the key's length
                RkStep& st = rkSeq->st[rkCur][r.step];
                for (int k = 0; k < RK_POLY; k++) for (int i = 0; i < rn; i++)
                    if (k != r.slot && st.note[k] && st.note[k] == s_arKeyRecNote[row][col][i]) st.len[k] = st.len[r.slot];
            }
        } else {
            const Fm1Rec r = fm1RecKey[row][col];
            for (int i = 0; i < rn; i++) fm1RecordRelease(row, col);
            if (r.on && rn > 1) {
                Fm1Step& st = fm1Pat[r.step];
                for (int k = 0; k < FM1_POLY; k++) for (int i = 0; i < rn; i++)
                    if (k != r.slot && st.note[k] && st.note[k] == s_arKeyRecNote[row][col][i]) st.len[k] = st.len[r.slot];
            }
        }
        return true;
    }
    if (!arpOn()) return false;
    const bool take = s_arTgtMode != MODE_COUNT && (currentMode != s_arTgtMode || (currentMode == MODE_FELUCA && fmEd != s_arTgtEd));
    if (take) {   // another mode / track: it takes the arpeggiator over (the old set dropped)
        std::lock_guard<std::mutex> lk(s_arMtx);
        s_arN = 0;
        s_arTakeMode = currentMode; s_arTakeEd = fmEd;
        s_arTakeReq.store(true, std::memory_order_release);
    }
    const uint8_t note = noteMap.getMidiNote(row, col);
    uint8_t v[CH_MAX]; int n = 1; v[0] = note;
    if (chordOn(currentMode)) { n = chordNotes(note, v); if (n <= 0) { v[0] = note; n = 1; } }
    {
        std::lock_guard<std::mutex> lk(s_arMtx);
        if (g_set.arpLatch && !s_arKeys) s_arN = 0;   // (latched: a new set once every key was up)
        s_arKeyOn[row][col] = true;
        s_arKeys++;
        for (int i = 0; i < n; i++) {
            bool dup = false;
            for (int j = 0; j < s_arN; j++) if (s_arHeld[j].note == v[i]) dup = true;
            if (!dup && s_arN < AR_MAX) s_arHeld[s_arN++] = {v[i], row, col};
        }
    }
    // REC: the keys' notes (the base), as without the arpeggiator: on the nearest step while playing (their length at the release),
    // at the cursor while stopped (step entry)
    s_arKeyRecN[row][col] = 0;
    const int oct = 12 * noteMap.getOctave();
    const bool rec = currentMode == MODE_RACK ? (rkRec && rkSeq) : currentMode == MODE_SERUM ? (serseq::rkRec && serseq::rkSeq) : currentMode == MODE_ONDE ? (ondeseq::rkRec && ondeseq::rkSeq) : fm1Rec;
    if (rec) for (int i = 0; i < n && i < CH_MAX; i++) {
        const uint8_t nt = (uint8_t)grvClamp((int)v[i] - oct, 1, 127);
        if (currentMode == MODE_RACK) rkRecordPress(row, col, nt, 108);
        else if (currentMode == MODE_SERUM) serseq::rkRecordPress(row, col, nt, 108);
        else if (currentMode == MODE_ONDE) ondeseq::rkRecordPress(row, col, nt, 108);
        else fm1RecordPress(row, col, nt, 100);
        s_arKeyRecNote[row][col][s_arKeyRecN[row][col]++] = nt;
    }
    return true;
}

// ---- the sound (loop())
static void arSound(uint8_t note, bool on) {
    if (s_arRunMode == MODE_RACK) { if (on) rkNoteOn(note, 0.85f); else rkNoteOff(note); }
    else if (s_arRunMode == MODE_SERUM) { if (on) seNoteOn(note, 0.85f); else seNoteOff(note); }
    else if (s_arRunMode == MODE_ONDE) { if (on) odNoteOn(note, 0.85f); else odNoteOff(note); }
    else if (on) { fmNoteOn(s_arRunEd, note, 100); midiNoteOn(note, 100, midiChannel); }
    else { fmNoteOff(s_arRunEd, note); midiNoteOff(note, midiChannel); }
}
static void arAllOff() {
    for (int i = 0; i < s_arSndN; i++) arSound(s_arSnd[i].note, false);
    s_arSndN = 0;
}
static void arStop() {
    arAllOff();
    s_arRun = false;
    std::lock_guard<std::mutex> lk(s_arMtx);
    s_arN = 0; s_arKeys = 0; s_arSeqN = 0;
    memset(s_arKeyOn, 0, sizeof s_arKeyOn);
    memset(s_arKeyRecN, 0, sizeof s_arKeyRecN);
}
// The shown track's pattern (fmStepPlay(t) / rkStepPlay(), the shared tick): a step's note held by the arpeggiator for its length
// instead of sounding. false: not taken (the arpeggiator off, or another mode / track shown), the sequencer plays it.
static bool arSeqTake(AppMode m, uint8_t t, uint8_t note, uint8_t lenSteps) {
    if (!arTgtOk() || s_arTgtMode != m || (m == MODE_FELUCA && s_arTgtEd != t)) return false;
    const uint32_t until = seqAbsStep() + (lenSteps ? lenSteps : 1);
    for (int i = 0; i < s_arSeqN; i++) if (s_arSeq[i].note == note) { if ((int32_t)(until - s_arSeq[i].until) > 0) s_arSeq[i].until = until; return true; }
    if (s_arSeqN < AR_MAX) s_arSeq[s_arSeqN++] = {note, until};
    return true;
}
static uint32_t arRand() { s_arRng ^= s_arRng << 13; s_arRng ^= s_arRng >> 17; s_arRng ^= s_arRng << 5; return s_arRng; }
// The notes of the arpeggio's next step (out), from the held set
static int arPick(const ArNote* h, int n, uint8_t* out) {
    if (n <= 0) return 0;
    const int oct = grvClamp((int)g_set.arpOct, 1, 4);
    uint8_t srt[AR_MAX];
    for (int i = 0; i < n; i++) srt[i] = h[i].note;
    const int mode = g_set.arpMode;
    if (mode != 5) for (int i = 1; i < n; i++) for (int j = i; j > 0 && srt[j] < srt[j - 1]; j--) { const uint8_t t = srt[j]; srt[j] = srt[j - 1]; srt[j - 1] = t; }
    const int L = n * oct;
    auto at = [&](int k) { return grvClamp((int)srt[k % n] + 12 * (k / n), 0, 127); };   // the k-th of the run upwards
    const uint32_t p = s_arPos++;
    int k = 0;
    switch (mode) {
        case 6: {   // ACCORD: every note, an octave a step
            const int o = (int)(p % (uint32_t)oct);
            for (int i = 0; i < n; i++) out[i] = (uint8_t)grvClamp((int)srt[i] + 12 * o, 0, 127);
            return n;
        }
        case 2: k = L - 1 - (int)(p % (uint32_t)L); break;   // BAS
        case 3: {   // HAUT-BAS (the ends not repeated)
            const int c = L > 1 ? 2 * L - 2 : 1;
            const int q = (int)(p % (uint32_t)c);
            k = q < L ? q : c - q;
            break;
        }
        case 4:   // ALEA (never the same twice in a row)
            k = (int)(arRand() % (uint32_t)L);
            if (L > 1 && k == s_arPrevPick) k = (k + 1 + (int)(arRand() % (uint32_t)(L - 1))) % L;
            break;
        default: k = (int)(p % (uint32_t)L); break;   // HAUT, ORDRE (in the press order)
    }
    s_arPrevPick = k;
    out[0] = (uint8_t)at(k);
    return 1;
}
static void arpTick() {
    const uint32_t now = millis();
    // the target: the first arp mode shown, then the one a key was played in (the old one's notes off)
    if (s_arTgtMode == MODE_COUNT && !menuOpen && arpOn()) { s_arTgtMode = currentMode; s_arTgtEd = fmEd; }
    if (s_arTakeReq.exchange(false, std::memory_order_acq_rel)) {
        arAllOff();
        s_arRun = false; s_arSeqN = 0;
        s_arTgtMode = s_arTakeMode; s_arTgtEd = s_arTakeEd;
    }
    // the target no longer shown: its keys are up (their releases go to the other mode); latched notes stay
    {
        static bool s_shown = false;
        const bool shown = !menuOpen && currentMode == s_arTgtMode && (currentMode != MODE_FELUCA || fmEd == s_arTgtEd);
        if (s_shown && !shown) {
            std::lock_guard<std::mutex> lk(s_arMtx);
            if (!g_set.arpLatch) s_arN = 0;
            s_arKeys = 0;
            memset(s_arKeyOn, 0, sizeof s_arKeyOn);
            memset(s_arKeyRecN, 0, sizeof s_arKeyRecN);
        }
        s_shown = shown;
    }
    const bool ok = arTgtOk();
    if (!ok) {   // turned off (or a kit): everything stops
        if (s_arRun || s_arSndN) arStop();
        if (s_arN || s_arKeys) { std::lock_guard<std::mutex> lk(s_arMtx); s_arN = 0; }
        s_arSeqN = 0;
        return;
    }
    {   // F1 = pause: the latched notes whose keys are up go too (a key played while stopped starts it again); so do a track's that
        // PISTES leaves out (src/modes/tracks.inc)
        static bool s_was = false;
        const bool stopped = s_was && !drum2Playing;
        s_was = drum2Playing;
        if ((stopped || psGated(s_arTgtMode, s_arTgtEd)) && s_arN) {
            std::lock_guard<std::mutex> lk(s_arMtx);
            int k = 0;
            for (int i = 0; i < s_arN; i++) if (s_arKeyOn[s_arHeld[i].row][s_arHeld[i].col]) s_arHeld[k++] = s_arHeld[i];
            s_arN = (uint8_t)k;
        }
    }
    // the pattern's notes whose length ran out (all of them once the clock stops)
    {
        const uint32_t a = seqAbsStep();
        int k = 0;
        for (int i = 0; i < s_arSeqN; i++) if (drum2Playing && (int32_t)(a - s_arSeq[i].until) < 0) s_arSeq[k++] = s_arSeq[i];
        s_arSeqN = (uint8_t)k;
    }
    // the notes whose gate ended
    for (int i = 0; i < s_arSndN;) {
        if ((int32_t)(now - s_arSnd[i].off) >= 0) { arSound(s_arSnd[i].note, false); s_arSnd[i] = s_arSnd[--s_arSndN]; }
        else i++;
    }
    ArNote h[AR_MAX]; int n;
    { std::lock_guard<std::mutex> lk(s_arMtx); n = s_arN; memcpy(h, s_arHeld, sizeof(ArNote) * n); }
    for (int i = 0; i < s_arSeqN && n < AR_MAX; i++) {   // + the pattern's (after the keys: ORDRE plays the keys first)
        bool dup = false;
        for (int j = 0; j < n; j++) dup |= h[j].note == s_arSeq[i].note;
        if (!dup) h[n++] = {s_arSeq[i].note, 255, 255};
    }
    if (!n) { if (s_arRun) { s_arRun = false; } return; }
    const float stepMs = 60000.0f / bpmF() / 4.0f;
    const float per16 = kArpRate16[g_set.arpRate < 6 ? g_set.arpRate : 3];
    const float perMs = per16 * stepMs;
    // the arpeggio's grid: the shared clock's position while it plays, else the time since the first key
    float pos;
    if (drum2Playing) {
        const float fr = grvClamp((float)(now - drum2LastStepMs) / stepMs, 0.0f, 0.999f);
        pos = ((float)seqAbsStep() + fr) / per16;
    } else {
        if (!s_arRun) s_arT0 = now;
        pos = (float)(now - s_arT0) / perMs;
    }
    const int32_t idx = (int32_t)floorf(pos);
    bool fire = false;
    if (!s_arRun) {   // the first key: at once (the grid's next point skipped when it is that close)
        s_arRun = true; s_arRunMode = s_arTgtMode; s_arRunEd = s_arTgtEd; s_arPos = 0; s_arPrevPick = -1;
        s_arLastIdx = pos - (float)idx > 0.75f ? idx + 1 : idx;
        fire = true;
    } else if (idx != s_arLastIdx) { s_arLastIdx = idx; fire = true; }
    if (!fire) return;
    uint8_t out[AR_MAX];
    const int k = arPick(h, n, out);
    const float gateMs = perMs * (float)grvClamp((int)g_set.arpGate, 10, 100) / 100.0f;
    const uint32_t off = now + (uint32_t)grvClamp((int)lrintf(gateMs) - (g_set.arpGate >= 100 ? 1 : 0), 5, 60000);
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < s_arSndN; j++) if (s_arSnd[j].note == out[i]) { arSound(out[i], false); s_arSnd[j] = s_arSnd[--s_arSndN]; break; }
        if (s_arSndN >= AR_SND) { arSound(s_arSnd[0].note, false); s_arSnd[0] = s_arSnd[--s_arSndN]; }
        arSound(out[i], true);
        s_arSnd[s_arSndN++] = {out[i], off};
        s_arLastNote = out[i];
        s_arHits++;
    }
}

// ---- the panel
static void arTick() {   // loop(): the joystick, Y the line, X the value; closed by the menu / another mode
    static uint32_t nY = 0, nX = 0;
    if (s_arOpen && (menuOpen || currentMode != s_arMode || (currentMode == MODE_FELUCA && fmEd != s_arEd) || !arpModeOk(currentMode)))
        s_arOpen = false;
    if (!s_arOpen) { nY = nX = 0; return; }
    if (const int d = joyStepY(nY)) s_arCur = (uint8_t)grvClamp((int)s_arCur + d, 0, AR_LINES - 1);
    const float jx = cachedJoyX / 64.0f;
    const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
    const uint32_t now = millis();
    if (!dx) nX = 0;
    else if (!nX || (int32_t)(now - nX) >= 0) { nX = now + (nX ? 150 : 350); arChange(dx); }
}
static void arDraw() {
    if (!s_arOpen) return;
    const int x = 8, y = 22, w = 112, h = 106;
    oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
    oled.drawFrame(x, y, w, h);
    oled.drawBox(x, y, w, 12);
    oled.setFont(u8g2_font_6x10_tf);
    oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "ARPEGE"); oled.setDrawColor(1);
    char ob[4], gb[8];
    snprintf(ob, sizeof ob, "%d", g_set.arpOct);
    snprintf(gb, sizeof gb, "%d%%", g_set.arpGate);
    const char* vals[AR_LINES] = {kArpModeName[g_set.arpMode < 7 ? g_set.arpMode : 0], kArpRateName[g_set.arpRate < 6 ? g_set.arpRate : 3],
                                  ob, gb, g_set.arpLatch ? "ON" : "OFF"};
    static const char* const kLines[AR_LINES] = {"MODE", "VITESSE", "OCTAVES", "GATE", "LATCH"};
    for (int i = 0; i < AR_LINES; i++) {
        const int ly = y + 24 + i * 12;
        if (i == s_arCur) { oled.drawBox(x + 2, ly - 9, w - 4, 11); oled.setDrawColor(0); }
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(x + 5, ly, kLines[i]);
        oled.setFont(u8g2_font_6x10_tf);
        oled.drawStr(x + w - 6 - oled.getStrWidth(vals[i]), ly, vals[i]);
        oled.setDrawColor(1);
    }
    // the notes held (sorted), the one playing marked
    uint8_t v[AR_MAX]; int n;
    { std::lock_guard<std::mutex> lk(s_arMtx); n = s_arN; for (int i = 0; i < n; i++) v[i] = s_arHeld[i].note; }
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && v[j] < v[j - 1]; j--) { const uint8_t t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; }
    oled.drawFrame(x + 2, y + 78, w - 4, 13);
    oled.setFont(u8g2_font_5x7_tf);
    if (n) {
        char b[40]; int m = 0;
        for (int i = 0; i < n && m < (int)sizeof b - 4; i++) m += snprintf(b + m, sizeof b - m, "%s%s", i ? " " : "", noteNameOf(v[i] % 12));
        oled.drawStr(x + 5, y + 87, b);
    } else oled.drawStr(x + 6, y + 87, g_set.arpMode ? "TIENS DES TOUCHES" : "MODE OFF");
    oled.drawStr(x + 4, y + 101, "B:LIGNE A:VAL F4:FIN");
    colRect(x, y, w, h, GC_WHITE);
    colRect(x, y, w, 12, GC_ORANGE);
    colRect(x + 2, y + 24 + s_arCur * 12 - 9, w - 4, 11, GC_YELLOW);
    colRect(x + 2, y + 78, w - 4, 13, s_arSndN ? GC_GREEN : GC_WHITE);
}

// Tests (runner, bridge): 0 open, 1 the mode, 2 the notes held, 3 the notes played since boot, 4 the line, 5 the last note,
// 6 the notes sounding, 7 the rate, 8 the octaves, 9 the gate, 10 the latch, 11 the pattern's notes it holds
int simtArp(int what) {
    switch (what) {
        case 0: return s_arOpen; case 1: return g_set.arpMode; case 2: return s_arN; case 3: return (int)s_arHits;
        case 4: return s_arCur; case 5: return s_arLastNote; case 6: return s_arSndN; case 7: return g_set.arpRate;
        case 8: return g_set.arpOct; case 9: return g_set.arpGate; case 11: return s_arSeqN; default: return g_set.arpLatch;
    }
}

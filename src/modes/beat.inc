// MODE_BEAT (2026-12-08, src/modes/beat.inc): finger drumming on SAMPL's 16 keys, recorded in real time.
//
// The owner: "j'ai trouvé le AKAI MPC SAMPLE, qui se rapproche beaucoup en terme de hardware de mon projet, analyse le akai, regarde les
// fonctionnalités et modes qui sont cool et qui manque, et implémente cela". What the MPC Sample does that GrvEP did not (its user guide
// and the reviews; design only, none of its code): a sequence recorded IN REAL TIME from the pads (every other sequencer here is a step
// grid), quantized or not, with a live swing; NOTE REPEAT; 16 LEVELS (one pad spread over the 16 keys: pitch, level, length, start);
// SEQ RECALL (what was played without REC recalled into a sequence: "the best take is the one you did not record"); FLEXBEAT (preset
// rhythmic FX patterns over the beat: repeats, scratches, tape stops, on the punch looper); a MUTE page of the pads; mute (choke) groups;
// undo; erase while held; a metronome.
//
// The kit is SAMPL's (MICRO's 16 keys, /REC/MICKEYS.TXT: its takes or files, each its window / direction / pitch from SAMPL), played
// once (BEAT ignores SAMPL's loop: a sequence has no note lengths). BEAT adds per pad: a level, a tune, a length (the window shortened),
// a choke group. 4 sequences of 1 / 2 / 4 / 8 bars (96 ticks a beat, 512 events each), in PSRAM (`BtMem`, projects: kPj[]).
//
// HWV2: the 16 keys = the pads (or the page's: 16 LEVELS, FLEX, MUTE); F1 PLAY / STOP, F2 REC (overdub; stopped: starts the sequence),
// F3 FX, F4 the options; B1 NOTE REPEAT (latched), B2 RECALL, B3 UNDO (held: ERASE, a key then erases its pad's events); encoder A the
// tempo, B the sequence (queued at the sequence's end while playing), B pushed the keys' page (PADS > 16 NIV > FLEX > MUTE); K1-K4 the
// last pad's LEVEL / TUNE / LENGTH, the SWING; the joystick's Y with keys held = a repeat at 1/8 .. 1/32 (as DRUMS), X = nothing.
// Limits: the sequence plays from loop() (as the other sequencers: a pass's jitter, ~1-2 ms); it stops when the mode is left (the keys
// are SAMPL's, given back); BEAT's transport is its own, not the shared clock's.

#define BT_SEQS   4
#define BT_MAXEV  512
#define BT_PPQ    96
#define BT_BAR    (BT_PPQ * 4)
#define BT_RECALL 256
struct BtEv  { uint16_t t; uint8_t pad; uint8_t var; };      // pad bit 7: skip its next pass (recorded just ahead of the playhead);
                                                             // var 0xFF none, else (16 LEVELS) type << 4 | level
struct BtSeq { uint16_t n; uint8_t bars; uint8_t pad_; BtEv ev[BT_MAXEV]; };
struct BtHit { uint32_t ms; uint8_t pad, var; };
struct BtMem {
    BtSeq   seq[BT_SEQS];
    BtSeq   undo;                     // the sequence before the last REC pass / erase / recall / clear (B3 swaps them)
    uint8_t lvl[16];                  // the pads' own level (%), tune (semitones), length (% of SAMPL's window), choke group (0 none)
    int8_t  tune[16];
    uint8_t len[16];
    uint8_t grp[16];
    BtHit   recall[BT_RECALL];        // every hit played live without REC (SEQ RECALL), a ring
    uint16_t recallW;
    uint8_t  undoSeq;                 // which sequence the undo holds
};
static BtMem* btMem = nullptr;
static bool btEnsure() {
    if (btMem) return true;
    btMem = (BtMem*)audioModeMem(sizeof(BtMem));
    if (!btMem) return false;
    memset(btMem, 0, sizeof(BtMem));
    for (int s = 0; s < BT_SEQS; s++) btMem->seq[s].bars = 2;
    btMem->undo.bars = 2; btMem->undoSeq = 0xFF;
    for (int p = 0; p < 16; p++) { btMem->lvl[p] = 100; btMem->len[p] = 100; }
    return true;
}

enum { BTP_PADS, BTP_LEVELS, BTP_FLEX, BTP_MUTE, BTP_N };
static const char* const kBtPage[BTP_N] = {"PADS", "16 NIV", "FLEX", "MUTE"};
static const uint8_t kBtQ[6] = {0, 48, 32, 24, 16, 12};             // OFF 1/8 1/8T 1/16 1/16T 1/32
static const char* const kBtQName[6] = {"OFF", "1/8", "1/8T", "1/16", "1/16T", "1/32"};
static const uint8_t kBtRep[6] = {96, 48, 32, 24, 16, 12};          // 1/4 1/8 1/8T 1/16 1/16T 1/32
static const char* const kBtRepName[6] = {"1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32"};
static const char* const kBtLvType[4] = {"TUNE", "NIVEAU", "LONGUEUR", "DEBUT"};
static const char* const kBtMetro[3] = {"OFF", "EN REC", "TOUJOURS"};

static uint8_t  btCur = 0;
static int8_t   btQueued = -1;
static bool     btPlaying = false, btRec = false, btRepeat = false, btErase = false, btOpt = false;
static uint8_t  btQ = 3, btRepDiv = 3, btSwing = 50, btLvType = 0, btPage = BTP_PADS, btMetro = 1, btFlexLoop = 0, btOptCur = 0;
static volatile uint8_t btSel = 0, btLvPad = 0;
static volatile bool btMute[16];
static int8_t   btHelp = -1;
static uint32_t btHitMs[16];
static uint32_t btPlays = 0, btRecalls = 0;
// the clock: absolute ticks from an anchor (always running: the repeats use it stopped too); the sequence starts at btBase
static uint32_t btAnchorMs = 0;
static double   btAnchorTick = 0.0, btBase = 0.0, btLast = 0.0;
static float    btAnchorBpm = 120.0f;
static double btAbs(uint32_t ms) { return btAnchorTick + (double)(int32_t)(ms - btAnchorMs) * (double)btAnchorBpm * BT_PPQ / 60000.0; }
static uint32_t btLenT() { return (uint32_t)btMem->seq[btCur].bars * BT_BAR; }
// the keys' task -> loop(): the hits to record / remember, the erases (one producer, one consumer)
struct BtQ { uint32_t ms; uint8_t pad, var, op; };    // op 0 a hit, 1 an erase
static BtQ btQueue[32];
static volatile uint8_t btQw = 0, btQr = 0;
static void btPush(uint8_t op, uint8_t pad, uint8_t var, uint32_t ms) {
    const uint8_t w = btQw, nw = (uint8_t)((w + 1) & 31);
    if (nw == btQr) return;                           // (full: dropped)
    btQueue[w] = {ms, pad, var, op};
    btQw = nw;
}
// the keys held: their pad / variation, their next repeat (absolute tick; 0 none yet)
static volatile bool btHeld[16];
static uint8_t  btHeldPad[16], btHeldVar[16];
static double   btRepNext[16];
static volatile int8_t btFlexReq = -1;

// ---- a pad played ----
static uint8_t btLevelOf(int key) { return (uint8_t)((3 - key / 4) * 4 + key % 4); }   // 16 LEVELS: the bottom-left key the lowest
static void btPlayPad(uint8_t pad, uint8_t var, float velMul = 1.0f) {
    if (pad >= 16 || !btMem || !micHas(pad)) return;
    const MicSlot& m = s_micSlot[pad];
    float lvl = btMem->lvl[pad] / 100.0f * velMul, semis = (float)m.semis + btMem->tune[pad];
    float len = m.len * btMem->len[pad] / 100.0f, f0 = m.f0;
    if (var != 0xFF) {
        const int ty = var >> 4, i = var & 15;
        if (ty == 0) semis += (float)(i - 3);                          // (the original pitch on the 4th key, as the MPC)
        else if (ty == 1) lvl *= (i + 1) / 16.0f;
        else if (ty == 2) len *= (i + 1) / 16.0f;
        else { const float d = len * i / 16.0f; f0 += d; len -= d; }
    }
    if (lvl < 0.01f) return;
    if (const uint8_t g = btMem->grp[pad]) for (int p = 0; p < 16; p++) if (p != pad && btMem->grp[p] == g) audioStopKey((uint8_t)p);   // choke
    audioKeyPitchShift((float)m.shift);
    audioPlayKeyWin(pad, 0.9f * fminf(lvl, 1.0f), f0, fminf(1.0f, f0 + fmaxf(len, 0.002f)), false, m.mode & 1, semis, m.boost);
    btHitMs[pad] = millis();
    btPlays++;
}

// ---- the sequence ----
static void btSnap() { btMem->undo = btMem->seq[btCur]; btMem->undoSeq = btCur; }
static void btUndo() {
    if (btMem->undoSeq != btCur) { msgShow("ANNULER", "RIEN A ANNULER"); return; }
    const BtSeq t = btMem->seq[btCur]; btMem->seq[btCur] = btMem->undo; btMem->undo = t;   // (again: redo)
    msgShow("ANNULER", "FAIT (B3: REFAIRE)");
}
static int btSwingOf(uint16_t t) {                    // a 1/16 on the grid: BEAT's panel groove (F2 twice, the sequencers' own, 2026-12-18)
    if (t % 24) return 0;                             // + the live swing: an odd 1/16 late by (swing - 50) % of two 1/16
    int o = (int)lroundf(bmOffset((t / 24) & 15, 0.0f) * 24.0f);
    if (btSwing > 50 && ((t / 24) & 1)) o += (btSwing - 50) * 48 / 100;
    return o;
}
static bool btInsert(uint16_t t, uint8_t pad, uint8_t var, bool skip) {
    BtSeq& s = btMem->seq[btCur];
    for (int i = 0; i < s.n; i++) if (s.ev[i].t == t && (s.ev[i].pad & 15) == pad && s.ev[i].var == var) return true;   // (already)
    if (s.n >= BT_MAXEV) { msgShow("BEAT", "SEQUENCE PLEINE"); return false; }
    int i = s.n;
    while (i > 0 && s.ev[i - 1].t > t) { s.ev[i] = s.ev[i - 1]; i--; }
    s.ev[i] = {t, (uint8_t)(pad | (skip ? 0x80 : 0)), var};
    s.n++;
    return true;
}
static uint16_t btQuant(double pos, uint32_t len, double* unwrapped) {   // pos in [0, len): on the grid (Q), wrapped
    double q = pos;
    if (kBtQ[btQ]) q = floor(pos / kBtQ[btQ] + 0.5) * kBtQ[btQ];
    *unwrapped = q;
    long t = lround(floor(q)) % (long)len; if (t < 0) t += len;
    return (uint16_t)t;
}
static void btRecordAbs(double abs, uint8_t pad, uint8_t var) {   // a hit at that absolute tick, recorded (REC while playing)
    const uint32_t len = btLenT();
    double pos = fmod(abs - btBase, (double)len); if (pos < 0) pos += len;
    double un;
    const uint16_t t = btQuant(pos, len, &un);
    const double eff = un + btSwingOf(t), done = btLast - btBase;
    btInsert(t, pad, var, eff > done);                // ahead of what played: its first pass skipped (heard live already)
}
static void btErasePad(uint8_t pad, uint8_t var) {
    BtSeq& s = btMem->seq[btCur];
    int w = 0;
    for (int i = 0; i < s.n; i++) if (!((s.ev[i].pad & 15) == pad && (var == 0xFF || s.ev[i].var == var))) s.ev[w++] = s.ev[i];
    if (w != s.n) { char b[32]; snprintf(b, sizeof b, "PAD %d: %d COUPS", pad + 1, s.n - w); msgShow("EFFACE", b); }
    s.n = (uint16_t)w;
}
static void btSeqStart() {
    const uint32_t now = millis();
    btAnchorTick = btAbs(now); btAnchorMs = now; btAnchorBpm = bpmF();
    btBase = btAnchorTick; btLast = btBase - 0.001;   // (an event at 0 plays at once)
    for (int k = 0; k < 16; k++) btRepNext[k] = 0.0;
    btPlaying = true;
}
static void btSeqStop() {
    btPlaying = false;
    if (btRec) btRec = false;
    btQueued = -1;
}
static void btMetroClick(uint32_t t) {
    if (!btMetro || (btMetro == 1 && !btRec)) return;
    playDrum(DRUM2_CH, t % BT_BAR == 0 ? 0.75f : 0.4f, (uint8_t)(kDrum2DefaultPitch[DRUM2_CH] + (t % BT_BAR == 0 ? 7 : 0)), kDrum2DefaultDecay[DRUM2_CH] * 0.4f);
}
static void btAdvance(double now) {                   // the events between the last pass and now; the sequence's end: the next one
    int guard = 0;
    while (btLast < now && guard++ < 8) {
        const uint32_t len = btLenT();
        const double end = btBase + len, segEnd = now < end ? now : end;
        const double a = btLast - btBase, b = segEnd - btBase;
        BtSeq& s = btMem->seq[btCur];
        for (int i = 0; i < s.n; i++) {
            BtEv& e = s.ev[i];
            double eff = e.t + btSwingOf(e.t); if (eff >= len) eff -= len; else if (eff < 0) eff += len;
            if (eff < a || eff >= b) continue;
            if (e.pad & 0x80) { e.pad &= 0x7F; continue; }
            if (!btMute[e.pad & 15]) btPlayPad(e.pad & 15, e.var);
        }
        for (uint32_t t = (uint32_t)ceil(a / BT_PPQ) * BT_PPQ; t < b; t += BT_PPQ) btMetroClick(t);
        btLast = segEnd;
        if (segEnd >= end) {                          // the end: a queued sequence takes over, from its start
            btBase = end;
            if (btQueued >= 0) { btCur = (uint8_t)btQueued; btQueued = -1; }
        }
    }
}

// ---- SEQ RECALL ----
static void btRecallPush(uint8_t pad, uint8_t var, uint32_t ms) {
    btMem->recall[btMem->recallW % BT_RECALL] = {ms, pad, var};
    btMem->recallW = (uint16_t)((btMem->recallW + 1) % BT_RECALL);
}
static void btRecall() {
    int n = 0;
    const uint32_t now = millis();
    const double tpm = (double)bpmF() * BT_PPQ / 60000.0;
    // the newest hits, newest first
    auto hit = [&](int i) -> BtHit& { return btMem->recall[(btMem->recallW + BT_RECALL - 1 - i) % BT_RECALL]; };
    if (btPlaying) {                                  // playing: the last turn's hits where they fell in it
        const uint32_t len = btLenT();
        const double lenMs = len / tpm, nowPos = btAbs(now) - btBase;
        btSnap();
        for (int i = 0; i < BT_RECALL; i++) {
            const BtHit& h = hit(i);
            if (!h.ms || (double)(now - h.ms) > lenMs) break;
            double pos = fmod(nowPos - (now - h.ms) * tpm, (double)len); if (pos < 0) pos += len;
            double un; const uint16_t t = btQuant(pos, len, &un);
            if (btInsert(t, h.pad, h.var, false)) n++;
        }
    } else {                                          // stopped: the last phrase (gaps under 2 s), its first hit on the 1
        int m = 0;
        while (m < BT_RECALL && hit(m).ms && (m == 0 || hit(m - 1).ms - hit(m).ms < 2000)) m++;
        if (!m) { msgShow("RAPPEL", "RIEN DE JOUE"); return; }
        const uint32_t t0 = hit(m - 1).ms;
        double span = (hit(0).ms - t0) * tpm + 1.0;
        uint8_t bars = 1;
        while (bars < 8 && bars * (double)BT_BAR < span) bars = (uint8_t)(bars * 2);
        btSnap();
        BtSeq& s = btMem->seq[btCur];
        s.n = 0; s.bars = bars;
        const uint32_t len = btLenT();
        for (int i = m - 1; i >= 0; i--) {
            const double pos = (hit(i).ms - t0) * tpm;
            if (pos >= len) break;
            double un; const uint16_t t = btQuant(pos, len, &un);
            if (btInsert(t, hit(i).pad, hit(i).var, false)) n++;
        }
        btSeqStart();
    }
    memset(btMem->recall, 0, sizeof btMem->recall); btMem->recallW = 0;   // (recalled once)
    btRecalls++;
    char b[28]; snprintf(b, sizeof b, "%d COUPS, %d MES.", n, btMem->seq[btCur].bars);
    msgShow("RAPPEL", b);
}

// ---- FLEX: rhythmic FX patterns on the punch looper (FlexBeat's idea), a 16th a character ----
// . keep  - dry (loops off, crush off)  a b c d a loop of 1/4 1/8 1/16 1/32 (a roll under a loop: its length from the same start)
// A B C D the same, a NEW loop (the last 1/4 .. 1/32 captured again)  r reversed  h half speed  s the speed's sign flipped (a scratch)
// t a tape stop  x crushed  ? any of them (CHAOS)
struct BtFlex { const char* name; const char* pat; };
static const BtFlex kBtFlex[16] = {
    {"OFF",      "-..............."}, {"BEGAIE",   "-...........c..."}, {"ROULEAU",  "-.......b...c.d."}, {"ENVERS",   "-.......r......."},
    {"RALENTI",  "-.......h......."}, {"FREIN",    "-...........t..."}, {"SCRATCH",  "-.......Bsss.sss"}, {"ECHO",     "-...A...-...A..."},
    {"DOUBLE",   "-.......B...B..."}, {"LOFI",     "x.......-......."}, {"GLITCH",   "-..D.-..C.-.D.C."}, {"ACCEL",    "-...b...c...d..."},
    {"MIROIR",   "-.......B...r..."}, {"CASSETTE", "-.......h...t..."}, {"SAUTS",    "-...C..C..C..C.."}, {"CHAOS",    "????????????????"}};
static uint8_t  btFlex = 0;                           // the preset playing (0 none)
static double   btFlexBase = 0.0;
static int      btFlexStep = -1;
static uint32_t btFlexSteps = 0;
static float    btFxLoop = 0.0f, btFxRate = 1.0f, btFxTape = 0.0f;
static bool     btFxCrush = false;
static uint32_t btFxNewAt = 0;                        // a NEW loop: sent one block after the "off" (the audio task takes the last request)
static void btFxSend() { audioPunchSet(btFxLoop, btFxRate, btFxTape); audioPunchCrush(btFxCrush ? 8 : 16, btFxCrush ? 3 : 1); }
static void btFlexOff() {
    if (!btFlex && !btFxCrush && btFxLoop == 0.0f && btFxRate == 1.0f && btFxTape == 0.0f) return;
    btFlex = 0; btFlexStep = -1; btFxNewAt = 0;
    btFxLoop = 0.0f; btFxRate = 1.0f; btFxTape = 0.0f; btFxCrush = false;
    btFxSend();
}
static void btFlexAct(char c) {
    if (c == '?') { static const char kAny[] = "..-bcdrhsCx"; c = kAny[random(sizeof kAny - 1)]; }
    const float beat = 60.0f / bpmF();
    float len = 0.0f; bool fresh = false;
    switch (c) {
        case '.': return;
        case '-': btFxLoop = 0.0f; btFxRate = 1.0f; btFxTape = 0.0f; btFxCrush = false; break;
        case 'a': case 'A': len = beat; break;
        case 'b': case 'B': len = beat / 2; break;
        case 'c': case 'C': len = beat / 4; break;
        case 'd': case 'D': len = beat / 8; break;
        case 'r': btFxRate = -fabsf(btFxRate); break;
        case 'h': btFxRate *= 0.5f; break;
        case 's': btFxRate = -btFxRate; if (btFxLoop == 0.0f) btFxLoop = beat / 2; break;
        case 't': btFxTape = beat; break;
        case 'x': btFxCrush = true; break;
    }
    if (len > 0.0f) { fresh = c < 'a' || btFxLoop == 0.0f; btFxLoop = len; }
    if (fresh && c < 'a') {                           // a new capture: the loop off for a block first
        audioPunchSet(0.0f, 1.0f, 0.0f);
        btFxNewAt = millis() + 4;
        return;
    }
    btFxSend();
}
static void btFlexTick(double now) {
    const int8_t req = btFlexReq;
    if (req >= 0) {
        btFlexReq = -1;
        if (req == 0 || req == btFlex) { btFlexOff(); msgShow("FLEX", "OFF"); }
        else {
            audioPunchPrepare();
            btFlex = (uint8_t)req; btFlexStep = -1;
            // on the next beat of the sequence while it plays, else at once
            btFlexBase = btPlaying ? btBase + ceil((now - btBase) / BT_PPQ) * BT_PPQ : now;
            msgShow("FLEX", kBtFlex[req].name);
        }
    }
    if (btFxNewAt && (int32_t)(millis() - btFxNewAt) >= 0) { btFxNewAt = 0; btFxSend(); }
    if (!btFlex || now < btFlexBase) return;
    const long st = (long)floor((now - btFlexBase) / 24.0);
    if (st == btFlexStep) return;
    if (st >= 16 && !btFlexLoop) { btFlexOff(); return; }   // (once: a bar, then dry)
    btFlexStep = (int)st;
    btFlexAct(kBtFlex[btFlex].pat[st % 16]);
    btFlexSteps++;
}

// ---- the hooks ----
static CtrlLabels btLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "REC", "FX", "OPT."};
    return {"SEQ", "NIVEAU", "TUNE", "LONG", "SWING", "PLAY", "REC", "FX", "OPT."};
}
static void btEnter(uint8_t prev) {
    (void)prev;
    if (!btEnsure()) { msgShow("BEAT", "MEMOIRE PLEINE"); return; }
    audioKeysBorrow();                            // SAMPL's keys (its kit), as MICRO does
    audioKeysSetBus(0, MIC_SLOTS, 3);             // (its pitch shifter)
    audioClearAllKeys();
    micMapLoad();
    int full = 0;
    for (int k = 0; k < MIC_SLOTS; k++) { micLoadSlot(k); full += micHas(k); }
    memset((void*)btHeld, 0, sizeof btHeld);
    memset((void*)btMute, 0, sizeof btMute);
    btQr = btQw;
    const uint32_t now = millis();
    btAnchorTick = 0.0; btAnchorMs = now; btAnchorBpm = bpmF();
    btPlaying = btRec = btErase = btOpt = false; btHelp = -1;
    if (!full) msgShow("BEAT: KIT VIDE", "REMPLIR LES TOUCHES DANS SAMPL");
}
static void btExit(uint8_t next) {
    (void)next;
    btSeqStop(); btFlexOff(); btOpt = false; btHelp = -1; btErase = false;
    if (s_micDirty) micMapSave();                 // (the runner's beatkit: SAMPL's map)
    audioStopAllSamples();
    audioKeysSetBus(0, MIC_SLOTS, 0);
    audioKeyPitchShift(0.0f);
    audioKeysReturn();
}
static void btPlayBtn() {                         // F1: play / stop (from the sequence's start)
    if (!btMem) return;
    if (btPlaying) { btSeqStop(); msgShow("BEAT", "STOP"); } else btSeqStart();
}
enum { BO_BARS, BO_Q, BO_REP, BO_LVL, BO_FLEX, BO_METRO, BO_GRP, BO_CLEAR, BO_N };
static const char* const kBtOptName[BO_N] = {"LONGUEUR SEQ", "QUANTIF", "REPEAT", "16 NIVEAUX", "FLEX", "METRONOME", "GROUPE PAD", "EFFACER SEQ"};
static void btOptValue(int i, char* o, size_t n) {
    switch (i) {
        case BO_BARS:  snprintf(o, n, "%d MES.", btMem->seq[btCur].bars); break;
        case BO_Q:     snprintf(o, n, "%s", kBtQName[btQ]); break;
        case BO_REP:   snprintf(o, n, "%s", kBtRepName[btRepDiv]); break;
        case BO_LVL:   snprintf(o, n, "%s", kBtLvType[btLvType]); break;
        case BO_FLEX:  snprintf(o, n, "%s", btFlexLoop ? "BOUCLE" : "1 MESURE"); break;
        case BO_METRO: snprintf(o, n, "%s", kBtMetro[btMetro]); break;
        case BO_GRP:   if (btMem->grp[btSel]) snprintf(o, n, "P%d: %d", btSel + 1, btMem->grp[btSel]); else snprintf(o, n, "P%d: OFF", btSel + 1); break;
        default:       snprintf(o, n, "%d COUPS", btMem->seq[btCur].n); break;
    }
}
// the sequence's bars x2 (the events copied into the new half) / /2 (what is past the half cut); F4's line and BEAT's panel (F2 twice)
static void btBarsStep(int d) {
    BtSeq& s = btMem->seq[btCur];
    const uint8_t ob = s.bars, nb = (uint8_t)grvClamp(d > 0 ? ob * 2 : ob / 2, 1, 8);
    if (nb == ob) return;
    btSnap();
    if (nb > ob) { const int n0 = s.n; for (int i = 0; i < n0; i++) btInsert((uint16_t)(s.ev[i].t + ob * BT_BAR), s.ev[i].pad & 15, s.ev[i].var, false); }
    else { int w = 0; for (int i = 0; i < s.n; i++) if (s.ev[i].t < nb * BT_BAR) s.ev[w++] = s.ev[i]; s.n = (uint16_t)w; }
    s.bars = nb;
}
static void btOptChange(int d) {
    switch (btOptCur) {
        case BO_BARS: btBarsStep(d); break;
        case BO_Q:     btQ = (uint8_t)grvClamp((int)btQ + d, 0, 5); break;
        case BO_REP:   btRepDiv = (uint8_t)grvClamp((int)btRepDiv + d, 0, 5); break;
        case BO_LVL:   btLvType = (uint8_t)((btLvType + 4 + d) % 4); break;
        case BO_FLEX:  btFlexLoop ^= 1; break;
        case BO_METRO: btMetro = (uint8_t)((btMetro + 3 + d) % 3); break;
        case BO_GRP:   btMem->grp[btSel] = (uint8_t)grvClamp((int)btMem->grp[btSel] + d, 0, 4); break;
        default:       btSnap(); btMem->seq[btCur].n = 0; msgShow("EFFACER", "SEQUENCE VIDE (B3: ANNULER)"); break;
    }
}
static void btButton(uint8_t btn, bool pressed) {   // the logical buttons: 1 REC (F2), 3 the options (F4)
    if (!pressed || !btMem) return;
    if (btn == 1) {
        if (!btRec) { btSnap(); btRec = true; if (!btPlaying) btSeqStart(); }
        else btRec = false;
    }
    if (btn == 3) btOpt = !btOpt;
}
static void btKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task: plays at once, the rest to loop() through btPush())
    const int k = micSlotOf(row, col);
    if (k < 0 || !btMem) return;
    if (!pressed) { btHeld[k] = false; return; }
    if (btOpt) btOpt = false;
    if (btPage == BTP_FLEX) { btFlexReq = (int8_t)k; return; }
    if (btPage == BTP_MUTE) { btMute[k] = !btMute[k]; return; }
    const uint8_t pad = btPage == BTP_LEVELS ? btLvPad : (uint8_t)k;
    const uint8_t var = btPage == BTP_LEVELS ? (uint8_t)(btLvType << 4 | btLevelOf(k)) : 0xFF;
    if (btErase) { btPush(1, pad, btPage == BTP_LEVELS ? var : 0xFF, millis()); return; }
    btHeldPad[k] = pad; btHeldVar[k] = var; btRepNext[k] = 0.0; btHeld[k] = true;
    if (btPage == BTP_PADS) btSel = pad;
    btPlayPad(pad, var);
    btPush(0, pad, var, millis());
}
static int btKnobKey() { return btSel; }
static void btFmt(int k, char* o, size_t n, float* norm) {
    const int p = btSel;
    switch (k) {
        case 0: snprintf(o, n, "%d%%", btMem->lvl[p]); *norm = btMem->lvl[p] / 100.0f; break;
        case 1: snprintf(o, n, "%+d", btMem->tune[p]); *norm = (btMem->tune[p] + 24) / 48.0f; break;
        case 2: snprintf(o, n, "%d%%", btMem->len[p]); *norm = btMem->len[p] / 100.0f; break;
        default: snprintf(o, n, "%d%%", btSwing); *norm = (btSwing - 50) / 25.0f; break;
    }
}
static bool btPotLive(int i, char* out, size_t n, float* norm) { if (i < 0 || i > 3 || !btMem) return false; btFmt(i, out, n, norm); return true; }
static void btPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    if (!btMem) return;
    static const char* const kName[4] = {"NIVEAU", "TUNE", "LONGUEUR", "SWING"};
    const int p = btKnobKey();
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, 1000 + p);
        switch (k) {
            case 0: { acc += d * 100.0f; const int s = (int)acc; acc -= s; btMem->lvl[p] = (uint8_t)grvClamp((int)btMem->lvl[p] + s, 0, 100); break; }
            case 1: { acc += d * 48.0f;  const int s = (int)acc; acc -= s; btMem->tune[p] = (int8_t)grvClamp((int)btMem->tune[p] + s, -24, 24); break; }
            case 2: { acc += d * 95.0f;  const int s = (int)acc; acc -= s; btMem->len[p] = (uint8_t)grvClamp((int)btMem->len[p] + s, 5, 100); break; }
            default: { float& a = potAcc(6, 999); a += d * 25.0f; const int s = (int)a; a -= s; btSwing = (uint8_t)grvClamp((int)btSwing + s, 50, 75); break; }
        }
        char vb[16], t[16]; float nm; btFmt(k, vb, sizeof vb, &nm);
        if (k < 3) snprintf(t, sizeof t, "%s P%d", kName[k], p + 1); else snprintf(t, sizeof t, "%s", kName[k]);
        potPopupShow(t, vb);
    }
}
static bool btEnc(int ea, int eb) {               // true: A taken (the options); else A stays the tempo
    if (!btMem) return false;
    if (btOpt) {
        if (eb) btOptCur = (uint8_t)grvClamp((int)btOptCur + eb, 0, BO_N - 1);
        if (ea) { if (btOptCur == BO_CLEAR || btOptCur == BO_FLEX) btOptChange(1); else btOptChange(ea > 0 ? 1 : -1); }
        return true;
    }
    if (!eb) return false;
    const int base = btQueued >= 0 ? btQueued : btCur, nx = (base + (eb > 0 ? 1 : -1) + BT_SEQS) % BT_SEQS;
    char b[28];
    if (btPlaying) { btQueued = (int8_t)(nx == btCur ? -1 : nx); snprintf(b, sizeof b, "%c A LA FIN", 'A' + nx); }
    else { btCur = (uint8_t)nx; snprintf(b, sizeof b, "%c: %d MES., %d COUPS", 'A' + nx, btMem->seq[nx].bars, btMem->seq[nx].n); }
    msgShow("SEQUENCE", b);
    return false;
}
static void btEncPush() {                         // encoder B pushed: the keys' page (the options open: the value)
    if (!btMem) return;
    if (btOpt) { btOptChange(1); return; }
    btPage = (uint8_t)((btPage + 1) % BTP_N);
    if (btPage == BTP_LEVELS) btLvPad = btSel;
    char b[24];
    if (btPage == BTP_LEVELS) snprintf(b, sizeof b, "%s DU PAD %d", kBtLvType[btLvType], btLvPad + 1);
    else snprintf(b, sizeof b, "%s", btPage == BTP_FLEX ? "16 MOTIFS D'EFFETS" : btPage == BTP_MUTE ? "TOUCHE: MUET" : "LES 16 PADS");
    msgShow(kBtPage[btPage], b);
}
static bool btModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3 (at their release; held: btBtnHold())
    if (!btMem) return false;
    if (i == 0) { if (act) { btRepeat = !btRepeat; msgShow("NOTE REPEAT", btRepeat ? kBtRepName[btRepDiv] : "OFF"); } snprintf(lbl, n, "%s", btRepeat ? "REP ON" : "REPEAT"); return true; }
    if (i == 1) { if (act) btRecall(); snprintf(lbl, n, "RAPPEL"); return true; }
    if (i == 2) { if (act) btUndo(); snprintf(lbl, n, "%s", btErase ? "EFFACE" : "ANNULER"); return true; }
    return false;
}
static void btBtnHold(int i, bool on) {           // B3 held: ERASE (a key then erases its pad's events); B1 / B2: what they do
    if (i == 2) { if (on && btMem) btSnap(); btErase = on; btHelp = -1; return; }
    btHelp = on ? (int8_t)i : (int8_t)-1;
}
static void btTick() {
    if (!btMem) return;
    const uint32_t ms = millis();
    if (bpmF() != btAnchorBpm) { btAnchorTick = btAbs(ms); btAnchorMs = ms; btAnchorBpm = bpmF(); }
    const double now = btAbs(ms);
    while (btQr != btQw) {                        // the keys' hits: recorded, or remembered for RECALL
        const BtQ q = btQueue[btQr];
        btQr = (uint8_t)((btQr + 1) & 31);
        if (q.op == 1) { btErasePad(q.pad, q.var); continue; }
        if (btRec && btPlaying) btRecordAbs(btAbs(q.ms), q.pad, q.var);
        else btRecallPush(q.pad, q.var, q.ms);
    }
    if (btOpt) {                                  // F4: the joystick's Y the line, X the value
        static uint32_t nY = 0, nX = 0;
        const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
        const int dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0, dx = jx > 0.6f ? 1 : jx < -0.6f ? -1 : 0;
        if (!dy) nY = 0; else if (!nY || (int32_t)(ms - nY) >= 0) { btOptCur = (uint8_t)grvClamp((int)btOptCur + dy, 0, BO_N - 1); nY = ms + (nY ? 150 : 350); }
        if (!dx) nX = 0;
        else if (!nX || (int32_t)(ms - nX) >= 0) {
            const bool once = btOptCur == BO_CLEAR || btOptCur == BO_FLEX;
            if (!once || !nX) btOptChange(once ? 1 : dx);
            nX = ms + (nX ? 150 : 350);
        }
    }
    if (btPlaying) btAdvance(now);
    // NOTE REPEAT: the keys held repeat on the grid (B1 latched: its rate; else the joystick's Y: 1/8 .. 1/32 the further it goes)
    const float ay = btOpt || s_overlay != OVERLAY_NONE ? 0.0f : fabsf(cachedJoyY / 64.0f);
    const int rate = btRepeat ? kBtRep[btRepDiv] : ay < 0.35f ? 0 : ay < 0.6f ? 48 : ay < 0.85f ? 24 : 12;
    for (int k = 0; k < 16; k++) {
        if (!btHeld[k] || !rate) { btRepNext[k] = 0.0; continue; }
        if (btRepNext[k] == 0.0) {
            const double g = btPlaying ? btBase : now;   // (on the sequence's grid while it plays)
            btRepNext[k] = g + (floor((now - g) / rate) + 1.0) * rate;
            continue;
        }
        if (now < btRepNext[k]) continue;
        btPlayPad(btHeldPad[k], btHeldVar[k]);
        if (btRec && btPlaying) btRecordAbs(btRepNext[k], btHeldPad[k], btHeldVar[k]);
        else btRecallPush(btHeldPad[k], btHeldVar[k], ms);
        btRepNext[k] += rate;
        if (btRepNext[k] < now) btRepNext[k] = now + rate;   // (a long pass: no burst)
    }
    btFlexTick(now);
}
static uint8_t btHue(int p) { static const uint8_t c[8] = {GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME, GC_GREEN, GC_CYAN, GC_BLUE, GC_PINK}; return c[p & 7]; }
static void btDraw(char* buf, size_t bufN) {
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 10); oled.setDrawColor(1);
    oled.setFont(u8g2_font_5x7_tf);
    if (!btMem) { oled.drawStr(0, 7, "BEAT: MEMOIRE PLEINE"); return; }
    const BtSeq& s = btMem->seq[btCur];
    const uint32_t len = btLenT();
    const double pos = btPlaying ? fmod(btAbs(millis()) - btBase, (double)len) : 0.0;
    snprintf(buf, bufN, "SEQ %c%s %d MES.", 'A' + btCur, btQueued >= 0 ? (btQueued == 0 ? ">A" : btQueued == 1 ? ">B" : btQueued == 2 ? ">C" : ">D") : "", s.bars);
    oled.drawStr(0, 7, buf);
    if (btPlaying) snprintf(buf, bufN, "%s %d.%d", btRec ? "REC" : ">", (int)(pos / BT_BAR) + 1, (int)fmod(pos / BT_PPQ, 4.0) + 1);
    else snprintf(buf, bufN, "STOP");
    oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    colRect(0, 0, 128, 8, btRec ? GC_RED : GC_GREEN);
    // the sequence: a row of 3 px per pad, its events, the bars and beats, the playhead
    const int gy = 9, gh = 3;
    for (uint32_t t = 0; t < len; t += BT_PPQ) {
        const int x = (int)(t * 128 / len);
        if (t % BT_BAR == 0) oled.drawVLine(x, gy, 16 * gh); else for (int y = gy; y < gy + 16 * gh; y += 4) oled.drawPixel(x, y);
    }
    for (int i = 0; i < s.n; i++) {
        const int p = s.ev[i].pad & 15, x = (int)(((int)s.ev[i].t + btSwingOf(s.ev[i].t) + (int)len) % (int)len * 128 / (int)len);
        oled.drawBox(x, gy + p * gh, 2, gh - 1);
    }
    for (int p = 0; p < 16; p++) colRect(0, gy + p * gh, 128, gh, btMute[p] ? GC_DARK : !micHas(p) ? GC_GREY : btHue(p));
    if (btPlaying) { oled.setDrawColor(2); oled.drawVLine((int)(pos * 128 / len), gy, 16 * gh); oled.setDrawColor(1); }
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "%d BPM  Q %s  SW %d%%  %s", (int)lroundf(bpmF()), kBtQName[btQ], btSwing, btRepeat ? kBtRepName[btRepDiv] : "");
    oled.drawStr(0, 63, buf);
    colRect(0, 57, 128, 7, GC_WHITE);
    for (int k = 0; k < 4; k++) {
        static const char* const kN[4] = {"NIV", "TUNE", "LONG", "SWING"};
        char v[12]; float nm; btFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %s %s", GRV_POT_NUM(k), kN[k], v);
        oled.drawStr((k & 1) * 64, 71 + (k >> 1) * 8, buf);
        colRect((k & 1) * 64, 64 + (k >> 1) * 8, 64, 8, GC_POT(k));
    }
    {   // the page, the pad picked
        char nm[16]; micSlotName(btPage == BTP_LEVELS ? btLvPad : btSel, nm, sizeof nm);
        if (btPage == BTP_LEVELS) snprintf(buf, bufN, "16 NIV %s P%d %.10s", kBtLvType[btLvType], btLvPad + 1, nm);
        else if (btPage == BTP_FLEX) snprintf(buf, bufN, "FLEX %s %s", kBtFlex[btFlex].name, btFlexLoop ? "BOUCLE" : "1 MES.");
        else if (btPage == BTP_MUTE) snprintf(buf, bufN, "MUTE: TOUCHE = MUET");
        else snprintf(buf, bufN, "%sP%d %.16s", btErase ? "EFFACE " : "", btSel + 1, nm);
        oled.drawStr(0, 86, buf);
        colRect(0, 80, 128, 8, btErase ? GC_RED : btPage == BTP_FLEX ? GC_VIOLET : btPage == BTP_LEVELS ? GC_YELLOW : GC_CYAN);
    }
    const char* fTxt[4] = {btPlaying ? "STOP" : "PLAY", "REC", "FX", "OPT."};
    const bool fOn[4] = {btPlaying, btRec, s_overlay != OVERLAY_NONE, btOpt};
    fKeysDraw(88, fTxt, fOn);
    if (btRec) colRect(32, 88, 32, 8, GC_RED);
    const uint32_t now = millis();
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) {
        const int key = r * 4 + c;
        char t[8]; bool on = btHeld[key]; uint8_t col = GC_CYAN;
        if (btPage == BTP_FLEX) { snprintf(t, sizeof t, "%.6s", kBtFlex[key].name); on = key == btFlex && key; col = GC_VIOLET; }
        else if (btPage == BTP_MUTE) { snprintf(t, sizeof t, btMute[key] ? "MUET" : "%d", key + 1); on = btMute[key]; col = micHas(key) ? btHue(key) : GC_GREY; }
        else if (btPage == BTP_LEVELS) {
            const int l = btLevelOf(key);
            if (btLvType == 0) snprintf(t, sizeof t, "%+d", l - 3); else snprintf(t, sizeof t, "%d%%", (l + 1) * 100 / 16);
            col = GC_YELLOW;
        } else {
            char nm[16]; micSlotName(key, nm, sizeof nm);
            snprintf(t, sizeof t, "%.5s", micHas(key) ? nm : "--");
            on = on || now - btHitMs[key] < 90;
            col = micHas(key) ? btHue(key) : GC_GREY;
        }
        keyCell(c, 96 + r * 8, 0, t, on, col);
    }
    if (btOpt) {
        oled.setDrawColor(0); oled.drawBox(0, 56, 128, 72); oled.setDrawColor(1);
        colBgRect(0, 56, 128, 72, GC_UNSET);
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(0, 63, "OPTIONS (F4: FERMER)");
        colRect(0, 56, 128, 8, GC_YELLOW);
        for (int i = 0; i < BO_N; i++) {
            const int y = 71 + i * 7;
            char v[16]; btOptValue(i, v, sizeof v);
            if (i == btOptCur) { oled.drawBox(0, y - 6, 128, 7); oled.setDrawColor(0); }
            oled.drawStr(2, y, kBtOptName[i]);
            oled.drawStr(126 - oled.getStrWidth(v), y, v);
            oled.setDrawColor(1);
        }
        colRect(0, 64, 128, 64, GC_WHITE);
    }
    if (btHelp >= 0) {
        static const char* const kHelp[2][6] = {
            {"B1: NOTE REPEAT", "LES TOUCHES TENUES SE", "  REPETENT SUR LA GRILLE", "  (F4: LA DIVISION)", "SANS B1: LE JOYSTICK Y", "  TENU, 1/8 A 1/32"},
            {"B2: RAPPEL", "CE QUI A ETE JOUE SANS", "  REC DEVIENT LA SEQUENCE", "ARRETE: LA DERNIERE PHRASE", "EN LECTURE: LE DERNIER", "  TOUR, AJOUTE"}};
        oled.setDrawColor(0); oled.drawBox(2, 30, 124, 62); oled.setDrawColor(1);
        colBgRect(2, 30, 124, 62, GC_UNSET);
        oled.drawFrame(2, 30, 124, 62);
        oled.setFont(u8g2_font_5x7_tf);
        for (int l = 0; l < 6; l++) oled.drawStr(6, 40 + l * 9, kHelp[btHelp][l]);
        colRect(2, 30, 124, 62, GC_CYAN);
    }
}
static void btLeds() {
    const uint32_t now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        const int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4 || !btMem) continue;
        const int key = (KBD_NOTE_ROWS - 1 - r) * 4 + (KBD_COLS - 1 - c);
        if (btPage == BTP_FLEX) { leds[li] = CHSV(200, 230, key == btFlex && key ? 255 : 30); continue; }
        if (btPage == BTP_LEVELS) { leds[li] = CHSV(40, 220, keyState[r][c] ? 255 : 20 + btLevelOf(key) * 8); continue; }
        if (!micHas(key)) continue;
        if (btPage == BTP_MUTE) { leds[li] = btMute[key] ? CRGB(0, 60, 0) : CHSV((uint8_t)(key * 16), 230, 90); continue; }   // (code green: red on the board's strip)
        const bool on = keyState[r][c] || now - btHitMs[key] < 90;
        leds[li] = CHSV((uint8_t)(key * 16), 230, on ? 255 : key == btSel ? 70 : 25);
    }
}
// The runner's metrics (simtBeat())
int32_t simtBeat(int k) {
    if (!btMem) return k == 99 ? 0 : -1;
    const BtSeq& s = btMem->seq[btCur];
    switch (k) {
        case 0: return btPlaying;
        case 1: return btRec;
        case 2: return btCur;
        case 3: return s.n;
        case 4: return s.bars;
        case 5: return btPage;
        case 6: return btRepeat;
        case 7: return btFlex;
        case 8: return (int32_t)btPlays;
        case 9: return (int32_t)btRecalls;
        case 10: { int m = 0; for (int p = 0; p < 16; p++) m += btMute[p]; return m; }
        case 11: return btSel;
        case 12: return btSwing;
        case 13: return btQ;
        case 14: return btPlaying ? (int32_t)fmod(btAbs(millis()) - btBase, (double)btLenT()) : -1;
        case 15: return btOpt;
        case 16: return btOptCur;
        case 17: return (int32_t)btFlexSteps;
        case 18: return audioPunchMode();
        case 19: return btErase;
        case 20: return btLvType;
        case 21: return btQueued;
        case 22: return s.n ? s.ev[0].t : -1;                 // the first event's tick
        case 23: { int m = 0; for (int i = 0; i < s.n; i++) m += s.ev[i].t % 24 == 0; return m; }   // events on the 1/16 grid
        case 24: { int m = 0; for (int i = 0; i < s.n; i++) m += s.ev[i].var != 0xFF; return m; }   // events with a 16 LEVELS variation
        case 25: return btMem->lvl[btSel];
        case 26: return btMem->tune[btSel];
        case 27: return btMem->len[btSel];
        case 28: { int f = 0; for (int p = 0; p < 16; p++) f += micHas(p); return f; }
        case 99: return 1;
    }
    return 0;
}
void simtBeatKit(int k, const char* path) {       // the runner's beatkit K PATH: that file on SAMPL's key k (BEAT's pad)
    if (k < 0 || k >= MIC_SLOTS) return;
    micMapLoad();
    if (!s_micPath) return;
    micSetFile(k, path);
}
void simtBeatEnc(int n) { btEnc(0, n); }
void simtBeatPush() { btEncPush(); }

// ==================== RACK's sequencer (2026-12-10) ====================
// The owner: "comme pour FM1, F1 et F2 servent à play et rec, avec la possibilité de changer le nombre de step avec F2 + joystick".
// FM1's model: 4 patterns of 16..128 steps (x2 / /2 with F2 held + JY), up to 4 notes a step, each its length in steps; F1 plays the
// shared clock (every sequencer's active pattern with it), F2 = REC: while playing a key lands on the nearest step (its length from its
// release), stopped = step entry at the cursor (a key the cursor's step holds is taken off). Encoder B turned = the pattern (queued at
// the bar's end while playing), pushed = clear it ("SUPPRIMER PAT", pushed again: cleared; 2026-12-11), turned while pushed = the
// page of K1-K4 (rackPageStep()). The notes are stored without the octave: F4's octave
// transposes the pattern too. It plays in the background as FM1's does (rkStepPlay() from the shared tick).
// Compiled twice (2026-12-22): RACK's (global) and SERUM's (main.cpp: namespace serseq, RK_MODE MODE_SERUM...), as drums2.inc for DRUMS2.
#ifndef RK_MODE
#define RK_MODE MODE_RACK
#define RK_NOTE_ON rkNoteOn
#define RK_NOTE_OFF rkNoteOff
#define RK_NAME "RACK"
#define RK_FRZ FRZ_U_RACK
#endif
#ifndef RK_PATS
#define RK_PATS  4
#define RK_STEPS 128
#define RK_POLY  4
#endif
struct RkStep { uint8_t note[RK_POLY], len[RK_POLY], vel[RK_POLY], skip; };
struct RkSeq  { RkStep st[RK_PATS][RK_STEPS]; uint8_t len[RK_PATS]; };   // ~8 KB, PSRAM
static RkSeq*   rkSeq = nullptr;
static uint8_t  rkCur = 0;
static int8_t   rkQueued = -1;
static uint32_t rkOrg = 0, rkStepCount = 0;
static bool     rkRec = false;
static uint8_t  rkCursor = 0, rkStepAt = 255, rkStepHeld = 0, rkStep = 0, rkStepMask = 0;   // (rkStepMask: the slots this press wrote)
static uint8_t  rkOnNote[16], rkOnLeft[16];
static unsigned long rkLastMs = 0;
struct RkRecKey { uint8_t step, slot; uint32_t start; bool on; };
static RkRecKey rkRecKey[KBD_NOTE_ROWS][KBD_COLS];

static bool rkEnsure() {
    if (rkSeq) return true;
    rkSeq = (RkSeq*)smpBigAlloc(sizeof(RkSeq));
    if (!rkSeq) return false;
    memset(rkSeq, 0, sizeof(RkSeq));
    memset(rkSeq->len, 16, sizeof rkSeq->len);
    return true;
}
static uint8_t rkCurPat() { return rkCur; }
static uint8_t rkLen() { return rkSeq ? rkSeq->len[rkCur] : 16; }
static uint8_t rkPos() { const uint32_t a = seqAbsStep(); return (uint8_t)((a >= rkOrg ? a - rkOrg : 0) % rkLen()); }
static void rkAllOff() {
    for (int i = 0; i < 16; i++) if (rkOnNote[i]) { RK_NOTE_OFF(rkOnNote[i]); rkOnNote[i] = 0; }
}
// The shown pattern emptied (its length kept since 2026-12-27: BEAT's settings stay), confirmed by encoder B's popup (fm1ClearAskClose(), fm1ClearSi 12).
static void rkPatClear() {
    if (!rkEnsure()) return;
    rkAllOff();
    memset(rkSeq->st[rkCur], 0, sizeof rkSeq->st[rkCur]);
    rkCursor = 0;
    msgShow("PATTERN", "EFFACE");
}
// From the shared tick, at each new step: the notes whose length ran out end, the step's own start.
static void rkStepPlay() {
    if (!rkSeq) return;
    if (drum2Step == 0 && rkQueued >= 0) { rkCur = (uint8_t)rkQueued; rkQueued = -1; rkOrg = seqAbsStep(); }
    rkStepCount++;
    rkLastMs = millis();
    for (int i = 0; i < 16; i++) if (rkOnNote[i] && --rkOnLeft[i] == 0) { RK_NOTE_OFF(rkOnNote[i]); rkOnNote[i] = 0; }
    rkStep = rkPos();
    if (frzMuted(RK_FRZ) || ::psGated(RK_MODE, 0)) return;   // played from the cache (src/freeze_ui.inc)
    RkStep& st = rkSeq->st[rkCur][rkStep];
    for (int k = 0; k < RK_POLY; k++) {
        if (!st.note[k]) continue;
        if (st.skip & (1 << k)) { st.skip &= (uint8_t)~(1 << k); continue; }   // just recorded ahead: it already sounds
        const uint8_t nt = (uint8_t)grvClamp((int)st.note[k] + 12 * noteMap.getOctave(), 1, 127);
        if (arSeqTake(RK_MODE, 0, nt, st.len[k])) continue;   // the arpeggiator plays the pattern (src/arp_menu.inc)
        for (int i = 0; i < 16; i++) if (rkOnNote[i] == nt) { RK_NOTE_OFF(nt); rkOnNote[i] = 0; }
        RK_NOTE_ON(nt, st.vel[k] / 127.0f);
        for (int i = 0; i < 16; i++) if (!rkOnNote[i]) { rkOnNote[i] = nt; rkOnLeft[i] = st.len[k] ? st.len[k] : 1; break; }
    }
}
// The cache (src/freeze_ui.inc): the playing pattern into its signature, its length (0: no note); the notes under way started again
static int rkFrz(uint32_t& h) {
    if (!rkSeq) return 0;
    const int n = rkLen(); bool any = false;
    for (int s = 0; s < n && !any; s++) for (int k = 0; k < RK_POLY; k++) any |= rkSeq->st[rkCur][s].note[k] != 0;
    if (!any) return 0;
    h = frzHash(h, rkSeq->st[rkCur], sizeof(RkStep) * n); h = frzHash(h, &rkOrg, sizeof rkOrg);
    return n;
}
static void rkChase() {
    if (!rkSeq || !drum2Playing) return;
    const int n = rkLen(), at = rkPos();
    for (int b = n - 1; b >= 0; b--) {   // (the oldest first: the glides' order; b 0: this step, already past)
        const RkStep& st = rkSeq->st[rkCur][(at - b + n) % n];
        for (int k = 0; k < RK_POLY; k++) if (st.note[k] && st.len[k] > b) {
            const uint8_t nt = (uint8_t)grvClamp((int)st.note[k] + 12 * noteMap.getOctave(), 1, 127);
            RK_NOTE_ON(nt, st.vel[k] / 127.0f);
            for (int i = 0; i < 16; i++) if (!rkOnNote[i]) { rkOnNote[i] = nt; rkOnLeft[i] = (uint8_t)(st.len[k] - b); break; }
        }
    }
}
// Every loop() pass: the transport stopped, the sequence's notes end.
static void rkSeqPoll() {
    static bool was = false;
    if (was && !drum2Playing) rkAllOff();
    if (!drum2Playing && rkQueued >= 0) { rkCur = (uint8_t)rkQueued; rkQueued = -1; }
    if (!was && drum2Playing) rkOrg = seqAbsStep();
    was = drum2Playing;
}
static void rkPatStep(int d) {
    if (!rkEnsure()) return;
    const int base = rkQueued >= 0 ? rkQueued : rkCur;
    const uint8_t p = (uint8_t)((base + d + RK_PATS) % RK_PATS);
    char pb[32];
    if (drum2Playing && p != rkCur) { rkQueued = (int8_t)p; snprintf(pb, sizeof pb, "%d/%d A LA FIN DE LA MESURE", p + 1, RK_PATS); }
    else { rkQueued = -1; rkCur = p; rkCursor = 0; snprintf(pb, sizeof pb, "%d/%d", p + 1, RK_PATS); }
    msgShow("PATTERN", pb);
}
static void rkRecToggle() {
    if (!rkEnsure()) return;
    rkRec = !rkRec;
    if (rkRec && !drum2Playing) { rkStepHeld = 0; rkCursor = (uint8_t)(rkCursor % rkLen()); }
    msgShow("REC", rkRec ? (drum2Playing ? "EN DIRECT" : "PAS A PAS") : "OFF");
}
// F2 held + JY: x2 (the new half a copy, unless it holds notes: they come back) / /2 (the notes past the end kept, hidden).
static void rkLenChange(bool twice) {
    if (!rkEnsure()) return;
    const int len = rkLen();
    if (twice ? len >= RK_STEPS : len <= 16) { bigPopupShow(RK_NAME "  LONGUEUR", twice ? "128 PAS" : "16 PAS", twice ? "LE MAXIMUM" : "LE MINIMUM"); return; }
    bool back = false;
    if (twice) {
        for (int s = len; s < len * 2 && !back; s++) for (int k = 0; k < RK_POLY; k++) back |= rkSeq->st[rkCur][s].note[k] != 0;
        if (!back) memcpy(&rkSeq->st[rkCur][len], &rkSeq->st[rkCur][0], sizeof(RkStep) * len);
    }
    rkSeq->len[rkCur] = (uint8_t)(twice ? len * 2 : len / 2);
    rkCursor = (uint8_t)(rkCursor % rkLen());
    seqLenPopup(RK_NAME, rkLen(), twice, back);
}
// A key in RACK (note: without the octave). Called from the keys' task: memory only.
static void rkRecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel) {
    if (!rkRec || !rkSeq || row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    if (!drum2Playing) {   // step entry: the first key of a press on the cursor, which moves on; keys pressed meanwhile join it (a chord)
        if (!rkStepHeld) {
            rkStepMask = 0;
            RkStep& c = rkSeq->st[rkCur][rkCursor];
            for (int k = 0; k < RK_POLY; k++) if (c.note[k] == note) {   // already there: taken off, the cursor stays
                c.note[k] = c.len[k] = c.vel[k] = 0; c.skip &= (uint8_t)~(1 << k);
                rkStepAt = 255; rkStepHeld++;
                return;
            }
            rkStepAt = rkCursor; rkCursor = (uint8_t)((rkCursor + 1) % rkLen());
        }
        rkStepHeld++;
        if (rkStepAt == 255) return;
        RkStep& st = rkSeq->st[rkCur][rkStepAt];
        uint8_t perm[RK_POLY];
        const int s = seqStepPut(st.note, st.len, st.vel, st.skip, note, vel, perm);   // after the notes already there (glides)
        rkStepMask = (uint8_t)(seqStepRemapMask(rkStepMask, perm) | (1 << s));
        return;
    }
    const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
    const bool next = millis() - rkLastMs > stepMs / 2;
    const uint8_t at = (uint8_t)((rkStep + (next ? 1 : 0)) % rkLen());
    RkStep& st = rkSeq->st[rkCur][at];
    uint8_t perm[RK_POLY];
    const int s = seqStepPut(st.note, st.len, st.vel, st.skip, note, vel, perm);   // the played order kept (glides)
    seqStepRemapKeys(rkRecKey, at, perm);
    if (next) st.skip |= (uint8_t)(1 << s); else st.skip &= (uint8_t)~(1 << s);
    rkRecKey[row][col] = {at, (uint8_t)s, rkStepCount + (next ? 1u : 0u), true};
}
static void rkRecordRelease(uint8_t row, uint8_t col) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    if (rkStepHeld) rkStepHeld--;
    RkRecKey& k = rkRecKey[row][col];
    if (!k.on || !rkSeq) { k.on = false; return; }
    k.on = false;
    uint32_t held = rkStepCount >= k.start ? rkStepCount - k.start : 0;
    const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
    if (millis() - rkLastMs > stepMs / 2) held++;   // released past the half of a step: that step counts
    rkSeq->st[rkCur][k.step].len[k.slot] = (uint8_t)grvClamp((int)held, 1, (int)rkLen());
}
// REC stopped, keys held (2026-12-22, FM1's fm1StepJoy()): JX right = the notes this press wrote one step longer, the cursor after them,
// left = one shorter. Only with keys held: the joystick alone stays RACK's module cursor.
static bool rkStepKeysHeld() { return rkRec && rkSeq && !drum2Playing && rkStepHeld && rkStepAt != 255 && rkStepMask; }
static void rkStepJoy(float jx) {
    const int d = stepJoyRepeat(jx);
    if (!d || !rkStepKeysHeld() || rkStepAt >= rkLen()) return;
    RkStep& st = rkSeq->st[rkCur][rkStepAt];
    const int L = rkLen();
    int len = 1;
    for (int k = 0; k < RK_POLY; k++) if ((rkStepMask >> k) & 1) len = std::max(len, (int)st.len[k]);
    len = grvClamp(len + d, 1, L);
    for (int k = 0; k < RK_POLY; k++) if (((rkStepMask >> k) & 1) && st.note[k]) st.len[k] = (uint8_t)len;
    rkCursor = (uint8_t)((rkStepAt + len) % L);
}
// The header's left part: "RACK P1 05/16 REC".
static void rkHeader(char* o, size_t n) {
    char q[8] = "";
    if (rkQueued >= 0) snprintf(q, sizeof q, ">%d", rkQueued + 1);
    const int pos = drum2Playing ? rkStep + 1 : rkCursor + 1;
    snprintf(o, n, RK_NAME " P%d%s %02d/%d%s", rkCur + 1, q, pos, rkLen(), rkRec ? " REC" : "");
}
// The runner's metrics: 0 pattern, 1 length, 2 notes in the pattern, 3 REC, 4 the cursor, 5 the step playing, 6 notes sounding, 7 queued + 1
uint32_t simtRackSeq(int what) {
    rkEnsure();
    int n = 0;
    switch (what) {
        case 0: return rkCur;
        case 1: return rkLen();
        case 2: if (rkSeq) for (int s = 0; s < RK_STEPS; s++) for (int k = 0; k < RK_POLY; k++) n += rkSeq->st[rkCur][s].note[k] != 0; return (uint32_t)n;
        case 3: return rkRec ? 1u : 0u;
        case 4: return rkCursor;
        case 5: return rkStep;
        case 6: for (int i = 0; i < 16; i++) n += rkOnNote[i] != 0; return (uint32_t)n;
        case 7: return (uint32_t)(rkQueued + 1);
        case 8: if (rkSeq) for (int s = 0; s < RK_STEPS; s++) for (int k = 0; k < RK_POLY; k++) if (rkSeq->st[rkCur][s].note[k]) n = std::max(n, (int)rkSeq->st[rkCur][s].len[k]); return (uint32_t)n;   // (the longest note)
        default: return 0;
    }
}
#undef RK_MODE
#undef RK_NOTE_ON
#undef RK_NOTE_OFF
#undef RK_NAME
#undef RK_FRZ

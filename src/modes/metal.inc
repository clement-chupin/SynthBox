// MODE_METAL: SOPHIE's metallic FM percussion on 16 pads, played like SIREN / DRUMS (2026-12-01, the owner: "fais METAL", from
// Overtone's SOPHIE machine, itself Matt Estela's Sophie for Schwung, MIT). The sound is src/metal_sophie.inc (the port, 6 voices,
// on the DRUMS bus); here: the pads' patches (the original's factory kit), 8 patterns of 16 steps on the shared clock, the pages.
//
// Rows 0-1: the 16 pads (a key plays its pad and picks it; B4 held + a pad of row 0: that pattern); rows 2-3: the picked pad's 16
// steps (row 3 = 1-8, as DRUMS). B2 REC (a pad played while playing is written on the nearest step), B4 the next pattern, FX as the
// other sequencers. P2 (HWV2: B3) = the page: SON (TUNE DECAY NIVEAU MODELE), FM (COULEUR METAL FEEDBACK SWEEP), GRAIN (CRUSH DRIVE
// M.DECAY FB MODE), FILTRE (CUTOFF RESO TYPE QUEUE), RING (TEMPS FEEDBACK MIX TON). The joystick alone: JX the hits' pitch (+-12),
// JY their length (up x4, down /4).
// Steps' own settings (2026-12-02, the owner: "comme pour le mode DRUMS, je veux qu'on puisse individuellement changer les paramètres
// des drums placées"): a step key held + K1 / K2 / K3 = that step's pitch (+-24), length (x1/8..x8) and level (0..100 %), each from
// its own value (several steps held: all of them); a lit step pressed and released untouched goes off; a step with settings of its
// own is marked (its LED white).

// ==================== METAL STATE ====================
#define MT_STEPS 16
#define MT_PATS  8
#define MT_PAGES 5
#define MT_NOLOCK (-128)
struct MtMem {
    uint8_t    on[MT_PATS][METAL_PADS][MT_STEPS];
    MetalPatch pad[METAL_PADS];
    int8_t     lk[MT_PATS][METAL_PADS][MT_STEPS][3];   // a step's own pitch (semitones), length (1/8 octaves), level (%); MT_NOLOCK: the pad's
    uint8_t    len[MT_PATS];                         // 8 (SEQ_DEF_LEN) or 16 (main.cpp's seqLenChange())
};
static MtMem*  mtMem = nullptr;                 // PSRAM, mtEnsure()
static uint8_t mtCur = 0, mtSel = 0, mtPage = 0, mtStepPlayed = 0;
static int8_t  mtQueued = -1;
static bool    mtRec = false;
static uint32_t mtFlashMs[METAL_PADS] = {};
static float   mtP2Acc = 0.0f, mtJoyTune = 0.0f, mtJoyDecay = 1.0f;
static uint32_t mtPressMs[16], mtPressMoves[16];   // each step key's press: stepKeptOnRelease()
static uint16_t mtHeld = 0, mtHeldEdit = 0, mtHeldWasOn = 0;   // the step keys held, those edited, those lit when pressed
static float   mtLkAcc[3] = {};

static const char* const kMtPageName[MT_PAGES] = {"SON", "FM", "GRAIN", "FILTRE", "RING"};
// The pages (2026-12-01, the owner: "pouvoir régler le volume de chaque drums individuellement": NIVEAU on the first page, K3). The
// knob k of a page is the parameter kMtSlot[page * 4 + k] (the ids of mtFmt() / mtPots()).
static const char* const kMtParamName[MT_PAGES][4] = {
    {"TUNE", "DECAY", "NIVEAU", "MODELE"}, {"COULEUR", "METAL", "FEEDBACK", "SWEEP"}, {"CRUSH", "DRIVE", "M.DECAY", "FB MODE"},
    {"CUTOFF", "RESO", "TYPE", "QUEUE"}, {"TEMPS", "FEEDBACK", "MIX", "TON"},
};
static const uint8_t kMtSlot[MT_PAGES * 4] = {0, 1, 10, 2,  3, 4, 5, 6,  8, 9, 7, 11,  12, 13, 14, 15,  16, 17, 18, 19};
static const char* const kMtModelName[METAL_MODELS] = {"FUSE", "STACK", "SPLIT", "SHARD", "PIPE", "BOOM", "KICK"};
static const char* const kMtFiltName[5] = {"LPF", "HPF", "NOTCH", "DJ", "BPF"};
static const char* const kMtPadName[METAL_PADS] = {"KICK", "RIM", "SNARE", "CLAP", "SNARE2", "LOWTOM", "CL.HH", "FL.TOM",
                                                    "PED.HH", "MIDTOM", "OP.HH", "LMTOM", "HMTOM", "CRASH", "HITOM", "RIDE"};

// The original's factory kit (set_factory_kit(), GM order, its patch() defaults); pad 1 = its kick topology (KICK here).
// mtFactoryPatch(): pad i's patch (DRUMS2 takes the first 8).
static void mtFactoryPatch(int i, MetalPatch& p) {
    static const struct { uint8_t m; float tune, color, metal, fb, sweep, decay, crush, drive; } F[METAL_PADS] = {
        {METAL_KICK, -5, 24,  8,  6,  55, 0.28f,  0, 58},   // Kick
        {3,  0, 76, 72, 34,  16, 0.09f, 48, 58},             // Rim
        {3,  0, 52, 76, 18,  28, 0.24f, 30, 52},             // Snare
        {2,  0, 84, 88, 42,  -8, 0.19f, 56, 68},             // Clap
        {1,  0, 63, 82, 28,  24, 0.18f, 38, 58},             // Snare 2
        {0,  0, 24, 44, 16,  58, 0.42f,  8, 48},             // Low Tom
        {3,  0, 94, 98, 58,   0, 0.055f, 52, 62},            // Closed HH
        {0,  0, 31, 48, 20,  54, 0.47f, 10, 50},             // Floor Tom
        {3,  0, 88, 94, 50,   2, 0.10f, 46, 58},             // Pedal HH
        {0,  0, 38, 52, 22,  48, 0.36f, 12, 52},             // Mid Tom
        {3,  0, 91, 96, 62,  -4, 0.48f, 42, 60},             // Open HH
        {0,  0, 45, 56, 25,  44, 0.31f, 14, 54},             // Low-mid Tom
        {0,  0, 51, 60, 28,  40, 0.27f, 16, 56},             // High-mid Tom
        {1,  0, 78, 92, 72, -12, 1.65f, 28, 54},             // Crash
        {0,  0, 58, 64, 30,  36, 0.23f, 18, 58},             // High Tom
        {2,  0, 69, 86, 66,  -6, 1.15f, 22, 52},             // Ride
    };
    memset(&p, 0, sizeof p);
    if (i < 0 || i >= METAL_PADS) return;
    p.model = F[i].m; p.tune = F[i].tune; p.color = F[i].color; p.metal = F[i].metal; p.feedback = F[i].fb;
    p.sweep = F[i].sweep; p.decay = F[i].decay; p.crush = F[i].crush; p.drive = F[i].drive;
    p.level = 100; p.cutoff = 100; p.resonance = 0; p.filter_type = 0;
    p.ring_time = 6; p.ring_feedback = 0; p.ring_mix = 0; p.ring_tone = 70;
}
static void mtFactory() {
    for (int i = 0; i < METAL_PADS; i++) mtFactoryPatch(i, mtMem->pad[i]);
    // pattern 1 empty (as every mode's); 2: a metallic beat; 3: a broken one with rings; 4: toms and the ride
    auto on = [](int pat, int pad, std::initializer_list<int> st) { for (int s : st) mtMem->on[pat][pad][s] = 1; };
    on(1, 0, {0, 4, 8, 12}); on(1, 2, {4, 12}); on(1, 6, {0, 2, 4, 6, 8, 10, 12, 14}); on(1, 10, {14});
    on(2, 0, {0, 6, 10}); on(2, 3, {4, 12}); on(2, 1, {3, 7, 11, 15}); on(2, 8, {2, 6, 10, 14}); on(2, 13, {0});
    on(3, 0, {0, 8}); on(3, 5, {6, 14}); on(3, 9, {3, 11}); on(3, 14, {10}); on(3, 15, {0, 4, 8, 12}); on(3, 2, {4, 12});
}
static void mtSendPad(uint8_t p) { if (mtMem && p < METAL_PADS) audioMetalSetPad(p, mtMem->pad[p]); }
static void mtEnsure() {
    if (mtMem) return;
    mtMem = (MtMem*)audioModeMem(sizeof(MtMem));
    if (!mtMem) return;
    memset(mtMem, 0, sizeof(MtMem));
    memset(mtMem->lk, (uint8_t)MT_NOLOCK, sizeof mtMem->lk);
    memset(mtMem->len, g_seqInitLen, sizeof mtMem->len);
    mtFactory();
    for (uint8_t p = 0; p < METAL_PADS; p++) mtSendPad(p);
}
static void mtHit(uint8_t pad, float vel, float tune = 0.0f, float decayMul = 1.0f) {
    if (!mtMem || pad >= METAL_PADS) return;
    mtFlashMs[pad] = millis();
    audioMetalHit(pad, vel, mtJoyTune + tune, mtJoyDecay * decayMul);
}
static bool mtHasLock(uint8_t pat, uint8_t pad, uint8_t step) {
    const int8_t* l = mtMem->lk[pat][pad][step];
    return l[0] != MT_NOLOCK || l[1] != MT_NOLOCK || l[2] != MT_NOLOCK;
}
static int mtLkVal(int k, const int8_t* l) { return l[k] != MT_NOLOCK ? l[k] : (k == 2 ? 85 : 0); }   // (the pad's: +0, x1, 85 %)
static void mtLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm) {
    const int v = mtLkVal(k, l);
    if (k == 0) { snprintf(o, n, "%+d DEMI", v); *norm = (v + 24) / 48.0f; }
    else if (k == 1) { snprintf(o, n, "x%.2f", exp2f(v / 8.0f)); *norm = (v + 24) / 48.0f; }
    else { snprintf(o, n, "%d%%", v); *norm = v / 100.0f; }
}
static uint8_t mtLen() { return mtMem && mtMem->len[mtCur] == MT_STEPS ? MT_STEPS : SEQ_DEF_LEN; }
static void mtLenChange(bool twice) {   // x2 / /2 (8 <-> 16): the 2nd half a copy, or what a /2 hid
    mtEnsure();
    if (!mtMem) return;
    const uint8_t L = mtLen();
    if (twice == (L == MT_STEPS)) { seqLenLimit("METAL", twice); return; }
    bool back = false;
    if (twice) {
        for (int p = 0; p < METAL_PADS && !back; p++) for (int st = 8; st < 16 && !back; st++) back = mtMem->on[mtCur][p][st] || mtHasLock(mtCur, (uint8_t)p, (uint8_t)st);
        if (!back) for (int p = 0; p < METAL_PADS; p++) for (int st = 0; st < 8; st++) {
            mtMem->on[mtCur][p][8 + st] = mtMem->on[mtCur][p][st];
            memcpy(mtMem->lk[mtCur][p][8 + st], mtMem->lk[mtCur][p][st], 3);
        }
    }
    mtMem->len[mtCur] = twice ? MT_STEPS : SEQ_DEF_LEN;
    seqLenPopup("METAL", mtMem->len[mtCur], twice, back);
}
static int mtFirstHeld() { for (int s = 0; s < MT_STEPS; s++) if (mtHeld >> s & 1) return s; return -1; }

// ==================== METAL SEQUENCER ====================
static void mtStepTick() {   // the shared step block (loop()), at each new drum2Step
    if (!mtMem) return;
    if (drum2Step == 0 && mtQueued >= 0) { mtCur = (uint8_t)mtQueued; mtQueued = -1; }
    const uint8_t st = (uint8_t)(drum2Step % mtLen());
    mtStepPlayed = st;
    for (uint8_t p = 0; p < METAL_PADS; p++) if (mtMem->on[mtCur][p][st]) {
        const int8_t* l = mtMem->lk[mtCur][p][st];
        mtHit(p, mtLkVal(2, l) / 100.0f, (float)mtLkVal(0, l), exp2f(mtLkVal(1, l) / 8.0f));
    }
}
static void mtQueue(uint8_t pat) {
    pat %= MT_PATS;
    if (drum2Playing && pat != mtCur) mtQueued = (int8_t)pat;
    else { mtCur = pat; mtQueued = -1; }
    char b[24];
    if (mtQueued >= 0) snprintf(b, sizeof b, "%d/%d A LA FIN DE LA MESURE", mtQueued + 1, MT_PATS);
    else snprintf(b, sizeof b, "%d/%d", mtCur + 1, MT_PATS);
    msgShow("PATTERN", b);
}
static void mtPatStep(int d) { mtEnsure(); mtQueue((uint8_t)(((mtQueued >= 0 ? mtQueued : mtCur) + d + MT_PATS) % MT_PATS)); }
static uint8_t mtCurPat() { return mtCur; }
static void mtPatClear() {
    if (!mtMem) return;
    memset(mtMem->on[mtCur], 0, sizeof mtMem->on[mtCur]);
    memset(mtMem->lk[mtCur], (uint8_t)MT_NOLOCK, sizeof mtMem->lk[mtCur]);
    mtMem->len[mtCur] = g_seqInitLen;
    msgShow("PATTERN", "EFFACE");
}
static const char* mtPageLabel() { return kMtPageName[mtPage % MT_PAGES]; }
static void mtPageNext() { mtPage = (uint8_t)((mtPage + 1) % MT_PAGES); potPopupShow("PAGE", kMtPageName[mtPage]); }

// ==================== METAL HOOKS ====================
static CtrlLabels mtLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "MOTIF"};
    if (mtHeld) return {"PAGE", "PITCH", "DUREE", "NIVEAU", "-", "PLAY", "FX", "REC", "MOTIF"};   // (a step held: its own)
    const char* const* n = kMtParamName[mtPage % MT_PAGES];
    return {"PAGE", n[0], n[1], n[2], n[3], "PLAY", "FX", "REC", "MOTIF"};
}
static void mtEnter(uint8_t prev) { (void)prev; mtEnsure(); }
static void mtExit(uint8_t next) { (void)next; mtRec = false; mtJoyTune = 0.0f; mtJoyDecay = 1.0f; mtHeld = mtHeldEdit = mtHeldWasOn = 0; }
static void mtButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the pattern
    if (!pressed) return;
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { mtRec = !mtRec; msgShow("REC", mtRec ? "ARME" : "OFF"); }
    if (btn == 3) mtPatStep(1);
}
static void mtKey(uint8_t row, uint8_t col, bool pressed) {
    mtEnsure();
    if (!mtMem || row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const uint8_t c7 = (uint8_t)(KBD_COLS - 1 - col);
    if (row >= 2) {                                // a step: lit at its press; released untouched and lit before: off
        const uint8_t step = (uint8_t)((row == 3 ? 0 : 8) + c7);
        if (step >= mtLen()) return;                 // (8 steps: past the pattern)
        const uint16_t b = (uint16_t)(1u << step);
        uint8_t& on = mtMem->on[mtCur][mtSel][step];
        if (pressed) {
            mtHeld |= b; mtHeldEdit &= (uint16_t)~b;
            if (on) mtHeldWasOn |= b; else mtHeldWasOn &= (uint16_t)~b;
            on = 1;
            mtPressMs[step] = millis(); mtPressMoves[step] = g_kMoves;
        } else {
            if ((mtHeldWasOn & b) && !(mtHeldEdit & b) && !stepKeptOnRelease(mtPressMs[step], mtPressMoves[step])) {
                on = 0;   // its own settings go with it: put back, it plays the pad's (2026-12-07, the owner: "si je retire et remet une
                          // drum qui a été modifiée localement, je veux que cette drum redevienne une drum globale")
                memset(mtMem->lk[mtCur][mtSel][step], (uint8_t)MT_NOLOCK, sizeof mtMem->lk[mtCur][mtSel][step]);
            }
            mtHeld &= (uint16_t)~b; mtHeldEdit &= (uint16_t)~b; mtHeldWasOn &= (uint16_t)~b;
        }
        return;
    }
    if (!pressed) return;
    if (row <= 1) {
        const uint8_t pad = (uint8_t)(row * 8 + c7);
        if (g_physHeld[3]) { g_physJoyUsed[3] = true; if (row == 0) mtQueue(c7); return; }   // B4 held + a pad of row 0: that pattern
        mtSel = pad;
        mtHit(pad, 0.9f);
        if (mtRec && drum2Playing) {               // REC: on the nearest step
            const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
            const bool next = millis() - drum2LastStepMs > stepMs / 2;
            mtMem->on[mtCur][pad][(drum2Step + (next ? 1 : 0)) % mtLen()] = 1;
        }
        return;
    }
}
// A patch's parameter (kMtSlot[]'s ids), as shown, and its place in its range (the pot popup's gauge). Shared with DRUMS2's METAL
// pads (src/modes/drums2.inc).
static void mtFmtP(const MetalPatch& p, int slot, char* o, size_t n, float* norm) {
    switch (slot) {
        case 0:  snprintf(o, n, "%+d DEMI", (int)lroundf(p.tune)); *norm = (p.tune + 24) / 48.0f; break;
        case 1:  snprintf(o, n, p.decay < 1.0f ? "%.0fMS" : "%.2fS", p.decay < 1.0f ? p.decay * 1000 : p.decay); *norm = logf(p.decay / 0.03f) / logf(4.0f / 0.03f); break;
        case 2:  snprintf(o, n, "%s", kMtModelName[p.model % METAL_MODELS]); *norm = p.model / (float)(METAL_MODELS - 1); potEnum(METAL_MODELS); break;
        case 3:  snprintf(o, n, "%d%%", (int)lroundf(p.color)); *norm = p.color / 100; break;
        case 4:  snprintf(o, n, "%d%%", (int)lroundf(p.metal)); *norm = p.metal / 100; break;
        case 5:  snprintf(o, n, "%d%%", (int)lroundf(p.feedback)); *norm = p.feedback / 100; break;
        case 6:  snprintf(o, n, "%+d%%", (int)lroundf(p.sweep)); *norm = (p.sweep + 100) / 200; break;
        case 7:  if (p.metal_decay <= 0) snprintf(o, n, "AUTO"); else snprintf(o, n, "%dMS", (int)p.metal_decay); *norm = p.metal_decay / 2000; break;
        case 8:  snprintf(o, n, "%d%%", (int)lroundf(p.crush)); *norm = p.crush / 100; break;
        case 9:  snprintf(o, n, "%d%%", (int)lroundf(p.drive)); *norm = p.drive / 100; break;
        case 10: snprintf(o, n, "%d%%", (int)lroundf(p.level)); *norm = p.level / 100; break;
        case 11: snprintf(o, n, "%s", p.feedback_mode ? "SMOOTH" : "RAW"); *norm = (float)p.feedback_mode; potEnum(2); break;
        case 12: snprintf(o, n, "%d%%", (int)lroundf(p.cutoff)); *norm = p.cutoff / 100; break;
        case 13: snprintf(o, n, "%d%%", (int)lroundf(p.resonance)); *norm = p.resonance / 100; break;
        case 14: snprintf(o, n, "%s", kMtFiltName[p.filter_type % 5]); *norm = p.filter_type / 4.0f; potEnum(5); break;
        case 15: snprintf(o, n, "%s", p.tail_mode ? "LIVE" : "HIT"); *norm = (float)p.tail_mode; potEnum(2); break;
        case 16: snprintf(o, n, "%.1fMS", p.ring_time); *norm = (p.ring_time - 0.5f) / 29.5f; break;
        case 17: snprintf(o, n, "%d%%", (int)lroundf(p.ring_feedback)); *norm = p.ring_feedback / 95; break;
        case 18: snprintf(o, n, "%d%%", (int)lroundf(p.ring_mix)); *norm = p.ring_mix / 100; break;
        default: snprintf(o, n, "%d%%", (int)lroundf(p.ring_tone)); *norm = p.ring_tone / 100; break;
    }
}
// A patch's parameter moved by a knob's turn d (acc: the enumerations' leftover steps).
static void mtEditP(MetalPatch& p, int slot, float d, float& acc) {
    auto stepped = [&](float per) { acc += d * per; const int m = (int)acc; acc -= (float)m; return m; };
    switch (slot) {
        case 0:  p.tune = grvClamp(p.tune + (float)stepped(48.0f), -24.0f, 24.0f); break;
        case 1:  p.decay = constrain(p.decay * exp2f(d * 7.0f), 0.03f, 4.0f); break;
        case 2:  p.model = grvClamp(p.model + stepped(12.0f), 0, METAL_MODELS - 1); break;
        case 3:  p.color = constrain(p.color + d * 100, 0.0f, 100.0f); break;
        case 4:  p.metal = constrain(p.metal + d * 100, 0.0f, 100.0f); break;
        case 5:  p.feedback = constrain(p.feedback + d * 100, 0.0f, 100.0f); break;
        case 6:  p.sweep = constrain(p.sweep + d * 200, -100.0f, 100.0f); break;
        case 7:  p.metal_decay = constrain(p.metal_decay + d * 2000, 0.0f, 2000.0f); break;
        case 8:  p.crush = constrain(p.crush + d * 100, 0.0f, 100.0f); break;
        case 9:  p.drive = constrain(p.drive + d * 100, 0.0f, 100.0f); break;
        case 10: p.level = constrain(p.level + d * 100, 0.0f, 100.0f); break;
        case 11: p.feedback_mode = grvClamp(p.feedback_mode + stepped(4.0f), 0, 1); break;
        case 12: p.cutoff = constrain(p.cutoff + d * 100, 0.0f, 100.0f); break;
        case 13: p.resonance = constrain(p.resonance + d * 100, 0.0f, 100.0f); break;
        case 14: p.filter_type = grvClamp(p.filter_type + stepped(10.0f), 0, 4); break;
        case 15: p.tail_mode = grvClamp(p.tail_mode + stepped(4.0f), 0, 1); break;
        case 16: p.ring_time = constrain(p.ring_time + d * 29.5f, 0.5f, 30.0f); break;
        case 17: p.ring_feedback = constrain(p.ring_feedback + d * 95, 0.0f, 95.0f); break;
        case 18: p.ring_mix = constrain(p.ring_mix + d * 100, 0.0f, 100.0f); break;
        default: p.ring_tone = constrain(p.ring_tone + d * 100, 0.0f, 100.0f); break;
    }
}
// The page's value k of the picked pad
static void mtFmt(int k, char* o, size_t n, float* norm) { mtFmtP(mtMem->pad[mtSel], kMtSlot[(mtPage * 4 + k) % (MT_PAGES * 4)], o, n, norm); }
static bool mtPotLive(int i, char* out, size_t n, float* norm) {
    if (!mtMem || i < 0 || i > 3) return false;
    if (mtHeld) {                                  // a step held: its own (the first one's)
        if (i == 3) { snprintf(out, n, "-"); *norm = 0.0f; return true; }
        mtLkFmt(i, mtMem->lk[mtCur][mtSel][mtFirstHeld()], out, n, norm);
        return true;
    }
    mtFmt(i, out, n, norm);
    return true;
}
static void mtPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    mtEnsure();
    if (!mtMem) return;
    mtP2Acc += pots[1].rawDelta * 8.0f;          // P2: the page, 1/8 of a turn each
    if (fabsf(mtP2Acc) >= 1.0f) {
        const int m = (int)mtP2Acc; mtP2Acc -= (float)m;
        mtPage = (uint8_t)(((int)mtPage + m) % MT_PAGES + MT_PAGES) % MT_PAGES;
        potPopupShow("PAGE", kMtPageName[mtPage]);
    }
    if (mtHeld) {                                  // a step held + K1-K3: its own pitch / length / level, each step from its own value
        static const char* const kN[3] = {"PAS PITCH", "PAS DUREE", "PAS NIVEAU"};
        for (int k = 0; k < 3; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            mtLkAcc[k] += d * (k == 2 ? 100.0f : 48.0f);
            const int m = (int)mtLkAcc[k]; mtLkAcc[k] -= (float)m;
            if (!m) continue;
            for (int st = 0; st < MT_STEPS; st++) if (mtHeld >> st & 1) {
                int8_t* l = mtMem->lk[mtCur][mtSel][st];
                l[k] = (int8_t)(k == 2 ? constrain(mtLkVal(2, l) + m, 0, 100) : constrain(mtLkVal(k, l) + m, -24, 24));
            }
            mtHeldEdit |= mtHeld;
            char vb[16]; float nm; mtLkFmt(k, mtMem->lk[mtCur][mtSel][mtFirstHeld()], vb, sizeof vb, &nm);
            potPopupShow(kN[k], vb);
        }
        return;
    }
    MetalPatch& p = mtMem->pad[mtSel];
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_METAL * 4096 + mtPage * 64 + mtSel);   // the steps of the enumerations
        mtEditP(p, kMtSlot[(mtPage * 4 + k) % (MT_PAGES * 4)], d, acc);
        mtSendPad(mtSel);
        char vb[16]; float nm; mtFmt(k, vb, sizeof vb, &nm);
        potPopupShow(kMtParamName[mtPage][k], vb);
    }
}
static void mtJoySet(float jx, float jy) {   // the joystick alone: JX the hits' pitch (+-12), JY their length (up longer)
    auto dz = [](float v) { return fabsf(v) < 0.08f ? 0.0f : (v > 0 ? v - 0.08f : v + 0.08f) / 0.92f; };
    mtJoyTune = dz(jx) * 12.0f;
    mtJoyDecay = exp2f(-dz(jy) * 2.0f);          // (JY positive: down, shorter)
}
static void mtTick() {
    // the joystick alone: JX the hits' pitch (+-12), JY their length (up longer); B4 held: the patterns (JX), clear (JY down)
    static bool hx = false, hy = false;
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = constrain(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (fm1ClearAsk) {
        if (!fm1ClearByEnc) { if (jx < -0.6f) fm1ClearSel = 0; else if (jx > 0.6f) fm1ClearSel = 1; }
        return;
    }
    if (seqLenJoy()) { mtJoyTune = 0.0f; mtJoyDecay = 1.0f; return; }   // F2 held + JY: x2 / /2
    if (joyUnderHold(3)) {
        if (fabsf(jx) > 0.6f) { if (!hx) mtPatStep(jx > 0 ? 1 : -1); hx = true; } else hx = false;
        if (jy > 0.6f) { if (!hy) fm1ClearAskOpen(8); hy = true; } else hy = false;
        return;
    }
    hx = hy = false;
    // (an automation of the joystick, PLAY held: src/auto_rec.inc: plays while the stick rests at its centre)
    mtJoySet(g_autoJoyOn[0] && fabsf(jx) < 0.08f ? g_autoJoyVal[0] : jx, g_autoJoyOn[1] && fabsf(jy) < 0.08f ? g_autoJoyVal[1] : jy);
}
static void mtDraw(char* buf, size_t bufN) {
    mtEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (mtQueued >= 0) snprintf(buf, bufN, "METAL %s %d  P%d>P%d", drum2Playing ? "[>]" : "[ ]", bpm, mtCur + 1, mtQueued + 1);
    else               snprintf(buf, bufN, "METAL %s %d  P%d", drum2Playing ? "[>]" : "[ ]", bpm, mtCur + 1);
    oled.drawStr(0, 7, buf);
    oled.drawHLine(0, 9, 128);
    drawBtnRow(MODE_METAL, 17);
    if (!mtMem) return;
    const int nHalf = mtLen() > 8 ? 2 : 1;
    for (int half = 0; half < nHalf; half++) {    // the picked pad's steps, rows of 8 (one row: 8 steps)
        const int cy = 18 + half * 15;
        for (int sc = 0; sc < 8; sc++) {
            const uint8_t step = (uint8_t)(half * 8 + sc);
            const int cx = sc * 16;
            const bool on = mtMem->on[mtCur][mtSel][step];
            const bool cur = drum2Playing && step == mtStepPlayed;
            if (cur) { oled.drawBox(cx, cy, 15, 14); if (!on) { oled.setDrawColor(0); oled.drawBox(cx + 2, cy + 3, 11, 8); oled.setDrawColor(1); } }
            else if (on) oled.drawBox(cx + 1, cy + 1, 13, 10);
            else oled.drawFrame(cx, cy, 15, 12);
            if (on && mtHasLock(mtCur, mtSel, step)) {   // its own settings: a hollow mark
                oled.setDrawColor(cur ? 1 : 0); oled.drawBox(cx + 4, cy + 3, 7, 5); oled.setDrawColor(cur ? 0 : 1); oled.drawBox(cx + 6, cy + 4, 3, 3); oled.setDrawColor(1);
            }
            if (mtHeld >> step & 1) oled.drawFrame(cx - 1, cy - 1, 17, 15);
        }
    }
    oled.drawHLine(0, 47, 128);
    oled.setFont(u8g2_font_4x6_tf);
    const unsigned long now = millis();
    for (uint8_t p = 0; p < METAL_PADS; p++) {   // the 16 pads, two rows as the keys
        const int cx = (p % 8) * 16, cy = 49 + (p / 8) * 9;
        if (p == mtSel) { oled.drawBox(cx, cy, 15, 8); oled.setDrawColor(0); }
        else oled.drawFrame(cx, cy, 15, 8);
        char nm[4] = {kMtPadName[p][0], kMtPadName[p][1], kMtPadName[p][2], 0};
        oled.drawStr(cx + 2, cy + 6, nm);
        if (now - mtFlashMs[p] < 120) oled.drawHLine(cx + 2, cy + 6, 11);
        oled.setDrawColor(1);
    }
    const MetalPatch& P = mtMem->pad[mtSel];
    oled.setFont(u8g2_font_6x10_tf);
    snprintf(buf, bufN, "%d %s %s", mtSel + 1, kMtPadName[mtSel], kMtModelName[P.model % METAL_MODELS]);
    oled.drawStr(0, 76, buf);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawRBox(94, 68, 34, 10, 2);
    oled.setDrawColor(0); oled.drawStr(97, 76, kMtPageName[mtPage]); oled.setDrawColor(1);
    for (int k = 0; k < 4; k++) {
        char v[12]; float nm;
        if (mtHeld) {                              // a step held: its own settings
            static const char* const kN[4] = {"PAS PITCH", "PAS DUREE", "PAS NIV.", "-"};
            if (k < 3) mtLkFmt(k, mtMem->lk[mtCur][mtSel][mtFirstHeld()], v, sizeof v, &nm); else v[0] = 0;
            snprintf(buf, bufN, GRV_POT_FMT " %-9s %s", GRV_POT_NUM(k), kN[k], v);
        } else {
            mtFmt(k, v, sizeof v, &nm);
            snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), kMtParamName[mtPage][k], v);
        }
        oled.drawStr(0, 86 + k * 8, buf);
    }
    oled.setFont(u8g2_font_4x6_tf);
    if (mtRec) { oled.drawRBox(0, 112, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(3, 118, "REC"); oled.setDrawColor(1); }
    oled.drawStr(26, 118, "JOY<> HAUTEUR  ^v DUREE");
    colRect(0, 18, 128, 30, GC_SAND);   // (to the line under the steps, y 47)
    if (drum2Playing && mtStepPlayed < 16) colRect((mtStepPlayed & 7) * 16, 18 + (mtStepPlayed >> 3) * 15, 15, 14, GC_WHITE);
    static const uint8_t kCol[8] = {GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME, GC_CYAN, GC_BLUE, GC_VIOLET, GC_PINK};
    for (int c = 0; c < 8; c++) colRect(c * 16, 48, 16, 18, kCol[c]);
    colRect(88, 64, 40, 16, GC_SAND);
    for (int k = 0; k < 4; k++) colRect(0, 80 + k * 8, 128, 8, GC_POT(k));
    if (mtRec) colRect(0, 112, 24, 8, GC_RED);
    colRect(24, 112, 104, 16, GC_GREY);
}
static bool mtPadUsed(uint8_t pad) {   // the pad has a step on in the current pattern
    for (int s = 0; s < mtLen(); s++) if (mtMem->on[mtCur][pad][s]) return true;
    return false;
}
static void mtLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= NUM_LEDS + 4) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        const uint8_t col7 = (uint8_t)(KBD_COLS - 1 - c), pad = (uint8_t)(r == 1 ? 8 + col7 : col7), hue = (uint8_t)(pad * 16);
        if (!mtMem) { leds[li] = CHSV(0, 0, 0); continue; }
        if (r >= 2) {
            const uint8_t step = (uint8_t)((r == 3 ? 0 : 8) + col7), ph = (uint8_t)(mtSel * 16);
            if (step >= mtLen()) { leds[li] = CHSV(0, 0, 0); continue; }   // (8 steps: the first board's 2nd row is off)
            const bool on = mtMem->on[mtCur][mtSel][step], cur = drum2Playing && step == mtStepPlayed;
            if (keyState[r][c])  leds[li] = CHSV(ph, 200, 255);
            else if (cur && on)  leds[li] = CHSV(0, 0, 255);
            else if (on && mtHasLock(mtCur, mtSel, step)) leds[li] = CHSV(0, 0, 150);   // (its own settings: white, as DRUMS)
            else if (cur)        leds[li] = CHSV(ph, 255, 80);
            else if (on)         leds[li] = CHSV(ph, 240, 140);
            else                 leds[li] = CHSV(ph, 220, 10);
        } else {
            if (keyState[r][c] || now - mtFlashMs[pad] < 80) leds[li] = CHSV(hue, 180, 255);
            else if (pad == mtSel) leds[li] = CHSV(hue, 200, 120);
            else if (mtPadUsed(pad)) leds[li] = CHSV(hue, 220, 40);
            else                   leds[li] = CHSV(0, 0, 0);   // (2026-12-04, the owner: a drum the pattern does not use is off)
        }
    }
}
// The runner's metrics (simtMetal()): 0 voices sounding, 1 the pattern (1-based), 2 the picked pad's steps on, 3 the page,
// 4 the picked pad (1-based), 5 REC, 6 the picked pad's model, 7 its steps lit with settings of their own, 8 step 1's pitch + 100,
// 9 step 1's level.
uint32_t simtMetal(int k) {
    switch (k) {
        case 0: return (uint32_t)audioMetalSounding();
        case 1: return mtCur + 1u;
        case 2: { uint32_t n = 0; if (mtMem) for (int s = 0; s < MT_STEPS; s++) n += mtMem->on[mtCur][mtSel][s]; return n; }
        case 3: return mtPage;
        case 4: return mtSel + 1u;
        case 5: return mtRec ? 1u : 0u;
        case 6: return mtMem ? (uint32_t)mtMem->pad[mtSel].model : 0u;
        case 7: { uint32_t n = 0; if (mtMem) for (int s = 0; s < MT_STEPS; s++) n += mtMem->on[mtCur][mtSel][s] && mtHasLock(mtCur, mtSel, (uint8_t)s); return n; }
        case 8: return mtMem ? (uint32_t)(mtLkVal(0, mtMem->lk[mtCur][mtSel][0]) + 100) : 0u;   // step 1's pitch + 100
        case 9: return mtMem ? (uint32_t)mtLkVal(2, mtMem->lk[mtCur][mtSel][0]) : 0u;          // step 1's level
    }
    return 0;
}

// MODE_DRUMS2: DRUMS and METAL in one drum machine (2026-12-08, the owner: "un mode DRUMS2, qui viendra fusionner les 2 modes DRUMS et
// METAL [...] Fusionne le plus naturellement possible les différents éléments des 2 modes").
//
// 16 drums: 0-7 METAL's first eight (KICK RIM SNARE CLAP SNARE2 LOWTOM CL.HH FL.TOM, SOPHIE's FM percussion: their own patches on the METAL
// engine's pads 16..23, so METAL's kit stays its own), 8-15 DRUMS's eight (KK1 SN1 CHH OHH ZAP SWP BLP RIS, playDrum(): their pitch, decay,
// level). Two banks of 8 on the pad keys: F4 switches METAL <-> DRUMS (the same place in the other bank picked).
// The keys (FOLD): the top two rows = 8 steps of the picked drum's pattern, B1 the next 8 (a pattern of 8 / 16 / 32 / 64 steps: F2 held + JY
// up x2, down /2, as every sequencer); the bottom two = the bank's 8 drums (a key plays its drum with its armed alteration and picks it),
// B2 = their 2nd function, DRUMS's alterations: a drum's key there cycles the alteration it arms (NRM 50% RND DBL, placed on its new steps,
// played at once); a step held + one of them cycles that step's own; F4 held + one: that drum muted.
// B3 = the sound's page (METAL's five, SON FM GRAIN FILTRE RING; a DRUMS drum has one, SON: PITCH DECAY NIVEAU), K1-K4 its values; a step
// held + K1-K3 = its own pitch / length / level (several steps held: all). Encoder B = the patterns (8, at the bar's end while playing),
// pushed: clear; F2 REC (a drum played while playing is written on the nearest step); the joystick alone: JX every hit's pitch, JY its
// length (METAL's); F4 held + JX the patterns, JY down clear.
// The screen: the picked drum's whole pattern in rows of 8 (DRUMS's grid: 1 / 2 / 4 / 8 rows), a triangle on the row the keys show.

#define DX_PADS   16
#define DX_MT     8          // the METAL drums: 0..7 (the engine's pads DX_MT_ENG + i)
#define DX_MT_ENG METAL_PADS
#define DX_STEPS  64
#define DX_PATS   8
#define DX_NOLOCK (-128)
#define DX_ON     1          // st[]: bit 0 on, bits 1-2 the alteration
struct DxMem {
    uint8_t    st[DX_PATS][DX_PADS][DX_STEPS];
    int8_t     lk[DX_PATS][DX_PADS][DX_STEPS][3];   // a step's own pitch (semitones), length (1/8 octaves), level (%); DX_NOLOCK: the drum's
    uint8_t    len[DX_PATS];                        // 8, 16, 32, 64
    MetalPatch mp[DX_MT];                           // the METAL drums' patches
    int8_t     dPitch[DX_PADS - DX_MT];             // the DRUMS drums: semitones -24..24
    int8_t     dDecay[DX_PADS - DX_MT];             //   their decay x 2^(v/32), -64..63
    uint8_t    dLevel[DX_PADS - DX_MT];             //   0..100 %
    uint8_t    arm[DX_PADS];                        // the alteration each drum's key arms (0 NRM 1 50% 2 RND 3 DBL)
    uint8_t    mute[DX_PADS];
};
static DxMem*  dxMem = nullptr;                     // PSRAM (~33 KB), dxEnsure()
static uint8_t dxCur = 0, dxSel = 0, dxPage = 0, dxSnd = 0, dxPlayed = 0;
static int8_t  dxQueued = -1;
static bool    dxRec = false, dxRun = false;
static uint32_t dxBars = 0, dxOrg = 0, dxHits = 0;
static uint32_t dxFlashMs[DX_PADS] = {};
static uint32_t dxDblAt[DX_PADS] = {};               // DBL: the 2nd hit's time (0: none)
static float   dxDblVel[DX_PADS], dxDblSemi[DX_PADS], dxDblDec[DX_PADS];
static float   dxJoyTune = 0.0f, dxJoyDecay = 1.0f, dxLkAcc[3] = {};
static uint64_t dxHeld = 0, dxHeldEdit = 0, dxHeldWasOn = 0;   // the step keys held, those edited, those lit when pressed
static uint32_t dxPressMs[DX_STEPS], dxPressMoves[DX_STEPS];
static const char* const kDxPadName[DX_PADS] = {"KICK", "RIM", "SNARE", "CLAP", "SNARE2", "LOWTOM", "CL.HH", "FL.TOM",
                                               "KK1", "SN1", "CHH", "OHH", "ZAP", "SWP", "BLP", "RIS"};
static const char* const kDxAltName[4] = {"NRM", "50%", "RND", "DBL"};
static const char* const kDxDrPar[4] = {"PITCH", "DECAY", "NIVEAU", "-"};

static inline bool dxIsMetal(uint8_t pad) { return pad < DX_MT; }
static inline bool dxOn(uint8_t pat, uint8_t pad, uint8_t s) { return dxMem->st[pat][pad][s] & DX_ON; }
static inline uint8_t dxAlt(uint8_t pat, uint8_t pad, uint8_t s) { return (uint8_t)((dxMem->st[pat][pad][s] >> 1) & 3); }
static inline void dxSetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a) { uint8_t& v = dxMem->st[pat][pad][s]; v = (uint8_t)((v & DX_ON) | ((a & 3) << 1)); }
static uint8_t dxLen() { return dxMem ? dxMem->len[dxCur] : SEQ_DEF_LEN; }
static uint8_t dxPages() { return (uint8_t)((dxLen() + 7) / 8); }
static void dxSendPad(uint8_t i) { if (dxMem && i < DX_MT) audioMetalSetPad((uint8_t)(DX_MT_ENG + i), dxMem->mp[i]); }

static void dxEnsure() {
    if (dxMem) return;
    dxMem = (DxMem*)audioModeMem(sizeof(DxMem));
    if (!dxMem) return;
    memset(dxMem, 0, sizeof(DxMem));
    memset(dxMem->lk, (uint8_t)DX_NOLOCK, sizeof dxMem->lk);
    memset(dxMem->len, g_seqInitLen, sizeof dxMem->len);
    for (int i = 0; i < DX_MT; i++) mtFactoryPatch(i, dxMem->mp[i]);
    for (int i = 0; i < DX_PADS - DX_MT; i++) dxMem->dLevel[i] = 80;
    // pattern 1 empty (as every mode's); 2: METAL's kick and clap, DRUMS's snare and hats; 3: DRUMS's kick, METAL's snare and hats,
    // with alterations; 4: toms against the FX drums
    auto on = [](int pat, int pad, std::initializer_list<int> st, uint8_t alt = 0) {
        for (int s : st) { dxMem->st[pat][pad][s] = (uint8_t)(DX_ON | (alt << 1)); }
    };
    on(1, 0, {0, 8}); on(1, 9, {4, 12}); on(1, 10, {2, 6, 10, 14}); on(1, 3, {12}, 1);
    on(2, 8, {0, 6, 10}); on(2, 2, {4, 12}); on(2, 6, {0, 2, 4, 6, 8, 10, 12, 14}); on(2, 6, {7}, 2); on(2, 11, {14}, 3);
    on(3, 0, {0, 8}); on(3, 5, {3, 11}); on(3, 7, {6, 14}); on(3, 12, {7}); on(3, 13, {0}); on(3, 14, {10, 15}, 2);
    for (uint8_t i = 0; i < DX_MT; i++) dxSendPad(i);
}

// ==================== DRUMS2: the hits ====================
static bool dxHasLock(uint8_t pat, uint8_t pad, uint8_t step) {
    const int8_t* l = dxMem->lk[pat][pad][step];
    return l[0] != DX_NOLOCK || l[1] != DX_NOLOCK || l[2] != DX_NOLOCK;
}
static int dxLkVal(int k, const int8_t* l) { return l[k] != DX_NOLOCK ? l[k] : (k == 2 ? 85 : 0); }   // (the drum's: +0, x1, 85 %)
// One hit: vel 0..1 (85 % = a step's own level unset), semi / decMul from the step (and the alterations), the joystick's on top.
static void dxHit(uint8_t pad, float vel, float semi = 0.0f, float decMul = 1.0f) {
    if (!dxMem || pad >= DX_PADS || vel <= 0.001f) return;
    dxFlashMs[pad] = millis(); dxHits++;
    if (dxIsMetal(pad)) { audioMetalHit((uint8_t)(DX_MT_ENG + pad), vel, dxJoyTune + semi, dxJoyDecay * decMul); return; }
    const uint8_t d = (uint8_t)(pad - DX_MT);
    const uint8_t note = (uint8_t)constrain((int)lroundf(kDrum2DefaultPitch[d] + dxMem->dPitch[d] + semi + dxJoyTune), 0, 127);
    const float dms = kDrum2DefaultDecay[d] * powf(2.0f, dxMem->dDecay[d] / 32.0f) * decMul * dxJoyDecay;
    playDrum(d, constrain(dxMem->dLevel[d] / 100.0f * 1.25f * vel / 0.85f, 0.0f, 2.0f), note, dms);
}
// With its alteration (DRUMS's): 50% one time in two, RND a pitch +-12 at random, DBL a 2nd hit half a step later.
static void dxHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float decMul) {
    const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
    switch (alt) {
        case 1: if (random(2)) dxHit(pad, vel, semi, decMul); break;
        case 2: dxHit(pad, vel, semi + (float)((int)random(25) - 12), decMul); break;
        case 3:
            dxHit(pad, vel, semi, decMul);
            dxDblVel[pad] = vel * 0.8f; dxDblSemi[pad] = semi; dxDblDec[pad] = decMul;
            dxDblAt[pad] = millis() + stepMs / 2; if (!dxDblAt[pad]) dxDblAt[pad] = 1;
            break;
        default: dxHit(pad, vel, semi, decMul); break;
    }
}
static void dxHitStep(uint8_t pad, uint8_t step) {
    const int8_t* l = dxMem->lk[dxCur][pad][step];
    dxHitAlt(pad, dxAlt(dxCur, pad, step), dxLkVal(2, l) / 100.0f, (float)dxLkVal(0, l), exp2f(dxLkVal(1, l) / 8.0f));
}

// ==================== DRUMS2: the sequencer ====================
static void dxStepTick() {   // the shared step block (loop()), at each new drum2Step
    if (!dxMem) return;
    if (drum2Step == 0) {
        if (dxRun) dxBars++;
        if (dxQueued >= 0) { dxCur = (uint8_t)dxQueued; dxQueued = -1; dxOrg = dxBars; if (dxPage >= dxPages()) dxPage = 0; }
    }
    dxRun = true;
    const uint8_t st = (uint8_t)(((dxBars - dxOrg) * 16u + drum2Step) % dxLen());
    dxPlayed = st;
    for (uint8_t p = 0; p < DX_PADS; p++) if (dxOn(dxCur, p, st) && !dxMem->mute[p]) dxHitStep(p, st);
}
static void dxLoopTick() {   // loop(), every mode: DBL's 2nd hits; the bars from the transport's start
    if (!dxMem) return;
    if (!drum2Playing) { dxRun = false; dxBars = dxOrg = 0; }
    const uint32_t now = millis();
    for (uint8_t p = 0; p < DX_PADS; p++)
        if (dxDblAt[p] && (int32_t)(now - dxDblAt[p]) >= 0) { dxDblAt[p] = 0; dxHit(p, dxDblVel[p], dxDblSemi[p], dxDblDec[p]); }
}
static void dxQueue(uint8_t pat) {
    pat %= DX_PATS;
    char v[6]; snprintf(v, sizeof v, "P%d", pat + 1);
    if (!drum2Playing || pat == dxCur) { dxCur = pat; dxQueued = -1; dxOrg = dxBars; if (dxPage >= dxPages()) dxPage = 0; bigPopupShow("DRUMS2  MOTIF", v, ""); }
    else { dxQueued = (int8_t)pat; bigPopupShow("DRUMS2  MOTIF", v, "A LA FIN DE LA MESURE"); }
}
static void dxPatStep(int d) { dxEnsure(); if (dxMem) dxQueue((uint8_t)(((dxQueued >= 0 ? dxQueued : dxCur) + d + DX_PATS) % DX_PATS)); }
static uint8_t dxCurPat() { return dxCur; }
static void dxPatClear() {
    if (!dxMem) return;
    memset(dxMem->st[dxCur], 0, sizeof dxMem->st[dxCur]);
    memset(dxMem->lk[dxCur], (uint8_t)DX_NOLOCK, sizeof dxMem->lk[dxCur]);
    dxMem->len[dxCur] = g_seqInitLen;
    dxPage = 0;
    msgShow("PATTERN", "EFFACE");
}
// x2: every drum twice as long, the new half a copy of the first (unless it still holds what a /2 hid: it comes back); /2: the rest kept,
// silent. 8 .. 64 (DRUMS's).
static void dxLenChange(bool twice) {
    dxEnsure();
    if (!dxMem) return;
    const uint8_t L = dxLen();
    if (twice && L * 2 > DX_STEPS) { bigPopupShow("DRUMS2  LONGUEUR", "64 PAS", "LE MAXIMUM"); return; }
    if (!twice && L <= SEQ_DEF_LEN) { bigPopupShow("DRUMS2  LONGUEUR", "8 PAS", "LE MINIMUM"); return; }
    bool back = false;
    if (twice) {
        for (int p = 0; p < DX_PADS && !back; p++) for (int s = L; s < 2 * L && !back; s++) back = dxMem->st[dxCur][p][s] || dxHasLock(dxCur, (uint8_t)p, (uint8_t)s);
        if (!back) for (int p = 0; p < DX_PADS; p++) for (int s = 0; s < L; s++) {
            dxMem->st[dxCur][p][L + s] = dxMem->st[dxCur][p][s];
            memcpy(dxMem->lk[dxCur][p][L + s], dxMem->lk[dxCur][p][s], 3);
        }
    }
    dxMem->len[dxCur] = (uint8_t)(twice ? L * 2 : L / 2);
    if (dxPage >= dxPages()) dxPage = 0;
    seqLenPopup("DRUMS2", dxMem->len[dxCur], twice, back);
}
// B1: the next 8 steps on the keys
static void dxPageNext() {
    dxPage = (uint8_t)((dxPage + 1) % dxPages());
    char v[12], sub[16]; snprintf(v, sizeof v, "%d / %d", dxPage + 1, dxPages()); snprintf(sub, sizeof sub, "PAS %d-%d", dxPage * 8 + 1, dxPage * 8 + 8);
    bigPopupShow("DRUMS2  PAGE", v, sub);
}
// B3: the sound's next page (a DRUMS drum has one)
static uint8_t dxSndPages() { return dxIsMetal(dxSel) ? MT_PAGES : 1; }
static const char* dxSndLabel() { return dxIsMetal(dxSel) ? kMtPageName[dxSnd % MT_PAGES] : "SON"; }
static void dxSndNext() { dxSnd = (uint8_t)((dxSnd + 1) % dxSndPages()); potPopupShow("PAGE", dxSndLabel()); }
static void dxBankFlip() {
    dxSel ^= DX_MT;
    if (dxSnd >= dxSndPages()) dxSnd = 0;
    bigPopupShow("DRUMS2  BANQUE", dxIsMetal(dxSel) ? "METAL" : "DRUMS", dxIsMetal(dxSel) ? "DRUMS 1-8" : "DRUMS 9-16");
}
static void dxAltPopup(uint8_t a, const char* what) { bigPopupShow(what, kDxAltName[a & 3], a == 0 ? "NORMAL" : a == 1 ? "UNE FOIS SUR DEUX" : a == 2 ? "HAUTEUR AU HASARD" : "DOUBLE"); }
static int dxFirstHeld() { for (int s = 0; s < DX_STEPS; s++) if (dxHeld >> s & 1) return s; return -1; }

// ==================== DRUMS2: the hooks ====================
static CtrlLabels dxLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "BANQUE"};
    if (dxHeld) return {"PAGE", "PITCH", "DUREE", "NIVEAU", "-", "PLAY", "FX", "REC", "BANQUE"};
    if (!dxIsMetal(dxSel)) return {"PAGE", kDxDrPar[0], kDxDrPar[1], kDxDrPar[2], kDxDrPar[3], "PLAY", "FX", "REC", "BANQUE"};
    const char* const* n = kMtParamName[dxSnd % MT_PAGES];
    return {"PAGE", n[0], n[1], n[2], n[3], "PLAY", "FX", "REC", "BANQUE"};
}
static void dxEnter(uint8_t prev) { (void)prev; dxEnsure(); if (dxSnd >= dxSndPages()) dxSnd = 0; if (dxPage >= dxPages()) dxPage = 0; }
static void dxExit(uint8_t next) { (void)next; dxRec = false; dxJoyTune = 0.0f; dxJoyDecay = 1.0f; dxHeld = dxHeldEdit = dxHeldWasOn = 0; }
static void dxButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank
    if (!pressed) return;
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { dxRec = !dxRec; msgShow("REC", dxRec ? "ARME" : "OFF"); }
    if (btn == 3) dxBankFlip();
}
// HWV2's B1..B3: the steps' page (hidden at 8 steps), the drums' 2nd function (the alterations), the sound's page
static bool dxModeBtn(int i, char* lbl, size_t n, bool act) {
    if (i == 0) {
        if (dxPages() <= 1) return false;
        if (act) dxPageNext();
        snprintf(lbl, n, "PAS%d-%d", dxPage * 8 + 1, dxPage * 8 + 8);
        return true;
    }
#ifdef GRVEP_HWV2
    if (i == 1) { if (act) hwv2SetPage(hwv2Page() ^ 2); snprintf(lbl, n, "%s", (hwv2Page() & 2) ? "ALTER" : "DRUMS"); return true; }
#endif
    if (i == 2) { if (act) dxSndNext(); snprintf(lbl, n, "%s", dxSndLabel()); return true; }
    return false;
}
static void dxKey(uint8_t row, uint8_t col, bool pressed) {
    dxEnsure();
    if (!dxMem || row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const uint8_t c7 = (uint8_t)(KBD_COLS - 1 - col);
    if (row >= 2) {                                // a step: lit at its press; released untouched and lit before: off
        const uint8_t step = (uint8_t)(dxPage * 8 + (row == 3 ? 0 : 8) + c7);
        if (step >= dxLen()) return;
        const uint64_t b = 1ull << step;
        uint8_t& v = dxMem->st[dxCur][dxSel][step];
        if (pressed) {
            dxHeld |= b; dxHeldEdit &= ~b;
            if (v & DX_ON) dxHeldWasOn |= b; else { dxHeldWasOn &= ~b; v = (uint8_t)(DX_ON | (dxMem->arm[dxSel] << 1)); }
            dxPressMs[step] = millis(); dxPressMoves[step] = g_kMoves;
        } else {
            if ((dxHeldWasOn & b) && !(dxHeldEdit & b) && !stepKeptOnRelease(dxPressMs[step], dxPressMoves[step])) {
                v = 0;   // its own settings go with it (as METAL's)
                memset(dxMem->lk[dxCur][dxSel][step], (uint8_t)DX_NOLOCK, 3);
            }
            dxHeld &= ~b; dxHeldEdit &= ~b; dxHeldWasOn &= ~b;
        }
        return;
    }
    if (!pressed) return;
    const uint8_t pad = (uint8_t)((dxSel & DX_MT) + c7);   // the bank's drum under this key
    if (row == 1) {                                 // the alterations (B2)
        if (dxHeld) {                               // a step held: its own, cycled (several held: from the first's)
            const uint8_t a = (uint8_t)((dxAlt(dxCur, dxSel, (uint8_t)dxFirstHeld()) + 1) & 3);
            for (int s = 0; s < DX_STEPS; s++) if (dxHeld >> s & 1) dxSetAlt(dxCur, dxSel, (uint8_t)s, a);
            dxHeldEdit |= dxHeld;
            dxAltPopup(a, "PAS  ALTERATION");
            return;
        }
        if (g_physHeld[3]) {                        // F4 held: the drum muted
            g_physJoyUsed[3] = true;
            dxMem->mute[pad] ^= 1;
            bigPopupShow(kDxPadName[pad], dxMem->mute[pad] ? "MUET" : "ACTIF", "");
            return;
        }
        dxSel = pad;
        dxMem->arm[pad] = (uint8_t)((dxMem->arm[pad] + 1) & 3);
        if (dxSnd >= dxSndPages()) dxSnd = 0;
        dxAltPopup(dxMem->arm[pad], kDxPadName[pad]);
        dxHitAlt(pad, dxMem->arm[pad], 0.9f, 0.0f, 1.0f);
        return;
    }
    // row 0: the bank's drums (F4 held: that pattern)
    if (g_physHeld[3]) { g_physJoyUsed[3] = true; dxQueue(c7); return; }
    dxSel = pad;
    if (dxSnd >= dxSndPages()) dxSnd = 0;
    dxHitAlt(pad, dxMem->arm[pad], 0.9f, 0.0f, 1.0f);
    if (dxRec && drum2Playing) {                    // REC: on the nearest step, with its armed alteration
        const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
        const bool next = millis() - drum2LastStepMs > stepMs / 2;
        const uint8_t s = (uint8_t)((dxPlayed + (next ? 1 : 0)) % dxLen());
        dxMem->st[dxCur][pad][s] = (uint8_t)(DX_ON | (dxMem->arm[pad] << 1));
    }
}
// The picked drum's value k on its sound page, as shown, and its place in its range.
static void dxFmt(int k, char* o, size_t n, float* norm) {
    if (dxIsMetal(dxSel)) { mtFmtP(dxMem->mp[dxSel], kMtSlot[(dxSnd * 4 + k) % (MT_PAGES * 4)], o, n, norm); return; }
    const uint8_t d = (uint8_t)(dxSel - DX_MT);
    switch (k) {
        case 0:  snprintf(o, n, "%+d DEMI", dxMem->dPitch[d]); *norm = (dxMem->dPitch[d] + 24) / 48.0f; break;
        case 1:  snprintf(o, n, "x%.2f", powf(2.0f, dxMem->dDecay[d] / 32.0f)); *norm = (dxMem->dDecay[d] + 64) / 127.0f; break;
        case 2:  snprintf(o, n, "%d%%", dxMem->dLevel[d]); *norm = dxMem->dLevel[d] / 100.0f; break;
        default: snprintf(o, n, "-"); *norm = 0.0f; break;
    }
}
static void dxLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm) {
    const int v = dxLkVal(k, l);
    if (k == 0) { snprintf(o, n, "%+d DEMI", v); *norm = (v + 24) / 48.0f; }
    else if (k == 1) { snprintf(o, n, "x%.2f", exp2f(v / 8.0f)); *norm = (v + 24) / 48.0f; }
    else { snprintf(o, n, "%d%%", v); *norm = v / 100.0f; }
}
static bool dxPotLive(int i, char* out, size_t n, float* norm) {
    if (!dxMem || i < 0 || i > 3) return false;
    if (dxHeld) {
        if (i == 3) { snprintf(out, n, "-"); *norm = 0.0f; return true; }
        dxLkFmt(i, dxMem->lk[dxCur][dxSel][dxFirstHeld()], out, n, norm);
        return true;
    }
    dxFmt(i, out, n, norm);
    return true;
}
static void dxPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    dxEnsure();
    if (!dxMem) return;
    if (dxHeld) {                                  // a step held + K1-K3: its own pitch / length / level, each step from its own value
        static const char* const kN[3] = {"PAS PITCH", "PAS DUREE", "PAS NIVEAU"};
        for (int k = 0; k < 3; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            dxLkAcc[k] += d * (k == 2 ? 100.0f : 48.0f);
            const int m = (int)dxLkAcc[k]; dxLkAcc[k] -= (float)m;
            if (!m) continue;
            for (int s = 0; s < DX_STEPS; s++) if (dxHeld >> s & 1) {
                int8_t* l = dxMem->lk[dxCur][dxSel][s];
                l[k] = (int8_t)(k == 2 ? grvClamp(dxLkVal(2, l) + m, 0, 100) : grvClamp(dxLkVal(k, l) + m, -24, 24));
            }
            dxHeldEdit |= dxHeld;
            char vb[16]; float nm; dxLkFmt(k, dxMem->lk[dxCur][dxSel][dxFirstHeld()], vb, sizeof vb, &nm);
            potPopupShow(kN[k], vb);
        }
        return;
    }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_DRUMS2 * 4096 + dxSnd * 64 + dxSel);
        if (dxIsMetal(dxSel)) {
            mtEditP(dxMem->mp[dxSel], kMtSlot[(dxSnd * 4 + k) % (MT_PAGES * 4)], d, acc);
            dxSendPad(dxSel);
        } else {
            const uint8_t dd = (uint8_t)(dxSel - DX_MT);
            acc += d * (k == 0 ? 48.0f : k == 1 ? 127.0f : 100.0f);
            const int m = (int)acc; acc -= (float)m;
            if (!m || k == 3) continue;
            if (k == 0) dxMem->dPitch[dd] = (int8_t)grvClamp(dxMem->dPitch[dd] + m, -24, 24);
            else if (k == 1) dxMem->dDecay[dd] = (int8_t)grvClamp(dxMem->dDecay[dd] + m, -64, 63);
            else dxMem->dLevel[dd] = (uint8_t)grvClamp(dxMem->dLevel[dd] + m, 0, 100);
        }
        char vb[16]; float nm; dxFmt(k, vb, sizeof vb, &nm);
        potPopupShow(dxIsMetal(dxSel) ? kMtParamName[dxSnd % MT_PAGES][k] : kDxDrPar[k], vb);
    }
}
static void dxTick() {
    // the joystick alone: JX every hit's pitch (+-12), JY its length (up longer); F4 held: the patterns (JX), clear (JY down)
    static bool hx = false, hy = false;
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = constrain(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (fm1ClearAsk) {
        if (!fm1ClearByEnc) { if (jx < -0.6f) fm1ClearSel = 0; else if (jx > 0.6f) fm1ClearSel = 1; }
        return;
    }
    if (seqLenJoy()) { dxJoyTune = 0.0f; dxJoyDecay = 1.0f; return; }   // F2 held + JY: x2 / /2
    if (joyUnderHold(3)) {
        if (fabsf(jx) > 0.6f) { if (!hx) dxPatStep(jx > 0 ? 1 : -1); hx = true; } else hx = false;
        if (jy > 0.6f) { if (!hy) fm1ClearAskOpen(10); hy = true; } else hy = false;
        return;
    }
    hx = hy = false;
    auto dz = [](float v) { return fabsf(v) < 0.08f ? 0.0f : (v > 0 ? v - 0.08f : v + 0.08f) / 0.92f; };
    dxJoyTune = dz(jx) * 12.0f;
    dxJoyDecay = exp2f(-dz(jy) * 2.0f);
}
static int dxGridRows() { const int n = dxPages(); return n <= 1 ? 1 : n <= 2 ? 2 : n <= 4 ? 4 : 8; }
static const uint8_t kDxCol[8] = {GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME, GC_CYAN, GC_BLUE, GC_VIOLET, GC_PINK};
static void dxDraw(char* buf, size_t bufN) {
    dxEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (dxQueued >= 0) snprintf(buf, bufN, "DRUMS2 %s %d  P%d>P%d", drum2Playing ? "[>]" : "[ ]", bpm, dxCur + 1, dxQueued + 1);
    else               snprintf(buf, bufN, "DRUMS2 %s %d  P%d", drum2Playing ? "[>]" : "[ ]", bpm, dxCur + 1);
    oled.drawStr(0, 7, buf);
    if (!dxMem) { oled.setFont(u8g2_font_6x10_tf); oled.drawStr(22, 60, "MEMOIRE PLEINE"); return; }   // (the sequencers' reserve: audioModeMem())
    const uint8_t L = dxLen(), sp = dxSel;
    snprintf(buf, bufN, "%d PAS", L);
    oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    oled.drawHLine(0, 9, 128);
#ifndef GRVEP_HWV2
    drawBtnRow(MODE_DRUMS2, 17);
    const int gTop = 18;
#else
    const int gTop = 11;
#endif
    // the picked drum's whole pattern, rows of 8 (DRUMS's grid): the keys' row marked, the step playing inverted, its alteration a letter,
    // a step with its own settings a line under it (rows tall enough)
    const int nRows = dxGridRows();
    const int pitch = min(15, (47 - gTop) / nRows), ch = pitch - 1;
    const int gY = gTop + (nRows == 1 ? 7 : 0);
    oled.setFont(u8g2_font_4x6_tf);
    for (int r = 0; r < nRows; r++) {
        const int cy = gY + r * pitch;
        if (r == dxPage) { const int my = cy + ch / 2; oled.drawTriangle(1, my - min(3, ch / 2 + 1), 1, my + min(3, ch / 2 + 1), 6, my); }
        for (int sc = 0; sc < 8; sc++) {
            const uint8_t step = (uint8_t)(r * 8 + sc);
            const int cx = 8 + sc * 15;
            if (step >= L) { oled.drawPixel(cx + 7, cy + ch / 2); continue; }
            const bool on = dxOn(dxCur, sp, step);
            const bool cur = drum2Playing && step == dxPlayed;
            const int bh = ch >= 9 ? ch - 3 : ch;
            if (on) oled.drawBox(cx, cy, 14, bh);
            else if (bh >= 5) oled.drawFrame(cx, cy, 14, bh);
            else oled.drawHLine(cx + 4, cy + bh / 2, 6);
            const uint8_t a = on ? dxAlt(dxCur, sp, step) : 0;
            if (a && bh >= 7) {                    // its alteration: 5 / R / 2, cut out of the box
                static const char kAltCh[4][2] = {"", "5", "R", "2"};
                oled.setDrawColor(0); oled.drawStr(cx + 5, cy + bh / 2 + 3, kAltCh[a]); oled.setDrawColor(1);
            } else if (a) { oled.setDrawColor(0); oled.drawPixel(cx + 7, cy + bh / 2); oled.setDrawColor(1); }
            if (cur) { oled.setDrawColor(2); oled.drawBox(cx, cy, 14, bh); oled.setDrawColor(1); }
            if (ch >= 9 && on && dxHasLock(dxCur, sp, step)) oled.drawHLine(cx + 2, cy + ch - 1, 10);
            if ((dxHeld >> step & 1) && bh >= 5) { oled.setDrawColor(2); oled.drawFrame(cx + 2, cy + 1, 10, bh - 2); oled.setDrawColor(1); }
        }
    }
    oled.drawHLine(0, 47, 128);
    // the bank's 8 drums: name, inverted when picked, struck out when muted, its armed alteration's letter
    const uint8_t bank = (uint8_t)(sp & DX_MT);
    const unsigned long now = millis();
    for (uint8_t c = 0; c < 8; c++) {
        const uint8_t p = (uint8_t)(bank + c);
        const int cx = c * 16;
        if (p == sp) { oled.drawBox(cx, 49, 15, 9); oled.setDrawColor(0); }
        else oled.drawFrame(cx, 49, 15, 9);
        char nm[4] = {kDxPadName[p][0], kDxPadName[p][1], kDxPadName[p][2], 0};
        oled.drawStr(cx + 2, 56, nm);
        if (dxMem->mute[p]) oled.drawLine(cx + 1, 57, cx + 13, 50);
        if (now - dxFlashMs[p] < 120) oled.drawHLine(cx + 2, 57, 11);
        oled.setDrawColor(1);
    }
    oled.setFont(u8g2_font_6x10_tf);
    snprintf(buf, bufN, "%s %s", kDxPadName[sp], dxIsMetal(sp) ? kMtModelName[dxMem->mp[sp].model % METAL_MODELS] : "DRUMS");
    oled.drawStr(0, 68, buf);
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "ALT %s", kDxAltName[dxMem->arm[sp] & 3]);
    oled.drawStr(0, 77, buf);
    oled.drawRBox(86, 60, 42, 10, 2);
    oled.setDrawColor(0); oled.drawStr(89, 68, dxSndLabel()); oled.setDrawColor(1);
    oled.drawStr(86, 77, dxIsMetal(sp) ? "METAL" : "DRUMS");
    for (int k = 0; k < 4; k++) {
        char v[12]; float nm;
        if (dxHeld) {
            static const char* const kN[4] = {"PAS PITCH", "PAS DUREE", "PAS NIV.", "-"};
            if (k < 3) dxLkFmt(k, dxMem->lk[dxCur][sp][dxFirstHeld()], v, sizeof v, &nm); else v[0] = 0;
            snprintf(buf, bufN, GRV_POT_FMT " %-9s %s", GRV_POT_NUM(k), kN[k], v);
        } else {
            dxFmt(k, v, sizeof v, &nm);
            snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), dxIsMetal(sp) ? kMtParamName[dxSnd % MT_PAGES][k] : kDxDrPar[k], v);
        }
        oled.drawStr(0, 88 + k * 8, buf);
    }
    oled.setFont(u8g2_font_4x6_tf);
    if (dxRec) { oled.drawRBox(0, 114, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(3, 120, "REC"); oled.setDrawColor(1); }
    oled.drawStr(26, 120, "F4 BANQUE  JOY TON/DUREE");
    colRect(0, 11, 128, 36, kDxCol[sp & 7]);
    for (int c = 0; c < 8; c++) colRect(c * 16, 48, 16, 10, kDxCol[c]);
    colRect(0, 59, 84, 20, kDxCol[sp & 7]);
    colRect(84, 59, 44, 20, dxIsMetal(sp) ? GC_SAND : GC_ORANGE);
    for (int k = 0; k < 4; k++) colRect(0, 81 + k * 8, 128, 8, GC_POT(k));
    if (dxRec) colRect(0, 113, 24, 8, GC_RED);
    colRect(24, 113, 104, 8, GC_GREY);
}
static bool dxPadUsed(uint8_t pad) {
    for (int s = 0; s < dxLen(); s++) if (dxOn(dxCur, pad, (uint8_t)s)) return true;
    return false;
}
static const uint8_t kDxAltHue[4] = {80, 40, 213, 128};   // NRM, 50% amber, RND magenta, DBL cyan (DRUMS's)
static void dxLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= NUM_LEDS + 4) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        if (!dxMem) { leds[li] = CHSV(0, 0, 0); continue; }
        const uint8_t col7 = (uint8_t)(KBD_COLS - 1 - c), pad = (uint8_t)((dxSel & DX_MT) + col7), hue = (uint8_t)((pad & 7) * 32);
        if (r >= 2) {
            const uint8_t step = (uint8_t)(dxPage * 8 + (r == 3 ? 0 : 8) + col7), ph = (uint8_t)((dxSel & 7) * 32);
            if (step >= dxLen()) { leds[li] = CHSV(0, 0, 0); continue; }
            const bool on = dxOn(dxCur, dxSel, step), cur = drum2Playing && step == dxPlayed;
            const uint8_t a = on ? dxAlt(dxCur, dxSel, step) : 0;
            if (keyState[r][c])  leds[li] = CHSV(ph, 200, 255);
            else if (cur && on)  leds[li] = CHSV(0, 0, 255);
            else if (on && dxHasLock(dxCur, dxSel, step)) leds[li] = CHSV(0, 0, 150);   // its own settings: white
            else if (on && a)    leds[li] = CHSV(kDxAltHue[a], 240, 140);              // an alteration: its colour
            else if (cur)        leds[li] = CHSV(ph, 255, 80);
            else if (on)         leds[li] = CHSV(ph, 240, 140);
            else                 leds[li] = CHSV(ph, 220, 10);
        } else if (r == 1) {                          // the alterations each drum's key arms
            const uint8_t a = dxMem->arm[pad] & 3;
            if (keyState[r][c]) leds[li] = CHSV(kDxAltHue[a], 200, 255);
            else if (dxMem->mute[pad]) leds[li] = CHSV(0, 255, 30);
            else leds[li] = CHSV(kDxAltHue[a], a ? 230 : 120, pad == dxSel ? 140 : 40);
        } else {
            if (keyState[r][c] || now - dxFlashMs[pad] < 80) leds[li] = CHSV(hue, 180, 255);
            else if (dxMem->mute[pad]) leds[li] = CHSV(0, 255, 20);
            else if (pad == dxSel) leds[li] = CHSV(hue, 200, 120);
            else if (dxPadUsed(pad)) leds[li] = CHSV(hue, 220, 40);
            else                   leds[li] = CHSV(0, 0, 0);
        }
    }
}
// The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 the length, 4 the keys' page (1-based),
// 5 the sound's page, 6 the picked drum's armed alteration, 7 step 1's alteration, 8 hits played since the start, 9 the bank (0 METAL
// 1 DRUMS), 10 the picked drum muted, 11 REC, 12 step 1's pitch + 100, 13 the picked drum's steps with settings of their own,
// 14 the picked METAL drum's model / DRUMS drum's level
uint32_t simtDrums2(int k) {
    if (!dxMem) dxEnsure();
    if (!dxMem) return 0;
    switch (k) {
        case 0: return dxCur + 1u;
        case 1: return dxSel + 1u;
        case 2: { uint32_t n = 0; for (int s = 0; s < DX_STEPS; s++) n += dxOn(dxCur, dxSel, (uint8_t)s); return n; }
        case 3: return dxLen();
        case 4: return dxPage + 1u;
        case 5: return dxSnd;
        case 6: return dxMem->arm[dxSel];
        case 7: return dxAlt(dxCur, dxSel, 0);
        case 8: return dxHits;
        case 9: return dxIsMetal(dxSel) ? 0u : 1u;
        case 10: return dxMem->mute[dxSel];
        case 11: return dxRec ? 1u : 0u;
        case 12: return (uint32_t)(dxLkVal(0, dxMem->lk[dxCur][dxSel][0]) + 100);
        case 13: { uint32_t n = 0; for (int s = 0; s < DX_STEPS; s++) n += dxOn(dxCur, dxSel, (uint8_t)s) && dxHasLock(dxCur, dxSel, (uint8_t)s); return n; }
        case 14: return dxIsMetal(dxSel) ? (uint32_t)dxMem->mp[dxSel].model : dxMem->dLevel[dxSel - DX_MT];
    }
    return 0;
}

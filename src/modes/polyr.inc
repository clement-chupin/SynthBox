// MODE_POLYR ("POLY"): DRUMS2 with a length and a time base per drum (2026-12-09, the owner: "un système de drums multi tempo, que le
// kick soit sur 8 temps, le clap sur 7, un hihat sur 11 [...] un mode dédié, dérivé de DRUMS2, mais avec la possibilité d'avoir un nombre
// de tempo différents pour chaque éléments").
//
// DRUMS's 16 drums as DRUMS2 had them (0-7 METAL's first eight on the METAL engine's pads 24..31, their own patches; 8-15 DRUMS's), its keys, alterations,
// steps' own settings, banks (F4), patterns (encoder B), REC. What is new: each drum of a pattern has
//   - its LENGTH, 1..16 steps: it loops on it alone (polymeter: 8 against 7 against 11 meet again after 616 steps);
//   - its BASE, a step's note value: 1/32 1/16 1/8 1/4 1/2, or 1 / 2 / 4 bars a step (the owner simplified the list on 2026-12-09);
//   - REMPLISSAGE (2026-12-18, EUCLI merged here, the owner: "on supprime le réglage K3 décalage au profit d'un paramètre de remplissage
//     qui placera des drums sur la grille, qu'on pourra modifier manuellement ensuite, si on retouche à K3 ça viendra ajouter ou supprimer
//     des drums"): each detent adds / removes one hit toward the Euclidean spread of that count (pyFill()), the steps set by hand kept;
//   - ALTERATION: the drum's alteration (NRM 50% RND DBL: EUCLI's lane modifier) on all its steps and the next ones.
// B3's first sound page is RYTHME (K1 LONGUEUR, K2 BASE, K3 REMPLISSAGE, K4 ALTERATION), then the drum's sound pages (METAL's five / DRUMS's SON).
// (DECALAGE and COUPS until 2026-12-18: pyRotate(), `rot`, kept unused; structure/CLEANUP.md 3a18.)
// Every drum's position is the shared clock's, read finely: the step block (pyStepTick(), exact on the 16ths) and loop() between them
// (pyLoopTick(): the 16th's fraction from drum2LastStepMs), a hit each time a drum's step index changes. A pattern change (at the bar's end
// while playing) starts every drum from its step 1.
// The screen: the bank's 8 drums as 8 lanes, each its own cycle across the width (its steps, the one playing inverted), the picked drum's
// lane white and the keys' 8 steps underlined; below, the picked drum and K1-K4.

#define PY_PADS   16
#define PY_MT     8
#define PY_MT_ENG (METAL_PADS + 8)   // the METAL engine's pads 24..31 (DRUMS has 0..15)
#define PY_STEPS  16         // a drum's length 1..16 (the owner, 2026-12-09: "limiter le nombre max de step de poly à 16")
#define PY_PATS   8
#define PY_NOLOCK (-128)
#define PY_ON     1
#define PY_RATES  8
struct PyMem {
    uint8_t    st[PY_PATS][PY_PADS][PY_STEPS];         // bit 0 on, bits 1-2 the alteration
    int8_t     lk[PY_PATS][PY_PADS][PY_STEPS][3];      // a step's own pitch, length, level (DRUMS2's)
    uint8_t    len[PY_PATS][PY_PADS];                  // 1..16
    uint8_t    rate[PY_PATS][PY_PADS];                 // kPyRate[]
    uint8_t    rot[PY_PATS][PY_PADS];                  // DECALAGE as shown (0..len-1)
    MetalPatch mp[PY_MT];
    int8_t     dPitch[PY_PADS - PY_MT];
    int8_t     dDecay[PY_PADS - PY_MT];
    uint8_t    dLevel[PY_PADS - PY_MT];
    uint8_t    arm[PY_PADS];
    uint8_t    mute[PY_PADS];
};
// A step's length in 16ths = num / den; den 0: the drum's N steps fill num 16ths (num / N each; unused since 2026-12-09, the owner:
// "simplifier le K2 base avec pour option 1/32, 1/16, 1/8, 1/4, 1/2, 1, 2, 4": a step of a note value, 1 = a bar).
struct PyRate { const char* name; uint8_t num, den; };
#define PY_RATE_DEF 1   // 1/16
static const PyRate kPyRate[PY_RATES] = {
    {"1/32", 1, 2}, {"1/16", 1, 1}, {"1/8", 2, 1}, {"1/4", 4, 1}, {"1/2", 8, 1}, {"1", 16, 1}, {"2", 32, 1}, {"4", 64, 1},
};
static PyMem*  pyMem = nullptr;                        // PSRAM (~10 KB), pyEnsure()
static uint8_t pyCur = 0, pySel = 0, pyPage = 0, pySnd = 0;
static int8_t  pyQueued = -1;
static bool    pyRec = false, pyRun = false;
static uint32_t pyBars = 0, pyOrg = 0, pyHits = 0;
static int32_t pyLastIdx[PY_PADS];                     // each drum's last step index fired since the pattern's start (-1: none)
static uint8_t pyPlayed[PY_PADS];                      // each drum's step playing
static uint32_t pyFlashMs[PY_PADS] = {};
static uint32_t pyHitsOf[PY_PADS] = {};             // (the runner's metric)
static uint32_t pyDblAt[PY_PADS] = {};
static float   pyDblVel[PY_PADS], pyDblSemi[PY_PADS], pyDblDec[PY_PADS];
static float   pyJoyTune = 0.0f, pyJoyDecay = 1.0f, pyLkAcc[3] = {};
static uint64_t pyHeld = 0, pyHeldEdit = 0, pyHeldWasOn = 0;
static uint32_t pyPressMs[PY_STEPS], pyPressMoves[PY_STEPS];
static const char* const kPyRyName[4] = {"LONGUEUR", "BASE", "REMPLISSAGE", "ALTERATION"};

static inline bool pyIsMetal(uint8_t pad) { return pad < PY_MT; }
static inline bool pyOn(uint8_t pat, uint8_t pad, uint8_t s) { return pyMem->st[pat][pad][s] & PY_ON; }
static inline uint8_t pyAlt(uint8_t pat, uint8_t pad, uint8_t s) { return (uint8_t)((pyMem->st[pat][pad][s] >> 1) & 3); }
static inline void pySetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a) { uint8_t& v = pyMem->st[pat][pad][s]; v = (uint8_t)((v & PY_ON) | ((a & 3) << 1)); }
static uint8_t pyLenOf(uint8_t pad) { return pyMem ? pyMem->len[pyCur][pad] : SEQ_DEF_LEN; }
static uint8_t pyLen() { return pyLenOf(pySel); }
static uint8_t pyPages() { return (uint8_t)((pyLen() + 7) / 8); }
static void pySendPad(uint8_t i) { if (pyMem && i < PY_MT) audioMetalSetPad((uint8_t)(PY_MT_ENG + i), pyMem->mp[i]); }
static void pyResetIdx() { for (int p = 0; p < PY_PADS; p++) { pyLastIdx[p] = -1; pyPlayed[p] = 0; } }
static int pyEucCount(uint8_t pat, uint8_t pad) { int n = 0; for (int s = 0; s < pyMem->len[pat][pad]; s++) n += pyOn(pat, pad, (uint8_t)s); return n; }
// k hits evenly over n steps, the first on step 1 (Bresenham), rotated by rot
static void pyEuclid(uint8_t pat, uint8_t pad, int k, int rot) {
    const int n = pyMem->len[pat][pad];
    for (int s = 0; s < n; s++) {
        const bool on = k > 0 && (s * k) % n < k;
        const int d = (s + rot) % n;
        uint8_t& v = pyMem->st[pat][pad][d];
        if (on) { if (!(v & PY_ON)) v = (uint8_t)(PY_ON | (pyMem->arm[pad] << 1)); }
        else v = 0;
    }
}

static void pyEnsure() {
    if (pyMem) return;
    pyMem = (PyMem*)audioModeMem(sizeof(PyMem));
    if (!pyMem) return;
    memset(pyMem, 0, sizeof(PyMem));
    memset(pyMem->lk, (uint8_t)PY_NOLOCK, sizeof pyMem->lk);
    memset(pyMem->len, g_seqInitLen, sizeof pyMem->len);
    memset(pyMem->rate, PY_RATE_DEF, sizeof pyMem->rate);
    for (int i = 0; i < PY_MT; i++) mtFactoryPatch(i, pyMem->mp[i]);
    for (int i = 0; i < PY_PADS - PY_MT; i++) pyMem->dLevel[i] = 80;
    pyResetIdx();
    // pattern 1 empty; 2: the polymeter of the owner's friend (kick on 8, clap on 7, closed hat on 11, a rim on 5), in 16ths; 3: the
    // bases against each other (kick 4 quarters, snare 3 quarters, hat 3 of 5 eighths, the open hat 1 of 7 half notes); 4: 16ths,
    // eighths, 32nds and a whole note
    auto set = [](int pat, int pad, int len, int rate, int k, int rot = 0) {
        pyMem->len[pat][pad] = (uint8_t)len; pyMem->rate[pat][pad] = (uint8_t)rate; pyMem->rot[pat][pad] = (uint8_t)rot;
        pyEuclid((uint8_t)pat, (uint8_t)pad, k, rot);
    };
    set(1, 0, 8, 1, 3); set(1, 3, 7, 1, 1, 4); set(1, 6, 11, 1, 7); set(1, 1, 5, 1, 1, 2);
    set(2, 8, 4, 3, 4); set(2, 9, 3, 3, 1); set(2, 10, 5, 2, 3); set(2, 11, 7, 4, 1, 3);
    set(3, 0, 16, 1, 2); set(3, 9, 7, 2, 2, 2); set(3, 10, 12, 0, 9); set(3, 12, 5, 5, 1, 4);
    for (uint8_t i = 0; i < PY_MT; i++) pySendPad(i);
}

// ==================== POLY: the hits (DRUMS2's) ====================
static bool pyHasLock(uint8_t pat, uint8_t pad, uint8_t step) {
    const int8_t* l = pyMem->lk[pat][pad][step];
    return l[0] != PY_NOLOCK || l[1] != PY_NOLOCK || l[2] != PY_NOLOCK;
}
static int pyLkVal(int k, const int8_t* l) { return l[k] != PY_NOLOCK ? l[k] : (k == 2 ? 85 : 0); }
static void pyHit(uint8_t pad, float vel, float semi = 0.0f, float decMul = 1.0f) {
    if (!pyMem || pad >= PY_PADS || vel <= 0.001f) return;
    pyFlashMs[pad] = millis(); pyHits++; pyHitsOf[pad]++;
    if (pyIsMetal(pad)) { audioMetalHit((uint8_t)(PY_MT_ENG + pad), vel, pyJoyTune + semi, pyJoyDecay * decMul); return; }
    const uint8_t d = (uint8_t)(pad - PY_MT);
    const uint8_t note = (uint8_t)grvClamp((int)lroundf(kDrum2DefaultPitch[d] + pyMem->dPitch[d] + semi + pyJoyTune), 0, 127);
    const float dms = kDrum2DefaultDecay[d] * powf(2.0f, pyMem->dDecay[d] / 32.0f) * decMul * pyJoyDecay;
    playDrum(d, grvClamp(pyMem->dLevel[d] / 100.0f * 1.25f * vel / 0.85f, 0.0f, 2.0f), note, dms);
}
// a step of this drum in ms (DBL's second hit, half of it, later)
static float pyStepMs(uint8_t pad) {
    const float s16 = 60000.0f / bpmF() / 4.0f;
    const PyRate& r = kPyRate[pyMem->rate[pyCur][pad] % PY_RATES];
    return r.den ? s16 * r.num / r.den : s16 * r.num / (float)max(1, (int)pyLenOf(pad));
}
static void pyHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float decMul) {
    switch (alt) {
        case 1: if (random(2)) pyHit(pad, vel, semi, decMul); break;
        case 2: pyHit(pad, vel, semi + (float)((int)random(25) - 12), decMul); break;
        case 3:
            pyHit(pad, vel, semi, decMul);
            pyDblVel[pad] = vel * 0.8f; pyDblSemi[pad] = semi; pyDblDec[pad] = decMul;
            pyDblAt[pad] = millis() + (uint32_t)(pyStepMs(pad) / 2); if (!pyDblAt[pad]) pyDblAt[pad] = 1;
            break;
        default: pyHit(pad, vel, semi, decMul); break;
    }
}
static void pyHitStep(uint8_t pad, uint8_t step) {
    const int8_t* l = pyMem->lk[pyCur][pad][step];
    pyHitAlt(pad, pyAlt(pyCur, pad, step), pyLkVal(2, l) / 100.0f, (float)pyLkVal(0, l), exp2f(pyLkVal(1, l) / 8.0f));
}

// ==================== POLY: the clock ====================
// The pattern's position in 1/1024ths of a 16th (frac: the 16th's part elapsed, 0..1023) -> a drum's step index since the start.
static int64_t pyPos(uint32_t frac) { return ((int64_t)(pyBars - pyOrg) * 16 + drum2Step) * 1024 + frac; }
static int32_t pyIdx(uint8_t pad, int64_t pos) {
    const PyRate& r = kPyRate[pyMem->rate[pyCur][pad] % PY_RATES];
    if (r.den) return (int32_t)(pos * r.den / ((int64_t)r.num * 1024));
    return (int32_t)(pos * pyLenOf(pad) / ((int64_t)r.num * 1024));
}
static void pyAdvance(uint32_t frac) {
    const int64_t pos = pyPos(frac);
    for (uint8_t p = 0; p < PY_PADS; p++) {
        const int32_t idx = pyIdx(p, pos);
        if (idx == pyLastIdx[p]) continue;
        pyLastIdx[p] = idx;
        const uint8_t st = (uint8_t)(idx % max(1, (int)pyLenOf(p)));
        pyPlayed[p] = st;
        if (pyOn(pyCur, p, st) && !pyMem->mute[p]) pyHitStep(p, st);
    }
}
static void pyStepTick() {   // the shared step block (loop()), at each new drum2Step
    if (!pyMem) return;
    if (drum2Step == 0) {
        if (pyRun) pyBars++;
        if (pyQueued >= 0) { pyCur = (uint8_t)pyQueued; pyQueued = -1; pyOrg = pyBars; pyResetIdx(); if (pyPage >= pyPages()) pyPage = 0; }
    }
    if (!pyRun) pyResetIdx();
    pyRun = true;
    pyAdvance(0);
}
static void pyLoopTick() {   // loop(), every mode: the steps between the 16ths, DBL's 2nd hits
    if (!pyMem) return;
    if (!drum2Playing) { pyRun = false; pyBars = pyOrg = 0; }
    const uint32_t now = millis();
    if (pyRun) {
        const float s16 = 60000.0f / bpmF() / 4.0f;
        const float f = (float)(now - drum2LastStepMs) / s16;
        pyAdvance((uint32_t)grvClamp((int)(f * 1024.0f), 0, 1023));
    }
    for (uint8_t p = 0; p < PY_PADS; p++)
        if (pyDblAt[p] && (int32_t)(now - pyDblAt[p]) >= 0) { pyDblAt[p] = 0; pyHit(p, pyDblVel[p], pyDblSemi[p], pyDblDec[p]); }
}
static void pyQueue(uint8_t pat) {
    pat %= PY_PATS;
    char v[6]; snprintf(v, sizeof v, "P%d", pat + 1);
    if (!drum2Playing || pat == pyCur) { pyCur = pat; pyQueued = -1; pyOrg = pyBars; pyResetIdx(); if (pyPage >= pyPages()) pyPage = 0; bigPopupShow("POLY  MOTIF", v, ""); }
    else { pyQueued = (int8_t)pat; bigPopupShow("POLY  MOTIF", v, "A LA FIN DE LA MESURE"); }
}
static void pyPatStep(int d) { pyEnsure(); if (pyMem) pyQueue((uint8_t)(((pyQueued >= 0 ? pyQueued : pyCur) + d + PY_PATS) % PY_PATS)); }
static uint8_t pyCurPat() { return pyCur; }
static void pyPatClear() {
    if (!pyMem) return;
    memset(pyMem->st[pyCur], 0, sizeof pyMem->st[pyCur]);
    memset(pyMem->lk[pyCur], (uint8_t)PY_NOLOCK, sizeof pyMem->lk[pyCur]);
    memset(pyMem->len[pyCur], g_seqInitLen, sizeof pyMem->len[pyCur]);
    memset(pyMem->rate[pyCur], PY_RATE_DEF, sizeof pyMem->rate[pyCur]);
    memset(pyMem->rot[pyCur], 0, sizeof pyMem->rot[pyCur]);
    pyPage = 0;
    msgShow("PATTERN", "EFFACE");
}
static void pyPageNext() {
    pyPage = (uint8_t)((pyPage + 1) % pyPages());
    char v[12], sub[16]; snprintf(v, sizeof v, "%d / %d", pyPage + 1, pyPages()); snprintf(sub, sizeof sub, "PAS %d-%d", pyPage * 8 + 1, pyPage * 8 + 8);
    bigPopupShow("POLY  PAGE", v, sub);
}
// B3: RYTHME, then the sound's pages (METAL's five / DRUMS's SON)
static uint8_t pySndPages() { return (uint8_t)(1 + (pyIsMetal(pySel) ? MT_PAGES : 1)); }
static const char* pySndLabel() { return pySnd == 0 ? "RYTHME" : pyIsMetal(pySel) ? kMtPageName[(pySnd - 1) % MT_PAGES] : "SON"; }
static void pySndNext() { pySnd = (uint8_t)((pySnd + 1) % pySndPages()); potPopupShow("PAGE", pySndLabel()); }
static void pyPick(uint8_t pad) { pySel = pad; if (pySnd >= pySndPages()) pySnd = 0; if (pyPage >= pyPages()) pyPage = 0; }
static void pyBankFlip() {
    pyPick((uint8_t)(pySel ^ PY_MT));
    bigPopupShow("POLY  BANQUE", pyIsMetal(pySel) ? "METAL" : "DRUMS", pyIsMetal(pySel) ? "DRUMS 1-8" : "DRUMS 9-16");
}
static void pyAltPopup(uint8_t a, const char* what) { bigPopupShow(what, kDxAltName[a & 3], a == 0 ? "NORMAL" : a == 1 ? "UNE FOIS SUR DEUX" : a == 2 ? "HAUTEUR AU HASARD" : "DOUBLE"); }
static int pyFirstHeld() { for (int s = 0; s < PY_STEPS; s++) if (pyHeld >> s & 1) return s; return -1; }

// ==================== POLY: the rhythm page ====================
// a drum's steps (and their settings) rotated by m within its length
[[maybe_unused]] static void pyRotate(uint8_t pad, int m) {
    const int n = pyLenOf(pad);
    m = ((m % n) + n) % n;
    if (!m) return;
    uint8_t st[PY_STEPS]; int8_t lk[PY_STEPS][3];
    memcpy(st, pyMem->st[pyCur][pad], sizeof st); memcpy(lk, pyMem->lk[pyCur][pad], sizeof lk);
    for (int s = 0; s < n; s++) { pyMem->st[pyCur][pad][(s + m) % n] = st[s]; memcpy(pyMem->lk[pyCur][pad][(s + m) % n], lk[s], 3); }
}
// REMPLISSAGE: the drum's hits brought to `target` one at a time, the steps set by hand left where they are. An added hit goes on the
// free step farthest from the others (ties: where the Euclidean spread of the new count has one, then the first); a removed one is the
// most crowded hit (ties: one that spread has not, then the last). From an empty drum: 16 steps, 4 hits = 1 5 9 13.
static void pyFill(uint8_t pad, int target) {
    const int n = pyLenOf(pad);
    target = grvClamp(target, 0, n);
    uint8_t* st = pyMem->st[pyCur][pad];
    int c = pyEucCount(pyCur, pad);
    auto euc = [n](int k, int s) { return k > 0 && (s * k) % n < k; };
    auto gap = [&](int s) {   // the distance to the nearest other hit (around the loop)
        int d = n;
        for (int t = 0; t < n; t++) if (t != s && (st[t] & PY_ON)) { const int a = abs(t - s), w = min(a, n - a); if (w < d) d = w; }
        return d;
    };
    while (c < target) {
        int pick = -1, bestKey = -1;
        for (int s = 0; s < n; s++) {
            if (st[s] & PY_ON) continue;
            const int key = gap(s) * 2 + (euc(target, s) ? 1 : 0);
            if (key > bestKey) { bestKey = key; pick = s; }
        }
        if (pick < 0) break;
        st[pick] = (uint8_t)(PY_ON | (pyMem->arm[pad] << 1));
        for (int k = 0; k < 3; k++) pyMem->lk[pyCur][pad][pick][k] = PY_NOLOCK;
        c++;
    }
    while (c > target) {
        int pick = -1, bestKey = -1;
        for (int s = 0; s < n; s++) {
            if (!(st[s] & PY_ON)) continue;
            const int key = (n - gap(s)) * 2 + (euc(target, s) ? 0 : 1);
            if (key >= bestKey) { bestKey = key; pick = s; }
        }
        if (pick < 0) break;
        st[pick] = 0;
        c--;
    }
}
static void pyRyFmt(int k, char* o, size_t n, float* norm) {
    const uint8_t pad = pySel, L = pyLenOf(pad);
    switch (k) {
        case 0: snprintf(o, n, "%d PAS", L); *norm = (L - 1) / (float)(PY_STEPS - 1); potEnum(PY_STEPS); break;
        case 1: { const uint8_t r = pyMem->rate[pyCur][pad] % PY_RATES; snprintf(o, n, "%s", kPyRate[r].name); *norm = r / (float)(PY_RATES - 1); potEnum(PY_RATES); break; }
        case 2: { const int c = pyEucCount(pyCur, pad); snprintf(o, n, "%d / %d", c, L); *norm = c / (float)L; potEnum(L + 1); break; }
        default: { const uint8_t a = pyMem->arm[pad] & 3; snprintf(o, n, "%s", kDxAltName[a]); *norm = a / 3.0f; potEnum(4); break; }
    }
}
static void pyRyEdit(int k, int m) {
    const uint8_t pad = pySel, L = pyLenOf(pad);
    switch (k) {
        case 0: pyMem->len[pyCur][pad] = (uint8_t)grvClamp(L + m, 1, PY_STEPS);
                pyMem->rot[pyCur][pad] = (uint8_t)min((int)pyMem->rot[pyCur][pad], pyMem->len[pyCur][pad] - 1);
                if (pyPage >= pyPages()) pyPage = (uint8_t)(pyPages() - 1);
                break;
        case 1: pyMem->rate[pyCur][pad] = (uint8_t)grvClamp(pyMem->rate[pyCur][pad] + m, 0, PY_RATES - 1); break;
        case 2: pyFill(pad, pyEucCount(pyCur, pad) + m); break;
        default: {
            const uint8_t a = (uint8_t)grvClamp((int)(pyMem->arm[pad] & 3) + m, 0, 3);
            pyMem->arm[pad] = a;
            for (int s = 0; s < L; s++) if (pyOn(pyCur, pad, (uint8_t)s)) pySetAlt(pyCur, pad, (uint8_t)s, a);
            break;
        }
    }
    if ((k == 0 || k == 1) && pyRun) pyLastIdx[pad] = pyIdx(pad, pyPos(0));   // (a new scale of index: no hit until its next step)
}

// ==================== POLY: the hooks ====================
static CtrlLabels pyLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "BANQUE"};
    if (pyHeld) return {"PAGE", "PITCH", "DUREE", "NIVEAU", "-", "PLAY", "FX", "REC", "BANQUE"};
    if (pySnd == 0) return {"PAGE", kPyRyName[0], kPyRyName[1], kPyRyName[2], kPyRyName[3], "PLAY", "FX", "REC", "BANQUE"};
    if (!pyIsMetal(pySel)) return {"PAGE", kDxDrPar[0], kDxDrPar[1], kDxDrPar[2], "-", "PLAY", "FX", "REC", "BANQUE"};
    const char* const* n = kMtParamName[(pySnd - 1) % MT_PAGES];
    return {"PAGE", n[0], n[1], n[2], n[3], "PLAY", "FX", "REC", "BANQUE"};
}
static void pyEnter(uint8_t prev) { (void)prev; pyEnsure(); if (pyMem) pyPick(pySel); }
static void pyExit(uint8_t next) { (void)next; pyRec = false; pyJoyTune = 0.0f; pyJoyDecay = 1.0f; pyHeld = pyHeldEdit = pyHeldWasOn = 0; }
static void pyButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank
    if (!pressed) return;
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { pyRec = !pyRec; msgShow("REC", pyRec ? "ARME" : "OFF"); }
    if (btn == 3) pyBankFlip();
}
// HWV2's B1..B3: the steps' page (hidden at 8 steps or less), the drums' 2nd function (the alterations), RYTHME / the sound's pages
static bool pyModeBtn(int i, char* lbl, size_t n, bool act) {
    if (i == 0) {
        if (!pyMem || pyPages() <= 1) return false;
        if (act) pyPageNext();
        snprintf(lbl, n, "PAS%d-%d", pyPage * 8 + 1, pyPage * 8 + 8);
        return true;
    }
#ifdef GRVEP_HWV2
    if (i == 1) { if (act) hwv2SetPage(hwv2Page() ^ 2); snprintf(lbl, n, "%s", (hwv2Page() & 2) ? "ALTER" : "DRUMS"); return true; }
#endif
    if (i == 2) { if (act) pySndNext(); snprintf(lbl, n, "%s", pySndLabel()); return true; }
    return false;
}
static void pyKey(uint8_t row, uint8_t col, bool pressed) {
    pyEnsure();
    if (!pyMem || row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const uint8_t c7 = (uint8_t)(KBD_COLS - 1 - col);
    if (row >= 2) {
        const uint8_t step = (uint8_t)(pyPage * 8 + (row == 3 ? 0 : 8) + c7);
        if (step >= pyLen()) return;
        const uint64_t b = 1ull << step;
        uint8_t& v = pyMem->st[pyCur][pySel][step];
        if (pressed) {
            pyHeld |= b; pyHeldEdit &= ~b;
            if (v & PY_ON) pyHeldWasOn |= b; else { pyHeldWasOn &= ~b; v = (uint8_t)(PY_ON | (pyMem->arm[pySel] << 1)); }
            pyPressMs[step] = millis(); pyPressMoves[step] = g_kMoves;
        } else {
            if ((pyHeldWasOn & b) && !(pyHeldEdit & b) && !stepKeptOnRelease(pyPressMs[step], pyPressMoves[step])) {
                // as DRUMS: a tap with another alteration armed gives it the armed one; with the same: off
                if (pyAlt(pyCur, pySel, step) != pyMem->arm[pySel]) pySetAlt(pyCur, pySel, step, pyMem->arm[pySel]);
                else { v = 0; memset(pyMem->lk[pyCur][pySel][step], (uint8_t)PY_NOLOCK, 3); }
            }
            pyHeld &= ~b; pyHeldEdit &= ~b; pyHeldWasOn &= ~b;
        }
        return;
    }
    if (!pressed) return;
    const uint8_t pad = (uint8_t)((pySel & PY_MT) + c7);
    if (row == 1) {
        if (pyHeld) {
            const uint8_t a = (uint8_t)((pyAlt(pyCur, pySel, (uint8_t)pyFirstHeld()) + 1) & 3);
            for (int s = 0; s < PY_STEPS; s++) if (pyHeld >> s & 1) pySetAlt(pyCur, pySel, (uint8_t)s, a);
            pyHeldEdit |= pyHeld;
            pyAltPopup(a, "PAS  ALTERATION");
            return;
        }
        if (g_physHeld[3]) {
            g_physJoyUsed[3] = true;
            pyMem->mute[pad] ^= 1;
            bigPopupShow(kDxPadName[pad], pyMem->mute[pad] ? "MUET" : "ACTIF", "");
            return;
        }
        pyPick(pad);
        pyMem->arm[pad] = (uint8_t)((pyMem->arm[pad] + 1) & 3);
        pyAltPopup(pyMem->arm[pad], kDxPadName[pad]);
        pyHitAlt(pad, pyMem->arm[pad], 0.9f, 0.0f, 1.0f);
        return;
    }
    if (g_physHeld[3]) { g_physJoyUsed[3] = true; pyQueue(c7); return; }
    pyPick(pad);
    pyHitAlt(pad, pyMem->arm[pad], 0.9f, 0.0f, 1.0f);
    if (pyRec && drum2Playing && pyRun) {          // REC: on this drum's nearest step, at its own base
        const float s16 = 60000.0f / bpmF() / 4.0f;
        const int64_t pos = pyPos((uint32_t)grvClamp((int)((millis() - drum2LastStepMs) / s16 * 1024.0f), 0, 1023));
        const int32_t i0 = pyIdx(pad, pos);
        const int64_t half = (int64_t)(pyStepMs(pad) / s16 * 512.0f);   // half this drum's step, in pyPos's units
        const int32_t idx = pyIdx(pad, pos + half) > i0 ? i0 + 1 : i0;
        const uint8_t s = (uint8_t)(idx % pyLenOf(pad));
        pyMem->st[pyCur][pad][s] = (uint8_t)(PY_ON | (pyMem->arm[pad] << 1));
        if (idx > i0) pyLastIdx[pad] = idx;        // (already heard: not again at its step)
    }
}
static void pyFmt(int k, char* o, size_t n, float* norm) {
    if (pySnd == 0) { pyRyFmt(k, o, n, norm); return; }
    if (pyIsMetal(pySel)) { mtFmtP(pyMem->mp[pySel], kMtSlot[((pySnd - 1) * 4 + k) % (MT_PAGES * 4)], o, n, norm); return; }
    const uint8_t d = (uint8_t)(pySel - PY_MT);
    switch (k) {
        case 0:  snprintf(o, n, "%+d DEMI", pyMem->dPitch[d]); *norm = (pyMem->dPitch[d] + 24) / 48.0f; break;
        case 1:  snprintf(o, n, "x%.2f", powf(2.0f, pyMem->dDecay[d] / 32.0f)); *norm = (pyMem->dDecay[d] + 64) / 127.0f; break;
        case 2:  snprintf(o, n, "%d%%", pyMem->dLevel[d]); *norm = pyMem->dLevel[d] / 100.0f; break;
        default: snprintf(o, n, "-"); *norm = 0.0f; break;
    }
}
static void pyLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm) {
    const int v = pyLkVal(k, l);
    if (k == 0) { snprintf(o, n, "%+d DEMI", v); *norm = (v + 24) / 48.0f; }
    else if (k == 1) { snprintf(o, n, "x%.2f", exp2f(v / 8.0f)); *norm = (v + 24) / 48.0f; }
    else { snprintf(o, n, "%d%%", v); *norm = v / 100.0f; }
}
static bool pyPotLive(int i, char* out, size_t n, float* norm) {
    if (!pyMem || i < 0 || i > 3) return false;
    if (pyHeld) {
        if (i == 3) { snprintf(out, n, "-"); *norm = 0.0f; return true; }
        pyLkFmt(i, pyMem->lk[pyCur][pySel][pyFirstHeld()], out, n, norm);
        return true;
    }
    pyFmt(i, out, n, norm);
    return true;
}
// K1-K4's values are on the screen: no pop-up for them
static void pyPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    pyEnsure();
    if (!pyMem) return;
    if (pyHeld) {
        for (int k = 0; k < 3; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            pyLkAcc[k] += d * (k == 2 ? 100.0f : 48.0f);
            const int m = (int)pyLkAcc[k]; pyLkAcc[k] -= (float)m;
            if (!m) continue;
            for (int s = 0; s < PY_STEPS; s++) if (pyHeld >> s & 1) {
                int8_t* l = pyMem->lk[pyCur][pySel][s];
                l[k] = (int8_t)(k == 2 ? grvClamp(pyLkVal(2, l) + m, 0, 100) : grvClamp(pyLkVal(k, l) + m, -24, 24));
            }
            pyHeldEdit |= pyHeld;
        }
        return;
    }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_POLYR * 4096 + pySnd * 64 + pySel);
        if (pySnd == 0) {
            const uint8_t L = pyLen();
            acc += d * (k == 0 ? (float)PY_STEPS : k == 1 ? (float)PY_RATES : (float)L);
            const int m = (int)acc; acc -= (float)m;
            if (m) pyRyEdit(k, m);
        } else if (pyIsMetal(pySel)) {
            mtEditP(pyMem->mp[pySel], kMtSlot[((pySnd - 1) * 4 + k) % (MT_PAGES * 4)], d, acc);
            pySendPad(pySel);
        } else {
            const uint8_t dd = (uint8_t)(pySel - PY_MT);
            acc += d * (k == 0 ? 48.0f : k == 1 ? 127.0f : 100.0f);
            const int m = (int)acc; acc -= (float)m;
            if (!m || k == 3) continue;
            if (k == 0) pyMem->dPitch[dd] = (int8_t)grvClamp(pyMem->dPitch[dd] + m, -24, 24);
            else if (k == 1) pyMem->dDecay[dd] = (int8_t)grvClamp(pyMem->dDecay[dd] + m, -64, 63);
            else pyMem->dLevel[dd] = (uint8_t)grvClamp(pyMem->dLevel[dd] + m, 0, 100);
        }
    }
}
static void pyTick() {
    static bool hx = false, hy = false;
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = constrain(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (fm1ClearAsk) {
        if (!fm1ClearByEnc) { if (jx < -0.6f) fm1ClearSel = 0; else if (jx > 0.6f) fm1ClearSel = 1; }
        return;
    }
    if (joyUnderHold(3)) {
        if (fabsf(jx) > 0.6f) { if (!hx) pyPatStep(jx > 0 ? 1 : -1); hx = true; } else hx = false;
        if (jy > 0.6f) { if (!hy) fm1ClearAskOpen(11); hy = true; } else hy = false;
        return;
    }
    hx = hy = false;
    auto dz = [](float v) { return fabsf(v) < 0.08f ? 0.0f : (v > 0 ? v - 0.08f : v + 0.08f) / 0.92f; };
    pyJoyTune = dz(jx) * 12.0f;
    pyJoyDecay = exp2f(-dz(jy) * 2.0f);
}
static void pyDraw(char* buf, size_t bufN) {
    pyEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (pyQueued >= 0) snprintf(buf, bufN, "POLY %s %d  P%d>P%d", drum2Playing ? "[>]" : "[ ]", bpm, pyCur + 1, pyQueued + 1);
    else               snprintf(buf, bufN, "POLY %s %d  P%d", drum2Playing ? "[>]" : "[ ]", bpm, pyCur + 1);
    oled.drawStr(0, 7, buf);
    if (!pyMem) { oled.setFont(u8g2_font_6x10_tf); oled.drawStr(22, 60, "MEMOIRE PLEINE"); return; }   // (the sequencers' reserve: audioModeMem())
    const uint8_t sp = pySel, bank = (uint8_t)(sp & PY_MT);
    {   // (a base of whole bars: "1 MES")
        const char* rn = kPyRate[pyMem->rate[pyCur][sp] % PY_RATES].name;
        snprintf(buf, bufN, "%d %s%s", pyLen(), rn, strchr(rn, '/') ? "" : " MES");
    }
    oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    oled.drawHLine(0, 9, 128);
#ifndef GRVEP_HWV2
    drawBtnRow(MODE_POLYR, 17);
    const int lTop = 18, lH = 5;
#else
    const int lTop = 11, lH = 6;
#endif
    // the bank's 8 drums: each its cycle across the width, the step playing inverted, the picked one's keys' steps underlined
    oled.setFont(u8g2_font_4x6_tf);
    const unsigned long now = millis();
    for (uint8_t c = 0; c < 8; c++) {
        const uint8_t p = (uint8_t)(bank + c);
        const int y = lTop + c * lH;
        char nm[4] = {kDxPadName[p][0], kDxPadName[p][1], kDxPadName[p][2], 0};
        oled.drawStr(1, y + lH - 1, nm);
        if (pyMem->mute[p]) oled.drawHLine(0, y + lH / 2, 13);
        const int L = pyLenOf(p);
        const float w = 114.0f / L;
        for (int s = 0; s < L; s++) {
            const int x0 = 14 + (int)(s * w), x1 = 14 + (int)((s + 1) * w) - 1;
            const int cw = max(1, x1 - x0 + (w >= 3.0f ? 0 : 1));
            const bool on = pyOn(pyCur, p, (uint8_t)s), cur = drum2Playing && pyRun && pyPlayed[p] == s;
            if (on) oled.drawBox(x0, y, cw, lH - 2);
            else if (w >= 3.0f) oled.drawPixel(x0 + cw / 2, y + (lH - 2) / 2);
            if (cur) { oled.setDrawColor(2); oled.drawBox(x0, y, cw, lH - 2); oled.setDrawColor(1); }
        }
        if (p == sp) {
            const int s0 = pyPage * 8, s1 = min(L, s0 + 8);
            oled.drawHLine(14 + (int)(s0 * w), y + lH - 1, max(1, (int)((s1 - s0) * w) - 1));
        }
        if (now - pyFlashMs[p] < 100) oled.drawVLine(13, y, lH - 1);
    }
    const int infoY = lTop + 8 * lH + 1;
    oled.drawHLine(0, infoY - 1, 128);
    oled.setFont(u8g2_font_6x10_tf);
    {   // its name, then its METAL model's when they differ (KICK KICK: once)
        const char* mn = pyIsMetal(sp) ? kMtModelName[pyMem->mp[sp].model % METAL_MODELS] : "DRUMS";
        snprintf(buf, bufN, "%s %s", kDxPadName[sp], strcmp(kDxPadName[sp], mn) ? mn : "");
    }
    oled.drawStr(0, infoY + 9, buf);
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "ALT %s  %d COUPS", kDxAltName[pyMem->arm[sp] & 3], pyEucCount(pyCur, sp));
    oled.drawStr(0, infoY + 18, buf);
    oled.drawRBox(84, infoY + 1, 44, 10, 2);
    oled.setDrawColor(0); oled.drawStr(87, infoY + 9, pySndLabel()); oled.setDrawColor(1);
    const int kY = infoY + 29;
    for (int k = 0; k < 4; k++) {
        char v[12]; float nm;
        if (pyHeld) {
            static const char* const kN[4] = {"PAS PITCH", "PAS DUREE", "PAS NIV.", "-"};
            if (k < 3) pyLkFmt(k, pyMem->lk[pyCur][sp][pyFirstHeld()], v, sizeof v, &nm); else v[0] = 0;
            snprintf(buf, bufN, GRV_POT_FMT " %-9s %s", GRV_POT_NUM(k), kN[k], v);
        } else {
            pyFmt(k, v, sizeof v, &nm);
            const char* nmK = pySnd == 0 ? kPyRyName[k] : pyIsMetal(sp) ? kMtParamName[(pySnd - 1) % MT_PAGES][k] : (k == 3 ? "-" : kDxDrPar[k]);
            snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), nmK, v);
        }
        oled.drawStr(0, kY + k * 8, buf);
    }
    s_potEnumN = 0;   // (pyFmt's potEnum() calls are for potLive's catch, not the drawing)
#ifdef GRVEP_HWV2
    oled.setFont(u8g2_font_4x6_tf);
    if (pyRec) { oled.drawRBox(0, 114, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(3, 120, "REC"); oled.setDrawColor(1); }
    oled.drawStr(26, 120, "B3 RYTHME  F4 BANQUE");
#endif
    for (int c = 0; c < 8; c++) colRect(0, lTop + c * lH, 128, lH, (bank + c) == sp ? GC_WHITE : kDxCol[c]);   // (the picked one white)
    colRect(0, infoY, 82, 20, kDxCol[sp & 7]);
    colRect(82, infoY, 46, 12, pySnd == 0 ? GC_TEAL : pyIsMetal(sp) ? GC_SAND : GC_ORANGE);
    for (int k = 0; k < 4; k++) colRect(0, kY - 7 + k * 8, 128, 8, GC_POT(k));
    if (pyRec) colRect(0, 113, 24, 8, GC_RED);
    colRect(24, 113, 104, 8, GC_GREY);
}
static bool pyPadUsed(uint8_t pad) {
    for (int s = 0; s < pyLenOf(pad); s++) if (pyOn(pyCur, pad, (uint8_t)s)) return true;
    return false;
}
static void pyLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= KBD_GRID_IDX) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        if (!pyMem) { leds[li] = CHSV(0, 0, 0); continue; }
        const uint8_t col7 = (uint8_t)(KBD_COLS - 1 - c), pad = (uint8_t)((pySel & PY_MT) + col7), hue = (uint8_t)((pad & 7) * 32);
        if (r >= 2) {
            const uint8_t step = (uint8_t)(pyPage * 8 + (r == 3 ? 0 : 8) + col7), ph = (uint8_t)((pySel & 7) * 32);
            if (step >= pyLen()) { leds[li] = CHSV(0, 0, 0); continue; }
            const bool on = pyOn(pyCur, pySel, step), cur = drum2Playing && pyRun && step == pyPlayed[pySel];
            const uint8_t a = on ? pyAlt(pyCur, pySel, step) : 0;
            if (keyState[r][c])  leds[li] = CHSV(ph, 200, 255);
            else if (cur && on)  leds[li] = CHSV(0, 0, 255);
            else if (on && pyHasLock(pyCur, pySel, step)) leds[li] = CHSV(0, 0, 150);
            else if (on && a)    leds[li] = CHSV(kDxAltHue[a], 240, 140);
            else if (cur)        leds[li] = CHSV(ph, 255, 80);
            else if (on)         leds[li] = CHSV(ph, 240, 140);
            else                 leds[li] = CHSV(ph, 220, 10);
        } else if (r == 1) {
            const uint8_t a = pyMem->arm[pad] & 3;
            if (keyState[r][c]) leds[li] = CHSV(kDxAltHue[a], 200, 255);
            else if (pyMem->mute[pad]) leds[li] = CHSV(0, 255, 30);
            else leds[li] = CHSV(kDxAltHue[a], a ? 230 : 120, pad == pySel ? 140 : 40);
        } else {
            if (keyState[r][c] || now - pyFlashMs[pad] < 80) leds[li] = CHSV(hue, 180, 255);
            else if (pyMem->mute[pad]) leds[li] = CHSV(0, 255, 20);
            else if (pad == pySel) leds[li] = CHSV(hue, 200, 120);
            else if (pyPadUsed(pad)) leds[li] = CHSV(hue, 220, 70); // (70, not 40: FastLED squares the value on the board, 40 -> 6 on one channel for a pure hue (pads 1 / 7 / 11) but 3 + 3 for the others: those three stood out, 2026-12-23)
            else                   leds[li] = CHSV(0, 0, 0);
        }
    }
}
// The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 its length, 4 its base (kPyRate's index),
// 5 its alteration (ALTERATION, 0..3; DECALAGE until 2026-12-18), 6 the sound's page (0 RYTHME), 7 hits since the start, 8 the keys' page (1-based), 9 REC, 10 the picked drum's hits
// (counted per drum), 11 the picked drum's step playing (1-based)
uint32_t simtPoly(int k) {
    if (!pyMem) pyEnsure();
    if (!pyMem) return 0;
    switch (k) {
        case 0: return pyCur + 1u;
        case 1: return pySel + 1u;
        case 2: return (uint32_t)pyEucCount(pyCur, pySel);
        case 3: return pyLen();
        case 4: return pyMem->rate[pyCur][pySel];
        case 5: return pyMem->arm[pySel] & 3u;
        case 6: return pySnd;
        case 7: return pyHits;
        case 8: return pyPage + 1u;
        case 9: return pyRec ? 1u : 0u;
        case 10: return pyHitsOf[pySel];
        case 11: return pyPlayed[pySel] + 1u;
    }
    return 0;
}

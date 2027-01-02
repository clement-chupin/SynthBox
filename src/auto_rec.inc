// ==================== AUTOMATION: PLAY held + a knob (2026-12-03) ====================
// The owner: "je veux que le bouton play soit en réalité un bouton rec d'automation [...] en maintenant ce bouton, et en modifiant
// n'importe quel paramètre, ça enregistre la modification du paramètre et ça le fasse tourner en boucle. Comme un genre de LFO, mais
// manuel. Un double-clic sur ce bouton annulera le LFO en question". Picked: the loop on the tempo (how long PLAY was held, rounded up to the beat (16 at most; 1, 2 or 4 bars until 2026-12-04),
// the automation stays on its parameter (its mode, pad, page: it plays on in the background, as MOD), a double click removes
// the last one.
//
// A lane = one knob (K1..K4: pots[3..6]) in one context: the mode and what picks the parameter there (the pad / part / page / FX open /
// step held), a snapshot of those globals (AutoCtx). Recorded at 32 points a bar while PLAY is held: the parameter's place in its range
// (potLive()'s norm) where the mode has one ("abs": replayed by steering it back to the curve, so it never drifts), else the knob's turns
// ("rel": replayed as the same turns, the loop's sum taken back at its wrap). Replayed by modePotsDispatch() with the lane's context set
// for the call (the screen's and the user's state restored after; no popup meanwhile: g_autoReplay).
#define AUTO_LANES 8
#define AUTO_BINS_BAR 32
#define AUTO_BINS (AUTO_BINS_BAR * 4)   // (16 beats at most)
#define AUTO_BINS_BEAT (AUTO_BINS_BAR / 4)
#define AUTO_SEL 24
struct AutoCtx {
    AppMode mode; OverlayType ov; uint8_t fx, fm;
    uint8_t dxSel_, dxPage_, dxSnd_; uint64_t dxHeld_, dxHeldEdit_;
    uint8_t pySel_, pyPage_, pySnd_; uint64_t pyHeld_, pyHeldEdit_;
    uint8_t srSel_, srPage_;
    uint8_t ss2Sel_; int8_t d2Sel_, d2Held_; bool d2HeldEdit_;
    // RACK (2026-12-15, the owner: "quand je fais une automation d'un paramètre pour un module, ça affecte les potards au global et pas le
    // paramètre du module en question"): the module by its id (stable while it exists: inserting / deleting others moves its column), its
    // page, LIER; the cursor's row / column for the FM / STRINGS cell and the "+" cells
    int8_t rkRow_, rkCol_; uint8_t rkPage_, rkId_; bool rkLink_;
    // every other mode's (2027-01-01, the owner: "si j'automatise un K1-4 d'une page spécifique de paramètres, je veux que ce soit le
    // paramètre spécifique qui soit automatisé, et pas le K1-4 (constaté dans ONDE)"): autoSelAt()'s bytes; the FX cell's page
    uint8_t fxPage_, sel_[AUTO_SEL];
};
// What picks a knob's parameter in a mode: its module, page, pad... **A mode whose K1-K4 change meaning has its variables here** (and in
// autoCtxSame()). The i-th one and its size, nullptr past the last.
static void* autoSelAt(AppMode m, int i, int& n) {
    n = 1;
#define AS(k, v) if (i == k) { n = (int)sizeof(v); return (void*)&(v); }
    switch (m) {
        case MODE_ONDE:   AS(0, odMod) break;
        case MODE_SERUM:  AS(0, seCell) AS(1, sePg) break;
        case MODE_ACOU:   AS(0, dx2::dxSel) AS(1, dx2::dxSnd) AS(2, dx2::dxPage) AS(3, dx2::dxHeld) AS(4, dx2::dxHeldEdit) break;
        case MODE_MPC:    AS(0, mpSel) AS(1, mpPage) AS(2, mpSnd) AS(3, mpDrSide) if (mpMem) AS(4, mpMem->bank) break;
        case MODE_MPC2:   AS(0, dx2::mpSel) AS(1, dx2::mpPage) AS(2, dx2::mpSnd) AS(3, dx2::mpDrSide) if (dx2::mpMem) AS(4, dx2::mpMem->bank) break;
        case MODE_SLICER: AS(0, slAlgo) AS(1, slgPage) AS(2, slSel) break;
        case MODE_GENE:   AS(0, gePage) break;
        case MODE_MICRO:  AS(0, s_micPage) AS(1, s_micSel) break;
        case MODE_GRAIN:  AS(0, grAlt) break;
        case MODE_LIGNES: AS(0, s_ln.sel) AS(1, s_lnMix) if (i >= 2 && i < 2 + LN_CELLS) return &s_ln.cell[i - 2].page; break;
        case MODE_RACK:   AS(0, mpSel) AS(1, mpDrSide) break;   // (an MP module's drum)
        default: break;
    }
#undef AS
    return nullptr;
}
static void autoSelGet(AppMode m, uint8_t* b) {
    memset(b, 0, AUTO_SEL);
    int n, o = 0;
    for (int i = 0; void* p = autoSelAt(m, i, n); i++) { if (o + n > AUTO_SEL) return; memcpy(b + o, p, n); o += n; }
}
static bool autoSelPut(AppMode m, const uint8_t* b) {   // true: something moved
    int n, o = 0; bool ch = false;
    for (int i = 0; void* p = autoSelAt(m, i, n); i++) { if (o + n > AUTO_SEL) break; if (memcmp(p, b + o, n)) { memcpy(p, b + o, n); ch = true; } o += n; }
    return ch;
}
static bool autoSelSame(AppMode m, const uint8_t* a, const uint8_t* b) {
    switch (m) {
        case MODE_ACOU:   return !memcmp(a, b, 2) && !memcmp(a + 3, b + 3, sizeof(uint64_t));   // (not the steps' page shown, nor what was edited)
        case MODE_MPC: case MODE_MPC2:
            return a[1] == b[1] && (a[1] == 0 || (a[0] == b[0] && a[4] == b[4] && (a[1] != MP_PG_DRUM || (a[2] == b[2] && a[3] == b[3]))));
        case MODE_SLICER: return a[0] == b[0] && (a[0] == 2 ? a[1] == b[1] : a[0] == 1 || a[2] == b[2]);
        case MODE_MICRO:  return a[0] == b[0] && (a[0] == 1 || a[1] == b[1]);
        case MODE_LIGNES: return a[1] == b[1] && (a[1] || (a[0] == b[0] && a[2 + a[0] % LN_CELLS] == b[2 + b[0] % LN_CELLS]));
        default:          return !memcmp(a, b, AUTO_SEL);
    }
}
struct AutoLane {
    bool used, abs, rec;
    uint8_t k, beats;
    AutoCtx ctx;
    int16_t first, last;          // recording: the first / last bin written (-1: none yet)
    float pos;                    // the playhead, in bins (0 .. beats * AUTO_BINS_BEAT)
    float sum;                    // rel: the loop's total turn
    uint32_t order;               // its age (the double click removes the newest)
    float v[AUTO_BINS];           // abs: the norm a bin; rel: the turn a bin
};
static AutoLane* s_auto = nullptr;   // PSRAM (smpBigAlloc), at the first recording
static bool     s_autoRecOn = false;
static float    s_autoRecPos = 0.0f;      // the bins since PLAY went down
static uint32_t s_autoOrder = 0;

static void autoCtxGet(AutoCtx& c) {
    c.mode = currentMode; c.ov = s_overlay; c.fx = fxSelected; c.fm = fmEd;
    c.dxSel_ = dxSel; c.dxPage_ = dxPage; c.dxSnd_ = dxSnd; c.dxHeld_ = dxHeld; c.dxHeldEdit_ = dxHeldEdit;
    c.pySel_ = pySel; c.pyPage_ = pyPage; c.pySnd_ = pySnd; c.pyHeld_ = pyHeld; c.pyHeldEdit_ = pyHeldEdit;
    c.srSel_ = srSel; c.srPage_ = srPage;
    c.ss2Sel_ = ss2SelSlot; c.d2Sel_ = drum2SelPad; c.d2Held_ = drum2Held; c.d2HeldEdit_ = drum2HeldEdit;
    c.fxPage_ = fxSelected < FX_GRID ? g_fxCell[fxSelected].page : 0;
    autoSelGet(currentMode, c.sel_);
    c.rkRow_ = rackRow; c.rkCol_ = rackCol; c.rkPage_ = rackPage; c.rkLink_ = rackLinking; c.rkId_ = 0;
    if (const rack_t* r = audioRack()) { const int sl = rackSelSlot(r); if (sl != RACK_NONE) c.rkId_ = r->slot[sl].id; }
}
static void autoCtxSet(const AutoCtx& c) {
    currentMode = c.mode; s_overlay = c.ov; fxSelected = c.fx; fmEd = c.fm;
    dxSel = c.dxSel_; dxPage = c.dxPage_; dxSnd = c.dxSnd_; dxHeld = c.dxHeld_; dxHeldEdit = c.dxHeldEdit_;
    pySel = c.pySel_; pyPage = c.pyPage_; pySnd = c.pySnd_; pyHeld = c.pyHeld_; pyHeldEdit = c.pyHeldEdit_;
    srSel = c.srSel_; srPage = c.srPage_;
    ss2SelSlot = c.ss2Sel_; drum2SelPad = c.d2Sel_; drum2Held = c.d2Held_; drum2HeldEdit = c.d2HeldEdit_;
    rackRow = c.rkRow_; rackCol = c.rkCol_; rackPage = c.rkPage_; rackLinking = c.rkLink_;
    const rack_t* r = audioRack();
    if (r && c.rkId_) {   // the module where it is now; gone: the row's "+" cell (nothing edited)
        const int at = rack_find(r, c.rkId_);
        if (at >= 0 && at != RACK_NONE) {
            int sl[RACK_MAX]; const int n = rackRowSlots(r, r->slot[at].row, sl);
            rackRow = (int8_t)r->slot[at].row;
            for (int j = 0; j < n; j++) if (sl[j] == at) rackCol = (int8_t)j;
        } else { int sl[RACK_MAX]; rackCol = (int8_t)rackRowSlots(r, rackRow, sl); }
    }
}
// The same parameter: the same mode, overlay, FX / track, and what picks it in that mode (a held step: its own p-lock).
static bool autoCtxSame(const AutoCtx& a, const AutoCtx& b) {
    if (a.mode != b.mode || a.ov != b.ov) return false;
    if (a.ov == OVERLAY_FX || a.ov == OVERLAY_FX_MOD) return a.fx == b.fx && a.fxPage_ == b.fxPage_;
    switch (a.mode) {
        case MODE_DRUMS2:  return a.dxSel_ == b.dxSel_ && a.dxSnd_ == b.dxSnd_ && a.dxHeld_ == b.dxHeld_;
        case MODE_POLYR:   return a.pySel_ == b.pySel_ && a.pySnd_ == b.pySnd_ && a.pyHeld_ == b.pyHeld_;
        case MODE_SIREN:   return a.srSel_ == b.srSel_ && a.srPage_ == b.srPage_;
        case MODE_SS2:     return a.ss2Sel_ == b.ss2Sel_;
        case MODE_DRUM2:   return a.d2Sel_ == b.d2Sel_ && a.d2Held_ == b.d2Held_;
        case MODE_FELUCA:  return a.fm == b.fm;
        case MODE_RACK:    return a.rkId_ == b.rkId_ && a.rkPage_ == b.rkPage_ && a.rkLink_ == b.rkLink_ &&
                                  (a.rkId_ || (a.rkRow_ == b.rkRow_ && a.rkCol_ == b.rkCol_));
        default:           return autoSelSame(a.mode, a.sel_, b.sel_);
    }
}
// The knob k's place in its range in the current context, or -1 (the mode shows none: the lane records the turns).
static float autoNorm(int k) {
    char s[24]; float nm = -1.0f;
    if (!potLive(k, s, sizeof s, &nm) || nm < 0.0f) return -1.0f;
    return constrain(nm, 0.0f, 1.0f);
}
static uint8_t autoCount() { uint8_t n = 0; if (s_auto) for (int i = 0; i < AUTO_LANES; i++) n += s_auto[i].used; return n; }
uint32_t simtAuto(int what) {   // the runner's auto*: 0 the lanes, 1 recording, 2 the newest's beats, 3 its kind (1 abs, 2 rel)
    if (what == 0) return autoCount();
    if (what == 1) return s_autoRecOn ? 1u : 0u;
    if (what == 8) return (uint32_t)lroundf(dxJoyTune * 10.0f + 1000.0f);   // DRUMS's joystick pitch: 1000 + tenths of a semitone
    if (what == 9) return (uint32_t)lroundf(dxJoyDecay * 1000.0f);         // ... its burst's rate (hits a beat) x 1000
    if (what >= 4 && what <= 7) { const float n = autoNorm(what - 4); return n < 0.0f ? 0u : (uint32_t)lroundf(n * 1000.0f); }   // K1..K4's norm x 1000
    int nw = -1;
    if (s_auto) for (int i = 0; i < AUTO_LANES; i++) if (s_auto[i].used && (nw < 0 || s_auto[i].order > s_auto[nw].order)) nw = i;
    if (nw < 0) return 0;
    return what == 2 ? s_auto[nw].beats : (s_auto[nw].abs ? 1u : 2u);
}
static void autoRemoveNewest() {
    int nw = -1;
    if (s_auto) for (int i = 0; i < AUTO_LANES; i++) if (s_auto[i].used && !s_auto[i].rec && (nw < 0 || s_auto[i].order > s_auto[nw].order)) nw = i;
    if (nw < 0) { msgShow("AUTOMATION", "AUCUNE"); return; }
    s_auto[nw].used = false;
    char b[24]; snprintf(b, sizeof b, "EFFACEE (%d RESTE%s)", autoCount(), autoCount() > 1 ? "NT" : "");
    msgShow("AUTOMATION", b);
}
static void autoRecStart() {
    if (!s_auto) { s_auto = (AutoLane*)audioModeMem(sizeof(AutoLane) * AUTO_LANES); if (s_auto) memset(s_auto, 0, sizeof(AutoLane) * AUTO_LANES); }
    if (!s_auto) { msgShow("AUTOMATION", "PAS DE MEMOIRE"); return; }
    s_autoRecOn = true; s_autoRecPos = 0.0f;
    msgShow("AUTOMATION REC", "TOURNE UN POTARD");
}
static void autoRecStop() {
    s_autoRecOn = false;
    if (!s_auto) return;
    // the hold rounded up to the next beat (2026-12-04, the owner: "si jamais j'enregistre sur 8.1 tempo, ça comptera 16 temps [...] je veux
    // arrondir au temps supérieur, donc simplement 9 tempo, le décalage créé n'est pas un problème"; it was 1, 2 or 4 bars)
    const int used = (int)ceilf(s_autoRecPos / AUTO_BINS_BEAT - 0.02f);
    const uint8_t beats = (uint8_t)(used < 1 ? 1 : used > AUTO_BINS / AUTO_BINS_BEAT ? AUTO_BINS / AUTO_BINS_BEAT : used);
    int made = 0;
    for (int i = 0; i < AUTO_LANES; i++) {
        AutoLane& L = s_auto[i];
        if (!L.used || !L.rec) continue;
        L.rec = false; L.beats = beats;
        const int nb = beats * AUTO_BINS_BEAT;
        if (L.first < 0) { L.used = false; continue; }
        if (L.abs) {   // before the first touch / after the last: held (the joystick: at its centre before)
            for (int b = 0; b < L.first; b++) L.v[b] = L.k >= 4 ? 0.0f : L.v[L.first];
            for (int b = L.last + 1; b < nb; b++) L.v[b] = L.v[L.last];
        }
        L.sum = 0.0f;
        if (!L.abs) for (int b = 0; b < nb; b++) L.sum += L.v[b];
        L.pos = fmodf(s_autoRecPos, (float)nb);
        made++;
    }
    if (made) { char b[24]; snprintf(b, sizeof b, "%d TEMPS EN BOUCLE", beats); msgShow("AUTOMATION", b); }
}
// A knob turned while PLAY is held: its lane (this context), new or recorded again.
static void autoRecKnob(int k, float delta) {
    AutoCtx c; autoCtxGet(c);
    int li = -1;
    for (int i = 0; i < AUTO_LANES; i++) if (s_auto[i].used && s_auto[i].k == k && autoCtxSame(s_auto[i].ctx, c)) {
        if (s_auto[i].rec) { li = i; break; }
        s_auto[i].used = false;   // recorded again: the new one replaces it
    }
    const int bin = (int)s_autoRecPos;
    if (bin >= AUTO_BINS) return;   // (16 beats at most)
    if (li < 0) {
        for (int i = 0; i < AUTO_LANES; i++) if (!s_auto[i].used) { li = i; break; }
        if (li < 0) { msgShow("AUTOMATION", "8 AU MAXIMUM"); return; }
        AutoLane& L = s_auto[li];
        memset(&L, 0, sizeof L);
        L.used = L.rec = true; L.k = (uint8_t)k; L.ctx = c; L.first = L.last = -1; L.order = ++s_autoOrder;
        L.abs = autoNorm(k) >= 0.0f;
    }
    AutoLane& L = s_auto[li];
    if (L.abs) {
        const float n = autoNorm(k);
        if (n < 0.0f) return;
        if (L.last >= 0) for (int b = L.last + 1; b < bin; b++) L.v[b] = L.v[L.last];   // (the knob still meanwhile: held)
        L.v[bin] = n;
    } else L.v[bin] += delta;
    if (L.first < 0) L.first = (int16_t)bin;
    L.last = (int16_t)max<int>(L.last, bin);
}
// DRUMS's joystick alone (METAL's until the drum modes merged; the owner, 2026-12-03: "je veux que le rec automation marche aussi avec la modulation du joystick en mode metal"):
// a lane for JX (k 4) and one for JY (k 5), the stick's place (-1..1) each bin, recorded from its first move off the centre.
static void autoRecJoy() {
    if (currentMode != MODE_DRUMS2 || menuOpen || s_overlay != OVERLAY_NONE || fm1ClearAsk) return;
    for (int b = 0; b < 4; b++) if (g_physHeld[b]) return;   // (a button held: the joystick navigates)
    const int bin = (int)s_autoRecPos;
    if (bin >= AUTO_BINS) return;
    for (int a = 0; a < 2; a++) {
        const float j = constrain((a ? cachedJoyY : cachedJoyX) / 64.0f, -1.0f, 1.0f);
        int li = -1;
        for (int i = 0; i < AUTO_LANES; i++) if (s_auto[i].used && s_auto[i].k == 4 + a && s_auto[i].ctx.mode == MODE_DRUMS2) {
            if (s_auto[i].rec) { li = i; break; }
            if (fabsf(j) > 0.1f) s_auto[i].used = false;   // recorded again: the new one replaces it
        }
        if (li < 0) {
            if (fabsf(j) <= 0.1f) continue;
            for (int i = 0; i < AUTO_LANES; i++) if (!s_auto[i].used) { li = i; break; }
            if (li < 0) { msgShow("AUTOMATION", "8 AU MAXIMUM"); return; }
            AutoLane& L = s_auto[li];
            memset(&L, 0, sizeof L);
            L.used = L.rec = L.abs = true; L.k = (uint8_t)(4 + a); autoCtxGet(L.ctx); L.first = L.last = -1; L.order = ++s_autoOrder;
        }
        AutoLane& L = s_auto[li];
        if (L.last >= 0) for (int b = L.last + 1; b < bin; b++) L.v[b] = L.v[L.last];
        L.v[bin] = j;
        if (L.first < 0) L.first = (int16_t)bin;
        L.last = (int16_t)max<int>(L.last, bin);
    }
}
// One turn of knob k through the lane's mode, its context set for the call (everything restored after).
static void autoApply(const AutoLane& L, float delta, bool steer) {
    AutoCtx save; autoCtxGet(save);
    const bool menuWas = menuOpen;
    float rd[7]; for (int i = 0; i < 7; i++) { rd[i] = pots[i].rawDelta; pots[i].rawDelta = 0.0f; }
    // (the joystick out of it: modePotsDispatch() also reads it (FM1's patterns, pages, length): a lane of FM1 replaying while the stick
    // moved the menu changed FM1's patterns, the owner, 2026-12-03: "si j'active un pattern dans FM1 et que je me balade dans les menus
    // avec le joystick après, ça modifie les patternes")
    // (in its own mode, the menu closed, the stick is the user's there anyway: kept, or the FM1 bend held would be cancelled each pass)
    const int jxSave = cachedJoyX, jySave = cachedJoyY;
    if (menuWas || save.mode != L.ctx.mode) cachedJoyX = cachedJoyY = 0;
    g_autoReplay = true;
    menuOpen = false;
    // the lane's mode's own selection and its FX cell's page, what the user has there given back after (the page's values shown keep their
    // fraction: an enum turned slowly still steps)
    uint8_t selWas[AUTO_SEL]; autoSelGet(L.ctx.mode, selWas);
    float lnWas[4], lnMWas[4]; memcpy(lnWas, s_lnKn, sizeof lnWas); memcpy(lnMWas, s_lnMixKn, sizeof lnMWas);
    const bool selMoved = autoSelPut(L.ctx.mode, L.ctx.sel_);
    if (selMoved && L.ctx.mode == MODE_LIGNES) lnLoadKnobs();
    const bool fxl = L.ctx.ov == OVERLAY_FX && L.ctx.fx < FX_GRID;
    const uint8_t fxPgWas = fxl ? g_fxCell[L.ctx.fx].page : 0;
    float fxWas[4] = {};
    const bool fxMoved = fxl && fxPgWas != L.ctx.fxPage_ && L.ctx.fxPage_ < fxCellPages(L.ctx.fx);
    if (fxMoved) { memcpy(fxWas, fxList[L.ctx.fx].params, sizeof fxWas); g_fxCell[L.ctx.fx].page = L.ctx.fxPage_; fxCellLoadPage(L.ctx.fx); }
    autoCtxSet(L.ctx);
    if (steer) {   // abs: the way back to the curve, from where the parameter is now
        const float n = autoNorm(L.k);
        s_potEnumN = 0;
        { char s[24]; float nm; potLive(L.k, s, sizeof s, &nm); }
        const uint8_t en = s_potEnumN;
        delta = n < 0.0f ? 0.0f : delta - n;
        if (fabsf(delta) < (en > 1 ? 0.5f / (en - 1) : 0.002f)) delta = 0.0f;
    }
    if (delta != 0.0f) {
        pots[3 + L.k].rawDelta = delta;
        if (s_overlay == OVERLAY_FX_MOD) { /* (FX > LFO's own pots: not automated) */ }
        else modePotsDispatch();
    }
    if (fxMoved) { g_fxCell[L.ctx.fx].page = fxPgWas; fxCellLoadPage(L.ctx.fx); memcpy(fxList[L.ctx.fx].params, fxWas, sizeof fxWas); }
    if (selMoved) {
        autoSelPut(L.ctx.mode, selWas);
        if (L.ctx.mode == MODE_LIGNES) { lnLoadKnobs(); memcpy(s_lnKn, lnWas, sizeof lnWas); memcpy(s_lnMixKn, lnMWas, sizeof lnMWas); }
    }
    autoCtxSet(save);
    menuOpen = menuWas;
    g_autoReplay = false;
    cachedJoyX = jxSave; cachedJoyY = jySave;
    for (int i = 0; i < 7; i++) pots[i].rawDelta = rd[i];
}
// Each loop() pass after the mode's pots: PLAY (HWV2's button) held = recording, a double click = the newest removed; the lanes replayed.
static void autoTick() {
    static uint32_t lastMs = 0, upAt = 0;
    static bool was = false;
    const uint32_t now = millis();
    const float dt = lastMs ? (float)min<uint32_t>(now - lastMs, 100u) : 0.0f;
    lastMs = now;
    const float binPerMs = bpmF() / 60000.0f * (AUTO_BINS_BAR / 4.0f);   // (4 beats a bar)
#ifdef GRVEP_HWV2
    const bool held = hwv2ButtonHeld(0);
#else
    const bool held = false;   // (the first board has no PLAY button of its own)
#endif
    if (held && !was) {
        if (upAt && now - upAt < 350) { autoRemoveNewest(); upAt = 0; }   // a double click
        else autoRecStart();
    }
    if (!held && was) { if (s_autoRecOn) autoRecStop(); upAt = now; }
    was = held;
    if (!s_auto) return;
    if (s_autoRecOn) {
        s_autoRecPos += dt * binPerMs;
        if (!menuOpen) for (int k = 0; k < 4; k++) if (fabsf(pots[3 + k].rawDelta) > 0.00001f) autoRecKnob(k, pots[3 + k].rawDelta);
        autoRecJoy();
    }
    static bool joyWas[2] = {};
    g_autoJoyOn[0] = g_autoJoyOn[1] = false;
    for (int i = 0; i < AUTO_LANES; i++) {
        AutoLane& L = s_auto[i];
        if (!L.used || L.rec || !L.beats) continue;
        const float nb = (float)(L.beats * AUTO_BINS_BEAT);
        const float p0 = L.pos, p1 = p0 + dt * binPerMs;
        if (L.abs) {
            const float p = fmodf(p1, nb);
            const int b0 = (int)p, b1 = (b0 + 1) % (int)nb;
            const float f = p - (float)b0;
            const float v = L.v[b0] + (L.v[b1] - L.v[b0]) * f;
            if (L.k >= 4) { g_autoJoyVal[L.k - 4] = v; g_autoJoyOn[L.k - 4] = true; }   // METAL's joystick (applied below)
            else autoApply(L, v, true);
            L.pos = p;
        } else {   // the turns of the bins crossed; at the wrap, the loop's total back
            float d = 0.0f;
            for (int b = (int)p0 + 1; b <= (int)p1; b++) {
                const int bb = b % (int)nb;
                if (bb == 0) d -= L.sum;
                d += L.v[bb];
            }
            if (d != 0.0f) autoApply(L, d, false);
            L.pos = fmodf(p1, nb);
        }
    }
    // DRUMS's joystick: its dxTick() reads it while DRUMS is shown; elsewhere (its sequencer in the background) applied here, the centre
    // again once its automation is gone
    if (currentMode != MODE_DRUMS2 && (g_autoJoyOn[0] || g_autoJoyOn[1] || joyWas[0] || joyWas[1]))
        dxJoySet(g_autoJoyOn[0] ? g_autoJoyVal[0] : 0.0f, g_autoJoyOn[1] ? -g_autoJoyVal[1] : 0.0f);
    joyWas[0] = g_autoJoyOn[0]; joyWas[1] = g_autoJoyOn[1];
}

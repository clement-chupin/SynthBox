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
struct AutoCtx {
    AppMode mode; OverlayType ov; uint8_t fx, fm;
    uint8_t mtSel_, mtPage_; uint16_t mtHeld_, mtHeldEdit_;
    uint8_t mcSel_, mcPage_, srSel_, srPage_;
    uint8_t trSel_; int8_t trHeld_; uint64_t trHeldSet_; bool trHeldEdit_;
    uint8_t tgSel_; int8_t tgHeld_; bool tgHeldEdit_;
    uint8_t alSel_; int8_t alHeld_; bool alHeldEdit_;
    uint8_t ss2Sel_; int8_t d2Sel_, d2Held_; bool d2HeldEdit_;
};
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
    c.mtSel_ = mtSel; c.mtPage_ = mtPage; c.mtHeld_ = mtHeld; c.mtHeldEdit_ = mtHeldEdit;
    c.mcSel_ = mcSel; c.mcPage_ = mcPage; c.srSel_ = srSel; c.srPage_ = srPage;
    c.trSel_ = trSel; c.trHeld_ = trHeld; c.trHeldSet_ = trHeldSet; c.trHeldEdit_ = trHeldEdit;
    c.tgSel_ = tgSel; c.tgHeld_ = tgHeld; c.tgHeldEdit_ = tgHeldEdit;
    c.alSel_ = alSel; c.alHeld_ = alHeld; c.alHeldEdit_ = alHeldEdit;
    c.ss2Sel_ = ss2SelSlot; c.d2Sel_ = drum2SelPad; c.d2Held_ = drum2Held; c.d2HeldEdit_ = drum2HeldEdit;
}
static void autoCtxSet(const AutoCtx& c) {
    currentMode = c.mode; s_overlay = c.ov; fxSelected = c.fx; fmEd = c.fm;
    mtSel = c.mtSel_; mtPage = c.mtPage_; mtHeld = c.mtHeld_; mtHeldEdit = c.mtHeldEdit_;
    mcSel = c.mcSel_; mcPage = c.mcPage_; srSel = c.srSel_; srPage = c.srPage_;
    trSel = c.trSel_; trHeld = c.trHeld_; trHeldSet = c.trHeldSet_; trHeldEdit = c.trHeldEdit_;
    tgSel = c.tgSel_; tgHeld = c.tgHeld_; tgHeldEdit = c.tgHeldEdit_;
    alSel = c.alSel_; alHeld = c.alHeld_; alHeldEdit = c.alHeldEdit_;
    ss2SelSlot = c.ss2Sel_; drum2SelPad = c.d2Sel_; drum2Held = c.d2Held_; drum2HeldEdit = c.d2HeldEdit_;
}
// The same parameter: the same mode, overlay, FX / track, and what picks it in that mode (a held step: its own p-lock).
static bool autoCtxSame(const AutoCtx& a, const AutoCtx& b) {
    if (a.mode != b.mode || a.ov != b.ov) return false;
    if (a.ov == OVERLAY_FX || a.ov == OVERLAY_FX_MOD) return a.fx == b.fx;
    switch (a.mode) {
        case MODE_METAL:   return a.mtSel_ == b.mtSel_ && a.mtPage_ == b.mtPage_ && a.mtHeld_ == b.mtHeld_;
        case MODE_MACHINE: return a.mcSel_ == b.mcSel_ && a.mcPage_ == b.mcPage_;
        case MODE_SIREN:   return a.srSel_ == b.srSel_ && a.srPage_ == b.srPage_;
        case MODE_TRIBE:   return a.trSel_ == b.trSel_ && a.trHeld_ == b.trHeld_;
        case MODE_TRIG:    return a.tgSel_ == b.tgSel_ && a.tgHeld_ == b.tgHeld_;
        case MODE_ALEA:    return a.alSel_ == b.alSel_ && a.alHeld_ == b.alHeld_;
        case MODE_SS2:     return a.ss2Sel_ == b.ss2Sel_;
        case MODE_DRUM2:   return a.d2Sel_ == b.d2Sel_ && a.d2Held_ == b.d2Held_;
        case MODE_FELUCA:  return a.fm == b.fm;
        default:           return true;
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
    if (what == 8) return (uint32_t)lroundf(mtJoyTune * 10.0f + 1000.0f);   // METAL's joystick pitch: 1000 + tenths of a semitone
    if (what == 9) return (uint32_t)lroundf(mtJoyDecay * 1000.0f);         // ... its length factor x 1000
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
// METAL's joystick alone (the owner, 2026-12-03: "je veux que le rec automation marche aussi avec la modulation du joystick en mode metal"):
// a lane for JX (k 4) and one for JY (k 5), the stick's place (-1..1) each bin, recorded from its first move off the centre.
static void autoRecJoy() {
    if (currentMode != MODE_METAL || menuOpen || s_overlay != OVERLAY_NONE || fm1ClearAsk) return;
    for (int b = 0; b < 4; b++) if (g_physHeld[b]) return;   // (a button held: the joystick navigates)
    const int bin = (int)s_autoRecPos;
    if (bin >= AUTO_BINS) return;
    for (int a = 0; a < 2; a++) {
        const float j = constrain((a ? cachedJoyY : cachedJoyX) / 64.0f, -1.0f, 1.0f);
        int li = -1;
        for (int i = 0; i < AUTO_LANES; i++) if (s_auto[i].used && s_auto[i].k == 4 + a && s_auto[i].ctx.mode == MODE_METAL) {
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
    // METAL's joystick: its mtTick() reads it while METAL is shown; elsewhere (its sequencer in the background) applied here, the centre
    // again once its automation is gone
    if (currentMode != MODE_METAL && (g_autoJoyOn[0] || g_autoJoyOn[1] || joyWas[0] || joyWas[1]))
        mtJoySet(g_autoJoyOn[0] ? g_autoJoyVal[0] : 0.0f, g_autoJoyOn[1] ? g_autoJoyVal[1] : 0.0f);
    joyWas[0] = g_autoJoyOn[0]; joyWas[1] = g_autoJoyOn[1];
}

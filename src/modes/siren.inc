// MODE_SIREN: a dub siren played like DRUMS (2026-11-27, the owner: "un SIREN, qui serait comme un drums, mais avec des FX
// avec delay et reverb, le but est d'avoir une siren de dub"). A mode of src/modes/ (proposition 05): its state and its
// hooks (kModes[], mode_table.inc); the sound is audio_engine.cpp's "SIREN" section (4 voices, the bus's own delay and
// reverb, MIX_SIREN).
//
// 16 pads (rows 0-1, 2026-11-27: the mutes' row became 8 more sirens, the owner: "retirer la ligne de mute pour rajouter
// 8 autres sirènes"; held = the siren sounds, released = its release and its pitch drop), rows 2-3 the picked
// pad's 16 steps (row 3 = 1-8, as DRUMS); a step triggers its pad for the pad's LONG (steps). 8 patterns on the shared
// clock (B4: the next one, B4 held + a pad: that one, at the bar's end while playing; B4 held + JX / JY down as the other
// sequencers), B2 REC (a pad played while playing is written on the nearest step). P2 = the page: SON (NOTE ONDE LONG
// NIVEAU), LFO (VITESSE PROF FORME MONTEE), ENV (ATTAQUE RELACHE CHUTE ENVOI: the release's pitch drop, the delay send),
// DUB (TEMPS FEEDBACK TON REVERB: the bus's delay and reverb, every pad). The joystick alone: JX bends every voice
// (+-12), JY the LFOs' speed (up x4, down /4): the hand on the siren.

// ==================== SIREN STATE ====================
#define SR_PADS  16
#define SR_STEPS 64   // (16 until 2026-12-26, the owner: "régler les step jusqu'à 64 [...] 1-8 > 9-16 ... via B1, comme dans DRUMS")
#define SR_PATS  8
#define SR_VOICES 4
struct SrPad { char name[7]; SirenParams p; uint8_t len; };
struct SrMem {
    uint8_t on[SR_PATS][SR_PADS][SR_STEPS];
    SrPad   pad[SR_PADS];
    uint8_t plen[SR_PATS];                      // a pattern's length: 8, 16, 32 or 64 (main.cpp's seqLenChange(), BEAT's PAS)
};
static SrMem*  srMem = nullptr;                 // PSRAM, srEnsure()
static uint8_t srCur = 0, srSel = 0, srPage = 0;
static uint32_t srOrg = 0;                      // the shared clock's step (seqAbsStep()) where the pattern started (32 / 64 steps)
static uint8_t srSPg = 0;                       // the steps' page of 8 shown on the keys (B1, as DRUMS's dxPage)
static int8_t  srQueued = -1;
static bool    srRec = false;
static bool    srKeyHeld[SR_PADS] = {};         // a pad's key held (its gate)
static uint8_t srSeqLeft[SR_PADS] = {};         // a sequenced gate: steps left
static int8_t  srVoicePad[SR_VOICES] = {-1, -1, -1, -1};   // which pad each voice plays
static uint32_t srVoiceAge[SR_VOICES] = {};
static uint32_t srAgeNext = 1;
static uint32_t srFlashMs[SR_PADS] = {};
static float   srDlyMs = 375.0f, srFb = 0.55f, srTone = 0.45f, srRvb = 0.30f;   // DUB: the bus's
static float   srP2Acc = 0.0f;
static uint8_t srStepPlayed = 0;                // the step the shared clock played last (the screen, the LEDs)

static const char* const kSrPageName[4] = {"SON", "LFO", "ENV", "DUB"};
static const char* const kSrWaveName[4] = {"SINUS", "TRI", "SCIE", "CARRE"};
static const char* const kSrLfoName[6]  = {"SINUS", "TRI", "CARRE", "MONTE", "DESCEND", "HASARD"};
static const char* const kSrParamName[4][4] = {
    {"NOTE", "ONDE", "LONG", "NIVEAU"}, {"VITESSE", "PROF", "FORME", "MONTEE"},
    {"ATTAQUE", "RELACHE", "CHUTE", "ENVOI"}, {"TEMPS", "FEEDBACK", "TON", "REVERB"},
};

// The factory sirens: the classic sounds of the dub sirens (a rising whoop, a wail, a two-tone alarm, a laser, a riser,
// a falling bomb, bubbles, a slow space wobble).
static void srFactory(bool pats = true) {   // pats false: the 16 sounds only (F4 held, srResetPads())
    //                    name     note wave lfo  Hz    depth sweep  att   rel   drop  level send   len
    static const struct { const char* n; float note; uint8_t w, ls; float hz, dep, sw, at, rl, dr, lv, sd; uint8_t len; } F[SR_PADS] = {
        {"WHOOP",  72, 3, 3, 1.6f, 12, 0,   5, 600, 12, 0.8f, 0.5f, 4},
        {"WAIL",   67, 1, 0, 0.4f, 12, 0,  20, 900,  7, 0.9f, 0.5f, 8},
        {"ALARME", 76, 3, 2, 3.0f,  5, 0,   2, 300,  0, 0.7f, 0.4f, 2},
        {"LASER",  84, 2, 4, 7.0f, 24, 0,   1, 400, 24, 0.6f, 0.6f, 1},
        {"MONTEE", 60, 1, 0, 6.0f,  1, 12, 10, 800, 24, 0.8f, 0.5f, 8},
        {"BOMBE",  88, 0, 1, 0.2f,  2, -18, 5, 700, 12, 0.9f, 0.6f, 4},
        {"BULLES", 70, 0, 5, 9.0f, 12, 0,   2, 300,  0, 0.8f, 0.5f, 2},
        {"ESPACE", 55, 2, 1, 0.15f, 12, 0, 300, 2500, 5, 0.6f, 0.7f, 16},
        // the 2nd row (2026-11-27)
        {"POLICE", 69, 1, 2, 0.8f,  7, 0,   5, 500,  0, 0.8f, 0.4f, 8},
        {"SONAR",  79, 0, 0, 0.1f,  0, 0,   1, 1500, 2, 0.8f, 0.8f, 1},
        {"OVNI",   74, 0, 0, 12.0f, 3, 6,  50, 1200, 0, 0.8f, 0.6f, 8},
        {"ZAP",    96, 3, 4, 14.0f, 30, 0,  1, 150, 36, 0.6f, 0.5f, 1},
        {"RAFALE", 64, 3, 5, 16.0f, 7, 0,   1, 250,  0, 0.6f, 0.4f, 2},
        {"SIFFLE", 84, 0, 1, 5.0f, 0.5f, 4, 30, 700, 12, 0.8f, 0.5f, 4},
        {"GRONDE", 40, 2, 0, 0.3f,  5, 0, 100, 1500, 12, 0.9f, 0.5f, 8},
        {"CHUTE",  96, 1, 1, 4.0f,  2, -24, 2, 1200, 24, 0.8f, 0.6f, 8},
    };
    for (int i = 0; i < SR_PADS; i++) {
        SrPad& P = srMem->pad[i];
        snprintf(P.name, sizeof P.name, "%s", F[i].n);
        P.p = {F[i].note, F[i].w, F[i].ls, F[i].hz, F[i].dep, F[i].sw, F[i].at, F[i].rl, F[i].dr, F[i].lv, F[i].sd};
        P.len = F[i].len;
    }
    if (!pats) return;
    // pattern 1 empty (as every mode's); 2: a whoop on the one, the alarm on the off-beat; 3: lasers; 4: the wail and bubbles
    auto on = [](int pat, int pad, std::initializer_list<int> st) { for (int s : st) srMem->on[pat][pad][s] = 1; };
    on(1, 0, {0}); on(1, 2, {10, 14});
    on(2, 3, {4, 12}); on(2, 3, {7}); on(2, 6, {0, 8});
    on(3, 1, {0}); on(3, 6, {6, 14}); on(3, 5, {12});
}
static void srEnsure();
// F4 held 1 s, then F4 (main.cpp's rsPoll(), 2026-12-26): the 16 sirens back to the factory, the patterns kept
static void srResetPads() { srEnsure(); if (srMem) srFactory(false); }
static void srEnsure() {
    if (srMem) return;
    srMem = (SrMem*)audioModeMem(sizeof(SrMem));
    if (!srMem) return;
    memset(srMem, 0, sizeof(SrMem));
    memset(srMem->plen, g_seqInitLen, sizeof srMem->plen);
    srFactory();
}
static uint8_t srMixPat() { return (uint8_t)(srQueued >= 0 ? srQueued : srCur); }   // MASTER's line
static void srQueue(uint8_t pat);
static void srMixStep(int d) { srEnsure(); srQueue((uint8_t)((srMixPat() + d + SR_PATS) % SR_PATS)); }
static bool srPatFilled(uint8_t pat) {
    if (!srMem) return false;
    for (int p = 0; p < SR_PADS; p++) for (int s = 0; s < SR_STEPS; s++) if (srMem->on[pat % SR_PATS][p][s]) return true;
    return false;
}

static uint8_t srLen() {
    if (!srMem) return SEQ_DEF_LEN;
    const uint8_t L = srMem->plen[srCur];
    return L == 16 || L == 32 || L == 64 ? L : SEQ_DEF_LEN;
}
static uint8_t srPosAt(uint32_t a) { return (uint8_t)((a >= srOrg ? a - srOrg : 0) % srLen()); }
static uint8_t srSPages() { return (uint8_t)((srLen() + 7) / 8); }
static void srSPgFix() { if (srSPg >= srSPages()) srSPg = 0; }
[[maybe_unused]] static void srSPgNext() {   // B1: the next page of 8 steps
    srSPg = (uint8_t)((srSPg + 1) % srSPages());
    char v[12], sub[16]; snprintf(v, sizeof v, "%d / %d", srSPg + 1, srSPages()); snprintf(sub, sizeof sub, "PAS %d-%d", srSPg * 8 + 1, srSPg * 8 + 8);
    bigPopupShow("SIREN", v, sub);
}
static void srLenChange(bool twice) {   // x2 / /2 (8 .. 64): the new half a copy, or what a /2 hid
    srEnsure();
    if (!srMem) return;
    const uint8_t L = srLen();
    if ((twice && L >= SR_STEPS) || (!twice && L <= SEQ_DEF_LEN)) { seqLenLimit("SIREN", twice); return; }
    bool back = false;
    if (twice) {
        for (int p = 0; p < SR_PADS && !back; p++) for (int st = L; st < 2 * L && !back; st++) back = srMem->on[srCur][p][st];
        if (!back) for (int p = 0; p < SR_PADS; p++) for (int st = 0; st < L; st++) srMem->on[srCur][p][L + st] = srMem->on[srCur][p][st];
    }
    srMem->plen[srCur] = (uint8_t)(twice ? L * 2 : L / 2);
    srSPgFix();
    seqLenPopup("SIREN", srMem->plen[srCur], twice, back);
}

// ==================== SIREN VOICES ====================
static int srVoiceOf(uint8_t pad) { for (int v = 0; v < SR_VOICES; v++) if (srVoicePad[v] == (int8_t)pad) return v; return -1; }
static void srSendFx() { audioSirenFx(srDlyMs, srFb, srTone, srRvb); }
static void srPadOn(uint8_t pad) {
    if (!srMem || pad >= SR_PADS) return;
    int v = srVoiceOf(pad);
    if (v < 0) {                                  // a free voice (no pad), else the oldest
        for (int k = 0; k < SR_VOICES && v < 0; k++) if (srVoicePad[k] < 0) v = k;
        if (v < 0) { v = 0; for (int k = 1; k < SR_VOICES; k++) if (srVoiceAge[k] < srVoiceAge[v]) v = k; }
    }
    srVoicePad[v] = (int8_t)pad; srVoiceAge[v] = srAgeNext++;
    srFlashMs[pad] = millis();
    audioSirenSet((uint8_t)v, srMem->pad[pad].p, true, true);   // (a voice still sounding starts again from its pitch)
}
static void srPadOff(uint8_t pad) {
    const int v = srVoiceOf(pad);
    if (v >= 0 && srMem) audioSirenSet((uint8_t)v, srMem->pad[pad].p, false);   // the voice keeps the pad for its release
}
static void srPadLive(uint8_t pad) {              // its parameters moved: the sounding voice follows, no retrigger
    const int v = srVoiceOf(pad);
    if (v >= 0 && srMem) audioSirenSet((uint8_t)v, srMem->pad[pad].p, srKeyHeld[pad] || srSeqLeft[pad]);
}

// ==================== SIREN SEQUENCER ====================
// From the shared step block (loop()), at each new drum2Step: the sequenced gates' countdown, the queued pattern at the
// bar's start, then the step's pads.
static void srStepTick() {
    if (!srMem) return;
    for (int p = 0; p < SR_PADS; p++)
        if (srSeqLeft[p] && --srSeqLeft[p] == 0 && !srKeyHeld[p]) srPadOff((uint8_t)p);
    if (drum2Step == 0 && srQueued >= 0) { srCur = (uint8_t)srQueued; srQueued = -1; srOrg = seqAbsStep(); srSPgFix(); }
    if (!drum2Playing || seqAbsStep() < srOrg) srOrg = 0;   // (the transport started again)
    const uint8_t st = srPosAt(seqAbsStep());
    srStepPlayed = st;
    if (frzMuted(FRZ_U_SIREN) || psGated(MODE_SIREN, 0)) return;   // played from the cache
    for (int p = 0; p < SR_PADS; p++) {
        if (!srMem->on[srCur][p][st]) continue;
        srSeqLeft[p] = srMem->pad[p].len ? srMem->pad[p].len : 1;
        srPadOn((uint8_t)p);
    }
}
static void srLoopTick() {   // loop(): the transport stopped, the sequenced gates end
    static bool was = false;
    if (was && !drum2Playing) for (int p = 0; p < SR_PADS; p++) if (srSeqLeft[p]) { srSeqLeft[p] = 0; if (!srKeyHeld[p]) srPadOff((uint8_t)p); }
    was = drum2Playing;
}
static void srQueue(uint8_t pat) {
    pat %= SR_PATS;
    if (drum2Playing && pat != srCur) srQueued = (int8_t)pat;
    else { srCur = pat; srQueued = -1; if (!drum2Playing) srOrg = 0; srSPgFix(); }
    char b[24];
    if (srQueued >= 0) snprintf(b, sizeof b, "%d/%d A LA FIN DE LA MESURE", srQueued + 1, SR_PATS);
    else snprintf(b, sizeof b, "%d/%d", srCur + 1, SR_PATS);
    msgShow("PATTERN", b);
}
static uint8_t srCurPat() { return srCur; }
static void srPatClear() {
    if (!srMem) return;
    memset(srMem->on[srCur], 0, sizeof srMem->on[srCur]);
    srSPgFix();   // (its length kept: dxPatEmpty()'s note, drums2.inc)
    msgShow("PATTERN", "EFFACE");
}

// ==================== SIREN HOOKS ====================
static CtrlLabels srLabels() {
#ifdef GRVEP_HWV2
    const char* f4 = (hwv2Page() & 2) ? "P9-16" : "P1-8";   // F4: the pads' page
#else
    const char* f4 = "MOTIF";
#endif
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", f4};
    const char* const* n = kSrParamName[srPage & 3];
    return {"PAGE", n[0], n[1], n[2], n[3], "PLAY", "FX", "REC", f4};
}
static void srEnter(uint8_t prev) {
    (void)prev;
    srEnsure();
    srSPgFix();
#ifdef GRVEP_HWV2
    hwv2SetPage(hwv2Page() & ~1);   // (the steps: B1's page now, never the old grid's 2nd row)
#endif
    srSendFx();
}
static void srExit(uint8_t next) {
    (void)next;
    for (int p = 0; p < SR_PADS; p++) if (srKeyHeld[p]) { srKeyHeld[p] = false; if (!srSeqLeft[p]) srPadOff((uint8_t)p); }
    audioSirenJoy(0.0f, 1.0f);
    srRec = false;
}
static void srButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the pattern
    if (!pressed) return;                         // (handleButton() sends B2 / B4 at their release, as a press)
    if (btn == 1) {   // FX (the overlay), as the other sequencers
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { srRec = !srRec; msgShow("REC", srRec ? "ARME" : "OFF"); }
#ifdef GRVEP_HWV2
    if (btn == 3) hwv2SetPage(hwv2Page() ^ 2);   // F4: the pads 1-8 / 9-16 (2026-12-22; the patterns are B1-B2 / B3 clears)
#else
    if (btn == 3) srQueue((uint8_t)(srMixPat() + 1));
#endif
}
// A pad pressed / released: its gate, and under REC its nearest step (srKey(); RACK's focus, src/modes/rack_modes.inc)
static void srPadPress(uint8_t pad, bool pressed) {
    if (!srMem || pad >= SR_PADS) return;
    srSel = pad;
    srKeyHeld[pad] = pressed;
    if (pressed) {
        srPadOn(pad);
        if (srRec && drum2Playing) {          // REC: on the nearest step
            const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
            const bool next = millis() - drum2LastStepMs > stepMs / 2;
            const uint8_t at = srPosAt(seqAbsStep() + (next ? 1u : 0u));
            srMem->on[srCur][pad][at] = 1;
        }
    } else if (!srSeqLeft[pad]) srPadOff(pad);
}
static void srKey(uint8_t row, uint8_t col, bool pressed) {
    srEnsure();
    if (!srMem || row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    const uint8_t c7 = (uint8_t)(KBD_COLS - 1 - col);
    if (row <= 1) {
        const uint8_t pad = (uint8_t)(row * 8 + c7);
        if (pressed && g_physHeld[3]) { g_physJoyUsed[3] = true; if (row == 0) srQueue(c7); return; }   // B4 held + a pad of row 0: that pattern
        srPadPress(pad, pressed);
        return;
    }
    if (!pressed) return;
    const uint8_t step = (uint8_t)(srSPg * 8 + (row == 3 ? 0 : 8) + c7);   // (HWV2: row 3 alone, B1's page)
    if (step >= srLen()) return;                     // (past the pattern)
    srMem->on[srCur][srSel][step] ^= 1;
}
// HWV2's B1-B3 (2026-12-26, the owner: "régler les step jusqu'à 64, pouvoir passer des 1-8 step > 9-16 ..., via B1, comme dans DRUMS"): B1 the
// steps' page of 8 (hidden at 8 steps), B2 the sound's page (SON LFO ENV DUB), B3 the clear popup; encoder B the patterns, as DRUMS
#ifdef GRVEP_HWV2
static bool srModeBtn(int i, char* lbl, size_t n, bool act) {
    const bool ask = fm1ClearAsk && fm1ClearByEnc;
    if (i == 0) {
        if (srSPages() <= 1) return false;
        if (act) { if (ask) fm1ClearAskClose(false); else srSPgNext(); }
        snprintf(lbl, n, "PAS%d-%d", srSPg * 8 + 1, srSPg * 8 + 8); return true;
    }
    if (i == 1) {
        if (act) { if (ask) fm1ClearAskClose(false); else { srPage = (uint8_t)((srPage + 1) % 4); potPopupShow("PAGE", kSrPageName[srPage]); } }
        snprintf(lbl, n, "%s", kSrPageName[srPage]); return true;
    }
    if (act) {
        if (ask) { fm1ClearSel = 0; fm1ClearAskClose(true); }
        else if (!fm1ClearAsk) { fm1ClearAskOpen(7); fm1ClearSel = 0; fm1ClearByEnc = true; s_fm1ClearByB3 = true; }
    }
    snprintf(lbl, n, "SUPPR");
    return true;
}
#endif
// The page's value k of the picked pad (DUB: the bus's), as shown, and its place in its range (the pot popup's gauge).
static void srFmt(int k, char* o, size_t n, float* norm) {
    const SrPad& P = srMem->pad[srSel];
    const SirenParams& q = P.p;
    auto lg = [](float v, float lo, float hi) { return logf(v / lo) / logf(hi / lo); };
    switch (srPage * 4 + k) {
        case 0: snprintf(o, n, "%s%d", kNoteNames[((int)lroundf(q.baseNote)) % 12], (int)lroundf(q.baseNote) / 12 - 1); *norm = (q.baseNote - 24) / 76.0f; break;
        case 1: snprintf(o, n, "%s", kSrWaveName[q.wave & 3]); *norm = q.wave / 3.0f; potEnum(4); break;
        case 2: snprintf(o, n, "%d PAS", P.len); *norm = (P.len - 1) / 15.0f; break;
        case 3: snprintf(o, n, "%d%%", (int)lroundf(q.level * 100)); *norm = q.level; break;
        case 4: snprintf(o, n, "%.2fHZ", q.lfoHz); *norm = lg(q.lfoHz, 0.05f, 25.0f); break;
        case 5: snprintf(o, n, "%.1f DEMI", q.lfoDepth); *norm = q.lfoDepth / 36.0f; break;
        case 6: snprintf(o, n, "%s", kSrLfoName[q.lfoShape % 6]); *norm = q.lfoShape / 5.0f; potEnum(6); break;
        case 7: snprintf(o, n, "%+.1f/S", q.sweep); *norm = (q.sweep + 24) / 48.0f; break;
        case 8: snprintf(o, n, "%dMS", (int)q.attackMs); *norm = lg(q.attackMs, 1.0f, 3000.0f); break;
        case 9: snprintf(o, n, "%dMS", (int)q.releaseMs); *norm = lg(q.releaseMs, 20.0f, 6000.0f); break;
        case 10: snprintf(o, n, "%.1f DEMI", q.drop); *norm = q.drop / 48.0f; break;
        case 11: snprintf(o, n, "%d%%", (int)lroundf(q.send * 100)); *norm = q.send; break;
        case 12: snprintf(o, n, "%dMS", (int)srDlyMs); *norm = lg(srDlyMs, 20.0f, 990.0f); break;
        case 13: snprintf(o, n, "%d%%", (int)lroundf(srFb * 100)); *norm = srFb / 1.1f; break;
        case 14: snprintf(o, n, "%d%%", (int)lroundf(srTone * 100)); *norm = srTone; break;
        default: snprintf(o, n, "%d%%", (int)lroundf(srRvb * 100)); *norm = srRvb; break;
    }
}
static bool srPotLive(int i, char* out, size_t n, float* norm) {
    if (!srMem || i < 0 || i > 3) return false;
    srFmt(i, out, n, norm);
    return true;
}
static void srEdit(uint8_t pg, int k, float d);
static void srPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    srEnsure();
    if (!srMem) return;
    srP2Acc += pots[1].rawDelta * 8.0f;          // P2: the page, 1/8 of a turn each
    if (fabsf(srP2Acc) >= 1.0f) {
        const int m = (int)srP2Acc; srP2Acc -= (float)m;
        srPage = (uint8_t)(((int)srPage + m) % 4 + 4) % 4;
        potPopupShow("PAGE", kSrPageName[srPage]);
    }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        char vb[16];
        srEdit(srPage, k, d);
        { float nm; srFmt(k, vb, sizeof vb, &nm); }
        potPopupShow(kSrParamName[srPage][k], vb);
    }
}
// The picked pad's value k of page pg (DUB: the bus's) moved by d (a knob's turn), the sound following (srPots(); RACK's focus)
static void srEdit(uint8_t pg, int k, float d) {
    if (!srMem || pg > 3 || k < 0 || k > 3) return;
    SrPad& P = srMem->pad[srSel];
    SirenParams& p = P.p;
    {
        static float acc[4] = {};
        switch (pg * 4 + k) {
            case 0: p.baseNote = constrain(p.baseNote + d * 48.0f, 24.0f, 100.0f); break;
            case 1: acc[k] += d * 8.0f; if (fabsf(acc[k]) >= 1.0f) { const int m = (int)acc[k]; acc[k] -= m; p.wave = (uint8_t)constrain((int)p.wave + m, 0, 3); } break;
            case 2: acc[k] += d * 32.0f; if (fabsf(acc[k]) >= 1.0f) { const int m = (int)acc[k]; acc[k] -= m; P.len = (uint8_t)constrain((int)P.len + m, 1, 16); } break;
            case 3: p.level = constrain(p.level + d, 0.0f, 1.0f); break;
            case 4: p.lfoHz = constrain(p.lfoHz * exp2f(d * 8.0f), 0.05f, 25.0f); break;
            case 5: {   // PROF on half semitones (2026-12-27, the owner: "arrondir aux 0.5, de manière à avoir des notes cohérentes entre elles"):
                        // the turn kept fine in raw (a slow turn is not lost), the value its nearest 0.5; another pad / a value set elsewhere: raw again
                static float raw = 0.0f; static int rawPad = -1;
                if (rawPad != srSel || fabsf(roundf(raw * 2.0f) * 0.5f - p.lfoDepth) > 0.01f) raw = p.lfoDepth;
                rawPad = srSel;
                raw = constrain(raw + d * 36.0f, 0.0f, 36.0f);
                p.lfoDepth = roundf(raw * 2.0f) * 0.5f;
            } break;
            case 6: acc[k] += d * 12.0f; if (fabsf(acc[k]) >= 1.0f) { const int m = (int)acc[k]; acc[k] -= m; p.lfoShape = (uint8_t)constrain((int)p.lfoShape + m, 0, 5); } break;
            case 7: p.sweep = constrain(p.sweep + d * 48.0f, -24.0f, 24.0f); break;
            case 8: p.attackMs = constrain(p.attackMs * exp2f(d * 8.0f), 1.0f, 3000.0f); break;
            case 9: p.releaseMs = constrain(p.releaseMs * exp2f(d * 8.0f), 20.0f, 6000.0f); break;
            case 10: p.drop = constrain(p.drop + d * 48.0f, 0.0f, 48.0f); break;
            case 11: p.send = constrain(p.send + d, 0.0f, 1.0f); break;
            case 12: srDlyMs = constrain(srDlyMs * exp2f(d * 4.0f), 20.0f, 990.0f); break;
            case 13: srFb = constrain(srFb + d, 0.0f, 1.1f); break;
            case 14: srTone = constrain(srTone + d, 0.0f, 1.0f); break;
            default: srRvb = constrain(srRvb + d, 0.0f, 1.0f); break;
        }
        if (pg == 3) srSendFx(); else srPadLive(srSel);
    }
}
static void srTick() {
    // the joystick alone: JX the bend, JY the LFOs' speed; B4 held: the patterns (JX), clear (JY down), as the others
    static bool hx = false, hy = false;
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = constrain(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (fm1ClearAsk) {                            // the clear popup: JX left = OK, right = ANNULER
        if (jx < -0.6f) fm1ClearSel = 0; else if (jx > 0.6f) fm1ClearSel = 1;
        audioSirenJoy(0.0f, 1.0f);
        return;
    }
    if (seqLenJoy()) { audioSirenJoy(0.0f, 1.0f); return; }   // F2 held + JY: x2 / /2
    if (joyUnderHold(3)) {
        if (fabsf(jx) > 0.6f) { if (!hx) srQueue((uint8_t)((srQueued >= 0 ? srQueued : srCur) + (jx > 0 ? 1 : SR_PATS - 1))); hx = true; } else hx = false;
        if (jy > 0.6f) { if (!hy) fm1ClearAskOpen(7); hy = true; } else hy = false;
        audioSirenJoy(0.0f, 1.0f);
        return;
    }
    hx = hy = false;
    auto dz = [](float v) { return fabsf(v) < 0.08f ? 0.0f : (v > 0 ? v - 0.08f : v + 0.08f) / 0.92f; };
    audioSirenJoy(dz(jx) * 12.0f, exp2f(-dz(jy) * 2.0f));   // (JY positive: down, slower)
}
static void srDraw(char* buf, size_t bufN) {
    srEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (srQueued >= 0) snprintf(buf, bufN, "SIREN %s %d  P%d>P%d", drum2Playing ? "[>]" : "[ ]", bpm, srCur + 1, srQueued + 1);
    else               snprintf(buf, bufN, "SIREN %s %d  P%d", drum2Playing ? "[>]" : "[ ]", bpm, srCur + 1);
    oled.drawStr(0, 7, buf);
    oled.drawHLine(0, 9, 128);
    drawBtnRow(MODE_SIREN, 17);
    if (!srMem) return;
    // the picked pad's steps: B1's page of 8 big, under it the whole pattern small (the page framed)
    {
        const int cy = 18;
        for (int sc = 0; sc < 8; sc++) {
            const uint8_t step = (uint8_t)(srSPg * 8 + sc);
            if (step >= srLen()) break;
            const int cx = sc * 16;
            const bool on = srMem->on[srCur][srSel][step];
            const bool cur = drum2Playing && step == srStepPlayed;
            if (cur) { oled.drawBox(cx, cy, 15, 14); if (!on) { oled.setDrawColor(0); oled.drawBox(cx + 2, cy + 3, 11, 8); oled.setDrawColor(1); } }
            else if (on) oled.drawBox(cx + 1, cy + 1, 13, 10);
            else oled.drawFrame(cx, cy, 15, 12);
        }
        const int L = srLen(), w = 128 / L;   // 16 / 8 / 4 / 2 px a step
        for (int st = 0; st < L; st++) {
            const int x = st * w;
            const bool on = srMem->on[srCur][srSel][st], cur = drum2Playing && st == srStepPlayed;
            if (cur) oled.drawBox(x, 36, w > 1 ? w - 1 : 1, 8);
            else if (on) oled.drawBox(x, 38, w > 1 ? w - 1 : 1, 5);
            else oled.drawHLine(x, 42, w > 1 ? w - 1 : 1);
        }
        if (srSPages() > 1) oled.drawFrame(srSPg * 8 * w, 34, 8 * w, 12);
    }
    oled.drawHLine(0, 47, 128);
    // the 16 pads, two rows as the keys: the picked one inverted, a sounding one underlined
    oled.setFont(u8g2_font_4x6_tf);
    for (uint8_t p = 0; p < SR_PADS; p++) {
        const int cx = (p % 8) * 16, cy = 49 + (p / 8) * 9;
        if (p == srSel) { oled.drawBox(cx, cy, 15, 8); oled.setDrawColor(0); }
        else oled.drawFrame(cx, cy, 15, 8);
        char nm[4] = {srMem->pad[p].name[0], srMem->pad[p].name[1], srMem->pad[p].name[2], 0};
        oled.drawStr(cx + 2, cy + 6, nm);
        if (srVoiceOf(p) >= 0 && (srKeyHeld[p] || srSeqLeft[p])) oled.drawHLine(cx + 2, cy + 6, 11);
        oled.setDrawColor(1);
    }
    // the picked pad and the page's four values
    const SrPad& P = srMem->pad[srSel];
    oled.setFont(u8g2_font_6x10_tf);
    snprintf(buf, bufN, "%d %s", srSel + 1, P.name);
    oled.drawStr(0, 76, buf);
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "%s", kSrPageName[srPage]);
    oled.drawRBox(100, 68, 28, 10, 2);
    oled.setDrawColor(0); oled.drawStr(104, 76, buf); oled.setDrawColor(1);
    char v[4][12];
    for (int k = 0; k < 4; k++) { float nm; srFmt(k, v[k], sizeof v[k], &nm); }
    for (int k = 0; k < 4; k++) {
        const int y = 86 + k * 8;
        snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), kSrParamName[srPage][k], v[k]);
        oled.drawStr(0, y, buf);
    }
    oled.setFont(u8g2_font_4x6_tf);
    if (srRec) { oled.drawRBox(0, 112, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(3, 118, "REC"); oled.setDrawColor(1); }
    oled.drawStr(26, 118, "JOY<> BEND  ^v LFO");
    // the colour screen (include/grv_color.h): the steps red, the pads by column (as DRUMS's parts), the page yellow, P4-P7 orange
    colRect(0, 18, 128, 30, GC_RED);   // (to the line under the steps, y 47)
    if (drum2Playing && srStepPlayed / 8 == srSPg) colRect((srStepPlayed & 7) * 16, 18, 15, 14, GC_WHITE);
    static const uint8_t kCol[8] = {GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME, GC_CYAN, GC_BLUE, GC_VIOLET, GC_PINK};
    for (int c = 0; c < 8; c++) colRect(c * 16, 48, 16, 18, kCol[c]);
    colRect(96, 64, 32, 16, GC_YELLOW);
    for (int k = 0; k < 4; k++) colRect(0, 80 + k * 8, 128, 8, GC_POT(k));   // each row in its knob's colour
    if (srRec) colRect(0, 112, 24, 8, GC_RED);
    colRect(24, 112, 104, 16, GC_GREY);
}
static void srLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= KBD_GRID_IDX) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        const uint8_t col7 = (uint8_t)(KBD_COLS - 1 - c), pad = (uint8_t)(r == 1 ? 8 + col7 : col7), hue = (uint8_t)(pad * 16);
        if (!srMem) { leds[li] = CHSV(0, 0, 0); continue; }
        if (r >= 2) {
            const uint8_t step = (uint8_t)(srSPg * 8 + (r == 3 ? 0 : 8) + col7), ph = (uint8_t)(srSel * 16);
            if (step >= srLen()) { leds[li] = CHSV(0, 0, 0); continue; }   // (8 steps: the first board's 2nd row is off)
            const bool on = srMem->on[srCur][srSel][step], cur = drum2Playing && step == srStepPlayed;
            if (keyState[r][c])  leds[li] = CHSV(ph, 200, 255);
            else if (cur && on)  leds[li] = CHSV(0, 0, 255);
            else if (cur)        leds[li] = CHSV(ph, 255, 80);
            else if (on)         leds[li] = CHSV(ph, 240, 140);
            else                 leds[li] = CHSV(ph, 220, 10);
        } else {
            const bool sounding = srVoiceOf(pad) >= 0 && (srKeyHeld[pad] || srSeqLeft[pad]);
            if (keyState[r][c] || sounding || now - srFlashMs[pad] < 80) leds[li] = CHSV(hue, 180, 255);
            else if (pad == srSel) leds[li] = CHSV(hue, 200, 120);
            else                   leds[li] = CHSV(hue, 220, 70); // (70, not 40: FastLED squares the value on the board, 40 -> 6 on one channel for a pure hue (pads 1 / 7 / 11) but 3 + 3 for the others: those three stood out, 2026-12-23)
        }
    }
}
// The runner's metrics (simtSiren()): 0 voices sounding, 1 the pattern (1-based), 2 the picked pad's steps on, 3 the page,
// 4 the picked pad (1-based), 5 REC, 6 its note x 10, 7 the steps' page, 8 the length, 9 the step played, 10 its PROF x 100.
uint32_t simtSiren(int k) {
    switch (k) {
        case 0: return (uint32_t)audioSirenSounding();
        case 1: return srCur + 1u;
        case 2: { uint32_t n = 0; if (srMem) for (int s = 0; s < SR_STEPS; s++) n += srMem->on[srCur][srSel][s]; return n; }
        case 3: return srPage;
        case 4: return srSel + 1u;
        case 5: return srRec ? 1u : 0u;
        case 6: return srMem ? (uint32_t)lroundf(srMem->pad[srSel].p.baseNote * 10.0f) : 0u;   // the picked siren's note x 10
        case 7: return srSPg + 1u;      // B1's steps' page (1-based)
        case 8: return srLen();
        case 9: return srStepPlayed;
        case 10: return srMem ? (uint32_t)lroundf(srMem->pad[srSel].p.lfoDepth * 100.0f) : 0u;   // the picked siren's PROF x 100
    }
    return 0;
}

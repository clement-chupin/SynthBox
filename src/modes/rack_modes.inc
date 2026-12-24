// RACK: DRUMS and MPC played and set from the rack (2026-12-20, the owner: "dans RACK, je veux pouvoir jouer et régler le module DRUMS et
// MPC"). While RACK's cursor sits on an MD / MP module (and no menu, no LIER): the 16 keys are its pads (the COLS layout: DRUMS's 16 drums
// from the bottom-left, MPC's own pads and charleys, press and release), and its pages after the module's own (Lvl) are the sound pages
// of the drum last struck (DRUMS: dxSel; MPC: its pad's press sound, a DRUMS drum or an MPC cymbal), edited by K1-K4 with the modes' own
// code. Included after mpc.inc (DRUMS's and MPC's statics); main.cpp declares the rf*() functions.
// 2026-12-21 (the owner: "dans RACK, le module SIREN ne fonctionne pas, je n'arrive pas à rec des notes joué du modul drums"): SIREN
// too (its 16 sirens held on the keys, its pages SON LFO ENV DUB on the siren last pressed), and F2 in the focus = the mode's own REC
// (DRUMS's dxRec, MPC's mpRec, SIREN's srRec: the hits written in that mode's pattern, as in the mode).

static uint8_t s_rfMpSent = 0, s_rfSrSent = 0;   // MPC's cymbal patches sent to the METAL engine (mpEnter() does it; MPC may never have been entered)

// The drum K1-K4 edit: DRUMS's picked drum, MPC's last pad's press sound (-1: none)
static int rfDrum(int kind) {
    if (kind == RF_SIREN) { srEnsure(); return srMem ? (int)srSel : -1; }
    if (kind == RF_DRUMS) { dxEnsure(); return dxMem ? (int)dxSel : -1; }
    mpEnsure();
    if (!mpMem) return -1;
    const uint8_t was = mpDrSide;   // (the press sound: MPC's own B3 state left as it is)
    mpDrSide = 0;
    const int d = mpDrumEd();
    mpDrSide = was;
    return d;
}
static int rfPages(int kind) {
    const int d = rfDrum(kind);
    if (d < 0) return 0;
    return kind == RF_SIREN ? 4 : kind == RF_DRUMS ? (int)dxSndPagesOf((uint8_t)d) : mpEdPages(d);
}
static const char* rfPageName(int kind, int pg) {
    const int d = rfDrum(kind);
    if (d < 0) return "SON";
    return kind == RF_SIREN ? kSrPageName[pg & 3] : kind == RF_DRUMS ? dxSndLabelOf((uint8_t)d, (uint8_t)pg) : mpEdLabel(d, pg);
}
static const char* rfDrumName(int kind) {
    const int d = rfDrum(kind);
    if (d < 0) return "-";
    return kind == RF_SIREN ? srMem->pad[d].name : kind == RF_DRUMS ? dxPadName((uint8_t)d) : mpSndName(d);
}
static const char* rfLabel(int kind, int pg, int k) {
    const int d = rfDrum(kind);
    if (d < 0) return "-";
    return kind == RF_SIREN ? kSrParamName[pg & 3][k & 3] : kind == RF_DRUMS ? dxParNameOf((uint8_t)d, (uint8_t)pg, k) : mpEdPar(d, pg, k);
}
static void rfFmt(int kind, int pg, int k, char* o, size_t n, float* norm) {
    const int d = rfDrum(kind);
    if (d < 0) { snprintf(o, n, "-"); *norm = 0.0f; return; }
    if (kind == RF_SIREN) { const uint8_t was = srPage; srPage = (uint8_t)(pg & 3); srFmt(k, o, n, norm); srPage = was; }
    else if (kind == RF_DRUMS) dxFmtOf((uint8_t)d, (uint8_t)pg, k, o, n, norm);
    else mpEdFmt(d, pg, k, o, n, norm);
}
static bool rfPot(int kind, int pg, int k, float dl) {
    const int d = rfDrum(kind);
    if (d < 0) return false;
    float& acc = potAcc(3 + k, MODE_RACK * 4096 + 2048 + kind * 1024 + pg * 64 + d);
    if (kind == RF_SIREN) { srEdit((uint8_t)(pg & 3), k, dl); return true; }
    return kind == RF_DRUMS ? dxSndEdit((uint8_t)d, (uint8_t)pg, k, dl, acc) : mpEdEdit(d, pg, k, dl, acc);
}
// A key (the keys' task): DRUMS's pad = its grid place (row 0 the bottom, grid column 7 the left), MPC's own mapping
static void rfKey(int kind, uint8_t row, uint8_t col, bool pressed) {
    if (kind == RF_MPC) {
        mpEnsure();
        if (!mpMem) return;
        if (!s_rfMpSent) { s_rfMpSent = 1; mpCySend(); }
        mpKey(row, col, pressed);
        return;
    }
    if (row >= 4 || col < 4 || col > 7) return;
    const uint8_t pad = (uint8_t)(row * 4 + (7 - col));
    if (kind == RF_SIREN) {   // a siren a key, held = its gate (SIREN's own press: REC on its nearest step)
        srEnsure();
        if (!srMem) return;
        if (!s_rfSrSent) { s_rfSrSent = 1; srSendFx(); }
        srPadPress(pad, pressed);
        return;
    }
    dxEnsure();
    if (!dxMem || !pressed) return;
    dxSel = pad;
    dxHitAlt(pad, dxMem->arm[pad], 0.9f, 0.0f, 1.0f);
    dxRecHit(pad);
}
// F2 in the focus: the mode's own REC (as its F2 in the mode); its state for the screen
static void rfRecToggle(int kind) {
    if (kind == RF_MPC) { mpEnsure(); mpButton(2, true); return; }
    if (kind == RF_SIREN) { srEnsure(); srRec = !srRec; msgShow("REC SIREN", srRec ? "ARME" : "OFF"); return; }
    dxEnsure(); dxRec = !dxRec; msgShow("REC DRUMS", dxRec ? "ARME" : "OFF");
}
static bool rfRecOn(int kind) { return kind == RF_MPC ? mpRec : kind == RF_SIREN ? srRec : dxRec; }
// RACK left: the sirens its keys hold released
static void rfExit() {
    for (int p = 0; p < SR_PADS; p++) if (srKeyHeld[p]) { srKeyHeld[p] = false; if (!srSeqLeft[p]) srPadOff((uint8_t)p); }
}
// A key's LED state: 2 the drum K1-K4 edit, 1 another, 0 none
static int rfLed(int kind, uint8_t row, uint8_t col) {
    if (row >= 4 || col < 4 || col > 7) return 0;
    if (kind == RF_DRUMS) return (uint8_t)(row * 4 + (7 - col)) == dxSel ? 2 : 1;
    if (kind == RF_SIREN) { const uint8_t pad = (uint8_t)(row * 4 + (7 - col)); return pad == srSel || srKeyHeld[pad] ? 2 : 1; }
    if (!mpMem) return 1;
    const int s = mpSlotOf(row, col);
    if (s < 0) return 0;
    return mpPadOfSlot(s) == mpSel ? 2 : 1;
}

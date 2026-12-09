// MODE_MACHINE: drums synthesized from scratch, three families (analog, FM, physical models), after Overtone's MACHINEDRUM machine (2026-12-01,
// the owner: "je veux ajouter de OVERTONE un mode MACHINE"; its idea, none of its code). The sound is src/machine_dsp.inc (6 voices, the DRUMS
// bus); this mode is METAL's (src/modes/metal.inc) with the pads' MachinePatch: 16 pads (one model each at first: all 16), 16 steps, 8
// patterns on the shared clock. Rows 0-1 the pads (B4 held + a pad of row 0: that pattern), rows 2-3 the picked pad's steps; B2 REC, B4
// the next pattern; P2 (HWV2: B3) the page: SON (TUNE DECAY NIVEAU MODELE), TIMBRE (TON BRUIT PUNCH DRIVE). The joystick alone: JX the
// hits' pitch (+-12), JY their length.

// ==================== MACHINE STATE ====================
#define MC_STEPS 16
#define MC_PATS  8
#define MC_PAGES 2
struct McMem {
    uint8_t      on[MC_PATS][MACHINE_PADS][MC_STEPS];
    MachinePatch pad[MACHINE_PADS];
    uint8_t      len[MC_PATS];                   // 8 (SEQ_DEF_LEN) or 16 (main.cpp's seqLenChange())
};
static McMem*  mcMem = nullptr;                 // PSRAM, mcEnsure()
static uint8_t mcCur = 0, mcSel = 0, mcPage = 0, mcStepPlayed = 0;
static int8_t  mcQueued = -1;
static bool    mcRec = false;
static uint32_t mcFlashMs[MACHINE_PADS] = {};
static float   mcP2Acc = 0.0f, mcJoyTune = 0.0f, mcJoyDecay = 1.0f;

static const char* const kMcPageName[MC_PAGES] = {"SON", "TIMBRE"};
static const char* const kMcParamName[MC_PAGES][4] = {{"TUNE", "DECAY", "NIVEAU", "MODELE"}, {"TON", "BRUIT", "PUNCH", "DRIVE"}};
static const char* const kMcModelName[MACHINE_MODELS] = {"KICK", "SNARE", "CL.HAT", "OP.HAT", "CLAP", "TOM", "COWBELL", "RIM",
                                                         "FM KICK", "FM SNARE", "FM METAL", "FM PERC", "PEAU", "BARRE", "CLOCHE", "TUBE"};
static const char* const kMcFamily[3] = {"ANALOG", "FM", "PHYSIQUE"};
static const char* const kMcShort[MACHINE_MODELS] = {"KIK", "SNR", "CHH", "OHH", "CLP", "TOM", "COW", "RIM",
                                                     "FMK", "FMS", "FMM", "FMP", "PEA", "BAR", "CLO", "TUB"};   // (the pads' 3 letters)

// The factory kit: pad N = model N (all 16)
static void mcFactory() {
    static const struct { float tune, decay, tone, noise, punch; } F[MACHINE_PADS] = {
        {0, 0.50f, 0.3f, 0.2f, 0.6f},  {0, 0.22f, 0.5f, 0.5f, 0.4f},  {0, 0.06f, 0.6f, 0.4f, 0.0f},  {0, 0.45f, 0.6f, 0.4f, 0.0f},
        {0, 0.30f, 0.5f, 0.5f, 0.0f},  {-5, 0.45f, 0.3f, 0.1f, 0.5f}, {0, 0.30f, 0.4f, 0.0f, 0.0f},  {0, 0.08f, 0.5f, 0.3f, 0.6f},
        {0, 0.50f, 0.3f, 0.3f, 0.6f},  {0, 0.25f, 0.5f, 0.5f, 0.3f},  {0, 0.60f, 0.6f, 0.4f, 0.0f},  {0, 0.35f, 0.4f, 0.3f, 0.3f},
        {-7, 0.80f, 0.4f, 0.4f, 0.5f}, {0, 1.20f, 0.6f, 0.2f, 0.6f},  {0, 2.00f, 0.7f, 0.2f, 0.6f},  {-5, 0.90f, 0.5f, 0.3f, 0.5f},
    };
    for (int i = 0; i < MACHINE_PADS; i++) {
        MachinePatch& p = mcMem->pad[i];
        p = MachinePatch{};
        p.model = i; p.tune = F[i].tune; p.decay = F[i].decay; p.level = 80;
        p.tone = F[i].tone; p.noise = F[i].noise; p.punch = F[i].punch; p.drive = 0.0f;
    }
    // pattern 1 empty (as every mode's); 2: a house beat (analog); 3: electro on the FM ones; 4: a groove of the physical models
    auto on = [](int pat, int pad, std::initializer_list<int> st) { for (int s : st) mcMem->on[pat][pad][s] = 1; };
    on(1, 0, {0, 4, 8, 12}); on(1, 4, {4, 12}); on(1, 2, {2, 6, 10, 14}); on(1, 3, {14}); on(1, 7, {7});
    on(2, 8, {0, 3, 8, 11}); on(2, 9, {4, 12}); on(2, 10, {2, 6, 10, 14}); on(2, 11, {7, 15}); on(2, 6, {10});
    on(3, 12, {0, 6, 10}); on(3, 13, {3, 11}); on(3, 14, {0}); on(3, 15, {4, 8, 14}); on(3, 5, {12});
}
static void mcSendPad(uint8_t p) { if (mcMem && p < MACHINE_PADS) audioMachineSetPad(p, mcMem->pad[p]); }
static void mcEnsure() {
    if (mcMem) return;
    mcMem = (McMem*)audioModeMem(sizeof(McMem));
    if (!mcMem) return;
    memset(mcMem, 0, sizeof(McMem));
    memset(mcMem->len, g_seqInitLen, sizeof mcMem->len);
    mcFactory();
    for (uint8_t p = 0; p < MACHINE_PADS; p++) mcSendPad(p);
}
static void mcHit(uint8_t pad, float vel) {
    if (!mcMem || pad >= MACHINE_PADS) return;
    mcFlashMs[pad] = millis();
    audioMachineHit(pad, vel, mcJoyTune, mcJoyDecay);
}

// ==================== MACHINE SEQUENCER ====================
static uint8_t mcLen() { return mcMem && mcMem->len[mcCur] == MC_STEPS ? MC_STEPS : SEQ_DEF_LEN; }
static void mcLenChange(bool twice) {   // x2 / /2 (8 <-> 16): the 2nd half a copy, or what a /2 hid
    mcEnsure();
    if (!mcMem) return;
    if (twice == (mcLen() == MC_STEPS)) { seqLenLimit("MACHINE", twice); return; }
    bool back = false;
    if (twice) {
        for (int p = 0; p < MACHINE_PADS && !back; p++) for (int st = 8; st < 16 && !back; st++) back = mcMem->on[mcCur][p][st];
        if (!back) for (int p = 0; p < MACHINE_PADS; p++) for (int st = 0; st < 8; st++) mcMem->on[mcCur][p][8 + st] = mcMem->on[mcCur][p][st];
    }
    mcMem->len[mcCur] = twice ? MC_STEPS : SEQ_DEF_LEN;
    seqLenPopup("MACHINE", mcMem->len[mcCur], twice, back);
}
static void mcStepTick() {   // the shared step block (loop()), at each new drum2Step
    if (!mcMem) return;
    if (drum2Step == 0 && mcQueued >= 0) { mcCur = (uint8_t)mcQueued; mcQueued = -1; }
    const uint8_t st = (uint8_t)(drum2Step % mcLen());
    mcStepPlayed = st;
    for (uint8_t p = 0; p < MACHINE_PADS; p++) if (mcMem->on[mcCur][p][st]) mcHit(p, 0.85f);
}
static void mcQueue(uint8_t pat) {
    pat %= MC_PATS;
    if (drum2Playing && pat != mcCur) mcQueued = (int8_t)pat;
    else { mcCur = pat; mcQueued = -1; }
    char b[24];
    if (mcQueued >= 0) snprintf(b, sizeof b, "%d/%d A LA FIN DE LA MESURE", mcQueued + 1, MC_PATS);
    else snprintf(b, sizeof b, "%d/%d", mcCur + 1, MC_PATS);
    msgShow("PATTERN", b);
}
static void mcPatStep(int d) { mcEnsure(); mcQueue((uint8_t)(((mcQueued >= 0 ? mcQueued : mcCur) + d + MC_PATS) % MC_PATS)); }
static uint8_t mcCurPat() { return mcCur; }
static void mcPatClear() {
    if (!mcMem) return;
    memset(mcMem->on[mcCur], 0, sizeof mcMem->on[mcCur]);
    mcMem->len[mcCur] = g_seqInitLen;
    msgShow("PATTERN", "EFFACE");
}
static const char* mcPageLabel() { return kMcPageName[mcPage % MC_PAGES]; }
static void mcPageNext() { mcPage = (uint8_t)((mcPage + 1) % MC_PAGES); potPopupShow("PAGE", kMcPageName[mcPage]); }

// ==================== MACHINE HOOKS ====================
static CtrlLabels mcLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "MOTIF"};
    const char* const* n = kMcParamName[mcPage % MC_PAGES];
    return {"PAGE", n[0], n[1], n[2], n[3], "PLAY", "FX", "REC", "MOTIF"};
}
static void mcEnter(uint8_t prev) { (void)prev; mcEnsure(); }
static void mcExit(uint8_t next) { (void)next; mcRec = false; mcJoyTune = 0.0f; mcJoyDecay = 1.0f; }
static void mcButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the pattern
    if (!pressed) return;
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { mcRec = !mcRec; msgShow("REC", mcRec ? "ARME" : "OFF"); }
    if (btn == 3) mcPatStep(1);
}
static void mcKey(uint8_t row, uint8_t col, bool pressed) {
    mcEnsure();
    if (!mcMem || row >= KBD_NOTE_ROWS || col >= KBD_COLS || !pressed) return;
    const uint8_t c7 = (uint8_t)(KBD_COLS - 1 - col);
    if (row <= 1) {
        const uint8_t pad = (uint8_t)(row * 8 + c7);
        if (g_physHeld[3]) { g_physJoyUsed[3] = true; if (row == 0) mcQueue(c7); return; }   // B4 held + a pad of row 0: that pattern
        mcSel = pad;
        mcHit(pad, 0.9f);
        if (mcRec && drum2Playing) {               // REC: on the nearest step
            const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
            const bool next = millis() - drum2LastStepMs > stepMs / 2;
            mcMem->on[mcCur][pad][(drum2Step + (next ? 1 : 0)) % mcLen()] = 1;
        }
        return;
    }
    const uint8_t step = (uint8_t)((row == 3 ? 0 : 8) + c7);
    if (step >= mcLen()) return;                     // (8 steps: past the pattern)
    mcMem->on[mcCur][mcSel][step] ^= 1;
}
// The page's value k of the picked pad, as shown, and its place in its range (the pot popup's gauge).
static void mcFmt(int k, char* o, size_t n, float* norm) {
    const MachinePatch& p = mcMem->pad[mcSel];
    switch (mcPage * 4 + k) {
        case 0: snprintf(o, n, "%+d DEMI", (int)lroundf(p.tune)); *norm = (p.tune + 24) / 48.0f; break;
        case 1: snprintf(o, n, p.decay < 1.0f ? "%.0fMS" : "%.2fS", p.decay < 1.0f ? p.decay * 1000 : p.decay); *norm = logf(p.decay / 0.02f) / logf(4.0f / 0.02f); break;
        case 2: snprintf(o, n, "%d%%", (int)lroundf(p.level)); *norm = p.level / 100; break;
        case 3: snprintf(o, n, "%s", kMcModelName[p.model % MACHINE_MODELS]); *norm = p.model / (float)(MACHINE_MODELS - 1); potEnum(MACHINE_MODELS); break;
        case 4: snprintf(o, n, "%d%%", (int)lroundf(p.tone * 100)); *norm = p.tone; break;
        case 5: snprintf(o, n, "%d%%", (int)lroundf(p.noise * 100)); *norm = p.noise; break;
        case 6: snprintf(o, n, "%d%%", (int)lroundf(p.punch * 100)); *norm = p.punch; break;
        default: snprintf(o, n, "%d%%", (int)lroundf(p.drive * 100)); *norm = p.drive; break;
    }
}
static bool mcPotLive(int i, char* out, size_t n, float* norm) {
    if (!mcMem || i < 0 || i > 3) return false;
    mcFmt(i, out, n, norm);
    return true;
}
static void mcPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    mcEnsure();
    if (!mcMem) return;
    mcP2Acc += pots[1].rawDelta * 8.0f;          // P2: the page, 1/8 of a turn each
    if (fabsf(mcP2Acc) >= 1.0f) {
        const int m = (int)mcP2Acc; mcP2Acc -= (float)m;
        mcPage = (uint8_t)(((int)mcPage + m) % MC_PAGES + MC_PAGES) % MC_PAGES;
        potPopupShow("PAGE", kMcPageName[mcPage]);
    }
    MachinePatch& p = mcMem->pad[mcSel];
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_MACHINE * 4096 + mcPage * 64 + mcSel);
        auto stepped = [&](float per) { acc += d * per; const int m = (int)acc; acc -= (float)m; return m; };
        switch (mcPage * 4 + k) {
            case 0: p.tune = grvClamp(p.tune + (float)stepped(48.0f), -24.0f, 24.0f); break;
            case 1: p.decay = constrain(p.decay * exp2f(d * 7.0f), 0.02f, 4.0f); break;
            case 2: p.level = constrain(p.level + d * 100, 0.0f, 100.0f); break;
            case 3: p.model = grvClamp(p.model + stepped(24.0f), 0, MACHINE_MODELS - 1); break;
            case 4: p.tone = constrain(p.tone + d, 0.0f, 1.0f); break;
            case 5: p.noise = constrain(p.noise + d, 0.0f, 1.0f); break;
            case 6: p.punch = constrain(p.punch + d, 0.0f, 1.0f); break;
            default: p.drive = constrain(p.drive + d, 0.0f, 1.0f); break;
        }
        mcSendPad(mcSel);
        char vb[16]; float nm; mcFmt(k, vb, sizeof vb, &nm);
        potPopupShow(kMcParamName[mcPage][k], vb);
    }
}
static void mcTick() {
    // the joystick alone: JX the hits' pitch (+-12), JY their length (up longer); B4 held: the patterns (JX), clear (JY down)
    static bool hx = false, hy = false;
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = constrain(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (fm1ClearAsk) {
        if (!fm1ClearByEnc) { if (jx < -0.6f) fm1ClearSel = 0; else if (jx > 0.6f) fm1ClearSel = 1; }
        return;
    }
    if (seqLenJoy()) { mcJoyTune = 0.0f; mcJoyDecay = 1.0f; return; }   // F2 held + JY: x2 / /2
    if (joyUnderHold(3)) {
        if (fabsf(jx) > 0.6f) { if (!hx) mcPatStep(jx > 0 ? 1 : -1); hx = true; } else hx = false;
        if (jy > 0.6f) { if (!hy) fm1ClearAskOpen(9); hy = true; } else hy = false;
        return;
    }
    hx = hy = false;
    auto dz = [](float v) { return fabsf(v) < 0.08f ? 0.0f : (v > 0 ? v - 0.08f : v + 0.08f) / 0.92f; };
    mcJoyTune = dz(jx) * 12.0f;
    mcJoyDecay = exp2f(-dz(jy) * 2.0f);          // (JY positive: down, shorter)
}
static void mcDraw(char* buf, size_t bufN) {
    mcEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (mcQueued >= 0) snprintf(buf, bufN, "MACHINE %s %d P%d>P%d", drum2Playing ? "[>]" : "[ ]", bpm, mcCur + 1, mcQueued + 1);
    else               snprintf(buf, bufN, "MACHINE %s %d  P%d", drum2Playing ? "[>]" : "[ ]", bpm, mcCur + 1);
    oled.drawStr(0, 7, buf);
    oled.drawHLine(0, 9, 128);
    drawBtnRow(MODE_MACHINE, 17);
    if (!mcMem) return;
    for (int half = 0; half < (mcLen() > 8 ? 2 : 1); half++) {   // the picked pad's steps, rows of 8 (one row: 8 steps)
        const int cy = 18 + half * 15;
        for (int sc = 0; sc < 8; sc++) {
            const uint8_t step = (uint8_t)(half * 8 + sc);
            const int cx = sc * 16;
            const bool on = mcMem->on[mcCur][mcSel][step];
            const bool cur = drum2Playing && step == mcStepPlayed;
            if (cur) { oled.drawBox(cx, cy, 15, 14); if (!on) { oled.setDrawColor(0); oled.drawBox(cx + 2, cy + 3, 11, 8); oled.setDrawColor(1); } }
            else if (on) oled.drawBox(cx + 1, cy + 1, 13, 10);
            else oled.drawFrame(cx, cy, 15, 12);
        }
    }
    oled.drawHLine(0, 47, 128);
    oled.setFont(u8g2_font_4x6_tf);
    const unsigned long now = millis();
    for (uint8_t p = 0; p < MACHINE_PADS; p++) {   // the 16 pads, two rows as the keys
        const int cx = (p % 8) * 16, cy = 49 + (p / 8) * 9;
        if (p == mcSel) { oled.drawBox(cx, cy, 15, 8); oled.setDrawColor(0); }
        else oled.drawFrame(cx, cy, 15, 8);
        const char* nm = kMcShort[mcMem->pad[p].model % MACHINE_MODELS];
        oled.drawStr(cx + 2, cy + 6, nm);
        if (now - mcFlashMs[p] < 120) oled.drawHLine(cx + 2, cy + 6, 11);
        oled.setDrawColor(1);
    }
    const MachinePatch& P = mcMem->pad[mcSel];
    oled.setFont(u8g2_font_6x10_tf);
    snprintf(buf, bufN, "%d %s %s", mcSel + 1, kMcModelName[P.model % MACHINE_MODELS], kMcFamily[P.model < 8 ? 0 : P.model < 12 ? 1 : 2]);
    oled.drawStr(0, 76, buf);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawRBox(94, 68, 34, 10, 2);
    oled.setDrawColor(0); oled.drawStr(97, 76, kMcPageName[mcPage]); oled.setDrawColor(1);
    for (int k = 0; k < 4; k++) {
        char v[12]; float nm; mcFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), kMcParamName[mcPage][k], v);
        oled.drawStr(0, 86 + k * 8, buf);
    }
    oled.setFont(u8g2_font_4x6_tf);
    if (mcRec) { oled.drawRBox(0, 112, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(3, 118, "REC"); oled.setDrawColor(1); }
    oled.drawStr(26, 118, "JOY<> HAUTEUR  ^v DUREE");
    colRect(0, 18, 128, 30, GC_TEAL);   // (to the line under the steps, y 47)
    if (drum2Playing && mcStepPlayed < 16) colRect((mcStepPlayed & 7) * 16, 18 + (mcStepPlayed >> 3) * 15, 15, 14, GC_WHITE);
    static const uint8_t kCol[8] = {GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME, GC_CYAN, GC_BLUE, GC_VIOLET, GC_PINK};
    for (int c = 0; c < 8; c++) colRect(c * 16, 48, 16, 18, kCol[c]);
    colRect(88, 64, 40, 16, GC_TEAL);
    for (int k = 0; k < 4; k++) colRect(0, 80 + k * 8, 128, 8, GC_POT(k));
    if (mcRec) colRect(0, 112, 24, 8, GC_RED);
    colRect(24, 112, 104, 16, GC_GREY);
}
static bool mcPadUsed(uint8_t pad) {   // the pad has a step on in the current pattern
    for (int s = 0; s < mcLen(); s++) if (mcMem->on[mcCur][pad][s]) return true;
    return false;
}
static void mcLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= NUM_LEDS + 4) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        const uint8_t col7 = (uint8_t)(KBD_COLS - 1 - c), pad = (uint8_t)(r == 1 ? 8 + col7 : col7), hue = (uint8_t)(pad * 16);
        if (!mcMem) { leds[li] = CHSV(0, 0, 0); continue; }
        if (r >= 2) {
            const uint8_t step = (uint8_t)((r == 3 ? 0 : 8) + col7), ph = (uint8_t)(mcSel * 16);
            if (step >= mcLen()) { leds[li] = CHSV(0, 0, 0); continue; }   // (8 steps: the first board's 2nd row is off)
            const bool on = mcMem->on[mcCur][mcSel][step], cur = drum2Playing && step == mcStepPlayed;
            if (keyState[r][c])  leds[li] = CHSV(ph, 200, 255);
            else if (cur && on)  leds[li] = CHSV(0, 0, 255);
            else if (cur)        leds[li] = CHSV(ph, 255, 80);
            else if (on)         leds[li] = CHSV(ph, 240, 140);
            else                 leds[li] = CHSV(ph, 220, 10);
        } else {
            if (keyState[r][c] || now - mcFlashMs[pad] < 80) leds[li] = CHSV(hue, 180, 255);
            else if (pad == mcSel) leds[li] = CHSV(hue, 200, 120);
            else if (mcPadUsed(pad)) leds[li] = CHSV(hue, 220, 40);
            else                   leds[li] = CHSV(0, 0, 0);   // (2026-12-04, the owner: a drum the pattern does not use is off)
        }
    }
}
// The runner's metrics (simtMachine()): 0 voices sounding, 1 the pattern (1-based), 2 the picked pad's steps on, 3 the page,
// 4 the picked pad (1-based), 5 REC, 6 the picked pad's model (simtMachine()).
uint32_t simtMachine(int k) {
    switch (k) {
        case 0: return (uint32_t)audioMachineSounding();
        case 1: return mcCur + 1u;
        case 2: { uint32_t n = 0; if (mcMem) for (int s = 0; s < MC_STEPS; s++) n += mcMem->on[mcCur][mcSel][s]; return n; }
        case 3: return mcPage;
        case 4: return mcSel + 1u;
        case 5: return mcRec ? 1u : 0u;
        case 6: return mcMem ? (uint32_t)mcMem->pad[mcSel].model : 0u;
    }
    return 0;
}

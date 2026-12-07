// MODE_MOD: modulated FX on whatever plays (2026-12-01, the owner: "un mode MOD composé de FX modulant le son actuellement joué", from
// Overtone's modulation: LFOs, step modulators and random loops on any parameter). 16 recipes on the 4 x 4, each one of the master FX grid's
// FX (fxList[]) with an LFO on one of its parameters, synced to the tempo: a key switches its recipe on / off (4 at once: gModSlots[6..9],
// MOD's own, the FX automation keeps 0-3). Switching one on turns its FX on with the recipe's settings (refused like any FX when the CPU is
// short), off again when no recipe uses it. They keep running when the mode is left: the FX are the master's, on every mode's sound.
//   K1 PROFONDEUR  K2 VITESSE (1/16 .. 4 bars)  K3 FORME (SINUS TRI CARRE HASARD DEJA VU)  K4 CENTRE (the parameter's base): the recipe
//   touched last. B1 (HWV2) all off, B2 the LFOs back in phase (also at each bar's start while playing). F1 / PLAY the shared clock, F3 FX.

// ==================== MOD STATE ====================
#define MO_RECIPES 16
#define MO_SLOT0 6                                 // gModSlots[6..9]
#define MO_SLOTS 4
struct MoRecipe { const char* name; uint8_t fx, param; ModWaveShape shape; uint8_t beatIdx; float depth; float set[4]; };
static const float kMoBeats[] = {0.25f, 0.5f, 1.0f, 2.0f, 4.0f, 8.0f, 16.0f};   // an LFO cycle, in beats (1/16 .. 4 bars)
static const char* const kMoBeatName[] = {"1/16", "1/8", "1/4", "1/2", "1 MES", "2 MES", "4 MES"};
static const char* const kMoShapeName[MODSHAPE_COUNT] = {"SINUS", "TRI", "CARRE", "HASARD", "DEJA VU"};
#define NK NAN
static const MoRecipe kMoRecipes[MO_RECIPES] = {
    {"WOBBLE",  0, 0, MODSHAPE_SINE, 1, 0.8f, {900, 2.2f, NK, 0}},      // FILT's cutoff, LP
    {"SWEEP",   0, 0, MODSHAPE_TRI,  5, 0.9f, {1500, 1.6f, NK, 0}},
    {"DEJA VU", 0, 0, MODSHAPE_DJVU, 1, 0.7f, {1200, 2.0f, NK, 0}},
    {"HP SWP",  0, 0, MODSHAPE_TRI,  5, 0.7f, {400, 1.4f, NK, 1}},      // HP
    {"HACHE",  13, 3, MODSHAPE_TRI,  6, 0.5f, {1, NK, 1, 0.5f}},        // SLICER's length
    {"POMPE",  14, 1, MODSHAPE_SINE, 6, 0.3f, {1, 0.7f, 0.6f, NK}},     // DUCK's depth
    {"TREMOLO",10, 1, MODSHAPE_TRI,  5, 0.5f, {4, 0.6f, 0, 0}},
    {"PAN",    10, 1, MODSHAPE_SINE, 6, 0.3f, {3, 0.8f, 0, 1}},         // TREMOLO in PAN mode
    {"PHASER",  7, 3, MODSHAPE_SINE, 5, 0.6f, {0.7f, NK, NK, NK}},      // its feedback
    {"FLANGER", 4, 3, MODSHAPE_TRI,  6, 0.7f, {0.7f, NK, NK, NK}},
    {"CHORUS",  3, 0, MODSHAPE_SINE, 4, 0.4f, {0.6f, NK, NK, NK}},
    {"DLY WARP",5, 2, MODSHAPE_SH,   2, 0.5f, {0.5f, 4, 0.5f, 1}},       // DELAY's feedback, TAPE
    {"TAPE",    9, 0, MODSHAPE_SINE, 4, 0.8f, {0.4f, 0.3f, 0.35f, 1}},  // its wow
    {"CRUSH",   8, 1, MODSHAPE_SH,   0, 0.8f, {8, 4, 0.8f, NK}},        // its rate, random
    {"RING",   11, 0, MODSHAPE_SH,   1, 0.8f, {300, 0.5f, NK, 0}},
    {"REVERB",  2, 0, MODSHAPE_TRI,  5, 0.8f, {0.4f, NK, NK, NK}},      // a swell
};
#undef NK
struct MoState { bool on; int8_t slot; uint8_t beatIdx; ModWaveShape shape; float depth; };
static MoState s_mo[MO_RECIPES];
static bool    s_moInit = false, s_moFxOurs[16] = {};   // an FX MOD switched on (switched off again with its last recipe)
static uint8_t s_moSel = 0;
static uint32_t s_moFlashMs = 0;

static void moInit() {
    if (s_moInit) return;
    s_moInit = true;
    for (int i = 0; i < MO_RECIPES; i++) s_mo[i] = {false, -1, kMoRecipes[i].beatIdx, kMoRecipes[i].shape, kMoRecipes[i].depth};
}
static int moActiveCount() { int n = 0; for (const MoState& m : s_mo) n += m.on; return n; }
static void moSlotSync(int i) {   // the recipe's state into its modulation slot
    const MoState& m = s_mo[i];
    if (m.slot < 0) return;
    ModSlot& s = gModSlots[m.slot];
    s.shape = m.shape; s.depth = m.depth; s.bpmSync = false;
    s.rateHz = (float)bpm / 60.0f / kMoBeats[m.beatIdx];
}
static void moOff(int i) {
    MoState& m = s_mo[i];
    if (!m.on) return;
    m.on = false;
    if (m.slot >= 0) gModSlots[m.slot].active = false;   // (modSlotsTick10ms() puts the parameter back)
    m.slot = -1;
    const uint8_t fx = kMoRecipes[i].fx;
    bool used = false;
    for (int k = 0; k < MO_RECIPES; k++) used |= s_mo[k].on && kMoRecipes[k].fx == fx;
    if (!used && s_moFxOurs[fx] && fxList[fx].active) { overlayFxToggle(fx); s_moFxOurs[fx] = false; }
}
static void moOn(int i) {
    MoState& m = s_mo[i];
    if (m.on) return;
    int slot = -1;
    for (int k = MO_SLOT0; k < MO_SLOT0 + MO_SLOTS; k++) {
        bool taken = false;
        for (const MoState& o : s_mo) taken |= o.on && o.slot == k;
        if (!taken) { slot = k; break; }
    }
    if (slot < 0) { msgShow("MOD", "4 AU PLUS"); return; }
    const MoRecipe& r = kMoRecipes[i];
    if (!fxList[r.fx].active) {                     // its FX, with the recipe's settings
        for (int p = 0; p < 4; p++) if (!isnan(r.set[p])) fxList[r.fx].params[p] = r.set[p];
        overlayFxToggle(r.fx);
        if (!fxList[r.fx].active) return;           // (refused: the CPU, overlayFxToggle() said so)
        s_moFxOurs[r.fx] = true;
    }
    ModSlot& s = gModSlots[slot];
    s = ModSlot{};
    s.destKind = MODDEST_FX_PARAM; s.destA = r.fx; s.destB = r.param; s.active = true;
    m.on = true; m.slot = (int8_t)slot;
    moSlotSync(i);
}
static void moAllOff() { for (int i = 0; i < MO_RECIPES; i++) moOff(i); }
static void moResync() { for (const MoState& m : s_mo) if (m.on && m.slot >= 0) { gModSlots[m.slot].phase = 0.0f; } }

// ==================== MOD HOOKS ====================
static CtrlLabels moLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "-", "FX", "-"};
    return {"-", "PROFOND.", "VITESSE", "FORME", "CENTRE", "PLAY", "-", "FX", "-"};
}
static void moEnter(uint8_t prev) { (void)prev; moInit(); }
static void moButton(uint8_t btn, bool pressed) { (void)btn; (void)pressed; }
static bool moModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3 (hwv2ModeBtn())
    if (i == 0) { if (act) { moAllOff(); msgShow("MOD", "TOUT OFF"); } snprintf(lbl, n, "STOP"); return true; }
    if (i == 1) { if (act) { moResync(); msgShow("MOD", "EN PHASE"); } snprintf(lbl, n, "PHASE"); return true; }
    return false;
}
static void moKey(uint8_t row, uint8_t col, bool pressed) {
    moInit();
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int i = (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);   // the 4 x 4 from its top-left key
    s_moSel = (uint8_t)i;
    s_moFlashMs = millis();
    if (s_mo[i].on) moOff(i); else moOn(i);
}
static void moFmt(int k, char* o, size_t n, float* norm) {
    const MoState& m = s_mo[s_moSel];
    const MoRecipe& r = kMoRecipes[s_moSel];
    switch (k) {
        case 0: snprintf(o, n, "%d%%", (int)lroundf(m.depth * 100)); *norm = m.depth; break;
        case 1: snprintf(o, n, "%s", kMoBeatName[m.beatIdx]); *norm = m.beatIdx / 6.0f; potEnum(7); break;
        case 2: snprintf(o, n, "%s", kMoShapeName[m.shape % MODSHAPE_COUNT]); *norm = m.shape / (float)(MODSHAPE_COUNT - 1); potEnum(MODSHAPE_COUNT); break;
        default: {
            const FxEffect& e = fxList[r.fx];
            const float v = e.params[r.param];
            if (const char* en = fxEnumName(r.fx, r.param)) snprintf(o, n, "%s", en); else fmtFloat(o, n, v);
            *norm = e.paramMax[r.param] > e.paramMin[r.param] ? (v - e.paramMin[r.param]) / (e.paramMax[r.param] - e.paramMin[r.param]) : 0.0f;
        }
    }
}
static bool moPotLive(int i, char* out, size_t n, float* norm) { if (i < 0 || i > 3) return false; moInit(); moFmt(i, out, n, norm); return true; }
static void moPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    moInit();
    MoState& m = s_mo[s_moSel];
    static const char* const kName[4] = {"PROFONDEUR", "VITESSE", "FORME", "CENTRE"};
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_MOD * 4096 + s_moSel);
        auto stepped = [&](float per) { acc += d * per; const int s = (int)acc; acc -= (float)s; return s; };
        switch (k) {
            case 0: m.depth = constrain(m.depth + d, 0.0f, 1.0f); break;
            case 1: m.beatIdx = (uint8_t)grvClamp((int)m.beatIdx + stepped(10.0f), 0, 6); break;
            case 2: m.shape = (ModWaveShape)grvClamp((int)m.shape + stepped(8.0f), 0, MODSHAPE_COUNT - 1); break;
            default: {   // the parameter's base (what the LFO swings around), as the FX's own knob would move it
                const MoRecipe& r = kMoRecipes[s_moSel];
                FxEffect& e = fxList[r.fx];
                const float mn = e.paramMin[r.param], mx = e.paramMax[r.param];
                if (mx <= mn) break;
                const bool expo = r.fx == 0 && r.param == 0 && mn > 0.0f;
                const float cur = constrain(e.params[r.param], mn, mx);
                float nn = expo ? logf(cur / mn) / logf(mx / mn) : (cur - mn) / (mx - mn);
                nn = constrain(nn + d, 0.0f, 1.0f);
                e.params[r.param] = expo ? mn * powf(mx / mn, nn) : mn + (mx - mn) * nn;
                if (e.active) applyFxEffect(r.fx);
                break;
            }
        }
        moSlotSync(s_moSel);
        char vb[16]; float nm; moFmt(k, vb, sizeof vb, &nm);
        potPopupShow(kName[k], vb);
    }
}
static void moTick() {
    moInit();
    for (int i = 0; i < MO_RECIPES; i++) if (s_mo[i].on) moSlotSync(i);   // (the tempo may change)
    static uint8_t lastStep = 0xFF;
    if (drum2Playing && drum2Step == 0 && lastStep != 0) moResync();      // in phase with the bar
    lastStep = drum2Playing ? drum2Step : 0xFF;
}
static void moDraw(char* buf, size_t bufN) {
    moInit();
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "MOD %s %d  %d/4 ACTIFS", drum2Playing ? "[>]" : "[ ]", bpm, moActiveCount());
    oled.drawStr(0, 7, buf);
    oled.drawHLine(0, 9, 128);
    oled.setFont(u8g2_font_4x6_tf);
    for (int i = 0; i < MO_RECIPES; i++) {   // the 16 recipes, as on the keys (rows of 16 px on the tiles): on = filled, the picked one framed
        const int x = (i % 4) * 32, y = 10 + (i / 4) * 16;
        if (s_mo[i].on) { oled.drawRBox(x + 1, y, 30, 12, 2); oled.setDrawColor(0); }
        else oled.drawRFrame(x + 1, y, 30, 12, 2);
        oled.drawStr(x + 16 - oled.getStrWidth(kMoRecipes[i].name) / 2, y + 8, kMoRecipes[i].name);
        oled.setDrawColor(1);
        if (i == s_moSel) oled.drawFrame(x, y - 2, 32, 16);
    }
    // the picked recipe: its LFO drawn over one cycle, the dot where it is now
    const MoState& m = s_mo[s_moSel];
    const MoRecipe& r = kMoRecipes[s_moSel];
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "%s > %s", r.name, fxList[r.fx].name);
    oled.drawStr(0, 79, buf);
    const int gx = 0, gy = 81, gw = 64, gh = 14;
    oled.drawFrame(gx, gy, gw, gh);
    float hold = 0.0f;
    for (int x = 1; x < gw - 1; x++) {
        const float ph = (float)x / (gw - 2) * 6.2831853f;
        if (m.shape == MODSHAPE_SH || m.shape == MODSHAPE_DJVU) { if ((x % 8) == 1) hold = ((x * 7919) % 200 - 100) / 100.0f; }
        const float v = m.shape == MODSHAPE_SH || m.shape == MODSHAPE_DJVU ? hold : modWaveformSample(m.shape, ph, 0.0f);
        oled.drawPixel(gx + x, gy + gh / 2 - (int)lroundf(v * (gh / 2 - 2)));
    }
    if (m.on && m.slot >= 0) {
        const float ph = gModSlots[m.slot].phase / 6.2831853f;
        oled.drawVLine(gx + 1 + (int)(ph * (gw - 2)), gy + 1, gh - 2);
    }
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(70, 91, m.on ? "ACTIF" : "OFF");
    for (int k = 0; k < 4; k++) {
        static const char* const kName[4] = {"PROFOND.", "VITESSE", "FORME", "CENTRE"};
        char v[12]; float nm; moFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %-9s %s", GRV_POT_NUM(k), kName[k], v);
        oled.drawStr(0, 103 + k * 8, buf);
        colRect(0, 96 + k * 8, 128, 8, GC_POT(k));
    }
    for (int i = 0; i < MO_RECIPES; i++) colRect((i % 4) * 32, 8 + (i / 4) * 16, 32, 16, s_mo[i].on ? GC_VIOLET : GC_GREY);
    colRect(0, 72, 128, 24, GC_CYAN);
}
static void moLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int i = (KBD_NOTE_ROWS - 1 - r) * 4 + (KBD_COLS - 1 - c);
        const bool on = s_mo[i].on;
        uint8_t v = on ? 200 : 20;
        if (on && s_mo[i].slot >= 0) v = (uint8_t)(90 + 110 * (0.5f + 0.5f * sinf(gModSlots[s_mo[i].slot].phase)));   // pulsing with its LFO
        if (i == s_moSel && now - s_moFlashMs < 120) v = 255;
        leds[li] = CHSV((uint8_t)(160 + i * 6), on ? 220 : 120, v);
    }
}
// The runner's metrics (simtMod()): 0 recipes on, 1 the picked one (1-based), 2 its depth (%), 3 its speed index, 4 its shape, 5 its FX on
int simtMod(int k) {
    moInit();
    switch (k) {
        case 0: return moActiveCount(); case 1: return s_moSel + 1; case 2: return (int)lroundf(s_mo[s_moSel].depth * 100);
        case 3: return s_mo[s_moSel].beatIdx; case 4: return s_mo[s_moSel].shape; default: return fxList[kMoRecipes[s_moSel].fx].active;
    }
}

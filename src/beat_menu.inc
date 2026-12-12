// ==================== BEAT: the sequencers' length and groove (2026-12-12) ====================
// The owner: "pour tous les modes me permettant d'intéragir avec le séquenceur, je veux qu'un double clic sur F2 ouvre un menu de réglage
// de beat, avec le 16 - 32 - 64 step, mais aussi des réglages de swing me permettant d'accéder à des rythmiques beaucoup plus diverses.
// Je veux que ce sous menu se comporte pareil que celui de scale". A panel over the mode, as GAMME (src/scale_menu.inc): PAS (the current
// mode's pattern: 16 / 32 / 64, what the mode allows), GROOVE (a template of where each 16th of the bar falls), SWING (how much of the
// template: 0..100 %), HUMAIN (a random drift of each 16th, drawn again each bar). Encoder B turned / the joystick's Y = the line, A turned
// / the joystick's X = its value, B pushed = the next value; F2 pressed again or A pushed close it; the keys go on playing.
// F2 tapped in such a mode does its own job at once (REC...); a second short tap within 350 ms does it again (undone: REC back as it
// was) and opens the panel, as GAMME closes the FX grid its first tap opened: handleButton(). The second press counts at its release
// (held or with the joystick it is F2's own hold); a key, another button or an encoder detent between the taps cancels the window.
// GROOVE / SWING / HUMAIN are kept in the settings (g_set.groove / .swing / .human, the flash) and in projects; they move the shared
// clock's 16ths (main.cpp's shared tick: bmStepFactor()), so every sequencer on it follows (DRUMS adds its own grooves on top).
// Included at the end of main.cpp. HWV2 only for the double tap (the first board's buttons keep their own).

static bool s_bmOpen = false;
static uint8_t s_bmCur = 0;   // 0 PAS, 1 GROOVE, 2 SWING, 3 HUMAIN
#define BM_LINES 4

// The grooves: each 16th of the bar's offset in 16ths at SWING 100 % (+ = late); a step stays after the one before it.
struct BmGroove { const char* name; float off[16]; };
static const BmGroove kBmGrooves[] = {
    {"DROIT",    {0}},
    {"SWING 16", {0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f, 0, .5f}},                   // the odd 16ths late (MPC 75 % at 100)
    {"SWING 8",  {0, .33f, .67f, .83f, 0, .33f, .67f, .83f, 0, .33f, .67f, .83f, 0, .33f, .67f, .83f}}, // the off-beat 8th late, its 16ths between
    {"TRIOLET",  {0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f, 0, .333f}},     // the 16ths as triplets (2 : 1)
    {"SHUFFLE",  {0, .25f, .67f, .83f, 0, .25f, .67f, .83f, 0, .25f, .67f, .83f, 0, .25f, .67f, .83f}}, // the 8ths as triplets, the 16ths in them
    {"PUSH",     {0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f, 0, -.3f}},             // the odd 16ths early: it rushes
    {"LAZY",     {0, .15f, 0, .15f, .35f, .15f, 0, .15f, 0, .15f, 0, .15f, .35f, .15f, 0, .15f}},     // laid back, the snare's 2 and 4 late
    {"DILLA",    {0, .45f, -.12f, .45f, .25f, .45f, -.12f, .45f, 0, .45f, -.12f, .45f, .25f, .45f, -.12f, .45f}},   // drunk: 16ths late, 8ths early
    {"SAMBA",    {0, .12f, -.08f, .1f, 0, .12f, -.08f, .1f, 0, .12f, -.08f, .1f, 0, .12f, -.08f, .1f}},   // uneven 16ths, the partido alto's lilt
};
#define BM_GROOVES ((uint8_t)(sizeof kBmGrooves / sizeof kBmGrooves[0]))
static float s_bmJit[16];   // HUMAIN: each 16th's drift (-1..1), drawn at each bar's start (the 1st 16th stays on the beat)

static bool bmIsOpen() { return s_bmOpen; }
static void bmClose() { s_bmOpen = false; }
static AppMode s_bmMode = MODE_SAMPLE; static uint8_t s_bmEd = 0;   // the mode it was opened in (FM1 / DX7: its track)
static void bmOpen() { if (smIsOpen()) smClose(); s_bmOpen = true; s_bmCur = 0; s_bmMode = currentMode; s_bmEd = fmEd; }
// The modes that drive a sequencer
static bool bmMode(AppMode m) {
    if (m == MODE_MASTER) return false;   // (its F keys are the mixer's)
    return (kModes[m].flags & MF_SEQ) || m == MODE_FELUCA || m == MODE_RACK;
}
// The current mode's pattern length (-1: none here) and its range
static int bmLenGet() {
    if (currentMode == MODE_FELUCA) return fm1CurLen();
    return seqCurLen();
}
static int bmLenMax() {
    switch (currentMode) {
        case MODE_FELUCA: return FM1_STEPS;
        case MODE_RACK: return 128;
        case MODE_DRUMS2: return 64;
        default: return 16;   // SIREN, SAMPS, DRUM2
    }
}
static int bmLenMin() { return currentMode == MODE_DRUMS2 ? 8 : 16; }   // (DRUMS: 8 at least; the others 16)
static const int kBmLen[] = {8, 16, 32, 64};
enum { BM_NLEN = 4 };
static bool bmLenOk(int L) { return L >= bmLenMin() && L <= bmLenMax(); }
static void bmLenStep(bool twice) { if (currentMode == MODE_FELUCA) fm1LenChange(twice); else seqLenChange(twice); }
static void bmLenSet(int target) {
    const bool q = g_autoReplay;
    g_autoReplay = true;   // (the length popups: not over the panel)
    for (int k = 0; k < 6 && bmLenGet() > 0 && bmLenGet() < target; k++) bmLenStep(true);
    for (int k = 0; k < 6 && bmLenGet() > target; k++) bmLenStep(false);
    g_autoReplay = q;
}
static void bmChange(int d) {
    if (!d) return;
    switch (s_bmCur) {
        case 0: {   // PAS: the lengths the mode allows among 8 / 16 / 32 / 64 (2026-12-12, the owner: "si je passe de 8 à 16 STEP,
                    // je ne peux plus revenir à 8, dans DRUMS")
            const int cur = bmLenGet();
            if (cur < 0) return;
            int i = 0; while (i < BM_NLEN - 1 && kBmLen[i] < cur) i++;
            if (kBmLen[i] != cur && d > 0) i--;             // (between two: its next is the one above)
            for (int k = i + d; k >= 0 && k < BM_NLEN; k += d)
                if (bmLenOk(kBmLen[k])) { bmLenSet(kBmLen[k]); return; }
            return;
        }
        case 1: g_set.groove = (uint8_t)(((int)g_set.groove + d % BM_GROOVES + BM_GROOVES) % BM_GROOVES); break;
        case 2: g_set.swing = (uint8_t)grvClamp((int)g_set.swing + 5 * d, 0, 100); break;
        default: g_set.human = (uint8_t)grvClamp((int)g_set.human + 5 * d, 0, 100); break;
    }
    grvSettingsChanged();
}
static void bmEnc(int ea, int eb) {
    if (eb) s_bmCur = (uint8_t)grvClamp((int)s_bmCur + eb, 0, BM_LINES - 1);
    bmChange(ea);
}
static void bmPushB() {
    if (s_bmCur == 0) {   // PAS: the next length the mode allows, past the last back to the first (DRUMS 8 16 32 64 8)
        const int cur = bmLenGet();
        int next = -1, first = -1;
        for (int k = 0; k < BM_NLEN; k++) if (bmLenOk(kBmLen[k])) { if (first < 0) first = kBmLen[k]; if (next < 0 && kBmLen[k] > cur) next = kBmLen[k]; }
        if (cur >= 0 && first > 0) bmLenSet(next > 0 ? next : first);
        return;
    }
    if (s_bmCur >= 2 && ((s_bmCur == 2 ? g_set.swing : g_set.human) >= 100)) {   // (at the top: back to 0)
        (s_bmCur == 2 ? g_set.swing : g_set.human) = 0; grvSettingsChanged(); return;
    }
    bmChange(1);
}
static void bmTick() {   // loop(): the joystick, Y the line, X the value (repeated while held); closed when the mode has no sequencer
    static uint32_t nY = 0, nX = 0;
    // closed by the menu, or as soon as its mode is left (2026-12-12, the owner: "si je sors du mode, sors également des menus F2 ou F3")
    if (s_bmOpen && (menuOpen || !bmMode(currentMode) || currentMode != s_bmMode || (currentMode == MODE_FELUCA && fmEd != s_bmEd))) s_bmOpen = false;
    if (!s_bmOpen) { nY = nX = 0; return; }
    if (const int d = joyStepY(nY)) s_bmCur = (uint8_t)grvClamp((int)s_bmCur - d, 0, BM_LINES - 1);   // (up = the line above)
    const float jx = cachedJoyX / 64.0f;
    const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
    const uint32_t now = millis();
    if (!dx) nX = 0;
    else if (!nX || (int32_t)(now - nX) >= 0) { nX = now + (nX ? 150 : 350); bmChange(dx); }
}
// Where 16th s falls (in 16ths, + = late): the groove x SWING, + HUMAIN's drift, + `joySwing` on the odd ones (the rhythm modes'
// joystick, as before)
static float bmOffset(int s, float joySwing) {
    s &= 15;
    const uint8_t g = g_set.groove < BM_GROOVES ? g_set.groove : 0;
    float o = kBmGrooves[g].off[s] * (float)g_set.swing * 0.01f;
    if (s) o += s_bmJit[s] * (float)g_set.human * 0.0012f;   // (100 %: +-0.12 of a 16th)
    if (s & 1) o += joySwing;
    return o;
}
// The shared clock: how long 16th `step` lasts, x a straight 16th (main.cpp's shared tick; DRUMS's own groove schedules with it)
static void bmNewBar() {   // the shared clock at each bar's start: HUMAIN's drifts drawn again
    static uint32_t rng = 0x2545F491u;
    for (int i = 1; i < 16; i++) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; s_bmJit[i] = (float)(rng % 2001u) * 0.001f - 1.0f; }
}
static float bmStepFactor(int step, float joySwing) {
    const int s = step & 15;
    const float n = s == 15 ? 0.0f : bmOffset(s + 1, joySwing);   // (the bar's next 1st 16th: on the beat)
    const float f = 1.0f + n - bmOffset(s, joySwing);
    return f < 0.1f ? 0.1f : (f > 1.9f ? 1.9f : f);
}
static void bmDraw() {   // drawScreen(), over the mode
    if (!s_bmOpen) return;
    const int x = 8, y = 26, w = 112, h = 92;
    oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
    oled.drawFrame(x, y, w, h);
    oled.drawBox(x, y, w, 12);
    oled.setFont(u8g2_font_6x10_tf);
    oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "BEAT"); oled.setDrawColor(1);
    char v[4][16];
    const int L = bmLenGet();
    if (L < 0) snprintf(v[0], sizeof v[0], "--"); else snprintf(v[0], sizeof v[0], "%d", L);
    snprintf(v[1], sizeof v[1], "%s", kBmGrooves[g_set.groove < BM_GROOVES ? g_set.groove : 0].name);
    snprintf(v[2], sizeof v[2], "%d%%", g_set.swing);
    snprintf(v[3], sizeof v[3], "%d%%", g_set.human);
    static const char* const kLines[BM_LINES] = {"PAS", "GROOVE", "SWING", "HUMAIN"};
    for (int i = 0; i < BM_LINES; i++) {
        const int ly = y + 24 + i * 12;
        if (i == s_bmCur) { oled.drawBox(x + 2, ly - 9, w - 4, 11); oled.setDrawColor(0); }
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(x + 5, ly, kLines[i]);
        oled.setFont(u8g2_font_6x10_tf);
        oled.drawStr(x + w - 6 - oled.getStrWidth(v[i]), ly, v[i]);
        oled.setDrawColor(1);
    }
    // the bar's 16 16ths where they fall (the groove x SWING; HUMAIN not drawn)
    const int gx = x + 6, gw = w - 12, gy = y + 70;
    oled.drawHLine(gx, gy + 4, gw);
    for (int s = 0; s < 16; s++) {
        const float t = ((float)s + bmOffset(s, 0.0f)) / 16.0f;
        const int px = gx + (int)lroundf(t * (float)(gw - 1));
        oled.drawVLine(px, (s & 3) ? gy + 1 : gy - 2, (s & 3) ? 4 : 7);
    }
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(x + 4, y + 87, "B:LIGNE A:VAL F2:FIN");
    colRect(x, y, w, h, GC_WHITE);
    colRect(x, y, w, 12, GC_ORANGE);
    colRect(x + 2, y + 24 + s_bmCur * 12 - 9, w - 4, 11, GC_YELLOW);
    colRect(x, y + 66, w, 10, GC_CYAN);
}

// F2's double tap (handleButton(), HWV2): the window closes by itself (s_bmF2At in the past)
static void bmF2Tick() { if (s_bmF2At && (int32_t)(millis() - s_bmF2At) >= 0) s_bmF2At = 0; }

// Tests (the runner, the bridge): 0 open, 1 its line, 2 groove, 3 swing, 4 human, 5 the length, 6 a tap waiting, 7 the 1st 16th's length
int simtBeatMenu(int what) {
    switch (what) {
        case 0: return (int)s_bmOpen;
        case 1: return s_bmCur;
        case 2: return g_set.groove;
        case 3: return g_set.swing;
        case 4: return g_set.human;
        case 5: return bmLenGet();
        case 7: return (int)lroundf(bmStepFactor(0, 0.0f) * 1000.0f);   // the bar's 1st 16th's length (x 1000 of a straight one)
        default: return s_bmF2At ? 1 : 0;
    }
}

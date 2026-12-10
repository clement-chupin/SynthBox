// ==================== GAMME: the keyboard's scale (2026-12-07) ====================
// The owner: "pour tous les modes où je joue des notes, j'aimerais pouvoir choisir un scaling pour mon clavier, accessible dans un menu en
// double cliquant sur FX". A panel over the mode (as the REC panel, src/project.inc): GAMME (NoteMap's 12 scales) and TONIQUE (C..B).
// The keys go on playing while it is open (to hear the scale). Encoder B turned / the joystick's Y = the line, A turned / the joystick's X
// = its value, B pushed = the next value; FX pressed again, A pushed or the menu close it. The choice is kept in the settings (g_set.scale /
// .root, the flash) and applies to every mode whose keys play NoteMap's notes. On HWV2 the 16 keys are 16 different notes of the scale (hwv2NotesStride()), no
// key lit for the scale (2026-12-07, the owner: "je ne veux pas de touches allumées ou redondantes").
// Included at the end of main.cpp.

static bool s_smOpen = false;
static uint8_t s_smCur = 0;   // 0 GAMME, 1 TONIQUE

// The modes whose keys play notes through NoteMap (FM1 / FM2 but not a kit: its keys are sounds)
static bool scaleNoteMode(AppMode m) {
    switch (m) {
        case MODE_FELUCA: return !fm1IsKit(fm1Inst);
        case MODE_RACK: case MODE_SYSEQ: case MODE_303S: case MODE_303S2: case MODE_STONE: case MODE_LIGHTPLAY: return true;
        case MODE_SLICER: return slPitchOn();   // (PITCH PLAY)
        default: return false;
    }
}
static bool smIsOpen() { return s_smOpen; }
static void smOpen() { s_smOpen = true; s_smCur = 0; }
static void smClose() { s_smOpen = false; }
// The settings -> NoteMap (boot, and each change)
static void scaleApplySettings() {
    noteMap.setScale((Scale)(g_set.scale < SCALE_COUNT ? g_set.scale : 0));
    noteMap.setRoot(g_set.root % 12);
}
static void smChange(int d) {
    if (!d) return;
    if (s_smCur == 0) g_set.scale = (uint8_t)(((int)g_set.scale + d % SCALE_COUNT + SCALE_COUNT) % SCALE_COUNT);
    else g_set.root = (uint8_t)(((int)g_set.root + d % 12 + 12) % 12);
    scaleApplySettings();
    grvSettingsChanged();
}
static void smEnc(int ea, int eb) {
    if (eb) s_smCur = (uint8_t)grvClamp((int)s_smCur + eb, 0, 1);
    smChange(ea);
}
static void smPushB() { smChange(1); }
static void smTick() {   // loop(): the joystick, Y the line, X the value (repeated while held, as joyStepY())
    static uint32_t nY = 0, nX = 0;
    if (!s_smOpen) { nY = nX = 0; return; }
    if (const int d = joyStepY(nY)) s_smCur = (uint8_t)grvClamp((int)s_smCur - d, 0, 1);   // (up = the line above)
    const float jx = cachedJoyX / 64.0f;
    const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
    const uint32_t now = millis();
    if (!dx) nX = 0;
    else if (!nX || (int32_t)(now - nX) >= 0) { nX = now + (nX ? 150 : 350); smChange(dx); }
}
static void smDraw() {   // drawScreen(), over the mode
    if (!s_smOpen) return;
    const int x = 8, y = 26, w = 112, h = 92;
    oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
    oled.drawFrame(x, y, w, h);
    oled.drawBox(x, y, w, 12);
    oled.setFont(u8g2_font_6x10_tf);
    oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "GAMME"); oled.setDrawColor(1);
    const Scale sc = noteMap.getScale();
    const char* vals[2] = {scaleLongName(sc), noteNameOf(noteMap.getRoot())};
    static const char* const kLines[2] = {"GAMME", "TONIQUE"};
    for (int i = 0; i < 2; i++) {
        const int ly = y + 26 + i * 14;
        if (i == s_smCur) { oled.drawBox(x + 2, ly - 9, w - 4, 12); oled.setDrawColor(0); }
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(x + 5, ly, kLines[i]);
        oled.setFont(u8g2_font_6x10_tf);
        oled.drawStr(x + w - 6 - oled.getStrWidth(vals[i]), ly, vals[i]);
        oled.setDrawColor(1);
    }
    // its notes, from the tonic
    oled.setFont(u8g2_font_5x7_tf);
    char b[48]; int n = 0;
    const int z = scaleSizeOf(sc);
    for (int d = 0; d < z && n < (int)sizeof b - 4; d++)
        n += snprintf(b + n, sizeof b - n, "%s%s", d ? (z > 7 ? "" : " ") : "", noteNameOf(noteMap.getRoot() + scaleInterval(sc, d)));
    oled.drawStr(x + 4, y + 62, b);
    oled.drawStr(x + 4, y + 76, "B: LIGNE  A: VALEUR");
    oled.drawStr(x + 4, y + 86, "FX: FERMER");
    colRect(x, y, w, h, GC_WHITE);                // (exact rows since the colours are 4 x 1 strips, 2026-12-08)
    colRect(x, y, w, 12, GC_VIOLET);
    colRect(x + 2, y + 26 + s_smCur * 14 - 9, w - 4, 12, GC_YELLOW);
    colRect(x, y + 55, w, 8, GC_CYAN);
}

// Tests (the simulator's runner, the board's bridge): 0 the scale, 1 the tonic, 2 the panel open, 3 its line
int simtScale(int what) { return what == 0 ? (int)noteMap.getScale() : what == 1 ? (int)noteMap.getRoot() : what == 2 ? (int)s_smOpen : (int)s_smCur; }
// The note HWV2's key (row, col of the 4 x 4, from its top-left) plays in the current layout (-1: no board of 20 keys)
int simtPadNote(int r, int c) {
#ifdef GRVEP_HWV2
    int vr, vc;
    hwv2PadToGrid(hwv2Page(), hwv2Layout(), r, c, &vr, &vc);
    return noteMap.getMidiNote((uint8_t)vr, (uint8_t)vc);
#else
    (void)r; (void)c; return -1;
#endif
}

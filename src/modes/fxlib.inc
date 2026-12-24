// ==================== MODE_FXLIB ("FX"): F3's 16 cells picked from the FX library (2026-12-19) ====================
// The owner: "que tous les FX soient simplement des module paramêtrable, et qu'on puisse avoir une liste plus longue que 16 FX. Il faut
// donc un mode où on peut choisir les 16 modules qu'on met dans le menu FX de F3". AUTRE tab. The 4 x 4 keys = F3's 16 cells as F3 lays
// them out (a key picks its cell); encoder B / the joystick's Y = the library's FX put in that cell (at once; an FX already in another
// cell swaps with it until 2026-12-23: now the same FX may sit in two cells, two instances with their own values); encoder A / the
// joystick's X = the cell. B1 USINE (B1 again: the factory grid),
// B2 ESSAYER (F3's grid opened over the mode), B3 the cell's FX switched on / off (heard at once). The grid is
// g_set.fxGrid (the settings, saved 0.8 s after a change).

static uint8_t s_flCell = 0;          // the cell picked (column-major as F3: (3 - row) + (7 - col) * 4)
static bool    s_flResetAsk = false;  // USINE asked (B1 again: done)

static void flSet(int cell, int fx) {   // the library's fx into a cell (the cell's FX off first, its new module at its factory values)
    if (cell < 0 || cell >= FX_GRID || fx < 0 || fx >= FX_LIB_N) return;
    if (fxList[cell].active) overlayFxToggle((uint8_t)cell);
    g_fxGrid[cell] = (uint8_t)fx;
    fxCellSetLib(cell, fx);
    grvSettingsChanged();
}
static void flStep(int d) {   // the cell's FX: the library's next / previous
    if (!d) return;
    s_flResetAsk = false;
    const int n = FX_LIB_N;
    flSet(s_flCell, ((int)fxLibOf(s_flCell) + d % n + n) % n);
}
static void flCellStep(int d) { s_flResetAsk = false; s_flCell = (uint8_t)((s_flCell + d + FX_GRID * 4) % FX_GRID); }
// JX: a column, in reading order (2026-12-23, the owner: "on reste coincé sur la même ligne": +-4 wrapped within the row): past the
// row's end the next row's first cell, before its start the previous row's last
static void flCellMoveX(int d) {
    s_flResetAsk = false;
    int col = s_flCell / 4, row = s_flCell % 4;   // (column-major: row 0 = the top line on screen)
    col += d;
    if (col > 3) { col = 0; row = (row + 1) % 4; } else if (col < 0) { col = 3; row = (row + 3) % 4; }
    s_flCell = (uint8_t)(row + col * 4);
}
static void flEnter(uint8_t prev) { (void)prev; s_flResetAsk = false; }
static void flB1() {
    if (!s_flResetAsk) { s_flResetAsk = true; msgShow("GRILLE D'USINE ?", "B1: OUI"); return; }
    s_flResetAsk = false;
    for (int c = 0; c < FX_GRID; c++) flSet(c, kSetFactory.fxGrid[c]);
    grvSettingsChanged();
    msgShow("FX", "GRILLE D'USINE");
}
static void flB2() { s_flResetAsk = false; s_overlay = OVERLAY_FX; s_overlayCloseAt = 0; }
static void flB3() { s_flResetAsk = false; overlayFxToggle(s_flCell); }
static void flButton(uint8_t btn, bool pressed) {   // the old buttons (HWV1's B1 B2 B4)
    if (!pressed) return;
    if (btn == 0) flB1(); else if (btn == 1) flB2(); else if (btn == 3) flB3();
}
static bool flModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3
    if (act) { if (i == 0) flB1(); else if (i == 1) flB2(); else flB3(); }
    snprintf(lbl, n, "%s", i == 0 ? (s_flResetAsk ? "OUI" : "USINE") : i == 1 ? "ESSAYER" : (fxList[s_flCell].active ? "COUPER" : "ECOUTER"));
    return true;
}
static void flKey(uint8_t row, uint8_t col, bool pressed) {
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    s_flResetAsk = false;
    s_flCell = (uint8_t)((3 - row) + (7 - col) * 4);
}
static bool flEnc(int ea, int eb) { if (eb) flStep(eb); if (ea) flCellStep(ea); return true; }
static void flPots() {}
static void flTick() {
    static uint32_t ny = 0, nx = 0;
    if (menuOpen || s_overlay != OVERLAY_NONE) return;
    if (const int d = joyStepY(ny)) flStep(d);
    const float jx = cachedJoyX / 64.0f;
    const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
    const uint32_t ms = millis();
    if (!dx) nx = 0; else if (!nx || (int32_t)(ms - nx) >= 0) { flCellMoveX(dx); nx = ms + (nx ? 200 : 400); }   // (X: a column, then the next line)
}
static CtrlLabels flLabels() {
#ifdef GRVEP_HWV2
    return {"-", "-", "-", "-", "-", "-", "-", "-", "-"};   // (F1-F4: nothing; B1-B3: flModeBtn())
#else
    return {"-", "-", "-", "-", "-", "USINE", "ESSAYER", "-", "ECOUTER"};
#endif
}
static void flLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int li = crdToIdx((KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c), 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int cell = (3 - r) + (7 - c) * 4;
        if (cell == s_flCell) leds[li] = CRGB(200, 200, 200);
        else leds[li] = CHSV((uint8_t)(fxLibOf(cell) * 32), 255, fxList[cell].active ? 160 : 40);
    }
}
static void flDraw(char* buf, size_t bufN) {
    (void)buf; (void)bufN;
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(2, 9, "FX");
    oled.setFont(u8g2_font_5x7_tf);
    char b[32];
    snprintf(b, sizeof b, "CASE %d  %d FX", s_flCell + 1, FX_LIB_N);
    oled.drawStr(126 - oled.getStrWidth(b), 8, b);
    oled.drawHLine(0, 11, 128);
    colRect(0, 0, 128, 11, GC_YELLOW);
    // F3's grid as it shows (column-major), the cell picked framed twice
    const int gx = 0, gy = 13, cw = 32, ch = 10;
    oled.setFont(u8g2_font_4x6_tf);
    for (int i = 0; i < FX_GRID; i++) {
        const int x = gx + (i / 4) * cw, y = gy + (i % 4) * ch;
        oled.drawFrame(x, y, i / 4 == 3 ? cw : cw + 1, ch + 1);   // (shared borders)
        if (fxList[i].active) { oled.drawBox(x + 1, y + 1, cw - 2, ch - 2); oled.setDrawColor(0); }
        oled.drawStr(x + 2, y + 7, kFxLib[fxLibOf(i)].name);
        oled.setDrawColor(1);
        if (i == s_flCell) { oled.drawFrame(x + 1, y + 1, cw - 2, ch - 2); colRect(x, y, cw, ch, GC_YELLOW); }
    }
    // the library around the cell's FX: the one picked boxed, "*" those in another cell too, its first values' names
    const int ly = gy + 4 * ch + 4, rows = 7, sel = fxLibOf(s_flCell), n = FX_LIB_N;
    int top = sel - rows / 2; if (top > n - rows) top = n - rows; if (top < 0) top = 0;
    oled.setFont(u8g2_font_5x7_tf);
    for (int k = 0; k < rows && top + k < n; k++) {
        const int fi = top + k, y = ly + k * 9;
        bool inGrid = false;
        for (int c = 0; c < FX_GRID; c++) if (c != s_flCell && fxLibOf(c) == fi) inGrid = true;
        if (fi == sel) { oled.drawBox(0, y, 128, 9); oled.setDrawColor(0); }
        const module_type_t t = (module_type_t)kFxLib[fi].type;
        snprintf(b, sizeof b, "%c %-8s %s", inGrid ? '*' : ' ', kFxLib[fi].name, rack_mparam_count(t) > 0 ? rack_mparam_label(t, 0) : "");
        oled.drawStr(2, y + 7, b);
        oled.setDrawColor(1);
        if (fi == sel) colRect(0, y, 128, 9, GC_YELLOW);
    }
}
// The runner's metrics: 0 the cell picked, 1 its FX (the library's index), 2 the library's size, 3 USINE asked
int simtFxLib(int k) {
    switch (k) {
        case 0: return s_flCell;
        case 1: return fxLibOf(s_flCell);
        case 2: return FX_LIB_N;
        case 3: return s_flResetAsk ? 1 : 0;
    }
    return 0;
}

// The INDUSTRIEL skin (2026-12-01, the owner: "le mode jeu et le mode industriel soient des skins complètement différents l'un de l'autre.
// Actuellement, j'ai l'impression que le mode industriel est juste un changement de couleur"; "inspiré de behringer, korg, tb 303"): a
// hardware panel rather than a game. Its own menu (an amber LCD with the bank and the mode in big letters, the six tabs as function keys
// with their LEDs, the modes as key caps, on a brushed steel panel with screws: the background canvas, include/grv_color.h), its own
// chrome on the modes (the header as a label strip, the status strip with a 7-segment tempo, the popups as riveted cream plates) and its
// palette / background (main.cpp's "THEMES": kTheme_INDUSTRIEL_*). The modes' own drawing is unchanged. Picked by PARAM's INTERFACE
// (g_set.ui == UI_INDUS); MINIMALISTE is the plain interface of before, JEU the world map (src/menu_game.inc). Included at the end of
// main.cpp (it sees its statics). On the first board (1 bit) the menu keeps its shapes; the colours are HWV2's.

// ---- a 7-segment number (the LCDs): digits dw x dh pixels, a segment 2 px thick ----
static void indusSeg7(int x, int y, int value, int digits, int dw, int dh, bool lead0 = false) {
    static const uint8_t kSeg[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};   // a b c d e f g
    char s[8];
    snprintf(s, sizeof s, lead0 ? "%0*d" : "%*d", digits, value);
    const int h2 = dh / 2;
    for (int i = 0; s[i] && i < digits; i++) {
        if (s[i] < '0' || s[i] > '9') continue;
        const uint8_t m = kSeg[s[i] - '0'];
        const int x0 = x + i * (dw + 3);
        if (m & 0x01) oled.drawBox(x0 + 1, y, dw - 2, 2);                 // a
        if (m & 0x02) oled.drawBox(x0 + dw - 2, y + 1, 2, h2 - 1);        // b
        if (m & 0x04) oled.drawBox(x0 + dw - 2, y + h2 + 1, 2, h2 - 1);   // c
        if (m & 0x08) oled.drawBox(x0 + 1, y + dh - 1, dw - 2, 2);        // d
        if (m & 0x10) oled.drawBox(x0, y + h2 + 1, 2, h2 - 1);            // e
        if (m & 0x20) oled.drawBox(x0, y + 1, 2, h2 - 1);                 // f
        if (m & 0x40) oled.drawBox(x0 + 1, y + h2, dw - 2, 2);            // g
    }
}
// a screw head on the canvas (HWV2) and a cross in 1 bit
static void indusScrew(int cx, int cy) {
    colBgDisc(cx, cy, 3, GC_GREY);
    colBgPx(cx - 1, cy + 1, GC_BLACK); colBgPx(cx, cy, GC_BLACK); colBgPx(cx + 1, cy - 1, GC_BLACK);
}
// the brushed steel panel (the canvas): DARK with lighter streaks, deterministic
static void indusPanel(int y0, int y1) {
    colBgRect(0, y0, 128, y1 - y0, GC_DARK);
    uint32_t r = 0x303u;
    for (int y = y0 + 1; y < y1; y += 2) {
        r = r * 1664525u + 1013904223u;
        int x = (int)(r >> 27);
        while (x < 128) {
            r = r * 1664525u + 1013904223u;
            const int l = 6 + (int)((r >> 24) & 15);
            colBgRect(x, y, l, 1, (r >> 20) & 1 ? GC_BLACK : GC_GREY);
            x += l + 10 + (int)((r >> 16) & 31);
        }
    }
}

// ==================== THE MENU ====================
// Classic menu's state and navigation (menuCategory = the bank, menuOnTabBar, menuRow / menuCol in menuCols() columns): only the drawing
// differs. 0..29: the LCD; 30..51: the six bank keys; 52..127: the modes' key caps (3 rows of 24 shown, scrolled).
static void indusMenuDraw() {
    const bool hw =
#ifdef GRVEP_HWV2
        colBgBegin();
#else
        false;
#endif
    if (hw) {
        indusPanel(0, 128);
        colBgRRect(2, 2, 124, 26, 3, GC_BLACK);                // the LCD's window
        colBgRect(4, 4, 120, 22, GC_BLACK);
        indusScrew(4, 125); indusScrew(123, 125);
    }
    // ---- the LCD: the bank (and its number), then the mode under the cursor (or the bank) in big letters, the tempo on the right
    oled.drawRFrame(2, 2, 124, 26, 3);
    oled.setFont(u8g2_font_4x6_tf);
    char b[32];
    snprintf(b, sizeof b, "BANK %d/%d  %s", menuCategory + 1, MENU_TAB_COUNT, menuTabName(menuCategory));
    oled.drawStr(6, 10, b);
    const uint8_t catSize = menuCatSize(menuCategory);
    const char* big = menuTabName(menuCategory);
    if (!menuOnTabBar && catSize) {
        const uint8_t idx = (uint8_t)(menuRow * menuCols() + menuCol);
        if (idx < catSize) big = menuLabels[menuCatItem(menuCategory, idx)];
    }
    oled.setFont(u8g2_font_9x18_tf);
    oled.drawStr(6, 26, big);
    indusSeg7(98, 6, (int)lroundf(bpmF()), 3, 6, 10);
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(101, 25, "BPM");
    colRect(0, 0, 128, 32, GC_ORANGE, GC_BLACK);                // (amber on black)
    // ---- the six bank keys, each with its LED (the bank shown: lit; the cursor on the bank row: the key pressed)
    for (int t = 0; t < MENU_TAB_COUNT; t++) {
        const int x = 2 + t * 21;
        const bool shown = t == menuCategory, cur = shown && menuOnTabBar;
        if (hw) {
            colBgDisc(x + 9, 33, 1, shown ? GC_RED : GC_BLACK);
            colBgRRect(x, 36, 19, 9, 2, cur ? GC_ORANGE : GC_GREY);
            colBgRect(x + 1, 44, 17, 1, GC_BLACK);              // (its shadow)
        }
        else { if (cur) oled.drawRBox(x, 36, 19, 9, 2); else oled.drawRFrame(x, 36, 19, 9, 2); }   // (1 bit: the shapes)
        oled.setFont(u8g2_font_4x6_tf);
        char l[4] = {menuTabName(t)[0], menuTabName(t)[1], menuTabName(t)[2], 0};
        oled.drawStr(x + (19 - oled.getStrWidth(l)) / 2, 54, l);
    }
    colRect(0, 48, 128, 8, GC_SAND, GC_UNSET);                  // (the silkscreen under the keys)
    // ---- the modes as key caps: 3 columns (menuCols()) on the tiles (x 0 / 44 / 88), rows of 24 (a cap of 16 and its label strip)
    if (!catSize) {
        oled.setFont(u8g2_font_5x7_tf);
        const char* e = "AUCUN MODE RECENT";
        oled.drawStr((128 - oled.getStrWidth(e)) / 2, 80, e);
        colRect(0, 72, 128, 8, GC_SAND, GC_UNSET);
        return;
    }
    const uint8_t rows = (uint8_t)((catSize + menuCols() - 1) / menuCols()), vis = 3;
    const uint8_t scroll = (!menuOnTabBar && menuRow >= vis) ? (uint8_t)(menuRow - vis + 1) : 0;
    for (uint8_t vr = 0; vr < vis; vr++) {
        const uint8_t r = (uint8_t)(scroll + vr);
        if (r >= rows) break;
        for (uint8_t c = 0; c < menuCols(); c++) {
            const uint8_t idx = (uint8_t)(r * menuCols() + c);
            if (idx >= catSize) continue;
            const MenuItem it = menuCatItem(menuCategory, idx);
            const int CW = menuColW(), KW = CW - 6, x = c * CW, y = 56 + vr * 24;   // (the theme's COLONNES: caps 58 / 38 / 26 wide)
            const bool cur = !menuOnTabBar && r == menuRow && c == menuCol;
            if (hw) {
                colBgRRect(x + 2, y, KW, 15, 2, cur ? GC_ORANGE : GC_GREY);
                colBgRect(x + 3, y + 15, KW - 2, 1, GC_BLACK);
                colBgDisc(x + 7, y + 19, 1, cur ? GC_RED : GC_BLACK);   // its LED, under the cap
            }
            else { if (cur) oled.drawRBox(x + 2, y, KW, 15, 2); else oled.drawRFrame(x + 2, y, KW, 15, 2); }   // (1 bit: the shapes)
            oled.setFont(u8g2_font_5x7_tf);
            const char* lb = menuLabels[it];
            if (cur && !hw) oled.setDrawColor(0);
            oled.drawStr(x + 2 + (KW - oled.getStrWidth(lb)) / 2, y + 11, lb);
            oled.setDrawColor(1);
            colRect(x, y, CW, 16, GC_BLACK, GC_UNSET);                  // (dark text on the caps: the canvas is the cap)
        }
    }
    if (scroll > 0) oled.drawTriangle(124, 53, 121, 56, 127, 56);
    if (scroll + vis < rows) oled.drawTriangle(124, 127, 121, 124, 127, 124);
}

// ==================== THE CHROME (HWV2) ====================
// A popup as a riveted plate: cream, black text (colours of the tiles it covers), its frame doubled, a rivet in each corner.
static void indusPlate(int x, int y, int w, int h) {
    oled.drawFrame(x, y, w, h);
    oled.drawFrame(x + 2, y + 2, w - 4, h - 4);
    for (int i = 0; i < 4; i++) oled.drawPixel(i & 1 ? x + w - 5 : x + 4, i & 2 ? y + h - 5 : y + 4);
    colRect(x, y, w, h, GC_BLACK, GC_SAND);
}
#ifdef GRVEP_HWV2
// The modes' header (rows 0..7): a label strip, dark text on orange; the rest cream on the panel.
static void indusColTheme() {
    if (!menuOpen) colFillUnset(0, 7, GC_BLACK, GC_ORANGE);
    colFillUnset(0, 127, GC_WHITE, GC_UNSET);   // (the background left to the theme: the steel panel shows)
}
// The status strip (rows 128..159): an LCD with the tempo in 7 segments and the transport, the mode's B1..B3 as labelled keys.
static void indusStrip() {
    indusColTheme();
    oled.setDrawColor(0); oled.drawBox(0, 128, 128, 32); oled.setDrawColor(1);
    oled.drawRFrame(2, 131, 50, 17, 2);                          // the LCD
    indusSeg7(5, 134, (int)lroundf(bpmF()), 3, 6, 10);
    if (drum2Playing) oled.drawTriangle(36, 134, 36, 144, 44, 139); else oled.drawBox(36, 135, 8, 8);
    colRect(0, 128, 56, 24, GC_ORANGE, GC_BLACK);
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(58, 138, "GRVEP");
    oled.drawStr(58, 145, menuOpen ? "MENU" : kModes[currentMode].name);
    colRect(56, 128, 72, 24, GC_SAND, GC_UNSET);
    for (int i = 0; i < 3; i++) {                                // B1..B3: a key, its label silkscreened beside
        char l[12], b[16];
        const int x = i * 44;
        if (!hwv2ModeBtn(i, l, sizeof l, false)) { oled.drawFrame(x + 1, 151, 6, 7); continue; }
        oled.drawBox(x + 1, 151, 6, 7);
        snprintf(b, sizeof b, "%s", l);
        oled.drawStr(x + 9, 157, b);
        colRect(x, 152, 44, 8, GC_WHITE, GC_UNSET);
    }
    oled.setFont(u8g2_font_6x10_tf);
}
#endif

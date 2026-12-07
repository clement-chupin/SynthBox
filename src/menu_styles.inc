// Two more navigations of the main menu (2026-12-05, the owner: "une manière de naviguer différente aussi"; picked: a vertical list, a
// carousel, the grid with 2 / 3 / 4 columns): g_set.ui == UI_LIST / UI_CAROUSEL, a theme's NAV=LISTE / CARROUSEL. The state is every
// menu's (menuCategory, menuOnTabBar, menuRow / menuCol); menuMove() gives the moves (the list: up / down, right enters, left goes back;
// the carousel: left / right turn it, wrapping, down enters, up goes back), menuCols() 1 / every mode on one row. Icons: the theme's
// sprites (mode_<label>, onglet_<name>), else menu_game.inc's glyphs and logos.

static float s_msPos = 0.0f;                 // the carousel's place, eased towards the chosen one
static unsigned long s_msMs = 0;
static bool s_msWasTab = true;

static uint8_t msItemCol(MenuItem it) {
#ifdef GRVEP_HWV2
    return modeAccent(menuItemAppMode(it));
#else
    (void)it; return GC_WHITE;
#endif
}

// ---- the list: rows of 20 (icon, name, a count or an arrow), the chosen one filled with its colour
static void msDrawList(unsigned long t) {
    const bool tabs = menuOnTabBar;
    const int n = tabs ? MENU_TAB_COUNT : menuCatSize(menuCategory);
    const int cur = tabs ? menuCategory : menuCol + menuRow;    // (one column: menuRow is the line)
    const int RH = 20, Y0 = 16, vis = 5;
    const int scroll = cur >= vis ? cur - vis + 1 : 0;
#ifdef GRVEP_HWV2
    colBgRect(0, 0, 128, 128, GC_BLACK);
#endif
    // the header: where we are
    oled.setFont(u8g2_font_6x10_tf);
    const char* h = tabs ? "MENU" : menuTabName(menuCategory);
    oled.drawStr(4, 11, h);
    oled.setFont(u8g2_font_4x6_tf);
    const char* hint = tabs ? "> ENTRER" : "< RETOUR";
    oled.drawStr(124 - oled.getStrWidth(hint), 10, hint);
    oled.drawHLine(0, 14, 128);
    colRect(0, 0, 128, 16, tabs ? GC_WHITE : gmLandCol(menuCategory), GC_BLACK);
    if (!n) { oled.setFont(u8g2_font_5x7_tf); const char* e = "AUCUN MODE RECENT"; oled.drawStr((128 - oled.getStrWidth(e)) / 2, 64, e); return; }
    for (int v = 0; v < vis; v++) {
        const int i = scroll + v; if (i >= n) break;
        const int y = Y0 + v * RH;
        const bool sel = i == cur;
        const uint8_t col = tabs ? gmLandCol(i) : msItemCol(menuCatItem(menuCategory, (uint8_t)i));
#ifdef GRVEP_HWV2
        colBgRect(0, y, 128, RH - 2, sel ? col : GC_DARK);
        colBgRect(0, y, 4, RH - 2, col);                            // its colour as a tab on the left
#else
        if (sel) oled.drawRFrame(0, y, 128, RH - 2, 3);
#endif
        const int ix = 15, iy = y + RH / 2 - 1;
        if (tabs) {
            if (!thTabIcon(i, ix, iy)) { gmLogo(i, ix, iy, t); }
        } else {
            const MenuItem it = menuCatItem(menuCategory, (uint8_t)i);
            if (!thModeIcon(it, ix, iy)) gmGlyph(it, ix, iy, t);
        }
        oled.setFont(sel ? u8g2_font_6x10_tf : u8g2_font_5x7_tf);
        const char* nm = tabs ? gmLandName(i) : menuLabels[menuCatItem(menuCategory, (uint8_t)i)];
        oled.drawStr(30, y + (sel ? 13 : 12), nm);
        oled.setFont(u8g2_font_4x6_tf);
        char r[8];
        if (tabs) snprintf(r, sizeof r, "%d", menuCatSize((uint8_t)i)); else snprintf(r, sizeof r, "%s", sel ? ">" : "");
        oled.drawStr(122 - oled.getStrWidth(r), y + 12, r);
        colRect(0, y, 128, RH - 2, sel ? GC_BLACK : GC_WHITE);
        if (sel) colRect(0, y, 128, RH - 2, GC_BLACK, GC_UNSET);
    }
    if (scroll + vis < n) oled.drawTriangle(124, 126, 127, 122, 121, 122);
    if (scroll > 0) oled.drawTriangle(124, 15, 127, 19, 121, 19);
}

// ---- the carousel: the chosen one big in the middle, its neighbours smaller on each side, turning
static void msCard(int cx, int cy, int w, int h, bool big, int idx, bool tabs, unsigned long t) {
    const uint8_t col = tabs ? gmLandCol(idx) : msItemCol(menuCatItem(menuCategory, (uint8_t)idx));
#ifdef GRVEP_HWV2
    colBgRRect(cx - w / 2 + 2, cy - h / 2 + 3, w, h, 5, GC_BLACK);   // its shadow
    colBgRRect(cx - w / 2, cy - h / 2, w, h, 5, big ? col : GC_DARK);
    if (!big) colBgRRect(cx - w / 2, cy - h / 2, w, 4, 2, col);
#else
    if (big) oled.drawRFrame(cx - w / 2, cy - h / 2, w, h, 5); else oled.drawFrame(cx - w / 2, cy - h / 2, w, h);
#endif
    const int iy = cy - (big ? 8 : 4);
    bool spr;
    if (tabs) { spr = thTabIcon(idx, cx, iy); if (!spr) gmLogo(idx, cx, iy, t); }
    else { const MenuItem it = menuCatItem(menuCategory, (uint8_t)idx); spr = thModeIcon(it, cx, iy); if (!spr) gmGlyph(it, cx, iy, t); }
    const char* nm = tabs ? gmLandShort(idx) : menuLabels[menuCatItem(menuCategory, (uint8_t)idx)];
    oled.setFont(big ? u8g2_font_6x10_tf : u8g2_font_4x6_tf);
    const int tw = oled.getStrWidth(nm);
    if (big || tw < w - 2) oled.drawStr(cx - tw / 2, cy + h / 2 - (big ? 6 : 4), nm);
    colRect(cx - w / 2, cy - h / 2, w, h, big ? GC_BLACK : GC_WHITE);
}
static void msDrawCarousel(unsigned long t) {
    const bool tabs = menuOnTabBar;
    const int n = tabs ? MENU_TAB_COUNT : menuCatSize(menuCategory);
    const int cur = tabs ? menuCategory : menuCol;
    if (tabs != s_msWasTab) { s_msWasTab = tabs; s_msPos = (float)cur; s_msMs = t; }
    float target = (float)cur;                                   // (the shortest way round, it wraps)
    if (n && !tabs) { while (target - s_msPos > n / 2.0f) target -= n; while (s_msPos - target > n / 2.0f) target += n; }
    { const float dt = (float)(t - s_msMs > 200 ? 200 : t - s_msMs); s_msMs = t; s_msPos += (target - s_msPos) * (1.0f - expf(-dt / 80.0f)); if (fabsf(target - s_msPos) < 0.01f) s_msPos = target; }
#ifdef GRVEP_HWV2
    colBgVGrad(0, 0, 128, 128, GC_DARK, GC_BLACK);
#endif
    oled.setFont(u8g2_font_6x10_tf);
    const char* h = tabs ? "MENU" : menuTabName(menuCategory);
    oled.drawStr((128 - oled.getStrWidth(h)) / 2, 11, h);
    colRect(0, 0, 128, 16, tabs ? GC_WHITE : gmLandCol(menuCategory), GC_UNSET);
    if (!n) { oled.setFont(u8g2_font_5x7_tf); const char* e = "AUCUN MODE RECENT"; oled.drawStr((128 - oled.getStrWidth(e)) / 2, 64, e); return; }
    // the neighbours first (behind), then the chosen one
    for (int pass = 0; pass < 2; pass++) for (int k = -2; k <= 2; k++) {
        int i = (int)lroundf(s_msPos) + k;
        if (tabs) { if (i < 0 || i >= n) continue; } else i = ((i % n) + n) % n;
        const float off = (float)((int)lroundf(s_msPos) + k) - s_msPos;
        const bool big = fabsf(off) < 0.5f;
        if ((pass == 1) != big) continue;
        if (!tabs && n < 5 && k != 0 && abs(k) * 2 > n) continue;   // (few modes: each once)
        const int cx = 64 + (int)lroundf(off * 46.0f);
        if (big) msCard(cx, 62, 64, 64, true, i, tabs, t);
        else msCard(cx, 64, 34, 40, false, i, tabs, t);
    }
    // the dots: where in the row
    const int dw = n * 6, dx = 64 - dw / 2;
    for (int i = 0; i < n && i < 20; i++) {
#ifdef GRVEP_HWV2
        colBgDisc(dx + i * 6 + 3, 104, i == cur ? 2 : 1, i == cur ? GC_WHITE : GC_GREY);
#else
        if (i == cur) oled.drawDisc(dx + i * 6 + 3, 104, 2); else oled.drawPixel(dx + i * 6 + 3, 104);
#endif
    }
    oled.setFont(u8g2_font_4x6_tf);
    const char* hint = tabs ? "< >  BAS: ENTRER" : "< >  HAUT: RETOUR";
    oled.drawStr((128 - oled.getStrWidth(hint)) / 2, 119, hint);
    colRect(0, 112, 128, 8, GC_GREY);
}

static void msDraw() {
    const unsigned long t = millis();
#ifdef GRVEP_HWV2
    colBgBegin();
#endif
    if (g_set.ui == UI_LIST) msDrawList(t); else msDrawCarousel(t);
}

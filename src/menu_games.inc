// Four games after the world map (2026-12-05, the owner: "j'aime bien le mode jeu vidéo, j'aimerais pouvoir faire différents modes
// inspirés de celui-ci"; picked: DONJON, PLATEFORME, ESPACE, PLATEAU / METRO). Included by menu_game.inc, HWV2 only (the colour canvas).
// Same state as every menu (menuCategory = the tab, menuOnTabBar = on the map, menuRow / menuCol = the mode); only the drawing, the
// hero's place and the moves differ (gmLandPos() / gmMapMove() for the maps, menuMove()'s one row for the platforms, space and board).
// Every element looks for the theme's sprite first (theme_sprites.inc; the names: docs/themes/README.md), else draws its own.
#ifdef GRVEP_HWV2

// ---- shared pieces
static void gdBanner(const char* txt, uint8_t bg) {             // the top line: the view's name, black on a colour
    colBgRect(0, 0, 128, 10, bg);
    colBgRect(0, 10, 128, 1, GC_BLACK);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr((128 - oled.getStrWidth(txt)) / 2, 8, txt);
    colRect(0, 0, 128, 8, GC_BLACK);
}
static void gdLabel(int cx, int base, const char* s, uint8_t fg, bool plate) {   // a 4x6 label centred on cx, its baseline at base
    oled.setFont(u8g2_font_4x6_tf);
    const int w = oled.getStrWidth(s);
    if (plate) colBgRRect(cx - w / 2 - 2, base - 6, w + 4, 8, 2, GC_BLACK);
    oled.drawStr(cx - w / 2, base, s);
    colRect(cx - w / 2, base - 5, w, 6, fg);
}
static void gdTabTitle(char* b, size_t n) {
    const int k = menuCatSize(menuCategory);
    snprintf(b, n, "%s  %d MODE%s", gmLandName(menuCategory), k, k > 1 ? "S" : "");
}
static void gdIcon(MenuItem it, int cx, int cy, uint8_t fg, unsigned long t) {   // a mode's icon: the theme's sprite, else the glyph
    if (thModeIcon(it, cx, cy)) return;
    gmGlyph(it, cx, cy, t);
    colRect(cx - 6, cy - 5, 13, 11, fg);
}
static void gdLogo(int tab, int cx, int cy, uint8_t fg, unsigned long t) {     // a tab's logo
    if (thTabIcon(tab, cx, cy)) return;
    gmLogo(tab, cx, cy, t);
    colRect(cx - 9, cy - 9, 19, 19, fg);
}
static uint32_t gdHash(uint32_t x) { x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16; return x; }
static void gdStars(unsigned long t, int y0, int y1) {           // a starfield, twinkling
    for (int i = 0; i < 44; i++) {
        const uint32_t h = gdHash((uint32_t)i * 7919u);
        const int x = (int)(h % 128), y = y0 + (int)((h >> 8) % (uint32_t)(y1 - y0));
        const bool tw = ((t / 180 + (h >> 20)) % 9) == 0;
        colBgPx(x, y, tw ? GC_WHITE : (h >> 4 & 1) ? GC_GREY : GC_DARK);
        if (tw) { colBgPx(x - 1, y, GC_GREY); colBgPx(x + 1, y, GC_GREY); colBgPx(x, y - 1, GC_GREY); colBgPx(x, y + 1, GC_GREY); }
    }
}
// an eased value towards its target (the cameras): the screen's own rate
static float gdEase(float cur, float target, unsigned long now, unsigned long& last) {
    const float dt = (float)(now - last > 200 ? 200 : now - last);
    last = now;
    const float k = 1.0f - expf(-dt / 90.0f);
    const float d = target - cur;
    return fabsf(d) < 0.01f ? target : cur + d * k;
}

// ==== DONJON: rooms on a grid, joined by corridors; inside, the room's chests (the modes)
static void gdDungeonMap(unsigned long t) {
    colBgRect(0, 11, 128, 117, GC_BLACK);
    const int n = MENU_TAB_COUNT, cols = n <= 4 ? 2 : 3, rows = (n + cols - 1) / cols;
    const int cw = 128 / cols, ch = rows <= 2 ? 50 : 36, rw = cw - 10, rh = ch - 8;
    for (int c = 0; c < n; c++) {                               // the corridors first (under the rooms)
        int x, y; gmLandPos(c, x, y);
        if ((c % cols) + 1 < cols && c + 1 < n) { int x2, y2; gmLandPos(c + 1, x2, y2); colBgRect(x, y - 3, x2 - x, 7, GC_DARK); colBgDither(x, y - 3, x2 - x, 7, GC_GREY, 1); }
        if (c + cols < n) { int x2, y2; gmLandPos(c + cols, x2, y2); colBgRect(x - 3, y, 7, y2 - y, GC_DARK); colBgDither(x - 3, y, 7, y2 - y, GC_GREY, 1); }
    }
    for (int c = 0; c < n; c++) {
        int x, y; gmLandPos(c, x, y);
        const bool sel = c == menuCategory;
        const int rx = x - rw / 2, ry = y - rh / 2;
        if (!thSprC(sel ? "salle_ouverte" : "salle", x, y) && !thSprC("salle", x, y)) {
            colBgRect(rx, ry, rw, rh, sel ? gmLandCol(c) : GC_GREY);          // the walls
            colBgRect(rx + 3, ry + 4, rw - 6, rh - 6, GC_DARK);               // the floor
            for (int k = 0; k < rw - 6; k += 6) colBgPx(rx + 3 + k + ((k / 6) & 1) * 3, ry + 1, GC_DARK);   // the bricks' mortar
            colBgDither(rx + 3, ry + 4, rw - 6, rh - 6, GC_BLACK, 2);
            if (sel) for (int s = 0; s < 2; s++) {                             // the torches, flickering
                const int tx = s ? rx + rw - 4 : rx + 3, fl = (int)((t / 90 + s * 3) % 3);
                colBgRect(tx, ry + 3, 2, 3, GC_SAND);
                colBgPx(tx, ry + 1 - (fl == 1), GC_YELLOW); colBgPx(tx + 1, ry + 2, fl == 2 ? GC_YELLOW : GC_ORANGE); colBgPx(tx, ry + 2, GC_ORANGE);
            }
        }
        gdLogo(c, x, y - (rh > 34 ? 6 : 4), sel ? GC_YELLOW : GC_WHITE, t);
        gdLabel(x, ry + rh - 2, gmLandShort(c), sel ? GC_YELLOW : GC_WHITE, false);
    }
    char b[32]; gdTabTitle(b, sizeof b);
    gdBanner(b, gmLandCol(menuCategory));
    gmHeroHw((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
}
static void gdChest(int cx, int by, bool open, unsigned long t) {   // a chest, its bottom centre at (cx, by)
    if (thSprFeet(open ? "coffre_ouvert" : "coffre", cx, by)) return;
    if (open && thSprFeet("coffre", cx, by)) return;
    colBgRect(cx - 11, by - 11, 22, 12, GC_ORANGE);
    colBgRect(cx - 11, by - 7, 22, 2, GC_SAND);                     // the iron band
    colBgRect(cx - 1, by - 8, 3, 4, GC_YELLOW);                     // the lock
    if (open) {                                                     // the lid up, light coming out
        colBgRect(cx - 11, by - 19, 22, 4, GC_ORANGE);
        colBgRect(cx - 11, by - 15, 22, 1, GC_DARK);
        colBgDither(cx - 9, by - 14, 18, 3, GC_YELLOW, 2);
        for (int k = 0; k < 3; k++) { const int sx = cx - 8 + (int)((t / 70 + k * 7) % 17), sy = by - 22 - (int)((t / 50 + k * 5) % 8); colBgPx(sx, sy, GC_YELLOW); }
    } else colBgRect(cx - 11, by - 15, 22, 4, GC_ORANGE), colBgRect(cx - 11, by - 12, 22, 1, GC_DARK);
}
static void gdDungeonRoom(unsigned long t) {
    const uint8_t lc = gmLandCol(menuCategory);
    // the back wall: bricks, two torches, the room's name
    colBgRect(0, 0, 128, 24, GC_GREY);
    for (int y = 0; y < 24; y += 6) { colBgRect(0, y + 5, 128, 1, GC_DARK); for (int x = (y / 6 & 1) * 6; x < 128; x += 12) colBgRect(x, y, 1, 5, GC_DARK); }
    for (int s = 0; s < 2; s++) {
        const int tx = s ? 118 : 8, fl = (int)((t / 90 + s * 2) % 3);
        colBgRect(tx, 12, 3, 6, GC_SAND);
        colBgDisc(tx + 1, 9 - (fl == 1), 2, GC_ORANGE); colBgPx(tx + 1, 8 - fl, GC_YELLOW);
    }
    colBgRRect(20, 6, 88, 13, 3, GC_BLACK);
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr((128 - oled.getStrWidth(gmLandName(menuCategory))) / 2, 16, gmLandName(menuCategory));
    colRect(24, 8, 80, 8, lc);
    // the floor: flagstones
    for (int y = 24; y < 128; y += 16) for (int x = 0; x < 128; x += 16) colBgRect(x, y, 16, 16, ((x + y) / 16 & 1) ? GC_DARK : GC_BLACK);
    colBgDither(0, 24, 128, 104, GC_GREY, 1);
    const uint8_t n = menuCatSize(menuCategory);
    if (!n) { gdLabel(64, 72, "SALLE VIDE", GC_WHITE, true); return; }
    const int CW = menuColW(), CH = 34, Y0 = 26, vis = 3, cols = menuCols();
    const uint8_t rows = (uint8_t)((n + cols - 1) / cols);
    const uint8_t scroll = menuRow >= vis ? menuRow - vis + 1 : 0;
    for (int vr = 0; vr < vis; vr++) {
        const int r = scroll + vr; if (r >= rows) break;
        for (int c = 0; c < cols; c++) {
            const int idx = r * cols + c; if (idx >= n) continue;
            const MenuItem it = menuCatItem(menuCategory, (uint8_t)idx);
            const bool sel = r == menuRow && c == menuCol;
            const int cx = c * CW + CW / 2, by = Y0 + vr * CH + 24;
            gdChest(cx, by, sel, t);
            gdIcon(it, cx, by - (sel ? 21 + (int)((t / 200) % 2) : 6), sel ? GC_WHITE : GC_BLACK, t);   // (the chosen one floats out of its chest)
            gdLabel(cx, by + 7, menuLabels[it], sel ? GC_YELLOW : GC_WHITE, sel);
        }
    }
    if (scroll + vis < rows) { oled.drawTriangle(124, 125, 127, 121, 121, 121); colRect(120, 120, 8, 8, GC_WHITE); }
    gmHeroHw((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
}

// ==== PLATEFORME: the levels along a winding road; inside, a level scrolling sideways, a pipe and a "?" block per mode
static float s_gdCam = 0.0f; static unsigned long s_gdCamMs = 0;
static void gdSky(int y0, int y1) { colBgVGrad(0, y0, 128, y1 - y0, GC_CYAN, GC_BLUE); }
static void gdCloud(int x, int y) {
    if (thSprC("nuage", x, y)) return;
    colBgDisc(x - 4, y, 3, GC_WHITE); colBgDisc(x, y - 2, 4, GC_WHITE); colBgDisc(x + 5, y, 3, GC_WHITE); colBgRect(x - 6, y, 13, 3, GC_WHITE);
}
static void gdPlatMap(unsigned long t) {
    gdSky(11, 128);
    for (int k = 0; k < 3; k++) gdCloud((int)((t / (90 + k * 40) + k * 50) % 170) - 20, 24 + k * 9);
    colBgDisc(30, 140, 50, GC_GREEN); colBgDisc(100, 150, 60, GC_GREEN);   // the hills
    colBgDither(0, 100, 128, 28, GC_LIME, 2);
    const int n = MENU_TAB_COUNT;
    for (int c = 0; c + 1 < n; c++) {                             // the road, dots marching on the next stretch
        int x0, y0, x1, y1; gmLandPos(c, x0, y0); gmLandPos(c + 1, x1, y1);
        const float len = sqrtf((float)((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0)));
        for (float s = 0; s < len; s += 3.0f) { const int px = x0 + (int)((x1 - x0) * s / len), py = y0 + (int)((y1 - y0) * s / len); colBgRect(px, py, 2, 2, GC_SAND); }
    }
    for (int c = 0; c < n; c++) {
        int x, y; gmLandPos(c, x, y);
        const bool sel = c == menuCategory;
        if (!thSprFeet(sel ? "niveau_ouvert" : "niveau", x, y + 4) && !thSprFeet("niveau", x, y + 4)) {
            colBgDisc(x, y, sel ? 7 : 5, GC_BLACK);
            colBgDisc(x, y, sel ? 6 : 4, gmLandCol(c));
            if (sel) { colBgRect(x + 6, y - 16, 1, 14, GC_WHITE); colBgRect(x + 7, y - 16 + (int)((t / 200) % 2), 6, 4, GC_RED); }   // the flag
        }
    }
    // the chosen level's sign: its logo and name
    int sx, sy; gmLandPos(menuCategory, sx, sy);
    colBgRRect(34, 14, 60, 34, 4, GC_BLACK);
    colBgRRect(36, 16, 56, 30, 3, gmLandCol(menuCategory));
    gdLogo(menuCategory, 64, 27, GC_BLACK, t);
    gdLabel(64, 45, gmLandShort(menuCategory), GC_BLACK, false);
    char b[32]; gdTabTitle(b, sizeof b);
    gdBanner(b, gmLandCol(menuCategory));
    gmHeroHw((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
}
static void gdPipe(int x, int top, int ground, bool sel) {
    if (thSprFeet(sel ? "tuyau_ouvert" : "tuyau", x, ground - 1) || thSprFeet("tuyau", x, ground - 1)) return;
    colBgRect(x - 8, top + 5, 16, ground - top - 5, GC_GREEN);
    colBgRect(x - 6, top + 5, 3, ground - top - 5, GC_LIME);
    colBgRect(x - 10, top, 20, 6, GC_GREEN);
    colBgRect(x - 8, top + 1, 3, 4, GC_LIME);
    colBgRect(x - 10, top + 5, 20, 1, GC_DARK);
}
static void gdPlatLevel(unsigned long t) {
    const uint8_t n = menuCatSize(menuCategory);
    s_gdCam = gdEase(s_gdCam, (float)menuCol * 44.0f, t, s_gdCamMs);
    gdSky(0, 128);
    for (int k = 0; k < 4; k++) gdCloud(((int)(k * 53 - s_gdCam * 0.3f) % 180 + 180) % 180 - 26, 16 + (k & 1) * 10);   // (slower: far away)
    for (int k = 0; k < 4; k++) { const int hx = ((int)(k * 70 - s_gdCam * 0.6f) % 280 + 280) % 280 - 60; colBgDisc(hx, 112, 30, GC_TEAL); }
    const int G = 104;                                            // the ground: bricks
    for (int x = -((int)s_gdCam % 16 + 16) % 16; x < 128; x += 16) {
        if (!thSpr("sol", x, G)) {
            colBgRect(x, G, 16, 24, GC_ORANGE);
            colBgRect(x, G, 16, 1, GC_SAND); colBgRect(x, G + 8, 16, 1, GC_DARK); colBgRect(x, G + 16, 16, 1, GC_DARK);
            colBgRect(x + 15, G, 1, 8, GC_DARK); colBgRect(x + 7, G + 8, 1, 8, GC_DARK); colBgRect(x + 15, G + 16, 1, 8, GC_DARK);
        }
    }
    gdBanner(gmLandName(menuCategory), gmLandCol(menuCategory));
    if (!n) { gdLabel(64, 70, "NIVEAU VIDE", GC_WHITE, true); return; }
    for (int i = 0; i < n; i++) {
        const int x = 64 + (int)lroundf(i * 44.0f - s_gdCam);
        if (x < -24 || x > 152) continue;
        const MenuItem it = menuCatItem(menuCategory, (uint8_t)i);
        const bool sel = i == menuCol;
        gdPipe(x, 84, G, sel);
        const int by = 50 - (sel ? (int)((t / 150) % 4 == 1) * 3 : 0);   // the block bumps
        if (!thSpr(sel ? "bloc_ouvert" : "bloc", x - 9, by) && !thSpr("bloc", x - 9, by)) {
            colBgRect(x - 9, by, 18, 18, GC_BLACK);
            colBgRect(x - 8, by + 1, 16, 16, sel ? GC_YELLOW : GC_SAND);
            colBgPx(x - 7, by + 2, GC_DARK); colBgPx(x + 6, by + 2, GC_DARK); colBgPx(x - 7, by + 15, GC_DARK); colBgPx(x + 6, by + 15, GC_DARK);
        }
        gdIcon(it, x, by + 9, GC_BLACK, t);
        gdLabel(x, 119, menuLabels[it], sel ? GC_YELLOW : GC_WHITE, true);
    }
    gmHeroHw((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
}

// ==== ESPACE: the planets around the station; inside, the planet and its moons turning (the chosen one in front)
static float s_gdRot = 0.0f; static unsigned long s_gdRotMs = 0;
static void gdShip(int x, int y, bool left, bool moving, unsigned long t) {   // the ship, its centre at (x, y)
    if (thHero("vaisseau", x, y + 4, left, moving && ((t / 100) & 1))) return;
    const int d = left ? -1 : 1;
    for (int k = 0; k < 7; k++) { const int h = 7 - k; colBgRect(x - d * 3 + d * k, y - h / 2, 1, h, k < 2 ? GC_GREY : GC_WHITE); }   // a hull narrowing to its nose
    colBgPx(x + d * 1, y, GC_CYAN);
    if ((t / 80) & 1) { colBgPx(x - d * 7, y, GC_YELLOW); colBgPx(x - d * 8, y, GC_ORANGE); }
    else colBgPx(x - d * 7, y, GC_ORANGE);
}
static void gdPlanet(int x, int y, int r, uint8_t c, bool ring) {
    colBgDisc(x, y, r, c);
    colBgDither(x - r / 4, y - r / 4, r + r / 2, r + r / 2, GC_DARK, 1);   // its night side
    colBgDisc(x - r / 3, y - r / 3, r / 3 > 0 ? r / 3 : 1, GC_WHITE);
    colBgDisc(x - r / 3, y - r / 3, r / 4 > 0 ? r / 4 : 0, c);
    if (ring) for (int a = 0; a < 48; a++) {
        const float an = a * 0.1309f;
        const int px = x + (int)lroundf(cosf(an) * (r + 5)), py = y + (int)lroundf(sinf(an) * (r + 5) * 0.3f);
        if (sinf(an) > 0.0f || fabsf((float)(px - x)) > r) colBgPx(px, py, GC_SAND);
    }
}
static void gdSpaceMap(unsigned long t) {
    colBgRect(0, 11, 128, 117, GC_BLACK);
    gdStars(t, 11, 128);
    for (int a = 0; a < 90; a++) {                                // the orbit, dotted
        if (a & 1) continue;
        const float an = a * 0.0698f;
        colBgPx(64 + (int)lroundf(46.0f * cosf(an)), 66 + (int)lroundf(40.0f * sinf(an)), GC_DARK);
    }
    const int n = MENU_TAB_COUNT;
    for (int c = 0; c < n; c++) {
        int x, y; gmLandPos(c, x, y);
        const bool sel = c == menuCategory;
        if (c == 0) {                                             // the station: a turning ring
            if (!thSprC("station", x, y)) {
                for (int k = 0; k < 12; k++) { const float an = t * 0.001f + k * 0.5236f; colBgPx(x + (int)lroundf(cosf(an) * 11.0f), y + (int)lroundf(sinf(an) * 11.0f), sel ? GC_YELLOW : GC_GREY); }
                colBgDisc(x, y, 5, GC_GREY); colBgDisc(x, y, 3, sel ? GC_YELLOW : GC_DARK);
            }
        } else if (!thSprC(sel ? "planete_ouverte" : "planete", x, y) && !thSprC("planete", x, y)) {
            if (sel) colBgDither(x - 14, y - 14, 29, 29, gmLandCol(c), 1);
            gdPlanet(x, y, sel ? 10 : 7, gmLandCol(c), c % 3 == 1);
        }
        gdLabel(x, y + (c == 0 ? 20 : 19), gmLandShort(c), sel ? GC_YELLOW : GC_GREY, sel);
    }
    int sx, sy; gmLandPos(menuCategory, sx, sy);
    colBgRRect(0, 112, 40, 16, 3, GC_BLACK);                     // the chosen one's logo in a window, bottom left
    gdLogo(menuCategory, 20, 120, gmLandCol(menuCategory), t);
    char b[32]; gdTabTitle(b, sizeof b);
    gdBanner(b, gmLandCol(menuCategory));
    gdShip((int)lroundf(gmX), (int)lroundf(gmY), gmLeft, gmMoving, t);
}
static void gdMoonPos(int i, int n, float rot, int& x, int& y, float& depth) {
    const float an = 1.5708f + (i - rot) * 6.2832f / (n > 0 ? n : 1);
    x = 64 + (int)lroundf(cosf(an) * 54.0f); y = 60 + (int)lroundf(sinf(an) * 32.0f);
    depth = sinf(an);
}
static void gdSpacePlanet(unsigned long t) {
    const uint8_t n = menuCatSize(menuCategory);
    float target = (float)menuCol;                               // (the shortest way round)
    if (n) { while (target - s_gdRot > n / 2.0f) target -= n; while (s_gdRot - target > n / 2.0f) target += n; }
    s_gdRot = gdEase(s_gdRot, target, t, s_gdRotMs);
    colBgRect(0, 0, 128, 128, GC_BLACK);
    gdStars(t, 11, 128);
    gdBanner(gmLandName(menuCategory), gmLandCol(menuCategory));
    if (!n) { gdPlanet(64, 66, 24, gmLandCol(menuCategory), true); gdLabel(64, 110, "PLANETE VIDE", GC_WHITE, true); return; }
    for (int pass = 0; pass < 3; pass++) {                       // the far moons, the planet, the near moons
        if (pass == 1) { if (!thSprC("planete_grande", 64, 58)) gdPlanet(64, 58, 17, gmLandCol(menuCategory), true); continue; }
        for (int i = 0; i < n; i++) {
            int x, y; float dp; gdMoonPos(i, n, s_gdRot, x, y, dp);
            if ((dp < 0) != (pass == 0)) continue;
            const MenuItem it = menuCatItem(menuCategory, (uint8_t)i);
            const bool sel = i == menuCol;
            const int r = 4 + (int)lroundf((dp + 1.0f) * 3.5f);
            if (!thSprC(sel ? "lune_ouverte" : "lune", x, y) && !thSprC("lune", x, y)) {
                if (sel) colBgDisc(x, y, r + 2, GC_WHITE);
                colBgDisc(x, y, r, modeAccent(menuItemAppMode(it)));
                if (dp < 0) colBgDither(x - r, y - r, 2 * r + 1, 2 * r + 1, GC_BLACK, 2);
            }
            if (sel || dp > 0.6f) gdIcon(it, x, y, GC_BLACK, t);
        }
    }
    const MenuItem cur = menuCatItem(menuCategory, menuCol);
    colBgRRect(24, 104, 80, 16, 4, GC_BLACK);
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(64 - oled.getStrWidth(menuLabels[cur]) / 2, 116, menuLabels[cur]);
    colRect(24, 104, 80, 16, GC_YELLOW);
    char b[12]; snprintf(b, sizeof b, "%d/%d", menuCol + 1, n);
    gdLabel(116, 127, b, GC_GREY, false);
    gdShip((int)lroundf(gmX), (int)lroundf(gmY), gmLeft, gmMoving, t);
}

// ==== PLATEAU / METRO: the tabs as a board game's squares in a snake; inside, a metro line whose stations are the modes
static void gdPawn(int x, int y, unsigned long t) {               // the pawn, its foot at (x, y)
    if (thHero("pion", x, y, gmLeft, gmMoving && ((t / 120) & 1))) return;
    colBgRect(x - 3, y + 1, 7, 1, GC_DARK);
    colBgRect(x - 4, y - 2, 9, 3, GC_RED);
    for (int k = 0; k < 6; k++) colBgRect(x - 3 + k / 2, y - 3 - k, 7 - (k / 2) * 2, 1, GC_RED);
    colBgDisc(x, y - 11, 3, GC_RED); colBgPx(x - 1, y - 12, GC_PINK);
}
static void gdDie(int x, int y, int v, unsigned long t) {         // a die showing v (1..6)
    colBgRRect(x, y, 13, 13, 3, GC_WHITE);
    static const int8_t kPip[7][2] = {{0, 0}, {-3, -3}, {3, 3}, {3, -3}, {-3, 3}, {-3, 0}, {3, 0}};
    static const uint8_t kFace[7] = {0, 0x01, 0x06, 0x07, 0x1E, 0x1F, 0x7E};
    (void)t;
    for (int i = 0; i < 7; i++) if (kFace[v] & (1 << i)) colBgRect(x + 6 + kPip[i][0], y + 6 + kPip[i][1], 2, 2, GC_BLACK);
}
static void gdBoardMap(unsigned long t) {
    colBgRect(0, 11, 128, 117, GC_GREEN);
    colBgDither(0, 11, 128, 117, GC_TEAL, 1);                     // the felt
    const int n = MENU_TAB_COUNT;
    for (int c = 0; c + 1 < n; c++) {                             // the path between squares
        int x0, y0, x1, y1; gmLandPos(c, x0, y0); gmLandPos(c + 1, x1, y1);
        if (y0 == y1) colBgRect(x0 < x1 ? x0 : x1, y0 - 2, abs(x1 - x0), 5, GC_SAND);
        else colBgRect(x0 - 2, y0, 5, y1 - y0, GC_SAND);
    }
    for (int c = 0; c < n; c++) {
        int x, y; gmLandPos(c, x, y);
        const bool sel = c == menuCategory;
        if (!thSprC(sel ? "case_ouverte" : "case", x, y) && !thSprC("case", x, y)) {
            colBgRRect(x - 18, y - 13, 36, 28, 4, GC_BLACK);
            colBgRRect(x - 17, y - 14, 34, 27, 4, sel ? GC_WHITE : gmLandCol(c));
            colBgRRect(x - 15, y - 12, 30, 23, 3, gmLandCol(c));
        }
        gdLogo(c, x, y - 4, GC_BLACK, t);
        gdLabel(x, y + 10, gmLandShort(c), sel ? GC_WHITE : GC_BLACK, false);
        char nb[4]; snprintf(nb, sizeof nb, "%d", c + 1);
        oled.setFont(u8g2_font_4x6_tf); oled.drawStr(x - 15, y - 7, nb); colRect(x - 16, y - 13, 6, 7, GC_BLACK);
    }
    gdDie(112, 112, menuCategory % 6 + 1, t);
    char b[32]; gdTabTitle(b, sizeof b);
    gdBanner(b, gmLandCol(menuCategory));
    gdPawn((int)lroundf(gmX), (int)lroundf(gmY), t);
}
static void gdTrain(int x, int y, unsigned long t) {              // the train, its centre on the line at (x, y)
    if (thSprC("train", x, y)) return;
    colBgRRect(x - 13, y - 6, 26, 11, 3, GC_WHITE);
    for (int k = 0; k < 3; k++) colBgRect(x - 9 + k * 7, y - 4, 4, 3, GC_BLUE);
    colBgRect(x - 13, y + 2, 26, 2, GC_RED);
    if ((t / 300) & 1) colBgPx(x + 12, y - 1, GC_YELLOW);
}
static void gdBoardLine(unsigned long t) {
    const uint8_t n = menuCatSize(menuCategory);
    const uint8_t lc = gmLandCol(menuCategory);
    s_gdCam = gdEase(s_gdCam, (float)menuCol * 40.0f, t, s_gdCamMs);
    colBgRect(0, 0, 128, 128, GC_BLACK);
    for (int y = 16; y < 128; y += 16) colBgRect(0, y, 128, 1, GC_DARK);   // the map's grid
    for (int x = ((int)-s_gdCam % 16 + 16) % 16; x < 128; x += 16) colBgRect(x, 11, 1, 117, GC_DARK);
    char b[32]; snprintf(b, sizeof b, "LIGNE %d  %s", menuCategory + 1, gmLandName(menuCategory));
    gdBanner(b, lc);
    if (!n) { gdLabel(64, 70, "LIGNE VIDE", GC_WHITE, true); return; }
    const int L = 72;
    const int x0 = 64 - (int)lroundf(s_gdCam), x1 = x0 + (n - 1) * 40;
    colBgRect(x0 - 6, L - 3, x1 - x0 + 12, 7, lc);                 // the line and its two ends
    colBgRect(x0 - 8, L - 6, 3, 13, lc); colBgRect(x1 + 6, L - 6, 3, 13, lc);
    for (int i = 0; i < n; i++) {
        const int x = x0 + i * 40;
        if (x < -24 || x > 152) continue;
        const MenuItem it = menuCatItem(menuCategory, (uint8_t)i);
        const bool sel = i == menuCol;
        if (!thSprC(sel ? "station_ouverte" : "arret", x, L) && !thSprC("arret", x, L)) {
            colBgDisc(x, L, sel ? 7 : 5, GC_BLACK);
            colBgDisc(x, L, sel ? 6 : 4, GC_WHITE);
        }
        colBgRRect(x - 11, L - 36, 22, 18, 3, sel ? GC_WHITE : GC_GREY);   // its sign
        colBgRect(x, L - 18, 1, 10, GC_GREY);
        gdIcon(it, x, L - 27, GC_BLACK, t);
        gdLabel(x, L + 20, menuLabels[it], sel ? GC_YELLOW : GC_WHITE, sel);
    }
    gdTrain((int)lroundf(gmX), L, t);
}

// ---- the hero's place (gmDraw(): it walks there) and the drawing, by game
static void gdTarget(float& tx, float& ty) {
    int x, y;
    if (menuOnTabBar) {
        gmLandPos(menuCategory, x, y);
        switch (g_set.ui) {
            case UI_DUNGEON:  tx = x - 16.0f; ty = y + 10.0f; return;
            case UI_PLATFORM: tx = (float)x; ty = y - 6.0f; return;
            case UI_SPACE:    tx = x - 18.0f; ty = y - 6.0f; return;
            default:          tx = x + 12.0f; ty = y + 8.0f; return;   // (the board: the pawn on its square)
        }
    }
    switch (g_set.ui) {
        case UI_DUNGEON: {
            const uint8_t scroll = menuRow >= 3 ? menuRow - 2 : 0;
            tx = fmaxf(5.0f, menuCol * menuColW() + menuColW() / 2 - (menuColW() < 40 ? 13.0f : 16.0f)); ty = 26 + (menuRow - scroll) * 34 + 26.0f;
            return;
        }
        case UI_PLATFORM: tx = 64 - 18.0f + (menuCol * 44.0f - s_gdCam); ty = 103.0f; return;
        case UI_SPACE: {
            int mx, my; float dp; gdMoonPos(menuCol, menuCatSize(menuCategory), s_gdRot, mx, my, dp);
            tx = mx - 20.0f; ty = my + 2.0f;
            return;
        }
        default: tx = 64.0f + (menuCol * 40.0f - s_gdCam); ty = 72.0f; return;   // (the train at the station)
    }
}
static void gdDraw(unsigned long t) {
    switch (g_set.ui) {
        case UI_DUNGEON:  if (menuOnTabBar) gdDungeonMap(t); else gdDungeonRoom(t); break;
        case UI_PLATFORM: if (menuOnTabBar) gdPlatMap(t); else gdPlatLevel(t); break;
        case UI_SPACE:    if (menuOnTabBar) gdSpaceMap(t); else gdSpacePlanet(t); break;
        default:          if (menuOnTabBar) gdBoardMap(t); else gdBoardLine(t); break;
    }
    colBgRect(0, 128, 128, 32, GC_UNSET);   // (the status strip below is not the menu's: the hills, the sprites stop at 128)
}
#endif

// The game interface of the main menu (2026-11-27, the owner: "une interface graphique organisée différemment, plus
// visuelle, avec des logos, des animations, et une méthode de navigation entre les menus comme un jeu vidéo"; picked in
// MODE_PARAM, g_set.ui == UI_GAME). Included at the end of main.cpp.
//
// A world map: each tab of the classic menu is a land (an island with its animated logo: the house = the recent modes,
// SYNTHE, SAMPLES, GENERATIF, SEQUENCES, ATELIER), joined to the house by paths; a little character walks to the land
// the joystick points at (gmMapMove(): the nearest land in that direction). The click (or B2, the cross's centre) enters
// the land: a village whose houses are its modes (an icon each), the character walking from door to door; the click
// opens the mode, up from the first row (or B1) goes back to the map. An iris opens on each change of view.
// The state is the classic menu's (menuCategory = the land, menuOnTabBar = on the map, menuRow / menuCol = the house):
// selectMenuItem(), menuBack(), P2 / P3, the keys' cross, the recents work unchanged; only the map's moves and the
// drawing are here.

static const int8_t kGmLand[6][2] = {   // (the factory layout's 6; any other count: gmLandPos())   // the lands' centres on the map, by tab
    {64, 62}, {22, 36}, {106, 36}, {22, 90}, {106, 90}, {64, 102},
};
static const char* const kGmLandName[6]  = {"MAISON", "SYNTHE", "SAMPLES", "GENERATIF", "SEQUENCES", "ATELIER"};
static const char* const kGmLandShort[6] = {"MAISON", "SYNTH", "SAMPL", "GENER", "SEQNC", "ATELIER"};
static float gmX = 64.0f, gmY = 70.0f;          // the character's feet
static unsigned long gmLastMs = 0, gmTransMs = 0;
static bool gmWasOnMap = true, gmWasOpen = false;
static bool gmMoving = false;
static bool gmLeft = false;                       // the hero faces left (its last move)

// Where each tab sits on a game's map (the navigation g_set.ui, the theme's tab count): the world map's islands (the factory 6 as
// before, else the recents in the middle and the others around), the dungeon's rooms on a grid, the platforms' levels along a winding
// road, the space's planets around the station, the board's squares in a snake.
static void gmLandPos(int c, int& x, int& y) {
    const int n = MENU_TAB_COUNT > 1 ? MENU_TAB_COUNT : 2;
    switch (g_set.ui) {
        case UI_DUNGEON: {
            const int cols = n <= 4 ? 2 : 3, rows = (n + cols - 1) / cols;
            const int cw = 128 / cols, ch = rows <= 2 ? 50 : 36;
            x = cw * (c % cols) + cw / 2; y = 16 + ch * (c / cols) + ch / 2;
            return;
        }
        case UI_PLATFORM:
            x = 12 + c * 104 / (n - 1); y = 78 + (int)lroundf(20.0f * sinf(c * 1.7f));
            return;
        case UI_SPACE:
            if (c == 0) { x = 64; y = 66; return; }
            x = 64 + (int)lroundf(46.0f * cosf(-1.5708f + (c - 1) * 6.2832f / (n - 1)));
            y = 66 + (int)lroundf(40.0f * sinf(-1.5708f + (c - 1) * 6.2832f / (n - 1)));
            return;
        case UI_BOARD: {
            const int row = c / 3, k = c % 3, col = (row & 1) ? 2 - k : k;
            x = 22 + col * 42; y = 30 + row * 32;
            return;
        }
        default:
            if (!g_menuLay.custom && MENU_TAB_COUNT == 6) { x = kGmLand[c][0]; y = kGmLand[c][1]; return; }
            if (c == 0) { x = 64; y = 64; return; }
            x = 64 + (int)lroundf(44.0f * cosf(-2.6f + (c - 1) * 6.2832f / (n - 1)));
            y = 64 + (int)lroundf(38.0f * sinf(-2.6f + (c - 1) * 6.2832f / (n - 1)));
            return;
    }
}
static const char* gmLandName(int c)  { return !g_menuLay.custom && c < 6 ? kGmLandName[c] : menuTabName(c); }
static const char* gmLandShort(int c) { return !g_menuLay.custom && c < 6 ? kGmLandShort[c] : menuTabName(c); }
static uint8_t gmLandCol(int c);

static bool gmMapMove(int dx, int dy) {
    if (!dx && !dy) return false;
    if (g_set.ui == UI_PLATFORM || g_set.ui == UI_BOARD) {   // a road / a path: forward or back
        const int t = (int)menuCategory + (dx + dy > 0 ? 1 : -1);
        if (t < 0 || t >= MENU_TAB_COUNT) return false;
        menuCategory = (uint8_t)t; menuRow = 0; menuCol = 0;
        return true;
    }
    int ox, oy; gmLandPos(menuCategory, ox, oy);
    int best = -1; float bestScore = 1e9f;
    for (int t = 0; t < MENU_TAB_COUNT; t++) {
        if (t == menuCategory) continue;
        int tx, ty; gmLandPos(t, tx, ty);
        const float vx = (float)(tx - ox), vy = (float)(ty - oy);
        const float len = sqrtf(vx * vx + vy * vy);
        const float proj = (vx * dx + vy * dy) / sqrtf((float)(dx * dx + dy * dy));
        if (proj < 0.45f * len) continue;          // not in that direction (within ~63 degrees)
        const float score = len * len / proj;      // near and well aligned first
        if (score < bestScore) { bestScore = score; best = t; }
    }
    if (best < 0) return false;
    menuCategory = (uint8_t)best; menuRow = 0; menuCol = 0;
    return true;
}

// ---- the lands' logos (about 18 x 18 around cx, cy), in the current draw colour; t = an animation clock
static void gmLogo(int cat, int cx, int cy, unsigned long t) {
    switch (cat) {
        case 0:   // the house (the recents)
            oled.drawTriangle(cx - 9, cy - 1, cx, cy - 9, cx + 9, cy - 1);
            oled.drawFrame(cx - 6, cy - 1, 13, 9);
            oled.drawBox(cx - 1, cy + 3, 3, 5);
            break;
        case 1: { // a keyboard and its sine
            oled.drawFrame(cx - 8, cy, 17, 8);
            for (int i = 1; i < 4; i++) oled.drawVLine(cx - 8 + i * 4, cy, 8);
            for (int i = 0; i < 3; i++) oled.drawBox(cx - 6 + i * 4, cy, 2, 4);
            for (int x = -8; x <= 8; x++) oled.drawPixel(cx + x, cy - 5 + (int)lroundf(2.5f * sinf(x * 0.55f + t * 0.004f)));
            break;
        }
        case 2:   // a waveform breathing
            for (int i = 0; i < 9; i++) {
                const int h = 1 + (int)(7.0f * fabsf(sinf(i * 0.9f + t * 0.003f)) * (i == 0 || i == 8 ? 0.4f : 1.0f));
                oled.drawVLine(cx - 8 + i * 2, cy - h, 2 * h + 1);
            }
            break;
        case 3: { // a rolling die
            oled.drawRFrame(cx - 7, cy - 7, 15, 15, 3);
            const int face = (int)((t / 600) % 6) + 1;
            static const int8_t kPip[7][2] = {{0, 0}, {-4, -4}, {4, 4}, {4, -4}, {-4, 4}, {-4, 0}, {4, 0}};
            static const uint8_t kFace[7] = {0, 0x01, 0x06, 0x07, 0x1E, 0x1F, 0x7E};   // pips per face (bit i = kPip[i])
            for (int i = 0; i < 7; i++) if (kFace[face] & (1 << i)) oled.drawBox(cx + kPip[i][0] - 1, cy + kPip[i][1] - 1, 2, 2);
            break;
        }
        case 4: { // steps and their playhead
            const int ph = (int)((t / 250) % 4);
            static const uint8_t kOn[2] = {0x9, 0x6};
            for (int r = 0; r < 2; r++) for (int c = 0; c < 4; c++) {
                const int x = cx - 8 + c * 4, y = cy - 5 + r * 5;
                if (c == ph || (kOn[r] >> c & 1)) oled.drawBox(x, y, 3, 3); else oled.drawFrame(x, y, 3, 3);
            }
            oled.drawVLine(cx - 8 + ph * 4 + 1, cy + 6, 3);
            break;
        }
        default: { // a turning gear
            oled.drawCircle(cx, cy, 4);
            const float a0 = t * 0.0015f;
            for (int i = 0; i < 8; i++) {
                const float a = a0 + i * 0.785f;
                oled.drawLine(cx + (int)lroundf(cosf(a) * 5.0f), cy + (int)lroundf(sinf(a) * 5.0f),
                              cx + (int)lroundf(cosf(a) * 8.0f), cy + (int)lroundf(sinf(a) * 8.0f));
            }
            break;
        }
    }
}

// ---- the modes' icons (about 11 x 9 around cx, cy)
static void gmGlyph(MenuItem it, int cx, int cy, unsigned long t) {
    switch (it) {
        case MENU_FELUCA: case MENU_FM2: case MENU_NOOB:                                  // keys
            oled.drawFrame(cx - 5, cy - 4, 11, 9);
            for (int i = 1; i < 5; i++) oled.drawVLine(cx - 5 + i * 2, cy - 4, 9);
            break;
        case MENU_303S2:                                                  // a saw
            for (int i = 0; i < 3; i++) { oled.drawLine(cx - 6 + i * 4, cy + 3, cx - 2 + i * 4, cy - 3); oled.drawVLine(cx - 2 + i * 4, cy - 3, 7); }
            break;
        case MENU_RACK:                                                                   // patched modules
            oled.drawFrame(cx - 6, cy - 4, 5, 5); oled.drawFrame(cx + 2, cy - 1, 5, 5);
            oled.drawLine(cx - 1, cy - 2, cx + 2, cy + 1);
            break;
        case MENU_SAMPLE: case MENU_SS2: case MENU_PCMCLEAN: case MENU_BREAK: {   // a waveform
            static const uint8_t h[6] = {1, 3, 4, 2, 4, 1};
            for (int i = 0; i < 6; i++) oled.drawVLine(cx - 5 + i * 2, cy - h[i], 2 * h[i] + 1);
            break;
        }
        case MENU_STONE: case MENU_GRANULAR2: {                          // grains
            static const int8_t p[7][2] = {{-5, -2}, {-2, 2}, {0, -3}, {3, 1}, {5, -1}, {-4, 3}, {2, 4}};
            for (int i = 0; i < 7; i++) oled.drawPixel(cx + p[i][0] + (int)((t / 200 + i) % 3) - 1, cy + p[i][1]);
            break;
        }
        case MENU_DJ: {                                                                   // a turning record
            oled.drawCircle(cx, cy, 4); oled.drawPixel(cx, cy);
            const float a = t * 0.006f;
            oled.drawLine(cx, cy, cx + (int)lroundf(cosf(a) * 4.0f), cy + (int)lroundf(sinf(a) * 4.0f));
            break;
        }
        case MENU_DRUMS2: case MENU_DR2:                                 // a drum
            oled.drawRFrame(cx - 5, cy - 4, 11, 4, 1);
            oled.drawVLine(cx - 5, cy - 2, 5); oled.drawVLine(cx + 5, cy - 2, 5); oled.drawHLine(cx - 4, cy + 3, 9);
            break;
        case MENU_ACOU: {                                                                 // a drum and its stick striking
            oled.drawRFrame(cx - 5, cy - 2, 11, 4, 1);
            oled.drawVLine(cx - 5, cy, 5); oled.drawVLine(cx + 5, cy, 5); oled.drawHLine(cx - 4, cy + 5, 9);
            const int up = ((int)(t / 220) & 1) ? 0 : 2;
            oled.drawLine(cx + 1, cy - 3 - up, cx + 5, cy - 6 - up);
            break;
        }
        case MENU_ONDE: {                                                                 // a wave folding over itself
            const float f = 1.0f + 1.5f * (1.0f + sinf(t * 0.002f));
            int py = cy;
            for (int x = -6; x <= 6; x++) { const int y = cy - (int)lroundf(sinf(sinf(x * 0.524f) * f) * 4.5f); oled.drawLine(cx + (x > -6 ? x - 1 : x), x > -6 ? py : y, cx + x, y); py = y; }
            break;
        }
        case MENU_TRACKS: {                                                               // a card between two others
            oled.drawFrame(cx - 3, cy - 5, 7, 11); oled.drawVLine(cx - 6, cy - 3, 7); oled.drawVLine(cx + 6, cy - 3, 7);
            oled.drawBox(cx - 1, cy - 1 + ((int)(t / 300) & 1), 3, 2);
            break;
        }
        case MENU_JAM: {                                                                  // the two axes, a point wandering
            oled.drawFrame(cx - 5, cy - 5, 11, 11);
            for (int i = -3; i <= 3; i += 3) { oled.drawPixel(cx + i, cy); oled.drawPixel(cx, cy + i); }
            oled.drawBox(cx - 1 + (int)lroundf(3 * sinf(t * 0.0013f)), cy - 1 + (int)lroundf(3 * cosf(t * 0.0017f)), 3, 3);
            break;
        }
        case MENU_SERUM: {                                                                // two operators, one modulating the other (a wave)
            oled.drawCircle(cx - 3, cy - 2, 2); oled.drawCircle(cx + 3, cy - 2, 2);
            oled.drawLine(cx - 1, cy - 2, cx + 1, cy - 2);
            const int ph = (int)(t / 120) & 3;
            for (int x = -5; x <= 5; x++) oled.drawPixel(cx + x, cy + 3 + (((x + ph) & 3) == 0 ? -1 : ((x + ph) & 3) == 2 ? 1 : 0));
            break;
        }
        case MENU_SLICER: {                                                               // a waveform cut in slices
            static const uint8_t h[6] = {4, 2, 1, 4, 2, 1};
            for (int i = 0; i < 6; i++) oled.drawVLine(cx - 5 + i * 2, cy - h[i], 2 * h[i] + 1);
            for (int i = 0; i < 2; i++) for (int y = cy - 5; y <= cy + 5; y += 2) oled.drawPixel(cx - 2 + i * 6, y);
            break;
        }
        case MENU_DUO:                                                                    // two faders and a crossfader
            oled.drawVLine(cx - 4, cy - 5, 7); oled.drawBox(cx - 5, cy - 2, 3, 2); oled.drawVLine(cx + 4, cy - 5, 7); oled.drawBox(cx + 3, cy - 4, 3, 2);
            oled.drawHLine(cx - 5, cy + 4, 11); oled.drawBox(cx - 1, cy + 3, 3, 3);
            break;
        case MENU_LIGNES:                                                                 // two lines, each through its FX box
            oled.drawHLine(cx - 6, cy - 3, 4); oled.drawFrame(cx - 2, cy - 5, 5, 4); oled.drawHLine(cx + 3, cy - 3, 4);
            oled.drawHLine(cx - 6, cy + 3, 4); oled.drawFrame(cx - 2, cy + 1, 5, 4); oled.drawHLine(cx + 3, cy + 3, 4);
            break;
        case MENU_LOOP:                                                                   // a loop arrow
            oled.drawCircle(cx, cy, 5, U8G2_DRAW_UPPER_RIGHT | U8G2_DRAW_LOWER_RIGHT | U8G2_DRAW_LOWER_LEFT);
            oled.drawTriangle(cx - 5, cy - 4, cx - 2, cy - 1, cx - 6, cy);
            break;
        case MENU_LOAD:                                                                   // a folder
            oled.drawFrame(cx - 6, cy - 3, 13, 9); oled.drawHLine(cx - 6, cy - 4, 5); oled.drawHLine(cx - 1, cy - 3, 1);
            oled.drawHLine(cx - 4, cy, 9);
            break;
        case MENU_NOISE:                                                                  // a square of noise
            for (int y = -5; y <= 5; y++) for (int x = -5; x <= 5; x++) if (((x * 7 + y * 13 + (int)(t / 120)) * 2654435761u >> 29) & 1) oled.drawPixel(cx + x, cy + y);
            oled.drawFrame(cx - 6, cy - 6, 13, 13);
            break;
        case MENU_GENE:                                                                   // a DNA helix turning
            for (int x = -6; x <= 6; x++) {
                const float ph = (x + t * 0.01f) * 0.6f;
                const int a = (int)lroundf(sinf(ph) * 4.0f), b = -a;
                oled.drawPixel(cx + x, cy + a); oled.drawPixel(cx + x, cy + b);
                if ((x & 3) == 0) oled.drawVLine(cx + x, cy + min(a, b), abs(a - b) + 1);
            }
            break;
        case MENU_FXLIB:                                                                  // a 4 x 4, one cell turning over
            for (int k = 0; k < 16; k++) {
                const int px = cx - 6 + (k / 4) * 3, py = cy - 6 + (k % 4) * 3;
                if ((int)(t / 150) % 16 == k) oled.drawBox(px, py, 3, 3); else oled.drawPixel(px + 1, py + 1);
            }
            break;
        case MENU_RESET:                                                                  // a circular arrow turning
            oled.drawCircle(cx, cy, 5);
            { const float an = t * 0.004f; const int ax = cx + (int)lroundf(5 * cosf(an)), ay = cy + (int)lroundf(5 * sinf(an));
              oled.setDrawColor(0); oled.drawDisc(ax, ay, 2); oled.setDrawColor(1); oled.drawBox(ax - 1, ay - 1, 3, 3); }
            break;
        case MENU_XFER:                                                                   // Wi-Fi: a dot and arcs lit in turn
            oled.drawDisc(cx, cy + 5, 1);
            for (int k = 1; k <= 3; k++) if ((int)(t / 220) % 4 >= k)
                for (int a = -45; a <= 45; a += 9) { const float r = 3.0f * k + 1.0f, an = (a - 90) * 0.0174533f;
                    oled.drawPixel(cx + (int)lroundf(r * cosf(an)), cy + 5 + (int)lroundf(r * sinf(an))); }
            break;
        case MENU_MPC: case MENU_MPC2:                                                    // four pads, one struck in turn
            for (int k = 0; k < 4; k++) {
                const int px = cx - 6 + (k & 1) * 7, py = cy - 6 + (k >> 1) * 7;
                if ((int)(t / 180) % 4 == k) oled.drawBox(px, py, 6, 6); else oled.drawFrame(px, py, 6, 6);
            }
            break;
        case MENU_POLYR:                                                                  // three rings of different sizes, a dot on each
            oled.drawCircle(cx, cy, 6); oled.drawCircle(cx, cy, 4); oled.drawCircle(cx, cy, 2);
            oled.drawPixel(cx + (int)lroundf(6 * cosf(t * 0.004f)), cy + (int)lroundf(6 * sinf(t * 0.004f)));
            oled.drawPixel(cx + (int)lroundf(4 * cosf(t * 0.0055f)), cy + (int)lroundf(4 * sinf(t * 0.0055f)));
            break;
        case MENU_SIREN:                                                                  // a flashing beacon
            oled.drawDisc(cx, cy + 3, 3, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT); oled.drawHLine(cx - 4, cy + 4, 9);
            if ((t / 250) & 1) { oled.drawLine(cx - 6, cy - 3, cx - 4, cy - 1); oled.drawLine(cx + 6, cy - 3, cx + 4, cy - 1); oled.drawVLine(cx, cy - 4, 2); }
            break;
        case MENU_MASTER: case MENU_GEST: {                                               // faders
            static const int8_t k[3] = {-1, 2, -3};
            for (int i = 0; i < 3; i++) { oled.drawVLine(cx - 4 + i * 4, cy - 4, 9); oled.drawBox(cx - 5 + i * 4, cy + k[i] - 1, 3, 2); }
            break;
        }
        case MENU_GEN: case MENU_EXP:                    // a star
            oled.drawHLine(cx - 5, cy, 11); oled.drawVLine(cx, cy - 4, 9);
            oled.drawLine(cx - 3, cy - 3, cx + 3, cy + 3); oled.drawLine(cx - 3, cy + 3, cx + 3, cy - 3);
            break;
        case MENU_LIGHT: case MENU_LIGHTPLAY: case MENU_LANIM:                            // a bulb
            oled.drawCircle(cx, cy - 1, 3); oled.drawHLine(cx - 1, cy + 3, 3); oled.drawHLine(cx - 1, cy + 4, 3);
            if ((t / 300) & 1) { oled.drawPixel(cx - 5, cy - 1); oled.drawPixel(cx + 5, cy - 1); oled.drawPixel(cx, cy - 6); }
            break;
        case MENU_ABOUT:                                                                  // a battery
            oled.drawFrame(cx - 5, cy - 3, 10, 7); oled.drawVLine(cx + 5, cy - 1, 3); oled.drawBox(cx - 3, cy - 1, 1 + (int)((t / 300) % 6), 3);
            break;
        case MENU_SD:                                                                     // a chip
            oled.drawFrame(cx - 3, cy - 3, 7, 7);
            for (int i = 0; i < 3; i++) { oled.drawHLine(cx - 5, cy - 2 + i * 2, 2); oled.drawHLine(cx + 4, cy - 2 + i * 2, 2); }
            break;
        case MENU_ANIM: case MENU_VID:                                                    // a film
            oled.drawFrame(cx - 5, cy - 4, 11, 9);
            for (int i = 0; i < 3; i++) { oled.drawPixel(cx - 3 + i * 3, cy - 3); oled.drawPixel(cx - 3 + i * 3, cy + 3); }
            break;
        case MENU_USB: case MENU_IMPORT:                                                  // an arrow into a tray
            oled.drawVLine(cx, cy - 4, 6); oled.drawLine(cx - 2, cy - 1, cx, cy + 1); oled.drawLine(cx + 2, cy - 1, cx, cy + 1);
            oled.drawHLine(cx - 4, cy + 4, 9); oled.drawVLine(cx - 4, cy + 2, 2); oled.drawVLine(cx + 4, cy + 2, 2);
            break;
        case MENU_MIDI:                                                                   // a DIN socket
            oled.drawCircle(cx, cy, 4);
            oled.drawPixel(cx - 2, cy); oled.drawPixel(cx + 2, cy); oled.drawPixel(cx, cy - 2); oled.drawPixel(cx - 1, cy + 2); oled.drawPixel(cx + 1, cy + 2);
            break;
        case MENU_PARAM: {                                                                // a small gear
            oled.drawCircle(cx, cy, 2);
            for (int i = 0; i < 6; i++) { const float a = t * 0.002f + i * 1.047f; oled.drawLine(cx + (int)lroundf(cosf(a) * 3.0f), cy + (int)lroundf(sinf(a) * 3.0f), cx + (int)lroundf(cosf(a) * 5.0f), cy + (int)lroundf(sinf(a) * 5.0f)); }
            break;
        }
        default:
            oled.drawFrame(cx - 4, cy - 4, 9, 9);
            break;
    }
}

// The character, its feet at (x, y): a cap, a head, arms, legs walking or a breath when it stands.
static void gmHero(int x, int y, bool walking, unsigned long t) {
    const int b = !walking && ((t / 500) & 1) ? 1 : 0;   // breathing
    oled.drawHLine(x - 2, y - 12 + b, 5); oled.drawPixel(x + 3, y - 12 + b);   // the cap
    oled.drawCircle(x, y - 9 + b, 2);
    oled.drawVLine(x, y - 7 + b, 4);
    oled.drawHLine(x - 2, y - 5 + b, 5);
    if (walking && ((t / 120) & 1)) { oled.drawLine(x, y - 3, x - 2, y); oled.drawLine(x, y - 3, x + 2, y); }
    else { oled.drawVLine(x - 1, y - 3, 4); oled.drawVLine(x + 1, y - 3, 4); }
}

// The character walks towards (tx, ty), at the screen's own rate (dt from the last frame).
static void gmWalk(float tx, float ty, unsigned long now, bool snap) {
    if (snap) { gmX = tx; gmY = ty; gmLastMs = now; gmMoving = false; return; }
    const float dt = (float)(now - gmLastMs > 200 ? 200 : now - gmLastMs);
    gmLastMs = now;
    const float k = 1.0f - expf(-dt / 110.0f);
    float dx = tx - gmX, dy = ty - gmY;
    const float d = sqrtf(dx * dx + dy * dy);
    gmMoving = d > 1.5f;
    if (d < 0.6f) { gmX = tx; gmY = ty; return; }
    float step = d * k; if (step < 1.5f) step = d < 1.5f ? d : 1.5f;
    if (fabsf(dx) > 0.5f) gmLeft = dx < 0;
    gmX += dx / d * step; gmY += dy / d * step;
}

// Each land's colour on the colour screen (include/grv_color.h; nothing on the first board): the house pink, SYNTHE cyan, SAMPLES green,
// GENERATIF violet, SEQUENCES orange, ATELIER yellow; its houses take their own mode's (modeAccent()).
static uint8_t gmLandCol(int c) { static const uint8_t k[9] = {GC_PINK, GC_CYAN, GC_GREEN, GC_VIOLET, GC_ORANGE, GC_YELLOW, GC_RED, GC_TEAL, GC_LIME}; return k[c % 9]; }
#ifdef GRVEP_HWV2
uint8_t modeAccent(AppMode m);
static AppMode menuItemAppMode(MenuItem it);
#endif

static void gmDrawMap(unsigned long t) {
    // the water: little waves drifting, away from the lands
    static const int8_t kWave[14][2] = {{8, 16}, {44, 18}, {80, 16}, {118, 60}, {40, 46}, {88, 50}, {4, 62}, {44, 80},
                                         {86, 76}, {8, 116}, {36, 118}, {94, 116}, {120, 112}, {64, 32}};
    for (int i = 0; i < 14; i++) {
        const int x = kWave[i][0] + (int)((t / 400 + i) % 4) - 2, y = kWave[i][1];
        oled.drawPixel(x, y); oled.drawPixel(x + 1, y - 1); oled.drawPixel(x + 2, y - 1); oled.drawPixel(x + 3, y); oled.drawPixel(x + 4, y);
    }
    // the paths from the house, the chosen one's dots marching
    for (int c = 1; c < MENU_TAB_COUNT; c++) {
        int ax0, ay0, ax1, ay1; gmLandPos(0, ax0, ay0); gmLandPos(c, ax1, ay1);
        const float x0 = (float)ax0, y0 = (float)ay0, x1 = (float)ax1, y1 = (float)ay1;
        const float len = sqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0));
        const int off = c == menuCategory ? (int)((t / 120) % 4) : 0;
        for (float s = 15.0f + off; s < len - 15.0f; s += 4.0f) oled.drawPixel((int)(x0 + (x1 - x0) * s / len), (int)(y0 + (y1 - y0) * s / len));
    }
    // the lands
    oled.setFont(u8g2_font_4x6_tf);
    for (int c = 0; c < MENU_TAB_COUNT; c++) {
        const bool sel = c == menuCategory;
        int lx, ly; gmLandPos(c, lx, ly);
        const int x = lx, y = ly - (sel && ((t / 300) & 1) ? 1 : 0);
        if (sel) { oled.drawRBox(x - 12, y - 12, 25, 25, 6); oled.setDrawColor(0); }
        else oled.drawRFrame(x - 12, y - 12, 25, 25, 6);
        gmLogo(c, x, y, t);
        oled.setDrawColor(1);
        if (sel) for (int i = 0; i < 4; i++) {     // sparkles turning around it
            const float a = t * 0.004f + i * 1.571f;
            oled.drawPixel(x + (int)lroundf(cosf(a) * 16.0f), y + (int)lroundf(sinf(a) * 16.0f));
        }
        const int w = oled.getStrWidth(gmLandShort(c));
        oled.drawStr(x - w / 2, ly + 19, gmLandShort(c));
        colRect(x - 14, ly - 13, 29, 34, gmLandCol(c), GC_BLACK);   // (the land and its name, on whole tiles)
    }
    // the character, beside the chosen land
    gmHero((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
    // the banner: the land's name and its modes
    oled.drawBox(0, 0, 128, 10);
    oled.setDrawColor(0);
    oled.setFont(u8g2_font_5x7_tf);
    char b[32];
    const int n = menuCatSize(menuCategory);
    snprintf(b, sizeof b, "%s  %d MODE%s", gmLandName(menuCategory), n, n > 1 ? "S" : "");
    oled.drawStr((128 - oled.getStrWidth(b)) / 2, 8, b);
    oled.setDrawColor(1);
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(0, 127, "CLIC:ENTRER");
    colRect(0, 0, 128, 10, gmLandCol(menuCategory), GC_BLACK);   // the banner in the chosen land's colour
    colRect(0, 120, 128, 8, GC_GREY, GC_BLACK);
    colFillUnset(10, 127, GC_BLUE, GC_BLACK);                       // the sea, its waves and the paths
}

static void gmDrawLand(unsigned long t) {
    // the header: the land's logo and name
    oled.drawRBox(0, 0, 128, 20, 3);
    oled.setDrawColor(0);
    gmLogo(menuCategory, 11, 10, t);
    colRect(0, 0, 128, 20, gmLandCol(menuCategory), GC_BLACK);
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(24, 13, gmLandName(menuCategory));
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(127 - oled.getStrWidth("^ CARTE"), 8, "^ CARTE");
    oled.setDrawColor(1);
    const uint8_t n = menuCatSize(menuCategory);
    if (!n) { const char* e = "ENCORE PERSONNE ICI"; oled.drawStr((128 - oled.getStrWidth(e)) / 2, 70, e); return; }
    const int CW = 42, CH = 33, Y0 = 22, visRows = 3;
    const uint8_t rows = (n + menuCols() - 1) / menuCols();
    const uint8_t scroll = menuRow >= visRows ? menuRow - visRows + 1 : 0;
    for (int vr = 0; vr < visRows; vr++) {
        const int r = scroll + vr; if (r >= rows) break;
        for (int c = 0; c < menuCols(); c++) {
            const int idx = r * menuCols() + c; if (idx >= n) continue;
            const MenuItem it = menuCatItem(menuCategory, (uint8_t)idx);
            const int x = c * CW + 1, y = Y0 + vr * CH;
            const bool sel = r == menuRow && c == menuCol;
            if (sel) {
                oled.drawBox(x + 27, y + 2, 3, 6);     // the chimney and its smoke
                for (int k = 0; k < 3; k++) oled.drawCircle(x + 28 + (k & 1), y - (int)((t / 150 + k * 3) % 9) + 1, k == 2 ? 1 : 0);
                oled.drawTriangle(x + 5, y + 11, x + 20, y + 2, x + 35, y + 11);
                oled.drawBox(x + 8, y + 11, 25, 13);
                oled.setDrawColor(0);
                gmGlyph(it, x + 20, y + 17, t);
                oled.setDrawColor(1);
            } else {
                oled.drawLine(x + 5, y + 11, x + 20, y + 2); oled.drawLine(x + 20, y + 2, x + 35, y + 11);
                oled.drawFrame(x + 8, y + 11, 25, 13);
                gmGlyph(it, x + 20, y + 17, t);
            }
            const char* lb = menuLabels[it];
            const int w = oled.getStrWidth(lb);
            oled.drawStr(x + 20 - w / 2, y + 31, lb);
#ifdef GRVEP_HWV2
            colRect(x + 4, y + 2, 32, 30, modeAccent(menuItemAppMode(it)), GC_BLACK);   // the house in its mode's colour
#endif
        }
    }
    if (rows > visRows) {                          // more houses below / above
        if (scroll + visRows < rows) oled.drawTriangle(124, 121, 127, 117, 121, 117);
        if (scroll > 0) oled.drawTriangle(124, 23, 127, 27, 121, 27);
    }
    gmHero((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
}

// Black outside a circle growing from the centre: the iris that opens on a new view.
#ifdef GRVEP_HWV2
// ==== The colour design (2026-11-30, the owner: "un réel design graphique", not only colours): the background canvas
// (include/grv_color.h: a colour per pixel under the 1-bit drawing) paints the sea, the islands, the sky, the houses and the character;
// the 1-bit layer keeps the logos, the icons and the text, coloured per 8 x 8 tile. The geometry sits on the tiles so a tile's text and
// its icon never share a tile of another colour.

// The character, in colour (7 x 11, feet at x, y): a red cap, an orange coat, two frames of walking.
static void gmHeroHw(int x, int y, bool walking, unsigned long t) {
    static const char* const kStand[11] = {"..aaa..", ".aaaaa.", "..bbb..", "..cbc..", "..bbb..", ".ddddd.", "bdddddb", ".ddddd.", "..e.e..", "..e.e..", ".ee.ee."};
    static const char* const kStep[11]  = {"..aaa..", ".aaaaa.", "..bbb..", "..cbc..", "..bbb..", ".ddddd.", "bdddddb", ".ddddd.", ".e...e.", "e.....e", "e.....e"};
    static const uint8_t pal[5] = {GC_RED, GC_SAND, GC_BLACK, GC_ORANGE, GC_DARK};
    const int b = !walking && ((t / 500) & 1) ? 1 : 0;
    for (int i = -2; i <= 2; i++) colBgPx(x + i, y + 1, GC_DARK);                       // its shadow
    if (thHero(nullptr, x, y + b, gmLeft, walking && ((t / 120) & 1))) return;           // (the theme's own: sprites heros / heros_pas)
    colBgSprite(x - 3, y - 10 + b, walking && ((t / 120) & 1) ? kStep : kStand, 11 - b, pal);
}

// A filled triangle on the canvas (a roof), apex (ax, ay), base from (x0, by) to (x1, by).
static void gmBgRoof(int ax, int ay, int x0, int x1, int by, uint8_t c) {
    for (int y = ay; y <= by; y++) {
        const float f = (float)(y - ay) / (float)(by - ay > 0 ? by - ay : 1);
        const int l = ax + (int)lroundf((x0 - ax) * f), r = ax + (int)lroundf((x1 - ax) * f);
        for (int x = l; x <= r; x++) colBgPx(x, y, c);
    }
}

static void gmDrawMapHw(unsigned long t) {
    const uint8_t lc = gmLandCol(menuCategory);
    // the sea: light at the top, deep at the bottom; its waves drift (lighter dashes)
    colBgVGrad(0, 10, 128, 110, GC_BLUE, GC_DARK);
    static const int8_t kWave[16][2] = {{8, 16}, {44, 18}, {84, 14}, {118, 60}, {40, 46}, {88, 50}, {4, 64}, {44, 80},
                                         {86, 76}, {8, 112}, {36, 116}, {94, 114}, {120, 108}, {64, 30}, {120, 22}, {2, 40}};
    for (int i = 0; i < 16; i++) {
        const int x = kWave[i][0] + (int)((t / 350 + i * 3) % 6) - 3, y = kWave[i][1] + (int)((t / 900 + i) % 2);
        const uint8_t c = kWave[i][1] < 60 ? GC_CYAN : GC_BLUE;
        colBgPx(x, y, c); colBgPx(x + 1, y - 1, c); colBgPx(x + 2, y - 1, c); colBgPx(x + 3, y, c);
    }
    // two clouds drifting over the top, their shadows on the water
    for (int k = 0; k < 2; k++) {
        const int cx = (int)((t / (60 + k * 25) + k * 70) % 170) - 20, cy = 15 + k * 4;
        colBgDither(cx - 6 + 3, cy + 6, 16, 3, GC_DARK, 2);
        colBgDisc(cx, cy, 3, GC_WHITE); colBgDisc(cx + 4, cy - 1, 4, GC_WHITE); colBgDisc(cx + 8, cy, 3, GC_WHITE);
        colBgRect(cx - 2, cy + 1, 13, 3, GC_WHITE);
    }
    // the bridges from the house: sand planks, the chosen one's marching in yellow
    for (int c = 1; c < MENU_TAB_COUNT; c++) {
        int ax0, ay0, ax1, ay1; gmLandPos(0, ax0, ay0); gmLandPos(c, ax1, ay1);
        const float x0 = (float)ax0, y0 = (float)ay0, x1 = (float)ax1, y1 = (float)ay1;
        const float len = sqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0));
        const int off = c == menuCategory ? (int)((t / 120) % 4) : 0;
        for (float s = 16.0f + off; s < len - 16.0f; s += 4.0f) {
            const int px = (int)(x0 + (x1 - x0) * s / len), py = (int)(y0 + (y1 - y0) * s / len);
            const uint8_t col = c == menuCategory ? GC_YELLOW : GC_SAND;
            colBgPx(px, py, col); colBgPx(px + 1, py, col); colBgPx(px, py + 1, GC_DARK);
        }
    }
    // the islands: a shadow, a beach, the grass (lit from the top left), a badge with the land's logo
    oled.setFont(u8g2_font_4x6_tf);
    for (int c = 0; c < MENU_TAB_COUNT; c++) {
        const bool sel = c == menuCategory;
        int lx, ly; gmLandPos(c, lx, ly);
        const int x = lx, y = ly - (sel && ((t / 300) & 1) ? 1 : 0);
        if (!thSprC("ile", x, ly)) {                // (the theme's island, else drawn)
            colBgDisc(x + 2, ly + 3, 16, GC_DARK);
            colBgDisc(x, ly, 16, GC_SAND);
            colBgDisc(x, ly - 1, 13, GC_GREEN);
            colBgDither(x - 10, ly - 12, 12, 8, GC_LIME, 2);
        }
        colBgRRect(x - 11, y - 11, 23, 23, 5, sel ? gmLandCol(c) : GC_BLACK);
        if (sel) colBgRRect(x - 9, y - 9, 19, 19, 4, gmLandCol(c));
        if (!thTabIcon(c, x, y)) gmLogo(c, x, y, t);
        colRect(x - 11, y - 11, 23, 23, sel ? GC_BLACK : gmLandCol(c));
        if (sel) for (int i = 0; i < 4; i++) {     // sparkles turning around it
            const float a = t * 0.004f + i * 1.571f;
            const int sx = x + (int)lroundf(cosf(a) * 19.0f), sy = y + (int)lroundf(sinf(a) * 19.0f);
            colBgPx(sx, sy, GC_YELLOW); colBgPx(sx - 1, sy, GC_WHITE); colBgPx(sx + 1, sy, GC_WHITE); colBgPx(sx, sy - 1, GC_WHITE); colBgPx(sx, sy + 1, GC_WHITE);
        }
        // its name on a dark plaque under it
        const int w = oled.getStrWidth(gmLandShort(c));
        colBgRRect(x - w / 2 - 2, ly + 13, w + 4, 8, 2, GC_BLACK);
        oled.drawStr(x - w / 2, ly + 19, gmLandShort(c));
        colRect(x - w / 2, ly + 14, w, 6, sel ? GC_YELLOW : GC_WHITE);
    }
    gmHeroHw((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
    // the banner: the land's name and its modes, black on its colour
    colBgRect(0, 0, 128, 10, lc);
    colBgRect(0, 10, 128, 1, GC_BLACK);
    oled.setFont(u8g2_font_5x7_tf);
    char b[32];
    const int n = menuCatSize(menuCategory);
    snprintf(b, sizeof b, "%s  %d MODE%s", gmLandName(menuCategory), n, n > 1 ? "S" : "");
    oled.drawStr((128 - oled.getStrWidth(b)) / 2, 8, b);
    colRect(0, 0, 128, 8, GC_BLACK);
    oled.setFont(u8g2_font_4x6_tf);
    colBgRRect(0, 120, 52, 8, 2, GC_BLACK);
    oled.drawStr(2, 127, "CLIC:ENTRER");
    colRect(0, 120, 48, 8, GC_WHITE);
}

static void gmDrawLandHw(unsigned long t) {
    const uint8_t lc = gmLandCol(menuCategory);
    // the header: the land's logo and name, black on its colour
    colBgRect(0, 0, 128, 22, lc);
    colBgRect(0, 22, 128, 2, GC_BLACK);
    gmLogo(menuCategory, 11, 10, t);
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(24, 14, gmLandName(menuCategory));
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(127 - oled.getStrWidth("^ CARTE"), 7, "^ CARTE");
    colRect(0, 0, 128, 24, GC_BLACK);
    const uint8_t n = menuCatSize(menuCategory);
    if (!n) { const char* e = "ENCORE PERSONNE ICI"; colBgRect(0, 24, 128, 104, GC_DARK); oled.drawStr((128 - oled.getStrWidth(e)) / 2, 70, e); return; }
    // three streets of 32 pixels (on the tiles): the sky, the houses, the grass, the road where their names are
    const int CW = menuColW(), CH = 32, Y0 = 24, visRows = 3, OX = (CW - 44) / 2;   // (the theme's COLONNES: a house centred in its column)
    const uint8_t rows = (n + menuCols() - 1) / menuCols();
    const uint8_t scroll = menuRow >= visRows ? menuRow - visRows + 1 : 0;
    colBgVGrad(0, 24, 128, 104, GC_CYAN, GC_BLUE);
    for (int vr = 0; vr < visRows; vr++) {
        const int y = Y0 + vr * CH;
        colBgRect(0, y + 22, 128, 2, GC_GREEN);
        colBgRect(0, y + 24, 128, 8, GC_SAND);
        colBgDither(0, y + 24, 128, 1, GC_GREEN, 2);
    }
    for (int vr = 0; vr < visRows; vr++) {
        const int r = scroll + vr; if (r >= rows) break;
        for (int c = 0; c < menuCols(); c++) {
            const int idx = r * menuCols() + c; if (idx >= n) continue;
            const MenuItem it = menuCatItem(menuCategory, (uint8_t)idx);
            const int x = c * CW + OX, y = Y0 + vr * CH;
            const bool sel = r == menuRow && c == menuCol;
            const uint8_t wall = modeAccent(menuItemAppMode(it));
            const uint8_t roof = wall == GC_RED ? GC_ORANGE : GC_RED;
            // the house: a shadow, its walls in its mode's colour, a roof, a door, a window lit at night... and smoke from the chosen one
            if (!thSprFeet(sel ? "maison_ouverte" : "maison", x + 20, y + 22) && !thSprFeet("maison", x + 20, y + 22)) {   // (the theme's house)
                colBgRect(x + 10, y + 12, 26, 11, GC_DARK);
                colBgRect(x + 8, y + 10, 25, 12, wall);
                gmBgRoof(x + 20, y + 1, x + 5, x + 35, y + 10, roof);
                colBgRect(x + 27, y + 2, 3, 5, GC_DARK);   // the chimney
                colBgRect(x + 9, y + 15, 4, 7, sel ? GC_YELLOW : GC_DARK);   // the door: open (lit) on the chosen house
            }
            if (sel) for (int k = 0; k < 3; k++) {
                const int sy = y + 1 - (int)((t / 150 + k * 3) % 9);
                colBgDisc(x + 28 + (k & 1), sy, k == 2 ? 1 : 2, GC_GREY);
            }
            if (!thModeIcon(it, x + 23, y + 16)) { gmGlyph(it, x + 23, y + 16, t); colRect(x + 8, y + 8, 32, 16, GC_BLACK); }   // the icon: black on the walls
            // its name on the road; the chosen one on a black plaque
            const char* lb = menuLabels[it];
            const int w = oled.getStrWidth(lb);
            if (sel) colBgRRect(x + 20 - w / 2 - 3, y + 24, w + 6, 8, 2, GC_BLACK);
            oled.drawStr(x + 20 - w / 2, y + 30, lb);
            colRect(x, y + 24, 40, 8, sel ? GC_YELLOW : GC_BLACK);
        }
    }
    if (rows > visRows) {                          // more houses below / above
        if (scroll + visRows < rows) { oled.drawTriangle(124, 125, 127, 121, 121, 121); colRect(120, 120, 8, 8, GC_BLACK); }
        if (scroll > 0) { oled.drawTriangle(124, 25, 127, 29, 121, 29); colRect(120, 24, 8, 8, GC_BLACK); }
    }
    gmHeroHw((int)lroundf(gmX), (int)lroundf(gmY), gmMoving, t);
}
#endif

#include "menu_games.inc"   // DONJON, PLATEFORME, ESPACE, PLATEAU (HWV2)

static void gmIris(unsigned long t) {
    if (!gmTransMs || t - gmTransMs >= 350) return;
    const float r = 6.0f + (float)(t - gmTransMs) / 350.0f * 86.0f;
    oled.setDrawColor(0);
    for (int y = 0; y < 128; y++) {
        const float dy = (float)y - 64.0f;
        if (fabsf(dy) >= r) { oled.drawHLine(0, y, 128); colBgRect(0, y, 128, 1, GC_BLACK); continue; }
        const int w = (int)sqrtf(r * r - dy * dy);
        if (64 - w > 0) { oled.drawHLine(0, y, 64 - w); colBgRect(0, y, 64 - w, 1, GC_BLACK); }
        if (64 + w < 128) { oled.drawHLine(64 + w, y, 128 - (64 + w)); colBgRect(64 + w, y, 128 - (64 + w), 1, GC_BLACK); }
    }
    oled.setDrawColor(1);
}

// A new view (the menu opened, a land entered or left): its time, for the iris, and the character put in place. Called by
// loop() at each pass (gmMenuPoll()), so the iris starts when the view changed, not at its first drawing.
static bool gmSnap = false;
static void gmMenuPoll() {
    if (!menuOpen) { gmWasOpen = false; return; }
    if (!gmWasOpen || gmWasOnMap != menuOnTabBar) { const unsigned long t = millis(); gmTransMs = t ? t : 1; gmSnap = true; }
    gmWasOpen = true; gmWasOnMap = menuOnTabBar;
}
static void gmDraw() {
    gmMenuPoll();
    const unsigned long t = millis();
    const bool newView = gmSnap;
    gmSnap = false;
    float tx, ty;
#ifdef GRVEP_HWV2
    const bool hw = colBgBegin();                   // the colour design (no memory: the 1-bit one)
#else
    const bool hw = false;
#endif
#ifdef GRVEP_HWV2
    if (hw && g_set.ui != UI_GAME) {                // the four other games (menu_games.inc)
        if (newView) { s_gdCam = menuCol * (g_set.ui == UI_BOARD ? 40.0f : 44.0f); s_gdRot = (float)menuCol; s_gdCamMs = s_gdRotMs = t; }
        gdTarget(tx, ty);
        gmWalk(tx, ty, t, newView);
        gdDraw(t);
        gdTarget(tx, ty);                           // (the camera moved: the hero follows it this frame)
        gmIris(t);
        return;
    }
#endif
    if (menuOnTabBar) { int lx, ly; gmLandPos(menuCategory, lx, ly); tx = lx - (hw ? 20.0f : 17.0f); ty = ly + (hw ? 4.0f : 8.0f); }
    else {
        const uint8_t scroll = menuRow >= 3 ? menuRow - 2 : 0;
        if (hw) { tx = menuCol * menuColW() + (menuColW() - 44) / 2 + 3.0f; ty = 24 + (menuRow - scroll) * 32 + 30.0f; }
        else { tx = menuCol * 42 + 4.0f; ty = 22 + (menuRow - scroll) * 33 + 23.0f; }
    }
    gmWalk(tx, ty, t, newView);
#ifdef GRVEP_HWV2
    if (hw) { if (menuOnTabBar) gmDrawMapHw(t); else gmDrawLandHw(t); gmIris(t); return; }
#endif
    if (menuOnTabBar) gmDrawMap(t); else gmDrawLand(t);
    gmIris(t);
}

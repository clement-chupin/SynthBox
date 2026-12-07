// MODE_NOISE — a coloured noise to test the screen (2026-12-03, the owner: "un mode qui affiche un noise coloré réglable en taille, en
// couleur, en forme, en vitesse d'évolution afin de tester les capacités de l'écran"). The 128 x 128 above the strip painted on the
// colour canvas (include/grv_color.h: the 16 colours of the palette, pixel by pixel; the gradients dithered between them), u8g2 drawing
// only the info line. K1 the grain (1..16 px), K2 the palette, K3 the shape, K4 the speed; the keys: rows 1-2 the 8 shapes, rows 3-4 the
// 8 palettes. B1 the info line (with the frames a second the panel receives and the share of its tiles sent: what the SPI keeps up with),
// B2 a new draw, B3 freeze. Nothing here makes a sound. On the first board (1-bit OLED): a pixel lit where the colour's index is odd.

static const uint8_t kNoSizes[] = {1, 2, 3, 4, 6, 8, 12, 16};
static constexpr int kNoSizeN = (int)(sizeof kNoSizes / sizeof kNoSizes[0]);
struct NoPal { const char* name; uint8_t n; uint8_t c[8]; };
static const NoPal kNoPals[8] = {   // (the gradient shapes go through them in this order)
    {"ARC-EN-CIEL", 8, {GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME, GC_GREEN, GC_CYAN, GC_BLUE, GC_VIOLET}},
    {"FEU",         5, {GC_BLACK, GC_RED, GC_ORANGE, GC_YELLOW, GC_WHITE}},
    {"OCEAN",       5, {GC_BLACK, GC_BLUE, GC_TEAL, GC_CYAN, GC_WHITE}},
    {"FORET",       5, {GC_BLACK, GC_GREEN, GC_LIME, GC_YELLOW, GC_SAND}},
    {"GRIS",        4, {GC_BLACK, GC_DARK, GC_GREY, GC_WHITE}},
    {"RVB",         4, {GC_BLACK, GC_RED, GC_GREEN, GC_BLUE}},
    {"NEON",        5, {GC_BLACK, GC_PINK, GC_VIOLET, GC_CYAN, GC_LIME}},
    {"NOIR/BLANC",  2, {GC_BLACK, GC_WHITE}},
};
static const char* const kNoShapes[8] = {"CARRES", "DISQUES", "LOSANGES", "LIGNES H", "LIGNES V", "PLASMA", "NUAGE", "ANNEAUX"};
static constexpr int kNoGradShape = 5;   // PLASMA, NUAGE, ANNEAUX: a value per pixel through the palette

static uint8_t  s_noSize = 3, s_noPal = 0, s_noShape = 0;
static float    s_noSpeed = 0.5f;
static bool     s_noInfo = true, s_noFrozen = false;
static uint8_t* s_noCells = nullptr;     // the random shapes' cells (128 x 160 at most, a colour index each), PSRAM at the first entry
static float    s_noT = 0.0f;            // the gradient shapes' time
static uint32_t s_noLastMs = 0, s_noRng = 0x9E3779B9u;
static float    s_noCellAcc = 0.0f;
static uint32_t s_noDraws = 0;           // frames drawn (the simulator's "frames a second")
PSRAM_TABLE(s_noLat, int8_t[2][34 * 42]);   // NUAGE's lattices (the one it leaves, the one it goes to; PSRAM: 2.8 KB, 2026-12-04)
#define s_noLat PSRAM_TAB(s_noLat)
static float    s_noLatT = 0.0f;

static uint32_t noRand() { s_noRng ^= s_noRng << 13; s_noRng ^= s_noRng >> 17; s_noRng ^= s_noRng << 5; return s_noRng; }
static int noCellsW() { return (128 + kNoSizes[s_noSize] - 1) / kNoSizes[s_noSize]; }
static int noCellsH() { return (160 + kNoSizes[s_noSize] - 1) / kNoSizes[s_noSize]; }
static uint8_t noRandCol() { const NoPal& p = kNoPals[s_noPal]; return p.c[noRand() % p.n]; }
static void noFillCells() { if (s_noCells) for (int i = 0; i < 128 * 160; i++) s_noCells[i] = noRandCol(); }
static void noFillLat(int8_t* l) { for (int i = 0; i < 34 * 42; i++) l[i] = (int8_t)(noRand() & 127); }
static void noRedraw() { noFillCells(); noFillLat(s_noLat[0]); noFillLat(s_noLat[1]); s_noLatT = 0.0f; }

static CtrlLabels noLabels() { return {"-", "-", "-", "TAILLE", "COULEUR", "FORME", "VITESSE", "-", "-"}; }
static void noEnter(uint8_t prev) {
    (void)prev;
    if (!s_noCells) s_noCells = (uint8_t*)smpBigAlloc(128 * 160);
    s_noRng ^= millis() * 2654435761u;
    noRedraw();
    s_noLastMs = millis();
}
static void noButton(uint8_t btn, bool pressed) { (void)btn; (void)pressed; }
static bool noModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3 (hwv2ModeBtn())
    if (i == 0) { if (act) s_noInfo = !s_noInfo; snprintf(lbl, n, "%s", s_noInfo ? "INFO ON" : "INFO OFF"); return true; }
    if (i == 1) { if (act) noRedraw(); snprintf(lbl, n, "TIRAGE"); return true; }
    if (act) s_noFrozen = !s_noFrozen;
    snprintf(lbl, n, "%s", s_noFrozen ? "FIGE" : "ANIME");
    return true;
}
static void noKey(uint8_t row, uint8_t col, bool pressed) {
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int i = (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);   // the 4 x 4 from its top-left key
    if (i < 8) { s_noShape = (uint8_t)i; msgShow("FORME", kNoShapes[i]); }
    else { s_noPal = (uint8_t)(i - 8); noFillCells(); msgShow("COULEUR", kNoPals[s_noPal].name); }
}
static void noFmt(int i, char* out, size_t n, float* norm) {
    switch (i) {
        case 0: snprintf(out, n, "%d PX", kNoSizes[s_noSize]); *norm = s_noSize / (float)(kNoSizeN - 1); potEnum(kNoSizeN); break;
        case 1: snprintf(out, n, "%s", kNoPals[s_noPal].name); *norm = s_noPal / 7.0f; potEnum(8); break;
        case 2: snprintf(out, n, "%s", kNoShapes[s_noShape]); *norm = s_noShape / 7.0f; potEnum(8); break;
        default: snprintf(out, n, "%d%%", (int)lroundf(s_noSpeed * 100.0f)); *norm = s_noSpeed; break;
    }
}
static bool noPotLive(int i, char* out, size_t n, float* norm) { if (i < 0 || i > 3) return false; noFmt(i, out, n, norm); return true; }
static void noPots() {
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_NOISE * 4096);
        auto stepped = [&](float per) { acc += d * per; const int s = (int)acc; acc -= (float)s; return s; };
        // (the step taken once, before constrain(): on the board it is Arduino's macro, which evaluates its argument up to three
        // times; stepped() consumed the accumulator each time and the palette went past 7: a division by zero, a crash)
        const int st = k < 3 ? stepped(10.0f) : 0;
        switch (k) {
            case 0: s_noSize = (uint8_t)constrain((int)s_noSize + st, 0, kNoSizeN - 1); break;
            case 1: { const int p = grvClamp((int)s_noPal + st, 0, 7); if (p != s_noPal) { s_noPal = (uint8_t)p; noFillCells(); } break; }
            case 2: s_noShape = (uint8_t)constrain((int)s_noShape + st, 0, 7); break;
            default: s_noSpeed = constrain(s_noSpeed + d, 0.0f, 1.0f); break;
        }
    }
}
static void noTick() {}
// The keys and the knobs show the screen (the owner: "la couleur des potards et des touches synchro avec le noise de l'écran"): each
// key the average colour of its 32 x 40 part of the 128 x 160 (the 4 x 4 as the keys sit), each knob that of a part near where it sits
// on the panel (VOLUME the whole screen's centre, K1-K4 the quadrants, R1-R3 the bottom band) — g_hwv2KnobRgb, hwv2LedsBoard().
static uint32_t noAvgRgb(int x0, int y0, int w, int h) {
    uint32_t r = 0, g = 0, b = 0, n = 0;
    for (int y = y0 + h / 8; y < y0 + h; y += max(1, h / 4)) for (int x = x0 + w / 8; x < x0 + w; x += max(1, w / 4)) {
#ifdef GRVEP_HWV2
        const uint8_t c = colBgGet(x, y);
        const uint32_t rgb = g_grvPal[c < GC_COUNT ? c : 0];
#else
        const uint32_t rgb = 0x808080u;
#endif
        r += (rgb >> 16) & 255; g += (rgb >> 8) & 255; b += rgb & 255; n++;
    }
    if (!n) return 0;
    return (r / n) << 16 | (g / n) << 8 | (b / n);
}
// (computed by noDraw() once the canvas is painted: the LEDs' task read it while the frame was cleared and repainted, the keys blinked
// even frozen, 2026-12-03)
static uint32_t s_noKeyRgb[16], s_noKnobRgb[8];
static bool     s_noRgbOk = false;
static void noLedsCompute() {
#ifdef GRVEP_HWV2
    if (!g_colBgOn || !g_colBg) return;
    for (int i = 0; i < 16; i++) s_noKeyRgb[i] = noAvgRgb((i & 3) * 32, (i >> 2) * 40, 32, 40);
    static const int16_t kPart[8][4] = {{32, 40, 64, 80},                                      // VOLUME
                                        {0, 0, 64, 80}, {64, 0, 64, 80}, {0, 80, 64, 80}, {64, 80, 64, 80},   // K1-K4
                                        {0, 120, 43, 40}, {43, 120, 42, 40}, {85, 120, 43, 40}};               // R1-R3
    for (int k = 0; k < 8; k++) s_noKnobRgb[k] = noAvgRgb(kPart[k][0], kPart[k][1], kPart[k][2], kPart[k][3]);
    s_noRgbOk = true;
#endif
}
static void noLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int li = crdToIdx((KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c), 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int i = (KBD_NOTE_ROWS - 1 - r) * 4 + (KBD_COLS - 1 - c);   // 0 = the top-left key
        if (!s_noRgbOk) { const bool sel = i < 8 ? i == s_noShape : i - 8 == s_noPal; const uint8_t v = sel ? 200 : 18; leds[li] = CRGB(v, v, v); continue; }
        const uint32_t rgb = s_noKeyRgb[i];
        // (the strip shows code (r, g, b) as (g, b, r): the colour as seen is written CRGB(b, r, g), leds_hwv2.cpp's seen())
        leds[li] = CRGB(rgb & 255, (rgb >> 16) & 255, (rgb >> 8) & 255);
    }
#ifdef GRVEP_HWV2
    if (s_noRgbOk) {
        for (int k = 0; k < 8; k++) g_hwv2KnobRgb[k] = s_noKnobRgb[k];
        g_hwv2KnobRgbMask = 0xFF;
    }
#endif
}

// a value 0..255 through the palette, dithered (4 x 4 Bayer) between its neighbouring colours
static uint8_t noGrad(int v, int x, int y) {
    static const uint8_t kBayer[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
    const NoPal& p = kNoPals[s_noPal];
    const int span = (p.n - 1) * 16;                     // (16 dither levels between two colours)
    const int pos = (v & 255) * span / 256;
    const int i = pos >> 4, f = pos & 15;
    return p.c[min(p.n - 1, i + (f > kBayer[(y & 3) * 4 + (x & 3)] ? 1 : 0))];
}
static int8_t noSin(int a) {   // a in 1/256 of a turn, -127..127
    static int8_t t[256];
    static bool init = false;
    if (!init) { for (int i = 0; i < 256; i++) t[i] = (int8_t)lroundf(sinf(i * 6.2831853f / 256.0f) * 127.0f); init = true; }
    return t[a & 255];
}
static inline void noPx(int x, int y, uint8_t c) {
#ifdef GRVEP_HWV2
    colBgPx(x, y, c);
#else
    if (c & 1) oled.drawPixel(x, y);
#endif
}

static void noDraw(char* buf, size_t bufN) {
    const uint32_t now = millis();
    const float dt = (float)min<uint32_t>(now - s_noLastMs, 200u) * 0.001f;
    s_noLastMs = now;
    s_noDraws++;
#ifdef GRVEP_HWV2
    if (!colBgBegin()) { oled.setFont(u8g2_font_5x7_tf); oled.drawStr(4, 60, "NOISE: PAS DE MEMOIRE"); return; }
#endif
    const int S = kNoSizes[s_noSize], W = noCellsW(), H = noCellsH();
    const float sp = s_noFrozen ? 0.0f : s_noSpeed;
    // the evolution: the random shapes redraw a share of their cells (all of them every 50 ms at full speed), the gradients move on
    if (s_noShape < kNoGradShape) {
        if (s_noCells) {
            s_noCellAcc += (float)(W * H) * sp * sp * dt * 20.0f;
            int n = (int)s_noCellAcc; s_noCellAcc -= (float)n;
            if (n > W * H) n = W * H;
            while (n-- > 0) { const uint32_t r = noRand(); s_noCells[((r >> 8) % (uint32_t)H) * W + (r & 0xFF) % (uint32_t)W] = noRandCol(); }
        }
    } else {
        s_noT += dt * sp * 4.0f;
        s_noLatT += dt * sp * 1.5f;
        if (s_noLatT >= 1.0f) { s_noLatT -= 1.0f; memcpy(s_noLat[0], s_noLat[1], sizeof s_noLat[0]); noFillLat(s_noLat[1]); }
    }
    const int top = 0, bottom = 160;   // the whole screen (the status strip is not drawn in NOISE: hwv2FullScreen())
    switch (s_noShape) {
        case 0: case 3: case 4:   // squares, horizontal / vertical lines: a cell's colour on its block
            if (!s_noCells) break;
            for (int y = top; y < bottom; y++) for (int x = 0; x < 128; x++) {
                const int cx = s_noShape == 3 ? 0 : x / S, cy = s_noShape == 4 ? 0 : y / S;
                noPx(x, y, s_noCells[cy * W + cx]);
            }
            break;
        case 1: case 2: {         // discs / diamonds on black
            if (!s_noCells) break;
            const int r2 = S * S / 4, r = S / 2;
            for (int y = top; y < bottom; y++) for (int x = 0; x < 128; x++) {
                const int dx = 2 * (x % S) - (S - 1), dy = 2 * (y % S) - (S - 1);   // (twice the distance to the cell's centre)
                const bool in = S < 3 || (s_noShape == 1 ? dx * dx + dy * dy <= 4 * r2 : abs(dx) + abs(dy) <= 2 * r);
                noPx(x, y, in ? s_noCells[(y / S) * W + x / S] : GC_BLACK);
            }
            break;
        }
        case 5: {                 // plasma: four sines, their scale the grain
            const int t = (int)(s_noT * 40.0f), k = 256 / (S * 8);
            for (int y = top; y < bottom; y += 1) for (int x = 0; x < 128; x++) {
                const int bx = x / S * S, by = y / S * S;
                const int v = noSin(bx * k + t) + noSin(by * k * 13 / 10 - t * 7 / 10) + noSin((bx + by) * k * 7 / 10 + t * 13 / 10)
                            + noSin((int)(sqrtf((float)((bx - 64) * (bx - 64) + (by - 80) * (by - 80))) * k) - t);
                noPx(x, y, noGrad((v + 508) * 255 / 1016, x, y));
            }
            break;
        }
        case 6: {                 // clouds: two random lattices of 4 x S px, blended in time, bilinear between their points
            const int L = 4 * S, n = 128 / L + 2;
            const int f = (int)(s_noLatT * 256.0f);
            auto lat = [&](int gx, int gy) { const int i = (gy % 42) * 34 + gx % 34; return (s_noLat[0][i] * (256 - f) + s_noLat[1][i] * f) >> 8; };
            (void)n;
            for (int y = top; y < bottom; y++) for (int x = 0; x < 128; x++) {
                const int gx = x / L, gy = y / L, fx = (x % L) * 256 / L, fy = (y % L) * 256 / L;
                const int sx = fx * fx * (768 - 2 * fx) >> 16, sy = fy * fy * (768 - 2 * fy) >> 16;   // (smoothstep, 0..256)
                const int a = lat(gx, gy), b = lat(gx + 1, gy), c = lat(gx, gy + 1), d = lat(gx + 1, gy + 1);
                const int ab = a + ((b - a) * sx >> 8), cd = c + ((d - c) * sx >> 8);
                noPx(x, y, noGrad((ab + ((cd - ab) * sy >> 8)) * 2, x, y));
            }
            break;
        }
        default: {                // rings from the centre, moving outwards
            const int t = (int)(s_noT * 60.0f);
            for (int y = top; y < bottom; y++) for (int x = 0; x < 128; x++) {
                const int bx = x / S * S - 64, by = y / S * S - 80;
                const int d = (int)sqrtf((float)(bx * bx + by * by));
                noPx(x, y, noGrad(((d * 256 / (S * 12)) - t) & 255, x, y));
            }
            break;
        }
    }
    noLedsCompute();   // (before the info lines: the image's colours)
    if (!s_noInfo) return;
    // the info line: the settings, the frames a second the panel receives and the share of its tiles sent each frame
    static uint32_t fpsAt = 0, fpsFrames0 = 0, fpsTiles0 = 0;
    static float fps = 0.0f, tilesPct = 0.0f;
#if defined(GRVEP_HWV2) && !defined(SIMULATOR)
    const uint32_t frames = g_hwv2Frames, tiles = g_hwv2Tiles;
#else
    const uint32_t frames = s_noDraws, tiles = s_noDraws * 320u;
#endif
    if (now - fpsAt >= 1000) {
        const uint32_t df = frames - fpsFrames0;
        fps = df * 1000.0f / (float)max<uint32_t>(1, now - fpsAt);
        tilesPct = df ? (tiles - fpsTiles0) * 100.0f / (df * 320.0f) : 0.0f;
        fpsAt = now; fpsFrames0 = frames; fpsTiles0 = tiles;
    }
    oled.setFont(u8g2_font_4x6_tf);
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 8); oled.setDrawColor(1);
    snprintf(buf, bufN, "%dPX %s %s %d%%", S, kNoShapes[s_noShape], kNoPals[s_noPal].name, (int)lroundf(s_noSpeed * 100.0f));
    oled.drawStr(1, 6, buf);
    oled.setDrawColor(0); oled.drawBox(0, 152, 128, 8); oled.setDrawColor(1);
    snprintf(buf, bufN, "%.1f IMG/S  %d%% DES TUILES%s", fps, (int)lroundf(tilesPct), s_noFrozen ? "  FIGE" : "");
    oled.drawStr(1, 158, buf);
#ifdef GRVEP_HWV2
    colBgRect(0, 0, 128, 8, GC_BLACK); colBgRect(0, 152, 128, 8, GC_BLACK);
    colRect(0, 0, 128, 8, GC_WHITE, GC_BLACK); colRect(0, 152, 128, 8, GC_YELLOW, GC_BLACK);
#endif
}
uint32_t simtNoise(int k) {   // the runner's noise* metrics
    switch (k) {
        case 0: return kNoSizes[s_noSize];
        case 1: return s_noPal + 1u;
        case 2: return s_noShape + 1u;
        case 3: return (uint32_t)lroundf(s_noSpeed * 100.0f);
        case 4: return s_noFrozen ? 1u : 0u;
        case 5: return s_noInfo ? 1u : 0u;
        case 6: { uint32_t h = 2166136261u;   // the canvas's hash: changes when the noise moves
#ifdef GRVEP_HWV2
                  if (g_colBg) for (int i = 0; i < 64 * 160; i++) h = (h ^ g_colBg[i]) * 16777619u;
#endif
                  return h & 0x7FFFFFFF; }
    }
    return 0;
}

// A theme's sprites (2026-12-05, the owner: "donne-moi la possibilité de faire moi-même mes sprites afin de créer mon propre mode
// graphique"; picked: one PNG per sprite). tools/theme_build.py turns docs/themes/NAME/sprites/*.png into the theme's sprites.bin, which
// grvThemeApply() reads here into PSRAM (48 KB at most). The menus draw a sprite by its name (its PNG's name, lower case) where they have
// one, else their own drawing: docs/themes/README.md lists the names each navigation looks for (mode_fm1, onglet_synth, heros, coffre...).
//
// sprites.bin: "GSP1", u16 count, u16 0, then count entries {char name[16]; u8 w, h; u16 0; u32 offset} and the pixels: 4 bits each
// (two a byte, the even one low), row by row, 0 = transparent, 1..15 = the theme's colour of that number (g_grvPal, GC_*).
struct ThSprHdr { char name[16]; uint8_t w, h; uint16_t pad; uint32_t off; };
static_assert(sizeof(ThSprHdr) == 24, "sprites.bin's entry");
static uint8_t* s_thSpr = nullptr;
static uint32_t s_thSprLen = 0;
static uint16_t s_thSprN = 0;
static constexpr uint32_t kThSprMax = 48 * 1024;

static void thSpritesLoad(const char* dir) {
    if (s_thSpr) { free(s_thSpr); s_thSpr = nullptr; }
    s_thSprLen = 0; s_thSprN = 0;
#ifdef GRVEP_HWV2
    if (!dir || !sdReady) return;
    char p[48];
    snprintf(p, sizeof p, "%s/sprites.bin", dir);
    File f = SD.open(p, FILE_READ);
    if (!f) return;
    const uint32_t n = (uint32_t)f.size();
    if (n < 8 || n > kThSprMax) { f.close(); Serial.printf("[THEME] %s: %u bytes, ignored (8..%u)\n", p, (unsigned)n, (unsigned)kThSprMax); return; }
    uint8_t* b = (uint8_t*)smpBigAlloc(n);
    if (!b) { f.close(); Serial.printf("[THEME] %s: no %u bytes free\n", p, (unsigned)n); return; }
    const bool ok = f.read(b, n) == (int)n;
    f.close();
    const uint16_t cnt = (uint16_t)(b[4] | b[5] << 8);
    if (!ok || memcmp(b, "GSP1", 4) || 8u + cnt * sizeof(ThSprHdr) > n) { free(b); Serial.printf("[THEME] %s: not a sprites.bin\n", p); return; }
    s_thSpr = b; s_thSprLen = n; s_thSprN = cnt;
    Serial.printf("[THEME] %s: %u sprites, %u bytes\n", p, (unsigned)cnt, (unsigned)n);
#else
    (void)dir;
#endif
}
static const ThSprHdr* thSprFind(const char* name) {
    if (!s_thSpr || !name) return nullptr;
    const ThSprHdr* h = (const ThSprHdr*)(s_thSpr + 8);
    for (uint16_t i = 0; i < s_thSprN; i++) {
        if (strncasecmp(h[i].name, name, 16)) continue;
        const uint32_t bytes = ((uint32_t)h[i].w * h[i].h + 1) / 2;
        const uint32_t data = 8u + s_thSprN * sizeof(ThSprHdr);
        return data + h[i].off + bytes <= s_thSprLen ? &h[i] : nullptr;
    }
    return nullptr;
}
static uint16_t thSprCount() { return s_thSprN; }
// Drawn on the colour canvas, its top left at (x, y); flip: mirrored left / right. False: no such sprite (the caller draws its own).
static bool thSpr(const char* name, int x, int y, bool flip = false) {
#ifdef GRVEP_HWV2
    const ThSprHdr* h = thSprFind(name);
    if (!h) return false;
    const uint8_t* px = s_thSpr + 8 + s_thSprN * sizeof(ThSprHdr) + h->off;
    for (int r = 0; r < h->h; r++) for (int c = 0; c < h->w; c++) {
        const uint32_t i = (uint32_t)r * h->w + c;
        const uint8_t v = (uint8_t)((px[i >> 1] >> ((i & 1) * 4)) & 15);
        if (v) colBgPx(x + (flip ? h->w - 1 - c : c), y + r, v);
    }
    return true;
#else
    (void)name; (void)x; (void)y; (void)flip;
    return false;
#endif
}
static bool thSprC(const char* name, int cx, int cy, bool flip = false) {   // centred on (cx, cy)
    const ThSprHdr* h = thSprFind(name);
    return h && thSpr(name, cx - h->w / 2, cy - h->h / 2, flip);
}
static bool thSprFeet(const char* name, int fx, int fy, bool flip = false) {   // its bottom centre on (fx, fy): a character's feet
    const ThSprHdr* h = thSprFind(name);
    return h && thSpr(name, fx - h->w / 2, fy - h->h + 1, flip);
}
// A mode's icon: "mode_<its label>" (mode_fm1, mode_drums...); a tab's: "onglet_<its name>" (onglet_synth), else "onglet_<its number>"
static bool thModeIcon(MenuItem it, int cx, int cy) {
    char n[24]; snprintf(n, sizeof n, "mode_%s", menuLabels[it]);
    for (char* c = n; *c; c++) *c = (char)tolower((unsigned char)*c);
    return thSprC(n, cx, cy);
}
static bool thTabIcon(int tab, int cx, int cy) {
    char n[24]; snprintf(n, sizeof n, "onglet_%s", menuTabName(tab));
    for (char* c = n; *c; c++) *c = (char)tolower((unsigned char)*c);
    if (thSprC(n, cx, cy)) return true;
    snprintf(n, sizeof n, "onglet_%d", tab);
    return thSprC(n, cx, cy);
}
// The hero, its feet at (x, y), facing left or right, standing or a step: "heros" / "heros_pas" (looking right; mirrored for the left
// unless "heros_gauche" / "heros_pas_gauche" exist); a navigation may ask another name first (a ship, a pawn: `alt`).
static bool thHero(const char* alt, int x, int y, bool left, bool step) {
    char n[24];
    for (int k = 0; k < 2; k++) {
        const char* base = k == 0 ? alt : "heros";
        if (!base) continue;
        if (left) { snprintf(n, sizeof n, "%s%s_gauche", base, step ? "_pas" : ""); if (thSprFeet(n, x, y)) return true; }
        snprintf(n, sizeof n, "%s%s", base, step ? "_pas" : "");
        if (thSprFeet(n, x, y, left)) return true;
        if (step && thSprFeet(base, x, y, left)) return true;
    }
    return false;
}
long simtThemeSprites() { return (long)s_thSprN; }

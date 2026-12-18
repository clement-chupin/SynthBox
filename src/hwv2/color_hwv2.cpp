// HWV2's colour layer (include/grv_color.h): the tiles' colours, shared by the board and the simulator.
#ifdef GRVEP_HWV2
#include <string.h>
#include <stdlib.h>
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <esp_heap_caps.h>
#endif
#include "grv_color.h"

uint8_t* g_colAttr = nullptr;
uint8_t g_grvBrightPct = 100;
uint32_t g_hwv2KnobRgb[8];
uint8_t g_hwv2KnobRgbMask = 0;
float g_grvKnobLedMul = 1.0f;   // the knobs' LEDs against the keys' (MODE_PARAM's LED POTARDS / LED TOUCHES)   // the screen's brightness, % (MODE_PARAM's LUMINOSITE): the colours sent are scaled

// Bright colours that read well on the TFT's black, a PICO-8 like set (the panel's own gamma makes the darks darker).
const uint32_t kGrvPalette[GC_COUNT] = {
    0x000000,   // (unset)
    0x000000,   // BLACK
    0xF2F2F2,   // WHITE
    0x8C8C9C,   // GREY
    0x2E3146,   // DARK
    0xFF3355,   // RED
    0xFF8A1E,   // ORANGE
    0xFFE436,   // YELLOW
    0xA8F040,   // LIME
    0x2ED26A,   // GREEN
    0x1FB8A6,   // TEAL
    0x44D8FF,   // CYAN
    0x3C74FF,   // BLUE
    0xA866FF,   // VIOLET
    0xFF6EC4,   // PINK
    0xE8C878,   // SAND
};

// The theme (2026-12-01, the owner: "un mode graphique industriel" and "un template graphique, permettant que je dessine moi même mon
// propre mode graphique"): its 16 colours replace these (g_grvPal, what the screen is painted with), its background (128 x 160, 4 bits, in
// the flash or in PSRAM) is under every screen that has no canvas of its own (colBgGet()). main.cpp's "THEMES" block picks them.
uint32_t g_grvPal[GC_COUNT];
const uint8_t* g_colThemeBg = nullptr;
volatile uint8_t g_grvThemeGen = 0;   // changed with the theme: the display sends the whole frame again
static struct PalInit { PalInit() { memcpy(g_grvPal, kGrvPalette, sizeof g_grvPal); } } s_palInit;

uint8_t* g_colBg = nullptr;
bool g_colBgOn = false;
const uint16_t* g_colPhoto = nullptr;
bool g_colPhotoOn = false;
volatile uint32_t g_colPhotoGen = 0;

void colClear() {
    if (!g_colAttr) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        g_colAttr = (uint8_t*)heap_caps_malloc(GRV_COL_SX * GRV_COL_SY, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (!g_colAttr) g_colAttr = (uint8_t*)malloc(GRV_COL_SX * GRV_COL_SY);   // (no PSRAM left: 5 KB of internal RAM)
#else
        g_colAttr = (uint8_t*)malloc(GRV_COL_SX * GRV_COL_SY);
#endif
    }
    if (g_colAttr) memset(g_colAttr, 0, GRV_COL_SX * GRV_COL_SY);
    g_colBgOn = false;
    g_colPhotoOn = false;
}
uint32_t colTileSum(int tx, int ty) {
    if (!g_colAttr) return 0;
    uint32_t h = 2166136261u;
    for (int j = 0; j < 8; j++) for (int i = 0; i < 2; i++) h = (h ^ g_colAttr[(ty * 8 + j) * GRV_COL_SX + tx * 2 + i]) * 16777619u;
    return h;
}

bool colBgBegin() {
    if (!g_colBg) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        g_colBg = (uint8_t*)heap_caps_malloc(128 * 160 / 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
        g_colBg = (uint8_t*)malloc(128 * 160 / 2);
#endif
        if (!g_colBg) return false;
    }
    memset(g_colBg, 0, 128 * 160 / 2);
    g_colBgOn = true;
    return true;
}
void colBgRect(int x, int y, int w, int h, uint8_t c) {
    if (!g_colBgOn) return;
    for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++) colBgPx(i, j, c);
}
void colBgDisc(int cx, int cy, int r, uint8_t c) {
    if (!g_colBgOn) return;
    for (int j = -r; j <= r; j++) for (int i = -r; i <= r; i++) if (i * i + j * j <= r * r + r) colBgPx(cx + i, cy + j, c);
}
void colBgRRect(int x, int y, int w, int h, int r, uint8_t c) {
    if (!g_colBgOn) return;
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) {
        const int dx = i < r ? r - i : i >= w - r ? i - (w - r - 1) : 0, dy = j < r ? r - j : j >= h - r ? j - (h - r - 1) : 0;
        if (dx * dx + dy * dy <= r * r) colBgPx(x + i, y + j, c);
    }
}
void colBgDither(int x, int y, int w, int h, uint8_t c, int level) {
    if (!g_colBgOn || level < 1) return;
    for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++)
        if (level == 2 ? ((i + j) & 1) == 0 : (i % 2 == 0 && j % 2 == 0 && ((i / 2 + j / 2) & 1) == 0)) colBgPx(i, j, c);
}
void colBgVGrad(int x, int y, int w, int h, uint8_t top, uint8_t bot) {
    if (!g_colBgOn) return;
    for (int j = 0; j < h; j++) {
        const int q = j * 4 / (h > 0 ? h : 1);  // 4 bands: top, 75/25, 25/75 (a checker), bottom
        for (int i = 0; i < w; i++) {
            const bool chk = ((x + i + y + j) & 1) == 0, chk4 = ((x + i) & 1) == 0 && ((y + j) & 1) == 0;
            const uint8_t c = q == 0 ? top : q == 3 ? bot : q == 1 ? (chk4 ? bot : top) : (chk ? bot : top);
            colBgPx(x + i, y + j, c);
        }
    }
}
void colBgSprite(int x, int y, const char* const* rows, int n, const uint8_t* pal) {
    if (!g_colBgOn) return;
    for (int j = 0; j < n; j++)
        for (int i = 0; rows[j][i]; i++) if (rows[j][i] != '.') colBgPx(x + i, y + j, pal[rows[j][i] - 'a']);
}

void colRect(int x, int y, int w, int h, uint8_t fg, uint8_t bg) {
    if (w <= 0 || h <= 0 || !g_colAttr) return;
    int sx0 = x >> 2, sy0 = y, sx1 = (x + w - 1) >> 2, sy1 = y + h - 1;
#ifdef GRV_COL_TILES                                 // (a comparison build: the 8 x 8 tiles as before 2026-12-08)
    sx0 = (x & ~7) >> 2; sy0 = y & ~7; sx1 = (((x + w - 1) | 7)) >> 2; sy1 = (y + h - 1) | 7;
#endif
    if (x < 0) sx0 = 0;
    if (sy0 < 0) sy0 = 0;
    if (sx1 >= GRV_COL_SX) sx1 = GRV_COL_SX - 1;
    if (sy1 >= GRV_COL_SY) sy1 = GRV_COL_SY - 1;
    for (int sy = sy0; sy <= sy1; sy++)
        for (int sx = sx0; sx <= sx1; sx++) {
            uint8_t& a = g_colAttr[sy * GRV_COL_SX + sx];
            a = (uint8_t)((fg & 15) | (bg != GC_UNSET ? (bg << 4) : (a & 0xF0)));
        }
}

void colFillUnset(int y0, int y1, uint8_t fg, uint8_t bg) {   // rows y0..y1, exact
    if (!g_colAttr) return;
    int sy0 = y0, sy1 = y1;
    if (sy0 < 0) sy0 = 0;
    if (sy1 >= GRV_COL_SY) sy1 = GRV_COL_SY - 1;
    for (int sy = sy0; sy <= sy1; sy++)
        for (int sx = 0; sx < GRV_COL_SX; sx++) {
            uint8_t& a = g_colAttr[sy * GRV_COL_SX + sx];
            if (!(a & 15)) a = (uint8_t)(a | (fg & 15));
            if (!(a >> 4)) a = (uint8_t)(a | (bg << 4));
        }
}
#endif

#pragma once
// HWV2's colour screen (the owner, 2026-11-29: "refonte couleur complète"). The modes still draw in 1 bit with u8g2 (every screen of the
// first board stays as it is); this layer gives each 8 x 8 tile of the 128 x 160 screen its two colours, a foreground (the pixels drawn)
// and a background (the rest), from a palette of 16. 16 x 20 tiles: 320 bytes, no colour frame buffer (a 128 x 160 RGB565 frame is 40 KB,
// and the PSRAM has ~60 KB left after boot: structure/RAM_BUDGET.md).
//
// How it is used: drawScreen() clears the tiles to "unset" (0) with the frame; a mode's drawing colours its own parts with colRect()
// (a grid cell, a selected item, a bar); what stays unset gets the mode's theme when the frame is sent (colTheme(), the display task):
// the header in the mode's colour, the rest white on black. Popups colour themselves last. On the first board (no GRVEP_HWV2) every
// call is an empty inline: the same drawing code builds for both.
#include <stdint.h>

enum GrvCol : uint8_t {
    GC_UNSET = 0,               // (a tile no one coloured: the theme decides)
    GC_BLACK, GC_WHITE, GC_GREY, GC_DARK,
    GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME,
    GC_GREEN, GC_TEAL, GC_CYAN, GC_BLUE,
    GC_VIOLET, GC_PINK, GC_SAND,
    GC_COUNT
};

// Each knob's colour, the same on its LED and on the screen for what it changes (the owner, 2026-11-30: "voir quel élément est affecté
// par quel potard"): VOLUME white, K1 red, K2 yellow, K3 green, K4 blue (= P4..P7), R1 cyan (the filter), R2 violet (the reverb),
// R3 pink (the delay).
static const uint8_t kGrvKnobCol[8] = {GC_WHITE, GC_RED, GC_YELLOW, GC_GREEN, GC_BLUE, GC_CYAN, GC_VIOLET, GC_PINK};
#define GC_POT(i) (kGrvKnobCol[1 + ((i) & 3)])   // P4..P7's (i = 0..3) colour
#ifdef GRVEP_HWV2
#define GRV_POT_FMT "K%d"                        // P4..P7 are named after the knobs on HWV2: K1..K4
#define GRV_POT_NUM(i) ((i) + 1)
#else
#define GRV_POT_FMT "P%d"
#define GRV_POT_NUM(i) ((i) + 4)
#endif

#define GRV_COL_TX 16
#define GRV_COL_TY 20

#ifdef GRVEP_HWV2
extern uint8_t g_colAttr[GRV_COL_TY][GRV_COL_TX];   // a tile's colours: foreground | background << 4 (GC_UNSET: the theme's)
extern const uint32_t kGrvPalette[GC_COUNT];        // 0xRRGGBB, the standard colours
extern uint32_t g_grvPal[GC_COUNT];                 // the theme's (what the screen is painted with)
extern const uint8_t* g_colThemeBg;                 // the theme's background (128 x 160, 4 bits), nullptr: none
extern volatile uint8_t g_grvThemeGen;
extern uint8_t g_grvBrightPct;
extern uint32_t g_hwv2KnobRgb[8];                  // a mode's own colour for each knob's LED (0xRRGGBB, VOLUME K1-K4 R1-R3)...
extern uint8_t g_hwv2KnobRgbMask;                  // ...bit k: knob k shows it (set by the mode's LEDs each pass: NOISE)
extern float g_grvKnobLedMul;                      // the screen's brightness, % (no backlight control on HWV2: the colours are scaled)
static inline uint16_t grvRgb565(uint32_t rgb) {
    return (uint16_t)(((rgb >> 8) & 0xF800) | ((rgb >> 5) & 0x07E0) | ((rgb >> 3) & 0x001F));
}
// Every tile unset (drawScreen(), with clearBuffer()).
void colClear();
// The tiles a rectangle touches: their foreground, and their background unless bg is GC_UNSET (left as it is).
void colRect(int x, int y, int w, int h, uint8_t fg, uint8_t bg = GC_UNSET);
// The unset tiles of rows y0..y1 (pixels) get fg / bg (the theme, before a frame is sent).
void colFillUnset(int y0, int y1, uint8_t fg, uint8_t bg);
// The colours a tile is painted with (unset counts as white on black).
static inline void colTile(int tx, int ty, uint8_t* fg, uint8_t* bg) {
    const uint8_t a = g_colAttr[ty][tx];
    *fg = (a & 15) ? (a & 15) : GC_WHITE;
    *bg = (a >> 4) ? (a >> 4) : GC_BLACK;
}
// ---- the background canvas (2026-11-30, the owner: "un réel design graphique" for the game menu): a per-pixel background, 4 bits a
// pixel (16 colours, 10 KB of PSRAM taken at its first use), under the 1-bit drawing: a pixel u8g2 drew is its tile's foreground, a
// pixel it left off is the canvas's colour there (GC_UNSET: the tile's background). colClear() turns it off each frame; a screen that
// wants it calls colBgBegin() (cleared to GC_UNSET) and paints it. Its own primitives (u8g2 draws only the 1-bit layer).
extern uint8_t* g_colBg;            // 128 x 160, two pixels a byte (x even: the low nibble)
extern bool g_colBgOn;
bool colBgBegin();                  // false: no memory (the screen stays on the tiles' colours)
static inline void colBgPx(int x, int y, uint8_t c) {
    if ((unsigned)x >= 128 || (unsigned)y >= 160) return;
    uint8_t& b = g_colBg[y * 64 + (x >> 1)];
    b = (x & 1) ? (uint8_t)((b & 0x0F) | (c << 4)) : (uint8_t)((b & 0xF0) | (c & 15));
}
static inline uint8_t colBgGet(int x, int y) {   // (no canvas of the screen's own: the theme's background, if any)
    if ((unsigned)x >= 128 || (unsigned)y >= 160) return GC_UNSET;
    const uint8_t* src = g_colBgOn ? g_colBg : g_colThemeBg;
    if (!src) return GC_UNSET;
    const uint8_t b = src[y * 64 + (x >> 1)];
    return (x & 1) ? (b >> 4) : (b & 15);
}
void colBgRect(int x, int y, int w, int h, uint8_t c);
void colBgDisc(int cx, int cy, int r, uint8_t c);
void colBgRRect(int x, int y, int w, int h, int r, uint8_t c);           // a rounded rectangle
void colBgDither(int x, int y, int w, int h, uint8_t c, int level);      // c on 1 pixel in `level` (2, 4: a 50 % / 25 % checker)
void colBgVGrad(int x, int y, int w, int h, uint8_t top, uint8_t bot);   // top to bottom through a dithered middle
void colBgSprite(int x, int y, const char* const* rows, int n, const uint8_t* pal);   // rows of characters: '.' clear, 'a'.. = pal[0]..
// The colour a pixel is shown in (the board's panel, the simulator's window, the runner's "screen ppm").
static inline uint8_t colPixel(int x, int y, bool on) {
    uint8_t fg, bg;
    colTile(x >> 3, y >> 3, &fg, &bg);
    if (on) return fg;
    // a screen's own canvas wins; the theme's background only where the tile's background was left to the theme (a popup, a cell
    // given its own background, stays opaque over it)
    if (!g_colBgOn && (g_colAttr[y >> 3][x >> 3] >> 4)) return bg;
    const uint8_t c = colBgGet(x, y);
    return c ? c : bg;
}
#else
static inline void colClear() {}
static inline void colRect(int, int, int, int, uint8_t, uint8_t = GC_UNSET) {}
static inline void colFillUnset(int, int, uint8_t, uint8_t) {}
static inline bool colBgBegin() { return false; }
static inline void colBgPx(int, int, uint8_t) {}
static inline void colBgRect(int, int, int, int, uint8_t) {}
static inline void colBgDisc(int, int, int, uint8_t) {}
static inline void colBgRRect(int, int, int, int, int, uint8_t) {}
static inline void colBgDither(int, int, int, int, uint8_t, int) {}
static inline void colBgVGrad(int, int, int, int, uint8_t, uint8_t) {}
static inline void colBgSprite(int, int, const char* const*, int, const uint8_t*) {}
#endif

#pragma once
// HWV2's colour screen (the owner, 2026-11-29: "refonte couleur complète"). The modes still draw in 1 bit with u8g2 (every screen of the
// first board stays as it is); this layer gives each 4 x 1 strip of the 128 x 160 screen its two colours, a foreground (the pixels drawn)
// and a background (the rest), from a palette of 16. 32 x 160 strips: 5 KB of PSRAM (taken at the first frame), no colour frame buffer
// (a 128 x 160 RGB565 frame is 40 KB, and the PSRAM has ~55 KB left after boot: structure/RAM_BUDGET.md).
// Until 2026-12-08 the cells were the 8 x 8 tiles (320 bytes): a colRect() off the tiles' grid, or two elements in one tile, coloured
// whole tiles past its element (the owner: "les couleurs des textes ont tendances à baver, on dirait que la case de la couleur dépasse
// de celle de son texte"). A strip is exact in height (rows of text 6 or 7 px apart no longer take their neighbour's colour) and 4 px
// wide (a colour spills 3 px sideways at most).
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

#define GRV_COL_TX 16          // the 8 x 8 tiles (the display sends a tile at a time)
#define GRV_COL_TY 20
#define GRV_COL_SX 32          // the colour strips: 4 x 1 pixels, 32 a row, 160 rows
#define GRV_COL_SY 160

#ifdef GRVEP_HWV2
extern uint8_t* g_colAttr;                          // [GRV_COL_SY][GRV_COL_SX], a strip's colours: foreground | background << 4 (GC_UNSET:
                                                    // the theme's); nullptr until the first colClear() (no PSRAM at static init)
static inline uint8_t colAttr(int x, int y) { return g_colAttr ? g_colAttr[y * GRV_COL_SX + (x >> 2)] : 0; }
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
// A checksum of a tile's strips (the display sends a tile again when it changed).
uint32_t colTileSum(int tx, int ty);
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
// ---- the photo (2026-12-17, the owner: "le mode MEDIA permette de lire les .png / .jpg de la carte sd"): a true-colour 128 x 160 RGB565
// picture (40 KB of PSRAM, MEDIA's while it shows one) under the 1-bit drawing, in place of the canvas and the tiles' background: a pixel
// u8g2 left off shows the photo, unless its strip has a background of its own (a band, a popup: opaque over it). colClear() turns it off each frame, colPhotoShow() each frame it is wanted; g_colPhotoGen changes with
// the picture (the display then sends what changed).
extern const uint16_t* g_colPhoto;
extern bool g_colPhotoOn;
extern volatile uint32_t g_colPhotoGen;
static inline void colPhotoShow(const uint16_t* rgb565, uint32_t gen) { g_colPhoto = rgb565; g_colPhotoGen = gen; g_colPhotoOn = rgb565 != nullptr; }
// The colour a pixel is shown in (the board's panel, the simulator's window, the runner's "screen ppm").
static inline uint8_t colPixel(int x, int y, bool on) {
    const uint8_t a = colAttr(x, y);            // (unset counts as white on black)
    const uint8_t fg = (a & 15) ? (a & 15) : GC_WHITE, bg = (a >> 4) ? (a >> 4) : GC_BLACK;
    if (on) return fg;
    // a screen's own canvas wins; the theme's background only where the strip's background was left to the theme (a popup, a cell
    // given its own background, stays opaque over it)
    if (!g_colBgOn && (a >> 4)) return bg;
    const uint8_t c = colBgGet(x, y);
    return c ? c : bg;
}
static inline uint32_t colRgb565To888(uint16_t p) {
    const uint32_t r = (p >> 11) & 31, g = (p >> 5) & 63, b = p & 31;
    return ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
}
// The same as 0xRRGGBB, the photo included.
static inline uint32_t colPixelRgb(int x, int y, bool on) {
    if (!on && g_colPhotoOn && (unsigned)x < 128 && (unsigned)y < 160 && !(colAttr(x, y) >> 4)) return colRgb565To888(g_colPhoto[y * 128 + x]);
    return g_grvPal[colPixel(x, y, on)] & 0xFFFFFF;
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
static inline void colPhotoShow(const uint16_t*, uint32_t) {}
#endif

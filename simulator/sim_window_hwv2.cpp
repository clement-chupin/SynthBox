// sim_window_hwv2.cpp — the simulator's window built as HWV2 (phase 1b of structure/HWV2_PLAN.md), in place of sim_window.cpp: the
// 128 x 160 screen (the modes' 128 x 128 in white, the status strip in blue, as src/hwv2/display_hwv2.cpp paints them), the 4 x 4 keys
// and the function row with their LEDs, PLAY / B1-B3, the 8 pots with their LEDs, the two encoders, the VU meter and the joystick.
// Every input goes through the board's own mapping (src/hwv2/hwv2_map.cpp, hwv2In*()), as the board's scan task feeds it.
//
// Mouse: a key / button pressed while held; a pot dragged up / down (or the wheel over it); an encoder turned by the wheel or a drag
// (12 px a detent), pushed by a click without drag; the joystick dragged (it springs back), its push = the "CLICK" button.
// PC keys (by position, so AZERTY works too): the 4 x 4 = 1 2 3 4 / Q W E R / A S D F / Z X C V (top row first), the function row
// F1-F4, PLAY B1 B2 B3 = 7 8 9 0, the joystick = the arrows, its push = Enter, encoder A = [ ], encoder B = ; ' (the keys right of L).
#include "sim_state.h"
#include "../include/HWConfig.h"
#include "../include/board_hwv2.h"
#include "../include/grv_color.h"
#include "hal/U8g2lib.h"
#include "hal/FastLED.h"
#include "../include/Leds.h"

#include <SDL2/SDL.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>

extern volatile bool g_oledDirty;
extern U8G2_SH1107_128X128_F_HW_I2C oled;
extern CRGB g_simLeds[NUM_LEDS];

namespace {
constexpr int kWinW = 800, kWinH = 540;
constexpr int kScale = 3;
constexpr int kScrX = 20, kScrY = 30, kScrW = 128 * kScale, kScrH = 160 * kScale;
constexpr int kPanelX = 430;

SDL_Window*   win = nullptr;
SDL_Renderer* rend = nullptr;
SDL_Texture*  scrTex = nullptr;

// The chain's LEDs (include/HWConfig.h, src/hwv2/leds_hwv2.cpp)
const int kKeyLed[5][4] = {{12, 13, 14, 15}, {22, 21, 20, 19}, {23, 24, 25, 26}, {30, 29, 28, 27}, {31, 32, 33, 34}};   // fn row, 4 x 4
const int kKnobLed[HWV2_KNOBS] = {4, 3, 2, 1, 0, 18, 16, 17};       // VOLUME, K1..K4, R1..R3
const char* kKnobName[HWV2_KNOBS] = {"VOL", "K1", "K2", "K3", "K4", "R1", "R2", "R3"};
const char* kBtnName[4] = {"PLAY", "B1", "B2", "B3"};

// A colour as the board's strip shows it: the chain is GRB, driven BGR (setup_leds()), so code (r, g, b) is seen as (g, b, r).
SDL_Color ledSeen(int i) {
    if (i < 0 || i >= NUM_LEDS) return {0, 0, 0, 255};
    const CRGB c = g_simLeds[i];
    return {c.g, c.b, c.r, 255};
}

// ---- the layout ----
struct Box { int x, y, w, h; bool in(int px, int py) const { return px >= x && px < x + w && py >= y && py < y + h; } };
Box knobBox(int k) {                            // K1..K4 across the top, then VOLUME and R1..R3
    if (k >= 1 && k <= 4) return {kPanelX + (k - 1) * 66, 20, 56, 56};
    if (k == 0) return {kPanelX, 96, 56, 56};
    return {kPanelX + 66 + (k - 5) * 66, 96, 56, 56};
}
Box encBox(int e) { return {kPanelX + 280, 20 + e * 76, 56, 56}; }
Box fnBox(int f) { return {kPanelX + f * 62, 172, 54, 22}; }
Box padBox(int r, int c) { return {kPanelX + c * 62, 204 + r * 62, 54, 54}; }
Box btnBox(int b) { return {kPanelX + b * 62, 460, 54, 30}; }
const Box kJoy = {kPanelX + 262, 300, 96, 96};
const Box kClick = {kPanelX + 272, 404, 76, 24};
const Box kVu = {kPanelX + 262, 204, 12, 84};

// ---- the label font (the u8g2 4x6 font, on its own buffer: see sim_window.cpp's ensureLabelFont() for why) ----
u8g2_t  lblU8g2;
uint8_t lblBuf[2048];
bool    lblReady = false;
uint8_t nullCb(u8x8_t*, uint8_t, uint8_t, void*) { return 1; }
void drawLabel(int x, int y, const char* text, SDL_Color col, int scale = 1) {
    if (!text || !text[0] || (text[0] == '-' && !text[1])) return;
    if (!lblReady) {
        u8g2_SetupDisplay(&lblU8g2, u8x8_d_sh1107_128x128, u8x8_cad_ssd13xx_fast_i2c, nullCb, nullCb);
        u8g2_SetupBuffer(&lblU8g2, lblBuf, 16, u8g2_ll_hvline_vertical_top_lsb, U8G2_R0);
        u8g2_SetFont(&lblU8g2, u8g2_font_4x6_tf);
        u8g2_SetFontPosTop(&lblU8g2);
        lblReady = true;
    }
    u8g2_ClearBuffer(&lblU8g2);
    u8g2_DrawStr(&lblU8g2, 0, 0, text);
    int w = (int)u8g2_GetStrWidth(&lblU8g2, text);
    if (w > 127) w = 127;
    const uint8_t* b = u8g2_GetBufferPtr(&lblU8g2);
    SDL_SetRenderDrawColor(rend, col.r, col.g, col.b, 255);
    for (int c = 0; c < w; c++)
        for (int bit = 0; bit < 7; bit++)
            if ((b[c] >> bit) & 1) { SDL_Rect px = {x + c * scale, y + bit * scale, scale, scale}; SDL_RenderFillRect(rend, &px); }
}
int labelW(const char* t) { return t && lblReady ? (int)u8g2_GetStrWidth(&lblU8g2, t) : 0; }

void fill(const Box& b, SDL_Color c) { SDL_Rect r = {b.x, b.y, b.w, b.h}; SDL_SetRenderDrawColor(rend, c.r, c.g, c.b, 255); SDL_RenderFillRect(rend, &r); }
void frame(const Box& b, SDL_Color c) { SDL_Rect r = {b.x, b.y, b.w, b.h}; SDL_SetRenderDrawColor(rend, c.r, c.g, c.b, 255); SDL_RenderDrawRect(rend, &r); }
void disc(int cx, int cy, int rad, SDL_Color c) {
    SDL_SetRenderDrawColor(rend, c.r, c.g, c.b, 255);
    for (int dy = -rad; dy <= rad; dy++) { const int dx = (int)sqrtf((float)(rad * rad - dy * dy)); SDL_RenderDrawLine(rend, cx - dx, cy + dy, cx + dx, cy + dy); }
}
SDL_Color dim(SDL_Color c, float f) { return {(uint8_t)(c.r * f), (uint8_t)(c.g * f), (uint8_t)(c.b * f), 255}; }
SDL_Color lift(SDL_Color c) {                   // an LED's colour drawn on a key: never quite black, so the key stays visible
    return {(uint8_t)(28 + c.r * 0.89f), (uint8_t)(28 + c.g * 0.89f), (uint8_t)(32 + c.b * 0.87f), 255};
}
// The strip's brightness (BRIGHTNESS 50 of 255) makes the LEDs dim on screen: shown scaled up.
SDL_Color ledShown(int i) {
    SDL_Color c = ledSeen(i);
    auto up = [](uint8_t v) { const int x = v * 3; return (uint8_t)(x > 255 ? 255 : x); };
    return {up(c.r), up(c.g), up(c.b), 255};
}

// ---- the screen ----
void updateScreen() {
    if (!g_oledDirty) return;
    g_oledDirty = false;
    const uint8_t* buf = oled.getBufferPtr();
    if (!buf) return;
    static uint32_t px[128 * 160];
    for (int ty = 0; ty < 20; ty++)
        for (int x = 0; x < 128; x++) {
            const uint8_t byte = buf[ty * 128 + x];
            for (int bit = 0; bit < 8; bit++)   // the pixel's colour (include/grv_color.h: the tile's, the canvas's)
                px[(ty * 8 + bit) * 128 + x] = 0xFF000000 | g_grvPal[colPixel(x, ty * 8 + bit, (byte >> bit) & 1)];
        }
    SDL_UpdateTexture(scrTex, nullptr, px, 128 * sizeof(uint32_t));
}

// ---- input state ----
float knob[HWV2_KNOBS];
int   dragKnob = -1, dragEnc = -1, dragY = 0, encAcc = 0;
bool  encDragged = false, dragJoy = false;
int   mousePad = -1, mouseFn = -1, mouseBtn = -1;
bool  mouseClick = false;
bool  kbJoy[4];                                 // left right up down

void knobSet(int k, float v) { knob[k] = v < 0 ? 0 : v > 1 ? 1 : v; hwv2InKnob(k, knob[k]); }

void joyFromKeys() {
    if (dragJoy) return;
    g_simJoyX = (kbJoy[1] ? 1.0f : 0.0f) - (kbJoy[0] ? 1.0f : 0.0f);
    g_simJoyY = (kbJoy[2] ? 1.0f : 0.0f) - (kbJoy[3] ? 1.0f : 0.0f);
}

void mouseToLogical(int wx, int wy, int* lx, int* ly) {
    int ww, wh;
    SDL_GetWindowSize(win, &ww, &wh);
    const float s = fminf((float)ww / kWinW, (float)wh / kWinH);
    *lx = (int)((wx - (ww - kWinW * s) / 2) / s);
    *ly = (int)((wy - (wh - kWinH * s) / 2) / s);
}

void joyFromMouse(int x, int y) {
    float jx = (x - (kJoy.x + kJoy.w / 2)) / (kJoy.w / 2.0f), jy = -(y - (kJoy.y + kJoy.h / 2)) / (kJoy.h / 2.0f);
    g_simJoyX = jx < -1 ? -1 : jx > 1 ? 1 : jx;
    g_simJoyY = jy < -1 ? -1 : jy > 1 ? 1 : jy;
}

bool keyInput(SDL_Scancode sc, bool down) {
    static const SDL_Scancode pads[4][4] = {
        {SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4},
        {SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E, SDL_SCANCODE_R},
        {SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_F},
        {SDL_SCANCODE_Z, SDL_SCANCODE_X, SDL_SCANCODE_C, SDL_SCANCODE_V}};
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (sc == pads[r][c]) { hwv2InPad(r, c, down); return true; }
    static const SDL_Scancode fns[4] = {SDL_SCANCODE_F1, SDL_SCANCODE_F2, SDL_SCANCODE_F3, SDL_SCANCODE_F4};
    for (int f = 0; f < 4; f++) if (sc == fns[f]) { hwv2InFn(f, down); return true; }
    static const SDL_Scancode btns[4] = {SDL_SCANCODE_7, SDL_SCANCODE_8, SDL_SCANCODE_9, SDL_SCANCODE_0};
    for (int b = 0; b < 4; b++) if (sc == btns[b]) { hwv2InButton(b, down); return true; }
    switch (sc) {
    case SDL_SCANCODE_LEFT:  kbJoy[0] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_RIGHT: kbJoy[1] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_UP:    kbJoy[2] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_DOWN:  kbJoy[3] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_RETURN: g_simJoySW = down; return true;
    case SDL_SCANCODE_LEFTBRACKET:  if (down) hwv2InEncDetents(0, -1); return true;
    case SDL_SCANCODE_RIGHTBRACKET: if (down) hwv2InEncDetents(0, +1); return true;
    case SDL_SCANCODE_SEMICOLON:    if (down) hwv2InEncDetents(1, -1); return true;
    case SDL_SCANCODE_APOSTROPHE:   if (down) hwv2InEncDetents(1, +1); return true;
    default: return false;
    }
}

void mouseDown(int x, int y) {
    for (int k = 0; k < HWV2_KNOBS; k++) if (knobBox(k).in(x, y)) { dragKnob = k; dragY = y; return; }
    for (int e = 0; e < 2; e++) if (encBox(e).in(x, y)) { dragEnc = e; dragY = y; encAcc = 0; encDragged = false; return; }
    for (int f = 0; f < 4; f++) if (fnBox(f).in(x, y)) { mouseFn = f; hwv2InFn(f, true); return; }
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (padBox(r, c).in(x, y)) { mousePad = r * 4 + c; hwv2InPad(r, c, true); return; }
    for (int b = 0; b < 4; b++) if (btnBox(b).in(x, y)) { mouseBtn = b; hwv2InButton(b, true); return; }
    if (kJoy.in(x, y)) { dragJoy = true; joyFromMouse(x, y); return; }
    if (kClick.in(x, y)) { mouseClick = true; g_simJoySW = true; }
}

void mouseMove(int x, int y) {
    if (dragKnob >= 0) { knobSet(dragKnob, knob[dragKnob] - (y - dragY) / 150.0f); dragY = y; }
    if (dragEnc >= 0) {
        encAcc += dragY - y; dragY = y;
        while (encAcc >= 12) { hwv2InEncDetents(dragEnc, +1); encAcc -= 12; encDragged = true; }
        while (encAcc <= -12) { hwv2InEncDetents(dragEnc, -1); encAcc += 12; encDragged = true; }
    }
    if (dragJoy) joyFromMouse(x, y);
}

void mouseUp() {
    if (dragEnc >= 0 && !encDragged) {          // a click without a turn: the encoder's push, held long enough for the 10 ms loop to see it
        hwv2InEncPush(dragEnc, true);
        SDL_Delay(60);
        hwv2InEncPush(dragEnc, false);
    }
    dragKnob = dragEnc = -1;
    if (mouseFn >= 0) { hwv2InFn(mouseFn, false); mouseFn = -1; }
    if (mousePad >= 0) { hwv2InPad(mousePad / 4, mousePad % 4, false); mousePad = -1; }
    if (mouseBtn >= 0) { hwv2InButton(mouseBtn, false); mouseBtn = -1; }
    if (dragJoy) { dragJoy = false; g_simJoyX = g_simJoyY = 0; joyFromKeys(); }
    if (mouseClick) { mouseClick = false; g_simJoySW = false; }
}

void wheel(int x, int y, int dy) {
    for (int k = 0; k < HWV2_KNOBS; k++) if (knobBox(k).in(x, y)) { knobSet(k, knob[k] + dy * 0.02f); return; }
    for (int e = 0; e < 2; e++) if (encBox(e).in(x, y)) { hwv2InEncDetents(e, dy); return; }
}

// ---- drawing ----
const SDL_Color kText = {200, 200, 210, 255}, kKey = {44, 44, 52, 255}, kEdge = {90, 90, 104, 255};

void drawKnob(int k) {
    const Box b = knobBox(k);
    const int cx = b.x + b.w / 2, cy = b.y + b.h / 2 - 4;
    disc(cx, cy, 20, {60, 60, 70, 255});
    disc(cx, cy, 16, {32, 32, 38, 255});
    const float a = (float)M_PI * (0.75f + 1.5f * knob[k]);   // 7 o'clock .. 5 o'clock
    SDL_SetRenderDrawColor(rend, 230, 230, 230, 255);
    SDL_RenderDrawLine(rend, cx, cy, cx + (int)(15 * cosf(a)), cy + (int)(15 * sinf(a)));
    disc(b.x + b.w - 5, b.y + 5, 4, ledShown(kKnobLed[k]));   // its LED
    drawLabel(b.x, b.y + b.h - 6, kKnobName[k], kText);
    const char* role = k == 0 ? "P1" : k <= 4 ? (k == 1 ? g_ctrlP4 : k == 2 ? g_ctrlP5 : k == 3 ? g_ctrlP6 : g_ctrlP7) : "";
    if (role) drawLabel(b.x + 16, b.y + b.h - 6, role, {150, 190, 230, 255});
}

void drawEnc(int e) {
    const Box b = encBox(e);
    const int cx = b.x + b.w / 2, cy = b.y + b.h / 2 - 4;
    disc(cx, cy, 20, {70, 70, 80, 255});
    for (int i = 0; i < 12; i++) {              // its detents
        const float a = i * (float)M_PI / 6;
        SDL_SetRenderDrawColor(rend, 120, 120, 130, 255);
        SDL_RenderDrawPoint(rend, cx + (int)(18 * cosf(a)), cy + (int)(18 * sinf(a)));
    }
    disc(cx, cy, 8, {40, 40, 46, 255});
    drawLabel(b.x, b.y + b.h - 6, e ? "ENC B" : "ENC A", kText);
    drawLabel(b.x + 24, b.y + b.h - 6, e ? "P3" : g_ctrlP2, {150, 190, 230, 255});
}

void drawPadKey(const Box& b, int led, bool held, const char* label) {
    const SDL_Color c = lift(ledShown(led));
    fill(b, held ? dim(c, 0.6f) : c);
    frame(b, held ? SDL_Color{255, 255, 255, 255} : kEdge);
    if (label) drawLabel(b.x + 3, b.y + 3, label, {0, 0, 0, 255});
}

void render(bool present = true) {
    updateScreen();
    SDL_SetRenderDrawColor(rend, 18, 18, 22, 255);
    SDL_RenderClear(rend);
    // the screen
    fill({kScrX - 4, kScrY - 4, kScrW + 8, kScrH + 8}, {8, 8, 8, 255});
    SDL_Rect dst = {kScrX, kScrY, kScrW, kScrH};
    SDL_RenderCopy(rend, scrTex, nullptr, &dst);
    drawLabel(kScrX, kScrY + kScrH + 10, "GRV-MINI (HWV2)  128 x 160", kText);
    // controls
    for (int k = 0; k < HWV2_KNOBS; k++) drawKnob(k);
    for (int e = 0; e < 2; e++) drawEnc(e);
    static const char* fnLbl[4] = {"F1 A", "F2 B", "F3", "F4"};
    for (int f = 0; f < 4; f++) drawPadKey(fnBox(f), kKeyLed[0][f], hwv2FnHeld(f), fnLbl[f]);
    char lbl[8];
    const int pg = hwv2Page();
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            int vr, vc;
            hwv2PadToGrid(pg, hwv2Layout(), r, c, &vr, &vc);
            snprintf(lbl, sizeof lbl, "%d.%d", vr, vc);   // the virtual grid's (row, column) it plays now
            drawPadKey(padBox(r, c), kKeyLed[1 + r][c], hwv2PadHeld(r, c), lbl);
        }
    const char* role[4] = {g_ctrlB1, g_ctrlB2, g_ctrlB3, g_ctrlB4};
    for (int b = 0; b < 4; b++) {
        const Box bb = btnBox(b);
        fill(bb, mouseBtn == b ? SDL_Color{90, 90, 100, 255} : kKey);
        frame(bb, kEdge);
        drawLabel(bb.x + 3, bb.y + 3, kBtnName[b], kText);
        drawLabel(bb.x + 3, bb.y + 17, role[b], {150, 190, 230, 255});
    }
    // the VU meter (LED 5 at the top .. 10 at the bottom) and the indicator (11)
    for (int i = 0; i < 6; i++) disc(kVu.x + 6, kVu.y + 6 + i * 14, 5, lift(ledShown(5 + i)));
    disc(kVu.x + 6, kVu.y + 6 + 6 * 14, 3, lift(ledShown(11)));
    drawLabel(kVu.x + 16, kVu.y, "VU", kText);
    // the joystick
    fill(kJoy, {30, 30, 36, 255});
    frame(kJoy, kEdge);
    disc(kJoy.x + kJoy.w / 2 + (int)(g_simJoyX * (kJoy.w / 2 - 10)), kJoy.y + kJoy.h / 2 - (int)(g_simJoyY * (kJoy.h / 2 - 10)), 10,
         g_simJoySW ? SDL_Color{230, 230, 120, 255} : SDL_Color{150, 150, 160, 255});
    fill(kClick, g_simJoySW ? SDL_Color{90, 90, 100, 255} : kKey);
    frame(kClick, kEdge);
    drawLabel(kClick.x + 6, kClick.y + 8, "CLICK", kText);
    if (present) SDL_RenderPresent(rend);
}
}  // namespace

bool simWindowInit() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) { fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return false; }
    win = SDL_CreateWindow("GrvEP-mini Simulator (HWV2)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, kWinW, kWinH,
                           SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!win) { fprintf(stderr, "CreateWindow: %s\n", SDL_GetError()); return false; }
    SDL_StopTextInput();
    rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!rend) rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!rend) return false;
    SDL_RenderSetLogicalSize(rend, kWinW, kWinH);
    scrTex = SDL_CreateTexture(rend, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 128, 160);
    if (!scrTex) return false;
    for (int k = 0; k < HWV2_KNOBS; k++) knob[k] = hwv2KnobPos(k);
    return true;
}

void simWindowDestroy() {
    if (scrTex) SDL_DestroyTexture(scrTex);
    if (rend) SDL_DestroyRenderer(rend);
    if (win) SDL_DestroyWindow(win);
    scrTex = nullptr; rend = nullptr; win = nullptr;
    SDL_Quit();
}

bool simWindowPollEvents() {
    SDL_Event e;
    int x, y;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_QUIT: return false;
        case SDL_KEYDOWN: if (!e.key.repeat) keyInput(e.key.keysym.scancode, true); break;
        case SDL_KEYUP: keyInput(e.key.keysym.scancode, false); break;
        case SDL_MOUSEBUTTONDOWN: mouseToLogical(e.button.x, e.button.y, &x, &y); mouseDown(x, y); break;
        case SDL_MOUSEMOTION: mouseToLogical(e.motion.x, e.motion.y, &x, &y); mouseMove(x, y); break;
        case SDL_MOUSEBUTTONUP: mouseUp(); break;
        case SDL_MOUSEWHEEL: SDL_GetMouseState(&x, &y); mouseToLogical(x, y, &x, &y); wheel(x, y, e.wheel.y); break;
        case SDL_WINDOWEVENT:
            if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) { mouseUp(); hwv2InReleaseAll(); memset(kbJoy, 0, sizeof kbJoy); joyFromKeys(); }
            break;
        default: break;
        }
    }
    return true;
}

void simWindowRender() { render(); }

// A picture of the window (the runner has none; GRVEP_SIM_SHOT=file.bmp saves one after N ms, GRVEP_SIM_SHOT_MS, default 3000, then quits):
// how the layout was checked without a person at the screen.
bool simWindowShot(const char* path) {
    int w, h;
    SDL_GetRendererOutputSize(rend, &w, &h);
    SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!s) return false;
    render(false);
    const bool ok = SDL_RenderReadPixels(rend, nullptr, SDL_PIXELFORMAT_ARGB8888, s->pixels, s->pitch) == 0 && SDL_SaveBMP(s, path) == 0;
    SDL_FreeSurface(s);
    SDL_RenderPresent(rend);
    return ok;
}

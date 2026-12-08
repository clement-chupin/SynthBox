// sim_window_hwv2.cpp — the simulator's window built as HWV2 (the GRV-mini), drawn as the presentation videos draw it (2026-12-08, the
// owner: "les vidéos générés par tools/anim/grvanim.py : un simulateur sous la même forme"): the skin of tools/anim/habillage/, rendered
// once by `python3 tools/anim/grvanim.py simpack` into simulator/skin/ (PNGs + layout.txt, embedded as skin_pack.h: nothing to ship
// next to the binary on Linux, Windows, the web or Android). The board with what never changes (base.png), then each frame: the screen,
// the keys lit by their LED (a glow, the "lumiere" tinted), held (the "appuyee" overlay), the LEDs, the knobs' pointers, the encoders'
// marks (a detent = 1/16 of a turn), PLAY / B1-B3 held, the joystick's cap. The first window (plain rectangles): sim_window_hwv2_plain.cpp.old.
//
// Every input goes through the board's own mapping (src/hwv2/hwv2_map.cpp, hwv2In*()), as the board's scan task feeds it.
// Mouse / touch (several fingers at once on a phone): a key / button pressed while held; a knob dragged up / down (or the wheel); an
// encoder turned by a drag (12 px a detent) or the wheel, pushed by a tap without drag; the joystick dragged (it springs back), a tap on
// its cap = its push.
// PC keys (by position, so AZERTY works too): the 4 x 4 = 1 2 3 4 / Q W E R / A S D F / Z X C V (top row first), the function row
// F1-F4, PLAY B1 B2 B3 = 7 8 9 0, the joystick = the arrows, its push = Enter, encoder A = [ ], encoder B = ; ' (the keys right of L).
#include "sim_state.h"
#include "../include/HWConfig.h"
#include "../include/board_hwv2.h"
#include "../include/grv_color.h"
#include "hal/U8g2lib.h"
#include "hal/FastLED.h"
#include "../include/Leds.h"
#include "hal/stb_image.h"        // (its implementation: simulator/hal/jpegdec.h, in main.cpp)
#ifdef GRV_SKIN_TELEPHONE   // the phone's portrait skin (the APK; tools/anim/habillage_telephone/, simpack into simulator/skin_tel/)
#include "skin_tel/skin_pack.h"
#else
#include "skin/skin_pack.h"
#endif

#include <SDL2/SDL.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <sstream>

extern volatile bool g_oledDirty;
extern U8G2_SH1107_128X128_F_HW_I2C oled;
extern CRGB g_simLeds[NUM_LEDS];

namespace {
SDL_Window*   win = nullptr;
SDL_Renderer* rend = nullptr;
SDL_Texture*  scrTex = nullptr;
int kW = 1120, kH = 1132;                       // base.png's size: the logical size of the window

struct Box { int x = 0, y = 0, w = 0, h = 0; bool in(int px, int py) const { return px >= x && px < x + w && py >= y && py < y + h; } };
struct Key { Box b; int led = 0; SDL_Texture *light = nullptr, *held = nullptr, *glow = nullptr, *text = nullptr; int gm = 0; };
struct Led { Box b; int led = 0; SDL_Texture *img = nullptr, *glow = nullptr; int gm = 0; };
struct Knob { Box b; SDL_Texture* needle = nullptr; };
struct Enc { Box b; SDL_Texture *mark = nullptr, *push = nullptr; };
struct Btn { Box b; SDL_Texture* held = nullptr; };
SDL_Texture* baseTex = nullptr;
Box   scr, joyB;
int   joyCap = 32;
SDL_Texture *joyTex = nullptr, *joyClickTex = nullptr;
Key   pads[16], fns[4];
std::vector<Led> leds;
Knob  knobs[HWV2_KNOBS];
Enc   encs[2];
Btn   btns[4];
std::map<std::string, SDL_Texture*> tex;

const SkinFile* skinFile(const std::string& n) {
    for (int i = 0; i < kSkinFileCount; i++) if (n == kSkinFiles[i].name) return &kSkinFiles[i];
    return nullptr;
}
SDL_Texture* texOf(const std::string& n) {      // a PNG of the pack, decoded once
    if (n.empty() || n == "-") return nullptr;
    auto it = tex.find(n);
    if (it != tex.end()) return it->second;
    SDL_Texture* t = nullptr;
    if (const SkinFile* f = skinFile(n)) {
        int w, h, ch;
        unsigned char* px = stbi_load_from_memory(f->data, (int)f->size, &w, &h, &ch, 4);
        if (px) {
            t = SDL_CreateTexture(rend, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, w, h);
            if (t) { SDL_UpdateTexture(t, nullptr, px, w * 4); SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND); SDL_SetTextureScaleMode(t, SDL_ScaleModeLinear); }
            stbi_image_free(px);
        }
    }
    if (!t) fprintf(stderr, "skin: %s missing\n", n.c_str());
    tex[n] = t;
    return t;
}
int glowMargin(const std::string& n) { const size_t p = n.find("_m"); return p == std::string::npos ? 0 : atoi(n.c_str() + p + 2); }

bool loadLayout() {
    const SkinFile* f = skinFile("layout.txt");
    if (!f) return false;
    std::istringstream in(std::string((const char*)f->data, f->size));
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream l(line);
        std::string k; l >> k;
        Box b;
        if (k == "base") { std::string n; l >> n >> kW >> kH; baseTex = texOf(n); }
        else if (k == "screen") l >> scr.x >> scr.y >> scr.w >> scr.h;
        else if (k == "pad" || k == "fn") {
            int i; std::string li, he, gl, tx; Key key;
            l >> i >> key.b.x >> key.b.y >> key.b.w >> key.b.h >> key.led >> li >> he >> gl >> tx;
            key.light = texOf(li); key.held = texOf(he); key.glow = texOf(gl); key.gm = glowMargin(gl); key.text = texOf(tx);
            if (k == "pad" && i >= 0 && i < 16) pads[i] = key; else if (k == "fn" && i >= 0 && i < 4) fns[i] = key;
        } else if (k == "led") {
            std::string name, im, gl; Led d;
            l >> name >> d.b.x >> d.b.y >> d.b.w >> d.b.h >> d.led >> im >> gl;
            d.img = texOf(im); d.glow = texOf(gl); d.gm = glowMargin(gl);
            leds.push_back(d);
        } else if (k == "knob") {
            int i; std::string n; Knob kn; l >> i >> kn.b.x >> kn.b.y >> kn.b.w >> kn.b.h >> n;
            kn.needle = texOf(n);
            if (i >= 0 && i < HWV2_KNOBS) knobs[i] = kn;
        } else if (k == "enc") {
            int i; std::string m, p; Enc e; l >> i >> e.b.x >> e.b.y >> e.b.w >> e.b.h >> m >> p;
            e.mark = texOf(m); e.push = texOf(p);
            if (i >= 0 && i < 2) encs[i] = e;
        } else if (k == "btn") {
            int i; std::string h; Btn bt; l >> i >> bt.b.x >> bt.b.y >> bt.b.w >> bt.b.h >> h;
            bt.held = texOf(h);
            if (i >= 0 && i < 4) btns[i] = bt;
        } else if (k == "joy") {
            std::string a, c; l >> joyB.x >> joyB.y >> joyB.w >> joyB.h >> joyCap >> a >> c;
            joyTex = texOf(a); joyClickTex = texOf(c);
        }
    }
    return baseTex != nullptr;
}

// A colour as the board's strip shows it (the chain is GRB, driven BGR: code (r, g, b) is seen as (g, b, r)), dimmed by its
// brightness (BRIGHTNESS 50 of 255): shown x3, as grvanim.py's seen()
SDL_Color ledShown(int i) {
    if (i < 0 || i >= NUM_LEDS) return {0, 0, 0, 255};
    const CRGB c = g_simLeds[i];
    auto up = [](uint8_t v) { const int x = v * 3; return (uint8_t)(x > 255 ? 255 : x); };
    return {up(c.g), up(c.b), up(c.r), 255};
}

void put(SDL_Texture* t, const Box& b, double angle = 0.0) {
    if (!t) return;
    SDL_Rect d = {b.x, b.y, b.w, b.h};
    if (angle != 0.0) SDL_RenderCopyEx(rend, t, nullptr, &d, angle, nullptr, SDL_FLIP_NONE);
    else SDL_RenderCopy(rend, t, nullptr, &d);
}
void putTinted(SDL_Texture* t, const Box& b, SDL_Color c, float alpha) {
    if (!t) return;
    SDL_SetTextureColorMod(t, c.r, c.g, c.b);
    SDL_SetTextureAlphaMod(t, (uint8_t)(alpha < 0 ? 0 : alpha > 1 ? 255 : alpha * 255.0f));
    put(t, b);
    SDL_SetTextureColorMod(t, 255, 255, 255);
    SDL_SetTextureAlphaMod(t, 255);
}
void glow(SDL_Texture* g, int m, const Box& b, SDL_Color c, int alpha) {   // the soft light around a lit key / LED
    if (!g) return;
    int w, h; SDL_QueryTexture(g, nullptr, nullptr, &w, &h);
    const Box gb = {b.x + b.w / 2 - w / 2, b.y + b.h / 2 - h / 2, w, h};
    (void)m;
    putTinted(g, gb, c, alpha / 255.0f);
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
int   encTurn[2] = {0, 0};                      // the detents turned (the marks drawn from them)
bool  kbJoy[4];                                 // left right up down
// a pointer (the mouse, or a finger): what it holds
struct Ptr { long id = -2; int kind = 0, idx = -1, lastY = 0, acc = 0, x0 = 0, y0 = 0; bool moved = false; };   // kind 1 knob 2 enc 3 fn 4 pad 5 btn 6 joy
Ptr ptrs[10];

void knobSet(int k, float v) { knob[k] = v < 0 ? 0 : v > 1 ? 1 : v; hwv2InKnob(k, knob[k]); }
void encDetents(int e, int d) { hwv2InEncDetents(e, d); encTurn[e] += d; }

void joyFromKeys() {
    g_simJoyX = (kbJoy[1] ? 1.0f : 0.0f) - (kbJoy[0] ? 1.0f : 0.0f);
    g_simJoyY = (kbJoy[2] ? 1.0f : 0.0f) - (kbJoy[3] ? 1.0f : 0.0f);
}
void joyFromPoint(int x, int y) {
    const float r = joyB.w / 2.0f - joyCap;
    float jx = (x - (joyB.x + joyB.w / 2)) / r, jy = -(y - (joyB.y + joyB.h / 2)) / r;
    g_simJoyX = jx < -1 ? -1 : jx > 1 ? 1 : jx;
    g_simJoyY = jy < -1 ? -1 : jy > 1 ? 1 : jy;
}
bool inCircle(const Box& b, int x, int y) { const float dx = x - (b.x + b.w / 2.0f), dy = y - (b.y + b.h / 2.0f); return dx * dx + dy * dy <= (b.w / 2.0f) * (b.w / 2.0f); }

bool keyInput(SDL_Scancode sc, bool down) {
    static const SDL_Scancode padsK[4][4] = {
        {SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4},
        {SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E, SDL_SCANCODE_R},
        {SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_F},
        {SDL_SCANCODE_Z, SDL_SCANCODE_X, SDL_SCANCODE_C, SDL_SCANCODE_V}};
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (sc == padsK[r][c]) { hwv2InPad(r, c, down); return true; }
    static const SDL_Scancode fnK[4] = {SDL_SCANCODE_F1, SDL_SCANCODE_F2, SDL_SCANCODE_F3, SDL_SCANCODE_F4};
    for (int f = 0; f < 4; f++) if (sc == fnK[f]) { hwv2InFn(f, down); return true; }
    static const SDL_Scancode btK[4] = {SDL_SCANCODE_7, SDL_SCANCODE_8, SDL_SCANCODE_9, SDL_SCANCODE_0};
    for (int b = 0; b < 4; b++) if (sc == btK[b]) { hwv2InButton(b, down); return true; }
    switch (sc) {
    case SDL_SCANCODE_LEFT:  kbJoy[0] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_RIGHT: kbJoy[1] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_UP:    kbJoy[2] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_DOWN:  kbJoy[3] = down; joyFromKeys(); return true;
    case SDL_SCANCODE_RETURN: g_simJoySW = down; return true;
    case SDL_SCANCODE_LEFTBRACKET:  if (down) encDetents(0, -1); return true;
    case SDL_SCANCODE_RIGHTBRACKET: if (down) encDetents(0, +1); return true;
    case SDL_SCANCODE_SEMICOLON:    if (down) encDetents(1, -1); return true;
    case SDL_SCANCODE_APOSTROPHE:   if (down) encDetents(1, +1); return true;
    default: return false;
    }
}

Ptr* ptrOf(long id, bool make) {
    for (auto& p : ptrs) if (p.id == id) return &p;
    if (make) for (auto& p : ptrs) if (p.id == -2) { p = Ptr(); p.id = id; return &p; }
    return nullptr;
}
void ptrDown(long id, int x, int y) {
    Ptr* p = ptrOf(id, true);
    if (!p) return;
    p->lastY = y; p->acc = 0; p->moved = false; p->x0 = x; p->y0 = y;
    for (int k = 0; k < HWV2_KNOBS; k++) if (inCircle(knobs[k].b, x, y)) { p->kind = 1; p->idx = k; return; }
    for (int e = 0; e < 2; e++) if (inCircle(encs[e].b, x, y)) { p->kind = 2; p->idx = e; return; }
    for (int f = 0; f < 4; f++) if (fns[f].b.in(x, y)) { p->kind = 3; p->idx = f; hwv2InFn(f, true); return; }
    for (int i = 0; i < 16; i++) if (pads[i].b.in(x, y)) { p->kind = 4; p->idx = i; hwv2InPad(i / 4, i % 4, true); return; }
    for (int b = 0; b < 4; b++) if (btns[b].b.in(x, y)) { p->kind = 5; p->idx = b; hwv2InButton(b, true); return; }
    if (inCircle(joyB, x, y)) {                  // the cap tapped: its push; else dragged
        const float cx = joyB.x + joyB.w / 2.0f + g_simJoyX * (joyB.w / 2.0f - joyCap), cy = joyB.y + joyB.h / 2.0f - g_simJoyY * (joyB.h / 2.0f - joyCap);
        p->kind = 6; p->idx = (x - cx) * (x - cx) + (y - cy) * (y - cy) <= joyCap * joyCap ? 1 : 0;
        if (!p->idx) joyFromPoint(x, y);
        return;
    }
    p->id = -2;
}
void ptrMove(long id, int x, int y) {
    Ptr* p = ptrOf(id, false);
    if (!p) return;
    const int dy = y - p->lastY;
    if (p->kind == 1) { knobSet(p->idx, knob[p->idx] - dy / 300.0f); p->lastY = y; }
    else if (p->kind == 2) {
        p->acc += -dy; p->lastY = y;
        while (p->acc >= 24) { encDetents(p->idx, +1); p->acc -= 24; p->moved = true; }
        while (p->acc <= -24) { encDetents(p->idx, -1); p->acc += 24; p->moved = true; }
    } else if (p->kind == 6) {
        if (p->idx == 1 && abs(x - p->x0) + abs(y - p->y0) > 8) p->idx = 0;   // (a drag from the cap, any direction: no push)
        if (!p->idx) joyFromPoint(x, y);
    }
}
uint32_t s_tapUntil[3] = {0, 0, 0};   // a tap's release time: encoder A / B's push, the joystick's click (0: none)
void tapTick() {
    const uint32_t now = SDL_GetTicks();
    for (int i = 0; i < 3; i++) if (s_tapUntil[i] && (int32_t)(now - s_tapUntil[i]) >= 0) {
        s_tapUntil[i] = 0;
        if (i < 2) hwv2InEncPush(i, false); else g_simJoySW = false;
    }
}
void ptrUp(long id) {
    Ptr* p = ptrOf(id, false);
    if (!p) return;
    switch (p->kind) {
    case 2: if (!p->moved) { hwv2InEncPush(p->idx, true); s_tapUntil[p->idx] = SDL_GetTicks() + 60; } break;   // a tap: its push, released 60 ms later (tapTick(): long enough for the 10 ms loop, never blocking)
    case 3: hwv2InFn(p->idx, false); break;
    case 4: hwv2InPad(p->idx / 4, p->idx % 4, false); break;
    case 5: hwv2InButton(p->idx, false); break;
    case 6: if (p->idx == 1) { g_simJoySW = true; s_tapUntil[2] = SDL_GetTicks() + 60; } g_simJoyX = g_simJoyY = 0; joyFromKeys(); break;
    default: break;
    }
    *p = Ptr();
}
void wheel(int x, int y, int d) {
    for (int k = 0; k < HWV2_KNOBS; k++) if (inCircle(knobs[k].b, x, y)) { knobSet(k, knob[k] + d * 0.02f); return; }
    for (int e = 0; e < 2; e++) if (inCircle(encs[e].b, x, y)) { encDetents(e, d); return; }
}
void releaseAll() {
    for (auto& p : ptrs) if (p.id != -2) ptrUp(p.id);
    hwv2InReleaseAll();
    memset(kbJoy, 0, sizeof kbJoy); joyFromKeys();
}

// ---- drawing (grvanim.py's Painter.frame(), in the same order) ----
void drawKey(const Key& k, bool held) {
    const SDL_Color c = ledShown(k.led);
    const int mx = c.r > c.g ? (c.r > c.b ? c.r : c.b) : (c.g > c.b ? c.g : c.b);
    const float lum = mx / 255.0f;
    if (lum > 0.12f) glow(k.glow, k.gm, k.b, c, 120);
    if (k.light) putTinted(k.light, k.b, c, fminf(1.0f, 0.1f + lum * 1.2f));
    if (held) put(k.held, k.b);
}
void drawLed(const Led& d) {
    const SDL_Color c = ledShown(d.led);
    if (c.r + c.g + c.b > 30) glow(d.glow, d.gm, d.b, c, 200);
    putTinted(d.img, d.b, {(uint8_t)(29 + c.r * 0.88f), (uint8_t)(29 + c.g * 0.88f), (uint8_t)(29 + c.b * 0.88f), 255}, 1.0f);
}

void render(bool present = true) {
    updateScreen();
    SDL_SetRenderDrawColor(rend, 14, 15, 20, 255);
    SDL_RenderClear(rend);
    put(baseTex, {0, 0, kW, kH});
    { SDL_Rect d = {scr.x, scr.y, scr.w, scr.h}; SDL_RenderCopy(rend, scrTex, nullptr, &d); }
    for (int i = 0; i < 4; i++) { drawKey(fns[i], hwv2FnHeld(i)); put(fns[i].text, fns[i].b); }
    for (int i = 0; i < 16; i++) drawKey(pads[i], hwv2PadHeld(i / 4, i % 4));
    for (const Led& d : leds) drawLed(d);
    for (int k = 0; k < HWV2_KNOBS; k++) {
        const float v = hwv2KnobPos(k);
        put(knobs[k].needle, knobs[k].b, -135.0 + 270.0 * v);   // (-135..+135 degrees, clockwise)
    }
    for (int e = 0; e < 2; e++) {
        put(encs[e].mark, encs[e].b, hwv2EncTotal(e) * 360.0 / 16.0);
        if (hwv2EncPushHeld(e)) put(encs[e].push, encs[e].b);
    }
    for (int i = 0; i < 4; i++) if (hwv2ButtonHeld(i)) put(btns[i].held, btns[i].b);
    const float r = joyB.w / 2.0f - joyCap;
    const int cx = (int)(joyB.x + joyB.w / 2.0f + g_simJoyX * r), cy = (int)(joyB.y + joyB.h / 2.0f - g_simJoyY * r);
    put(g_simJoySW ? joyClickTex : joyTex, {cx - joyCap, cy - joyCap, 2 * joyCap, 2 * joyCap});
    if (present) SDL_RenderPresent(rend);
}
}  // namespace

bool simWindowInit() {
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");   // (the fingers handled one by one: several keys held at once)
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    if (SDL_Init(SDL_INIT_VIDEO) < 0) { fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return false; }
    SDL_DisplayMode dm;
    int ww = 1120 * 2 / 3, wh = 1132 * 2 / 3;      // two thirds of the skin: fits a laptop's screen
    if (SDL_GetDesktopDisplayMode(0, &dm) == 0 && dm.h > 0 && wh > dm.h * 0.9f) { wh = (int)(dm.h * 0.85f); ww = wh * 1120 / 1132; }
#ifdef __ANDROID__   // the whole screen, status and navigation bars hidden (a window of the desktop's size filled 2/3 of the phone)
    Uint32 wflags = SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN | SDL_WINDOW_ALLOW_HIGHDPI;
#else
    Uint32 wflags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
#endif
    win = SDL_CreateWindow("GRV-mini - simulateur", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ww, wh, wflags);
    if (!win) { fprintf(stderr, "CreateWindow: %s\n", SDL_GetError()); return false; }
    SDL_StopTextInput();
    rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!rend) rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!rend) return false;
    if (!loadLayout()) { fprintf(stderr, "skin: no layout (run tools/anim/grvanim.py simpack)\n"); return false; }
    SDL_RenderSetLogicalSize(rend, kW, kH);
#ifndef __ANDROID__
    if (kH * 1120 != kW * 1132) {                  // another skin's proportions (the phone's portrait one): the window follows them
        int maxH = (SDL_GetDesktopDisplayMode(0, &dm) == 0 && dm.h > 0) ? (int)(dm.h * 0.85f) : 900;
        wh = kH * 2 / 3 < maxH ? kH * 2 / 3 : maxH; ww = wh * kW / kH;
        SDL_SetWindowSize(win, ww, wh); SDL_SetWindowPosition(win, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
#endif
    scrTex = SDL_CreateTexture(rend, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 128, 160);
    if (!scrTex) return false;
    SDL_SetTextureScaleMode(scrTex, SDL_ScaleModeNearest);
    for (int k = 0; k < HWV2_KNOBS; k++) knob[k] = hwv2KnobPos(k);
    return true;
}

void simWindowDestroy() {
    for (auto& t : tex) if (t.second) SDL_DestroyTexture(t.second);
    tex.clear();
    if (scrTex) SDL_DestroyTexture(scrTex);
    if (rend) SDL_DestroyRenderer(rend);
    if (win) SDL_DestroyWindow(win);
    scrTex = nullptr; rend = nullptr; win = nullptr;
    SDL_Quit();
}

bool simWindowPollEvents() {
    tapTick();
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_QUIT: return false;
        case SDL_KEYDOWN:
            if (e.key.keysym.sym == SDLK_AC_BACK) return false;   // (Android's back key)
            if (!e.key.repeat) keyInput(e.key.keysym.scancode, true);
            break;
        case SDL_KEYUP: keyInput(e.key.keysym.scancode, false); break;
        // (SDL's renderer already gives the mouse in base.png's pixels and the fingers normalized to it: SDL_RenderSetLogicalSize())
        case SDL_MOUSEBUTTONDOWN: if (e.button.which != SDL_TOUCH_MOUSEID) ptrDown(-1, e.button.x, e.button.y); break;
        case SDL_MOUSEMOTION: if (e.motion.which != SDL_TOUCH_MOUSEID) ptrMove(-1, e.motion.x, e.motion.y); break;
        case SDL_MOUSEBUTTONUP: if (e.button.which != SDL_TOUCH_MOUSEID) ptrUp(-1); break;
        case SDL_MOUSEWHEEL: wheel(e.wheel.mouseX, e.wheel.mouseY, e.wheel.y); break;
        case SDL_FINGERDOWN: ptrDown((long)e.tfinger.fingerId, (int)(e.tfinger.x * kW), (int)(e.tfinger.y * kH)); break;
        case SDL_FINGERMOTION: ptrMove((long)e.tfinger.fingerId, (int)(e.tfinger.x * kW), (int)(e.tfinger.y * kH)); break;
        case SDL_FINGERUP: ptrUp((long)e.tfinger.fingerId); break;
        case SDL_WINDOWEVENT:
            if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) releaseAll();
            break;
        default: break;
        }
    }
    return true;
}

void simWindowRender() { render(); }

// A picture of the window (the runner has none; GRVEP_SIM_SHOT=file.bmp saves one after N ms, GRVEP_SIM_SHOT_MS, default 3000, then quits)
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

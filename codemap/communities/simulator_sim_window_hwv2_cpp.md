# simulator/sim_window_hwv2.cpp

simulator/sim_window_hwv2.cpp, lines 61-411, 31 functions.

> sim_window_hwv2.cpp — the simulator's window built as HWV2 (the GRV-mini), drawn as the presentation videos draw it (2026-12-08, the owner: "les vidéos générés par tools/anim/grvanim.py : un simulateur sous la même forme"): the skin of tools/anim/habillage/, rendered once by `python3 tools/anim/grvanim.py simpack` into simulator/skin/ (PNGs + layout.txt, embedded as skin_pack.h: nothing to ship next to the binary on Linux, Windows, the web or Android). The board with what never changes (base.png), then each frame: the screen, the keys lit by their LED (a glow, the "lumiere" tinted), held (the "appuyee" overlay), the LEDs, the knobs' pointers, the encoders' marks (a detent = 1/16 of a turn), PLAY / B1-B3 held, the joystick's cap. The first window (plain rectangles): sim_window_hwv2_plain.cpp.old. Every input goes through the board's own mapping (src/hwv2/hwv2_map.cpp, hwv2In*()), as th...

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (21), [include/grv_color.h](./include_grv_color_h.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1)

Called from: [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (7), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 61 | `skinFile(const std::string& n)` |  |  |
| 65 | `texOf(const std::string& n)` | a PNG of the pack, decoded once | skinFile |
| 83 | `glowMargin(const std::string& n)` |  |  |
| 85 | `loadLayout()` |  | glowMargin, skinFile, texOf |
| 129 | `ledShown(int i)` | A colour as the board's strip shows it (the chain is GRB, driven BGR: code (r, g, b) is seen as (g, b, r)), dimmed by its brightness (BRIGHTNESS 50 of 255): ... |  |
| 136 | `put(SDL_Texture* t, const Box& b, double angle = 0.0)` |  |  |
| 142 | `putTinted(SDL_Texture* t, const Box& b, SDL_Color c, float alpha)` |  | put |
| 150 | `glow(SDL_Texture* g, int m, const Box& b, SDL_Color c, int alpha)` | the soft light around a lit key / LED | putTinted |
| 159 | `updateScreen()` | ---- the screen ---- | colPixel |
| 182 | `knobSet(int k, float v)` |  | hwv2InKnob |
| 183 | `encDetents(int e, int d)` |  | hwv2InEncDetents |
| 185 | `joyFromKeys()` |  |  |
| 189 | `toLogical(float wx, float wy, int* lx, int* ly)` | window pixels -> base.png's (the window keeps its aspect: letterboxed) |  |
| 196 | `joyFromPoint(int x, int y)` |  |  |
| 202 | `inCircle(const Box& b, int x, int y)` |  |  |
| 204 | `keyInput(SDL_Scancode sc, bool down)` |  | encDetents, hwv2InButton, hwv2InFn, hwv2InPad, joyFromKeys |
| 229 | `ptrOf(long id, bool make)` |  |  |
| 234 | `ptrDown(long id, int x, int y)` |  | hwv2InButton, hwv2InFn, hwv2InPad, inCircle, joyFromPoint, ptrOf |
| 251 | `ptrMove(long id, int x, int y)` |  | abs, encDetents, joyFromPoint, knobSet, ptrOf |
| 266 | `tapTick()` |  | hwv2InEncPush |
| 273 | `ptrUp(long id)` |  | hwv2InButton, hwv2InEncPush, hwv2InFn, hwv2InPad, joyFromKeys, ptrOf |
| 286 | `wheel(int x, int y, int d)` |  | encDetents, inCircle, knobSet |
| 290 | `releaseAll()` |  | hwv2InReleaseAll, joyFromKeys, ptrUp |
| 297 | `drawKey(const Key& k, bool held)` | ---- drawing (grvanim.py's Painter.frame(), in the same order) ---- | glow, ledShown, put, putTinted |
| 305 | `drawLed(const Led& d)` |  | glow, ledShown, putTinted |
| 311 | `render(bool present = true)` |  | drawKey, drawLed, hwv2ButtonHeld, hwv2EncPushHeld, hwv2EncTotal, hwv2FnHeld, hwv2KnobPos, hwv2PadHeld +2 |
| 336 | `simWindowInit()` |  | hwv2KnobPos, loadLayout |
| 359 | `simWindowDestroy()` |  | clear |
| 369 | `simWindowPollEvents()` |  | keyInput, ptrDown, ptrMove, ptrUp, releaseAll, tapTick, toLogical, wheel |
| 397 | `simWindowRender()` |  | render |
| 400 | `simWindowShot(const char* path)` | A picture of the window (the runner has none; | render |

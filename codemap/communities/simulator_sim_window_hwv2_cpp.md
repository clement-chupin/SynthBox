# simulator/sim_window_hwv2.cpp

simulator/sim_window_hwv2.cpp, lines 65-419, 30 functions.

> sim_window_hwv2.cpp — the simulator's window built as HWV2 (the GRV-mini), drawn as the presentation videos draw it (2026-12-08, the owner: "les vidéos générés par tools/anim/grvanim.py : un simulateur sous la même forme"): the skin of tools/anim/habillage/, rendered once by `python3 tools/anim/grvanim.py simpack` into simulator/skin/ (PNGs + layout.txt, embedded as skin_pack.h: nothing to ship next to the binary on Linux, Windows, the web or Android). The board with what never changes (base.png), then each frame: the screen, the keys lit by their LED (a glow, the "lumiere" tinted), held (the "appuyee" overlay), the LEDs, the knobs' pointers, the encoders' marks (a detent = 1/16 of a turn), PLAY / B1-B3 held, the joystick's cap. The first window (plain rectangles): sim_window_hwv2_plain.cpp.old. Every input goes through the board's own mapping (src/hwv2/hwv2_map.cpp, hwv2In*()), as th...

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (21), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [include/grv_color.h](./include_grv_color_h.md) (1)

Called from: [src/modes/jam.inc](./src_modes_jam_inc.md) (10), [src/project.inc](./src_project_inc.md) (8), [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (7), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (4), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (3), [include/img_fit.h](./include_img_fit_h.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 65 | `skinFile(const std::string& n)` |  |  |
| 69 | `texOf(const std::string& n)` | a PNG of the pack, decoded once | skinFile |
| 87 | `glowMargin(const std::string& n)` |  |  |
| 89 | `loadLayout()` |  | glowMargin, skinFile, texOf |
| 133 | `ledShown(int i)` | A colour as the board's strip shows it (the chain is GRB, driven BGR: code (r, g, b) is seen as (g, b, r)), dimmed by its brightness (BRIGHTNESS 50 of 255): ... |  |
| 140 | `put(SDL_Texture* t, const Box& b, double angle = 0.0)` |  |  |
| 146 | `putTinted(SDL_Texture* t, const Box& b, SDL_Color c, float alpha)` |  | put |
| 154 | `glow(SDL_Texture* g, int m, const Box& b, SDL_Color c, int alpha)` | the soft light around a lit key / LED | putTinted |
| 163 | `updateScreen()` | ---- the screen ---- | colPixelRgb |
| 186 | `knobSet(int k, float v)` |  | hwv2InKnob |
| 187 | `encDetents(int e, int d)` |  | hwv2InEncDetents |
| 189 | `joyFromKeys()` |  |  |
| 193 | `joyFromPoint(int x, int y)` |  |  |
| 199 | `inCircle(const Box& b, int x, int y)` |  |  |
| 201 | `keyInput(SDL_Scancode sc, bool down)` |  | encDetents, hwv2InButton, hwv2InFn, hwv2InPad, joyFromKeys |
| 226 | `ptrOf(long id, bool make)` |  |  |
| 231 | `ptrDown(long id, int x, int y)` |  | hwv2InButton, hwv2InFn, hwv2InPad, inCircle, joyFromPoint, ptrOf |
| 248 | `ptrMove(long id, int x, int y)` |  | abs, encDetents, joyFromPoint, knobSet, ptrOf |
| 263 | `tapTick()` |  | hwv2InEncPush |
| 270 | `ptrUp(long id)` |  | hwv2InButton, hwv2InEncPush, hwv2InFn, hwv2InPad, joyFromKeys, ptrOf |
| 283 | `wheel(int x, int y, int d)` |  | encDetents, inCircle, knobSet |
| 287 | `releaseAll()` |  | hwv2InReleaseAll, joyFromKeys, ptrUp |
| 294 | `drawKey(const Key& k, bool held)` | ---- drawing (grvanim.py's Painter.frame(), in the same order) ---- | glow, ledShown, put, putTinted |
| 302 | `drawLed(const Led& d)` |  | glow, ledShown, putTinted |
| 308 | `render(bool present = true)` |  | drawKey, drawLed, hwv2ButtonHeld, hwv2EncPushHeld, hwv2EncTotal, hwv2FnHeld, hwv2KnobPos, hwv2PadHeld +2 |
| 333 | `simWindowInit()` |  | hwv2KnobPos, loadLayout |
| 367 | `simWindowDestroy()` |  | clear |
| 377 | `simWindowPollEvents()` |  | keyInput, ptrDown, ptrMove, ptrUp, releaseAll, tapTick, wheel |
| 405 | `simWindowRender()` |  | render |
| 408 | `simWindowShot(const char* path)` | A picture of the window (the runner has none; | render |

# simulator/sim_window_hwv2.cpp

simulator/sim_window_hwv2.cpp, lines 45-364, 34 functions.

> sim_window_hwv2.cpp — the simulator's window built as HWV2 (phase 1b of structure/HWV2_PLAN.md), in place of sim_window.cpp: the 128 x 160 screen (the modes' 128 x 128 in white, the status strip in blue, as src/hwv2/display_hwv2.cpp paints them), the 4 x 4 keys and the function row with their LEDs, PLAY / B1-B3, the 8 pots with their LEDs, the two encoders, the VU meter and the joystick. Every input goes through the board's own mapping (src/hwv2/hwv2_map.cpp, hwv2In*()), as the board's scan task feeds it. Mouse: a key / button pressed while held; a pot dragged up / down (or the wheel over it); an encoder turned by the wheel or a drag (12 px a detent), pushed by a click without drag; the joystick dragged (it springs back), its push = the "CLICK" button. PC keys (by position, so AZERTY works too): the 4 x 4 = 1 2 3 4 / Q W E R / A S D F / Z X C V (top row first), the function row

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (26), [include/grv_color.h](./include_grv_color_h.md) (1)

Called from: [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (5), [engine/mi/braids/digital_oscillator.cpp](./engine_mi_braids_digital_oscillator_cpp.md) (5), [engine/mi/plaits/dsp/engine2/chiptune_engine.cpp](./engine_mi_plaits_dsp_engine2_chiptune_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 45 | `ledSeen(int i)` | A colour as the board's strip shows it: the chain is GRB, driven BGR (setup_leds()), so code (r, g, b) is seen as (g, b, r). |  |
| 53 | `knobBox(int k)` | ---- the layout ---- |  |
| 58 | `encBox(int e)` |  |  |
| 59 | `fnBox(int f)` |  |  |
| 60 | `padBox(int r, int c)` |  |  |
| 61 | `btnBox(int b)` |  |  |
| 70 | `nullCb(u8x8_t*, uint8_t, uint8_t, void*)` | ---- the label font (the u8g2 4x6 font, on its own buffer: see sim_window.cpp's ensureLabelFont() for why) ---- |  |
| 71 | `drawLabel(int x, int y, const char* text, SDL_Color col, int scale = 1)` |  |  |
| 90 | `labelW(const char* t)` |  |  |
| 92 | `fill(const Box& b, SDL_Color c)` |  |  |
| 93 | `frame(const Box& b, SDL_Color c)` |  |  |
| 94 | `disc(int cx, int cy, int rad, SDL_Color c)` |  |  |
| 98 | `dim(SDL_Color c, float f)` |  |  |
| 99 | `lift(SDL_Color c)` | an LED's colour drawn on a key: never quite black, so the key stays visible |  |
| 103 | `ledShown(int i)` | The strip's brightness (BRIGHTNESS 50 of 255) makes the LEDs dim on screen: shown scaled up. | ledSeen |
| 110 | `updateScreen()` | ---- the screen ---- | colPixel |
| 133 | `knobSet(int k, float v)` |  | hwv2InKnob |
| 135 | `joyFromKeys()` |  |  |
| 141 | `mouseToLogical(int wx, int wy, int* lx, int* ly)` |  |  |
| 149 | `joyFromMouse(int x, int y)` |  |  |
| 155 | `keyInput(SDL_Scancode sc, bool down)` |  | hwv2InButton, hwv2InEncDetents, hwv2InFn, hwv2InPad, joyFromKeys |
| 180 | `mouseDown(int x, int y)` |  | btnBox, encBox, fnBox, hwv2InButton, hwv2InFn, hwv2InPad, joyFromMouse, knobBox +1 |
| 190 | `mouseMove(int x, int y)` |  | hwv2InEncDetents, joyFromMouse, knobSet |
| 200 | `mouseUp()` |  | hwv2InButton, hwv2InEncPush, hwv2InFn, hwv2InPad, joyFromKeys |
| 214 | `wheel(int x, int y, int dy)` |  | encBox, hwv2InEncDetents, knobBox, knobSet |
| 222 | `drawKnob(int k)` |  | disc, drawLabel, knobBox, ledShown |
| 236 | `drawEnc(int e)` |  | disc, drawLabel, encBox |
| 250 | `drawPadKey(const Box& b, int led, bool held, const char* label)` |  | dim, drawLabel, fill, frame, ledShown, lift |
| 257 | `render(bool present = true)` |  | btnBox, disc, drawEnc, drawKnob, drawLabel, drawPadKey, fill, fnBox +10 |
| 304 | `simWindowInit()` |  | hwv2KnobPos |
| 320 | `simWindowDestroy()` |  |  |
| 328 | `simWindowPollEvents()` |  | hwv2InReleaseAll, joyFromKeys, keyInput, mouseDown, mouseMove, mouseToLogical, mouseUp, wheel |
| 349 | `simWindowRender()` |  | render |
| 353 | `simWindowShot(const char* path)` | A picture of the window (the runner has none; | render |

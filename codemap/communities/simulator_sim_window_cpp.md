# simulator/sim_window.cpp

simulator/sim_window.cpp, lines 32-1105, 30 functions.

> sim_window.cpp — SDL2 window: OLED display, 4×8 keyboard, 7 pots, joystick No LED display (removed). PC keyboard and mouse input.

Calls into: [simulator/sim_hwv2.cpp](./simulator_sim_hwv2_cpp.md) (11), [simulator/sim_keyboard.cpp](./simulator_sim_keyboard_cpp.md) (11)

Called from: [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (6)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 32 | `keyLedColor(uint8_t row, uint8_t col)` |  | simKeyPress |
| 170 | `updateJoyFromKeys()` |  |  |
| 194 | `jbtnHitTest(int lx, int ly)` |  |  |
| 212 | `fingerFind(SDL_FingerID id)` |  |  |
| 218 | `fingerAlloc(SDL_FingerID id)` |  |  |
| 244 | `fingerToLogical(SDL_TouchFingerEvent const& tf, int* lx, int* ly)` | SDL_TouchFingerEvent's tf.x/tf.y are normalized [0..1] against the renderer's actual output size in PHYSICAL PIXELS (SDL_GetRendererOutputSize), not the wind... |  |
| 257 | `drawOled()` | ---- OLED rendering ---- |  |
| 282 | `renderOled()` |  |  |
| 316 | `u8x8_byte_null_lbl(u8x8_t*, uint8_t, uint8_t, void*)` |  |  |
| 317 | `u8x8_gpio_delay_null_lbl(u8x8_t*, uint8_t, uint8_t, void*)` |  |  |
| 319 | `ensureLabelFont()` |  |  |
| 328 | `labelWidth(const char* text)` |  | ensureLabelFont |
| 336 | `drawLabel(int x, int y, const char* text, SDL_Color col)` | Draws at screen (x,y) top-left, 1 font-pixel = 1 screen pixel — kept small on purpose to fit the tight pot/key spacing. | ensureLabelFont |
| 358 | `renderKeyboard()` |  | drawLabel, keyLedColor, labelWidth |
| 415 | `potRect(int i, SDL_Rect* knob, SDL_Rect* track)` | Returns screen rects for pot i (knob at current slider position, track = full slider range) |  |
| 434 | `renderPots()` |  | drawLabel, potRect |
| 486 | `renderJoystick()` | ---- Joystick ---- |  |
| 518 | `renderJoyBtn()` | ---- JOY_SW button (desktop + Android) ---- |  |
| 552 | `importBtnHitTest(int lx, int ly)` | ---- "Import a folder" button (Android only) ---- |  |
| 556 | `renderImportBtn()` |  |  |
| 585 | `potHitTest(int mx, int my, int* idx)` | ---- Hit tests ---- | potRect |
| 604 | `keyHitTest(int mx, int my, int* row, int* col)` |  |  |
| 620 | `joyHitTest(int mx, int my)` |  |  |
| 626 | `simWindowInit()` | ---- Public API ---- |  |
| 708 | `simWindowDestroy()` |  |  |
| 717 | `getLetterboxScale()` | Manual window→logical conversion that mirrors SDL_RenderSetLogicalSize letterboxing. |  |
| 724 | `windowToLogical(int wx, int wy, int* lx, int* ly)` |  | getLetterboxScale |
| 734 | `simWindowPollEvents()` |  | fingerAlloc, fingerFind, fingerToLogical, getLetterboxScale, importBtnHitTest, jbtnHitTest, joyHitTest, keyHitTest +5 |
| 1063 | `renderPanels()` |  |  |
| 1087 | `simWindowRender()` |  | drawOled, renderImportBtn, renderJoyBtn, renderJoystick, renderKeyboard, renderOled, renderPanels, renderPots |

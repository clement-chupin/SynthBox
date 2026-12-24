# simulator/sim_capi.cpp

simulator/sim_capi.cpp, lines 32-85, 20 functions.

> sim_capi.cpp — the HWV2 simulator's core as a shared library (libgrvsim.so / grvsim.dll), for tools/grvsim.py (2026-12-08, the owner: "un simulateur sous la même forme [que les vidéos] [...] sous la forme d'un script python"): the firmware's setup() / loop() on their own thread and the sound through miniaudio (audioInit() starts it), as grvep_sim does; Python draws the board (simulator/skin/) and sends the controls. Built by `cmake --build build_hwv2 --target grvsim` (tools/grvsim.py does it when the library is missing). Every input goes through the board's own mapping (src/hwv2/hwv2_map.cpp, hwv2In*()), as sim_window_hwv2.cpp does.

Calls into: [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (13), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [include/grv_color.h](./include_grv_color_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 32 | `arduinoThread(void*)` |  | loop, setup |
| 40 | `grv_start()` | setup() then loop() on their thread; 1 once started |  |
| 51 | `grv_ready()` |  |  |
| 52 | `grv_stop()` |  |  |
| 55 | `grv_screen(uint32_t* out)` | The screen: 128 x 160 pixels, 0xRRGGBB each (the panel's colours: include/grv_color.h) | colPixelRgb |
| 65 | `grv_leds(uint8_t* out)` | The chain's LEDs as coded (r, g, b each; |  |
| 70 | `grv_pad(int r, int c, int down)` | The controls | hwv2InPad |
| 71 | `grv_fn(int f, int down)` |  | hwv2InFn |
| 72 | `grv_button(int b, int down)` | 0 PLAY, 1..3 B1..B3 | hwv2InButton |
| 73 | `grv_knob(int k, float v)` | 0 VOLUME, 1..4 K1..K4, 5..7 R1..R3 | hwv2InKnob |
| 74 | `grv_knob_pos(int k)` |  | hwv2KnobPos |
| 75 | `grv_enc(int e, int detents)` |  | hwv2InEncDetents |
| 76 | `grv_enc_push(int e, int down)` |  | hwv2InEncPush |
| 77 | `grv_enc_total(int e)` |  | hwv2EncTotal |
| 78 | `grv_joy(float x, float y, int click)` |  |  |
| 79 | `grv_release_all()` |  | hwv2InReleaseAll |
| 81 | `grv_pad_held(int r, int c)` | What is held (drawn as held) | hwv2PadHeld |
| 82 | `grv_fn_held(int f)` |  | hwv2FnHeld |
| 83 | `grv_button_held(int b)` |  | hwv2ButtonHeld |
| 84 | `grv_enc_push_held(int e)` |  | hwv2EncPushHeld |

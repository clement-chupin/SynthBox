# src/auto_rec.inc

src/auto_rec.inc, lines 39-271, 13 functions.

Calls into: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (1), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (1)

Called from: [src/hw_test.cpp](./src_hw_test_cpp.md) (10), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (8), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 39 | `autoCtxGet(AutoCtx& c)` |  |  |
| 46 | `autoCtxSet(const AutoCtx& c)` |  |  |
| 54 | `autoCtxSame(const AutoCtx& a, const AutoCtx& b)` | The same parameter: the same mode, overlay, FX / track, and what picks it in that mode (a held step: its own p-lock). |  |
| 68 | `autoNorm(int k)` | The knob k's place in its range in the current context, or -1 (the mode shows none: the lane records the turns). | potLive |
| 73 | `autoCount()` |  |  |
| 74 | `simtAuto(int what)` | the runner's auto*: 0 the lanes, 1 recording, 2 the newest's beats, 3 its kind (1 abs, 2 rel) | autoCount, autoNorm |
| 85 | `autoRemoveNewest()` |  | autoCount, msgShow |
| 93 | `autoRecStart()` |  | audioModeMem, msgShow |
| 99 | `autoRecStop()` |  | msgShow |
| 125 | `autoRecKnob(int k, float delta)` | A knob turned while PLAY is held: its lane (this context), new or recorded again. | autoCtxGet, autoCtxSame, autoNorm, msgShow |
| 154 | `autoRecJoy()` | DRUMS's joystick alone (METAL's until the drum modes merged; | autoCtxGet, msgShow |
| 182 | `autoApply(const AutoLane& L, float delta, bool steer)` | One turn of knob k through the lane's mode, its context set for the call (everything restored after). | autoCtxGet, autoCtxSet, autoNorm, modePotsDispatch, potLive |
| 215 | `autoTick()` | Each loop() pass after the mode's pots: PLAY (HWV2's button) held = recording, a double click = the newest removed; | autoApply, autoRecJoy, autoRecKnob, autoRecStart, autoRecStop, autoRemoveNewest, bpmF, dxJoySet +2 |

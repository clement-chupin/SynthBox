# src/auto_rec.inc

src/auto_rec.inc, lines 41-280, 13 functions.

Calls into: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (1), [src/modes/metal.inc](./src_modes_metal_inc.md) (1)

Called from: [src/hw_test.cpp](./src_hw_test_cpp.md) (10), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (7), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 41 | `autoCtxGet(AutoCtx& c)` |  |  |
| 50 | `autoCtxSet(const AutoCtx& c)` |  |  |
| 60 | `autoCtxSame(const AutoCtx& a, const AutoCtx& b)` | The same parameter: the same mode, overlay, FX / track, and what picks it in that mode (a held step: its own p-lock). |  |
| 77 | `autoNorm(int k)` | The knob k's place in its range in the current context, or -1 (the mode shows none: the lane records the turns). | potLive |
| 82 | `autoCount()` |  |  |
| 83 | `simtAuto(int what)` | the runner's auto*: 0 the lanes, 1 recording, 2 the newest's beats, 3 its kind (1 abs, 2 rel) | autoCount, autoNorm |
| 94 | `autoRemoveNewest()` |  | autoCount, msgShow |
| 102 | `autoRecStart()` |  | msgShow, smpBigAlloc |
| 108 | `autoRecStop()` |  | msgShow |
| 134 | `autoRecKnob(int k, float delta)` | A knob turned while PLAY is held: its lane (this context), new or recorded again. | autoCtxGet, autoCtxSame, autoNorm, msgShow |
| 163 | `autoRecJoy()` | METAL's joystick alone (the owner, 2026-12-03: "je veux que le rec automation marche aussi avec la modulation du joystick en mode metal"): a lane for JX (k 4... | autoCtxGet, msgShow |
| 191 | `autoApply(const AutoLane& L, float delta, bool steer)` | One turn of knob k through the lane's mode, its context set for the call (everything restored after). | autoCtxGet, autoCtxSet, autoNorm, modePotsDispatch, potLive |
| 224 | `autoTick()` | Each loop() pass after the mode's pots: PLAY (HWV2's button) held = recording, a double click = the newest removed; | autoApply, autoRecJoy, autoRecKnob, autoRecStart, autoRecStop, autoRemoveNewest, bpmF, hwv2ButtonHeld +2 |

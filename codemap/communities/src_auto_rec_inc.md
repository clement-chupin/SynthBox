# src/auto_rec.inc

src/auto_rec.inc, lines 34-354, 17 functions.

Calls into: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (7), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (3), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (3), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (2), [ritual/core/rack.c](./ritual_core_rack_c.md) (1), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (1)

Called from: [src/hw_test.cpp](./src_hw_test_cpp.md) (10), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (8), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 34 | `autoSelAt(AppMode m, int i, int& n)` | What picks a knob's parameter in a mode: its module, page, pad... |  |
| 54 | `autoSelGet(AppMode m, uint8_t* b)` |  | autoSelAt |
| 59 | `autoSelPut(AppMode m, const uint8_t* b)` | true: something moved | autoSelAt |
| 64 | `autoSelSame(AppMode m, const uint8_t* a, const uint8_t* b)` |  |  |
| 90 | `autoCtxGet(AutoCtx& c)` |  | audioRack, autoSelGet, rackSelSlot |
| 101 | `autoCtxSet(const AutoCtx& c)` |  | audioRack, rackRowSlots, rack_find |
| 119 | `autoCtxSame(const AutoCtx& a, const AutoCtx& b)` | The same parameter: the same mode, overlay, FX / track, and what picks it in that mode (a held step: its own p-lock). | autoSelSame |
| 135 | `autoNorm(int k)` | The knob k's place in its range in the current context, or -1 (the mode shows none: the lane records the turns). | potLive |
| 140 | `autoCount()` |  |  |
| 141 | `simtAuto(int what)` | the runner's auto*: 0 the lanes, 1 recording, 2 the newest's beats, 3 its kind (1 abs, 2 rel) | autoCount, autoNorm |
| 152 | `autoRemoveNewest()` |  | autoCount, msgShow |
| 160 | `autoRecStart()` |  | audioModeMem, msgShow |
| 166 | `autoRecStop()` |  | msgShow |
| 192 | `autoRecKnob(int k, float delta)` | A knob turned while PLAY is held: its lane (this context), new or recorded again. | autoCtxGet, autoCtxSame, autoNorm, msgShow |
| 221 | `autoRecJoy()` | DRUMS's joystick alone (METAL's until the drum modes merged; | autoCtxGet, msgShow |
| 249 | `autoApply(const AutoLane& L, float delta, bool steer)` | One turn of knob k through the lane's mode, its context set for the call (everything restored after). | autoCtxGet, autoCtxSet, autoNorm, autoSelGet, autoSelPut, fxCellLoadPage, fxCellPages, lnLoadKnobs +2 |
| 298 | `autoTick()` | Each loop() pass after the mode's pots: PLAY (HWV2's button) held = recording, a double click = the newest removed; | autoApply, autoRecJoy, autoRecKnob, autoRecStart, autoRecStop, autoRemoveNewest, bpmF, dxJoySet +2 |

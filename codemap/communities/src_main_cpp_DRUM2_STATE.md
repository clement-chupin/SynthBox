# src/main.cpp § DRUM2 STATE

src/main.cpp, lines 720-860, 5 functions.

> Physical drum preset indices (within DRUM_PRESET_BASE)

Calls into: [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 720 | `drumVolFromPot(float p)` | DRUM2/DRUMS per-pad volume pot: a log (dB) taper, -40..+8 dB, off at the very bottom — linear 0..2x put the whole quiet end of the range in the pot's first f... |  |
| 723 | `drumVolStr(char* buf, size_t n, float v)` |  | dr2Played |
| 763 | `dr2DecFromPot(float v)` | the decay pot's ms (0: whole) |  |
| 764 | `dr2DecFromCode(uint8_t c)` |  | dr2DecFromPot |
| 767 | `dr2DecToPot(float ms)` | The decay pot's position (0..1) of a decay in ms (dr2DecFromPot()'s inverse; |  |

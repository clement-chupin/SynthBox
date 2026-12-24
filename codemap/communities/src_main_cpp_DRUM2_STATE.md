# src/main.cpp § DRUM2 STATE

src/main.cpp, lines 567-706, 5 functions.

> Physical drum preset indices (within DRUM_PRESET_BASE) KK1, SN1, HHC, CLP, BNG, OHH, CHH, RDE 2026-11-25 (the owner: "4 drums et 4 FX, les FX à la fin"): KK1 SN1 CHH OHH, then the FX drums ZAP (a laser dive), SWP (a noise whoosh down), BLP (a chirp up), RIS (a noise riser): audio_engine.cpp's kPadSetup. The clap and the tom left DRUMS / TRIBE / TRIG; FM1's kits and OMNI's rhythm keep the old layout (audioDrumLegacyHit()).

Calls into: [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 567 | `drumVolFromPot(float p)` | DRUM2/DRUMS per-pad volume pot: a log (dB) taper, -40..+8 dB, off at the very bottom — linear 0..2x put the whole quiet end of the range in the pot's first f... |  |
| 570 | `drumVolStr(char* buf, size_t n, float v)` |  | dr2Played |
| 605 | `dr2DecFromPot(float v)` | the decay pot's ms (0: whole) |  |
| 606 | `dr2DecFromCode(uint8_t c)` |  | dr2DecFromPot |
| 609 | `dr2DecToPot(float ms)` | The decay pot's position (0..1) of a decay in ms (dr2DecFromPot()'s inverse; |  |

# src/grv_mode_in.h

src/grv_mode_in.h, lines 43-47, 2 functions.

> A mode's output into RACK's graph (2026-12-19, the owner: "une philosophie modulaire, où les modes sont des modules [...] il serait possible de les placer comme de simples modules, et d'accéder à leurs interfaces via le mode RACK, via le bouton F4"; picked: the mode itself, one instance). GrvEP's own module, registered into the RACK engine by audio_engine.cpp (no change to the vendored engine; rack_graph.cpp names its id): it plays `g_grvModeIn[bus]` (a stereo block the audio thread captured from that mode's bus after the last render, the bus then left out of the master mix: one block late), scaled by its level (16384 = 1). Global scope, no input. bus: 0 FM1, 1 DX7, 2 the DRUMS bus (DRUMS and MPC), 3 SIREN; -1 silent (a second module on a bus already taken).

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `grvModeTypeOf()` |  |  |
| 44 | `registerGrvModeIn(Registry &r)` |  |  |

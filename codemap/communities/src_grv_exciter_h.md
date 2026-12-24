# src/grv_exciter.h

src/grv_exciter.h, lines 55-59, 2 functions.

> The source of a RACK row that has none (2026-12-12, the owner: "une ligne sans OSC ou instrument produise quand même du son, certains modules peuvent produire du son sans forcément de source"). GrvEP's own module, registered into the RACK engine by audio_engine.cpp (no change to the vendored engine; rack_graph.cpp puts it at the head of a row with processors and no source): at each key a short burst of noise (its first sample a full click), then a steady noise (about an OSC's level) while the voice lives (the row's AMP ENV shapes it). A resonant filter rings at the key (the row's filter follows it), the resonator plucks a string, a delay / reverb / phaser plays on the burst. Voice scope, the gate in.

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 55 | `grvExcTypeOf()` |  |  |
| 56 | `registerGrvExciter(Registry &r)` |  |  |

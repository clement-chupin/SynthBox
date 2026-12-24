# src/grv_master_fx.h

src/grv_master_fx.h, lines 206-213, 2 functions.

> The master FX grid's own effects as RACK modules (2026-12-19, the owner: "que tous les FX soient simplement des modules paramétrables", "les deux sens d'un coup": F3's library has the rack's FX, RACK gets the master's). GrvEP's own modules, registered into the RACK engine by audio_engine.cpp (no change to the vendored engine; rack_graph.cpp names their ids): TAPE, SLICER, DUCK and CRUSH, the same DSP as audio_engine.cpp's master chain (ST_TAPE, ST_SLICER, ST_DUCK, ST_CRUSH). Stereo, global (a rack's shared part). SLICER and DUCK follow RACK's transport (set at each bar of the shared clock); stopped, they run on at its tempo.

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 206 | `grvMfxTypeOf()` |  |  |
| 207 | `registerGrvMasterFx(Registry &r)` |  |  |

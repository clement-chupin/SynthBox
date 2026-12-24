# src/grv_ext_in.h

src/grv_ext_in.h, lines 34-38, 2 functions.

> An outside block into an engine's graph (2026-12-11, the owner: FM1 in RACK, "Source commune"). GrvEP's own module, registered into the RACK engine by audio_engine.cpp (no change to the vendored engine): it plays `g_grvExtIn` (one mono block, written by the audio thread before the next render: FM1's host part 1, one block late) on both outputs, scaled by its level (q15). Global scope, no input.

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 34 | `grvExtTypeOf()` |  |  |
| 35 | `registerGrvExtIn(Registry &r)` |  |  |

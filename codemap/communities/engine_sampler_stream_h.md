# engine/sampler/stream.h

engine/sampler/stream.h, lines 162-178, 1 functions (vendored: keep changes minimal and marked).

> One streaming playback cursor (ADR-022). The audio thread owns the playhead; the loader thread keeps a small ring of 4 KB blocks filled ahead of it. The two sides only share atomics: - the audio thread publishes (generation, sample, play frame, direction, rate, loop) with release stores; - the loader stores a block into a ring slot, then publishes the slot's tag = (generation << 32 | block) with a release store, so a block that was read for a previous generation can never match the current one. The audio thread never waits: a missing block is an underrun that the player fades over (see Sampler).

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 162 | `wrap_position(int64_t &pos_q32, int &dir, const LoopInfo &loop, uint32_...)` | Moves a playhead position (frames, Q32) after a step, applying the loop rules. |  |

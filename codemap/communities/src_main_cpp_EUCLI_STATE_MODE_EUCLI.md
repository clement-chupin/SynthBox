# src/main.cpp § EUCLI STATE (MODE_EUCLI)

src/main.cpp, lines 2063-2176, 2 functions.

> 4-lane euclidean drum sequencer: each lane independently picks its own step count (from a 7-value palette, one per key-grid column — see the key handler; the 8th column is a per-lane settings button, see below) and its own pulse (hit) count via P4-P7. Lanes with different step counts run as genuine polymeter — they drift in and out of phase with each other, which is the point of the mode — so each lane keeps its OWN playhead, not a single shared step index like DRUM2/GROOVE/SYSEQ.

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2063 | `eucliRebuildPattern(bool* out, uint8_t steps, uint8_t pulses)` | Bjorklund-style accumulator distribution, generalized from MODE_GEN's own hard-coded 8-step "EUCL" generator (genRebuildEuclid() above) to any (steps, pulses... |  |
| 2080 | `euWriteLane(uint8_t l)` | GROOV and EUCLI merged (the owner, 2026-11-13: "essaie de fusionner GROOV et EUCLI"): one sequencer, GROOVE's. |  |

# src/main.cpp § BREAK STATE (probabilistic breakbeat generator)

src/main.cpp, lines 1205-1310, 7 functions.

> X0X/BB-Gen-inspired (see structure/ — FM-1 custom firmware research): any SD sample (picked via the same SD browser SAMPLE/GRANULAR2/STONE/DJ already share — see breakBrowsing below) is sliced into 8 equal parts via the GRANULAR2 engine (audioLoadGranular2Source/ audioComputeGranular2Slices/audioPlayGranular2 — reuses GRAN2_SAMPLE_IDX, a dedicated slot/osc so it never collides with MODE_GRANULAR2 itself). A MOVE/STAY probabilistic generator (ported from BB Gen's slice_select.c) picks which of the 8 slices plays on every 1/8-bar trigger; the 4x8 key grid is a live performance layer on top — column=slice(0-7), row=variant (0=normal,1=reverse, 2=half-speed,3=stutter) — holding a key forces that slice+variant (last-note-priority stack,

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1205 | `breakRandNext()` |  |  |
| 1210 | `breakRandf()` |  | breakRandNext |
| 1214 | `breakAnchorWeight(uint8_t slice)` | BB Gen's "Anchor" weight curve — linearly blended from flat (1.0, anchor=0) to the full locked curve (anchor=1): weight(slice) = (1-anchor) + locked[slice]*a... |  |
| 1222 | `breakSelectNext(uint8_t beatPos)` | Ports BB Gen's brk_select_next (slice_select.c): MOVE (probability 1-Roll: maybe jump to a random slice, weighted by Complexity*anchorWeight(beatPos), else p... | breakAnchorWeight, breakRandf |
| 1239 | `breakHeldPush(int8_t slice, uint8_t variant)` | Live-performance held-key stack (BB Gen's perf_push/perf_release/perf_top): a re-press moves that slice to the top rather than duplicating it, so the most re... |  |
| 1252 | `breakHeldRelease(int8_t slice)` |  |  |
| 1261 | `breakHeldTop(int8_t &slice, uint8_t &variant)` |  |  |

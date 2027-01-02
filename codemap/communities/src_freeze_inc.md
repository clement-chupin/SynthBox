# src/freeze.inc

src/freeze.inc, lines 43-328, 27 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (1)

Called from: [src/freeze_ui.inc](./src_freeze_ui_inc.md) (13), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (8), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `frzBlk(const FrzLoop &f, uint32_t blk, int c)` |  |  |
| 44 | `imaStep(int code, int &pred, int &idx)` |  |  |
| 57 | `imaStep8(int code, int &pred, int &idx)` | 8 bits a sample (the memory allowing): the same law, four times finer and four times faster (up to 8 steps at once). |  |
| 65 | `frzNext(const FrzLoop &f, FrzHead &h, int n)` |  |  |
| 70 | `frzSpan(const FrzLoop &f, const FrzHead &h, int n)` | up to the ADPCM block's or the loop's end |  |
| 75 | `frzPut(FrzLoop &f, FrzHead &h, const q15 (*in)[kBlock], int n)` |  | frzBlk, frzNext, frzSpan, imaStep, imaStep8 |
| 106 | `frzGet(const FrzLoop &f, FrzHead &h, q15 (*out)[kBlock], int n)` |  | frzBlk, frzNext, frzSpan, imaStep, imaStep8 |
| 120 | `frzPlace(const FrzLoop &f, FrzHead &h, uint32_t pos)` | a head at pos: its block's start, then decoded up to it | frzGet |
| 126 | `frzSat(int32_t x)` |  |  |
| 130 | `frzUnit(FrzLoop &f, q15 *const own[][2], int nOwn, const q15 *exL...)` | One unit's block, after every engine: own[]: its sources' blocks (L, R; | frzGet, frzPlace, frzPut, frzSat, load, micros, mixPeakKeep |
| 213 | `frzPage(bool *fromArena)` |  | alloc, heap_caps_get_free_size, heap_caps_malloc, largest_free |
| 229 | `frzRoom()` | the pages that can still be taken (about) | heap_caps_get_free_size, largest_free |
| 242 | `frzFree(FrzLoop &f)` | (g_frzMux held, the audio task no longer on it) | free |
| 249 | `audioFrzState(int u)` |  | load |
| 250 | `audioFrzFail(int u)` |  | load |
| 251 | `audioFrzHeard(int u)` |  | load |
| 252 | `audioFrzKB()` |  |  |
| 253 | `audioFrzCapture(int u, uint32_t frames, bool stereo)` | false: no memory for it, or not now | frzFree, frzPage, frzRoom, load |
| 288 | `frzPost(int u, int c)` |  | load |
| 289 | `audioFrzPlay(int u)` |  | audioFrzState, frzPost |
| 290 | `audioFrzLive(int u)` |  | frzPost |
| 291 | `audioFrzDrop(int u)` |  | frzPost |
| 292 | `audioFrzSeek(int u, uint32_t pos)` |  | frzPost, load |
| 293 | `audioFrzPos(int u, uint32_t *pos, uint32_t *us, uint32_t *len)` |  | load |
| 300 | `audioFrzService()` | loop(): the memory of the loops dropped | frzFree, load |
| 314 | `audioFrzGiveBack()` | Someone needs memory now (a mode's patterns, RACK's graph, an FX's delay): the loops that are ready but not heard are given back at once; | frzFree, load |
| 327 | `audioFrzMemAsked()` |  |  |

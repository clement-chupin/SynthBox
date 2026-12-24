# engine/offline/process.cpp

engine/offline/process.cpp, lines 65-579, 18 functions (vendored: keep changes minimal and marked).

Calls into: [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (22), [engine/sampler/capture.cpp](./engine_sampler_capture_cpp.md) (11), [engine/offline/rfft.cpp](./engine_offline_rfft_cpp.md) (5), [engine/offline/rfft.h](./engine_offline_rfft_h.md) (1)

Called from: [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (3), [simulator/hal/SD.h](./simulator_hal_SD_h.md) (3), [include/img_fit.h](./include_img_fit_h.md) (2), [engine/core/module.h](./engine_core_module_h.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [simulator/hal/U8g2lib.h](./simulator_hal_U8g2lib_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 65 | `Processor::layout(ProcOp op, Processor *p, uint8_t *base, bool with_fast, u...)` | The working memory, part by part (floats first: the caller's memory is 8-byte aligned, every part a multiple of 8 bytes). | take |
| 102 | `Processor::work_bytes(ProcOp op, bool with_fast)` |  | layout |
| 103 | `Processor::fast_bytes(ProcOp op)` |  | layout |
| 107 | `Processor::fetch(FrameReader &r, int64_t start, uint32_t n, q15 *dst)` |  |  |
| 123 | `Processor::slide(FrameReader &r, q15 *dst, int64_t start, uint32_t n)` |  | fetch |
| 143 | `Processor::ws_search()` | The offset (-srch_..srch_) at which seg_ looks most like tgt_, the continuation of the previous window: the normalised correlation over the overlap, on every... |  |
| 163 | `Processor::ws_hop(FrameReader &r)` |  | slide, ws_search |
| 199 | `Processor::load_frame(FrameReader &r, int64_t centre)` | The frame of kN source frames around `centre`, Hann-windowed, as its spectrum in fx_. | fetch, rfft_forward, slide |
| 230 | `Processor::pv_frame(FrameReader &r)` | Frame number ws_k_ - 1 (the first one lies before the file's start, so that the start gets its four overlapping windows): centred on output frame k * N/4 and... | load_frame, rfft_inverse |
| 292 | `Processor::paul_frame(FrameReader &r)` | Paulstretch (Nasca Octavian Paul): frame ws_k_ is centred on output frame k * N/2 and on the source place that belongs to it; | load_frame, rfft_cs, rfft_inverse |
| 318 | `Processor::st_hop(FrameReader &r)` | The next hop of the stretched signal. | paul_frame, pv_frame, ws_hop |
| 329 | `Processor::st_pull(FrameReader &r, q15 *dst, uint32_t n)` |  | st_hop |
| 339 | `Processor::stage1(FrameReader &r, q15 *dst, uint32_t n)` |  | fetch, st_pull |
| 349 | `Processor::rs_fill(FrameReader &r, q15 *dst, uint32_t n)` |  | stage1 |
| 377 | `Processor::begin(const SmpHeader &in, ProcOp op, int32_t amount, int32_t a...)` |  | layout, rfft_table |
| 469 | `Processor::progress()` |  |  |
| 477 | `Processor::source_of(uint32_t o)` |  |  |
| 479 | `Processor::step(FrameReader &r, FrameWriter &w, int chunks)` |  | rs_fill, source_of, st_pull, write |

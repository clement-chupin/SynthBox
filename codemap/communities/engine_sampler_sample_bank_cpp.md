# engine/sampler/sample_bank.cpp

engine/sampler/sample_bank.cpp, lines 49-662, 26 functions (vendored: keep changes minimal and marked).

Calls into: [engine/sampler/smp_format.h](./engine_sampler_smp_format_h.md) (1)

Called from: [src/felucca_host.c](./src_felucca_host_c.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 49 | `SampleBank::init(StorageDevice &dev, Memory &mem)` |  |  |
| 55 | `SampleBank::shutdown()` |  | free, free_heads |
| 67 | `SampleBank::free_heads(SampleSlot &s)` |  | free |
| 79 | `SampleBank::alloc_job()` |  |  |
| 84 | `SampleBank::load(const char *name, int head_ms, uint32_t spare, uint32_t w...)` |  | alloc |
| 103 | `SampleBank::unload(int id)` |  | free_heads |
| 110 | `SampleBank::can_unload(int id)` |  |  |
| 132 | `SampleBank::sample_idle(int id)` |  |  |
| 140 | `SampleBank::set_marks(int id, const uint32_t *frames, int n)` |  | alloc, free, largest_free, sample_idle |
| 245 | `SampleBank::add_instrument()` |  |  |
| 249 | `SampleBank::add_zone(int inst, const Zone &z)` |  |  |
| 254 | `SampleBank::pick(int inst, int note, int vel)` |  |  |
| 265 | `SampleBank::add_stream(Stream *s)` |  |  |
| 268 | `SampleBank::remove_stream(Stream *s)` |  |  |
| 275 | `SampleBank::finish_slot_heads(SampleSlot &s)` |  | free |
| 280 | `SampleBank::complete(const IoDone &d)` |  | alloc, finish_slot_heads, free, largest_free, scan_feed, scan_finish, smp_parse_header |
| 386 | `SampleBank::issue_admin(uint64_t now_us)` |  | alloc_job |
| 427 | `SampleBank::desired_blocks(const StreamSnap &sn, int64_t blk[], int64_t until[])` | The blocks a stream will need, in path order, with the time (in output samples) until each is needed. |  |
| 466 | `SampleBank::issue_streams(uint64_t now_us)` |  | alloc_job, desired_blocks |
| 538 | `SampleBank::zero_near(int id, uint32_t frame, int dir)` |  |  |
| 558 | `SampleBank::scan(int id)` |  |  |
| 564 | `SampleBank::onsets(int id, Onset *out, int max)` |  |  |
| 576 | `SampleBank::scan_feed(const q15 *data, uint32_t frames)` | The detection function: the rise of the log energy from one 256-frame window to the next. |  |
| 600 | `SampleBank::scan_finish()` |  | alloc |
| 618 | `SampleBank::issue_scan(uint64_t now_us)` | One step of the scan when the streams leave room: blocks held in memory (heads) at once, the others read from the card. | alloc, alloc_job, scan_feed, scan_finish |
| 653 | `SampleBank::pump(uint64_t now_us)` |  | complete, issue_admin, issue_scan, issue_streams |

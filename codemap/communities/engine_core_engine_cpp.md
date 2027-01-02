# engine/core/engine.cpp

engine/core/engine.cpp, lines 10-722, 36 functions (vendored: keep changes minimal and marked).

Calls into: [engine/dsp/block.h](./engine_dsp_block_h.md) (10), [engine/dsp/q.h](./engine_dsp_q_h.md) (7), [engine/core/plan.cpp](./engine_core_plan_cpp.md) (6), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [engine/modules/builtin.cpp](./engine_modules_builtin_cpp.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1), [engine/dsp/phase.h](./engine_dsp_phase_h.md) (1)

Called from: [engine/core/module.h](./engine_core_module_h.md) (4), [src/grv_input_in.h](./src_grv_input_in_h.md) (2), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (2), [src/felucca_host.c](./src_felucca_host_c.md) (1), [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10 | `prof_now()` |  |  |
| 13 | `prof_now()` | ns on the desktop |  |
| 19 | `prof_ev(uint32_t addr)` |  |  |
| 36 | `Engine::prof_add(const char *name, uint32_t cycles, uint32_t ev0, uint32_t...)` | (in internal RAM: called after every module and step, ~50 times a block; |  |
| 45 | `Engine::prof_take(ProfEntry *out, int max, uint32_t *blocks)` |  |  |
| 55 | `Engine::init(Memory mem, int nvoices)` |  | clear, register_builtin_modules |
| 79 | `Engine::destroy_rec(Rec &r)` |  | destroy_module, free |
| 89 | `Engine::find_rec(int id, int type, int nv)` |  |  |
| 94 | `Engine::load(const GraphDesc &g, int nvoices)` |  | compile_plan, destroy_rec, find_rec, free_plan, get, reset, set_param |
| 161 | `Engine::free_retired()` |  | free_plan |
| 170 | `Engine::gc()` |  | destroy_rec, free_retired, load |
| 188 | `Engine::shutdown()` |  | destroy_rec, free_plan, free_retired |
| 199 | `Engine::note_on(int note, int velocity127)` |  |  |
| 204 | `Engine::note_off(int note)` |  |  |
| 209 | `Engine::all_notes_off()` |  |  |
| 214 | `Engine::set_param(int node_id, int idx, int32_t value)` |  |  |
| 219 | `Engine::set_edge_depth(int edge, q15 depth)` |  | load |
| 228 | `Engine::set_blob(int node_id, const void *data, size_t bytes)` |  |  |
| 238 | `Engine::alloc_voice(int note, int copy)` |  |  |
| 255 | `Engine::mono_play(int note, q15 velocity)` | Mono: the single voice plays the key on top of the stack. |  |
| 275 | `Engine::mono_remove(int note)` |  |  |
| 281 | `Engine::do_note_on(int note, int velocity127)` |  | alloc_voice, clamp_i32, mono_play, mono_remove |
| 305 | `Engine::do_note_off(int note)` |  | mono_play, mono_remove |
| 318 | `Engine::set_voice_mode(VoiceMode mode, bool legato, int glide_ms, int max_voices...)` |  |  |
| 332 | `Engine::set_transport(int bpm, bool running, bool click)` |  |  |
| 341 | `Engine::seq_setup(const SeqSetup &s)` |  |  |
| 348 | `Engine::seq_record(int skip, bool stop)` |  |  |
| 356 | `Engine::seq_steps(int first, int count, const SeqStep *steps, bool queue)` |  |  |
| 367 | `Engine::pseq_setup(const SeqSetup &s, int node)` |  |  |
| 374 | `Engine::pseq_route(const int8_t *nodes)` |  |  |
| 382 | `Engine::pseq_hits(int first, int count, const PadHit *hits, int total, bool...)` |  |  |
| 395 | `Engine::transport_block(q15 *l, q15 *r)` | The metronome click (a 1.5 kHz sine burst, 3 kHz on beat 1 of the bar, decaying in a few ms, at about -12 dBFS) is added after the master output: the master ... | sat16, sine |
| 421 | `Engine::apply(const Command &c)` |  | chunk, do_note_off, do_note_on, load, record_pass, set_blob, set_param, setup |
| 474 | `Engine::active_voices()` |  |  |
| 484 | `Engine::run(const Plan *pl, int first, int count, int voice, ProcessC...)` | [AUDIO] In internal RAM (SC_HOT), as render() below: both run every block (run() once per voice). | block_clear, block_copy, block_copy_f, block_f_to_q15, block_q15_to_f, get, process, prof_add +2 |
| 606 | `Engine::render(q15 *l, q15 *r)` |  | advance, apply, block_clear, do_note_off, do_note_on, hit, load, reset +6 |

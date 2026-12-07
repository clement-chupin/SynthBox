# engine/core/engine.cpp

engine/core/engine.cpp, lines 10-563, 33 functions (vendored: keep changes minimal and marked).

Calls into: [engine/core/plan.cpp](./engine_core_plan_cpp.md) (6), [engine/dsp/q.h](./engine_dsp_q_h.md) (6), [engine/dsp/block.h](./engine_dsp_block_h.md) (3), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [engine/modules/builtin.cpp](./engine_modules_builtin_cpp.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1), [engine/dsp/phase.h](./engine_dsp_phase_h.md) (1)

Called from: [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (2), [src/felucca_host.c](./src_felucca_host_c.md) (1), [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 10 | `prof_now()` |  |  |
| 13 | `prof_now()` | ns on the desktop |  |
| 20 | `Engine::prof_add(const char *name, uint32_t cycles)` |  |  |
| 26 | `Engine::prof_take(ProfEntry *out, int max, uint32_t *blocks)` |  |  |
| 36 | `Engine::init(Memory mem, int nvoices)` |  | clear, register_builtin_modules |
| 52 | `Engine::destroy_rec(Rec &r)` |  | destroy_module, free |
| 62 | `Engine::find_rec(int id, int type, int nv)` |  |  |
| 67 | `Engine::load(const GraphDesc &g, int nvoices)` |  | compile_plan, destroy_rec, find_rec, free_plan, get, reset, set_param |
| 133 | `Engine::free_retired()` |  | free_plan |
| 142 | `Engine::gc()` |  | destroy_rec, free_retired, load |
| 156 | `Engine::shutdown()` |  | destroy_rec, free_plan, free_retired |
| 168 | `Engine::note_on(int note, int velocity127)` |  |  |
| 173 | `Engine::note_off(int note)` |  |  |
| 178 | `Engine::all_notes_off()` |  |  |
| 183 | `Engine::set_param(int node_id, int idx, int32_t value)` |  |  |
| 188 | `Engine::set_edge_depth(int edge, q15 depth)` |  | load |
| 197 | `Engine::set_blob(int node_id, const void *data, size_t bytes)` |  |  |
| 207 | `Engine::alloc_voice(int note)` |  |  |
| 222 | `Engine::mono_play(int note, q15 velocity)` | Mono: the single voice plays the key on top of the stack. |  |
| 242 | `Engine::mono_remove(int note)` |  |  |
| 248 | `Engine::do_note_on(int note, int velocity127)` |  | alloc_voice, clamp_i32, mono_play, mono_remove |
| 268 | `Engine::do_note_off(int note)` |  | mono_play, mono_remove |
| 281 | `Engine::set_voice_mode(VoiceMode mode, bool legato, int glide_ms)` |  |  |
| 293 | `Engine::set_transport(int bpm, bool running, bool click)` |  |  |
| 302 | `Engine::seq_setup(const SeqSetup &s)` |  |  |
| 309 | `Engine::seq_steps(int first, int count, const SeqStep *steps, bool queue)` |  |  |
| 320 | `Engine::pseq_setup(const SeqSetup &s, int node)` |  |  |
| 327 | `Engine::pseq_hits(int first, int count, const PadHit *hits, int total, bool...)` |  |  |
| 340 | `Engine::transport_block(q15 *l, q15 *r)` | The metronome click (a 1.5 kHz sine burst, 3 kHz on beat 1 of the bar, decaying in a few ms, at about -12 dBFS) is added after the master output: the master ... | sat16, sine |
| 364 | `Engine::apply(const Command &c)` |  | chunk, do_note_off, do_note_on, load, set_blob, set_param, setup |
| 413 | `Engine::active_voices()` |  |  |
| 421 | `Engine::run(const Plan *pl, int first, int count, int voice, ProcessC...)` |  | block_copy, prof_add, prof_now, sat16 |
| 470 | `Engine::render(q15 *l, q15 *r)` |  | advance, apply, block_clear, do_note_off, do_note_on, load, reset, run +5 |

#include "engine/core/engine.h"
#include <cmath>
#include "engine/dsp/block.h"
#include "engine/dsp/phase.h"
#include "engine/modules/builtin.h"

#ifdef ENGINE_PROFILE
#if defined(ARDUINO_ARCH_ESP32)
#include <esp_cpu.h>
static inline uint32_t prof_now() { return esp_cpu_get_cycle_count(); }
#else
#include <chrono>
static inline uint32_t prof_now() { return static_cast<uint32_t>(std::chrono::steady_clock::now().time_since_epoch().count()); }   // ns on the desktop
#endif
#if defined(ARDUINO_ARCH_ESP32) && defined(ENGINE_PROFILE_PMU)
// The core's performance counters PM0 / PM1, read straight from the ERI bus (an inline `rer`: the ESP-IDF eri_read is a call into flash,
// which would add its own cache misses to every module). What they count is set by the board (apps' perf stream, xtensa_perfmon_init).
#include <xtensa-debug-module.h>
static inline uint32_t prof_ev(uint32_t addr) {
    uint32_t v;
    __asm__ __volatile__("rer %0, %1" : "=r"(v) : "r"(addr));
    return v;
}
#define PROF_EV0() prof_ev(ERI_PERFMON_PM0)
#define PROF_EV1() prof_ev(ERI_PERFMON_PM1)
#else
#define PROF_EV0() 0u
#define PROF_EV1() 0u
#endif
#endif

namespace sc {

#ifdef ENGINE_PROFILE
// (in internal RAM: called after every module and step, ~50 times a block; from flash it was most of the profile's "outside")
SC_HOT void Engine::prof_add(const char *name, uint32_t cycles, uint32_t ev0, uint32_t ev1) {
    for (int i = 0; i < prof_n_; i++)
        if (prof_[i].name == name) {                                        // names are string literals: compare the pointers
            prof_[i].cycles += cycles; prof_[i].calls++; prof_[i].ev[0] += ev0; prof_[i].ev[1] += ev1;
            return;
        }
    if (prof_n_ < kProfMax) prof_[prof_n_++] = ProfEntry{name, cycles, 1, {ev0, ev1}};
}

int Engine::prof_take(ProfEntry *out, int max, uint32_t *blocks) {
    const int n = prof_n_ < max ? prof_n_ : max;
    for (int i = 0; i < n; i++) out[i] = prof_[i];
    for (int i = 0; i < prof_n_; i++) prof_[i].cycles = 0, prof_[i].calls = 0, prof_[i].ev[0] = 0, prof_[i].ev[1] = 0;
    *blocks = prof_blocks_;
    prof_blocks_ = 0;
    return n;
}
#endif

bool Engine::init(Memory mem, int nvoices) {
    mem_ = mem;
    nvoices_ = default_nv_ = nvoices < 1 ? 1 : (nvoices > kMaxVoices ? kMaxVoices : nvoices);
    if (!cmd_.attach(mem.bulk ? *mem.bulk : *mem.fast)) return false;    // (the bulk heap: the ring is large and read a few slots a block)
    register_builtin_modules(reg_);
    seq_.clear();
    seq_step_.store(-1, std::memory_order_relaxed);
    seq_where_.store(0, std::memory_order_relaxed);
    seq_taken_.store(0, std::memory_order_relaxed);
    seq_halts_.store(0, std::memory_order_relaxed);
    pseq_.clear();
    pseq_node_ = -1;
    pseq_routed_ = false;
    tr_ = Transport{};                          // the clock stopped at beat 0: an engine started again starts its run on the one
    click_on_ = false;
    click_env_ = 0;
    tr_beat_.store(0, std::memory_order_relaxed);
    tr_run_.store(false, std::memory_order_relaxed);
    pseq_step_.store(-1, std::memory_order_relaxed);
    pseq_taken_.store(0, std::memory_order_relaxed);
    pseq_where_.store(0, std::memory_order_relaxed);
    return true;
}

void Engine::destroy_rec(Rec &r) {
    if (r.inst) {
        for (int v = 0; v < r.nv; v++) destroy_module(*mem_.fast, r.inst[v]);
        if (r.inst != &r.one) mem_.fast->free(r.inst);
        r.inst = nullptr;
        r.one = nullptr;
    }
    r.alive = false;
}

int Engine::find_rec(int id, int type, int nv) const {
    for (int i = 0; i < kMaxRecs; i++) if (rec_[i].alive && rec_[i].id == id && rec_[i].type == type && rec_[i].nv == nv) return i;
    return -1;
}

Err Engine::load(const GraphDesc &g, int nvoices) {
    const int nv = nvoices <= 0 ? default_nv_ : (nvoices > kMaxVoices ? kMaxVoices : nvoices);
    Plan *pl = nullptr;
    Err e = compile_plan(g, reg_, *mem_.fast, nv, &pl, mem_.bulk);      // (the compiler's working tables in the bulk heap)
    if (e != Err::Ok) return e;

    bool created[kMaxRecs] = {};
    auto rollback = [&]() {
        for (int i = 0; i < kMaxRecs; i++) if (created[i]) destroy_rec(rec_[i]);
        free_plan(pl);
    };

    // instances that already exist keep running: their new parameter values are applied by the audio thread at the swap
    int n_updates = 0;
    for (int i = 0; i < g.n_nodes; i++) {
        const ModuleInfo &info = *reg_.get(g.node[i].type)->info;
        const int count = info.scope == Scope::Voice ? nv : 1;
        if (find_rec(g.node[i].id, g.node[i].type, count) < 0) continue;      // (a node whose voice count changed is created anew, not updated)
        n_updates += info.n_param * count;
    }
    if (n_updates > 0) {
        pl->updates = pl->heap->alloc_array<ParamUpdate>(static_cast<size_t>(n_updates));
        if (!pl->updates) { rollback(); return Err::NoMem; }
    }

    for (int i = 0; i < g.n_nodes; i++) {
        const NodeDesc &nd = g.node[i];
        const ModuleType *t = reg_.get(nd.type);
        const ModuleInfo &info = *t->info;
        const int count = info.scope == Scope::Voice ? nv : 1;
        int ri = find_rec(nd.id, nd.type, count);
        bool fresh = ri < 0;
        if (fresh) {
            for (int k = 0; k < kMaxRecs && ri < 0; k++) if (!rec_[k].alive) ri = k;
            if (ri < 0) { rollback(); return Err::TooBig; }
            Rec &r = rec_[ri];
            r = Rec{};
            r.alive = true; r.id = nd.id; r.type = nd.type; r.nv = static_cast<uint8_t>(count);
            created[ri] = true;
            r.inst = count == 1 ? &r.one : mem_.fast->alloc_array<Module *>(static_cast<size_t>(count));
            if (!r.inst) { rollback(); return Err::NoMem; }
            for (int v = 0; v < count; v++) r.inst[v] = nullptr;
            for (int v = 0; v < count; v++) {
                r.inst[v] = t->create(mem_);
                if (!r.inst[v]) { rollback(); return Err::NoMem; }
            }
        }
        Rec &r = rec_[ri];
        for (int v = 0; v < count; v++) {
            if (fresh) {                                     // not visible to the audio thread yet: configure directly
                for (int p = 0; p < info.n_param; p++) r.inst[v]->set_param(p, nd.param[p]);
                r.inst[v]->reset();
            } else {
                for (int p = 0; p < info.n_param; p++) pl->updates[pl->n_updates++] = ParamUpdate{r.inst[v], static_cast<uint8_t>(p), nd.param[p]};
            }
            pl->inst(i, v) = r.inst[v];
        }
        pl->rec[i] = ri;
        if (nd.type == T_MASTER_OUT) pl->has_master = true;
    }

    Plan *old = pending_.exchange(pl, std::memory_order_acq_rel);
    gc_want_.store(true, std::memory_order_release);
    free_plan(old);             // a plan that was published but never rendered (its fresh instances stay recorded: gc() or the next load reuse them)
    return Err::Ok;
}

void Engine::free_retired() {
    Plan *p = retired_.exchange(nullptr, std::memory_order_acq_rel);             // take the whole stack; the audio thread keeps pushing onto a fresh one
    while (p) {
        Plan *next = p->next_retired;
        free_plan(p);
        p = next;
    }
}

bool Engine::gc() {
    // GrvEP-fusion: GrvEP calls it at every block of the audio thread (~10 us an engine on the board with nothing to free)
    if (!gc_want_.exchange(false, std::memory_order_acq_rel)) return true;
    auto later = [this]() { gc_want_.store(true, std::memory_order_release); return false; };
    // The audio thread switches plans between swap_seq_ increments (odd = in progress): read both plans consistently or try later.
    const uint32_t s1 = swap_seq_.load(std::memory_order_acquire);
    if (s1 & 1u) return later();
    const Plan *plans[2] = {active_.load(std::memory_order_acquire), pending_.load(std::memory_order_acquire)};
    if (swap_seq_.load(std::memory_order_acquire) != s1) return later();

    free_retired();
    bool used[kMaxRecs] = {};
    for (const Plan *pl : plans)
        if (pl) for (int i = 0; i < pl->n_nodes; i++) used[pl->rec[i]] = true;
    for (int i = 0; i < kMaxRecs; i++) if (rec_[i].alive && !used[i]) destroy_rec(rec_[i]);
    return true;
}

void Engine::shutdown() {
    free_plan(pending_.exchange(nullptr));
    free_plan(active_.exchange(nullptr));
    free_retired();
    for (auto &r : rec_) if (r.alive) destroy_rec(r);
    for (auto &v : voices_) v = VoiceState{};
    if (mem_.fast) cmd_.detach(mem_.bulk ? *mem_.bulk : *mem_.fast);    // (init() takes it again)
}

/* ---------------- control side: post commands ---------------- */

bool Engine::note_on(int note, int velocity127) {
    Command c;
    c.type = Cmd::NoteOn; c.note = static_cast<uint8_t>(note); c.value = velocity127;
    return cmd_.push(c);
}
bool Engine::note_off(int note) {
    Command c;
    c.type = Cmd::NoteOff; c.note = static_cast<uint8_t>(note);
    return cmd_.push(c);
}
bool Engine::all_notes_off() {
    Command c;
    c.type = Cmd::AllNotesOff;
    return cmd_.push(c);
}
bool Engine::set_param(int node_id, int idx, int32_t value) {
    Command c;
    c.type = Cmd::SetParam; c.node = static_cast<uint8_t>(node_id); c.idx = static_cast<uint8_t>(idx); c.value = value;
    return cmd_.push(c);
}
bool Engine::set_edge_depth(int edge, q15 depth) {
    // the newest plan: a loaded one the audio thread has not switched to yet is the one the command will reach (commands run after the swap)
    const Plan *pl = pending_.load(std::memory_order_acquire);
    if (!pl) pl = active_.load(std::memory_order_acquire);
    if (!pl || edge < 0 || edge >= kMaxEdges || pl->edge_step[edge] == 255 || depth == kUnity) return false;
    Command c;
    c.type = Cmd::SetDepth; c.node = static_cast<uint8_t>(edge); c.value = depth;
    return cmd_.push(c);
}
bool Engine::set_blob(int node_id, const void *data, size_t bytes) {
    if (bytes > static_cast<size_t>(kCmdBlobMax)) return false;
    Command c;
    c.type = Cmd::SetBlob; c.node = static_cast<uint8_t>(node_id); c.size = static_cast<uint16_t>(bytes);
    std::memcpy(c.blob, data, bytes);
    return cmd_.push(c);
}

/* ---------------- voices (audio thread) ---------------- */

int Engine::alloc_voice(int note, int copy) {
    int best = -1;
    const int n = voice_cap_ > 0 && voice_cap_ < nvoices_ ? voice_cap_ : nvoices_;     // (a synth's own voice count)
    for (int v = 0; v < n; v++)                                         // same note (and copy): retrigger that voice
        if (voices_[v].active && voices_[v].note == note && voices_[v].copy == copy) return v;
    for (int v = 0; v < n; v++) if (!voices_[v].active) return v;
    // (a copy never steals one of its own key's copies started with it)
    auto mine = [&](int v) { return copy > 0 && voices_[v].started && voices_[v].note == note && voices_[v].copy < copy; };
    for (int v = 0; v < n; v++)                                         // steal: longest-released, else oldest
        if (!voices_[v].gate && !mine(v) && (best < 0 || voices_[v].release_age > voices_[best].release_age)) best = v;
    if (best >= 0) return best;
    for (int v = 0; v < n; v++) if (!mine(v) && (best < 0 || voices_[v].age > voices_[best].age)) best = v;
    return best < 0 ? 0 : best;
}

// Mono: the single voice plays the key on top of the stack. With legato (and a key already held) only the pitch changes: the envelopes and the
// other module state keep running. Otherwise the voice restarts, and with a glide it slides from the pitch it has now (also during the release tail).
void Engine::mono_play(int note, q15 velocity) {
    VoiceState &s = voices_[0];
    if (s.active && s.gate && legato_) {
        s.note = note;
        s.target_pitch = note * 256;
        s.velocity = velocity;
        if (glide_k_ == 0) s.pitch = s.target_pitch;
        return;
    }
    const int32_t from = s.active && glide_k_ > 0 ? s.pitch : note * 256;
    s = VoiceState{};
    s.note = note;
    s.pitch = from;
    s.target_pitch = note * 256;
    s.velocity = velocity;
    s.gate = true;
    s.started = true;
    s.active = true;
}

void Engine::mono_remove(int note) {
    int k = 0;
    for (int i = 0; i < stack_n_; i++) if (stack_[i] != note) stack_[k++] = stack_[i];
    stack_n_ = k;
}

void Engine::do_note_on(int note, int velocity127) {
    const q15 vel = static_cast<q15>(clamp_i32(velocity127, 1, 127) * 32767 / 127);
    if (mode_ == VoiceMode::Mono) {
        mono_remove(note);                                              // a key pressed again moves to the top
        if (stack_n_ == kMonoStack) { for (int i = 1; i < kMonoStack; i++) stack_[i - 1] = stack_[i]; stack_n_--; }
        stack_[stack_n_++] = static_cast<uint8_t>(note);
        mono_play(note, vel);
        return;
    }
    const int n = voice_cap_ > 0 && voice_cap_ < nvoices_ ? voice_cap_ : nvoices_;
    const int copies = copies_ < n ? copies_ : n;
    for (int c = 0; c < copies; c++) {
        VoiceState &s = voices_[alloc_voice(note, c)];
        s = VoiceState{};
        s.note = note;
        s.pitch = s.target_pitch = note * 256;
        s.velocity = vel;
        s.gate = true;
        s.started = true;
        s.active = true;
        s.copy = static_cast<uint8_t>(c);
    }
}

void Engine::do_note_off(int note) {
    if (mode_ == VoiceMode::Mono) {
        mono_remove(note);
        VoiceState &s = voices_[0];
        if (!s.active || !s.gate) return;
        if (stack_n_ == 0) { s.gate = false; return; }                 // the last key went up: release
        if (s.note == note) mono_play(stack_[stack_n_ - 1], s.velocity);   // the sounding key went up while others are held: back to the one below
        return;
    }
    for (int v = 0; v < nvoices_; v++)
        if (voices_[v].active && voices_[v].gate && voices_[v].note == note) voices_[v].gate = false;
}

bool Engine::set_voice_mode(VoiceMode mode, bool legato, int glide_ms, int max_voices, int copies) {
    Command c;
    c.type = Cmd::VoiceMode;
    c.node = static_cast<uint8_t>(mode);
    c.idx = legato ? 1 : 0;
    c.size = static_cast<uint16_t>(copies < 1 ? 1 : (copies > kMaxCopies ? kMaxCopies : copies));
    c.note = static_cast<uint8_t>(max_voices < 0 ? 0 : (max_voices > kMaxVoices ? kMaxVoices : max_voices));
    // the fraction of the remaining distance covered per block, for a time constant of glide_ms: 1 - exp(-block_ms / glide_ms)
    const float block_ms = 1000.0f * kBlock / static_cast<float>(kSampleRate);
    c.value = glide_ms <= 0 ? 0 : static_cast<int32_t>(std::lroundf(-32767.0f * std::expm1f(-block_ms / static_cast<float>(glide_ms))));
    if (glide_ms > 0 && c.value < 1) c.value = 1;
    return cmd_.push(c);
}

bool Engine::set_transport(int bpm, bool running, bool click) {
    Command c;
    c.type = Cmd::Transport;
    c.node = running ? 1 : 0;
    c.idx = click ? 1 : 0;
    c.value = bpm < 20 ? 20 : bpm > 400 ? 400 : bpm;
    return cmd_.push(c);
}

bool Engine::seq_setup(const SeqSetup &s) {
    Command c;
    c.type = Cmd::SeqSetup; c.size = sizeof s;
    std::memcpy(c.blob, &s, sizeof s);
    return cmd_.push(c);
}

bool Engine::seq_record(int skip, bool stop) {
    Command c;
    c.type = Cmd::SeqRecord;
    c.value = skip < 0 ? -1 : skip;
    c.idx = stop ? 1 : 0;
    return cmd_.push(c);
}

bool Engine::seq_steps(int first, int count, const SeqStep *steps, bool queue) {
    if (first < 0 || count < 1 || count > kSeqChunk || first + count > kSeqSteps) return false;
    SeqChunk k;
    k.first = static_cast<uint8_t>(first); k.count = static_cast<uint8_t>(count); k.queue = queue ? 1 : 0;
    for (int i = 0; i < count; i++) k.step[i] = steps[i];
    Command c;
    c.type = Cmd::SeqSteps; c.size = sizeof k;
    std::memcpy(c.blob, &k, sizeof k);
    return cmd_.push(c);
}

bool Engine::pseq_setup(const SeqSetup &s, int node) {
    Command c;
    c.type = Cmd::PadSeqSetup; c.node = static_cast<uint8_t>(node); c.size = sizeof s;
    std::memcpy(c.blob, &s, sizeof s);
    return cmd_.push(c);
}

bool Engine::pseq_route(const int8_t *nodes) {
    Command c;
    c.type = Cmd::PadSeqRoute;
    c.size = nodes ? kPadSeqGroups : 0;
    if (nodes) std::memcpy(c.blob, nodes, kPadSeqGroups);
    return cmd_.push(c);
}

bool Engine::pseq_hits(int first, int count, const PadHit *hits, int total, bool queue) {
    if (first < 0 || count < 0 || count > kPadSeqChunk || first + count > kPadSeqHits || total > kPadSeqHits) return false;
    PadHitChunk k;
    k.first = static_cast<uint8_t>(first); k.count = static_cast<uint8_t>(count); k.total = static_cast<uint8_t>(total); k.queue = queue ? 1 : 0;
    for (int i = 0; i < count; i++) k.hit[i] = hits[i];
    Command c;
    c.type = Cmd::PadSeqHits; c.size = sizeof k;
    std::memcpy(c.blob, &k, sizeof k);
    return cmd_.push(c);
}

// The metronome click (a 1.5 kHz sine burst, 3 kHz on beat 1 of the bar, decaying in a few ms, at about -12 dBFS) is added after the
// master output: the master volume does not change it. Then the position moves by the block.
SC_HOT_X void Engine::transport_block(q15 *l, q15 *r) {   // (every block: in internal RAM)
    if (tr_.running && click_on_) {
        const uint64_t next = (tr_.beat_q32 + 0xFFFFFFFFull) & ~0xFFFFFFFFull;    // the first beat at or after the block start
        const int k = tr_.sample_at(next, kBlock);
        for (int i = 0; i < kBlock; i++) {
            if (i == k) {
                const bool bar = ((next >> 32) & 3) == 0;
                // (3000 Hz on the bar, 1500 Hz on the beats; GrvEP-fusion: the rate is a variable, an integer division on the beat)
                const uint32_t kBarInc = static_cast<uint32_t>(12884901888000ull / static_cast<uint64_t>(kSampleRate));
                click_inc_ = bar ? kBarInc : kBarInc / 2;
                click_ph_ = 0;
                click_env_ = 8192;
            }
            if (click_env_ <= 0) continue;
            const int32_t s = (static_cast<int32_t>(sine(click_ph_)) * click_env_) >> 15;
            click_ph_ += click_inc_;
            click_env_ -= (click_env_ >> 7) + 1;
            l[i] = sat16(l[i] + s);
            r[i] = sat16(r[i] + s);
        }
    }
    if (tr_.running) tr_.beat_q32 += tr_.inc_q32 * kBlock;
    tr_beat_.store(tr_.beat_q32, std::memory_order_relaxed);
    tr_run_.store(tr_.running, std::memory_order_relaxed);
}

void Engine::apply(const Command &c) {
    switch (c.type) {
    case Cmd::Transport:
        if (c.node && !tr_.running) { tr_.beat_q32 = 0; seq_.rewind(); pseq_.rewind(); }   // a start: bar 1, beat 1 (the sequencers' first step)
        tr_.running = c.node != 0;
        tr_.bpm = c.value;
        tr_.inc_q32 = (static_cast<uint64_t>(c.value) << 32) / (60ull * static_cast<uint64_t>(kSampleRate));
        click_on_ = c.idx != 0;
        if (!click_on_) click_env_ = 0;
        break;
    case Cmd::SeqSetup: { SeqSetup s; std::memcpy(&s, c.blob, sizeof s); seq_.setup(s); break; }
    case Cmd::SeqSteps: { SeqChunk k; std::memcpy(&k, c.blob, sizeof k); seq_.chunk(k); break; }
    case Cmd::SeqRecord: seq_.record_pass(c.value, c.idx != 0); break;
    case Cmd::PadSeqSetup: { SeqSetup s; std::memcpy(&s, c.blob, sizeof s); pseq_.setup(s); pseq_node_ = c.node; break; }
    case Cmd::PadSeqHits: { PadHitChunk k; std::memcpy(&k, c.blob, sizeof k); pseq_.chunk(k); break; }
    case Cmd::PadSeqRoute: pseq_routed_ = c.size == kPadSeqGroups; if (pseq_routed_) std::memcpy(pseq_route_, c.blob, kPadSeqGroups); break;
    case Cmd::NoteOn: do_note_on(c.note, c.value); break;
    case Cmd::NoteOff: do_note_off(c.note); break;
    case Cmd::AllNotesOff: for (auto &v : voices_) v = VoiceState{}; stack_n_ = 0; break;
    case Cmd::VoiceMode:
        mode_ = c.node == static_cast<uint8_t>(VoiceMode::Mono) ? VoiceMode::Mono : VoiceMode::Poly;
        legato_ = c.idx != 0;
        glide_k_ = c.value;
        voice_cap_ = c.note;
        copies_ = c.size >= 1 && c.size <= kMaxCopies ? c.size : 1;
        stack_n_ = 0;
        break;
    case Cmd::SetParam:
    case Cmd::SetBlob: {
        const Plan *pl = active_.load(std::memory_order_acquire);
        if (!pl) break;
        for (int n = 0; n < pl->n_nodes; n++) {
            if (pl->node_id[n] != c.node) continue;
            const int count = pl->node_scope[n] == Scope::Voice ? pl->nvoices : 1;
            for (int v = 0; v < count; v++) {
                Module *m = pl->inst(n, v);
                if (!m) continue;
                if (c.type == Cmd::SetParam) m->set_param(c.idx, c.value);
                else m->set_blob(c.blob, c.size);
            }
            break;
        }
        break;
    }
    case Cmd::SetDepth: {
        Plan *pl = active_.load(std::memory_order_acquire);
        if (pl && pl->edge_step[c.node] != 255) pl->steps[pl->edge_step[c.node]].gain[pl->edge_slot[c.node]] = static_cast<q15>(c.value);
        break;
    }
    default: break;
    }
}

int Engine::active_voices() const {
    int n = 0;
    for (int v = 0; v < nvoices_; v++) n += voices_[v].active;
    return n;
}

/* ---------------- audio ---------------- */

// [AUDIO] In internal RAM (SC_HOT), as render() below: both run every block (run() once per voice). From flash they went through the
// cache the PSRAM data shares, and any change to them moved the Reverb's and the Delay's cycles by a few % (measured 2026-11-15, ADR-050).
SC_HOT_X void Engine::run(const Plan *pl, int first, int count, int voice, ProcessCtx &ctx) {
    // A voice's delayed-cable buffers: voice 0's moved by the voice's region, in bytes (the buffers are of either type, plan.h)
    const int stride = pl->fbv_stride;
    const char *fb0 = reinterpret_cast<const char *>(pl->fbv), *fb1 = reinterpret_cast<const char *>(pl->fbv + (stride ? stride * pl->nvoices : 0));
    const ptrdiff_t shift = static_cast<ptrdiff_t>(voice) * stride * static_cast<ptrdiff_t>(sizeof(float));
    auto rel = [&](const q15 *p) -> const q15 * {
        const char *b = reinterpret_cast<const char *>(p);
        return (b >= fb0 && b < fb1) ? reinterpret_cast<const q15 *>(b + shift) : p;
    };

    for (int i = first; i < first + count; i++) {
        const Step &s = pl->steps[i];
        const bool move = s.fb && voice > 0;
#ifdef ENGINE_PROFILE
        // the steps between the modules, timed by kind (a module times itself below): what the profile's "outside" holds
        static const char *const kStepName[] = {"(module)", "(mix)", "(copy)", "(mix f)", "(copy f)", "(to float)", "(to q15)"};
        const bool step_timed = s.kind != StepKind::Module;
        const uint32_t step_t0 = step_timed ? prof_now() : 0;
#endif
        switch (s.kind) {
        case StepKind::Module: {
            Module *m = pl->inst(s.node, voice > 0 ? voice : 0);
#ifdef ENGINE_PROFILE
            const uint32_t e0 = PROF_EV0(), e1 = PROF_EV1();
            const uint32_t t0 = prof_now();
#endif
            if (!move && !s.dyn_nodes) {
                m->process(ctx, s.p);
            } else {
                Ports p = s.p;
                if (move) {
                    for (auto &x : p.in) x = rel(x);
                    for (auto &x : p.mod) x = rel(x);
                }
                if (s.dyn_nodes && !(dyn_fast_ & s.dyn_nodes)) {   // (ADR-050: the LFOs feeding it were slow in this block)
                    p.mod_slow = static_cast<uint16_t>(p.mod_slow | s.mod_dyn);
                    p.in_slow = static_cast<uint8_t>(p.in_slow | s.in_dyn);
                }
                m->process(ctx, p);
            }
#ifdef ENGINE_PROFILE
            // (the time taken before info() is called: the order of a call's arguments is not fixed, and info() is a virtual call into
            // flash, through the cache: inside the window it added a build-dependent cost to every module)
            const uint32_t dt = prof_now() - t0;
            const uint32_t d0 = PROF_EV0() - e0, d1 = PROF_EV1() - e1;
            const ModuleType *mt = reg_.get(pl->node_type[s.node]);              // (the name from the registry: info() is a virtual call into flash)
            prof_add(mt ? mt->info->name : m->info().name, dt, d0, d1);
#endif
            if (s.dyn_src) {
                const uint64_t bit = 1ull << s.node;
                dyn_fast_ = m->fast_out() ? dyn_fast_ | bit : dyn_fast_ & ~bit;
            }
            break;
        }
        case StepKind::Mix: {
            q15 *dst = move ? const_cast<q15 *>(rel(s.dst)) : s.dst;
            // (the same sums as clearing an accumulator and adding every source: the first source that plays starts it, and a single
            // one goes straight to the output; a muted source, gain 0, adds nothing: a modulating oscillator with Mute on)
            int first = 0;
            while (first < s.n && s.gain[first] == 0) first++;
            int more = 0;
            for (int k = first + 1; k < s.n; k++) more += s.gain[k] != 0;
            if (first == s.n) { block_clear(dst); break; }
            const q15 *src0 = move ? rel(s.src[first]) : s.src[first];
            const int32_t g0 = s.gain[first];
            if (!more) {
                if (g0 == kUnity) block_copy(dst, src0);
                else for (int j = 0; j < kBlock; j++) dst[j] = sat16((src0[j] * g0 + (1 << 14)) >> 15);
                break;
            }
            int32_t acc[kBlock];
            if (g0 == kUnity) for (int j = 0; j < kBlock; j++) acc[j] = src0[j];
            else for (int j = 0; j < kBlock; j++) acc[j] = (src0[j] * g0 + (1 << 14)) >> 15;
            for (int k = first + 1; k < s.n; k++) {
                if (s.gain[k] == 0) continue;
                const q15 *src = move ? rel(s.src[k]) : s.src[k];
                if (s.gain[k] == kUnity) for (int j = 0; j < kBlock; j++) acc[j] += src[j];
                else for (int j = 0; j < kBlock; j++) acc[j] += (src[j] * s.gain[k] + (1 << 14)) >> 15;
            }
            for (int j = 0; j < kBlock; j++) dst[j] = sat16(acc[j]);
            break;
        }
        case StepKind::Copy: {
            q15 *dst = move ? const_cast<q15 *>(rel(s.dst)) : s.dst;
            block_copy(dst, s.src[0]);
            break;
        }
        // ADR-050 step 2: float blocks, and the conversions where a cable joins the two types (plan.h)
        case StepKind::MixF: {
            float *dst = reinterpret_cast<float *>(move ? const_cast<q15 *>(rel(s.dst)) : s.dst);
            float acc[kBlock] = {};
            for (int k = 0; k < s.n; k++) {
                if (s.gain[k] == 0) continue;
                const float *src = reinterpret_cast<const float *>(move ? rel(s.src[k]) : s.src[k]);
                const float gk = s.gain[k] == kUnity ? 1.0f : static_cast<float>(s.gain[k]) * kQ15ToF;
                for (int j = 0; j < kBlock; j++) acc[j] += src[j] * gk;
            }
            for (int j = 0; j < kBlock; j++) dst[j] = acc[j];
            break;
        }
        case StepKind::CopyF: {
            float *dst = reinterpret_cast<float *>(move ? const_cast<q15 *>(rel(s.dst)) : s.dst);
            block_copy_f(dst, s.fsrc[0]);
            break;
        }
        case StepKind::ToF: {
            float *dst = reinterpret_cast<float *>(move ? const_cast<q15 *>(rel(s.dst)) : s.dst);
            block_q15_to_f(dst, move ? rel(s.src[0]) : s.src[0]);
            break;
        }
        case StepKind::ToQ: {
            q15 *dst = move ? const_cast<q15 *>(rel(s.dst)) : s.dst;
            block_f_to_q15(dst, reinterpret_cast<const float *>(move ? rel(s.src[0]) : s.src[0]));
            break;
        }
        }
#ifdef ENGINE_PROFILE
        if (step_timed) prof_add(kStepName[static_cast<int>(s.kind)], prof_now() - step_t0, 0, 0);
#endif
    }
}

SC_HOT_X void Engine::render(q15 *l, q15 *r) {
    if (pending_.load(std::memory_order_acquire)) {
        swap_seq_.fetch_add(1, std::memory_order_acq_rel);                       // odd: gc() must not look at the plans now
        if (Plan *np = pending_.exchange(nullptr, std::memory_order_acq_rel)) {
            for (int k = 0; k < np->n_updates; k++) np->updates[k].m->set_param(np->updates[k].idx, np->updates[k].value);
            if (np->nvoices != nvoices_) {                                       // another voice count: the voices of the old plan are not the new plan's
                for (auto &v : voices_) v = VoiceState{};
                stack_n_ = 0;
                nvoices_ = np->nvoices;
            }
            Plan *prev = active_.exchange(np, std::memory_order_acq_rel);
            if (prev) {                                                          // hand the old plan to gc(): push on the retired stack (only this thread pushes)
                prev->next_retired = retired_.load(std::memory_order_relaxed);
                while (!retired_.compare_exchange_weak(prev->next_retired, prev, std::memory_order_release, std::memory_order_relaxed)) {}
            }
            gc_want_.store(true, std::memory_order_release);
        }
        swap_seq_.fetch_add(1, std::memory_order_acq_rel);
    }
    Command c;
    while (cmd_.pop(c)) apply(c);
    {                                                                            // the step sequencer: its notes of this block, like played ones
        SeqEvent ev[kSeqEvents];
        const int n = seq_.advance(tr_, kBlock, ev, kSeqEvents);
        for (int i = 0; i < n; i++) { if (ev[i].on) do_note_on(ev[i].note, ev[i].vel); else do_note_off(ev[i].note); }
        seq_step_.store(seq_.step(), std::memory_order_relaxed);
        seq_taken_.store(seq_.taken(), std::memory_order_relaxed);
        seq_halts_.store(seq_.halts(), std::memory_order_relaxed);
        seq_where_.store(seq_.step() < 0 ? 0 : (1ull << 63) | (static_cast<uint64_t>(seq_.count()) << 16) |
                         (static_cast<uint64_t>(seq_.step()) << 8) | (seq_.frac() >> 8), std::memory_order_relaxed);
    }

    {                                                                            // the pads' sequencer: its pushes of this block, to the Pads module
        PadSeqEvent ev[kPadSeqEvents];
        const int n = pseq_.advance(tr_, kBlock, ev, kPadSeqEvents);
        const Plan *pp = n ? active_.load(std::memory_order_acquire) : nullptr;
        if (pseq_routed_) {                                                      // a group per module: the hits to Module::hit
            Module *to[kPadSeqGroups] = {};
            for (int k = 0; pp && k < pp->n_nodes; k++)
                for (int g = 0; g < kPadSeqGroups; g++)
                    if (pseq_route_[g] >= 0 && pp->node_id[k] == pseq_route_[g]) to[g] = pp->inst(k, 0);
            for (int i = 0; pp && i < n; i++) {
                Module *const m = to[(ev[i].pad / 8) % kPadSeqGroups];
                if (m) m->hit(ev[i].pad % 8, ev[i].level, ev[i].release != 0);
            }
        } else {
            Module *pads = nullptr;
            for (int k = 0; pp && k < pp->n_nodes && !pads; k++) if (pp->node_id[k] == pseq_node_) pads = pp->inst(k, 0);
            if (pads && std::strcmp(pads->info().name, "Pads") != 0) pads = nullptr;     // (another graph was loaded since: that id is not the pads player)
            for (int i = 0; pads && i < n; i++) pads->set_blob(&ev[i], sizeof ev[i]);
        }
        const int st = pseq_.step();
        pseq_step_.store(st, std::memory_order_relaxed);
        pseq_taken_.store(pseq_.taken(), std::memory_order_relaxed);
        pseq_where_.store(st < 0 ? 0 : (1ull << 63) | (static_cast<uint64_t>(pseq_.count()) << 16) | (static_cast<uint64_t>(st) << 8) | (pseq_.frac() >> 8),
                          std::memory_order_relaxed);
    }

    block_clear(l);
    block_clear(r);
    // (only the left buses: every right one starts as a copy of its left one, ProcessCtx::bus_mono)
    for (int i = 0; i < kBlock; i++) { bus_l_[i] = 0; bus2_l_[i] = 0; }
    for (int b = 0; b < kSendBuses; b++) for (int i = 0; i < kBlock; i++) send_l_[b][i] = 0;
    bus_mono_ = static_cast<uint8_t>((1u << (2 + kSendBuses)) - 1);
    const uint64_t t = time_.fetch_add(1, std::memory_order_relaxed) + 1;
#ifdef ENGINE_PROFILE
    prof_blocks_++;
#endif
    const Plan *pl = active_.load(std::memory_order_acquire);
    if (!pl) { transport_block(l, r); return; }

    if (mode_ == VoiceMode::Mono && glide_k_ > 0) {                              // the glide: a fraction of the remaining distance per block
        VoiceState &g = voices_[0];
        if (g.active && g.pitch != g.target_pitch) {
            const int32_t d = g.target_pitch - g.pitch;
            int32_t step = static_cast<int32_t>((static_cast<int64_t>(d) * glide_k_) >> 15);
            if (step == 0) step = d > 0 ? 1 : -1;
            g.pitch += step;
        }
    }
    ProcessCtx ctx{kBlock, t, nullptr, bus_l_, bus_r_, l, r};
    ctx.bus2_l = bus2_l_; ctx.bus2_r = bus2_r_;
    for (int b = 0; b < kSendBuses; b++) { ctx.send_l[b] = send_l_[b]; ctx.send_r[b] = send_r_[b]; }
    ctx.bus_mono = &bus_mono_;
    ctx.transport = &tr_;
    ctx.silence = pl->silence;
    ctx.fsilence = pl->fsilence;
    ctx.seq = &seq_.pos();
    ctx.voices = voices_;
    ctx.nvoices = nvoices_;
    for (int v = 0; v < nvoices_; v++) ctx.keys_held += voices_[v].active && voices_[v].gate;
    run(pl, 0, pl->n_pre, -1, ctx);
    for (int v = 0; v < nvoices_; v++) {
        VoiceState &vs = voices_[v];
        if (!vs.active) continue;
        if (vs.started) {
            for (int n = 0; n < pl->n_nodes; n++)
                if (pl->node_scope[n] == Scope::Voice && pl->inst(n, v)) pl->inst(n, v)->reset();
        }
        ctx.voice = &vs;
        run(pl, pl->n_pre, pl->n_voice, v, ctx);
        vs.started = false;
        vs.age++;
        if (!vs.gate) vs.release_age++;
        if (vs.done) vs = VoiceState{};
    }
    ctx.voice = nullptr;
    run(pl, pl->n_pre + pl->n_voice, pl->n_post, -1, ctx);
    if (!pl->has_master) {
        const int32_t *br = (bus_mono_ & 1u) ? bus_l_ : bus_r_;
        for (int i = 0; i < kBlock; i++) { l[i] = sat16(bus_l_[i]); r[i] = sat16(br[i]); }
    }
    transport_block(l, r);
}

}  // namespace sc

// The device's audio input in RACK's graph (2026-12-15, the owner: "Dans rack, je voudrai ajouter un module Input, qui est l'entrée audio du
// synthé"). GrvEP's own module, registered into the RACK engine by audio_engine.cpp (no change to the vendored engine), as ExtIn
// (grv_ext_in.h) for FM1: it plays the input (audioInputBlock()'s processed samples, MICRO's path: the codec's input / PGA set by the
// module's In / Gain, no gate, no monitor) on both outputs, scaled by its level (Q14: 16384 = x1, up to x2). The input arrives once per
// output block (64 frames), the engine renders 32 at a time: a small ring between them, the reader kept one engine block behind the
// writer (it jumps back there when the rack was not rendered, or the two clocks drifted).
#pragma once
#include <atomic>
#include "engine/core/module.h"

namespace grv {
using namespace sc;

enum { INP_LEVEL, INP_N };
constexpr int T_GRV_INPUT = 123;                 // (clear of the engine's ids, ExtIn's 121 and the exciter's 122; rack_graph.cpp names it too)
constexpr uint32_t kInRing = 512;                // a power of two (internal RAM: 1 KB)
inline int16_t g_grvInRing[kInRing] = {};
inline std::atomic<uint32_t> g_grvInW{0};        // written by audioInputBlock() (the audio task), read by the module (the same task on the board)
inline void grvInputPush(const int16_t *s, int n) {
    uint32_t w = g_grvInW.load(std::memory_order_relaxed);
    for (int i = 0; i < n; i++) g_grvInRing[(w + (uint32_t)i) & (kInRing - 1)] = s[i];
    g_grvInW.store(w + (uint32_t)n, std::memory_order_release);
}

class InputIn : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Input", Scope::Global, 0, 2, INP_N, false, {}, {"L", "R"}, {{"level", 16384, 0, 32767}}};
        return i;
    }
    bool init(Memory &) override { return true; }
    void reset() override { r_ = g_grvInW.load(std::memory_order_acquire) - (uint32_t)kBlock; }
    void set_param(int idx, int32_t v) override { if (idx == INP_LEVEL) lvl_ = v; }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const uint32_t w = g_grvInW.load(std::memory_order_acquire);
        const int n = ctx.frames < kBlock ? ctx.frames : kBlock;
        uint32_t avail = w - r_;
        if (avail < (uint32_t)n || avail > 4u * kBlock + 128u) { r_ = w - (uint32_t)(2 * kBlock); avail = 2 * kBlock; }   // (resynchronised)
        for (int i = 0; i < n; i++) {
            int32_t v = ((int32_t)g_grvInRing[(r_ + (uint32_t)i) & (kInRing - 1)] * lvl_) >> 14;
            v = v > 32767 ? 32767 : (v < -32768 ? -32768 : v);
            p.out[0][i] = (q15)v; p.out[1][i] = (q15)v;
        }
        r_ += (uint32_t)n;
    }
private:
    int32_t lvl_ = 16384;
    uint32_t r_ = 0;
};

template <typename T>
inline ModuleType grvInputTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvInput(Registry &r) { r.add(T_GRV_INPUT, grvInputTypeOf<InputIn>()); }

}  // namespace grv

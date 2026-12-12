// The source of a RACK row that has none (2026-12-12, the owner: "une ligne sans OSC ou instrument produise quand même du son, certains
// modules peuvent produire du son sans forcément de source"). GrvEP's own module, registered into the RACK engine by audio_engine.cpp (no
// change to the vendored engine; rack_graph.cpp puts it at the head of a row with processors and no source): at each key a short burst of
// noise (its first sample a full click), then a steady noise (about an OSC's level) while the voice lives (the row's AMP ENV shapes it). A resonant filter rings at the
// key (the row's filter follows it), the resonator plucks a string, a delay / reverb / phaser plays on the burst. Voice scope, the gate in.
#pragma once
#include <cmath>
#include "engine/core/module.h"

namespace grv {
using namespace sc;

enum { EXC_LEVEL, EXC_DECAY, EXC_FLOOR, EXC_N };   // the burst's peak (q15), its decay (ms to -60 dB), the steady noise (q15)
constexpr int T_GRV_EXCITER = 122;               // (rack_graph.cpp names it too)

class Exciter : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Exciter", Scope::Voice, 1, 1, EXC_N, false, {"gate"}, {"out"},
                                     {{"level", 12000, 0, 32767}, {"decay", 12, 1, 2000}, {"floor", 20000, 0, 32767}}};
        return i;
    }
    bool init(Memory &) override { coef(); return true; }
    void reset() override { env_ = 0.0f; prev_ = false; rng_ = 0x9E3779B9u; }
    void set_param(int idx, int32_t v) override {
        if (idx == EXC_LEVEL) lvl_ = (float)v;
        else if (idx == EXC_DECAY) { dec_ = v < 1 ? 1 : v; coef(); }
        else if (idx == EXC_FLOOR) floor_ = (float)v;
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const q15 *g = p.in[0];
        q15 *o = p.out[0];
        for (int i = 0; i < ctx.frames; i++) {
            const bool gate = g && g[i] > 0;
            float click = 0.0f;
            if (gate && !prev_) { env_ = lvl_; click = lvl_; }   // a key: the burst (its first sample a click: a filter pings at once)
            prev_ = gate;
            rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5;
            const float n = (float)(int32_t)rng_ * (1.0f / 2147483648.0f);   // -1..1
            float v = click + n * (env_ + floor_);
            env_ *= k_;
            if (v > 32767.0f) v = 32767.0f; else if (v < -32767.0f) v = -32767.0f;
            o[i] = (q15)v;
        }
    }
private:
    void coef() { k_ = expf(-6.9078f / ((float)dec_ * 0.001f * (float)kSampleRate)); }   // -60 dB in `dec_` ms (kSampleRate: the run-time rate)
    float lvl_ = 12000.0f, floor_ = 20000.0f, env_ = 0.0f, k_ = 0.99f;
    int32_t dec_ = 12;
    bool prev_ = false;
    uint32_t rng_ = 0x9E3779B9u;
};

template <typename T>
inline ModuleType grvExcTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvExciter(Registry &r) { r.add(T_GRV_EXCITER, grvExcTypeOf<Exciter>()); }

}  // namespace grv

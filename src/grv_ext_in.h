// An outside block into an engine's graph (2026-12-11, the owner: FM1 in RACK, "Source commune"). GrvEP's own module, registered into
// the RACK engine by audio_engine.cpp (no change to the vendored engine): it plays `g_grvExtIn` (one mono block, written by the audio
// thread before the next render: FM1's host part 1, one block late) on both outputs, scaled by its level (q15). Global scope, no input.
#pragma once
#include "engine/core/module.h"

namespace grv {
using namespace sc;

enum { EXT_LEVEL, EXT_N };
constexpr int T_GRV_EXTIN = 121;                 // (clear of the engine's ids and of T_GRV_PITCHSHIFT; rack_graph.cpp names it too)
inline q15 g_grvExtIn[kBlock] = {};              // the audio thread's only: written after a render, read by the next one

class ExtIn : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"ExtIn", Scope::Global, 0, 2, EXT_N, false, {}, {"L", "R"}, {{"level", 26214, 0, 32767}}};
        return i;
    }
    bool init(Memory &) override { return true; }
    void reset() override {}
    void set_param(int idx, int32_t v) override { if (idx == EXT_LEVEL) lvl_ = v; }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        for (int i = 0; i < ctx.frames && i < kBlock; i++) {
            const q15 v = (q15)(((int32_t)g_grvExtIn[i] * lvl_) >> 15);
            p.out[0][i] = v; p.out[1][i] = v;
        }
    }
private:
    int32_t lvl_ = 26214;
};

template <typename T>
inline ModuleType grvExtTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvExtIn(Registry &r) { r.add(T_GRV_EXTIN, grvExtTypeOf<ExtIn>()); }

}  // namespace grv

// A mode's output into RACK's graph (2026-12-19, the owner: "une philosophie modulaire, où les modes sont des modules [...] il serait possible
// de les placer comme de simples modules, et d'accéder à leurs interfaces via le mode RACK, via le bouton F4"; picked: the mode itself, one
// instance). GrvEP's own module, registered into the RACK engine by audio_engine.cpp (no change to the vendored engine; rack_graph.cpp names
// its id): it plays `g_grvModeIn[bus]` (a stereo block the audio thread captured from that mode's bus after the last render, the bus then
// left out of the master mix: one block late), scaled by its level (16384 = 1). Global scope, no input. bus: 0 FM1, 1 DX7, 2 the DRUMS bus
// (DRUMS and MPC), 3 SIREN; -1 silent (a second module on a bus already taken).
#pragma once
#include "engine/core/module.h"

namespace grv {
using namespace sc;

enum { MDI_LEVEL, MDI_BUS, MDI_N };
constexpr int T_GRV_MODEIN = 119;                // (rack_graph.cpp names it too)
constexpr int kModeBuses = 4;
inline q15 g_grvModeIn[kModeBuses][2][kBlock] = {};   // the audio thread's only: written after a render, read by the next one

class ModeIn : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"ModeIn", Scope::Global, 0, 2, MDI_N, false, {}, {"L", "R"}, {{"level", 16384, 0, 32767}, {"bus", -1, -1, kModeBuses - 1}}};
        return i;
    }
    bool init(Memory &) override { return true; }
    void reset() override {}
    void set_param(int idx, int32_t v) override { if (idx == MDI_LEVEL) lvl_ = v; else if (idx == MDI_BUS) bus_ = v; }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        if (bus_ < 0 || bus_ >= kModeBuses) {
            for (int i = 0; i < ctx.frames; i++) { p.out[0][i] = 0; p.out[1][i] = 0; }
            return;
        }
        for (int i = 0; i < ctx.frames && i < kBlock; i++)
            for (int c = 0; c < 2; c++) {
                int32_t v = ((int32_t)g_grvModeIn[bus_][c][i] * lvl_) >> 14;
                p.out[c][i] = (q15)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
            }
    }
private:
    int32_t lvl_ = 16384, bus_ = -1;
};

template <typename T>
inline ModuleType grvModeTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvModeIn(Registry &r) { r.add(T_GRV_MODEIN, grvModeTypeOf<ModeIn>()); }

}  // namespace grv

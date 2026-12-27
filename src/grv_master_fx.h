// The master FX grid's own effects as RACK modules (2026-12-19, the owner: "que tous les FX soient simplement des modules paramétrables",
// "les deux sens d'un coup": F3's library has the rack's FX, RACK gets the master's). GrvEP's own modules, registered into the RACK engine
// by audio_engine.cpp (no change to the vendored engine; rack_graph.cpp names their ids): TAPE, SLICER, DUCK and CRUSH, the same DSP as
// audio_engine.cpp's master chain (ST_TAPE, ST_SLICER, ST_DUCK, ST_CRUSH). Stereo, global (a rack's shared part). SLICER and DUCK follow
// RACK's transport (set at each bar of the shared clock); stopped, they run on at its tempo.
#pragma once
#include <cmath>
#include <cstring>
#include "engine/core/module.h"

namespace grv {
using namespace sc;

constexpr int T_GRV_TAPE = 124, T_GRV_SLICER = 125, T_GRV_DUCK = 126, T_GRV_CRUSH = 127;   // (rack_graph.cpp names them too)
enum { GTP_WOW, GTP_FLUT, GTP_AGE, GTP_MIX, GTP_N };                // q15 each
enum { GSL_DIV, GSL_PAT, GSL_DEPTH, GSL_LEN, GSL_N };               // DIV 0..3 (1/32 1/16 1/8 1/4), PAT 0..7, DEPTH / LEN q15
enum { GDK_DIV, GDK_DEPTH, GDK_REL, GDK_N };                        // DIV 0..2 (1/8 1/4 1/2), DEPTH / REL q15
enum { GCR_BITS, GCR_DOWN, GCR_MIX, GCR_N };                        // BITS 2..16, DOWN 1..32, MIX q15

namespace mfx {
inline float sat16(float v) { return v > 32767.0f ? 32767.0f : v < -32768.0f ? -32768.0f : v; }
inline float sinApprox(float ph) {                                   // sin(2 pi ph): the master's fxSinApprox()
    float x = ph - floorf(ph);
    x = x < 0.5f ? x : x - 1.0f;
    const float y = 8.0f * x - 16.0f * x * fabsf(x);
    return 0.225f * (y * fabsf(y) - y) + y;
}
inline float tanhR(float x) { return x >= 3.0f ? 1.0f : x <= -3.0f ? -1.0f : x * (27.0f + x * x) / (27.0f + 9.0f * x * x); }
inline float gate(float ms) { return 1.0f - expf(-1.0f / (ms * 0.001f * (float)kSampleRate)); }
// The position in 16ths at the block's first sample and the 16ths a sample: the transport's, else a free run at its tempo.
struct Clock16 {
    double ph = 0.0;
    void block(const ProcessCtx &ctx, double &ph0, double &inc) {
        const Transport *t = ctx.transport;
        const double bpm = t && t->bpm > 0 ? (double)t->bpm : 120.0;
        if (t && t->running && t->inc_q32) {
            ph0 = (double)(t->beat_q32 & ((1ull << 36) - 1)) * (4.0 / 4294967296.0);   // (16 beats kept: the double stays exact)
            inc = (double)t->inc_q32 * (4.0 / 4294967296.0);
        } else {
            ph0 = ph;
            inc = bpm * 4.0 / 60.0 / (double)kSampleRate;
        }
        ph = ph0 + inc * (double)ctx.frames;
        if (ph >= 1024.0) ph -= 1024.0;
    }
};
}  // namespace mfx

class Tape : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Tape", Scope::Global, 2, 2, GTP_N, false, {"L", "R"}, {"L", "R"},
                                     {{"wow", 13107, 0, 32767}, {"flutter", 9830, 0, 32767}, {"age", 11469, 0, 32767}, {"mix", 32767, 0, 32767}}};
        return i;
    }
    bool init(Memory &) override { reset(); return true; }
    void reset() override { std::memset(buf_, 0, sizeof buf_); w_ = 0; phW_ = phF_ = 0.0f; lp_[0] = lp_[1] = 0.0f; noise_ = 22222u; }
    void set_param(int idx, int32_t v) override {
        const float f = (float)(v < 0 ? 0 : v > 32767 ? 32767 : v) * (1.0f / 32767.0f);
        if (idx == GTP_WOW) wow_ = f; else if (idx == GTP_FLUT) flut_ = f; else if (idx == GTP_AGE) age_ = f; else if (idx == GTP_MIX) mix_ = f;
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const int n = ctx.frames;
        const float dt = (float)n / (float)kSampleRate;
        const float d0 = 180.0f + wow_ * 110.0f * mfx::sinApprox(phW_) + flut_ * 14.0f * mfx::sinApprox(phF_);
        phW_ += 0.55f * dt; if (phW_ >= 1.0f) phW_ -= 1.0f;
        phF_ += 6.3f * dt;  if (phF_ >= 1.0f) phF_ -= 1.0f;
        const float d1 = 180.0f + wow_ * 110.0f * mfx::sinApprox(phW_) + flut_ * 14.0f * mfx::sinApprox(phF_);
        const float lpk = 1.0f - expf(-6.2832f * (16000.0f - age_ * 13000.0f) / (float)kSampleRate);
        const float sat = 1.0f + age_ * 2.0f, invSat = 1.0f / sat;
        const float dd = (d1 - d0) / (float)n, hiss = age_ * 0.006f;
        const q15 *in[2] = {p.in[0] ? p.in[0] : ctx.silence, p.in[1] ? p.in[1] : (p.in[0] ? p.in[0] : ctx.silence)};
        const int nch = in[0] == in[1] ? 1 : 2;   // (the same buffer twice, 2026-12-27: MONO's master chain, a mono row: one side computed)
        for (int i = 0; i < n; i++) {
            buf_[0][w_] = in[0][i]; buf_[1][w_] = in[1][i];
            const float d = d0 + dd * (float)i;
            float rp = (float)w_ - d; if (rp < 0.0f) rp += (float)kLen;
            const int a = (int)rp, b = (a + 1) & (kLen - 1);
            const float f = rp - (float)a;
            w_ = (w_ + 1) & (kLen - 1);
            noise_ = noise_ * 1664525u + 1013904223u;
            const float nz = ((float)(int32_t)noise_ * (1.0f / 2147483648.0f)) * hiss;
            for (int ch = 0; ch < nch; ch++) {
                const int16_t *bf = buf_[ch];
                float w = ((float)bf[a] + ((float)bf[b] - (float)bf[a]) * f) * (1.0f / 32768.0f);
                w = mfx::tanhR(w * sat) * invSat + nz;
                lp_[ch] += (w - lp_[ch]) * lpk;
                const float dry = (float)in[ch][i] * (1.0f / 32768.0f);
                const q15 v = (q15)mfx::sat16((dry + (lp_[ch] - dry) * mix_) * 32768.0f);
                if (p.out[ch]) p.out[ch][i] = v;
                if (nch == 1 && p.out[1]) p.out[1][i] = v;
            }
        }
        if (nch == 1) lp_[1] = lp_[0];
    }
private:
    static constexpr int kLen = 1024;
    int16_t buf_[2][kLen];
    int w_ = 0;
    float phW_ = 0, phF_ = 0, lp_[2] = {0, 0}, wow_ = 0.4f, flut_ = 0.3f, age_ = 0.35f, mix_ = 1.0f;
    uint32_t noise_ = 22222u;
};

class Slicer : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Slicer", Scope::Global, 2, 2, GSL_N, false, {"L", "R"}, {"L", "R"},
                                     {{"div", 1, 0, 3}, {"pattern", 0, 0, 7}, {"depth", 32767, 0, 32767}, {"length", 19661, 3277, 32767}}};
        return i;
    }
    bool init(Memory &) override { reset(); return true; }
    void reset() override { gain_ = 1.0f; clk_.ph = 0.0; k_ = mfx::gate(2.0f); }
    void set_param(int idx, int32_t v) override {
        static const float kDiv[4] = {0.5f, 1.0f, 2.0f, 4.0f};
        if (idx == GSL_DIV) slice_ = kDiv[v < 0 ? 0 : v > 3 ? 3 : v];
        else if (idx == GSL_PAT) pat_ = (uint8_t)(v & 7);
        else if (idx == GSL_DEPTH) depth_ = (float)(v < 0 ? 0 : v) * (1.0f / 32767.0f);
        else if (idx == GSL_LEN) len_ = (float)(v < 3277 ? 3277 : v) * (1.0f / 32767.0f);
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        static const uint16_t kPat[8] = {0xFFFF, 0xAAAA, 0xBBBB, 0x9292, 0xDDDD, 0x88AA, 0xEEEE, 0xCCCC};   // the master's kSlicerPat
        double ph0, inc;
        clk_.block(ctx, ph0, inc);
        const float sp0 = (float)(ph0 / slice_), spi = (float)(inc / slice_);
        const q15 *in[2] = {p.in[0] ? p.in[0] : ctx.silence, p.in[1] ? p.in[1] : (p.in[0] ? p.in[0] : ctx.silence)};
        for (int i = 0; i < ctx.frames; i++) {
            const float sp = sp0 + spi * (float)i;
            const int ki = (int)sp, k = ki & 15;
            const bool open = (kPat[pat_] >> (15 - k) & 1) && (sp - (float)ki) < len_;
            gain_ += ((open ? 1.0f : 1.0f - depth_) - gain_) * k_;
            if (p.out[0]) p.out[0][i] = (q15)((float)in[0][i] * gain_);
            if (p.out[1]) p.out[1][i] = (q15)((float)in[1][i] * gain_);
        }
    }
private:
    mfx::Clock16 clk_;
    float slice_ = 1.0f, depth_ = 1.0f, len_ = 0.6f, gain_ = 1.0f, k_ = 0.01f;
    uint8_t pat_ = 0;
};

class Duck : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Duck", Scope::Global, 2, 2, GDK_N, false, {"L", "R"}, {"L", "R"},
                                     {{"div", 1, 0, 2}, {"depth", 19661, 0, 32767}, {"release", 19661, 1638, 32767}}};
        return i;
    }
    bool init(Memory &) override { reset(); return true; }
    void reset() override { gain_ = 1.0f; clk_.ph = 0.0; k_ = mfx::gate(3.0f); }
    void set_param(int idx, int32_t v) override {
        static const float kDiv[3] = {2.0f, 4.0f, 8.0f};
        if (idx == GDK_DIV) period_ = kDiv[v < 0 ? 0 : v > 2 ? 2 : v];
        else if (idx == GDK_DEPTH) depth_ = (float)(v < 0 ? 0 : v) * (1.0f / 32767.0f);
        else if (idx == GDK_REL) rel_ = (float)(v < 1638 ? 1638 : v) * (1.0f / 32767.0f);
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        double ph0d, inc;
        clk_.block(ctx, ph0d, inc);
        double q = ph0d / period_;
        float ph0 = (float)(q - floor(q));
        const float pi = (float)(inc / period_), invRel = 1.0f / rel_;
        const q15 *in[2] = {p.in[0] ? p.in[0] : ctx.silence, p.in[1] ? p.in[1] : (p.in[0] ? p.in[0] : ctx.silence)};
        for (int i = 0; i < ctx.frames; i++) {
            float ph = ph0 + pi * (float)i;
            if (ph >= 1.0f) ph -= 1.0f;
            const float u = ph < rel_ ? ph * invRel : 1.0f;
            const float gt = 1.0f - depth_ * (1.0f - u) * (1.0f - u);
            gain_ += (gt - gain_) * (gt < gain_ ? k_ : 0.02f);
            if (p.out[0]) p.out[0][i] = (q15)((float)in[0][i] * gain_);
            if (p.out[1]) p.out[1][i] = (q15)((float)in[1][i] * gain_);
        }
    }
private:
    mfx::Clock16 clk_;
    float period_ = 4.0f, depth_ = 0.6f, rel_ = 0.6f, gain_ = 1.0f, k_ = 0.01f;
};

class Crush : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Crush", Scope::Global, 2, 2, GCR_N, false, {"L", "R"}, {"L", "R"},
                                     {{"bits", 6, 2, 16}, {"down", 4, 1, 32}, {"mix", 32767, 0, 32767}}};
        return i;
    }
    bool init(Memory &) override { reset(); return true; }
    void reset() override { cnt_ = 0; hold_[0] = hold_[1] = 0.0f; }
    void set_param(int idx, int32_t v) override {
        if (idx == GCR_BITS) levels_ = ldexpf(1.0f, (v < 2 ? 2 : v > 16 ? 16 : v) - 1);
        else if (idx == GCR_DOWN) down_ = v < 1 ? 1 : v > 32 ? 32 : v;
        else if (idx == GCR_MIX) mix_ = (float)(v < 0 ? 0 : v) * (1.0f / 32767.0f);
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const float lv = levels_ * (1.0f / 32768.0f), inv = 1.0f / levels_;
        auto rnd = [](float v) { return (float)(int)(v < 0.0f ? v - 0.5f : v + 0.5f); };
        const q15 *in[2] = {p.in[0] ? p.in[0] : ctx.silence, p.in[1] ? p.in[1] : (p.in[0] ? p.in[0] : ctx.silence)};
        for (int i = 0; i < ctx.frames; i++) {
            if (++cnt_ >= down_) { cnt_ = 0; hold_[0] = rnd((float)in[0][i] * lv) * inv; hold_[1] = rnd((float)in[1][i] * lv) * inv; }
            for (int ch = 0; ch < 2; ch++) {
                const float d = (float)in[ch][i] * (1.0f / 32768.0f);
                if (p.out[ch]) p.out[ch][i] = (q15)mfx::sat16((d + (hold_[ch] - d) * mix_) * 32768.0f);
            }
        }
    }
private:
    float levels_ = 32.0f, mix_ = 1.0f, hold_[2] = {0, 0};
    int down_ = 4, cnt_ = 0;
};

template <typename T>
inline ModuleType grvMfxTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvMasterFx(Registry &r) {
    r.add(T_GRV_TAPE, grvMfxTypeOf<Tape>()); r.add(T_GRV_SLICER, grvMfxTypeOf<Slicer>());
    r.add(T_GRV_DUCK, grvMfxTypeOf<Duck>()); r.add(T_GRV_CRUSH, grvMfxTypeOf<Crush>());
}

}  // namespace grv

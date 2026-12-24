// DRIVE as a module (2026-12-23, the owner: "je ne retrouve pas [...] le drive dans les rack, harmonise tous les modules, tous les
// modules de rack doivent pouvoir se retrouver en FX et inversement"). GrvEP's own module, registered into the RACK engine and the master
// FX's registry by audio_engine.cpp (rack_graph.cpp names its id): the master DRIVE's DSP (audio_engine.cpp's driveShape() and its
// ST_DRIVE stage, 2026-12-22) per instance. Four voicings (OVRD a screamer: the lows kept clean, the mids into an asymmetric soft clip;
// DIST highs pushed into a hard clip; FUZZ biased, squared off, gated; FOLD a sine wavefolder), the input normalised by its slow peak,
// a tone low-pass, then the output matched to the input's loudness (both weighted +6 dB above ~1.5 kHz, 250 ms) times Lvl: the knob is
// the character, Lvl the level. Stereo, global (a rack's shared part).
#pragma once
#include <cmath>
#include <cstring>
#include "engine/core/module.h"

namespace grv {
using namespace sc;

constexpr int T_GRV_DRIVE = 118;                                     // (clear of the engine's ids and GrvEP's 119..127; rack_graph.cpp names it too)
enum { GDV_TYPE, GDV_DRIVE, GDV_TONE, GDV_LEVEL, GDV_N };            // TYPE 0..3, DRIVE q15 (0..1), TONE Hz, LEVEL q15 (0..1 = x0..x2)

class Drive : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Drive", Scope::Global, 2, 2, GDV_N, false, {"L", "R"}, {"L", "R"},
                                     {{"type", 0, 0, 3}, {"drive", 13107, 0, 32767}, {"tone", 7600, 700, 17500}, {"level", 16384, 0, 32767}}};
        return i;
    }
    bool init(Memory &) override { reset(); return true; }
    void reset() override {
        std::memset(split_, 0, sizeof split_); std::memset(dcX_, 0, sizeof dcX_); std::memset(dcY_, 0, sizeof dcY_);
        std::memset(wIn_, 0, sizeof wIn_); std::memset(wOut_, 0, sizeof wOut_); std::memset(ic1_, 0, sizeof ic1_); std::memset(ic2_, 0, sizeof ic2_);
        peak_ = 0.02f; inRms_ = outRms_ = 0.0f; gain_ = 1.0f; primed_ = false; sr_ = 0;
    }
    void set_param(int idx, int32_t v) override {
        static const float kTypeGain[4] = {7.0f, 14.0f, 10.0f, 6.0f};   // (the master's: OVRD's mids, DIST's clip, FUZZ's bias, FOLD's folds)
        if (idx == GDV_TYPE) type_ = v < 0 ? 0 : v > 3 ? 3 : v;
        else if (idx == GDV_DRIVE) drv_ = (float)(v < 0 ? 0 : v > 32767 ? 32767 : v) * (1.0f / 32767.0f);
        else if (idx == GDV_TONE) { toneHz_ = (float)(v < 200 ? 200 : v > 20000 ? 20000 : v); sr_ = 0; }
        else if (idx == GDV_LEVEL) lvl_ = (float)(v < 0 ? 0 : v > 32767 ? 32767 : v) * (2.0f / 32767.0f);
        amt_ = drv_ * kTypeGain[type_];
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const int n = ctx.frames;
        if (sr_ != kSampleRate) coeffs();
        const q15 *in[2] = {p.in[0] ? p.in[0] : ctx.silence, p.in[1] ? p.in[1] : (p.in[0] ? p.in[0] : ctx.silence)};
        auto wsq = [this](float v, float &st) { st += (v - st) * kW_; const float w = v + (v - st); return w * w; };
        float pre = 1.0f, invPk = 1.0f / (peak_ > 0.02f ? peak_ : 0.02f);
        if (!primed_) {   // the first block: the peak, the loudness meters and the gain primed (no burst at the start)
            primed_ = true;
            int pk = 0;
            for (int k = 0; k < n; k++) for (int ch = 0; ch < 2; ch++) { const int a = abs((int)in[ch][k]); pk = a > pk ? a : pk; }
            peak_ = fmaxf((float)pk * (1.0f / 32768.0f), 0.02f);
            invPk = 1.0f / peak_;
            const float pr = (1.0f + amt_) * invPk;
            float si = 0.0f, so = 0.0f;
            for (int pass = 0; pass < 2; pass++) {
                si = so = 0.0f;
                for (int k = 0; k < n; k++) for (int ch = 0; ch < 2; ch++) {
                    const float x = (float)in[ch][k] * (1.0f / 32768.0f), y = shape(ch, x, pr, invPk);
                    si += wsq(x, wIn_[ch]); so += wsq(y, wOut_[ch]);
                }
            }
            inRms_ = si / (float)n; outRms_ = so / (float)n;
            gain_ = so > 1e-9f ? clampf(sqrtf(si / so), 0.02f, 8.0f) : 0.02f;
        }
        for (int i = 0; i < n; i++) {
            if ((i & 7) == 0) {
                int pk = 0;
                for (int k = i; k < i + 8 && k < n; k++) for (int ch = 0; ch < 2; ch++) { const int a = abs((int)in[ch][k]); pk = a > pk ? a : pk; }
                const float pf = (float)pk * (1.0f / 32768.0f);
                peak_ = pf > peak_ ? pf : peak_ + (pf - peak_) * kPeakRel8_;
                invPk = 1.0f / (peak_ > 0.02f ? peak_ : 0.02f);
                pre = (1.0f + amt_) * invPk;
            }
            float x[2], y[2];
            for (int ch = 0; ch < 2; ch++) {
                x[ch] = (float)in[ch][i] * (1.0f / 32768.0f);
                const float v = shape(ch, x[ch], pre, invPk);
                // the tone: a TPT state-variable low-pass, Q 0.7
                const float v3 = v - ic2_[ch], v1 = a1_ * ic1_[ch] + a2_ * v3, v2 = ic2_[ch] + a2_ * ic1_[ch] + a3_ * v3;
                ic1_[ch] = 2.0f * v1 - ic1_[ch]; ic2_[ch] = 2.0f * v2 - ic2_[ch];
                y[ch] = v2;
            }
            inRms_ += (wsq(x[0], wIn_[0]) + wsq(x[1], wIn_[1]) - inRms_) * kRms_;
            outRms_ += (wsq(y[0], wOut_[0]) + wsq(y[1], wOut_[1]) - outRms_) * kRms_;
            if ((i & 7) == 0 && outRms_ > 1e-9f) gain_ += (clampf(sqrtf(inRms_ / outRms_), 0.02f, 8.0f) - gain_) * 0.02f;
            const float gg = gain_ * lvl_ * 32768.0f;
            for (int ch = 0; ch < 2; ch++) if (p.out[ch]) { const float o = y[ch] * gg; p.out[ch][i] = (q15)(o > 32767.0f ? 32767.0f : o < -32768.0f ? -32768.0f : o); }
        }
    }
private:
    static float clampf(float x, float lo, float hi) { return x < lo ? lo : x > hi ? hi : x; }
    static float tanhR(float x) { return x >= 3.0f ? 1.0f : x <= -3.0f ? -1.0f : x * (27.0f + x * x) / (27.0f + 9.0f * x * x); }
    void coeffs() {
        sr_ = kSampleRate;
        const float fs = (float)kSampleRate;
        kPeakRel8_ = 1.0f - expf(-8.0f / (0.4f * fs));
        kRms_ = 1.0f - expf(-1.0f / (0.25f * fs));
        kSplitOv_ = 1.0f - expf(-6.2831853f * 720.0f / fs);
        kSplitDs_ = 1.0f - expf(-6.2831853f * 1000.0f / fs);
        kW_ = 1.0f - expf(-6.2831853f * 1500.0f / fs);
        const float fc = fminf(toneHz_, 0.45f * fs);
        const float g = tanf(3.14159265f * fc / fs), k = 1.0f / 0.7f;
        a1_ = 1.0f / (1.0f + g * (g + k)); a2_ = g * a1_; a3_ = g * a2_;
    }
    float shape(int ch, float x, float pre, float invPk) {   // audio_engine.cpp's driveShape(), this instance's state
        const float u = x * pre;
        switch (type_) {
            case 1: {
                split_[ch] += (u - split_[ch]) * kSplitDs_;
                float v = clampf(u + 1.5f * (u - split_[ch]), -1.2f, 1.2f);
                return v - 0.19290123f * v * v * v;
            }
            case 2: {
                const float a = clampf(u, -6.0f, 6.0f), m = fabsf(x) * invPk;
                float v = tanhR(3.0f * (a + 0.45f * a * fabsf(a)) + 0.6f) - 0.5370496f;
                if (m < 0.12f) v *= m * (1.0f / 0.12f);
                const float o = v - dcX_[ch] + 0.995f * dcY_[ch];
                dcX_[ch] = v; dcY_[ch] = o;
                return o;
            }
            case 3: {
                float t = u * 0.25f + 0.25f; t -= floorf(t);
                const float tri = 4.0f * fabsf(t - 0.5f) - 1.0f;
                return tri * (1.5f - 0.5f * tri * tri);
            }
            default: {
                split_[ch] += (x - split_[ch]) * kSplitOv_;
                const float lo = split_[ch];
                return tanhR((x - lo) * pre + 0.25f) - 0.24491866f + 0.8f * lo * invPk;
            }
        }
    }
    int type_ = 0, sr_ = 0;
    float drv_ = 0.4f, amt_ = 2.8f, toneHz_ = 7600.0f, lvl_ = 1.0f;
    float peak_ = 0.02f, inRms_ = 0.0f, outRms_ = 0.0f, gain_ = 1.0f;
    bool primed_ = false;
    float split_[2], dcX_[2], dcY_[2], wIn_[2], wOut_[2], ic1_[2], ic2_[2];
    float kPeakRel8_ = 0, kRms_ = 0, kSplitOv_ = 0, kSplitDs_ = 0, kW_ = 0, a1_ = 1, a2_ = 0, a3_ = 0;
};

template <typename T>
inline ModuleType grvDrvTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvDrive(Registry &r) { r.add(T_GRV_DRIVE, grvDrvTypeOf<Drive>()); }

}  // namespace grv

// A pitch shifter that keeps the duration (2026-12-05, the owner, MODE_MICRO: "une option de pitch shiffter, qui modifie le pitch sans
// modifié la durée du sample"). GrvEP's own module, registered into the Pads engine by audio_engine.cpp (no change to the vendored
// engine): the Pads' bus C (outputs 6 / 7) goes through it into the master, where MICRO's keys sound (audioKeysSetBus()).
//
// Two read heads slide along a short delay line at the pitch's rate, half a window apart, each faded in and out by a Hann window
// (the two gains always sum to 1): the classic "rotating tape heads". At 0 semitones the input passes straight (no delay, no comb);
// a change to / from 0 crossfades over ~10 ms. Window 1536 samples (35 ms): fine for voices and instruments, some roughness on
// sharp attacks (each head restarts every window). Parameter 0: the shift in pitch units (256 = a semitone, +-24 semitones).
#pragma once
#include "engine/core/module.h"
#include <math.h>

namespace grv {
using namespace sc;

enum { PSH_SHIFT, PSH_N };
constexpr int T_GRV_PITCHSHIFT = 120;            // (a type id clear of the engine's own)

class PitchShift : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"PitchShift", Scope::Global, 2, 2, PSH_N, false, {"L", "R"}, {"L", "R"},
            {{"shift", 0, -24 * 256, 24 * 256}}};
        return i;
    }
    bool init(Memory &) override {
        for (int k = 0; k < kTab; k++) win_[k] = 0.5f - 0.5f * cosf(6.2831853f * (float)k / (float)kTab);
        return true;
    }
    void reset() override { memset(buf_, 0, sizeof buf_); w_ = 0; ph_ = 0.0f; wet_ = 0.0f; }
    void set_param(int idx, int32_t v) override {
        if (idx != PSH_SHIFT) return;
        shift_ = v;
        ratio_ = v ? exp2f((float)v / (256.0f * 12.0f)) : 1.0f;
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const bool on = shift_ != 0;
        if (!on && wet_ <= 0.0f) {                // straight through, the line kept fed (a shift then starts on real samples)
            for (int i = 0; i < ctx.frames; i++) {
                buf_[0][w_] = p.in[0][i]; buf_[1][w_] = p.in[1][i]; w_ = (w_ + 1) & (kLen - 1);
                p.out[0][i] = p.in[0][i]; p.out[1][i] = p.in[1][i];
            }
            return;
        }
        const float step = (1.0f - ratio_) / (float)kWin;   // the heads' phase per sample (the delay grows by 1 - ratio)
        const float wstep = 1.0f / 441.0f;                  // the dry / wet crossfade, 10 ms
        for (int i = 0; i < ctx.frames; i++) {
            buf_[0][w_] = p.in[0][i]; buf_[1][w_] = p.in[1][i];
            ph_ += step;
            if (ph_ >= 1.0f) ph_ -= 1.0f; else if (ph_ < 0.0f) ph_ += 1.0f;
            float ph2 = ph_ + 0.5f; if (ph2 >= 1.0f) ph2 -= 1.0f;
            const float g1 = win_[(int)(ph_ * kTab) & (kTab - 1)], g2 = win_[(int)(ph2 * kTab) & (kTab - 1)];
            const float d1 = 2.0f + ph_ * (float)kWin, d2 = 2.0f + ph2 * (float)kWin;
            if (on) { wet_ += wstep; if (wet_ > 1.0f) wet_ = 1.0f; } else { wet_ -= wstep; if (wet_ < 0.0f) wet_ = 0.0f; }
            for (int c = 0; c < 2; c++) {
                const float y = g1 * tap(c, d1) + g2 * tap(c, d2);
                const float x = (float)p.in[c][i];
                float o = x + (y - x) * wet_;
                p.out[c][i] = (q15)(o > 32767.0f ? 32767 : o < -32768.0f ? -32768 : (int)o);
            }
            w_ = (w_ + 1) & (kLen - 1);
        }
    }
private:
    static constexpr int kLen = 2048, kWin = 1536, kTab = 256;
    float tap(int c, float d) const {             // the line d samples ago, linearly interpolated
        const float r = (float)w_ - d + (float)kLen;
        const int i0 = (int)r;
        const float fr = r - (float)i0;
        const int a = i0 & (kLen - 1), b = (i0 + 1) & (kLen - 1);
        return (float)buf_[c][a] + ((float)buf_[c][b] - (float)buf_[c][a]) * fr;
    }
    int16_t buf_[2][kLen] = {};
    float win_[kTab] = {};
    int w_ = 0;
    float ph_ = 0.0f, wet_ = 0.0f, ratio_ = 1.0f;
    int32_t shift_ = 0;
};

template <typename T>
inline ModuleType grvTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvModules(Registry &r) { r.add(T_GRV_PITCHSHIFT, grvTypeOf<PitchShift>()); }

}  // namespace grv

#include "engine/modules/fx2_modules.h"
#include <cmath>
#include <cstring>
#include "engine/dsp/block.h"
#include "engine/dsp/fft.h"
#include "engine/dsp/delay.h"
#include "engine/dsp/interp.h"
#include "engine/dsp/phase.h"
#include "engine/dsp/svf.h"
#include "engine/dsp/util.h"
#include "engine/modules/builtin.h"

namespace sc {
namespace {

constexpr int32_t kSemi = 256;
constexpr double kPi = 3.14159265358979323846;      // (the int64 EQ's design, ENGINE_EQ_EXACT)
constexpr float kPiF = 3.14159265f;
inline int32_t scaled(q15 m, int32_t range) { return static_cast<int32_t>((static_cast<int64_t>(m) * range) >> 15); }
inline int32_t tri_q15(uint32_t ph) { return ph < 0x80000000u ? 32767 - static_cast<int32_t>(ph >> 15) : static_cast<int32_t>(ph >> 15) - 98303; }   // -1..+1
inline int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : (v > hi ? hi : v); }

// phase increment of an LFO rate given in pitch units relative to 1 Hz
inline uint32_t lfo_inc(int32_t rate, uint32_t one_hz) { return exp2_scale(one_hz, clampi(rate, -6 * 12 * kSemi, 8 * 12 * kSemi) * 256 / 12); }

template <typename T>
ModuleType type_of() { return module_type_of<T>(); }

/* ------------------------------------------------------------------ Phaser */

// The cheap effects are templates on their channel count: CH 2 = the global stereo module, CH 1 = the per-voice mono one (ADR-041).
template <int CH>
class Phaser : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {CH == 2 ? "Phaser" : "PhaserV", CH == 2 ? Scope::Global : Scope::Voice, CH, CH, PHS_N, false, {"L", "R"}, {"L", "R"},
            {{"rate", 12 * kSemi * (-1), -6 * 12 * kSemi, 8 * 12 * kSemi}, {"depth", 20000, 0, kUnity}, {"center", 79 * kSemi, 36 * kSemi, 110 * kSemi},
             {"feedback", 16000, -31000, 31000}, {"stages", 3, 1, 4}, {"mix", 16384, 0, kUnity}}};
        return i;
    }
    bool init(Memory &) override { a4_ = inc_a4(); one_hz_ = hz_to_inc(1.0f); return true; }
    void reset() override { std::memset(zl_, 0, sizeof zl_); std::memset(zr_, 0, sizeof zr_); fl_ = fr_ = 0; ph_ = 0; }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case PHS_RATE: rate_ = v; break;
            case PHS_DEPTH: depth_ = static_cast<q15>(v); break;
            case PHS_CENTER: center_ = v; break;
            case PHS_FEEDBACK: fb_ = static_cast<q15>(v); break;
            case PHS_STAGES: stages_ = clampi(v, 1, 4) * 2; break;
            case PHS_MIX: mix_ = static_cast<q15>(v); break;
        }
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {   // GrvEP-fusion: SC_HOT (IRAM), a master FX
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        const uint32_t inc = lfo_inc(rate_, one_hz_);
        const int n = ctx.frames;
        const int32_t tl = tri_q15(ph_), tr = tri_q15(ph_ + 0x40000000u);
        const int32_t sweep = 4 * 12 * kSemi;
        const int32_t al = coef(center_ + scaled(static_cast<q15>(tl), scaled(depth_, sweep))), ar = coef(center_ + scaled(static_cast<q15>(tr), scaled(depth_, sweep)));
        int32_t mv, ms;                                                          // the mix, a line over the block (a cable moves it)
        ml_.begin(p.mod[PHS_MIX], mix_, n, &mv, &ms);
        for (int i = 0; i < n; i++) {
            const int32_t m = mv >> 8;
            mv += ms;
            p.out[0][i] = run(p.in[0][i], al, zl_, fl_, m);
            if constexpr (CH == 2) p.out[1][i] = run(p.in[1][i], ar, zr_, fr_, m);
        }
        ph_ += inc * static_cast<uint32_t>(n);
    }
private:
    BlockMods bm_{(1u << PHS_RATE) | (1u << PHS_DEPTH) | (1u << PHS_FEEDBACK)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    // first-order all-pass H = (a + z^-1) / (1 + a z^-1) with its 90 degree point at f: a = (g - 1) / (g + 1), g = tan(pi f / fs) (Q28); returned as Q30
    // (g >= 0: a is in [-2^30, 2^30), an int32, so each stage's products are 32 x 32 -> 64 multiplies, not 64 x 64)
    int32_t coef(int32_t pitch) const {
        const int64_t g = svf_g(pitch_to_inc(pitch, a4_));
        return static_cast<int32_t>(((g - (1ll << 28)) * (1ll << 30)) / ((1ll << 28) + g));
    }
    q15 run(q15 x, int32_t a, int32_t *z, int32_t &fbstate, int32_t mix) const {
        int32_t v = (static_cast<int32_t>(x) + static_cast<int32_t>((static_cast<int64_t>(fbstate) * fb_) >> 15)) * 256;        // Q23, with the feedback of the last stage
        v = clampi(v, -(1 << 30), (1 << 30));
        for (int s = 0; s < stages_; s++) {
            const int32_t y = static_cast<int32_t>((static_cast<int64_t>(a) * v) >> 30) + z[s];
            z[s] = v - static_cast<int32_t>((static_cast<int64_t>(a) * y) >> 30);
            v = y;
        }
        fbstate = v >> 8;
        const int32_t wet = v >> 8;
        const int32_t dry = x;
        return sat16(dry + (((wet - dry) * mix) >> 15));
    }
    int32_t rate_ = -12 * kSemi, center_ = 79 * kSemi, stages_ = 6;
    q15 depth_ = 20000, fb_ = 16000, mix_ = 16384;
    ModLine ml_;
    uint32_t a4_ = 0, one_hz_ = 0, ph_ = 0;
    mutable int32_t zl_[8] = {}, zr_[8] = {};
    mutable int32_t fl_ = 0, fr_ = 0;
};

/* ------------------------------------------------------------------ Flanger */

template <int CH>
class Flanger : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {CH == 2 ? "Flanger" : "FlangerV", CH == 2 ? Scope::Global : Scope::Voice, CH, CH, FLG_N, false, {"L", "R"}, {"L", "R"},
            {{"rate", -12 * kSemi, -6 * 12 * kSemi, 8 * 12 * kSemi}, {"depth", 20000, 0, kUnity}, {"delay", 32, 8, 160},
             {"feedback", 16000, -31000, 31000}, {"mix", 20000, 0, kUnity}}};
        return i;
    }
    bool init(Memory &m) override {
        one_hz_ = hz_to_inc(1.0f);
        const int room = static_cast<int>(0.022 * kSampleRate) + 8;
        return l_.init(*m.fast, room) && (CH == 1 || r_.init(*m.fast, room));
    }
    void reset() override { l_.clear(); if constexpr (CH == 2) r_.clear(); ph_ = 0; fl_ = fr_ = 0; }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case FLG_RATE: rate_ = v; break;
            case FLG_DEPTH: depth_ = static_cast<q15>(v); break;
            case FLG_DELAY: delay_ = v; break;
            case FLG_FEEDBACK: fb_ = static_cast<q15>(v); break;
            case FLG_MIX: mix_ = static_cast<q15>(v); break;
        }
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {   // GrvEP-fusion: SC_HOT (IRAM), a master FX
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        const uint32_t inc = lfo_inc(rate_, one_hz_);
        const int64_t centre = (static_cast<int64_t>(delay_) * kSampleRate / 16000) << 16;             // Q16 samples
        int32_t mv, ms;                                                                         // the mix, a line over the block
        ml_.begin(p.mod[FLG_MIX], mix_, ctx.frames, &mv, &ms);
        if constexpr (CH == 1) {                                                                // per voice: the left channel's path
            for (int i = 0; i < ctx.frames; i++) {
                const q15 m = static_cast<q15>(mv >> 8);
                mv += ms;
                ph_ += inc;
                const int64_t dl = centre + ((centre * depth_ >> 15) * tri_q15(ph_) >> 15);
                const q15 inl = p.in[0][i], wl = l_.read_hermite(static_cast<uint32_t>(dl < (3 << 16) ? (3 << 16) : dl));
                l_.write(sat16(inl + mul15(wl, fb_)));
                p.out[0][i] = sat16(inl + mul15(wl, m));
            }
            return;
        }
        for (int i = 0; i < ctx.frames; i++) {
            const q15 m = static_cast<q15>(mv >> 8);
            mv += ms;
            ph_ += inc;
            const int64_t dl = centre + ((centre * depth_ >> 15) * tri_q15(ph_) >> 15), dr = centre + ((centre * depth_ >> 15) * tri_q15(ph_ + 0x40000000u) >> 15);
            const uint32_t d_l = static_cast<uint32_t>(dl < (3 << 16) ? (3 << 16) : dl), d_r = static_cast<uint32_t>(dr < (3 << 16) ? (3 << 16) : dr);
            const q15 inl = p.in[0][i], inr = p.in[1][i];
            const q15 wl = l_.read_hermite(d_l), wr = r_.read_hermite(d_r);
            l_.write(sat16(inl + mul15(wl, fb_)));
            r_.write(sat16(inr + mul15(wr, fb_)));
            p.out[0][i] = sat16(inl + mul15(wl, m));
            p.out[1][i] = sat16(inr + mul15(wr, m));
        }
    }
private:
    BlockMods bm_{(1u << FLG_RATE) | (1u << FLG_DEPTH) | (1u << FLG_FEEDBACK)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    DelayLine l_, r_;
    int32_t rate_ = -12 * kSemi, delay_ = 32, fl_ = 0, fr_ = 0;
    q15 depth_ = 20000, fb_ = 16000, mix_ = 20000;
    ModLine ml_;
    uint32_t one_hz_ = 0, ph_ = 0;
};

/* ------------------------------------------------------------------ Tremolo / auto-pan */

template <int CH>
class Tremolo : public Module {                     // per voice (CH 1) the Pan mode is a plain tremolo: one channel
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {CH == 2 ? "Tremolo" : "TremoloV", CH == 2 ? Scope::Global : Scope::Voice, CH, CH, TRM_N, false, {"L", "R"}, {"L", "R"},
            {{"rate", 2 * 12 * kSemi + 3 * kSemi, -6 * 12 * kSemi, 8 * 12 * kSemi}, {"depth", 20000, 0, kUnity}, {"shape", 0, 0, 2}, {"mode", 0, 0, 1}}};
        return i;
    }
    bool init(Memory &) override { one_hz_ = hz_to_inc(1.0f); return true; }
    void reset() override { ph_ = 0; }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case TRM_RATE: rate_ = v; break;
            case TRM_DEPTH: depth_ = static_cast<q15>(v); break;
            case TRM_SHAPE: shape_ = v; break;
            case TRM_MODE: mode_ = v; break;
        }
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        const uint32_t inc = lfo_inc(rate_, one_hz_);
        for (int i = 0; i < ctx.frames; i++) {
            ph_ += inc;
            int32_t l;                                                                          // -1..+1
            switch (shape_) {
                case 0: l = sine(ph_); break;
                case 1: l = tri_q15(ph_); break;
                default: l = clampi(sine(ph_) * 4, -32767, 32767); break;
            }
            const int32_t up = (l + 32768) >> 1;                                                // 0..1
            const int32_t gl = 32767 - ((up * depth_) >> 15);
            const int32_t gr = mode_ ? 32767 - (((32767 - up) * depth_) >> 15) : gl;
            p.out[0][i] = mul15(p.in[0][i], static_cast<q15>(gl));
            if constexpr (CH == 2) p.out[1][i] = mul15(p.in[1][i], static_cast<q15>(gr));
        }
    }
private:
    BlockMods bm_{(1u << TRM_RATE) | (1u << TRM_DEPTH)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    int32_t rate_ = 2 * 12 * kSemi + 3 * kSemi, shape_ = 0, mode_ = 0;
    q15 depth_ = 20000;
    uint32_t one_hz_ = 0, ph_ = 0;
};

/* ------------------------------------------------------------------ Compressor */

// log2 of an unsigned value in Q16 (0 -> very small). 256-entry mantissa table.
class Log2Table {
public:
    Log2Table() { for (int i = 0; i <= 256; i++) t_[i] = static_cast<int32_t>(std::lroundf(std::log2(1.0f + static_cast<float>(i) * (1.0f / 256.0f)) * 65536.0f)); }
    int32_t at(uint32_t x) const {
        if (x == 0) return -(32 << 16);
        const int n = 31 - __builtin_clz(x);
        const uint32_t m = n >= 8 ? (x >> (n - 8)) & 255u : (x << (8 - n)) & 255u;
        return (n << 16) + t_[m];
    }
private:
    int32_t t_[257];
};

template <int CH>
class Compressor : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {CH == 2 ? "Compressor" : "CompressorV", CH == 2 ? Scope::Global : Scope::Voice, CH, CH, CMP_N, false, {"L", "R"}, {"L", "R"},
            {{"threshold", -18, -60, 0}, {"ratio", 40, 10, 200}, {"attack", 8, 1, 200}, {"release", 150, 10, 2000}, {"makeup", 6, 0, 24}, {"mix", kUnity, 0, kUnity}}};
        return i;
    }
    bool init(Memory &) override { update(); return true; }
    void reset() override { env_ = 0; }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case CMP_THRESH: thr_db_ = v; break;
            case CMP_RATIO: ratio10_ = v; break;
            case CMP_ATTACK: att_ms_ = v; break;
            case CMP_RELEASE: rel_ms_ = v; break;
            case CMP_MAKEUP: mk_db_ = v; break;
            case CMP_MIX: mix_ = static_cast<q15>(v); break;
        }
        update();
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {   // GrvEP-fusion: SC_HOT (IRAM), a master FX
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        for (int i = 0; i < ctx.frames; i++) {
            const q15 l = p.in[0][i], r = CH == 2 ? p.in[1][i] : l;
            const int32_t a = (l < 0 ? -static_cast<int32_t>(l) : l), b = (r < 0 ? -static_cast<int32_t>(r) : r);
            const int64_t x = static_cast<int64_t>(a > b ? a : b) << 16;                       // Q31 peak
            env_ += ((x - env_) * (x > env_ ? ka_ : kr_)) >> 31;
            const int32_t lv = lg_.at(static_cast<uint32_t>(env_));                            // Q16 octaves, 2^31 = 31
            int32_t gain = 0x7FFFFFFF;
            const int32_t over = lv - thr_;
            if (over > 0) gain = static_cast<int32_t>(exp2_scale(0x7FFFFFFFu, -static_cast<int32_t>((static_cast<int64_t>(over) * slope_) >> 16)));
            const int64_t g = (static_cast<int64_t>(gain) * makeup_) >> 12;                    // Q31 * Q12 -> Q31 (makeup 1.0 = 4096)
            const int32_t cl = sat16(static_cast<int32_t>((l * g) >> 31)), cr = sat16(static_cast<int32_t>((r * g) >> 31));
            p.out[0][i] = sat16(l + (((cl - l) * mix_) >> 15));
            if constexpr (CH == 2) p.out[1][i] = sat16(r + (((cr - r) * mix_) >> 15));
        }
    }
private:
    BlockMods bm_{(1u << CMP_THRESH)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    void update() {
        // (single precision: it runs on the audio thread when a value changes)
        thr_ = static_cast<int32_t>(std::lroundf((31.0f + static_cast<float>(thr_db_) / 6.0206f) * 65536.0f));
        const float ratio = static_cast<float>(ratio10_) * 0.1f;
        slope_ = static_cast<int32_t>(std::lroundf((1.0f - 1.0f / ratio) * 65536.0f));
        auto k = [](int32_t ms) { return static_cast<int64_t>(q31_from_f(-std::expm1f(-1.0f / (static_cast<float>(ms) * 0.001f * static_cast<float>(kSampleRate))))); };
        ka_ = k(att_ms_ < 1 ? 1 : att_ms_); kr_ = k(rel_ms_ < 1 ? 1 : rel_ms_);
        makeup_ = static_cast<int32_t>(std::lroundf(std::pow(10.0f, static_cast<float>(mk_db_) * 0.05f) * 4096.0f));
    }
    Log2Table lg_;
    int64_t env_ = 0, ka_ = 0, kr_ = 0;
    int32_t thr_db_ = -18, ratio10_ = 40, att_ms_ = 8, rel_ms_ = 150, mk_db_ = 6, thr_ = 0, slope_ = 0, makeup_ = 4096;
    q15 mix_ = kUnity;
};

/* ------------------------------------------------------------------ EQ3 */

struct Biquad {                                                              // transposed direct form II, Q32 coefficients, int64 states
    int64_t b0 = 1ll << 32, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
    // The feedback uses the output with 12 extra fractional bits: rounding it to q15 inside the loop is amplified by the 1 / A(z) gain of
    // poles close to z = 1 (a 150 Hz shelf at 96 kHz) and ruins the gain at low frequencies.
    q15 tick(q15 x) {
        const int64_t y27 = (b0 * x + z1) >> 20;                                  // Q15 + 12 bits
        z1 = b1 * x - ((a1 * y27) >> 12) + z2;
        z2 = b2 * x - ((a2 * y27) >> 12);
        return sat16(static_cast<int32_t>((y27 + 2048) >> 12));
    }
    void set(double B0, double B1, double B2, double A0, double A1, double A2) {
        auto q = [&](double v) { return static_cast<int64_t>(std::llround(v / A0 * 4294967296.0)); };
        b0 = q(B0); b1 = q(B1); b2 = q(B2); a1 = q(A1); a2 = q(A2);
    }
    // RBJ cookbook shapes
    void peak(double f, double gain_db, double Q) {
        const double A = std::pow(10.0, gain_db / 40.0), w = 2 * kPi * f / kSampleRate, al = std::sin(w) / (2 * Q), c = std::cos(w);
        set(1 + al * A, -2 * c, 1 - al * A, 1 + al / A, -2 * c, 1 - al / A);
    }
    void low_shelf(double f, double gain_db) {
        const double A = std::pow(10.0, gain_db / 40.0), w = 2 * kPi * f / kSampleRate, c = std::cos(w), al = std::sin(w) / 2 * std::sqrt(2.0), sA = 2 * std::sqrt(A) * al;
        set(A * ((A + 1) - (A - 1) * c + sA), 2 * A * ((A - 1) - (A + 1) * c), A * ((A + 1) - (A - 1) * c - sA),
            (A + 1) + (A - 1) * c + sA, -2 * ((A - 1) + (A + 1) * c), (A + 1) + (A - 1) * c - sA);
    }
    void high_shelf(double f, double gain_db) {
        const double A = std::pow(10.0, gain_db / 40.0), w = 2 * kPi * f / kSampleRate, c = std::cos(w), al = std::sin(w) / 2 * std::sqrt(2.0), sA = 2 * std::sqrt(A) * al;
        set(A * ((A + 1) + (A - 1) * c + sA), -2 * A * ((A - 1) + (A + 1) * c), A * ((A + 1) + (A - 1) * c - sA),
            (A + 1) - (A - 1) * c + sA, 2 * ((A - 1) - (A + 1) * c), (A + 1) - (A - 1) * c - sA);
    }
    void reset() { z1 = z2 = 0; }
};

// The same three sections in float32, for the audio loop: on the S3 the int64 tick costs ~140 cycles (five 64-bit multiplies), these
// a handful of FPU multiply-adds (the figures: apps/ritual_machine/docs/DESIGN.md, ADR-041 "Speed"). A channel runs in float from one conversion to the
// next, so the signal is rounded to 16 bits once, not after every section: against the same filters in double precision the EQ is
// off by ~0.3 LSB rms, where the int64 loop was off by 1.0 .. 2.6 (test eq3_matches_its_cookbook_sections_in_double_precision).
// The high shelf (6 kHz) is the biquad as it was, in float. The low shelf (150 Hz) and the peak (down to 65 Hz) are NOT: a float32
// direct form loses its accuracy when the poles come close to z = 1 (measured: 6.7 LSB rms on a 30 Hz tone through the shelf). They
// are the same transfer functions as a trapezoidal state-variable filter (the cookbook prototypes written as 1 + m1 BP + m2 LP), whose
// states stay well scaled at any frequency. ENGINE_EQ_EXACT=1 keeps the int64 loop.
#ifndef ENGINE_EQ_EXACT
#define ENGINE_EQ_EXACT 0
#endif
struct EqSvf {
    float a1 = 1.0f, a2 = 0.0f, a3 = 0.0f, m1 = 0.0f, m2 = 0.0f, ic1 = 0.0f, ic2 = 0.0f;
    float tick(float x) {
        const float v3 = x - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x + m1 * v1 + m2 * v2;
    }
    void set(float g, float k, float M1, float M2) {
        const float A1 = 1.0f / (1.0f + g * (g + k));
        a1 = A1; a2 = g * A1; a3 = g * g * A1;
        m1 = M1; m2 = M2;
    }
    // the cookbook's low shelf (slope 1, as Biquad::low_shelf) and peak (as Biquad::peak): A = 10^(dB / 40)
    void low_shelf(float f, float gain_db) {
        const float A = std::pow(10.0f, gain_db * 0.025f), k = 1.41421356f;
        set(std::tan(kPiF * f / static_cast<float>(kSampleRate)) / std::sqrt(A), k, k * (A - 1.0f), A * A - 1.0f);
    }
    void peak(float f, float gain_db, float Q) {
        const float A = std::pow(10.0f, gain_db * 0.025f), k = 1.0f / (Q * A);
        set(std::tan(kPiF * f / static_cast<float>(kSampleRate)), k, k * (A * A - 1.0f), 0.0f);
    }
    void settle() {                                                         // a state that has died away is put to zero (no subnormal arithmetic in silence)
        if (ic1 < 1e-15f && ic1 > -1e-15f) ic1 = 0.0f;
        if (ic2 < 1e-15f && ic2 > -1e-15f) ic2 = 0.0f;
    }
    void reset() { ic1 = ic2 = 0.0f; }
};
struct BiquadF {
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f, z1 = 0.0f, z2 = 0.0f;
    float tick(float x) {
        const float y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }
    void from(const Biquad &q) {                                            // (the Q32 coefficients: exact in a double, then the nearest float)
        const double k = 1.0 / 4294967296.0;
        b0 = static_cast<float>(static_cast<double>(q.b0) * k); b1 = static_cast<float>(static_cast<double>(q.b1) * k);
        b2 = static_cast<float>(static_cast<double>(q.b2) * k); a1 = static_cast<float>(static_cast<double>(q.a1) * k);
        a2 = static_cast<float>(static_cast<double>(q.a2) * k);
    }
    // the cookbook's high shelf (slope 1, as Biquad::high_shelf), designed in single precision: at 6 kHz its poles are far from z = 1
    void high_shelf(float f, float gain_db) {
        const float A = std::pow(10.0f, gain_db * 0.025f), w = 2.0f * kPiF * f / static_cast<float>(kSampleRate), c = std::cos(w);
        const float al = std::sin(w) * 0.5f * 1.41421356f, sA = 2.0f * std::sqrt(A) * al;
        const float n = 1.0f / ((A + 1.0f) - (A - 1.0f) * c + sA);
        b0 = A * ((A + 1.0f) + (A - 1.0f) * c + sA) * n; b1 = -2.0f * A * ((A - 1.0f) + (A + 1.0f) * c) * n; b2 = A * ((A + 1.0f) + (A - 1.0f) * c - sA) * n;
        a1 = 2.0f * ((A - 1.0f) - (A + 1.0f) * c) * n; a2 = ((A + 1.0f) - (A - 1.0f) * c - sA) * n;
    }
    void settle() {
        if (z1 < 1e-15f && z1 > -1e-15f) z1 = 0.0f;
        if (z2 < 1e-15f && z2 > -1e-15f) z2 = 0.0f;
    }
    void reset() { z1 = z2 = 0.0f; }
};
inline q15 eq_out(float v) { return sat16(static_cast<int32_t>(v + (v >= 0.0f ? 0.5f : -0.5f))); }

template <int CH>
class Eq3 : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {CH == 2 ? "Eq3" : "Eq3V", CH == 2 ? Scope::Global : Scope::Voice, CH, CH, EQ_N, false, {"L", "R"}, {"L", "R"},
            {{"low", 0, -150, 150}, {"mid", 0, -150, 150}, {"midf", 84 * kSemi, 36 * kSemi, 120 * kSemi}, {"high", 0, -150, 150}}};
        return i;
    }
    bool init(Memory &) override { update(); return true; }
    void reset() override { for (auto &b : bq_) b.reset(); for (auto &b : hi_) b.reset(); for (auto &b : lo_) b.reset(); for (auto &b : pk_) b.reset(); }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case EQ_LOW: low_ = v; break;
            case EQ_MID: mid_ = v; break;
            case EQ_MIDF: midf_ = v; break;
            case EQ_HIGH: high_ = v; break;
        }
        update();
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
#if ENGINE_EQ_EXACT
        if constexpr (CH == 1) {
            for (int i = 0; i < ctx.frames; i++) {
                q15 l = p.in[0][i];
                for (int s = 0; s < 3; s++) l = bq_[s].tick(l);
                p.out[0][i] = l;
            }
            return;
        }
        for (int i = 0; i < ctx.frames; i++) {
            q15 l = p.in[0][i], r = p.in[1][i];
            for (int s = 0; s < 3; s++) { l = bq_[s].tick(l); r = bq_[3 + s].tick(r); }
            p.out[0][i] = l;
            p.out[1][i] = r;
        }
#else
        if constexpr (CH == 1) {
            for (int i = 0; i < ctx.frames; i++) p.out[0][i] = eq_out(hi_[0].tick(pk_[0].tick(lo_[0].tick(static_cast<float>(p.in[0][i])))));
        } else {
            for (int i = 0; i < ctx.frames; i++) {                            // the two channels side by side: their chains do not wait on each other
                float l = static_cast<float>(p.in[0][i]), r = static_cast<float>(p.in[1][i]);
                l = lo_[0].tick(l); r = lo_[1].tick(r);
                l = pk_[0].tick(l); r = pk_[1].tick(r);
                l = hi_[0].tick(l); r = hi_[1].tick(r);
                p.out[0][i] = eq_out(l);
                p.out[1][i] = eq_out(r);
            }
        }
        for (int c = 0; c < 2; c++) { lo_[c].settle(); pk_[c].settle(); hi_[c].settle(); }
#endif
    }
private:
    BlockMods bm_{(1u << EQ_LOW) | (1u << EQ_MID) | (1u << EQ_HIGH)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    void update() {
#if ENGINE_EQ_EXACT
        const double fm = 440.0 * std::pow(2.0, (midf_ / 256.0 - 69.0) / 12.0);
        for (int c = 0; c < 2; c++) {
            bq_[3 * c].low_shelf(150.0, low_ / 10.0);
            bq_[3 * c + 1].peak(fm, mid_ / 10.0, 0.9);
            bq_[3 * c + 2].high_shelf(6000.0, high_ / 10.0);
        }
#else
        // (single precision: it runs on the audio thread when a value changes)
        const float fm = std::fmin(440.0f * std::exp2f((static_cast<float>(midf_) * (1.0f / 256.0f) - 69.0f) * (1.0f / 12.0f)),
                                   0.45f * static_cast<float>(kSampleRate));   // GrvEP-fusion: under Nyquist (ECO 16 kHz)
        for (int c = 0; c < 2; c++) {                                        // the float sections (they keep their state)
            lo_[c].low_shelf(150.0f, static_cast<float>(low_) * 0.1f);
            pk_[c].peak(fm, static_cast<float>(mid_) * 0.1f, 0.9f);
            hi_[c].high_shelf(6000.0f, static_cast<float>(high_) * 0.1f);
        }
#endif
    }
    Biquad bq_[6];
    EqSvf lo_[2], pk_[2];
    BiquadF hi_[2];
    int32_t low_ = 0, mid_ = 0, midf_ = 84 * kSemi, high_ = 0;
};

/* ------------------------------------------------------------------ Ring modulator / frequency shifter */

template <int CH>
class Shifter : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {CH == 2 ? "Shifter" : "ShifterV", CH == 2 ? Scope::Global : Scope::Voice, CH, CH, SFT_N, false, {"L", "R"}, {"L", "R"},
            {{"mode", 0, 0, 2}, {"freq", 12 * kSemi * 7 + 5 * kSemi, -6 * 12 * kSemi, 14 * 12 * kSemi}, {"mix", 16384, 0, kUnity}}};
        return i;
    }
    bool init(Memory &) override {
        one_hz_ = hz_to_inc(1.0f);
        // (the all-pass coefficients squared, Q30: rounded by the compiler, no arithmetic at run time)
        static constexpr double a1[4] = {0.6923878, 0.9360654322959, 0.9882295226860, 0.9987488452737};
        static constexpr double a2[4] = {0.4021921162426, 0.8561710882420, 0.9722909545651, 0.9952884791278};
        static constexpr int64_t q1[4] = {static_cast<int64_t>(a1[0] * a1[0] * 1073741824.0 + 0.5), static_cast<int64_t>(a1[1] * a1[1] * 1073741824.0 + 0.5),
                                          static_cast<int64_t>(a1[2] * a1[2] * 1073741824.0 + 0.5), static_cast<int64_t>(a1[3] * a1[3] * 1073741824.0 + 0.5)};
        static constexpr int64_t q2[4] = {static_cast<int64_t>(a2[0] * a2[0] * 1073741824.0 + 0.5), static_cast<int64_t>(a2[1] * a2[1] * 1073741824.0 + 0.5),
                                          static_cast<int64_t>(a2[2] * a2[2] * 1073741824.0 + 0.5), static_cast<int64_t>(a2[3] * a2[3] * 1073741824.0 + 0.5)};
        for (int k = 0; k < 4; k++) { c1_[k] = q1[k]; c2_[k] = q2[k]; }
        return true;
    }
    void reset() override { std::memset(st_, 0, sizeof st_); ph_ = 0; d1_[0] = d1_[1] = 0; }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case SFT_MODE: mode_ = v; break;
            case SFT_FREQ: freq_ = v; break;
            case SFT_MIX: mix_ = static_cast<q15>(v); break;
        }
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {   // GrvEP-fusion: SC_HOT (IRAM), a master FX
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        const uint32_t inc = exp2_scale(one_hz_, clampi(freq_, -6 * 12 * kSemi, 14 * 12 * kSemi) * 256 / 12);
        int32_t mv, ms;                                                          // the mix, a line over the block (a cable moves it)
        ml_.begin(p.mod[SFT_MIX], mix_, ctx.frames, &mv, &ms);
        for (int i = 0; i < ctx.frames; i++) {
            const int32_t m = mv >> 8;
            mv += ms;
            ph_ += inc;
            const int32_t c = sine(ph_ + 0x40000000u), s = sine(ph_);
            for (int ch = 0; ch < CH; ch++) {
                const q15 x = p.in[ch][i];
                int32_t y;
                if (mode_ == 0) {
                    y = (static_cast<int32_t>(x) * c) >> 15;
                } else {
                    const int32_t re = chain(c1_, st_[ch][0], x), im = chain(c2_, st_[ch][1], d1_[ch]);   // quadrature pair (the second path sees the input one sample late)
                    d1_[ch] = x;
                    y = mode_ == 1 ? ((re * c + im * s) >> 15) : ((re * c - im * s) >> 15);
                }
                p.out[ch][i] = sat16(x + (((y - x) * m) >> 15));
            }
        }
    }
private:
    BlockMods bm_{(1u << SFT_FREQ)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    // four second-order all-pass sections in z^-2: y[n] = k (x[n] + y[n-2]) - x[n-2]
    static int32_t chain(const int64_t *k, int32_t (*st)[4], int32_t x) {
        int32_t v = x << 4;
        for (int s = 0; s < 4; s++) {
            const int32_t y = static_cast<int32_t>((k[s] * (static_cast<int64_t>(v) + st[s][3]) >> 30) - st[s][1]);
            st[s][1] = st[s][0]; st[s][0] = v;
            st[s][3] = st[s][2]; st[s][2] = y;
            v = y;
        }
        return v >> 4;
    }
    int64_t c1_[4] = {}, c2_[4] = {};
    int32_t st_[2][2][4][4] = {};       // [channel][path][section][x1 x2? see chain: {x[n-1], x[n-2], y[n-1], y[n-2]}]
    int32_t d1_[2] = {};
    int32_t mode_ = 0, freq_ = 12 * kSemi * 7 + 5 * kSemi;
    q15 mix_ = 16384;
    ModLine ml_;
    uint32_t one_hz_ = 0, ph_ = 0;
};

/* ------------------------------------------------------------------ Convolver */

// Impulse-response generators (single precision: a model change runs them on the audio thread): cascades of RBJ biquads run on an impulse, and sums of damped resonances for bodies.
struct DBq {
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
    float tick(float x) { const float y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; }
    void set(float B0, float B1, float B2, float A0, float A1, float A2) { b0 = B0 / A0; b1 = B1 / A0; b2 = B2 / A0; a1 = A1 / A0; a2 = A2 / A0; z1 = z2 = 0; }
    static float w(float f) { return 2.0f * kPiF * f / static_cast<float>(kSampleRate); }
    void lp(float f, float Q) { const float w0 = w(f), al = std::sin(w0) / (2 * Q), c = std::cos(w0); set((1 - c) / 2, 1 - c, (1 - c) / 2, 1 + al, -2 * c, 1 - al); }
    void hp(float f, float Q) { const float w0 = w(f), al = std::sin(w0) / (2 * Q), c = std::cos(w0); set((1 + c) / 2, -(1 + c), (1 + c) / 2, 1 + al, -2 * c, 1 - al); }
    void bp(float f, float Q) { const float w0 = w(f), al = std::sin(w0) / (2 * Q), c = std::cos(w0); set(al, 0, -al, 1 + al, -2 * c, 1 - al); }
    void pk(float f, float db, float Q) { const float A = std::pow(10.0f, db * 0.025f), w0 = w(f), al = std::sin(w0) / (2 * Q), c = std::cos(w0); set(1 + al * A, -2 * c, 1 - al * A, 1 + al / A, -2 * c, 1 - al / A); }
};

void make_ir(int which, int taps, float *out) {
    for (int i = 0; i < taps; i++) out[i] = 0;
    auto cascade = [&](DBq *f, int n) {
        for (int i = 0; i < taps; i++) { float x = i == 0 ? 1.0f : 0.0f; for (int k = 0; k < n; k++) x = f[k].tick(x); out[i] += x; }
    };
    auto resonators = [&](const float (*m)[3], int n, float direct) {          // {freq, Q, gain}
        out[0] += direct;
        for (int k = 0; k < n; k++) {
            DBq f; f.bp(m[k][0], m[k][1]);
            for (int i = 0; i < taps; i++) out[i] += m[k][2] * f.tick(i == 0 ? 1.0f : 0.0f);
        }
    };
    switch (which) {
        case CNVIR_CAB_1X12: { DBq f[5]; f[0].hp(85, 0.7f); f[1].pk(115, 5, 1.2f); f[2].pk(2300, 6, 1.1f); f[3].lp(5200, 0.8f); f[4].lp(6500, 0.7f); cascade(f, 5); } break;
        case CNVIR_CAB_4X12: { DBq f[6]; f[0].hp(70, 0.7f); f[1].pk(95, 6, 1.1f); f[2].pk(420, -4, 1.0f); f[3].pk(2000, 5, 1.0f); f[4].lp(4400, 0.9f); f[5].lp(5200, 0.8f); cascade(f, 6); } break;
        case CNVIR_CAB_BRIGHT: { DBq f[4]; f[0].hp(130, 0.7f); f[1].pk(3500, 5, 1.0f); f[2].lp(7200, 0.7f); f[3].pk(800, -2, 0.9f); cascade(f, 4); } break;
        case CNVIR_CAB_DARK: { DBq f[4]; f[0].hp(95, 0.7f); f[1].pk(700, 4, 0.9f); f[2].lp(3000, 0.7f); f[3].lp(3600, 0.7f); cascade(f, 4); } break;
        case CNVIR_ACOUSTIC: { static const float m[5][3] = {{100, 7, 1.4f}, {205, 9, 1.1f}, {410, 10, 0.8f}, {1200, 8, 0.55f}, {2900, 6, 0.35f}}; resonators(m, 5, 0.35f); } break;
        case CNVIR_VIOLIN: { static const float m[7][3] = {{290, 14, 1.2f}, {460, 16, 1.0f}, {540, 18, 0.9f}, {750, 16, 0.7f}, {1100, 14, 0.5f}, {2800, 9, 0.45f}, {3600, 8, 0.3f}}; resonators(m, 7, 0.3f); } break;
        case CNVIR_DRUM: { static const float m[3][3] = {{185, 12, 1.5f}, {330, 14, 0.8f}, {620, 12, 0.5f}}; resonators(m, 3, 0.4f); } break;
        default: { DBq f[3]; f[0].hp(400, 0.9f); f[1].lp(3400, 0.9f); f[2].pk(1500, 5, 1.2f); cascade(f, 3); } break;
    }
    float e = 0;
    for (int i = 0; i < taps; i++) e += out[i] * out[i];
    const float norm = e > 1e-12f ? 1.0f / std::sqrt(e) : 1.0f;
    for (int i = 0; i < taps; i++) out[i] *= norm;
}

// The IR as q15 taps (what the Convolver plays): make_ir, clamped and rounded. -32768 is never produced, so a sum of 512 products always
// fits the 40-bit accumulator of the S3's PIE.
void ir_q15(int which, int len, int16_t *out) {
    float d[kConvMaxTaps];
    make_ir(which, len, d);
    for (int i = 0; i < kConvMaxTaps; i++) out[i] = i < len ? static_cast<int16_t>(std::lroundf(std::fmax(-1.0f, std::fmin(1.0f, d[i])) * 32767.0f)) : 0;
}

// sl / sr = the sums of t[j] * xl[j] / xr[j], j < 8 * nvec (all 16-byte aligned). The PIE kernel gives the same integers as the C loop.
#if SC_FFT_PIE
inline int64_t accx40(int32_t lo, int32_t hi) { return static_cast<int64_t>(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(hi & 0xff))) << 32 | static_cast<uint32_t>(lo)); }
inline void conv_dot2(const int16_t *xl, const int16_t *xr, const int16_t *t, int nvec, int64_t &sl, int64_t &sr) {
    alignas(16) int32_t acc[4];
    pie_conv2_s16(xl, xr, t, nvec, acc);
    sl = accx40(acc[0], acc[1]);
    sr = accx40(acc[2], acc[3]);
}
#else
inline void conv_dot2(const int16_t *xl, const int16_t *xr, const int16_t *t, int nvec, int64_t &sl, int64_t &sr) {
    int64_t a = 0, b = 0;
    for (int j = 0; j < 8 * nvec; j++) { a += static_cast<int32_t>(t[j]) * xl[j]; b += static_cast<int32_t>(t[j]) * xr[j]; }
    sl = a; sr = b;
}
#endif

// Direct-form convolution laid out for 16-byte aligned 8-lane loads: the input history of each channel is linear (blocks are written at an
// advancing position; when the buffer is full, the last kPre samples move to its front: once every kRun / frames blocks, because a move per
// block cost ~30k cycles with the buffers in PSRAM), and the taps are stored reversed in 8 copies, copy `off` shifted right by `off` with
// zeros around. Output i reads its window from the 8-sample boundary at or before its first sample, with the copy that matches the offset.
class Convolver : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Convolver", Scope::Global, 2, 2, CNV_N, false, {"L", "R"}, {"L", "R"},
            {{"ir", CNVIR_CAB_1X12, 0, CNVIR_COUNT - 1}, {"length", 256, 16, kConvMaxTaps}, {"mix", kUnity, 0, kUnity}, {"level", 16384, 0, kUnity}}};
        return i;
    }
    bool init(Memory &m) override {                         // control time: the default IR may be computed here
        ph_ = m.fast->alloc_array<int16_t>(8 * kPh);
        hl_ = m.fast->alloc_array<int16_t>(kHist);
        hr_ = m.fast->alloc_array<int16_t>(kHist);
        if (!ph_ || !hl_ || !hr_) return false;
        ir_q15(CNVIR_CAB_1X12, 256, pend_);
        commit(256);
        return true;
    }
    void reset() override { std::memset(hl_, 0, kHist * sizeof(int16_t)); std::memset(hr_, 0, kHist * sizeof(int16_t)); wp_ = kPre; }
    void set_param(int idx, int32_t v) override {
        switch (idx) {
            case CNV_MIX: mix_ = static_cast<q15>(v); break;
            case CNV_LEVEL: level_ = static_cast<q15>(v); break;
            default: break;                                  // IR and length arrive as taps (set_blob)
        }
    }
    void set_blob(const void *data, size_t bytes) override {
        if (bytes < sizeof(ConvBlob) - sizeof(ConvBlob::tap)) return;
        const ConvBlob *b = static_cast<const ConvBlob *>(data);
        const int total = b->total, start = b->start;
        if (total < 1 || total > kConvMaxTaps || start >= total) return;
        const int count = b->count < kConvChunk ? b->count : kConvChunk;
        for (int i = 0; i < count && start + i < total; i++) pend_[start + i] = b->tap[i] == -32768 ? -32767 : b->tap[i];   // (40-bit sums)
        if (start + count >= total) commit(total);
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const int n = ctx.frames, len = len_;
        if (wp_ + n > kPre + kRun) {                             // full: the last kPre samples go to the front
            std::memmove(hl_, hl_ + wp_ - kPre, kPre * sizeof(int16_t));
            std::memmove(hr_, hr_ + wp_ - kPre, kPre * sizeof(int16_t));
            wp_ = kPre;
        }
        const int w = wp_;
        std::memcpy(hl_ + w, p.in[0], n * sizeof(int16_t));
        std::memcpy(hr_ + w, p.in[1], n * sizeof(int16_t));
        int32_t mv, ms;                                                          // the mix, a line over the block (a cable moves it)
        ml_.begin(p.mod[CNV_MIX], mix_, n, &mv, &ms);
        for (int i = 0; i < n; i++) {
            const int32_t m = mv >> 8;
            mv += ms;
            const int s = w + i - len + 1, a = s & ~7, off = s & 7;
            int64_t sl, sr;
            conv_dot2(hl_ + a, hr_ + a, ph_ + off * kPh, (off + len + 7) >> 3, sl, sr);
            const int32_t l = hl_[w + i], r = hr_[w + i];
            const int32_t cl = static_cast<int32_t>((sl >> 15) * level_ >> 14), cr = static_cast<int32_t>((sr >> 15) * level_ >> 14);   // level 0.5 = x1
            p.out[0][i] = sat16(l + (((sat16(cl) - l) * m) >> 15));
            p.out[1][i] = sat16(r + (((sat16(cr) - r) * m) >> 15));
        }
        wp_ = w + n;
    }
private:
    static constexpr int kPre = kConvMaxTaps;               // history kept when the buffer wraps (a multiple of 8)
    static constexpr int kRun = 1024 > 4 * kBlock ? 1024 : 4 * kBlock;   // room for new blocks before the next move (a multiple of 8)
    static constexpr int kHist = kPre + kRun + 8;           // + the zero-tap overrun of the last window
    static constexpr int kPh = kConvMaxTaps + 8;            // one shifted copy of the taps (a multiple of 8)
    // The pending IR becomes the played one: the 8 shifted, reversed copies. ~10k cycles on the audio thread, once per IR change.
    void commit(int len) {
        std::memset(ph_, 0, 8 * kPh * sizeof(int16_t));
        for (int off = 0; off < 8; off++)
            for (int j = 0; j < len; j++) ph_[off * kPh + off + j] = pend_[len - 1 - j];
        len_ = len;
    }
    int16_t *ph_ = nullptr, *hl_ = nullptr, *hr_ = nullptr;
    int16_t pend_[kConvMaxTaps] = {};
    int len_ = 256, wp_ = kPre;                              // wp_: where the next block is written (history before it)
    q15 mix_ = kUnity, level_ = 16384;
    ModLine ml_;
};

/* ------------------------------------------------------------------ Comb (tuned resonator, voice scope) */

class TunedComb : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"TunedComb", Scope::Voice, 2, 1, CMB_N, false, {"in", "pitch"}, {"out"},
            {{"tune", 60 * kSemi, 12 * kSemi, 127 * kSemi}, {"feedback", 26000, -31000, 31000}, {"damp", 110 * kSemi, 40 * kSemi, 135 * kSemi},
             {"interval", 0, 0, 24}, {"mix", 16384, 0, kUnity}}};
        return i;
    }
    bool init(Memory &m) override {
        a4_ = inc_a4();
        const int room = kSampleRate / 20 + 8;                                                   // down to 20 Hz
        return a_.init(*m.fast, room) && b_.init(*m.fast, room);
    }
    void reset() override { a_.clear(); b_.clear(); lpa_ = lpb_ = 0; }
    void set_param(int idx, int32_t v) override {
        switch (idx) {
            case CMB_TUNE: tune_ = v; break;
            case CMB_FEEDBACK: fb_ = static_cast<q15>(v); break;
            case CMB_DAMP: damp_ = v; break;
            case CMB_INTERVAL: interval_ = v; break;
            case CMB_MIX: mix_ = static_cast<q15>(v); break;
        }
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {   // GrvEP-fusion: SC_HOT (IRAM), a master FX
        const int n = ctx.frames;
        const q15 *cv = p.in[1];
        const int32_t pitch = tune_ + scaled(cv[0], kPitchCvSpan);                                    // tune (middle C = follow the key as is) + the key's offset from middle C
        const uint32_t inc = pitch_to_inc(pitch, a4_), incb = pitch_to_inc(pitch + interval_ * kSemi, a4_);
        const uint32_t da = delay_of(inc), db = delay_of(incb);
        const uint32_t k = svf_g(pitch_to_inc(damp_, a4_));                                          // tan(pi fc / fs) in Q28, used as a one-pole weight
        const int32_t lp = static_cast<int32_t>((static_cast<uint64_t>(k) << 30) / ((1ull << 28) + k) >> 0);   // g / (1 + g) in Q30
        const int32_t norm = 32767 - (fb_ < 0 ? -fb_ : fb_);
        int32_t mv, ms;                                                          // the mix, a line over the block (a cable moves it)
        ml_.begin(p.mod[CMB_MIX], mix_, n, &mv, &ms);
        for (int i = 0; i < n; i++) {
            const int32_t m = mv >> 8;
            mv += ms;
            const q15 x = p.in[0][i];
            const q15 ya = a_.read_hermite(da);
            lpa_ += static_cast<int32_t>((static_cast<int64_t>(to_q23(ya) - lpa_) * lp) >> 30);
            a_.write(sat16(x + mul15(from_q23(lpa_), fb_)));
            int32_t wet = ya;
            if (interval_ > 0) {
                const q15 yb = b_.read_hermite(db);
                lpb_ += static_cast<int32_t>((static_cast<int64_t>(to_q23(yb) - lpb_) * lp) >> 30);
                b_.write(sat16(x + mul15(from_q23(lpb_), fb_)));
                wet = (wet + yb) >> 1;
            }
            const int32_t wn = (wet * norm) >> 14;                                                 // loudness compensation for the feedback gain
            p.out[0][i] = sat16(x + (((sat16(wn) - x) * m) >> 15));
        }
    }
private:
    static int32_t to_q23(q15 v) { return static_cast<int32_t>(v) << 8; }
    static q15 from_q23(int32_t v) { return sat16(v >> 8); }
    static uint32_t delay_of(uint32_t inc) {
        const uint64_t d = inc ? (1ull << 48) / inc : 0;
        const uint64_t lo = 3u << 16, hi = static_cast<uint64_t>(kSampleRate / 20) << 16;
        return static_cast<uint32_t>(d < lo ? lo : (d > hi ? hi : d));
    }
    DelayLine a_, b_;
    uint32_t a4_ = 0;
    int32_t tune_ = 60 * kSemi, damp_ = 110 * kSemi, interval_ = 0, lpa_ = 0, lpb_ = 0;
    q15 fb_ = 26000, mix_ = 16384;
    ModLine ml_;
};

/* ------------------------------------------------------------------ Gain */

// Gain and Glitch stay in this unnamed namespace with the others: a class with external linkage makes its in-class SC_HOT bodies comdat
// functions, whose literal pools the linker places after them in IRAM ("l32r: literal placed after use", the HWV2 link, 2026-11-29).
template <int CH>
class Gain : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {CH == 2 ? "Gain" : "GainV", CH == 2 ? Scope::Global : Scope::Voice, CH, CH, GAIN_N, false, {"L", "R"}, {"L", "R"},
            {{"level", kUnity, 0, kUnity}, {"trim", 0, -240, 240}}};
        return i;
    }
    void reset() override { ml_ = ModLine{}; }
    void set_param(int idx, int32_t v) override {
        switch (idx) {
            case GAIN_LEVEL: lvl_ = clampi(v, 0, kUnity); break;
            case GAIN_TRIM: trim_ = static_cast<int32_t>(std::lround(4096.0 * std::pow(10.0, clampi(v, -240, 240) / 200.0))); break;   // Q12
        }
    }
    SC_HOT_X void process(const ProcessCtx &ctx, const Ports &p) override {
        const int n = ctx.frames;
        const q15 *m = p.mod[GAIN_LEVEL];
        const int32_t t = trim_;
        if (!m) {                                                            // a constant gain: level x trim, Q12
            ml_.fresh = true;
            const int32_t g = (lvl_ * t + (1 << 14)) >> 15;
            for (int ch = 0; ch < CH; ch++) {
                const q15 *in = p.in[ch];
                q15 *out = p.out[ch];
                if (g == 4096) { if (out != in) std::memcpy(out, in, sizeof(q15) * n); continue; }
                for (int i = 0; i < n; i++) out[i] = sat16((in[i] * g + 2048) >> 12);
            }
            return;
        }
        if (!slow_mod(p, GAIN_LEVEL)) {                                      // a fast source: the level every sample (amplitude modulation)
            for (int i = 0; i < n; i++) {
                const int32_t l = clampi(lvl_ + m[i], 0, kUnity);
                for (int ch = 0; ch < CH; ch++) out_at(p, ch, i, l, t);
            }
            ml_.last = clampi(lvl_ + m[n - 1], 0, kUnity);                   // (a slow block after it starts its line here)
            ml_.fresh = false;
            return;
        }
        int32_t lv, ls;
        ml_.begin(m, lvl_, n, &lv, &ls);
        for (int i = 0; i < n; i++) {
            const int32_t l = lv >> 8;
            lv += ls;
            for (int ch = 0; ch < CH; ch++) out_at(p, ch, i, l, t);
        }
    }
private:
    static inline void out_at(const Ports &p, int ch, int i, int32_t l, int32_t t) {
        const int32_t y = (p.in[ch][i] * l) >> 15;
        p.out[ch][i] = t == 4096 ? static_cast<q15>(y) : sat16((y * t + 2048) >> 12);
    }
    int32_t lvl_ = kUnity, trim_ = 4096;
    ModLine ml_;
};

/* ------------------------------------------------------------------ Glitch */

class Glitch : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Glitch", Scope::Global, 2, 2, GLT_N, false, {"L", "R"}, {"L", "R"},
            {{"mode", GLTM_REPEAT, 0, GLTM_STOP}, {"act", 0, 0, kUnity}, {"div", 5, 0, GLITCH_DIVS - 1}, {"mix", kUnity, 0, kUnity}, {"decay", 0, 0, kUnity},
             {"auto", 0, 0, 1}, {"prob", kUnity / 2, 0, kUnity}}};   // GrvEP-fusion: auto, prob
        return i;
    }
    ~Glitch() override { for (q15 *b : buf_) if (heap_ && b) heap_->free(b); }
    bool init(Memory &m) override {
        size_ = kGlitchMaxMs * kSampleRate / 1000;
        heap_ = m.bulk;
        for (q15 *&b : buf_) {
            b = m.bulk->alloc_array<q15>(static_cast<uint32_t>(size_));
            if (!b) return false;
        }
        clear();
        return true;
    }
    void reset() override { clear(); }
    void set_param(int idx, int32_t v) override {
        switch (idx) {
            case GLT_MODE: mode_ = clampi(v, 0, GLTM_STOP); break;
            case GLT_ACT: act_ = v; break;
            case GLT_DIV: div_ = clampi(v, 0, GLITCH_DIVS - 1); break;
            case GLT_MIX: mix_ = clampi(v, 0, kUnity); break;
            case GLT_DECAY: decay_ = clampi(v, 0, kUnity); break;
            case GLT_AUTO: auto_ = v != 0; break;                             // GrvEP-fusion
            case GLT_PROB: prob_ = clampi(v, 0, kUnity); break;
        }
    }
    SC_HOT_X void process(const ProcessCtx &ctx, const Ports &p) override {
        const int n = ctx.frames;
        const q15 *ma = p.mod[GLT_ACT];
        bpm_ = ctx.transport && ctx.transport->bpm > 0 ? ctx.transport->bpm : 120;
        bool on = !auto_ && act_ + (ma ? ma[n - 1] : 0) >= kUnity / 2;      // (read once a block: Act is a switch)
        if (auto_) on = auto_tick(ctx, n, ma ? ma[n - 1] : 0);               // GrvEP-fusion: a draw at each beat, Act's modulation added to Prob
        if (on && !active_) start();
        active_ = on;
        int32_t mv, ms;
        ml_.begin(p.mod[GLT_MIX], mix_, n, &mv, &ms);
        if (!active_ && xf_ == 0) {                                          // idle: the input through, and into the buffer
            for (int i = 0; i < n; i++) {
                const q15 l = p.in[0][i], r = p.in[1][i];
                buf_[0][w_] = l; buf_[1][w_] = r;
                if (++w_ == size_) w_ = 0;
                p.out[0][i] = l; p.out[1][i] = r;
            }
            return;
        }
        const int fade = fade_len();
        for (int i = 0; i < n; i++) {
            const q15 l = p.in[0][i], r = p.in[1][i];
            int32_t gl, gr;
            next(gl, gr, l, r, fade);
            if (active_ ? xf_ < fade : xf_ > 0) xf_ += active_ ? 1 : -1;
            const int32_t a = ((mv >> 8) * xf_) / fade;                      // the glitch's share: Mix x the Act fade
            mv += ms;
            if (a >= kUnity) { p.out[0][i] = sat16(gl); p.out[1][i] = sat16(gr); continue; }   // (all glitch: none of the input leaks)
            p.out[0][i] = sat16(l + (((gl - l) * a) >> 15));
            p.out[1][i] = sat16(r + (((gr - r) * a) >> 15));
        }
    }
private:
    // GrvEP-fusion: Auto. The beat this block ends in (the machine clock's position while it runs, else a count of its own at its tempo);
    // a new beat draws whether the glitch plays it (the chance Prob). The slice is the Div before the beat.
    bool auto_tick(const ProcessCtx &ctx, int n, int32_t mod) {
        int64_t beat;
        if (ctx.transport && ctx.transport->running && ctx.transport->inc_q32) {
            beat = static_cast<int64_t>((ctx.transport->beat_q32 + ctx.transport->inc_q32 * static_cast<uint64_t>(n)) >> 32);
        } else {
            own_ += static_cast<uint64_t>(n) * ((static_cast<uint64_t>(bpm_) << 32) / (60ull * static_cast<uint64_t>(kSampleRate)));
            beat = static_cast<int64_t>(own_ >> 32);
        }
        if (beat != beat_) {
            beat_ = beat;
            rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5;
            auto_on_ = static_cast<int32_t>(rng_ >> 17) < prob_ + mod;
            if (auto_on_ && active_) start();                               // (a beat after a beat: the slice taken again here)
        }
        return auto_on_;
    }
    // A Div as samples at the clock's tempo (1/48 beats per division): at most the buffer, at least four fades.
    int div_len() const {
        static const uint8_t units[GLITCH_DIVS] = {96, 48, 32, 24, 16, 12, 8, 6, 4, 3};
        const int64_t len = static_cast<int64_t>(units[div_]) * 60 * kSampleRate / (48 * static_cast<int64_t>(bpm_));
        return static_cast<int>(len < 4 * fade_len() ? 4 * fade_len() : (len > size_ ? size_ : len));
    }
    static int fade_len() {   // GrvEP-fusion: not constexpr (kSampleRate is a run-time variable here)
    return kSampleRate / 750 > 8 ? kSampleRate / 750 : 8; }   // (64 samples at 48 kHz: 1.3 ms)
    void clear() {
        for (q15 *b : buf_) if (b) std::memset(b, 0, sizeof(q15) * static_cast<size_t>(size_));
        w_ = 0; active_ = false; xf_ = 0; k_ = 0; ml_ = ModLine{};
    }
    void start() {                                                           // Act on: the slice ends here (Repeat, Reverse), or the tape starts slowing
        run_ = mode_;
        len_ = div_len();
        end_ = w_;
        k_ = 0;
        pass_g_ = kUnity;
        lag_ = 0;
        speed_ = 1 << 24;
        dspeed_ = (1 << 24) / len_;
    }
    int wrap(int i) const { return i < 0 ? i + size_ : (i >= size_ ? i - size_ : i); }
    // The glitch's sample (gl, gr) for this input sample (l, r). The buffer takes the input while Act is off and in Stop (the tape keeps
    // running into it); Repeat and Reverse hold it, so their slice stays whole.
    SC_HOT_X void next(int32_t &gl, int32_t &gr, q15 l, q15 r, int fade) {
        if (!active_ || run_ == GLTM_STOP) { buf_[0][w_] = l; buf_[1][w_] = r; if (++w_ == size_) w_ = 0; }
        if (run_ == GLTM_STOP) {
            if (speed_ == 0) { gl = gr = 0; return; }
            lag_ += static_cast<uint32_t>(((1 << 24) - speed_) >> 8);       // the read head falls behind the write head (Q16 samples)
            speed_ = speed_ > dspeed_ ? speed_ - dspeed_ : 0;
            const int d = static_cast<int>(lag_ >> 16), f = static_cast<int>((lag_ & 0xffff) >> 1);
            const int a = wrap(w_ - 1 - d), b = wrap(a - 1);
            const int32_t g = speed_ >= (1 << 21) ? kUnity : speed_ >> 6;    // (the last eighth fades: no thump at the halt)
            const int32_t xl = buf_[0][a] + (((buf_[0][b] - buf_[0][a]) * f) >> 15), xr = buf_[1][a] + (((buf_[1][b] - buf_[1][a]) * f) >> 15);
            gl = (xl * g) >> 15; gr = (xr * g) >> 15;
            return;
        }
        // Repeat / Reverse: sample k_ of the slice [end_ - len_, end_), forwards or backwards, in a window that fades both its ends
        const int at = run_ == GLTM_REPEAT ? wrap(end_ - len_ + k_) : wrap(end_ - 1 - k_);
        const int edge = k_ < len_ - 1 - k_ ? k_ : len_ - 1 - k_;
        const int32_t win = edge >= fade ? pass_g_ : (pass_g_ * edge) / fade;
        gl = (buf_[0][at] * win) >> 15; gr = (buf_[1][at] * win) >> 15;
        if (++k_ >= len_) {                                                  // a pass ends: the next, quieter by Dec, at the Div of now
            k_ = 0;
            pass_g_ = (pass_g_ * (kUnity - decay_)) >> 15;
            len_ = div_len();
        }
    }
    Heap *heap_ = nullptr;
    q15 *buf_[2] = {nullptr, nullptr};
    int size_ = 0, w_ = 0;
    int32_t mode_ = GLTM_REPEAT, act_ = 0, div_ = 5, mix_ = kUnity, decay_ = 0, bpm_ = 120;
    bool active_ = false;
    bool auto_ = false, auto_on_ = false;                                    // GrvEP-fusion: Auto
    int32_t prob_ = kUnity / 2;
    int64_t beat_ = -1;
    uint64_t own_ = 0;
    uint32_t rng_ = 0x2545F491u;
    int xf_ = 0;                                                             // the Act fade, 0 .. fade_len()
    int32_t run_ = GLTM_REPEAT, len_ = 1, end_ = 0, k_ = 0, pass_g_ = kUnity;
    uint32_t lag_ = 0;                                                       // Stop: how far the read head is behind, Q16 samples
    int32_t speed_ = 1 << 24, dspeed_ = 1;                                   //       its speed (Q24, 1 = the tape's) and its fall per sample
    ModLine ml_;
};

/* ------------------------------------------------------------------ DGlitch (GrvEP-fusion) */

class DGlitch : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"DGlitch", Scope::Global, 2, 2, DGL_N, false, {"L", "R"}, {"L", "R"},
            {{"type", DGT_ALL, 0, DGT_ALL}, {"density", kUnity * 2 / 5, 0, kUnity}, {"destroy", kUnity / 2, 0, kUnity}, {"mix", kUnity, 0, kUnity}}};
        return i;
    }
    ~DGlitch() override { for (q15 *b : buf_) if (heap_ && b) heap_->free(b); }
    bool init(Memory &m) override {
        heap_ = m.bulk;
        for (q15 *&b : buf_) {
            b = m.bulk->alloc_array<q15>(static_cast<uint32_t>(kLen));
            if (!b) return false;
        }
        reset();
        return true;
    }
    void reset() override {
        for (q15 *b : buf_) if (b) std::memset(b, 0, sizeof(q15) * kLen);
        w_ = 0; ev_ = false; env_ = 0; cnt_ = 0; ml_ = ModLine{};
    }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case DGL_TYPE: type_ = clampi(v, 0, DGT_ALL); break;
            case DGL_DENSITY: dens_ = clampi(v, 0, kUnity); break;
            case DGL_DESTROY: dest_ = clampi(v, 0, kUnity); break;
            case DGL_MIX: mix_ = clampi(v, 0, kUnity); break;
        }
    }
    SC_HOT_X void process(const ProcessCtx &ctx, const Ports &p) override {
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        const int n = ctx.frames;
        const q15 *md = p.mod[DGL_DESTROY];
        d_ = static_cast<float>(clampi(dest_ + (md ? md[n - 1] : 0), 0, kUnity)) / kUnity;
        int32_t mv, ms;
        ml_.begin(p.mod[DGL_MIX], mix_, n, &mv, &ms);
        for (int i = 0; i < n; i++) {
            const q15 l = p.in[0][i], r = p.in[1][i];
            buf_[0][w_] = l; buf_[1][w_] = r;
            if (--cnt_ <= 0) { if (ev_) { ev_ = false; cnt_ = gap(); } else if (dens_ > 0) start(); else cnt_ = kSampleRate / 20; }
            env_ += ev_ ? (env_ < kRamp ? 1 : 0) : (env_ > 0 ? -1 : 0);
            const int32_t mx = mv >> 8;
            mv += ms;
            if (env_ == 0) { p.out[0][i] = l; p.out[1][i] = r; w_ = (w_ + 1) & kMask; continue; }
            int32_t gl, gr;
            wet(l, r, gl, gr);
            const int32_t a = (mx * env_) / kRamp;
            p.out[0][i] = sat16(l + (((gl - l) * a) >> 15));
            p.out[1][i] = sat16(r + (((gr - r) * a) >> 15));
            w_ = (w_ + 1) & kMask;
        }
    }
private:
    BlockMods bm_{(1u << DGL_DENSITY)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    static constexpr int kLen = 8192, kMask = kLen - 1, kRamp = 24;        // the history (~186 ms at 44.1 kHz), the accidents' fade
    uint32_t rnd() { rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5; return rng_; }
    float frand() { return static_cast<float>(rnd() >> 8) * (1.0f / 16777216.0f); }
    int ms(float v) const { return static_cast<int>(v * static_cast<float>(kSampleRate) * 0.001f); }
    // The silence between two accidents: ~2.5 s at a low density .. ~5 ms at the top, +-70 % at random.
    int gap() {
        const float u = 1.0f - static_cast<float>(dens_) / kUnity;
        return ms((2500.0f * u * u * u + 5.0f) * (0.3f + 1.4f * frand())) + 1;
    }
    void start() {
        ev_ = true;
        run_ = type_ == DGT_ALL ? static_cast<int>(rnd() % DGT_ALL) : type_;
        cnt_ = ms((20.0f + 180.0f * frand()) * (0.4f + 0.8f * d_)) + kRamp;
        k_ = 0; sub_ = 0;
        switch (run_) {
            case DGT_STUT:                                                   // a loop of the last 90 .. 3 ms
                len_ = ms((90.0f - 87.0f * d_) * (0.6f + 0.4f * frand())); if (len_ < 16) len_ = 16;
                from_ = (w_ - len_) & kMask;
                break;
            case DGT_SKIP: off_ = ms(10.0f + 160.0f * frand()); break;       // the read head jumps back
            case DGT_BITS: break;
            case DGT_DROP: gate_ = false; break;
            default: break;
        }
    }
    SC_HOT_X void wet(q15 l, q15 r, int32_t &gl, int32_t &gr) {
        switch (run_) {
            case DGT_STUT: {
                const int at = (from_ + k_) & kMask, e = k_ < len_ - 1 - k_ ? k_ : len_ - 1 - k_;
                const int32_t g = e >= 8 ? 32768 : e * 4096;                   // (8 samples at each end of the loop)
                gl = (buf_[0][at] * g) >> 15; gr = (buf_[1][at] * g) >> 15;
                if (++k_ >= len_) k_ = 0;
                return;
            }
            case DGT_SKIP: {
                if (++sub_ >= ms(200.0f - 190.0f * d_) + 1) { sub_ = 0; off_ = ms(5.0f + 175.0f * frand()); }   // (a stuck CD: it jumps again)
                const int at = (w_ - off_) & kMask;
                gl = buf_[0][at]; gr = buf_[1][at];
                return;
            }
            case DGT_BITS: {
                if (sub_-- <= 0) {                                           // held 1 .. ~40 samples (the rate), 12 .. 2 bits
                    sub_ = static_cast<int>(1.0f + 40.0f * d_ * d_ * (0.5f + frand()));
                    const int sh = 4 + static_cast<int>(10.0f * d_);
                    hl_ = (l >> sh) << sh; hr_ = (r >> sh) << sh;
                }
                gl = hl_; gr = hr_;
                return;
            }
            case DGT_DROP: {
                if (sub_-- <= 0) {                                           // packets of 2 .. 20 ms, cut for a share that grows with Destroy
                    gate_ = frand() < 0.15f + 0.8f * d_;
                    sub_ = ms(2.0f + 18.0f * frand());
                }
                gl = gate_ ? 0 : l; gr = gate_ ? 0 : r;
                return;
            }
            default: {                                                       // ERR: bits flipped at random, a sample held now and then
                gl = l; gr = r;
                if (frand() < 0.002f + 0.08f * d_ * d_) {
                    const int b = static_cast<int>(rnd() % static_cast<uint32_t>(6 + static_cast<int>(9.0f * d_)));   // (bit 5 .. 14)
                    hl_ = l ^ (1 << b); hr_ = r ^ (1 << (b ^ 1));
                    sub_ = static_cast<int>(frand() * 12.0f * d_);
                }
                if (sub_ > 0) { sub_--; gl = hl_; gr = hr_; }
                return;
            }
        }
    }
    Heap *heap_ = nullptr;
    q15 *buf_[2] = {nullptr, nullptr};
    int w_ = 0;
    int32_t type_ = DGT_ALL, dens_ = kUnity * 2 / 5, dest_ = kUnity / 2, mix_ = kUnity;
    float d_ = 0.5f;
    bool ev_ = false, gate_ = false;
    int env_ = 0, cnt_ = 0, run_ = DGT_STUT, k_ = 0, sub_ = 0, len_ = 16, from_ = 0, off_ = 0;
    int32_t hl_ = 0, hr_ = 0;
    uint32_t rng_ = 0x6C8E9CF5u;
    ModLine ml_;
};

/* ------------------------------------------------------------------ Erosion (GrvEP-fusion) */

class Erosion : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Erosion", Scope::Global, 2, 2, ERO_N, false, {"L", "R"}, {"L", "R"},
            {{"mode", EROM_NOISE, 0, EROM_WIDE}, {"freq", 12 * kSemi * 11, 12 * kSemi * 4, 12 * kSemi * 15}, {"width", kUnity / 2, 0, kUnity},
             {"amount", kUnity / 4, 0, kUnity}, {"mix", kUnity, 0, kUnity}}};
        return i;
    }
    bool init(Memory &) override { reset(); return true; }
    void reset() override {
        std::memset(line_, 0, sizeof line_);
        w_ = 0; ph_ = 0; ic_[0][0] = ic_[0][1] = ic_[1][0] = ic_[1][1] = 0.0f; ml_ = ModLine{};
    }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case ERO_MODE: mode_ = clampi(v, 0, EROM_WIDE); break;
            case ERO_FREQ: freq_ = v; break;
            case ERO_WIDTH: width_ = clampi(v, 0, kUnity); break;
            case ERO_AMOUNT: amt_ = clampi(v, 0, kUnity); break;
            case ERO_MIX: mix_ = clampi(v, 0, kUnity); break;
        }
    }
    SC_HOT_X void process(const ProcessCtx &ctx, const Ports &p) override {   // GrvEP-fusion: SC_HOT_X (the flash) since 2026-12-24: its 1.3 KB of IRAM = heap
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        const int n = ctx.frames;
        const float sr = static_cast<float>(kSampleRate);
        // the block's values: the frequency (Hz), the amount (its cable added at the block's end), the deviation in samples
        // GrvEP-fusion: the frequency's and the band's coefficients only when the knobs or the rate change (exp2 / tan / sqrt each
        // sub-block cost the module ~0.17 of the board's audio block)
        if (freq_ != cf_ || width_ != cw_ || sr != csr_) {
            cf_ = freq_; cw_ = width_; csr_ = sr;
            hz_ = std::fmin(std::exp2(static_cast<float>(freq_) / (12.0f * kSemi)), 0.45f * sr);
            const float wq = static_cast<float>(width_) / kUnity;
            const float q = 12.0f * std::exp2(-wq * 4.9f);
            const float g = std::tan(3.14159265f * hz_ / sr);
            k_ = 1.0f / q;
            a1_ = 1.0f / (1.0f + g * (g + k_)); a2_ = g * a1_; a3_ = g * a2_;
            norm_ = std::fmin(6.0f, std::sqrt(q * sr / (3.14159265f * hz_)) * 0.6f);
            inc_ = static_cast<uint32_t>(hz_ * 4294967296.0f / sr);
        }
        const float a1 = a1_, a2 = a2_, a3 = a3_, k = k_, norm = norm_;
        const uint32_t inc = inc_;
        const q15 *ma = p.mod[ERO_AMOUNT];
        const int32_t a = clampi(amt_ + (ma ? ma[n - 1] : 0), 0, kUnity);
        const float af = static_cast<float>(a) / kUnity;
        const float tgt = af * af * kMaxDev * sr / 44100.0f;                 // (squared: the first half of the knob stays subtle)
        const float dstep = (tgt - dev_) / static_cast<float>(n);
        // (the noise's band-pass: a TPT state-variable filter, narrow (Q 12) .. wide (Q 0.4), its output scaled to about unit level)
        int32_t mv, ms;
        ml_.begin(p.mod[ERO_MIX], mix_, n, &mv, &ms);
        for (int i = 0; i < n; i++) {
            float m0, m1;
            if (mode_ == EROM_SINE) {
                ph_ += inc;
                m0 = m1 = static_cast<float>(sine(ph_)) * (1.0f / 32768.0f);
            } else {
                m0 = band(0, white(), a1, a2, a3, k) * norm;
                m1 = mode_ == EROM_WIDE ? band(1, white(), a1, a2, a3, k) * norm : m0;
                m0 = m0 > 1.0f ? 1.0f : (m0 < -1.0f ? -1.0f : m0);
                m1 = m1 > 1.0f ? 1.0f : (m1 < -1.0f ? -1.0f : m1);
            }
            dev_ += dstep;
            line_[0][w_] = p.in[0][i]; line_[1][w_] = p.in[1][i];
            const int32_t mx = mv >> 8;
            mv += ms;
            const float md[2] = {m0, m1};
            for (int ch = 0; ch < 2; ch++) {
                const float d = kBase + dev_ * md[ch];                       // kBase - kMaxDev .. kBase + kMaxDev: always > 1 sample
                const int di = static_cast<int>(d);
                const float f = d - static_cast<float>(di);
                const int32_t x0 = line_[ch][(w_ - di) & kMask], x1 = line_[ch][(w_ - di - 1) & kMask];
                const int32_t wet = x0 + static_cast<int32_t>(static_cast<float>(x1 - x0) * f);
                const int32_t dry = line_[ch][(w_ - kBase) & kMask];
                p.out[ch][i] = sat16(dry + (((wet - dry) * mx) >> 15));
            }
            w_ = (w_ + 1) & kMask;
        }
        dev_ = tgt;
    }
private:
    BlockMods bm_{(1u << ERO_FREQ) | (1u << ERO_WIDTH)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    static constexpr int kLen = 128, kMask = kLen - 1, kBase = 48;          // the line; the centre tap (~1.1 ms at 44.1 kHz)
    static constexpr float kMaxDev = 40.0f;                                  // the deepest deviation, samples at 44.1 kHz (~0.9 ms)
    float white() { rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5; return static_cast<float>(static_cast<int32_t>(rng_)) * (1.0f / 2147483648.0f); }
    float band(int c, float x, float a1, float a2, float a3, float k) {
        float &s1 = ic_[c][0], &s2 = ic_[c][1];
        const float v3 = x - s2, v1 = a1 * s1 + a2 * v3, v2 = s2 + a2 * s1 + a3 * v3;
        s1 = 2.0f * v1 - s1; s2 = 2.0f * v2 - s2;
        return v1 * k;                                                       // (k x the band: unit gain at the centre)
    }
    int16_t line_[2][kLen] = {};
    int w_ = 0;
    uint32_t ph_ = 0, rng_ = 0x9e3779b9u;
    float ic_[2][2] = {}, dev_ = 0.0f;
    int32_t mode_ = EROM_NOISE, freq_ = 12 * kSemi * 11, width_ = kUnity / 2, amt_ = kUnity / 4, mix_ = kUnity;
    ModLine ml_;
    int32_t cf_ = -1, cw_ = -1; float csr_ = 0.0f;                          // GrvEP-fusion: the coefficients' cache (process())
    float hz_ = 1000.0f, k_ = 1.0f, a1_ = 0.0f, a2_ = 0.0f, a3_ = 0.0f, norm_ = 1.0f; uint32_t inc_ = 0;
};

}  // namespace

void conv_builtin_ir(int which, int len, int16_t *out) { ir_q15(clampi(which, 0, CNVIR_CUSTOM - 1), clampi(len, 16, kConvMaxTaps), out); }

int conv_blobs(const int16_t *taps, int n, ConvBlob *out) {
    n = clampi(n, 1, kConvMaxTaps);
    int k = 0;
    for (int start = 0; start < n; start += kConvChunk, k++) {
        ConvBlob &b = out[k];
        b = ConvBlob{};
        b.start = static_cast<uint16_t>(start);
        b.count = static_cast<uint16_t>(n - start < kConvChunk ? n - start : kConvChunk);
        b.total = static_cast<uint16_t>(n);
        std::memcpy(b.tap, taps + start, b.count * sizeof(int16_t));
    }
    return k;
}

void register_fx2_modules(Registry &r) {
    r.add(T_PHASER, type_of<Phaser<2>>());
    r.add(T_FLANGER, type_of<Flanger<2>>());
    r.add(T_TREMOLO, type_of<Tremolo<2>>());
    r.add(T_COMP, type_of<Compressor<2>>());
    r.add(T_EQ3, type_of<Eq3<2>>());
    r.add(T_SHIFTER, type_of<Shifter<2>>());
    r.add(T_PHASER_V, type_of<Phaser<1>>());
    r.add(T_FLANGER_V, type_of<Flanger<1>>());
    r.add(T_TREMOLO_V, type_of<Tremolo<1>>());
    r.add(T_COMP_V, type_of<Compressor<1>>());
    r.add(T_EQ3_V, type_of<Eq3<1>>());
    r.add(T_SHIFTER_V, type_of<Shifter<1>>());
    r.add(T_CONV, type_of<Convolver>());
    r.add(T_COMB, type_of<TunedComb>());
    r.add(T_GAIN, type_of<Gain<2>>());
    r.add(T_GAIN_V, type_of<Gain<1>>());
    r.add(T_GLITCH, type_of<Glitch>());
    r.add(T_EROSION, type_of<Erosion>());   // GrvEP-fusion
    r.add(T_DGLITCH, type_of<DGlitch>());   // GrvEP-fusion
}

}  // namespace sc

// DRIVE as a module (2026-12-23, the owner: "je ne retrouve pas [...] le drive dans les rack, harmonise tous les modules, tous les
// modules de rack doivent pouvoir se retrouver en FX et inversement"). GrvEP's own module, registered into the RACK engine and the master
// FX's registry by audio_engine.cpp (rack_graph.cpp names its id). Stereo, global (a rack's shared part).
//
// Redone on 2026-12-24 (the owner: "je ne veux pas de paramètre de Lvl, je veux que le volume soit à peu près constant entre avec et sans
// l'effet, que ce soit le son original quand le Drv est à 0.0 [...] les différents types de saturation manquent de caractère et de
// profondeur, inspire-toi d'autres projets qui ont reproduit des saturations"). Each voicing follows the published analyses of a classic
// circuit (ElectroSmash's TS808, ProCo RAT, Big Muff Pi; the triode-stage and tape models of the amp / tape simulation literature;
// the Buchla / Serge folders); the code is GrvEP's own, no project's code is copied:
//   OVRD  Tube Screamer: a 720 Hz high-pass into the op-amp's diode soft clip, the lows passed clean beside it (the mid hump).
//   DIST  RAT: the gain (x2..x800) above ~70 Hz, the op-amp's bandwidth falling as the gain rises (GBW 1 MHz), its rails and slew rate,
//         then the hard diodes to ground.
//   FUZZ  Big Muff: two cascaded clipping stages (coupling high-passes, feedback low-passes), then the tone stack's mid scoop.
//   FOLD  a sine wavefolder with a bias (even harmonics) and a little of the soft-clipped signal for body.
//   TUBE  two 12AX7-like stages: asymmetric (grid conduction soft, cutoff harder), the grid's bias shifting with the signal (the bloom),
//         a cathode shelf, coupling high-passes, the amp's top end.
//   TAPE  record pre-emphasis, a soft asymmetric saturation, the playback de-emphasis (the highs saturate first) and the head bump.
// The non-linear part runs at twice the rate (Kaiser halfband FIRs up and down: the aliasing is what sounded cheap), the dry signal is
// delayed by the same latency. The input is normalised by its slow peak (the knob means the same on a quiet pad and on drums, the playing's
// dynamics within 1.5 s still drive it); the output is matched to the input's loudness (both weighted +6 dB above ~1.5 kHz, 250 ms): there
// is no level knob. Drv 0 = the input untouched (copied); the first tenth of the knob crossfades from the dry to the drive.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include "engine/core/module.h"

namespace grv {
using namespace sc;

// The voicings' constants, in internal RAM, read through an opaque pointer (shapeAll()) rather than reloaded from the flash's literal
// pools in the loop (l32r). (Board, 2026-12-24: the module costs ~320 us a 64-frame block on the master, ~0.22 of it, the old DRIVE
// ~0.08: the x2 oversampling doubles the voicing's work and adds the halfbands. Tried without gain: the loop in IRAM.)
#ifdef ARDUINO
#include "esp_attr.h"
#define GDV_DRAM DRAM_ATTR
#else
#define GDV_DRAM
#endif
enum {
    GK_ONE, GK_MONE, GK_TWO, GK_MTWO, GK_C3, GK_C5, GK_S15, GK_S3C, GK_HALF, GK_ZERO,
    GK_OV_IN, GK_OV_A, GK_OV_B, GK_OV_OFF, GK_R8, GK_MR8, GK_DTH, GK_D1TH, GK_DINV,
    GK_FZ_B1, GK_FZ_O1, GK_FZ_B2, GK_FZ_O2, GK_FZ_OUT, GK_FO_B, GK_QUART, GK_BIG, GK_FOUR, GK_FO_A, GK_THALF, GK_FO_SC,
    GK_TU_P, GK_TU_PI, GK_TU_N, GK_TU_NI, GK_TTH, GK_T1TH, GK_TINV, GK_TU_G, GK_TU_E, GK_TA_B, GK_N
};
GDV_DRAM static const float kGdvK[GK_N] = {
    1.0f, -1.0f, 2.0f, -2.0f, -0.1875f, 0.015625f, 1.5f, 0.14814815f, 0.5f, 0.0f,
    1.0f / 0.55f, 0.55f, 0.08f, 0.0799f, 8.0f, -8.0f, 0.6f, 0.4f, 2.5f,
    0.12f, 0.1197f, -0.1f, 0.0998f, 0.95f, 0.15f, 0.25f, 64.0f, 4.0f, 0.75f, 0.5f, 1.5f,
    1.25f, 0.8f, -1.5f, 1.0f / 1.5f, 0.7f, 0.3f, 1.0f / 0.3f, 1.4f, 0.3f, 0.04f,
};

constexpr int T_GRV_DRIVE = 118;                                     // (clear of the engine's ids and GrvEP's 119..127; rack_graph.cpp names it too)
enum { GDV_TYPE, GDV_DRIVE, GDV_TONE, GDV_N };                       // TYPE 0..5, DRIVE q15 (0..1), TONE Hz
enum { GDV_OVRD, GDV_DIST, GDV_FUZZ, GDV_FOLD, GDV_TUBE, GDV_TAPE, GDV_TYPES };

class Drive : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Drive", Scope::Global, 2, 2, GDV_N, false, {"L", "R"}, {"L", "R"},
                                     {{"type", 0, 0, GDV_TYPES - 1}, {"drive", 13107, 0, 32767}, {"tone", 7600, 700, 17500}}};
        return i;
    }
    bool init(Memory &) override { design(); reset(); return true; }
    void reset() override {
        std::memset(ch_, 0, sizeof ch_);
        peak_ = 0.02f; inRms_ = outRms_ = 0.0f; gain_ = 1.0f; primed_ = false; sr_ = 0;
    }
    void set_param(int idx, int32_t v) override {
        if (idx == GDV_TYPE) { const int t = v < 0 ? 0 : v >= GDV_TYPES ? GDV_TYPES - 1 : v; if (t != type_) { type_ = t; primed_ = false; std::memset(ch_, 0, sizeof ch_); } }
        else if (idx == GDV_DRIVE) drv_ = (float)(v < 0 ? 0 : v > 32767 ? 32767 : v) * (1.0f / 32767.0f);
        else if (idx == GDV_TONE) toneHz_ = (float)(v < 200 ? 200 : v > 20000 ? 20000 : v);
        sr_ = 0;   // (the coefficients that follow the drive / type / tone, made again at the next block)
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        const int n = ctx.frames;
        const q15 *in[2] = {p.in[0] ? p.in[0] : ctx.silence, p.in[1] ? p.in[1] : (p.in[0] ? p.in[0] : ctx.silence)};
        if (drv_ < 1e-4f) {   // Drv 0: the original sound
            for (int ch = 0; ch < 2; ch++) if (p.out[ch]) std::memcpy(p.out[ch], in[ch], sizeof(q15) * n);
            if (primed_) { std::memset(ch_, 0, sizeof ch_); primed_ = false; }
            return;
        }
        if (sr_ != kSampleRate) coeffs();
        // The same buffer on both inputs (2026-12-27: the master chain in MONO, PARAM's CANAUX; a mono row of RACK): one side computed,
        // the other its copy, the right side's state kept equal to the left one's. Bit for bit what both sides gave (the same arithmetic).
        const bool mono = in[0] == in[1];
        if (!primed_) {   // the first block run once unheard: the peak, the meters and the gain primed (no burst at the start)
            primed_ = true;
            int pk = 0;
            for (int k = 0; k < n; k++) for (int ch = 0; ch < 2; ch++) { const int a = abs((int)in[ch][k]); pk = a > pk ? a : pk; }
            peak_ = fmaxf((float)pk * (1.0f / 32768.0f), 0.02f);
            float si = 0.0f, so = 0.0f;
            if (mono) run<true>(in, nullptr, n, &si, &so); else run<false>(in, nullptr, n, &si, &so);
            inRms_ = si / (float)n; outRms_ = so / (float)n;
            gain_ = so > 1e-9f ? clampf(sqrtf(si / so), 1e-4f, 8.0f) : 1.0f;
        }
        if (mono) run<true>(in, p.out, n, nullptr, nullptr); else run<false>(in, p.out, n, nullptr, nullptr);
    }
private:
    static constexpr int L = 4;                                     // the halfbands: 4L - 1 = 15 taps (flat to ~17 kHz), 2L - 1 = 7 samples of latency
    struct St { float f[8]; float env, env2, slew; };
    struct Co { float G, k[6], slew, drv; };                       // a voicing's coefficients (copied to the stack for its loop)              // a voicing's state: its one-poles, the tube's bias, the RAT's slew
    struct Ch {
        float hist[2 * L - 1];                                      // the last 2L - 1 inputs (oldest first): the upsampler's history
        float oh[2 * L - 1], eh[L - 1];                             // the downsampler's odd / even samples (oldest first)
        St st;
        float dcX, dcY, ic1, ic2, wIn, wOut;
    };
    static float clampf(float x, float lo, float hi) { return x < lo ? lo : x > hi ? hi : x; }
    // The voicings' soft clip: x + c3 x^3 + c5 x^5 up to 1 at |x| = 2 with a zero slope there (c3 -3/16, c5 1/64), a tanh's shape without
    // its division (a float division, or a reciprocal's bit trick, cost ~200 cycles a sample on the ESP32-S3: the FPU's latency)
    static inline __attribute__((always_inline)) float tanhR(float x, const float *K) {
        if (x >= K[GK_TWO]) return K[GK_ONE];
        if (x <= K[GK_MTWO]) return K[GK_MONE];
        const float x2 = x * x;
        return x * (K[GK_ONE] + x2 * (K[GK_C3] + K[GK_C5] * x2));
    }
    // u >= 0: a cubic up to 1 at 1.5
    static inline __attribute__((always_inline)) float sat3(float u, const float *K) { return u >= K[GK_S15] ? K[GK_ONE] : u - K[GK_S3C] * u * u * u; }
    // linear under th, then a quick soft corner up to 1 (a diode's knee): th, 1 - th, 1 / (1 - th)
    static inline __attribute__((always_inline)) float knee(float v, float th, float omt, float inv, const float *K) {
        const float a = fabsf(v);
        if (a <= th) return v;
        const float o = th + omt * sat3((a - th) * inv, K);
        return v < K[GK_ZERO] ? -o : o;
    }
    static float op(float hz, float fs) { return 1.0f - expf(-6.2831853f * hz / fs); }
    static float besselI0(float x) { float s = 1.0f, t = 1.0f; for (int k = 1; k < 20; k++) { t *= (x * 0.5f / k) * (x * 0.5f / k); s += t; } return s; }
    void design() {   // the Kaiser halfband (beta 5): h[0] = 0.5, the even taps 0, the odd ones normalised to 0.5 (unity gain)
        float h[L];                                                 // h[j] for odd j = 2m + 1
        const float b = 5.0f, i0b = besselI0(b), half = 2.0f * L;
        float sum = 0.0f;
        for (int m = 0; m < L; m++) {
            const int j = 2 * m + 1;
            const float r = (float)j / half, w = besselI0(b * sqrtf(fmaxf(0.0f, 1.0f - r * r))) / i0b;
            h[m] = (((m & 1) ? -1.0f : 1.0f) / (3.14159265f * (float)j)) * w;
            sum += 2.0f * h[m];
        }
        for (int m = 0; m < L; m++) h[m] *= 0.5f / sum;
        auto hj = [&](int j) { const int a = j < 0 ? -j : j; return h[(a - 1) / 2]; };   // (odd j only)
        for (int t = 0; t < 2 * L; t++) { cu_[t] = 2.0f * hj(2 * L - 1 - 2 * t); cd_[t] = hj(2 * t - 2 * L + 1); }
    }
    void coeffs() {
        sr_ = kSampleRate;
        const float fs = (float)kSampleRate, f2 = 2.0f * fs, d = drv_;
        kPeakRel8_ = 1.0f - expf(-8.0f / (1.5f * fs));
        kRms8_ = 1.0f - expf(-8.0f / (0.25f * fs));
        kW_ = op(1500.0f, fs);
        kDc_ = 1.0f - 6.2831853f * 12.0f / fs;
        mix_ = d >= 0.1f ? 1.0f : d * 10.0f;
        const float tc = fminf(toneHz_, 0.45f * fs);
        const float g = tanf(3.14159265f * tc / fs), k = 1.0f / 0.7f;
        a1_ = 1.0f / (1.0f + g * (g + k)); a2_ = g * a1_; a3_ = g * a2_;
        auto pw = [](float a, float b, float x) { return a * powf(b, x); };
        float &G_ = co_.G, *k_ = co_.k, &slew_ = co_.slew;
        co_.drv = d;
        switch (type_) {
            case GDV_OVRD: G_ = pw(1.5f, 40.0f, d); k_[0] = op(720.0f, f2); break;
            case GDV_DIST:
                G_ = pw(2.0f, 400.0f, d);
                k_[0] = op(70.0f, f2);
                k_[1] = op(fminf(1.0e6f / G_, 0.4f * f2), f2);       // the op-amp's bandwidth at that gain
                slew_ = 0.5e6f / f2;                                // 0.3 V/us over the diodes' 0.6 V, a sample of f2
                break;
            case GDV_FUZZ:
                G_ = sqrtf(pw(2.0f, 300.0f, d)) * 1.5f;            // (each stage's)
                k_[0] = op(90.0f, f2); k_[1] = op(6000.0f, f2); k_[2] = op(40.0f, f2); k_[3] = op(5000.0f, f2);
                k_[4] = op(450.0f, f2); k_[5] = op(1300.0f, f2);
                break;
            case GDV_FOLD: G_ = 1.0f + 6.0f * d; break;
            case GDV_TUBE:
                G_ = sqrtf(pw(1.5f, 40.0f, d));
                k_[0] = op(120.0f, f2); k_[1] = op(25.0f, f2); k_[2] = op(6500.0f, f2);
                k_[3] = op(1.0f / 0.005f, f2); k_[4] = op(1.0f / 0.15f, f2);   // the grid's bias: charged in 5 ms, back in 150 ms
                break;
            default:   // TAPE
                G_ = pw(0.8f, 8.0f, d);
                k_[0] = op(2500.0f, f2); k_[1] = op(110.0f, f2); k_[2] = op(55.0f, f2);
                break;
        }
    }
    // One sample at twice the rate: xn the input over its peak (about +-1); K the constants (kGdvK)
    template <int T> static inline __attribute__((always_inline)) float shapeT(St &c, const Co &q, float xn, const float *K) {
        float *f = c.f;
        const float G_ = q.G, *k_ = q.k, slew_ = q.slew, drv_ = q.drv;
        switch (T) {
            case GDV_OVRD: {
                f[0] += (xn - f[0]) * k_[0];
                const float hp = (xn - f[0]) * G_;
                return f[0] + K[GK_OV_A] * (tanhR(hp * K[GK_OV_IN] + K[GK_OV_B], K) - K[GK_OV_OFF]);
            }
            case GDV_DIST: {
                f[0] += (xn - f[0]) * k_[0];
                const float a = xn + (xn - f[0]) * (G_ - K[GK_ONE]);
                f[1] += (a - f[1]) * k_[1];
                const float r = clampf(f[1], K[GK_MR8], K[GK_R8]);   // the rails
                c.slew += clampf(r - c.slew, -slew_, slew_);
                return knee(c.slew, K[GK_DTH], K[GK_D1TH], K[GK_DINV], K);
            }
            case GDV_FUZZ: {
                f[0] += (xn - f[0]) * k_[0];
                const float s1 = tanhR((xn - f[0]) * G_ + K[GK_FZ_B1], K) - K[GK_FZ_O1];
                f[1] += (s1 - f[1]) * k_[1];
                f[2] += (f[1] - f[2]) * k_[2];
                const float s2 = tanhR((f[1] - f[2]) * G_ + K[GK_FZ_B2], K) + K[GK_FZ_O2];
                f[3] += (s2 - f[3]) * k_[3];
                f[4] += (f[3] - f[4]) * k_[4];
                f[5] += (f[3] - f[5]) * k_[5];
                return K[GK_FZ_OUT] * (f[4] + (f[3] - f[5]));      // the scoop: the lows and the highs, the mids between them dug
            }
            case GDV_FOLD: {
                const float v = xn * G_ + K[GK_FO_B] * drv_;
                float t = v * K[GK_QUART] + K[GK_QUART] + K[GK_BIG]; t -= (float)(int)t;   // (|v| < 250: no libm floorf)
                const float tri = K[GK_ONE] - K[GK_FOUR] * fabsf(t - K[GK_HALF]);
                return K[GK_FO_A] * tri * (K[GK_S15] - K[GK_THALF] * tri * tri) + K[GK_QUART] * tanhR(xn * K[GK_FO_SC], K);
            }
            case GDV_TUBE: {
                auto triode = [K](float v) {
                    return v >= K[GK_ZERO] ? K[GK_TU_P] * tanhR(K[GK_TU_PI] * v, K) : K[GK_TU_N] * knee(-v * K[GK_TU_NI], K[GK_TTH], K[GK_T1TH], K[GK_TINV], K);
                };
                f[0] += (xn - f[0]) * k_[0];
                const float v1 = (K[GK_HALF] * f[0] + (xn - f[0])) * G_ * K[GK_TU_G] - c.env;
                c.env += ((v1 > K[GK_ZERO] ? v1 : K[GK_ZERO]) * K[GK_TU_E] - c.env) * (v1 > K[GK_ZERO] ? k_[3] : k_[4]);
                const float o1 = triode(v1);
                f[1] += (o1 - f[1]) * k_[1];
                const float v2 = -(o1 - f[1]) * G_ - c.env2;          // (the second stage inverts: the asymmetries cross)
                c.env2 += ((v2 > K[GK_ZERO] ? v2 : K[GK_ZERO]) * K[GK_TU_E] - c.env2) * (v2 > K[GK_ZERO] ? k_[3] : k_[4]);
                const float o2 = -triode(v2);
                f[2] += (o2 - f[2]) * k_[2];
                return f[2];
            }
            default: {   // TAPE
                f[0] += (xn - f[0]) * k_[0];
                const float v = (xn + (xn - f[0])) * G_;             // record pre-emphasis, +6 dB in the highs
                const float s = tanhR(v + K[GK_TA_B], K) - K[GK_TA_B];
                f[3] += (s - f[3]) * k_[0];
                const float dd = f[3] + K[GK_HALF] * (s - f[3]);     // playback de-emphasis
                f[1] += (dd - f[1]) * k_[1];
                f[2] += (f[1] - f[2]) * k_[2];
                return dd + K[GK_HALF] * (f[1] - f[2]);              // the head bump (~80 Hz)
            }
        }
    }
    // A chunk at twice the rate, both channels in the same loop (two independent chains: the FPU's latency, not its throughput, set the
    // cost of one), the states in locals (in IRAM it was no cheaper, board 2026-12-24: the cost is the arithmetic, not the cache)
    template <bool M> void shapeAll(float *uL, float *uR, int m);   // (M: the left side alone)
    // By chunks of C frames on the stack (internal RAM; the module's state lives in the PSRAM arena): no copy a sample, the FIRs folded
    // on their symmetry with two accumulators, the voicing's loop chosen once (board, 2026-12-24: a sample at a time, it took 1.2 ms a block)
    template <bool M> void run(const q15 *const in[2], q15 *const *out, int n, float *si, float *so);
    int type_ = 0, sr_ = 0;
    float drv_ = 0.4f, toneHz_ = 7600.0f;
    float peak_ = 0.02f, inRms_ = 0.0f, outRms_ = 0.0f, gain_ = 1.0f, mix_ = 1.0f;
    bool primed_ = false;
    Ch ch_[2];
    float cu_[2 * L], cd_[2 * L];
    Co co_ = {1.0f, {0, 0, 0, 0, 0, 0}, 1.0f, 0.0f};
    float kPeakRel8_ = 0, kRms8_ = 0, kW_ = 0, kDc_ = 0.998f, a1_ = 1, a2_ = 0, a3_ = 0;
};

template <bool M> inline void Drive::shapeAll(float *uL, float *uR, int m) {
    St a = ch_[0].st, b = ch_[1].st;
    const Co q = co_;
    const float *K = kGdvK;
    asm volatile("" : "+r"(K));   // (opaque: the constants stay loads from internal RAM, not literals folded back)
#define GDV_SHAPE(T) for (int i = 0; i < m; i++) { uL[i] = shapeT<T>(a, q, uL[i], K); if (!M) uR[i] = shapeT<T>(b, q, uR[i], K); } break;
    switch (type_) {
        case GDV_OVRD: GDV_SHAPE(GDV_OVRD)
        case GDV_DIST: GDV_SHAPE(GDV_DIST)
        case GDV_FUZZ: GDV_SHAPE(GDV_FUZZ)
        case GDV_FOLD: GDV_SHAPE(GDV_FOLD)
        case GDV_TUBE: GDV_SHAPE(GDV_TUBE)
        default:       GDV_SHAPE(GDV_TAPE)
    }
#undef GDV_SHAPE
    ch_[0].st = a; ch_[1].st = M ? a : b;
}
template <bool M> inline void Drive::run(const q15 *const in[2], q15 *const *out, int n, float *si, float *so) {
    constexpr int C = 16, H = 2 * L - 1;
    float invPk = 1.0f / (peak_ > 0.02f ? peak_ : 0.02f);
    float cu[L], cd[L];
    for (int t = 0; t < L; t++) { cu[t] = cu_[t]; cd[t] = cd_[t]; }
    const float A1 = a1_, A2 = a2_, A3 = a3_, kDc = kDc_;
    for (int base = 0; base < n; base += C) {
        const int m = n - base < C ? n - base : C;
        float ipk[C], y[2][C], dry[2][C], up[2][2 * C];
        for (int j = 0; j < m; j++) {
            const int i = base + j;
            if ((i & 7) == 0) {
                int pk = 0;
                for (int k = i; k < i + 8 && k < n; k++) for (int ch = 0; ch < (M ? 1 : 2); ch++) { const int a = abs((int)in[ch][k]); pk = a > pk ? a : pk; }
                const float pf = (float)pk * (1.0f / 32768.0f);
                peak_ = pf > peak_ ? pf : peak_ + (pf - peak_) * kPeakRel8_;
                invPk = 1.0f / (peak_ > 0.02f ? peak_ : 0.02f);
            }
            ipk[j] = invPk;
        }
        {   // up, both channels in one loop: the even sample is the input (delayed L), the odd one the halfband's
            float xa[H + C], xc[H + C];
            std::memcpy(xa, ch_[0].hist, sizeof(float) * H);
            if (!M) std::memcpy(xc, ch_[1].hist, sizeof(float) * H);
            for (int j = 0; j < m; j++) { xa[H + j] = (float)in[0][base + j] * (1.0f / 32768.0f); if (!M) xc[H + j] = (float)in[1][base + j] * (1.0f / 32768.0f); }
            for (int j = 0; j < m; j++) {
                const float *h = xa + j, *g = xc + j;
                float o0 = 0.0f, o1 = 0.0f;
                if (M) for (int t = 0; t < L; t++) o0 += cu[t] * (h[t] + h[H - t]);
                else for (int t = 0; t < L; t++) { o0 += cu[t] * (h[t] + h[H - t]); o1 += cu[t] * (g[t] + g[H - t]); }
                dry[0][j] = h[0];
                up[0][2 * j] = h[L - 1] * ipk[j]; up[0][2 * j + 1] = o0 * ipk[j];
                if (!M) { dry[1][j] = g[0]; up[1][2 * j] = g[L - 1] * ipk[j]; up[1][2 * j + 1] = o1 * ipk[j]; }
            }
            std::memcpy(ch_[0].hist, xa + m, sizeof(float) * H);
            if (!M) std::memcpy(ch_[1].hist, xc + m, sizeof(float) * H);
        }
        shapeAll<M>(up[0], up[1], 2 * m);
        {   // down, DC out, the tone (a TPT state-variable low-pass, Q 0.7), both channels in one loop
            Ch &c0 = ch_[0], &c1 = ch_[1];
            float oa[H + C], ea[L - 1 + C], oc[H + C], ec[L - 1 + C];
            std::memcpy(oa, c0.oh, sizeof(float) * H); std::memcpy(ea, c0.eh, sizeof(float) * (L - 1));
            if (!M) { std::memcpy(oc, c1.oh, sizeof(float) * H); std::memcpy(ec, c1.eh, sizeof(float) * (L - 1)); }
            for (int j = 0; j < m; j++) {
                oa[H + j] = up[0][2 * j + 1]; ea[L - 1 + j] = up[0][2 * j];
                if (!M) { oc[H + j] = up[1][2 * j + 1]; ec[L - 1 + j] = up[1][2 * j]; }
            }
            float dx0 = c0.dcX, dy0 = c0.dcY, i10 = c0.ic1, i20 = c0.ic2, dx1 = c1.dcX, dy1 = c1.dcY, i11 = c1.ic1, i21 = c1.ic2;
            for (int j = 0; j < m; j++) {
                const float *o = oa + j;
                float va = 0.5f * ea[j];
                for (int t = 0; t < L; t++) va += cd[t] * (o[t] + o[H - t]);
                const float da = va - dx0 + kDc * dy0;
                dx0 = va; dy0 = da;
                const float a3 = da - i20, a1 = A1 * i10 + A2 * a3, a2 = i20 + A2 * i10 + A3 * a3;
                i10 = 2.0f * a1 - i10; i20 = 2.0f * a2 - i20;
                y[0][j] = a2;
                if (!M) {
                    const float *q = oc + j;
                    float vc = 0.5f * ec[j];
                    for (int t = 0; t < L; t++) vc += cd[t] * (q[t] + q[H - t]);
                    const float dc = vc - dx1 + kDc * dy1;
                    dx1 = vc; dy1 = dc;
                    const float b3 = dc - i21, b1 = A1 * i11 + A2 * b3, b2 = i21 + A2 * i11 + A3 * b3;
                    i11 = 2.0f * b1 - i11; i21 = 2.0f * b2 - i21;
                    y[1][j] = b2;
                }
            }
            c0.dcX = dx0; c0.dcY = dy0; c0.ic1 = i10; c0.ic2 = i20;
            std::memcpy(c0.oh, oa + m, sizeof(float) * H); std::memcpy(c0.eh, ea + m, sizeof(float) * (L - 1));
            if (!M) {
                c1.dcX = dx1; c1.dcY = dy1; c1.ic1 = i11; c1.ic2 = i21;
                std::memcpy(c1.oh, oc + m, sizeof(float) * H); std::memcpy(c1.eh, ec + m, sizeof(float) * (L - 1));
            }
        }
        // the loudness match: the mid (L + R) of the dry and of the drive, both weighted, averaged over 8 frames, then the 250 ms meters
        float wI = ch_[0].wIn, wO = ch_[0].wOut, ai = 0.0f, ao = 0.0f, gw = gain_ * mix_;
        const float gd = 1.0f - mix_, kW = kW_;
        for (int j = 0; j < m; j++) {
            const float di = dry[0][j] + dry[M ? 0 : 1][j], dO = y[0][j] + y[M ? 0 : 1][j];   // (M: the right side is the left one)
            wI += (di - wI) * kW; const float a = di + (di - wI);
            wO += (dO - wO) * kW; const float b = dO + (dO - wO);
            ai += a * a; ao += b * b;
            if ((j & 7) == 7 || j == m - 1) {
                if (si) { *si += ai; *so += ao; }
                else {
                    inRms_ += (ai * 0.125f - inRms_) * kRms8_;
                    outRms_ += (ao * 0.125f - outRms_) * kRms8_;
                    if (outRms_ > 1e-9f) gain_ += (clampf(sqrtf(inRms_ / outRms_), 1e-4f, 8.0f) - gain_) * 0.02f;
                    gw = gain_ * mix_;
                }
                ai = ao = 0.0f;
            }
            if (si) continue;
            if (M) {
                const float o = (y[0][j] * gw + dry[0][j] * gd) * 32768.0f;
                const q15 v = (q15)(o > 32767.0f ? 32767.0f : o < -32768.0f ? -32768.0f : o);
                if (out[0]) out[0][base + j] = v;
                if (out[1]) out[1][base + j] = v;
                continue;
            }
            for (int ch = 0; ch < 2; ch++) if (out[ch]) {
                const float o = (y[ch][j] * gw + dry[ch][j] * gd) * 32768.0f;
                out[ch][base + j] = (q15)(o > 32767.0f ? 32767.0f : o < -32768.0f ? -32768.0f : o);
            }
        }
        ch_[0].wIn = wI; ch_[0].wOut = wO;
    }
    if (M) { const float wI = ch_[1].wIn, wO = ch_[1].wOut; ch_[1] = ch_[0]; ch_[1].wIn = wI; ch_[1].wOut = wO; }   // (a STEREO block next: seamless)
}

template <typename T>
inline ModuleType grvDrvTypeOf() { T *probe = new T(); const ModuleInfo *i = &probe->info(); delete probe; return {i, &create_module<T>}; }
inline void registerGrvDrive(Registry &r) { r.add(T_GRV_DRIVE, grvDrvTypeOf<Drive>()); }

}  // namespace grv

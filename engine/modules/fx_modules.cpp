#include "engine/modules/fx_modules.h"
#include <cmath>
#include "engine/dsp/block.h"
#include "engine/dsp/cordic.h"
#include "engine/dsp/delay.h"
#include "engine/dsp/phase.h"
#include "engine/dsp/stft.h"
#include "engine/dsp/util.h"
#include "engine/modules/synth_modules.h"

#if defined(ENGINE_PROFILE) && defined(ARDUINO_ARCH_ESP32)
uint32_t g_sec_prof[24];
#endif

namespace sc {
namespace {

constexpr int kSemi = 256;
constexpr int NB = kFftN / 2 + 1;                        // bins 0..N/2

uint32_t isqrt64(uint64_t v) {
    uint64_t r = 0, bit = 1ull << 62;
    while (bit > v) bit >>= 2;
    while (bit) {
        if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; } else r >>= 1;
        bit >>= 2;
    }
    return static_cast<uint32_t>(r);
}

/* ------------------------------------------------------------------ Delay */

class Delay : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Delay", Scope::Global, 2, 2, DLY_N, false, {"L", "R"}, {"L", "R"},
            {{"time", 350 * 16, 2 * 16, ENGINE_DELAY_MAX_MS * 16}, {"feedback", 12000, 0, 49151},
             {"damp", 110 * kSemi, 30 * kSemi, 135 * kSemi}, {"mix", 16384, 0, kUnity}, {"pingpong", 0, 0, 1},
             {"time_mod", 8 * 16, 0, 200 * 16}, {"dry_keep", 0, 0, 1}, {"sync", 0, 0, 96 * 16}}};   // (sync: GrvEP-fusion)   // (dry_keep, feedback up to 49151 = 1.5 (was 31000): GrvEP-fusion)
        return i;
    }
    bool init(Memory &m) override {
        const int max_samples = ENGINE_DELAY_MAX_MS * kSampleRate / 1000;
        return l_.init(*m.bulk, max_samples) && (ENGINE_FX_MONO || r_.init(*m.bulk, max_samples));      // (mono: one line)
    }
    void reset() override { l_.clear(); r_.clear(); lpl_ = lpr_ = 0; cur_ = target_; }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case DLY_TIME: time_ = v; if (!sync_) target_ = to_samples(v); break;   // (time_, sync_: GrvEP-fusion)
            case DLY_FEEDBACK: fb_ = v < 0 ? 0 : v; fb2_ = fbm(fb_, fb_); over_ = fb_ > 32767; break;   // GrvEP-fusion: past 1.0 (49151 = 1.5)
            case DLY_DAMP: {
                const float fc = 440.0f * std::exp2f(static_cast<float>(v - 69 * kSemi) / (12.0f * kSemi));
                damp_ = q31_from_f(-std::expm1f(-6.2831853f * fc / static_cast<float>(kSampleRate)));
                break;
            }
            case DLY_MIX: mix_ = static_cast<q15>(v); break;
            case DLY_PINGPONG: pingpong_ = v != 0; break;
            case DLY_TIME_MOD: tmod_ = to_samples(v); break;
            case DLY_DRY_KEEP: dry_keep_ = v != 0; break;   // GrvEP-fusion
            case DLY_SYNC: sync_ = v < 0 ? 0 : v; sync_bpm_ = 0; if (!sync_) target_ = to_samples(time_); break;   // GrvEP-fusion
        }
    }
    // GrvEP-fusion (2026-12-23, the owner: "la synchro au BPM au module Delay, mais toujours avec la possibilité de régler manuellement le
    // temps"): synced, the time follows the transport's tempo (read at each block; the glide below carries a tempo change), the line's
    // length its limit; DLY_TIME is kept for when the sync is off again.
    void sync_tick(const ProcessCtx &ctx) {
        if (!sync_) return;
        const int32_t bpm = ctx.transport && ctx.transport->bpm > 0 ? ctx.transport->bpm : 120;
        if (bpm == sync_bpm_) return;
        sync_bpm_ = bpm;
        int64_t ms16 = static_cast<int64_t>(sync_) * 60000 * 16 / (96 * static_cast<int64_t>(bpm));
        if (ms16 > ENGINE_DELAY_MAX_MS * 16) ms16 = ENGINE_DELAY_MAX_MS * 16;
        if (ms16 < 2 * 16) ms16 = 2 * 16;
        target_ = to_samples(static_cast<int32_t>(ms16));
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        sync_tick(ctx);   // GrvEP-fusion
        int32_t mv, ms;                                                      // the mix, a line over the block (a cable moves it)
        if (!ml_.begin(p.mod[DLY_MIX], mix_, ctx.frames, &mv, &ms) && mix_ == 0) {   // no wet signal reaches the output: skip the whole loop (bit-identical)
            if (!idle_) { l_.clear(); r_.clear(); lpl_ = lpr_ = 0; idle_ = true; }     // the lines are emptied once, so a later switch-on does not replay an old tail (the delay time is left alone)
            for (int i = 0; i < ctx.frames; i++) { p.out[0][i] = p.in[0][i]; p.out[1][i] = p.in[1][i]; }
            return;
        }
        idle_ = false;
        const int64_t d0 = cur_;
        int64_t step = (target_ - cur_) / 24;                                // exponential approach...
        const int64_t max_step = static_cast<int64_t>(kBlock / 4) << 16;     // ...but the delay never moves faster than 1/4 sample per sample
        step = step > max_step ? max_step : (step < -max_step ? -max_step : step);   //    (tape-like pitch swoop of at most +-25 %, never a click)
        cur_ += step;
        if ((target_ - cur_) < 65536 && (cur_ - target_) < 65536) cur_ = target_;
        const int64_t d1 = cur_;
        const q15 *mt = p.mod[DLY_TIME];
        const int64_t dd = (d1 - d0) >> kBlockLog2;                          // per-sample slope of the glide
        const int64_t lo = 2ll << 16, hi = static_cast<int64_t>(l_.max_delay()) << 16;
        for (int i = 0; i < ctx.frames; i++) {
            SEC_BEGIN();
            int64_t d = d0 + dd * i;
            if (mt) d += (static_cast<int64_t>(mt[i]) * tmod_) >> 15;
            d = d < lo ? lo : (d > hi ? hi : d);
            const uint32_t dq = static_cast<uint32_t>(d);
            SEC_MARK(8);                                                                  // delay time
            const q15 inl = p.in[0][i], inr = p.in[1][i];
            const int32_t m = mv >> 8;
            mv += ms;
#if ENGINE_FX_MONO
            q15 yl, yr;
            if (pingpong_) {
                // GrvEP-fusion: the ping-pong on the one line: L reads it at T (the odd echoes), R at 2T times the feedback (the
                // even ones), fed back from 2T at feedback^2: L 1, R fb, L fb^2, R fb^3... (2T past the line: held at its end)
                const int64_t e = d * 2 > hi ? hi : d * 2;
                yl = l_.read_hermite(dq);
                const q15 y2 = l_.read_hermite(static_cast<uint32_t>(e));
                lpr_ = lp(lpr_, y2);
                l_.write(fbw(((inl + inr) >> 1) + fbm(to15(lpr_), fb2_)));
                yr = sat16(fbm(y2, fb_));
            } else {
                yl = yr = l_.read_hermite(dq);
                lpl_ = lp(lpl_, yl);
                l_.write(fbw(((inl + inr) >> 1) + fbm(to15(lpl_), fb_)));
            }
#else
            const q15 yl = l_.read_hermite(dq), yr = r_.read_hermite(dq);
            SEC_MARK(9);                                                                  // 2 Hermite reads
            lpl_ = lp(lpl_, yl);
            lpr_ = lp(lpr_, yr);
            if (pingpong_) {
                l_.write(fbw(((inl + inr) >> 1) + fbm(to15(lpr_), fb_)));
                r_.write(fbw(fbm(to15(lpl_), fb_)));
            } else {
                l_.write(fbw(inl + fbm(to15(lpl_), fb_)));
                r_.write(fbw(inr + fbm(to15(lpr_), fb_)));
            }
#endif
            SEC_MARK(10);                                                                 // low-pass + writes
            if (dry_keep_) {                                                              // GrvEP-fusion: the dry kept whole, the echoes added
                p.out[0][i] = sat16(inl + ((static_cast<int32_t>(yl) * m) >> 15));
                p.out[1][i] = sat16(inr + ((static_cast<int32_t>(yr) * m) >> 15));
            } else {
            p.out[0][i] = sat16(inl + (((static_cast<int32_t>(yl) - inl) * m) >> 15));
            p.out[1][i] = sat16(inr + (((static_cast<int32_t>(yr) - inr) * m) >> 15));
            }
            SEC_MARK(11);                                                                 // dry/wet
        }
    }
protected:   // GrvEP-fusion: (was private) Delay2 below reuses the state
    BlockMods bm_{1u << DLY_FEEDBACK};   // GrvEP-fusion (2026-12-15): modulatable once a block
    static constexpr int kBlockLog2 = (kBlock == 8 ? 3 : kBlock == 16 ? 4 : kBlock == 32 ? 5 : kBlock == 64 ? 6 : kBlock == 128 ? 7 : 8);
    static int64_t to_samples(int32_t sixteenth_ms) { return static_cast<int64_t>(sixteenth_ms) * kSampleRate * 65536 / 16000; }
    q31 lp(q31 state, q15 y) const { return state + shl_sat(mulh((to31(y) >> 1) - (state >> 1), damp_), 2); }     // one pole: state += (y - state) * coef, in 32 bits
    DelayLine l_, r_;
    int64_t cur_ = to_samples(350 * 16), target_ = to_samples(350 * 16), tmod_ = to_samples(8 * 16);
    // GrvEP-fusion: the feedback past 1.0 (the owner, 2026-12-15: "laisse moi régler le FB du delay à 1.05", then "à 1.5"): an int32 gain, and past
    // unity the line's input goes through a soft clip (a cubic, x - 4/27 x^3 over +-1.5 of full scale: the echoes grow to a bounded,
    // rounded level instead of a hard-clipped square)
    static int32_t fbm(int32_t x, int32_t g) { return static_cast<int32_t>((static_cast<int64_t>(x) * g + (1 << 14)) >> 15); }   // (mul15's rounding)
    q15 fbw(int32_t s) const {
        if (!over_) return sat16(s);
        float f = static_cast<float>(s) * (1.0f / 32768.0f);
        f = f > 1.5f ? 1.5f : (f < -1.5f ? -1.5f : f);
        return sat16(static_cast<int32_t>((f - 0.148148f * f * f * f) * 32767.0f));
    }
    int32_t fb_ = 12000, fb2_ = (12000 * 12000 + (1 << 14)) >> 15;
    bool over_ = false;
    q15 mix_ = 16384;
    ModLine ml_;
    q31 damp_ = kQ31Max / 2, lpl_ = 0, lpr_ = 0;
    bool pingpong_ = false;
    bool dry_keep_ = false;   // GrvEP-fusion
    int32_t time_ = 350 * 16, sync_ = 0, sync_bpm_ = 0;   // GrvEP-fusion: the manual time, the sync (96ths of a beat), the tempo it was set for
    bool idle_ = false;
};

/* ------------------------------------------------------------------ Delay2 (GrvEP-fusion) */

// GrvEP-fusion (2026-12-15, the owner: "optimise notre delay, fait un module Delay2 optimisé afin que je puisse comparer les 2 modules"):
// Delay's sound, bit for bit, cheaper while its time stands still (no glide, no time cable) and is at least a block long: the block's
// reads come from what was written before it, so the line is read as one contiguous span (two at the ring's seam) into internal RAM and
// the block's writes go back as one span. Delay reads four scattered PSRAM samples a sample (Hermite) and writes one. The Hermite is
// still computed on the span when the time has a fraction (an integer time: a plain copy, which is what Hermite gives at fraction 0).
// Moving times, a time cable, a stereo build: Delay's own loop.
class Delay2 : public Delay {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Delay2", Scope::Global, 2, 2, DLY_N, false, {"L", "R"}, {"L", "R"},
            {{"time", 350 * 16, 2 * 16, ENGINE_DELAY_MAX_MS * 16}, {"feedback", 12000, 0, 49151},
             {"damp", 110 * kSemi, 30 * kSemi, 135 * kSemi}, {"mix", 16384, 0, kUnity}, {"pingpong", 0, 0, 1},
             {"time_mod", 8 * 16, 0, 200 * 16}, {"dry_keep", 0, 0, 1}, {"sync", 0, 0, 96 * 16}}};   // (sync: GrvEP-fusion)
        return i;
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: (Delay::process runs it again: no change)
        sync_tick(ctx);   // GrvEP-fusion
#if ENGINE_FX_MONO
        const int n = ctx.frames;
        const int64_t lo = 2ll << 16, hi = static_cast<int64_t>(l_.max_delay()) << 16;
        const int64_t d = cur_ < lo ? lo : (cur_ > hi ? hi : cur_);
        const int64_t e = d * 2 > hi ? hi : d * 2;                                  // (the ping-pong's 2T)
        const int di = static_cast<int>(d >> 16);
        if (cur_ != target_ || p.mod[DLY_TIME] || n > kBlock || di < n + 1) { Delay::process(ctx, p); return; }
        int32_t mv, ms;
        if (!ml_.begin(p.mod[DLY_MIX], mix_, n, &mv, &ms) && mix_ == 0) {
            if (!idle_) { l_.clear(); r_.clear(); lpl_ = lpr_ = 0; idle_ = true; }
            for (int i = 0; i < n; i++) { p.out[0][i] = p.in[0][i]; p.out[1][i] = p.in[1][i]; }
            return;
        }
        idle_ = false;
        q15 a[kBlock + 3], b[kBlock + 3], w[kBlock], ya[kBlock], yb[kBlock];
        const uint32_t fa = static_cast<uint32_t>(d) & 0xFFFFu;
        l_.read_span(di + 2, a, n + 3);                                               // a[k] = read(di + 2) at sample k: Hermite's oldest
        if (fa) for (int k = 0; k < n; k++) ya[k] = hermite15(a[k + 3], a[k + 2], a[k + 1], a[k], fa);
        else for (int k = 0; k < n; k++) ya[k] = a[k + 2];
        if (pingpong_) {
            const int ei = static_cast<int>(e >> 16);
            const uint32_t fe = static_cast<uint32_t>(e) & 0xFFFFu;
            l_.read_span(ei + 2, b, n + 3);
            if (fe) for (int k = 0; k < n; k++) yb[k] = hermite15(b[k + 3], b[k + 2], b[k + 1], b[k], fe);
            else for (int k = 0; k < n; k++) yb[k] = b[k + 2];
        }
        const q15 *inl = p.in[0], *inr = p.in[1];
        q15 *ol = p.out[0], *orr = p.out[1];
        for (int i = 0; i < n; i++) {
            const q15 x = inl[i], xr = inr[i];
            const int32_t m = mv >> 8;
            mv += ms;
            q15 yl, yr;
            if (pingpong_) {
                yl = ya[i];
                lpr_ = lp(lpr_, yb[i]);
                w[i] = fbw(((x + xr) >> 1) + fbm(to15(lpr_), fb2_));
                yr = sat16(fbm(yb[i], fb_));
            } else {
                yl = yr = ya[i];
                lpl_ = lp(lpl_, yl);
                w[i] = fbw(((x + xr) >> 1) + fbm(to15(lpl_), fb_));
            }
            if (dry_keep_) {
                ol[i] = sat16(x + ((static_cast<int32_t>(yl) * m) >> 15));
                orr[i] = sat16(xr + ((static_cast<int32_t>(yr) * m) >> 15));
            } else {
                ol[i] = sat16(x + (((static_cast<int32_t>(yl) - x) * m) >> 15));
                orr[i] = sat16(xr + (((static_cast<int32_t>(yr) - xr) * m) >> 15));
            }
        }
        l_.write_span(w, n);
#else
        Delay::process(ctx, p);
#endif
    }
};

/* ------------------------------------------------------------------ SpectralFx */

class SpectralFx : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"SpectralFx", Scope::Global, 2, 2, SPX_N, false, {"in", "inR"}, {"out", "outR"},
            {{"mode", SPXM_THRU, 0, 5}, {"amount", 4096, 0, kUnity}, {"lo", 20 * kSemi, 0, 135 * kSemi}, {"hi", 135 * kSemi, 0, 135 * kSemi},
             {"shift", 0, -24 * kSemi, 24 * kSemi}, {"freeze", 0, 0, 1}, {"mix", kUnity, 0, kUnity}, {"stereo", 0, 0, 1}}};
        return i;
    }
    bool init(Memory &m) override {
        heap_ = m.fast;
        arrays_ = static_cast<uint8_t *>(m.fast->alloc(NB * (4 + 8 + 4 + 4 + 4 + 8)));
        if (!arrays_) return false;
        uint8_t *p = arrays_;
        mag_ = reinterpret_cast<uint32_t *>(p); p += NB * 4;
        adv_ = reinterpret_cast<int64_t *>(p); p += NB * 8;
        prev_ = reinterpret_cast<uint32_t *>(p); p += NB * 4;
        synth_ = reinterpret_cast<uint32_t *>(p); p += NB * 4;
        hmag_ = reinterpret_cast<uint32_t *>(p); p += NB * 4;
        hadv_ = reinterpret_cast<int64_t *>(p);
        return stft_.init(*m.fast, false) && dry_.init(*m.fast, Stft::latency()) && dry_r_.init(*m.fast, Stft::latency());
    }
    ~SpectralFx() override { if (heap_) heap_->free(arrays_); }
    void reset() override {
        stft_.reset(); dry_.clear(); dry_r_.clear();
        for (int k = 0; k < NB; k++) { mag_[k] = 0; adv_[k] = 0; prev_[k] = 0; synth_[k] = 0; hmag_[k] = 0; hadv_[k] = 0; }
        have_hold_ = false;
        synced_ = false;
    }
    void set_param(int idx, int32_t v) override {
        switch (idx) {
            case SPX_MODE: mode_ = v; synced_ = false; break;
            case SPX_AMOUNT: amount_ = static_cast<q15>(v); break;
            case SPX_LO: lo_bin_ = to_bin(v); break;
            case SPX_HI: hi_bin_ = to_bin(v); break;
            case SPX_SHIFT: ratio_ = static_cast<int64_t>(std::lroundf(65536.0f * std::exp2f(static_cast<float>(v) / (12.0f * kSemi)))); synced_ = false; break;
            case SPX_FREEZE: freeze_ = v != 0; break;
            case SPX_MIX: mix_ = static_cast<q15>(v); break;
            case SPX_STEREO: stereo_ = v != 0; break;
        }
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        q15 wet[kBlock];
        int32_t mv, ms;                                                  // the mix, a line over the block (a cable moves it)
        const bool moved = ml_.begin(p.mod[SPX_MIX], mix_, ctx.frames, &mv, &ms);
        auto mix = [this, moved](q15 dry, q15 w, int32_t m) { return !moved && mix_ == kUnity ? w : sat16(dry + (((static_cast<int32_t>(w) - dry) * m) >> 15)); };
        if (stereo_ && p.in[1] && p.out[1]) {
            q15 mono[kBlock];
            for (int i = 0; i < ctx.frames; i++) mono[i] = static_cast<q15>((static_cast<int32_t>(p.in[0][i]) + p.in[1][i]) >> 1);
            SEC_BEGIN();
            stft_.process(mono, nullptr, wet, ctx.frames, [this](StftFrame &f) { on_frame(f); });
            SEC_MARK(14);                                               // the whole STFT including the effect's frame work
            for (int i = 0; i < ctx.frames; i++) {
                const q15 dl = dry_.read(Stft::latency()), dr = dry_r_.read(Stft::latency());
                dry_.write(p.in[0][i]);
                dry_r_.write(p.in[1][i]);
                const int32_t m = mv >> 8;
                mv += ms;
                p.out[0][i] = mix(dl, wet[i], m);
                p.out[1][i] = mix(dr, wet[i], m);
            }
            return;
        }
        stft_.process(p.in[0], nullptr, wet, ctx.frames, [this](StftFrame &f) { on_frame(f); });
        for (int i = 0; i < ctx.frames; i++) {
            const q15 dry = dry_.read(Stft::latency());
            dry_.write(p.in[0][i]);
            const int32_t m = mv >> 8;
            mv += ms;
            p.out[0][i] = mix(dry, wet[i], m);
        }
    }
private:
    static int to_bin(int32_t pitch) {
        const float hz = 440.0f * std::exp2f(static_cast<float>(pitch - 69 * kSemi) / (12.0f * kSemi));
        int b = static_cast<int>(std::lroundf(hz * (static_cast<float>(kFftN) / static_cast<float>(kSampleRate))));
        return b < 0 ? 0 : (b > kFftN / 2 ? kFftN / 2 : b);
    }

    // Phase-vocoder analysis: magnitude and unwrapped phase advance per hop for every bin.
    void analyse(const StftFrame &f) {
        cordic_polar_bins(f.re, f.im, NB, [this](int k, uint32_t ph, uint32_t mg) {
            const int32_t dev = static_cast<int32_t>(ph - prev_[k] - (static_cast<uint32_t>(k) << 30));   // deviation from the bin centre, +-pi
            adv_[k] = (static_cast<int64_t>(k) << 30) + dev;
            prev_[k] = ph;
            mag_[k] = mg;
        });
    }
    // Resynthesis with an optional frequency ratio: output bin j takes the nearest source bin j / ratio.
    // `advance` = false on the frame that starts a new run (mode / ratio change, freeze capture): the output
    // phases are then taken from the analysis so that neighbouring bins keep the phase relation of the window's
    // main lobe. At unity ratio the output phase simply is the analysis phase (identity resynthesis).
    void synthesise(StftFrame &f, const uint32_t *mag, const int64_t *adv, bool running) {
        const bool unity = ratio_ == 65536;
        const int64_t inv = unity ? 65536 : (65536ll * 65536ll + ratio_ / 2) / ratio_;
        for (int j = 0; j < NB; j++) {
            const int64_t k = unity ? j : (j * inv + 32768) >> 16;
            if (k >= NB) { f.re[j] = 0; f.im[j] = 0; continue; }
            if (!synced_) synth_[j] = unity ? prev_[k] : static_cast<uint32_t>((static_cast<int64_t>(prev_[k]) * ratio_) >> 16);
            else if (running) synth_[j] += static_cast<uint32_t>(unity ? adv[k] : (adv[k] * ratio_) >> 16);
            polar_to_rect(mag[k], synth_[j], f.re[j], f.im[j]);
        }
        synced_ = true;
    }

    void on_frame(StftFrame &f) {
        switch (mode_) {
            case SPXM_THRU: break;
            case SPXM_GATE: {
                uint32_t peak = 0;
                for (int k = 0; k < NB; k++) {
                    const uint32_t m2 = static_cast<uint32_t>(f.re[k] * f.re[k]) + static_cast<uint32_t>(f.im[k] * f.im[k]);
                    if (m2 > peak) peak = m2;
                }
                const uint32_t t2 = static_cast<uint32_t>((static_cast<int32_t>(amount_) * amount_) >> 15);
                const uint32_t thr = static_cast<uint32_t>((static_cast<uint64_t>(peak) * t2) >> 15);
                for (int k = 0; k < NB; k++) {
                    const uint32_t m2 = static_cast<uint32_t>(f.re[k] * f.re[k]) + static_cast<uint32_t>(f.im[k] * f.im[k]);
                    if (m2 < thr || k < lo_bin_ || k > hi_bin_) { f.re[k] = 0; f.im[k] = 0; }
                }
                break;
            }
            case SPXM_ROBOT:
                cordic_polar_bins(f.re, f.im, NB, [&f](int k, uint32_t, uint32_t mg) { f.re[k] = sat16(static_cast<int32_t>(mg)); f.im[k] = 0; });
                break;
            case SPXM_WHISPER:
                cordic_polar_bins(f.re, f.im, NB, [this, &f](int k, uint32_t, uint32_t mg) { polar_to_rect(mg, rng_.next_u32(), f.re[k], f.im[k]); });
                break;
            case SPXM_FREEZE:
            case SPXM_PITCH:
                if (mode_ == SPXM_FREEZE && freeze_) {
                    if (!have_hold_) {                                  // capture the current spectrum once
                        analyse(f);
                        for (int k = 0; k < NB; k++) { hmag_[k] = mag_[k]; hadv_[k] = adv_[k]; }
                        hexp_ = f.exp;
                        have_hold_ = true;
                        synced_ = false;                                // start from the captured phases
                    }
                    f.exp = hexp_;
                    synthesise(f, hmag_, hadv_, true);
                } else {
                    if (have_hold_) { have_hold_ = false; synced_ = false; }
                    SEC_BEGIN();
                    analyse(f);
                    SEC_MARK(12);                                       // [SEC] spectral: analysis (CORDIC per bin)
                    if (ratio_ == 65536) synced_ = false;               // identity: always follow the analysis phase
                    synthesise(f, mag_, adv_, true);
                    SEC_MARK(13);                                       // resynthesis
                }
                break;
        }
    }

    Heap *heap_ = nullptr;
    uint8_t *arrays_ = nullptr;
    uint32_t *mag_ = nullptr, *prev_ = nullptr, *synth_ = nullptr, *hmag_ = nullptr;
    int64_t *adv_ = nullptr, *hadv_ = nullptr;
    Stft stft_;
    DelayLine dry_, dry_r_;                                 // dry_r_: the right channel in stereo mode
    Noise rng_{0x5EEDu};
    int32_t mode_ = SPXM_THRU;
    q15 amount_ = 4096, mix_ = kUnity;
    ModLine ml_;
    int lo_bin_ = 0, hi_bin_ = kFftN / 2, hexp_ = 0;
    int64_t ratio_ = 65536;
    bool freeze_ = false, have_hold_ = false, synced_ = false, stereo_ = false;
};

/* ------------------------------------------------------------------ Vocoder */

class Vocoder : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Vocoder", Scope::Global, 2, 1, VOC_N, false, {"mod", "car"}, {"out"},
            {{"band_log2", 3, 1, 5}, {"gain", 256, 0, 4096}}};
        return i;
    }
    bool init(Memory &m) override { return stft_.init(*m.fast, true); }
    void reset() override { stft_.reset(); for (auto &g : gain_s_) g = 0; }
    void set_param(int idx, int32_t v) override {
        if (idx == VOC_BAND_LOG2) band_log2_ = v;
        else if (idx == VOC_GAIN) gain_ = v;
    }
    void process(const ProcessCtx &ctx, const Ports &p) override {
        stft_.process(p.in[0], p.in[1], p.out[0], ctx.frames, [this](StftFrame &f) { on_frame(f); });
    }
private:
    void on_frame(StftFrame &f) {
        int16_t mr[NB], mi[NB], cr[NB], ci[NB];
        for (int k = 0; k < NB; k++) {                                   // split X = M + jC using conjugate symmetry
            const int kk = k % kFftN == 0 ? 0 : kFftN - k;
            const int32_t ar = f.re[k], ai = f.im[k], br = f.re[kk], bi = f.im[kk];
            mr[k] = static_cast<int16_t>((ar + br) >> 1);
            mi[k] = static_cast<int16_t>((ai - bi) >> 1);
            cr[k] = static_cast<int16_t>((ai + bi) >> 1);
            ci[k] = static_cast<int16_t>(-((ar - br) >> 1));
        }
        const int bw = 1 << band_log2_;
        for (int b0 = 0, bi_ = 0; b0 < NB; b0 += bw, bi_++) {
            uint64_t em = 0, ec = 0;
            const int b1 = b0 + bw < NB ? b0 + bw : NB;
            for (int k = b0; k < b1; k++) {
                em += static_cast<uint64_t>(mr[k] * mr[k] + mi[k] * mi[k]);
                ec += static_cast<uint64_t>(cr[k] * cr[k] + ci[k] * ci[k]);
            }
            uint64_t ratio_q16 = (em << 16) / (ec + 1);                  // energy ratio, Q16
            uint32_t g = isqrt64(ratio_q16);                             // amplitude ratio, Q8
            if (g > 8192) g = 8192;
            int32_t gs = gain_s_[bi_];
            gs += (static_cast<int32_t>(g) - gs) / 2;                    // smooth across frames
            gain_s_[bi_] = gs;
            for (int k = b0; k < b1; k++) {
                const int32_t gg = (gs * gain_) >> 8;                    // Q8
                f.re[k] = sat16(static_cast<int32_t>((static_cast<int64_t>(cr[k]) * gg) >> 8));
                f.im[k] = sat16(static_cast<int32_t>((static_cast<int64_t>(ci[k]) * gg) >> 8));
            }
        }
        f.im[0] = 0;
        f.im[kFftN / 2] = 0;
        for (int k = 1; k < kFftN / 2; k++) { f.re[kFftN - k] = f.re[k]; f.im[kFftN - k] = sat16(-static_cast<int32_t>(f.im[k])); }
    }
    Stft stft_;
    int32_t band_log2_ = 3, gain_ = 256;
    int32_t gain_s_[NB] = {};
};


/* ------------------------------------------------------------------ Chorus */

class Chorus : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Chorus", Scope::Global, 2, 2, CHR_N, false, {"L", "R"}, {"L", "R"},
            {{"mode", CHRM_I, 0, 3}, {"mix", 24000, 0, kUnity}}};
        return i;
    }
    bool init(Memory &m) override {
        center_ = static_cast<int64_t>(3.345e-3 * kSampleRate * 65536.0);
        lp_ = q31_from_float(1.0 - std::exp(-2.0 * 3.14159265358979 * 9000.0 / kSampleRate));   // BBD-like band limit of the wet signal
        const int room = static_cast<int>(0.008 * kSampleRate) + 8;
        return l_.init(*m.fast, room) && r_.init(*m.fast, room);
    }
    void reset() override { l_.clear(); r_.clear(); lpl_ = lpr_ = 0; depth_cur_ = depth_tgt_; gain_cur_ = gain_tgt_; }
    void set_param(int idx, int32_t v) override {
        if (idx == CHR_MODE) {
            static const float rate[4] = {1.0f, 0.513f, 0.863f, 9.75f};
            // (the depths of the four modes, 0 / 1.805 / 1.805 / 0.25 ms, in samples Q16; GrvEP-fusion: at the run-time rate)
            const int64_t depth[4] = {0, static_cast<int64_t>(1.805e-3 * kSampleRate * 65536.0), static_cast<int64_t>(1.805e-3 * kSampleRate * 65536.0),
                                                 static_cast<int64_t>(0.25e-3 * kSampleRate * 65536.0)};
            const int mo = clamp_i32(v, 0, 3);
            inc_ = hz_to_inc(rate[mo]);
            depth_tgt_ = depth[mo];
            wet_on_ = mo != CHRM_OFF;
        } else if (idx == CHR_MIX) {
            mix_ = static_cast<q15>(v);
        }
        gain_tgt_ = wet_on_ ? static_cast<int64_t>(mix_) << 8 : 0;
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {
        if (!wet_on_ && (gain_cur_ >> 8) == 0) {                             // off and faded out: the wet gain is exactly 0, so the output is the input
            if (!idle_) { l_.clear(); r_.clear(); lpl_ = lpr_ = 0; idle_ = true; }
            for (int i = 0; i < ctx.frames; i++) { p.out[0][i] = p.in[0][i]; p.out[1][i] = p.in[1][i]; }
            return;
        }
        idle_ = false;
        int32_t mv, ms;                                                      // a cable on the mix: its line over the block, on top of the knob's
        const bool moved = ml_.begin(p.mod[CHR_MIX], mix_, ctx.frames, &mv, &ms) && wet_on_;   // smoothed gain (not while a mode fades out)
        for (int i = 0; i < ctx.frames; i++) {
            ph_ += inc_;
            depth_cur_ += (depth_tgt_ - depth_cur_) >> 11;
            gain_cur_ += (gain_tgt_ - gain_cur_) >> 11;
            const int32_t tri = ph_ < 0x80000000u ? 32767 - static_cast<int32_t>(ph_ >> 15) : static_cast<int32_t>(ph_ >> 15) - 98303;   // -1..+1
            const int64_t mod = (depth_cur_ * tri) >> 15;
            const q15 inl = p.in[0][i], inr = p.in[1][i];
            const q15 wl = l_.read_hermite(static_cast<uint32_t>(center_ + mod)), wr = r_.read_hermite(static_cast<uint32_t>(center_ - mod));
            l_.write(inl);
            r_.write(inr);
            lpl_ = lp(lpl_, wl);
            lpr_ = lp(lpr_, wr);
            int32_t g = static_cast<int32_t>(gain_cur_ >> 8);
            if (moved) { g += (mv >> 8) - mix_; g = g < 0 ? 0 : (g > kUnity ? static_cast<int32_t>(kUnity) : g); mv += ms; }
            p.out[0][i] = sat16(inl + ((to15(lpl_) * g) >> 15));
            p.out[1][i] = sat16(inr + ((to15(lpr_) * g) >> 15));
        }
    }
private:
    q31 lp(q31 state, q15 y) const { return state + shl_sat(mulh((to31(y) >> 1) - (state >> 1), lp_), 2); }
    DelayLine l_, r_;
    int64_t center_ = 0, depth_cur_ = 0, depth_tgt_ = 0, gain_cur_ = 0, gain_tgt_ = 0;
    uint32_t ph_ = 0, inc_ = 0;
    q31 lp_ = 0, lpl_ = 0, lpr_ = 0;
    q15 mix_ = 24000;
    ModLine ml_;
    bool wet_on_ = true;
    bool idle_ = false;
};

/* ------------------------------------------------------------------ Reverb (Dattorro plate) */

// The half-rate tank's converters. 2:1 decimation: half-band FIR (-1 0 9 16 9 0 -1) / 32 centred two inputs back (h = the five inputs
// before this pair): flat to well past fs / 6, exactly 6 dB down at fs / 4, a null at fs / 2. 1:2 interpolation: the even output is the
// input two steps back, the odd one the cubic midpoint between it and the next. Both have a gain of 1 at DC.
struct Down2 {
    q15 h[5] = {};
    SC_INLINE q15 run(q15 xa, q15 xb) {
        const q15 xd = sat16((-h[0] + 9 * h[2] + 16 * h[3] + 9 * h[4] - xb + 16) >> 5);
        h[0] = h[2]; h[1] = h[3]; h[2] = h[4]; h[3] = xa; h[4] = xb;
        return xd;
    }
};
struct Up2 {
    q15 h[3] = {};
    SC_INLINE void run(int32_t w, int32_t &even, int32_t &odd) {
        even = h[1];
        odd = (-h[0] + 9 * h[1] + 9 * h[2] - w + 8) >> 4;
        h[0] = h[1]; h[1] = h[2]; h[2] = sat16(w);
    }
};

class Reverb : public Module {
public:
    const ModuleInfo &info() const override {
        static const ModuleInfo i = {"Reverb", Scope::Global, 2, 2, RVB_N, false, {"L", "R"}, {"L", "R"},
            {{"predelay", 20, 0, 200}, {"decay", 26000, 0, 39321}, {"damp", 100 * kSemi, 30 * kSemi, 135 * kSemi},
             {"bandwidth", 130 * kSemi, 30 * kSemi, 135 * kSemi}, {"size", 21845, 0, kUnity}, {"mod", 12000, 0, kUnity}, {"mix", 12000, 0, kUnity},
             {"quality", 0, 0, 1}, {"stereo", ENGINE_FX_MONO ? 0 : 1, 0, 1}}};
        return i;
    }
    bool init(Memory &m) override {
        // every line is sized for the build's tank rate (quality 0); quality 1 uses half of each length, in the same buffers
        sc_ = (static_cast<int64_t>(base_sr()) << 16) / kRefRate;
        auto len = [&](int ref, int64_t f_q16) { return static_cast<int>(((static_cast<int64_t>(ref) * sc_ >> 16) * f_q16) >> 16); };
        const int64_t big = kSizeMax;
        bool ok = true;
        static const q15 in_g[4] = {24576, 24576, 20480, 20480};                           // 0.75 0.75 0.625 0.625
        for (int k = 0; k < 4; k++) { ok &= ap_in_[k].init(*m.fast, len(kInLen[k], 65536)); ap_in_[k].set_gain(in_g[k]); }
        const int exc = static_cast<int>((16 * sc_) >> 16) + 4;
        ok &= apl1_.init(*m.fast, len(672, 65536) + exc);
        ok &= apl2_.init(*m.fast, len(1800, 65536));
        ok &= apr1_.init(*m.fast, len(908, 65536) + exc);
        ok &= apr2_.init(*m.fast, len(2656, 65536));
        ok &= dl1_.init(*m.fast, len(4453, big)) && dl2_.init(*m.fast, len(3720, big));
        ok &= dr1_.init(*m.fast, len(4217, big)) && dr2_.init(*m.fast, len(3163, big));
        ok &= pre_.init(*m.bulk, base_sr() / 5 + 4);                                    // 200 ms
        apl1_.set_gain(22938);
        apr1_.set_gain(22938);                                                            // decay diffusion 1 = 0.7
        update_decay();
        configure();
        return ok;
    }
    void reset() override {
        for (auto &a : ap_in_) a.clear();
        apl1_.clear(); apl2_.clear(); apr1_.clear(); apr2_.clear();
        dl1_.clear(); dl2_.clear(); dr1_.clear(); dr2_.clear(); pre_.clear();
        bw_ = dampl_ = dampr_ = 0;
        el_ = er_ = 0;
        dcl_.reset();
        dcr_.reset();
        dco_l_.reset();
        dco_r_.reset();
        size_cur_ = size_tgt_;
        recompute_taps(true);
        dn1_ = Down2{}; dn2_ = Down2{};
        upl1_ = upl2_ = upr1_ = upr2_ = Up2{};
    }
    void set_param(int idx, int32_t v) override { bm_.set(idx, v); apply_param(idx, v); }   // GrvEP-fusion: BlockMods (module.h)
    void apply_param(int idx, int32_t v) {
        switch (idx) {
            case RVB_PREDELAY: pre_ms_ = v; pre_samples_ = v * tank_sr_ / 1000; break;
            case RVB_DECAY: decay_ = v < 0 ? 0 : (v > 39321 ? 39321 : v); over_ = decay_ > 32767; update_decay(); break;   // GrvEP-fusion: up to 1.2 (was 32400)
            case RVB_DAMP: damp_pitch_ = v; damp_ = cutoff_coef(v); break;
            case RVB_BANDWIDTH: bw_pitch_ = v; bw_coef_ = cutoff_coef(v); break;
            case RVB_SIZE: size_tgt_ = 32768 + ((static_cast<int64_t>(v) * 49152) >> 15) - 16384; break;   // 0.5 .. 1.25 in Q16
            case RVB_MOD: mod_ = static_cast<q15>(v); break;
            case RVB_MIX: mix_ = static_cast<q15>(v); break;
            case RVB_QUALITY:                                        // (only a change: the rack sends every value again on any edit)
                if ((v ? 1 : 0) != q_) { q_ = v ? 1 : 0; configure(); reset(); }
                break;
            case RVB_STEREO:
                if ((v != 0) != stereo_) { stereo_ = v != 0; reset(); }
                break;
        }
    }
    SC_HOT void process(const ProcessCtx &ctx, const Ports &p) override {
        bm_.run(p, ctx.frames, info(), [this](int j, int32_t x) { apply_param(j, x); });   // GrvEP-fusion: the modulated parameters (BlockMods)
        int32_t mv, ms;                                                      // the mix, a line over the block (a cable moves it)
        const bool moved = ml_.begin(p.mod[RVB_MIX], mix_, ctx.frames, &mv, &ms);
        if (!moved && mix_ == 0) {                                           // dry only: skip the tank (bit-identical output)
            if (!idle_) { reset(); idle_ = true; }                           // emptied once, so switching the mix up later does not release an old tail
            for (int i = 0; i < ctx.frames; i++) { p.out[0][i] = p.in[0][i]; p.out[1][i] = p.in[1][i]; }
            return;
        }
        idle_ = false;
        // size glides: the tank delays never move faster than a fraction of a sample per sample, and every
        // length / tap position is interpolated per sample (a per-block step would jump by several samples)
        int64_t step = size_tgt_ - size_cur_;
        const int64_t max_step = 48;                                                      // Q16 of the size factor per block
        step = step > max_step ? max_step : (step < -max_step ? -max_step : step);
        bool gliding = false;
        const int dec = decim_;
        if (step != 0) {
            size_cur_ += step;
            recompute_taps();
            for (int k = 0; k < kPos; k++) pstep_[k] = (offt_[k] - off_[k]) / (kBlock / dec);
            gliding = true;
        }
        // Q16 samples; at most 16 x sc_ (~780 000 at 44.1 kHz): an int32, so the modulation's products are 32 x 32 -> 64 multiplies
        const int32_t exc = static_cast<int32_t>(((16 * sc_) * mod_) >> 15);
        q15 mixv[kBlock];                                                                // the mix of each sample
        for (int k = 0; k < ctx.frames; k++) { mixv[k] = static_cast<q15>(mv >> 8); mv += ms; }
        const q15 *inl = p.in[0], *inr = p.in[1];
        q15 *ol = p.out[0], *orr = p.out[1];
        auto mixed = [&mixv](int k, q15 dry, int32_t wet) { return sat16(dry + (((wet - dry) * mixv[k]) >> 15)); };
        auto mono = [](q15 l, q15 r) { return mul15n(static_cast<q15>((l + r) >> 1), 16384); };    // mono, 6 dB of headroom for the tank
        int i = 0;
        if (kDecim0 == 1 && dec == 1) {                                                  // the tank at the sample rate
            for (; i < ctx.frames; i++) {
                int32_t wl, wr;
                tank(mono(inl[i], inr[i]), gliding, exc, wl, wr);
                ol[i] = mixed(i, inl[i], wl);
                orr[i] = mixed(i, inr[i], wr);
            }
        } else if (dec == 2) {                                                           // at half the rate
            for (; i + 1 < ctx.frames; i += 2) {
                const q15 xd = dn1_.run(mono(inl[i], inr[i]), mono(inl[i + 1], inr[i + 1]));
                int32_t wl, wr, el, odl, er, odr;
                tank(xd, gliding, exc, wl, wr);
                upl1_.run(wl, el, odl);
                if (stereo_) upr1_.run(wr, er, odr); else { er = el; odr = odl; }
                ol[i] = mixed(i, inl[i], sat16(el)); orr[i] = mixed(i, inr[i], sat16(er));
                ol[i + 1] = mixed(i + 1, inl[i + 1], sat16(odl)); orr[i + 1] = mixed(i + 1, inr[i + 1], sat16(odr));
            }
        } else if (kDecim0 == 2 && dec == 4) {                                           // at a quarter: two half-band stages each way
            for (; i + 3 < ctx.frames; i += 4) {
                const q15 d0 = dn1_.run(mono(inl[i], inr[i]), mono(inl[i + 1], inr[i + 1]));
                const q15 d1 = dn1_.run(mono(inl[i + 2], inr[i + 2]), mono(inl[i + 3], inr[i + 3]));
                int32_t wl, wr, e, o, y[4], z[4];
                tank(dn2_.run(d0, d1), gliding, exc, wl, wr);
                upl2_.run(wl, e, o);
                upl1_.run(sat16(e), y[0], y[1]);
                upl1_.run(sat16(o), y[2], y[3]);
                if (stereo_) {
                    upr2_.run(wr, e, o);
                    upr1_.run(sat16(e), z[0], z[1]);
                    upr1_.run(sat16(o), z[2], z[3]);
                } else {
                    for (int j = 0; j < 4; j++) z[j] = y[j];
                }
                for (int j = 0; j < 4; j++) { ol[i + j] = mixed(i + j, inl[i + j], sat16(y[j])); orr[i + j] = mixed(i + j, inr[i + j], sat16(z[j])); }
            }
        }
        for (; i < ctx.frames; i++) { ol[i] = inl[i]; orr[i] = inr[i]; }               // (a block not a multiple of the step: its tail dry)
        if (gliding) for (int k = 0; k < kPos; k++) off_[k] = offt_[k];                 // land exactly on the target
    }
private:
    BlockMods bm_{(1u << RVB_DECAY) | (1u << RVB_SIZE) | (1u << RVB_DAMP)};   // GrvEP-fusion (2026-12-15): modulatable once a block
    // One step of the tank at the tank rate: input (q15) -> the two wet outputs (before the dry/wet mix).
    // GrvEP-fusion (2026-12-15, the owner: "faire en sorte d'optimiser le module"): in IRAM. `inline` alone, GCC kept it out of line (~4 KB)
    // and in the flash: run from there, its instruction-cache misses at each block were ~30 % of the reverb (board, RACK, 4 voices:
    // 55 -> 37 M cycles a second). Reading the lines by spans (as Delay2) changed nothing: not the PSRAM's cost.
    SC_HOT void tank(q15 xin, bool gliding, int32_t exc, int32_t &wl, int32_t &wr) {
        if (gliding) for (int k = 0; k < kPos; k++) off_[k] += pstep_[k];
        SEC_BEGIN();
        const uint32_t len_l1 = pos(0), len_l2 = pos(1), len_r1 = pos(2), len_r2 = pos(3);
        q15 x = xin;
        if (pre_samples_ > 0) { const q15 d = pre_.read(pre_samples_); pre_.write(x); x = d; } else pre_.write(x);
        bw_ = lp(bw_, x, bw_coef_);
        x = to15(bw_);
        for (auto &a : ap_in_) x = a.process(x);
        SEC_MARK(0);                                                                  // pre-delay, bandwidth, 4 input allpasses

        ph1_ += inc1_;
        ph2_ += inc2_;
        const uint32_t m1 = static_cast<uint32_t>(static_cast<int64_t>(base_l1_) + ((static_cast<int64_t>(sine(ph1_)) * exc) >> 15));
        const uint32_t m2 = static_cast<uint32_t>(static_cast<int64_t>(base_r1_) + ((static_cast<int64_t>(sine(ph2_)) * exc) >> 15));

        SEC_MARK(1);                                                                  // modulation (2 sines)
        // figure-8 tank: each half is fed by the input plus the decayed end of the other half
        const q15 in_l = fbw(x + dm(er_)), in_r = fbw(x + dm(el_));                // (GrvEP-fusion: dm / fbw, a decay up to 1.2)
        // left half
        const q15 a_l = apl1_.process_mod(in_l, m1);
        const q15 d1_l = dcl_.process(dl1_.read_lerp(len_l1));                          // the DC blocker stops rounding bias from piling up in the loop
        dl1_.write(a_l);
        dampl_ = lp(dampl_, d1_l, damp_);
        const q15 c_l = apl2_.process(fbw(dm(to15(dampl_))));
        el_ = dl2_.read_lerp(len_l2);
        dl2_.write(c_l);
        SEC_MARK(2);                                                                  // left half
        // right half
        const q15 a_r = apr1_.process_mod(in_r, m2);
        const q15 d1_r = dcr_.process(dr1_.read_lerp(len_r1));
        dr1_.write(a_r);
        dampr_ = lp(dampr_, d1_r, damp_);
        const q15 c_r = apr2_.process(fbw(dm(to15(dampr_))));
        er_ = dr2_.read_lerp(len_r2);
        dr2_.write(c_r);
        SEC_MARK(3);                                                                  // right half

        // output taps (Dattorro 1997, scaled to this sample rate and size)
        const int32_t yl = dr1_.read_lerp(pos(4)) + dr1_.read_lerp(pos(5)) - apr2_.tap(t_ap_[0]) + dr2_.read_lerp(pos(6))
                         - dl1_.read_lerp(pos(7)) - apl2_.tap(t_ap_[1]) - dl2_.read_lerp(pos(8));
        wl = dco_l_.process(sat16((yl * 19661) >> 14));                               // x 0.6, doubled: gives back the input headroom; DC removed
        if (stereo_) {
            const int32_t yr = dl1_.read_lerp(pos(9)) + dl1_.read_lerp(pos(10)) - apl2_.tap(t_ap_[2]) + dl2_.read_lerp(pos(11))
                             - dr1_.read_lerp(pos(12)) - apr2_.tap(t_ap_[3]) - dr2_.read_lerp(pos(13));
            wr = dco_r_.process(sat16((yr * 19661) >> 14));
        } else {
            wr = wl;                                                                  // mono: the left output only (7 of the 14 taps)
        }
        SEC_MARK(4);                                                                  // output taps + DC blockers
    }
    // GrvEP-fusion (2026-12-15, the owner: "je veux pouvoir régler Reverb > dec à 1.2"): the decay an int32 up to 39321 (1.2); past 1 the
    // tank's two feedback points go through a soft clip (a cubic at +-kOverLvl of full scale): the tail grows to a bounded drone. Under 1
    // dm() is mul15n() and fbw() sat16(): bit-identical.
    static constexpr float kOverLvl = 0.25f;
    int32_t dm(q15 x) const { return (static_cast<int32_t>(x) * decay_ + (1 << 14)) >> 15; }
    q15 fbw(int32_t s) const {
        if (!over_) return sat16(s);
        float f = static_cast<float>(s) * (1.0f / (32768.0f * kOverLvl));
        f = f > 1.5f ? 1.5f : (f < -1.5f ? -1.5f : f);
        return sat16(static_cast<int32_t>((f - 0.148148f * f * f * f) * (32767.0f * kOverLvl)));
    }
    bool over_ = false;
    static constexpr int kDecim0 = ENGINE_REVERB_HALF ? 2 : 1;                      // the build's tank rate: kSampleRate / kDecim0 (quality 0)
    static int base_sr() { return kSampleRate / kDecim0; }                          // GrvEP-fusion: the run-time rate (was a constexpr kBaseSR)
    static constexpr int kRefRate = 29761;                        // Dattorro's reference sample rate
    static constexpr int kPos = 14;                               // 4 tank lengths + 10 output taps, all size-scaled
    static constexpr int kInLen[4] = {142, 107, 379, 277};        // the input diffusers at the reference rate
    uint32_t pos(int k) const { return static_cast<uint32_t>(off_[k]); }
    static constexpr int64_t kSizeMax = 81920;                    // 1.25 in Q16
    // Everything that follows the tank rate (quality): the scale of every length, the fixed all-pass delays, the pre-delay, the
    // coefficients, the DC blockers' corner, the modulation's phase step.
    void configure() {
        decim_ = kDecim0 << q_;
        tank_sr_ = kSampleRate / decim_;
        sc_ = (static_cast<int64_t>(tank_sr_) << 16) / kRefRate;
        auto len = [&](int ref) { return static_cast<int>((static_cast<int64_t>(ref) * sc_) >> 16); };
        for (int k = 0; k < 4; k++) ap_in_[k].set_delay(len(kInLen[k]));
        apl2_.set_delay(len(1800));
        apr2_.set_delay(len(2656));
        pre_samples_ = pre_ms_ * tank_sr_ / 1000;
        damp_ = cutoff_coef(damp_pitch_);
        bw_coef_ = cutoff_coef(bw_pitch_);
        dcl_.set_corner(8.0f, tank_sr_);
        dcr_.set_corner(8.0f, tank_sr_);
        dco_l_.set_corner(8.0f, tank_sr_);
        dco_r_.set_corner(8.0f, tank_sr_);
        inc1_ = hz_to_inc(0.9f) * decim_;                                                 // phase per tank step
        inc2_ = hz_to_inc(1.1f) * decim_;
        recompute_taps(true);
    }
    q31 cutoff_coef(int32_t pitch) const {
        const float fc = 440.0f * std::exp2f(static_cast<float>(pitch - 69 * kSemi) / (12.0f * kSemi));
        return q31_from_f(-std::expm1f(-6.2831853f * fc / static_cast<float>(tank_sr_)));
    }
    static q31 lp(q31 state, q15 y, q31 coef) { return state + shl_sat(mulh((to31(y) >> 1) - (state >> 1), coef), 2); }
    void update_decay() {
        int32_t dd2 = decay_ + 4915;                                // decay + 0.15
        dd2 = clamp_i32(dd2, 8192, 16384);                          // clamped to 0.25 .. 0.5
        apl2_.set_gain(static_cast<q15>(dd2));
        apr2_.set_gain(static_cast<q15>(dd2));
    }
    // Q16 delay lengths and tap offsets from the current size
    void recompute_taps(bool snap = false) {
        auto SQ = [&](int ref) { return ((static_cast<int64_t>(ref) * sc_) >> 16) * size_cur_; };   // samples x size -> Q16
        static const int ref[kPos] = {4453, 3720, 4217, 3163, 266, 2974, 1996, 1990, 1066, 353, 3627, 2673, 2111, 121};
        for (int k = 0; k < kPos; k++) {
            int64_t v = SQ(ref[k]);
            offt_[k] = v < 2 * 65536 ? 2 * 65536 : v;
            if (snap) off_[k] = offt_[k];
        }
        auto A = [&](int ref) { return static_cast<int>((static_cast<int64_t>(ref) * sc_) >> 16); };
        t_ap_[0] = A(1913); t_ap_[1] = A(187); t_ap_[2] = A(1228); t_ap_[3] = A(335);
        base_l1_ = static_cast<uint32_t>(static_cast<int64_t>(672) * sc_);                // Q16 samples
        base_r1_ = static_cast<uint32_t>(static_cast<int64_t>(908) * sc_);
    }

    Allpass ap_in_[4], apl1_, apl2_, apr1_, apr2_;
    DelayLine dl1_, dl2_, dr1_, dr2_, pre_;
    int64_t sc_ = 65536, size_cur_ = 65536, size_tgt_ = 65536;
    int64_t off_[kPos] = {}, offt_[kPos] = {}, pstep_[kPos] = {};
    uint32_t base_l1_ = 0, base_r1_ = 0;
    int t_ap_[4] = {};
    DcBlocker dcl_, dcr_, dco_l_, dco_r_;
    uint32_t ph1_ = 0, ph2_ = 0, inc1_ = 0, inc2_ = 0;
    q31 bw_ = 0, dampl_ = 0, dampr_ = 0, damp_ = 0, bw_coef_ = 0;
    ModLine ml_;
    q15 el_ = 0, er_ = 0, mod_ = 12000, mix_ = 12000;
    int32_t decay_ = 26000;   // GrvEP-fusion: an int32 (up to 1.2)
    int q_ = 0, decim_ = kDecim0, tank_sr_ = base_sr();
    bool stereo_ = !ENGINE_FX_MONO;
    int32_t pre_ms_ = 20, damp_pitch_ = 100 * kSemi, bw_pitch_ = 130 * kSemi;
    int pre_samples_ = 20 * base_sr() / 1000;
    Down2 dn1_, dn2_;                                             // the half-rate tank's decimators (48 -> 24 -> 12 kHz)
    Up2 upl1_, upl2_, upr1_, upr2_;                               // and interpolators per channel (1: to the sample rate, 2: the quarter's first)
    bool idle_ = false;
};

template <typename T>
ModuleType type_of() { return module_type_of<T>(); }

}  // namespace

void register_fx_modules(Registry &r) {
    r.add(T_DELAY, type_of<Delay>());
    r.add(T_DELAY2, type_of<Delay2>());   // GrvEP-fusion
    r.add(T_SPECTRAL, type_of<SpectralFx>());
    r.add(T_VOCODER, type_of<Vocoder>());
    r.add(T_CHORUS, type_of<Chorus>());
    r.add(T_REVERB, type_of<Reverb>());
    r.add(T_HADAMARD, hadamard_reverb_type());
}

}  // namespace sc

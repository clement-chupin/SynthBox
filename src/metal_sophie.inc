// MODE_METAL's sound: SOPHIE, a metallic FM percussion synthesizer, ported from Matt Estela's "Sophie for Schwung"
// (https://github.com/mestela/schwung-sophie, src/dsp/sophie.c, MIT; its PIPE / BOOM models and smooth feedback come from
// soejrd/digisophie, MIT). Included by audio_engine.cpp ("METAL" section); the UI side is src/modes/metal.inc.
//
//   MIT License
//   Copyright (c) 2026 Matt Estela
//   Copyright (c) 2026 digisophie contributors
//   Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
//   documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
//   rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
//   persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice
//   and this permission notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS
//   PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
//   MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
//   HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
//   ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// The voice (trigger_voice() / render_voice()) is the original's, line for line, with these GrvEP-fusion changes for the
// ESP32-S3 (each marked "GrvEP:" below):
//   - 6 voices, not 12 (the board's CPU); the steal crossfade kept;
//   - sinf() through a 1024-point table with linear interpolation (digisophie also uses a table); the pitch, the FM index,
//     the ratios and the filter's coefficient at a control rate of 8 samples (digisophie: 4), the drive / crush curves at
//     note-on (they only depend on the patch, captured at note-on in Hit mode; Live only moves Color / Metal / Feedback /
//     Cutoff / Resonance);
//   - the Ring delay in int16 (PSRAM, metalAlloc()), and skipped while the hit's Ring Mix and Feedback are 0 (the original
//     only writes the buffer then: nothing of it is heard);
//   - a 7th model KICK: the original's kick topology, which it gives pad 1 when its model is FUSE..SHARD (Overtone names it
//     KICK); here any pad can have it and pad 1 is an ordinary pad;
//   - the trigger's note / velocity come from the mode (a pad's own note = 36 + pad, as the original's MIDI mapping);
//   - a voice can be computed at half the rate (22.05 kHz) and linearly interpolated, as digisophie does at 24 kHz (2026-12-01, the
//     owner: R1-R3's FX refused "à cause de l'utilisation cpu" in METAL): half the cost, but duller (no air above 11 kHz: measured 30-50 %
//     less brightness), so ECO only (NORMAL / HAUTE: full); fixed at each hit; every per-sample coefficient is converted (metK()), the
//     filter runs twice (the full rate's cutoff). (metControl / metRenderVoice in IRAM: no gain measured, they are inlined in metalRender.)

namespace {
constexpr int kMetVoices = 6;              // GrvEP: 12 in the original
constexpr int kMetDelayLen = 1536;         // ~34 ms at 44.1 kHz (SOPHIE_MAX_DELAY_SAMPLES)
constexpr int kMetCtl = 8;                 // GrvEP: the control rate
constexpr float kMetPi = 3.14159265358979323846f, kMetTau = 2.0f * kMetPi;
constexpr int kMetSinN = 1024;      // (digisophie: 1024)
float *g_metSin = nullptr;          // GrvEP: kMetSinN + 1 floats in PSRAM (metalAlloc(); 4 KB of internal RAM before 2026-12-10)

inline float metClamp(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }
// GrvEP: 1 / d (d >= 1) without a division (the S3's FPU has none: a software routine a call), a bit-trick guess + 3 Newton steps
// (relative error < 1e-6 here)
inline float metRecip(float d) {
    union { float f; int32_t i; } u = {d};
    u.i = 0x7EF311C7 - u.i;
    float r = u.f;
    r = r * (2.0f - d * r); r = r * (2.0f - d * r); r = r * (2.0f - d * r);
    return r;
}
inline float metSoft(float x) { return x * metRecip(1.0f + fabsf(x)); }   // soft_clip(): x / (1 + |x|)
inline float metSinT(float rad) {          // GrvEP: sinf() from the table (any argument above -2^16 rad)
    float f = rad * ((float)kMetSinN / kMetTau) + (float)(kMetSinN * 64);
    const int32_t i = (int32_t)f;
    const float fr = f - (float)i;
    const int32_t k = i & (kMetSinN - 1);
    return g_metSin[k] + (g_metSin[k + 1] - g_metSin[k]) * fr;
}
inline float metWrap(float x) {            // wrap_phase()
    if (x >= kMetTau) x -= kMetTau;
    if (x < 0.0f) x += kMetTau;
    return x;
}
inline float metWrapC(float x) {           // wrap_continuous(), GrvEP: no floorf / division (x >= 0 here)
    if (x >= kMetTau) x -= kMetTau * (float)(int32_t)(x * (1.0f / kMetTau));
    return x;
}
inline uint32_t metXor(uint32_t *s) {
    uint32_t x = *s ? *s : 0x6d2b79f5u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *s = x;
    return x;
}
inline float metNoise(uint32_t *s) { return (float)(metXor(s) & 0x00ffffffu) * (2.0f / 16777215.0f) - 1.0f; }

struct MetVoice {
    float carrier_phase, mod1_phase, mod2_phase, mod3_phase, sub_phase, upper_phase, split_phase;
    float metal_env, metal_mul, amp_mul, pitch_mul;
    float color_s, metal_s, feedback_s, cutoff_s, resonance_s;
    float last, steal_tail;
    int steal_left;
    float amp_env, pitch_env, attack, feedback_z, filter_low, filter_band, noise_z, base_hz, velocity;
    float crush_hold; int crush_count;
    float delay_lp; int delay_pos;
    float sus, sus_mul;   // GrvEP: a held pad's floor (audioMetalSetPadHold()): the level stops falling there, then fades by sus_mul
    uint8_t capFade;      // GrvEP: faded out by the load governor's cap (metalSetCap())
    uint8_t held;         // GrvEP: its key held (audioMetalSetPadHold()'s keep): given up last; its choke clears it
    int pad_index;
    MetalPatch patch;
    uint32_t age, rng;
    int active;
    // GrvEP: the control-rate values and the note-on curves
    int ctl;
    float inc, r1, r2, r3, index, fbScale, f, q, cutPos;
    float driveGain, driveNorm, crushLevels, crushInv; int crushDiv; bool ring;
    bool half; float hPrev, hCur;            // GrvEP: computed at half the rate (interpolated in metalRender())
};
MetVoice g_met[kMetVoices];
int16_t *g_metDelay = nullptr;             // kMetVoices x kMetDelayLen (PSRAM)
static float g_metPadSus[METAL_ENGINE_PADS], g_metPadSusSec[METAL_ENGINE_PADS];   // GrvEP: audioMetalSetPadHold()
static bool g_metPadKeep[METAL_ENGINE_PADS];
MetalPatch *g_metPads = nullptr;           // GrvEP: METAL_ENGINE_PADS in PSRAM (metalAlloc()); the pads' patches (UI-written; Live tails follow them); GrvEP: 16..23 DRUMS2's
float g_metControlSlew = 0, g_metFeedbackSlew = 0, g_metControlSlewH = 0, g_metFeedbackSlewH = 0;
int g_metStealSamples = 1, g_metStealSamplesH = 1;
float g_metStealInv = 1.0f, g_metStealInvH = 1.0f;
std::atomic<bool> g_metHalf{true};
// GrvEP: a one-pole's per-sample coefficient for a voice at half the rate (the same time constant: 1 - (1 - c)^2)
inline float metK(float c, bool half) { return half ? c * (2.0f - c) : c; }
uint32_t g_metAge = 0, g_metRng = 0x534f5048u;
std::atomic<uint8_t> g_metSounding{0};
std::atomic<int32_t> g_metPeak{0};
// the hits: a small multi-producer ring (the keys' task and loop()), read at a block's start
struct MetHit { std::atomic<uint32_t> seq{0}; uint8_t pad, note; float vel, tune, decayMul; };
constexpr uint32_t kMetHitN = 32;
MetHit g_metHits[kMetHitN];
std::atomic<uint32_t> g_metHitW{0};
uint32_t g_metHitR = 0;

std::atomic<uint8_t> g_metCap{kMetVoices};   // GrvEP (2026-12-18, MPC's cymbals on the board: 4 long voices took the 2nd core whole, the task
                                             // watchdog rebooted it): the load governor's cap (feVoiceGovern(), metalSetCap()); the voices past it fade out
std::atomic<uint8_t> g_metMaxVoices{4};   // GrvEP: the quality profile's (audioSetQuality(): ECO 3, NORMAL 4, HAUTE 6; board 2026-12-01: 6 = 0.85)
// GrvEP (2026-12-02, the owner: "un kick avec un gros delay [...] si je le joue 4 fois de suite, ça fait un gros grésillement"): a pad
// hit again takes its own sounding voice (a drum machine's re-trigger, the steal's crossfade from its tail) instead of another one:
// four long kicks in a row were four voices (~300 us each) under a DELAY, the board's load 1.08 and ~60 dropouts a second.
// GrvEP (2026-12-19, the owner: "si je maintiens un élément ouvert en en jouant un autre, ça peut fermer le premier prématurément"): the
// voice given up is the least worth keeping (`metKeep()`): a held pad's (sus > 0: MPC's open charley) last, then the quietest; it was
// the oldest, so a hat held under 3 more hits (NORMAL's 4 voices, 2 under the governor) was the one cut.
static inline float metKeep(const MetVoice &v) { return (v.held || v.sus > 0.0f ? 10.0f : 0.0f) + v.amp_env * v.velocity; }
static int metLive(int *weakest) {   // the voices sounding and not fading out; *weakest = the least worth keeping of them
    int n = 0, w = -1;
    for (int i = 0; i < kMetVoices; ++i) {
        const MetVoice &v = g_met[i];
        if (!v.active || v.capFade) continue;
        ++n;
        if (w < 0 || metKeep(v) < metKeep(g_met[w])) w = i;
    }
    if (weakest) *weakest = w;
    return n;
}
MetVoice *metAllocate(int pad) {
    int nv = g_metMaxVoices.load(std::memory_order_relaxed);
    const int cap = g_metCap.load(std::memory_order_relaxed);
    if (cap < nv) nv = cap < 1 ? 1 : cap;
    for (int i = 0; i < kMetVoices; ++i) if (g_met[i].active && !g_met[i].capFade && g_met[i].pad_index == pad) return &g_met[i];
    int weakest;
    if (metLive(&weakest) >= nv && weakest >= 0) return &g_met[weakest];
    int fading = -1;   // a free slot, else the quietest voice fading out
    for (int i = 0; i < kMetVoices; ++i) {
        if (!g_met[i].active) return &g_met[i];
        if (fading < 0 || g_met[i].amp_env < g_met[fading].amp_env) fading = i;
    }
    return &g_met[fading < 0 ? 0 : fading];
}
// trigger_voice()
void metTrigger(int pad_index, int note, float vel, float tuneOfs, float decayMul) {
    if (pad_index < 0 || pad_index >= METAL_ENGINE_PADS) return;
    MetVoice *v = metAllocate(pad_index);
    const float tail = v->active ? v->last : 0.0f;
    const int stolen = v->active;
    const int vi = (int)(v - g_met);
    memset((void *)v, 0, sizeof(*v));
    v->half = g_metHalf.load(std::memory_order_relaxed);
    v->steal_tail = tail;
    v->steal_left = stolen ? (v->half ? g_metStealSamplesH : g_metStealSamples) : 0;
    v->active = 1;
    v->age = ++g_metAge;
    v->velocity = metClamp(vel, 0.01f, 1.0f);
    v->patch = g_metPads[pad_index];
    v->patch.decay = metClamp(v->patch.decay * decayMul, 0.03f, 4.0f);   // GrvEP: the joystick's JY
    v->pad_index = pad_index;
    v->color_s = v->patch.color; v->metal_s = v->patch.metal;
    v->feedback_s = v->patch.feedback; v->cutoff_s = v->patch.cutoff;
    v->resonance_s = v->patch.resonance;
    const int legacy_kick = v->patch.model == METAL_KICK;               // GrvEP: (pad_index == 0 && model < 4) in the original
    const float pitch_time = legacy_kick ? 0.075f : 0.028f;
    const float sr = v->half ? (float)kSampleRate * 0.5f : (float)kSampleRate;
    v->amp_mul = expf(logf(0.00012f) / (metClamp(v->patch.decay, 0.03f, 4) * sr));
    v->pitch_mul = expf(-1.0f / (pitch_time * sr));
    const float metal_ms = v->patch.metal_decay > 0 ? fmaxf(5.0f, v->patch.metal_decay) : 135.0f;
    v->metal_mul = expf(-1.0f / (metal_ms * 0.001f * sr));
    v->metal_env = 1.0f;
    v->base_hz = metClamp(440.0f * exp2f(((float)note - 69.0f) / 12.0f) * exp2f((v->patch.tune + tuneOfs) / 12.0f), 20.0f, 10000.0f);
    v->amp_env = 1.0f;
    v->held = g_metPadKeep[pad_index];
    v->sus = g_metPadSus[pad_index];   // GrvEP: a held pad (MPC's open charley): rings while held, until its choke
    v->sus_mul = v->sus > 0.0f ? expf(logf(0.00012f) / (fmaxf(g_metPadSusSec[pad_index], 0.1f) * sr)) : 1.0f;
    v->pitch_env = 1.0f;
    v->attack = 0.0f;
    v->rng = metXor(&g_metRng) ^ ((uint32_t)note << 16) ^ (uint32_t)(vel * 127.0f);
    v->mod2_phase = metNoise(&v->rng) * 0.12f;
    v->mod3_phase = metNoise(&v->rng) * 0.08f;
    // GrvEP: the patch's drive / crush curves, once (render_voice() computes them every sample)
    const MetalPatch &p = v->patch;
    const float drive = metClamp(p.drive * 0.01f, 0.0f, 1.0f);
    const float drive_units = drive <= 0.5f ? drive * 100.0f : 50.0f + 250.0f * powf((drive - 0.5f) * 2.0f, 1.5f);
    v->driveGain = 1.0f + drive_units * 0.075f;
    float norm = metSoft(v->driveGain);
    if (drive > 0.5f) { const float t = (drive - 0.5f) * 2.0f; norm += (1.0f - norm) * 0.72f * t; }
    v->driveNorm = 1.0f / norm;
    const float crush = p.crush * 0.01f;
    v->crushDiv = crush >= 0.005f ? 1 + (int)(crush * crush * 31.0f) : 0;
    if (v->half && v->crushDiv) v->crushDiv = (v->crushDiv + 1) / 2;   // (its hold in the voice's own samples)
    v->crushLevels = exp2f(15.0f - crush * 12.0f);
    v->crushInv = 1.0f / v->crushLevels;
    v->ring = p.ring_mix > 0.0f || p.ring_feedback > 0.0f;
    if (v->ring && g_metDelay) memset(g_metDelay + vi * kMetDelayLen, 0, kMetDelayLen * sizeof(int16_t));
    v->ctl = 0;
}
// GrvEP: render_voice()'s slowly moving values, every kMetCtl samples
inline void metControl(MetVoice *v) {
    const MetalPatch *p = &v->patch;
    const int legacy_kick = p->model == METAL_KICK;
    const int shaped = p->metal_decay > 0 || (p->model >= 4 && p->model <= 5);
    const int smooth = p->feedback_mode == 1;
    if (p->tail_mode == 1) {               // Live: the pad's current values, slewed (5 ms; per control step here)
        const MetalPatch *t = &g_metPads[v->pad_index];
        const float k = v->half ? g_metControlSlewH : g_metControlSlew;
        v->color_s += (t->color - v->color_s) * k;
        v->metal_s += (t->metal - v->metal_s) * k;
        v->feedback_s += (t->feedback - v->feedback_s) * k;
        v->cutoff_s += (t->cutoff - v->cutoff_s) * k;
        v->resonance_s += (t->resonance - v->resonance_s) * k;
    }
    const float color = v->color_s * 0.01f, metal = v->metal_s * 0.01f;
    float feedback = v->feedback_s * 0.01f;
    if (smooth) feedback *= feedback;
    const float brightness = shaped ? v->metal_env : v->pitch_env;
    const float sweep_range = legacy_kick ? 2.5f : 4.5f;
    const float sweep_oct = p->sweep * 0.01f * sweep_range * v->pitch_env;
    const float hz = metClamp(v->base_hz * exp2f(sweep_oct), 18.0f, 18000.0f);
    v->r1 = 0.47f + color * color * 7.6f;
    if (p->model == 4) v->r1 = 1.31f + color * 6.0f;
    if (p->model == 5) v->r1 = 0.60f + color * 4.2f;
    v->r2 = 1.31f + color * 11.17f;
    v->r3 = 2.07f + (1.0f - color) * 15.73f;
    const float sr = v->half ? (float)kSampleRate * 0.5f : (float)kSampleRate;
    v->inc = kMetTau * hz / sr;
    v->fbScale = feedback * (2.0f + metal * 10.0f);
    v->index = metal * metal * (2.0f + 24.0f * (0.25f + brightness * 0.75f));
    if (smooth) {
        const float bandwidth = fmaxf(100.0f, sr * 0.45f - hz);
        const float rate = hz * v->r1 * (1.0f + metal * 2.5f);
        v->index = fminf(v->index, bandwidth / fmaxf(rate, 1.0f));
    }
    const float fc = fminf(40.0f * powf(400.0f, v->cutoff_s * 0.01f), 0.25f * (float)kSampleRate);   // GrvEP: under fs / 4 (ECO 16 kHz: sin(pi) closed it; past 0.16 fs the 0.95 clamp holds anyway)
    v->f = metClamp(2.0f * metSinT(kMetPi * fc / (float)kSampleRate), 0.001f, 0.95f);   // (the full rate's: at half the rate the filter runs twice)
    v->q = metClamp(1.0f - v->resonance_s * 0.009f, 0.05f, 1.0f);
    v->cutPos = metClamp(v->cutoff_s * 0.01f, 0.0f, 1.0f);
}
// render_voice()
inline float metRenderVoice(MetVoice *v, int16_t *dly) {
    if (!v->active) return 0.0f;
    const MetalPatch *p = &v->patch;
    const int legacy_kick = p->model == METAL_KICK;
    const int shaped = p->metal_decay > 0 || (p->model >= 4 && p->model <= 5);
    const int smooth = p->feedback_mode == 1;
    v->amp_env *= v->amp_mul;
    if (v->amp_env < v->sus) { v->sus *= v->sus_mul; v->amp_env = v->sus; }   // GrvEP: a held pad's floor
    v->pitch_env *= v->pitch_mul;
    v->metal_env *= v->metal_mul;
    if (v->metal_env < 0.000001f) v->metal_env = 0.0f;
    const bool half = v->half;
    v->attack += (1.0f - v->attack) * (half ? 0.162775f : 0.085f);
    if (v->amp_env < 0.00012f) { v->active = 0; return 0.0f; }
    if (v->ctl <= 0) { metControl(v); v->ctl = kMetCtl; }
    v->ctl--;
    const float color = v->color_s * 0.01f, metal = v->metal_s * 0.01f;
    float feedback = v->feedback_s * 0.01f;
    if (smooth) feedback *= feedback;
    const float brightness = shaped ? v->metal_env : v->pitch_env;
    const float inc = v->inc, index = v->index;

    v->carrier_phase = metWrap(v->carrier_phase + inc);
    v->mod1_phase = metWrap(v->mod1_phase + inc * v->r1);
    v->mod2_phase = metWrap(v->mod2_phase + inc * v->r2);
    v->mod3_phase = metWrap(v->mod3_phase + inc * v->r3);
    if (smooth || (p->model >= 4 && p->model <= 5)) {
        v->carrier_phase = metWrapC(v->carrier_phase);
        v->mod1_phase = metWrapC(v->mod1_phase);
        v->mod2_phase = metWrapC(v->mod2_phase);
        v->mod3_phase = metWrapC(v->mod3_phase);
    }
    if (smooth) {
        v->sub_phase = metWrapC(v->sub_phase + inc * (legacy_kick ? 0.503f : 0.501f));
        v->upper_phase = metWrapC(v->upper_phase + inc * (legacy_kick ? 2.01f : 1.997f));
        v->split_phase = metWrapC(v->split_phase + inc * 1.003f);
    }
    const float fb = v->feedback_z * v->fbScale;
    const float m1 = metSinT(v->mod1_phase + fb);
    const float m2 = metSinT(v->mod2_phase + m1 * metal * 2.5f);
    const float m3 = metSinT(v->mod3_phase);
    float out;
    if (legacy_kick) {
        const float body = metSinT(v->carrier_phase);
        const float folded = metSinT(body * (1.0f + color * 2.2f));
        const float texture = metSinT(v->carrier_phase + m2 * (0.18f + feedback * 1.35f));
        const float n = metNoise(&v->rng);
        v->noise_z += (n - v->noise_z) * (half ? 0.5376f : 0.32f);
        const float click = v->noise_z * v->pitch_env;
        out = body * (0.86f - color * 0.08f) + folded * (0.14f + color * 0.08f)
            + texture * metal * 0.18f * (shaped ? brightness : 1.0f) + click * (0.012f + metal * 0.035f);
    } else switch (p->model) {
    default:   // FUSE: two modulators in series, highly responsive feedback
        out = metSinT(v->carrier_phase + index * (m2 * 0.72f + m1 * 0.28f));
        break;
    case 1:    // STACK: dense additive / FM stack
        out = metSinT(v->carrier_phase + index * 0.62f * m1)
            + 0.55f * metSinT((smooth ? v->sub_phase : v->carrier_phase * 0.501f) + index * 0.35f * m2)
            + 0.32f * metSinT((smooth ? v->upper_phase : v->carrier_phase * 1.997f) + index * 0.22f * m3);
        out *= 0.56f;
        break;
    case 2:    // SPLIT: parallel operators with asymmetric modulation
        out = 0.62f * metSinT(v->carrier_phase + index * m1)
            + 0.38f * metSinT((smooth ? v->split_phase : v->carrier_phase * 1.003f) - index * 0.71f * m2)
            + 0.18f * m3;
        break;
    case 4: {  // PIPE: FM carrier mixed with an inharmonic ring
        const float body = metSinT(v->carrier_phase + index * m1);
        const float ring_mix = 0.3125f + metal * 0.5f + brightness * 0.125f;
        out = (body * (1.0f - ring_mix) + body * m1 * ring_mix) * 1.25f;
        break;
    }
    case 5: {  // BOOM: clean fundamental with a receding metallic skin
        const float body = metSinT(v->carrier_phase);
        const float edge = metSinT(v->carrier_phase + index * m1);
        const float edge_mix = 0.0625f + metal * brightness * 0.5f;
        out = body * (1.0f - edge_mix) + edge * edge_mix;
        break;
    }
    case 3: {  // SHARD: 12-bit wavetable / noise hybrid
        const float stair = (float)(int32_t)(v->carrier_phase * (32.0f / kMetTau)) * (kMetTau / 32.0f);
        const float n = metNoise(&v->rng);
        v->noise_z += (n - v->noise_z) * metK(0.02f + color * 0.35f, half);
        out = metSinT(stair + index * 0.55f * m1) * (0.85f - metal * 0.25f)
            + v->noise_z * metal * 0.42f * (shaped ? brightness : 1.0f);
        break;
    }
    }
    const float feedback_out = metSoft(out * 1.4f);
    v->feedback_z = smooth ? v->feedback_z + (feedback_out - v->feedback_z) * (half ? g_metFeedbackSlewH : g_metFeedbackSlew) : feedback_out;
    out *= v->amp_env * v->attack;
    out *= p->level * 0.01f;
    if (v->crushDiv) {
        if (v->crush_count <= 0) { v->crush_hold = out; v->crush_count = v->crushDiv; }
        out = v->crush_hold;
        v->crush_count--;
        const float y = out * v->crushLevels + 0.5f;
        out = (float)(int32_t)(y + 65536.0f) - 65536.0f;                  // floorf
        out *= v->crushInv;
    }
    const float dry = metSoft(out * v->driveGain) * v->driveNorm * v->velocity;
    if (v->ring && dly) {   // the per-voice short feedback delay (a resonant comb below ~10 ms)
        float delay_samples = metClamp(p->ring_time * 0.001f * (half ? (float)kSampleRate * 0.5f : (float)kSampleRate), 1.0f, (float)(kMetDelayLen - 2));
        float read = (float)v->delay_pos - delay_samples;
        if (read < 0.0f) read += (float)kMetDelayLen;
        const int r0 = (int)read;
        const int rn = r0 + 1 >= kMetDelayLen ? 0 : r0 + 1;
        const float frac = read - (float)r0;
        float delayed = ((float)dly[r0] * (1.0f - frac) + (float)dly[rn] * frac) * (1.0f / 32767.0f);
        const float tone = metK(0.02f + p->ring_tone * 0.0098f, half);
        v->delay_lp += tone * (delayed - v->delay_lp);
        delayed = v->delay_lp;
        dly[v->delay_pos] = (int16_t)(metClamp(dry + delayed * p->ring_feedback * 0.01f, -1.0f, 1.0f) * 32767.0f);
        if (++v->delay_pos >= kMetDelayLen) v->delay_pos = 0;
        const float mix = p->ring_mix * 0.01f;
        out = dry * (1.0f - mix) + delayed * mix;
    } else out = dry;
    // the per-pad filter, last
    float high = 0.0f;
    for (int pass = half ? 2 : 1; pass > 0; pass--) {   // GrvEP: at half the rate, twice (the original's cutoff and its 0.95 clamp, ~7 kHz)
        v->filter_low += v->f * v->filter_band;
        high = out - v->filter_low - v->q * v->filter_band;
        v->filter_band += v->f * high;
    }
    switch (p->filter_type) {
    case 0: out = v->filter_low; break;
    case 1: out = high; break;
    case 2: out = high + v->filter_low; break;
    case 4: out = v->filter_band; break;
    default: {   // DJ: low-pass at the left, band-pass in the middle, high-pass at the right
        const float pos = v->cutPos;
        if (pos < 0.5f) { const float t = pos * 2.0f; out = v->filter_low * (1.0f - t) + v->filter_band * t; }
        else { const float t = (pos - 0.5f) * 2.0f; out = v->filter_band * (1.0f - t) + high * t; }
    }
    }
    if (v->steal_left) {
        const float t = (float)v->steal_left-- * (half ? g_metStealInvH : g_metStealInv);
        out = out * (1.0f - t) + v->steal_tail * t;
    }
    v->last = out;
    return out;
}
// The bus (mono, both sides), sophie_render(): the voices' sum x 0.24, clipped. False: silent, nothing written.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
__attribute__((noinline)) IRAM_ATTR   // GrvEP: in IRAM, as applyMasterFx() (from the flash it shares the display's cache)
#endif
bool metalRender(q15 *L, q15 *R, int n) {
    if (!g_metSin || !g_metPads) return false;   // (metalAlloc() not run)
    for (;;) {   // the hits posted since the last block
        MetHit &h = g_metHits[g_metHitR % kMetHitN];
        if (h.seq.load(std::memory_order_acquire) != g_metHitR + 1) break;
        if (h.vel < 0.0f) {   // GrvEP: a choke (audioMetalChoke(): decayMul = the fade in seconds)
            for (MetVoice &v : g_met) if (v.active && v.pad_index == h.pad) {
                const float sr = v.half ? (float)kSampleRate * 0.5f : (float)kSampleRate;
                const float m = expf(logf(0.00012f) / (metClamp(h.decayMul, 0.003f, 1.0f) * sr));
                if (m < v.amp_mul) v.amp_mul = m;
                v.sus = 0.0f; v.held = 0;   // (a held pad's floor goes with its choke)
            }
        } else metTrigger(h.pad, h.note, h.vel, h.tune, h.decayMul);
        g_metHitR++;
    }
    {   // GrvEP: the governor's cap: the voices past it, the least worth keeping first (metKeep()), fade out over ~15 ms
        const int cap = g_metCap.load(std::memory_order_relaxed);
        int w;
        while (metLive(&w) > (cap < 1 ? 1 : cap) && w >= 0) {
            MetVoice &v = g_met[w];
            const float sr = v.half ? (float)kSampleRate * 0.5f : (float)kSampleRate;
            const float m = expf(logf(0.00012f) / (0.015f * sr));
            if (m < v.amp_mul) v.amp_mul = m;
            v.sus = 0.0f; v.capFade = 1;
        }
    }
    int sounding = 0;
    for (const MetVoice &v : g_met) sounding += v.active;
    g_metSounding.store((uint8_t)sounding, std::memory_order_relaxed);
    if (!sounding) return false;
    const float lvl = 0.24f * 30000.0f * kMetalLevel * g_masterVolume;
    for (int i = 0; i < n; i++) {
        float mono = 0.0f;
        for (int j = 0; j < kMetVoices; j++) {
            MetVoice *v = &g_met[j];
            int16_t *dly = g_metDelay ? g_metDelay + j * kMetDelayLen : nullptr;
            if (!v->half) { mono += metRenderVoice(v, dly); continue; }
            if (!(i & 1)) { v->hPrev = v->hCur; v->hCur = v->active ? metRenderVoice(v, dly) : 0.0f; mono += 0.5f * (v->hPrev + v->hCur); }
            else mono += v->hCur;                                   // (GrvEP: half the rate, interpolated)
        }
        float s = mono * lvl;
        s = s > 32767.0f ? 32767.0f : (s < -32768.0f ? -32768.0f : s);
        L[i] = R[i] = (q15)s;
    }
    return true;
}
}  // namespace

// The rate's coefficients (audioInit(), and at a change of rate: GrvEP's ECO, every voice stopped)
void metalRate() {
    for (MetVoice &v : g_met) v.active = 0;
    g_metControlSlew = 1.0f - expf(-(float)kMetCtl / (0.005f * (float)kSampleRate));   // GrvEP: per control step
    g_metFeedbackSlew = 1.0f - expf(logf(0.875f) * 24000.0f / (float)kSampleRate);
    g_metStealSamples = (int)(0.0015f * (float)kSampleRate);
    if (g_metStealSamples < 1) g_metStealSamples = 1;
    g_metStealInv = 1.0f / (float)g_metStealSamples;
    const float srh = (float)kSampleRate * 0.5f;
    g_metControlSlewH = 1.0f - expf(-(float)kMetCtl / (0.005f * srh));
    g_metFeedbackSlewH = 1.0f - expf(logf(0.875f) * 24000.0f / srh);
    g_metStealSamplesH = g_metStealSamples / 2 > 0 ? g_metStealSamples / 2 : 1;
    g_metStealInvH = 1.0f / (float)g_metStealSamplesH;
}
static void *metPsram(size_t bytes) {   // PSRAM, else internal RAM; zeroed
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    void *p = heap_caps_calloc(1, bytes, MALLOC_CAP_SPIRAM);
    return p ? p : calloc(1, bytes);
#else
    return calloc(1, bytes);
#endif
}
void metalAlloc() {   // audioInit(), before the arena: the voices' Ring delays (~18 KB), the sine table, the pads' patches
    g_metSin = (float *)metPsram((kMetSinN + 1) * sizeof(float));
    g_metPads = (MetalPatch *)metPsram(METAL_ENGINE_PADS * sizeof(MetalPatch));
    for (int i = 0; i <= kMetSinN; i++) g_metSin[i] = sinf(kMetTau * (float)i / (float)kMetSinN);
    metalRate();
    const size_t bytes = (size_t)kMetVoices * kMetDelayLen * sizeof(int16_t);
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    g_metDelay = (int16_t *)heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM);
#else
    g_metDelay = (int16_t *)malloc(bytes);
#endif
    if (g_metDelay) memset(g_metDelay, 0, bytes);
    else Serial.println("metal: no memory for its Ring delays (Ring off)");
}
void audioMetalSetPad(uint8_t pad, const MetalPatch &p) { if (pad < METAL_ENGINE_PADS && g_metPads) g_metPads[pad] = p; }
// GrvEP: a pad that holds (MPC's open charley, the owner: "allonge la HAT tant que la touche est tenue"): its voices' level stops at
// `sus` (0 = off), then fades to silence over `sec`; the pad's choke (audioMetalChoke()) ends it. Read at each hit. `keep`: its voices
// are held until the choke (any charley's press: a ride held too), given up last when the voices are full (metKeep()).
void audioMetalSetPadHold(uint8_t pad, float sus, float sec, bool keep) {
    if (pad >= METAL_ENGINE_PADS) return;
    g_metPadKeep[pad] = keep;
    g_metPadSusSec[pad] = sec;
    g_metPadSus[pad] = sus;
}
void audioMetalHit(uint8_t pad, float velocity, float tuneOfs, float decayMul) {
    if (pad >= METAL_ENGINE_PADS) return;
    const uint32_t t = g_metHitW.fetch_add(1, std::memory_order_relaxed);
    MetHit &h = g_metHits[t % kMetHitN];
    h.pad = pad; h.note = (uint8_t)(36 + (pad >= METAL_PADS ? (pad - METAL_PADS) & 7 : pad)); h.vel = velocity; h.tune = tuneOfs; h.decayMul = decayMul;   // (GrvEP: DRUMS2's 16..23, POLY's 24..31 at pads 0..7's notes)
    h.seq.store(t + 1, std::memory_order_release);
}
void audioMetalChoke(uint8_t pad, float fadeMs) {
    if (pad >= METAL_ENGINE_PADS) return;
    const uint32_t t = g_metHitW.fetch_add(1, std::memory_order_relaxed);
    MetHit &h = g_metHits[t % kMetHitN];
    h.pad = pad; h.note = 0; h.vel = -1.0f; h.tune = 0.0f; h.decayMul = fadeMs * 0.001f;
    h.seq.store(t + 1, std::memory_order_release);
}
void metalSetHalfRate(bool half) { g_metHalf.store(half, std::memory_order_relaxed); }
void metalSetCap(int n) { g_metCap.store((uint8_t)(n < 1 ? 1 : n > kMetVoices ? kMetVoices : n), std::memory_order_relaxed); }
int metalCap() { const int c = g_metCap.load(std::memory_order_relaxed), m = g_metMaxVoices.load(std::memory_order_relaxed); return c < m ? c : m; }
int metalMaxVoices() { return g_metMaxVoices.load(std::memory_order_relaxed); }
void metalSetVoices(int n) { g_metMaxVoices.store((uint8_t)(n < 1 ? 1 : n > kMetVoices ? kMetVoices : n), std::memory_order_relaxed); }
int audioMetalSounding() { return g_metSounding.load(std::memory_order_relaxed); }
float audioMetalPadAmp(uint8_t pad) {   // GrvEP (tests): the loudest envelope of the voices sounding engine pad `pad` (0: none)
    float a = 0.0f;
    for (int i = 0; i < kMetVoices; ++i) if (g_met[i].active && g_met[i].pad_index == pad) a = fmaxf(a, g_met[i].amp_env * g_met[i].velocity);
    return a;
}

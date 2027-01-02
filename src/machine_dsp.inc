// MODE_MACHINE's sound (2026-12-01, the owner: "je veux ajouter de OVERTONE [...] un mode MACHINE"): drums synthesized from scratch, after the
// idea of Overtone's MACHINEDRUM machine (three families: TRX analog-modelled, EFM two-operator FM, P-I physical models) and none of its code
// (Overtone is AGPL, the Machinedrum's engines Elektron's). GrvEP's own designs, cheap enough for 6 voices next to the rest: per sample a few
// oscillators, one SVF or a bank of up to 6 two-pole resonators. Included by audio_engine.cpp ("MACHINE" section, after metal_sophie.inc:
// it uses its sine table metSinT()); the UI is src/modes/machine.inc. On the DRUMS bus.
//
//   analog   0 KICK (a sine diving + a click)  1 SNARE (two tones + filtered noise)  2 CL.HAT / 3 OP.HAT (six squares, metallic, + noise,
//            through a high-pass)  4 CLAP (noise bursts through a band-pass)  5 TOM (a sine diving)  6 COWBELL (two squares, band-pass)
//            7 RIM (a short sine + a click)
//   FM       8 FM KICK  9 FM SNARE  10 FM METAL  11 FM PERC (a carrier and its modulator, each its envelope; the index falls)
//   physical 12 PEAU (a membrane's modes)  13 BARRE (a bar's)  14 CLOCHE (a bell's)  15 TUBE (odd modes), struck: a click + a noise burst
//            whose brightness is TON
// The pad's parameters (MachinePatch): tune, decay, level, model, then tone (brightness), noise (the noise's share / the strike's), punch
// (the pitch envelope's depth / the click), drive (a soft saturation).

namespace {
constexpr int kMacVoices = 6;
constexpr int kMacModes = 6;
struct MacVoice {
    bool active = false;
    uint8_t pad = 0;                         // (its pad: a choke finds it)
    MachinePatch p{};
    uint32_t age = 0, rng = 1;
    float vel = 1, amp = 0, ampMul = 0, pe = 0, peMul = 0, ie = 0, ieMul = 0, base = 100;
    float ph[6] = {}, inc[6] = {};
    float svL = 0, svB = 0, f = 0.1f, q = 1.0f, hp = 0;                 // the SVF (noise / squares)
    float r1[kMacModes] = {}, r2[kMacModes] = {}, a1[kMacModes] = {}, a2[kMacModes] = {}, g[kMacModes] = {};   // the resonators
    int nModes = 0, clapN = 0, clapT = 0;
    float exc = 0, excMul = 0, click = 0, last = 0;
};
MacVoice g_mac[kMacVoices];
MachinePatch g_macPads[MACHINE_PADS];
uint32_t g_macAge = 0, g_macRng = 0x4d414348u;
std::atomic<uint8_t> g_macSounding{0};
struct MacHit { std::atomic<uint32_t> seq{0}; uint8_t pad; float vel, tune, decayMul; };
constexpr uint32_t kMacHitN = 32;
MacHit g_macHits[kMacHitN];
std::atomic<uint32_t> g_macHitW{0};
uint32_t g_macHitR = 0;

inline float macNoise(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (float)(int32_t)s * (1.0f / 2147483648.0f); }
inline float macSqr(float ph) { return ph < 0.5f ? 1.0f : -1.0f; }
inline float macSin(float ph) { return metSinT(ph * kMetTau); }       // a phase in cycles
inline float macDecayMul(float sec) { return expf(-6.9f / (fmaxf(sec, 0.005f) * (float)kSampleRate)); }   // -60 dB after sec

void macTrigger(uint8_t pad, float vel, float tuneOfs, float decayMul) {
    MacVoice *v = &g_mac[0];
    for (MacVoice &c : g_mac) { if (!c.active) { v = &c; break; } if (c.age < v->age) v = &c; }
    *v = MacVoice{};
    v->active = true; v->age = ++g_macAge; v->pad = pad;
    v->rng = (g_macRng = g_macRng * 1664525u + 1013904223u) | 1;
    v->p = g_macPads[pad];
    v->vel = vel;
    const MachinePatch &p = v->p;
    const float dec = fminf(fmaxf(p.decay * decayMul, 0.01f), 6.0f);
    const float hz0 = 440.0f * exp2f((p.tune + tuneOfs) / 12.0f);   // tune 0 = A4: each model scales it to its own register below
    const float sr = (float)kSampleRate;
    v->amp = 1.0f; v->ampMul = macDecayMul(dec);
    v->click = p.punch;
    auto svf = [&](float fc, float q) { v->f = fminf(2.0f * sinf(3.14159265f * fminf(fc, sr * 0.3f) / sr), 1.2f); v->q = q; };
    switch (p.model) {
    case 0: case 5: {                                              // KICK / TOM: a sine diving from punch octaves above
        v->base = hz0 * (p.model == 0 ? 0.125f : 0.4f);
        v->pe = 1.0f; v->peMul = macDecayMul(0.02f + 0.08f * (1.0f - p.punch));
        svf(200.0f + 6000.0f * p.tone, 0.7f);
        break;
    }
    case 1: {                                                      // SNARE
        v->base = hz0 * 0.42f;
        v->pe = 1.0f; v->peMul = macDecayMul(0.03f);
        svf(1500.0f + 8000.0f * p.tone, 0.8f);
        break;
    }
    case 2: case 3: {                                              // HATS: six squares at the 808's ratios, then a high-pass
        static const float kR[6] = {1.0f, 1.4471f, 1.6170f, 1.9265f, 2.5028f, 2.6637f};
        for (int k = 0; k < 6; k++) v->inc[k] = hz0 * 0.92f * kR[k] / sr;
        svf(5000.0f + 7000.0f * p.tone, 0.6f);
        break;
    }
    case 4: {                                                      // CLAP: three bursts 10 ms apart, then the tail
        v->clapN = 3; v->clapT = 0;
        svf(800.0f + 2400.0f * p.tone, 0.35f);
        break;
    }
    case 6: {                                                      // COWBELL: two squares (540 / 800 Hz at tune 0) through a band-pass
        v->inc[0] = hz0 * 1.227f / sr; v->inc[1] = hz0 * 1.818f / sr;
        svf(hz0 * 1.6f + 600.0f * p.tone, 0.45f);
        break;
    }
    case 7: {                                                      // RIM
        v->base = hz0 * 3.8f;
        svf(2000.0f + 6000.0f * p.tone, 0.5f);
        break;
    }
    case 8: case 9: case 10: case 11: {                           // FM: the carrier (base), the modulator (ratio), the index falling
        static const float kRatio[4] = {1.0f, 2.31f, 3.63f, 1.41f}, kOct[4] = {0.125f, 0.45f, 0.9f, 0.6f};
        v->base = hz0 * kOct[p.model - 8];
        v->inc[1] = kRatio[p.model - 8];                           // (a ratio here, not an increment)
        v->ie = 1.0f + 7.0f * p.tone; v->ieMul = macDecayMul(0.03f + 0.4f * dec * (0.2f + p.noise));
        v->pe = 1.0f; v->peMul = macDecayMul(0.02f + 0.05f * (1.0f - p.punch));
        svf(6000.0f + 6000.0f * p.tone, 0.7f);
        break;
    }
    default: {                                                     // the physical models: resonators struck
        static const float kModes[4][kMacModes] = {
            {1.0f, 1.594f, 2.136f, 2.296f, 2.653f, 2.918f},        // a membrane
            {1.0f, 2.756f, 5.404f, 8.933f, 0.0f, 0.0f},            // a bar
            {0.5f, 1.0f, 1.183f, 1.506f, 2.0f, 2.514f},            // a bell
            {1.0f, 3.01f, 5.03f, 7.07f, 9.1f, 0.0f},               // a tube (odd modes)
        };
        static const float kOct[4] = {0.25f, 1.0f, 0.75f, 0.5f};
        const int m = p.model - 12;
        v->nModes = 0;
        for (int k = 0; k < kMacModes; k++) {
            const float hz = hz0 * kOct[m] * kModes[m][k];
            if (kModes[m][k] <= 0.0f || hz > sr * 0.42f) continue;
            const float t60 = dec / (1.0f + k * (0.6f + 1.4f * (1.0f - p.tone)));   // the upper modes die sooner (less with TON)
            const float r = expf(-6.9f / (t60 * sr));
            const int i = v->nModes++;
            v->a1[i] = 2.0f * r * cosf(kMetTau * hz / sr); v->a2[i] = r * r;
            v->g[i] = (1.0f - r) * 2.0f / (1.0f + k * 0.5f);
        }
        v->exc = 1.0f; v->excMul = macDecayMul(0.004f + 0.02f * p.noise);
        svf(1500.0f + 12000.0f * p.tone, 0.7f);                    // (the strike's brightness)
        v->amp = 1.0f; v->ampMul = macDecayMul(dec * 1.3f);       // (the resonators carry the decay)
        break;
    }
    }
}

inline float macSvf(MacVoice &v, float x, int out) {   // 0 LP 1 BP 2 HP
    v.svL += v.f * v.svB;
    const float h = x - v.svL - v.q * v.svB;
    v.svB += v.f * h;
    return out == 0 ? v.svL : out == 1 ? v.svB : h;
}

inline float macRender(MacVoice &v) {
    const MachinePatch &p = v.p;
    const float sr = (float)kSampleRate;
    v.amp *= v.ampMul;
    if (v.amp < 0.0005f) { v.active = false; return 0.0f; }
    float out = 0.0f;
    switch (p.model) {
    case 0: case 5: {
        v.pe *= v.peMul;
        const float hz = v.base * sirExp2(v.pe * (1.0f + 4.0f * p.punch));   // (SIREN's 2^x: no libm a sample)
        v.ph[0] += hz / sr; if (v.ph[0] >= 1.0f) v.ph[0] -= 1.0f;
        float body = macSin(v.ph[0]);
        const float clk = v.click * v.pe * v.pe * macNoise(v.rng) * 0.6f;
        out = body + macSvf(v, clk + p.noise * 0.3f * macNoise(v.rng) * v.pe, 0);
        break;
    }
    case 1: {
        v.pe *= v.peMul;
        const float hz = v.base * (1.0f + p.punch * v.pe);
        v.ph[0] += hz / sr; if (v.ph[0] >= 1.0f) v.ph[0] -= 1.0f;
        v.ph[1] += hz * 1.47f / sr; if (v.ph[1] >= 1.0f) v.ph[1] -= 1.0f;
        const float tone = (macSin(v.ph[0]) + 0.6f * macSin(v.ph[1])) * (1.0f - p.noise) * fminf(1.0f, v.amp * 3.0f);
        out = tone * 0.7f + macSvf(v, macNoise(v.rng), 2) * (0.3f + p.noise);
        break;
    }
    case 2: case 3: {
        float m = 0.0f;
        for (int k = 0; k < 6; k++) { v.ph[k] += v.inc[k]; if (v.ph[k] >= 1.0f) v.ph[k] -= 1.0f; m += macSqr(v.ph[k]); }
        out = macSvf(v, m * (1.0f - p.noise) * 0.25f + macNoise(v.rng) * p.noise, 2) * 1.6f;
        break;
    }
    case 4: {
        float e = 1.0f;
        if (v.clapN > 0) {                                         // the bursts: 10 ms each, a quick fall
            const int per = (int)(0.010f * sr);
            e = 1.0f - (float)(v.clapT % per) / (float)per;
            if (++v.clapT >= per * v.clapN) v.clapN = 0;
            v.amp = 1.0f;
        }
        out = macSvf(v, macNoise(v.rng), 1) * 3.0f * e * (0.6f + 0.4f * p.noise);
        break;
    }
    case 6: {
        for (int k = 0; k < 2; k++) { v.ph[k] += v.inc[k]; if (v.ph[k] >= 1.0f) v.ph[k] -= 1.0f; }
        out = macSvf(v, (macSqr(v.ph[0]) + macSqr(v.ph[1])) * 0.5f, 1) * 2.2f;
        break;
    }
    case 7: {
        v.ph[0] += v.base / sr; if (v.ph[0] >= 1.0f) v.ph[0] -= 1.0f;
        v.click *= 0.97f;
        out = macSvf(v, macSin(v.ph[0]) + v.click * macNoise(v.rng) * 2.0f, 1) * 2.0f;
        break;
    }
    case 8: case 9: case 10: case 11: {
        v.pe *= v.peMul; v.ie *= v.ieMul;
        const float hz = v.base * sirExp2(v.pe * 3.0f * p.punch);
        v.ph[0] += hz / sr; if (v.ph[0] >= 1.0f) v.ph[0] -= 1.0f;
        v.ph[1] += hz * v.inc[1] / sr; if (v.ph[1] >= 1.0f) v.ph[1] -= 1.0f;
        const float mod = macSin(v.ph[1]) * v.ie;
        out = metSinT(v.ph[0] * kMetTau + mod);
        if (p.model == 9) out = out * (1.0f - 0.5f * p.noise) + macSvf(v, macNoise(v.rng), 2) * p.noise;
        break;
    }
    default: {
        v.exc *= v.excMul;
        const float x = v.exc > 0.0005f ? macSvf(v, macNoise(v.rng) * v.exc * (0.3f + p.noise) + v.click * (v.exc > 0.9f ? 1.0f : 0.0f), 0) : 0.0f;
        for (int k = 0; k < v.nModes; k++) {
            const float y = x * v.g[k] + v.a1[k] * v.r1[k] - v.a2[k] * v.r2[k];
            v.r2[k] = v.r1[k]; v.r1[k] = y;
            out += y;
        }
        out *= 6.0f;
        break;
    }
    }
    // each model's make-up (measured in the simulator, 2026-12-01: the kick near DRUMS's, the physical models raised: a resonator's output
    // is small next to an oscillator's)
    static const float kMacGain[MACHINE_MODELS] = {2.1f, 1.7f, 1.3f, 0.75f, 0.9f, 1.5f, 0.5f, 1.2f,
                                                   2.1f, 1.2f, 0.9f, 1.3f, 1.2f, 10.0f, 4.5f, 2.3f};
    // (16 kHz, ECO, 2026-12-31: the noise crowded under 8 kHz made the snare, clap and rim 6 dB louder; the struck ones lose their upper modes)
    static const float kMacEco[MACHINE_MODELS] = {1.0f, 0.55f, 1.0f, 1.0f, 0.52f, 1.0f, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.9f, 3.0f, 2.8f, 2.4f};
    if (kSampleRate < 30000) out *= kMacEco[p.model & 15];
    out *= v.amp * v.vel * p.level * 0.01f * kMacGain[p.model & 15];
    if (p.drive > 0.01f) { const float d = 1.0f + 8.0f * p.drive; const float y = out * d; out = y / (1.0f + fabsf(y)) * (1.0f + d * 0.25f) / d * 1.6f; }
    v.last = out;
    return out;
}

bool machineRender(q15 *L, q15 *R, int n) {
    for (;;) {
        MacHit &h = g_macHits[g_macHitR % kMacHitN];
        if (h.seq.load(std::memory_order_acquire) != g_macHitR + 1) break;
        if (h.pad < MACHINE_PADS && h.vel < 0.0f) {   // a choke (audioMachineChoke(): decayMul = the fade in seconds)
            const float m = macDecayMul(h.decayMul);
            for (MacVoice &v : g_mac) if (v.active && v.pad == h.pad && m < v.ampMul) v.ampMul = m;
        } else if (h.pad < MACHINE_PADS) macTrigger(h.pad, h.vel, h.tune, h.decayMul);
        g_macHitR++;
    }
    int sounding = 0;
    for (const MacVoice &v : g_mac) sounding += v.active;
    g_macSounding.store((uint8_t)sounding, std::memory_order_relaxed);
    if (!sounding) return false;
    const float lvl = 0.30f * 32767.0f * kMachineLevel * g_masterVolume;
    for (int i = 0; i < n; i++) {
        float s = 0.0f;
        for (MacVoice &v : g_mac) if (v.active) s += macRender(v);
        s *= lvl;
        s = s > 32767.0f ? 32767.0f : (s < -32768.0f ? -32768.0f : s);
        L[i] = R[i] = (q15)s;
    }
    return true;
}
}  // namespace

void audioMachineSetPad(uint8_t pad, const MachinePatch &p) { if (pad < MACHINE_PADS) g_macPads[pad] = p; }
void audioMachineHit(uint8_t pad, float velocity, float tuneOfs, float decayMul) {
    if (pad >= MACHINE_PADS) return;
    const uint32_t t = g_macHitW.fetch_add(1, std::memory_order_relaxed);
    MacHit &h = g_macHits[t % kMacHitN];
    h.pad = pad; h.vel = velocity; h.tune = tuneOfs; h.decayMul = decayMul;
    h.seq.store(t + 1, std::memory_order_release);
}
void audioMachineChoke(uint8_t pad, float fadeMs) {
    if (pad >= MACHINE_PADS) return;
    const uint32_t t = g_macHitW.fetch_add(1, std::memory_order_relaxed);
    MacHit &h = g_macHits[t % kMacHitN];
    h.pad = pad; h.vel = -1.0f; h.tune = 0.0f; h.decayMul = fadeMs * 0.001f;
    h.seq.store(t + 1, std::memory_order_release);
}
int audioMachineSounding() { return g_macSounding.load(std::memory_order_relaxed); }

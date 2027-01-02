// ==================== ONDE (MODE_ONDE, 2026-12-31) ====================
// The owner: "j'aimais beaucoup le repliage de wave shape proposé par le mode 303S, j'aimerais un mode me permettant de manipuler les formes de
// ce que je joue sur les touches tout en les visualisant [...] des sons expérimentaux, mais intéressants [...] copier le moog grandmother".
// GrvEP's own code after that instrument's published signal path (two oscillators, osc 2 synced and linear FM, noise, a mixer, a 24 dB
// ladder and a 6 dB high-pass, one ADSR, one modulation oscillator with a sample and hold, a spring reverb), with a wave folder between
// the mixer and the filter (the idea of the Buchla 259 / Serge folders: gain and offset into a folding curve; the curve here = one of
// SERUM's 8 wavetables, so 8 different foldings). Oscillators and folder run at twice the rate, averaged down.
// Mono with glide or 4 voices; on MIX_SYNTH (MASTER's track ONDE). The control runs every 16 samples. The spring: two short feedback lines
// behind a chain of all-passes (a spring's chirp), PSRAM, taken at the first patch.
#include "onde_params.h"
namespace {
constexpr int kOdVoices = 4, kOdSub = 16;
constexpr float kOndeLevel = 1.15f;
struct OdVoice {
    bool active = false, gate = false, kill = false;
    uint8_t note = 0, stage = 0; uint32_t age = 0;
    float vel = 0, pitch = 60, tgt = 60, env = 0, amp = 0;
    float p1 = 0, p2 = 0;                         // the phases, 0..1
    float fold = 0, s[4] = {}, hp = 0;            // the fold's ramp, the ladder, the high-pass
};
OdVoice g_od[kOdVoices];
float g_odPatch[OD_NP];
uint32_t g_odAge = 0, g_odRng = 0x1234567u;
struct OdEv { std::atomic<uint32_t> seq{0}; uint8_t type, note, vel; };
OdEv g_odEv[32];
std::atomic<uint32_t> g_odEvW{0};
uint32_t g_odEvR = 0;
std::atomic<uint8_t> g_odSounding{0};
std::atomic<int> g_odCap{kOdVoices};
std::atomic<float> g_odBend{0.0f}, g_odWheel{0.0f};
float g_odModPh = 0, g_odSh = 0;
int g_odLast = -1;
float g_odCurve[SE_WT_N + 1]; int g_odCurveN = -1;   // the folding curve, copied to internal RAM (1 KB): read twice a sample at random places
int8_t *g_odScope = nullptr;                      // [2][128]: the newest voice's cycle, folded / out of the filter (PSRAM; the screen reads it)
std::atomic<uint32_t> g_odLive[4];                // what the screen draws the wave with: fold, bias, warp, width as they are now (floats)
int16_t *g_odSpr = nullptr;                       // the spring's two lines, 2 x 2048
int g_odSprW = 0; float g_odSprLp[2] = {}, g_odSprAp[6] = {}; uint32_t g_odTail = 0;

void odStart(uint8_t note, float vel) {
    const float *P = g_odPatch;
    OdVoice *v = nullptr; bool legato = false;
    if (P[OD_MONO] < 0.5f) {
        v = &g_od[0]; legato = v->active && v->gate;
        for (int i = 1; i < kOdVoices; i++) if (g_od[i].active) g_od[i].kill = true;
    } else {
        int live = 0; for (OdVoice &c : g_od) live += c.active && !c.kill;
        if (live < g_odCap.load(std::memory_order_relaxed)) for (OdVoice &c : g_od) if (!c.active) { v = &c; break; }
        if (!v) for (OdVoice &c : g_od) if (!c.gate && (!v || c.age < v->age)) v = &c;
        if (!v) { v = &g_od[0]; for (OdVoice &c : g_od) if (c.age < v->age) v = &c; }
    }
    if (!v->active) { v->p1 = v->p2 = 0; v->env = v->amp = v->hp = 0; for (float &x : v->s) x = 0; v->fold = P[OD_FOLD]; v->pitch = P[OD_GLIDE] > 0.01f && g_odLast >= 0 ? (float)g_odLast : (float)note; }
    else if (P[OD_GLIDE] <= 0.01f) v->pitch = (float)note;
    v->note = note; v->vel = vel; v->tgt = (float)note; v->gate = v->active = true; v->kill = false; v->age = ++g_odAge;
    if (!legato) v->stage = 1;
    g_odLast = note;
}
SC_INLINE float odBlep(float t, float dt, float idt) {        // the polynomial step's residue, t the phase, dt a sample's
    if (t < dt) { t *= idt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) * idt; return t * t + t + t + 1.0f; }
    return 0.0f;
}
// The phase p (0..1, a float: no conversion a sample) to the wave. kind: 0 the triangle alone, 1 triangle > saw, 2 the saw alone, 3 saw > square
SC_INLINE float odOsc(float p, int kind, float s, float pw, float dt, float idt) {
    if (kind < 2) {
        const float tri = p < 0.25f ? 4.0f * p : p < 0.75f ? 2.0f - 4.0f * p : 4.0f * p - 4.0f;
        if (!kind) return tri;
        const float saw = p < 0.5f ? p + p - odBlep(p + 0.5f, dt, idt) : p + p - 2.0f - odBlep(p - 0.5f, dt, idt);
        return tri + (saw - tri) * s;
    }
    const float saw = p < 0.5f ? p + p - odBlep(p + 0.5f, dt, idt) : p + p - 2.0f - odBlep(p - 0.5f, dt, idt);
    if (kind == 2) return saw;
    const float q = p < pw ? p - pw + 1.0f : p - pw;
    const float sq = (p < pw ? 1.0f : -1.0f) + odBlep(p, dt, idt) - odBlep(q, dt, idt);
    return saw + (sq - saw) * s;
}
SC_INLINE int odKind(float s2) { return s2 < 0.02f ? 0 : s2 < 0.98f ? 1 : s2 < 1.02f ? 2 : 3; }
// One voice over n samples into O (mono). ctl: attack, decay, release, glide, the modulation oscillator's value
SC_HOT __attribute__((noinline)) void odVoiceRender(OdVoice &v, float *O, int n, const float *ctl, bool scope) {
    const float *P = g_odPatch;
    const float isr = 1.0f / (float)kSampleRate, mod = ctl[4];
    const float *curve = g_odCurve;
    const float mix = P[OD_MIX], noise = P[OD_NOISE] * P[OD_NOISE], ring = P[OD_RING], fmA = P[OD_FM] * P[OD_FM] * 6.0f;
    const bool sync = P[OD_SYNC] >= 0.5f;
    const float bend = g_odBend.load(std::memory_order_relaxed), wheel = g_odWheel.load(std::memory_order_relaxed);
    const float vg = (0.4f + 0.6f * v.vel) * P[OD_LEVEL];
    for (int s0 = 0; s0 < n; s0 += kOdSub) {
        if (v.stage == 1) { v.env += ctl[0]; if (v.env >= 1.0f) { v.env = 1.0f; v.stage = 2; } }
        else if (v.stage == 2) v.env = P[OD_S] + (v.env - P[OD_S]) * ctl[1];
        else v.env *= ctl[2];
        if (v.kill) { v.stage = 3; v.env *= 0.86f; }           // (gone in ~15 ms; its sustain no longer feeds it)
        if ((v.stage == 3 || v.kill) && v.env < 0.0003f && v.amp < 0.0003f) { v.active = v.kill = false; return; }
        v.pitch += (v.tgt - v.pitch) * ctl[3];
        const float e = v.env;
        const float pit = v.pitch + bend + 12.0f * (float)(odEnumOf(P[OD_OCT], OD_OCTS) - 2) + seCurve(P[OD_M2PIT]) * 12.0f * mod;
        const float f0 = 440.0f * seExp2((pit - 69.0f) * (1.0f / 12.0f));
        const float r2 = seExp2(((float)(odEnumOf(P[OD_INT], OD_INTS) - 24) + (P[OD_DET] - 0.5f) * 1.0f) * (1.0f / 12.0f));
        // twice the rate only where new harmonics are made (the folder, the sync, the ring, the FM); osc 2 only where it is heard
        const bool two = mix > 0.004f || ring > 0.004f;
        const bool ov = P[OD_FOLD] > 0.004f || v.fold > 0.004f || wheel > 0.004f || fabsf(P[OD_E2FOLD] - 0.5f) > 0.01f || P[OD_M2FOLD] > 0.004f || (two && (sync || ring > 0.004f || fmA > 0.0001f));
        const float os = ov ? 0.5f : 1.0f;
        const float d1 = seClamp(f0 * isr * os, 0.0f, 0.2f), d2 = seClamp(d1 * r2, 0.0f, 0.2f), i1 = 1.0f / (d1 + 1e-9f), i2 = 1.0f / (d2 + 1e-9f);
        const float warp = seClamp(seBip(P[OD_WARP]) + P[OD_M2WARP] * mod, -1.0f, 1.0f), wd = 0.5f + 0.47f * warp, w0 = 0.5f / wd, w1 = 0.5f / (1.0f - wd);
        const float pw = seClamp(0.5f - 0.46f * P[OD_PW] + 0.4f * P[OD_M2PW] * mod, 0.04f, 0.96f);
        const float ft = seClamp(P[OD_FOLD] + seBip(P[OD_E2FOLD]) * e + 0.5f * P[OD_M2FOLD] * mod + 0.6f * wheel, 0.0f, 1.0f);
        const float df = (ft - v.fold) * (1.0f / kOdSub), bias = seBip(P[OD_BIAS]) * 0.5f;
        const int k1 = odKind(P[OD_SHAPE] * 2.0f), k2 = odKind(P[OD_SHAPE2] * 2.0f);
        const float s1 = k1 == 3 ? P[OD_SHAPE] * 2.0f - 1.0f : P[OD_SHAPE] * 2.0f, s2 = k2 == 3 ? P[OD_SHAPE2] * 2.0f - 1.0f : P[OD_SHAPE2] * 2.0f;
        const bool bent = fabsf(warp) > 0.004f, folds = ov && (ft > 0.0f || v.fold > 0.0f || bias != 0.0f);
        const float fmd = fmA * d1;
        // the ladder (zero-delay, its four poles solved at once, the input of its feedback soft-clipped)
        const float cn = P[OD_CUT] + seBip(P[OD_E2CUT]) * e * 0.8f + P[OD_M2CUT] * mod * 0.35f + P[OD_KEYTRK] * ((float)v.note - 60.0f) * (1.0f / 110.0f);
        const float fc = seClamp(24.0f * seExp2(seClamp(cn, 0.0f, 1.0f) * 9.6f), 20.0f, (float)kSampleRate * 0.42f);
        const float t = seTan(3.14159265f * fc * isr), G = t / (1.0f + t), G2 = G * G, k = 3.95f * P[OD_RESO], igk = 1.0f / (1.0f + k * G2 * G2), it = 1.0f - G;
        const float comp = 1.0f + k * 0.3f;
        const float hk = seClamp(6.2831853f * 16.0f * seExp2(P[OD_HPF] * 7.3f) * isr, 0.0f, 0.6f);
        const float da = (e * vg - v.amp) * (1.0f / kOdSub);
        if (scope && s0 == 0) {
            union { float f; uint32_t u; } u;
            u.f = ft; g_odLive[0].store(u.u, std::memory_order_relaxed); u.f = bias; g_odLive[1].store(u.u, std::memory_order_relaxed);
            u.f = warp; g_odLive[2].store(u.u, std::memory_order_relaxed); u.f = pw; g_odLive[3].store(u.u, std::memory_order_relaxed);
        }
        float p1 = v.p1, p2 = v.p2;
        float fold = v.fold, amp = v.amp, a0 = v.s[0], a1 = v.s[1], a2 = v.s[2], a3 = v.s[3], hp = v.hp;
        for (int i = 0; i < kOdSub; i++) {
            fold += df; amp += da;
            const float g = odFoldGain(fold), m = fold > 0.1f ? 1.0f : fold * 10.0f;   // (0: the wave untouched)
            float x = 0.0f;
            for (int q = ov ? 2 : 1; q; q--) {
                p1 += d1;
                const bool wrap = p1 >= 1.0f;
                if (wrap) p1 -= 1.0f;
                float y = odOsc(bent ? (p1 < wd ? p1 * w0 : 0.5f + (p1 - wd) * w1) : p1, k1, s1, pw, d1, i1);
                if (two) {
                    p2 += d2 + y * fmd;
                    if (sync && wrap) p2 = p1 * r2;
                    if (p2 >= 1.0f || p2 < 0.0f) { p2 -= (float)(int)p2; if (p2 < 0.0f) p2 += 1.0f; }
                    const float b = odOsc(p2, k2, s2, 0.5f, d2, i2), a = y;
                    y = a + (b - a) * mix;
                    y += (a * b - y) * ring;
                }
                x += folds ? y + (seWave(sePh(y * g + bias), curve, curve, 0.0f) - y) * m : y;   // the folder: the curve read at the wave
            }
            if (ov) x *= 0.5f;
            if (noise > 0.0f) { g_odRng = g_odRng * 1664525u + 1013904223u; x += (float)(int32_t)g_odRng * (1.0f / 2147483648.0f) * noise; }
            if (scope) g_odScope[(int)(p1 * 127.99f)] = (int8_t)(seClamp(x, -1.0f, 1.0f) * 100.0f);
            const float S = (G2 * G * a0 + G2 * a1 + G * a2 + a3) * it;
            float u = seSoftClip((x * comp - k * ((G2 * G2 * x * comp + S) * igk)) * 0.9f) * 1.1f, d;
            d = (u - a0) * G; u = a0 + d; a0 = u + d;
            d = (u - a1) * G; u = a1 + d; a1 = u + d;
            d = (u - a2) * G; u = a2 + d; a2 = u + d;
            d = (u - a3) * G; u = a3 + d; a3 = u + d;
            hp += (u - hp) * hk; u -= hp;
            if (scope) g_odScope[128 + (int)(p1 * 127.99f)] = (int8_t)(seClamp(u, -1.2f, 1.2f) * 100.0f);
            O[s0 + i] += u * amp;
        }
        v.p1 = p1; v.p2 = p2; v.fold = ft; v.amp = amp; v.s[0] = a0; v.s[1] = a1; v.s[2] = a2; v.s[3] = a3; v.hp = hp;
        if (!(fabsf(a3) < 1e3f) || !(fabsf(a0) < 1e3f)) { for (float &z : v.s) z = 0.0f; v.hp = 0.0f; }
    }
}
}  // namespace

bool ondeRender(q15 *outL, q15 *outR, int n) {
    for (;;) {
        OdEv &e = g_odEv[g_odEvR % 32];
        if (e.seq.load(std::memory_order_acquire) != g_odEvR + 1) break;
        if (e.type == 1) odStart(e.note, e.vel / 127.0f);
        else for (OdVoice &v : g_od) if (v.active && v.gate && (e.type == 3 || v.note == e.note)) { v.gate = false; v.stage = 3; }
        g_odEvR++;
    }
    const float *P = g_odPatch;
    int kept = 0, live = 0; OdVoice *nw = nullptr;
    for (OdVoice &v : g_od) { live += v.active; kept += v.active && !v.kill; if (v.active && !v.kill && (!nw || v.age > nw->age)) nw = &v; }
    while (kept > g_odCap.load(std::memory_order_relaxed)) {   // the load governor's cap: the quietest fades
        OdVoice *q = nullptr;
        for (OdVoice &v : g_od) if (v.active && !v.kill && (!q || v.env < q->env)) q = &v;
        if (!q) break;
        q->kill = true; kept--;
    }
    g_odSounding.store((uint8_t)kept, std::memory_order_relaxed);
    const float sr = (float)kSampleRate;
    {   // the modulation oscillator, 0.05 .. 40 Hz
        g_odModPh += 0.05f * seExp2(P[OD_MRATE] * 9.64f) * (float)n / sr;
        if (g_odModPh >= 1.0f) { g_odModPh -= (float)(int)g_odModPh; g_odSh = seRand(); }
    }
    if (!live && !g_odTail) return false;
    static float key[5] = {-1, -1, -1, -1, -1}, ctl[5];
    const float kk[5] = {P[OD_A], P[OD_D], P[OD_R], P[OD_GLIDE], sr};
    if (memcmp(key, kk, sizeof key)) {
        memcpy(key, kk, sizeof key);
        ctl[0] = (float)kOdSub / (seTime(kk[0], 0.0005f, 5.0f) * sr);
        ctl[1] = expf(-5.0f * kOdSub / (seTime(kk[1], 0.005f, 8.0f) * sr)); ctl[2] = expf(-6.9f * kOdSub / (seTime(kk[2], 0.005f, 8.0f) * sr));
        ctl[3] = kk[3] > 0.01f ? 1.0f - expf(-(float)kOdSub / (seTime(kk[3], 0.005f, 0.8f) * 0.3f * sr)) : 1.0f;
    }
    const float mp = g_odModPh;
    switch (odEnumOf(P[OD_MSHAPE], OD_MSHAPES)) {
        case 0: ctl[4] = seWave((uint32_t)(mp * 16777216.0f) << 8, kSeWt[0], kSeWt[0], 0.0f); break;
        case 1: ctl[4] = mp < 0.5f ? 4.0f * mp - 1.0f : 3.0f - 4.0f * mp; break;
        case 2: ctl[4] = 1.0f - 2.0f * mp; break;
        case 3: ctl[4] = mp < 0.5f ? 1.0f : -1.0f; break;
        default: ctl[4] = g_odSh; break;
    }
    { const int c = odEnumOf(P[OD_CURVE], OD_CURVES); if (c != g_odCurveN) { g_odCurveN = c; memcpy(g_odCurve, kSeWt[c], sizeof g_odCurve); } }
    float O[kBlock], W[2][kBlock];
    for (int i = 0; i < n; i++) O[i] = 0.0f;
    for (OdVoice &v : g_od) if (v.active) odVoiceRender(v, O, n, ctl, &v == nw && g_odScope);
    // the spring
    const float send = P[OD_SPRING];
    const bool spr = g_odSpr && send > 0.005f;
    if (spr) {
        const float eco = sr / 44100.0f;
        const int l0 = (int)(1630.0f * eco), l1 = (int)(1307.0f * eco);
        float pk = 0.0f;
        for (int i = 0; i < n; i++) {
            float x = O[i] * 0.5f;
            for (float &a : g_odSprAp) { const float y = a - 0.62f * x; a = x + 0.62f * y; x = y; }   // the chirp
            const float a = g_odSpr[(g_odSprW - l0) & 2047] * (1.0f / 16384.0f), b = g_odSpr[2048 + ((g_odSprW - l1) & 2047)] * (1.0f / 16384.0f);
            g_odSprLp[0] += (a - g_odSprLp[0]) * 0.45f; g_odSprLp[1] += (b - g_odSprLp[1]) * 0.4f;
            const float w0 = seClamp(x + 0.78f * g_odSprLp[1], -1.9f, 1.9f), w1 = seClamp(-x + 0.8f * g_odSprLp[0], -1.9f, 1.9f);
            g_odSpr[g_odSprW & 2047] = (int16_t)(w0 * 16384.0f); g_odSpr[2048 + (g_odSprW & 2047)] = (int16_t)(w1 * 16384.0f);
            g_odSprW = (g_odSprW + 1) & 2047;
            W[0][i] = a * send; W[1][i] = b * send;
            const float m = fabsf(a) + fabsf(b); if (m > pk) pk = m;
        }
        g_odTail = live || pk > 0.0004f ? (uint32_t)(0.2f * sr) : (g_odTail > (uint32_t)n ? g_odTail - (uint32_t)n : 0);
    } else g_odTail = 0;
    const float lvl = 32767.0f * 0.28f * kOndeLevel * g_masterVolume;
    for (int i = 0; i < n; i++) {
        const float d = O[i];
        outL[i] = (q15)seClamp((d + (spr ? W[0][i] : 0.0f)) * lvl, -32768.0f, 32767.0f);
        outR[i] = (q15)seClamp((d + (spr ? W[1][i] : 0.0f)) * lvl, -32768.0f, 32767.0f);
    }
    return true;
}
static void odPost(uint8_t type, uint8_t note, uint8_t vel) {
    const uint32_t t = g_odEvW.fetch_add(1, std::memory_order_relaxed);
    OdEv &e = g_odEv[t % 32];
    e.type = type; e.note = note; e.vel = vel;
    e.seq.store(t + 1, std::memory_order_release);
}
void audioOndeNote(uint8_t note, uint8_t vel, bool on) { odPost(on ? 1 : 2, note, vel); }
void audioOndeAllOff() { odPost(3, 0, 0); }
void audioOndeSetPatch(const float *p) {
    if (!g_odSpr) {   // (the UI's thread: the spring's lines, the screen's cycle)
        int16_t *m = static_cast<int16_t *>(audioModeMem(2 * 2048 * sizeof(int16_t) + 256));
        if (m) { memset(m, 0, 2 * 2048 * sizeof(int16_t) + 256); g_odScope = reinterpret_cast<int8_t *>(m + 4096); g_odSpr = m; }
    }
    for (int i = 0; i < OD_NP; i++) g_odPatch[i] = p[i];
}
void audioOndeSetParam(int i, float v) { if (i >= 0 && i < OD_NP) g_odPatch[i] = v; }
void audioOndeJoy(float bend, float wheel) { g_odBend.store(bend, std::memory_order_relaxed); g_odWheel.store(wheel, std::memory_order_relaxed); }
int  audioOndeSounding() { return g_odSounding.load(std::memory_order_relaxed); }
void audioOndeSetCap(int n) { g_odCap.store(n < 1 ? 1 : n > kOdVoices ? kOdVoices : n, std::memory_order_relaxed); }
int  audioOndeCap() { return g_odCap.load(std::memory_order_relaxed); }
int  audioOndeMaxVoices() { return kOdVoices; }
const int8_t *audioOndeScope() { return g_odScope; }
void audioOndeLive(float out[4]) { for (int i = 0; i < 4; i++) { union { float f; uint32_t u; } u; u.u = g_odLive[i].load(std::memory_order_relaxed); out[i] = u.f; } }

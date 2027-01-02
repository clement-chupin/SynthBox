// ==================== SERUM (MODE_SERUM, 2026-12-22) ====================
// The owner: "inspire toi des firmware custom de m wave fm1 afin de me faire un mode serum, afin d'avoir un synthé accédant à des sons
// modulaires FM techno" (picked: a new FM engine). GrvEP's own engine (no code of the FM-1 firmwares; Felucca's PHASE / the custom
// firmwares' FM and Serum's wavetables as ideas): 4 operators whose waves are wavetables (8 tables, a position between two morphs
// them: src/serum_tables.h), 8 algorithms with op 4's feedback, a filter (TPT state-variable LP / BP / HP, a drive before it), an
// amplitude envelope and a modulation envelope, two LFOs shared by the voices (free or on the tempo, 6 shapes), a matrix of 8 fixed
// routes (ENV 2 / LFO 1 / LFO 2 / the velocity to the FM index, the tables, the pitch, the cutoff), mono with glide or 6 voices.
// The control (envelopes, LFOs, the matrix, the filter's coefficients) runs every 16 samples, the index and the level ramped between.
// The UI posts its notes in a ring and writes the patch's 44 values (0..1, src/serum_params.h) into g_sePatch.
// On the bus of the old 303 (MIX_303, MASTER's "SERUM" track), rendered in renderOthers() (core 0's side job under load).
#include "serum_params.h"
#include "serum_tables.h"
namespace {
constexpr int kSeVoices = 6;
constexpr int kSeSub = 16;                      // the control's period, in samples
constexpr float kSerumLevel = 0.9f;
struct SeVoice {
    bool active = false, gate = false;
    uint8_t note = 0, stage1 = 0, stage2 = 0;  // stages: 1 attack, 2 decay / sustain, 3 release
    uint32_t age = 0;
    float vel = 0, pitch = 60, pitchTgt = 60;  // MIDI notes (fractional: the glide)
    uint32_t ph[4] = {};                       // the operators' phases (a 32-bit fraction of a cycle)
    float fbz = 0;                             // op 4's last output (its feedback)
    bool kill = false;                         // faded out by the load governor (audioSerumSetCap())
    float e1 = 0, e2 = 0, amp = 0;             // the envelopes, the last level (its ramp)
    float idx[4] = {};                         // the last index of each operator's output into the next (its ramp)
    float ic1 = 0, ic2 = 0;                    // the filter
    float pan = 0, gl = 1, gr = 1;
};
SeVoice g_se[kSeVoices];
float g_sePatch[SE_NP];                         // the UI writes, the audio reads (floats: a torn patch is a value late)
uint32_t g_seAge = 0;
struct SeEv { std::atomic<uint32_t> seq{0}; uint8_t type, note, vel; };   // type 1 on, 2 off, 3 all off
constexpr uint32_t kSeEvN = 32;
SeEv g_seEv[kSeEvN];
std::atomic<uint32_t> g_seEvW{0};
uint32_t g_seEvR = 0;
std::atomic<uint8_t> g_seSounding{0};
std::atomic<int> g_seCap{kSeVoices};            // the load governor's cap (feVoiceGovern(): 2 at least)
std::atomic<float> g_seBend{0.0f}, g_seWheel{0.0f};   // the joystick: semitones, 0..1 (ENV 2's route takes it too)
float g_seLfoPh[2] = {}, g_seLfoSh[2] = {}, g_seLfoShOld[2] = {};
uint32_t g_seRng = 0x9E3779B9u;
int g_seLastNote = -1;

inline float seRand() { g_seRng ^= g_seRng << 13; g_seRng ^= g_seRng >> 17; g_seRng ^= g_seRng << 5; return (float)(int32_t)g_seRng * (1.0f / 2147483648.0f); }
SC_INLINE float seBip(float v) { return (v - 0.5f) * 2.0f; }                      // a matrix amount: -1..+1
SC_INLINE float seCurve(float a) { return a * fabsf(a); }                          // finer near 0
inline float seTime(float v, float lo, float hi) { return lo * powf(hi / lo, v); }
SC_INLINE float seClamp(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }
// A wavetable read at a phase (a 32-bit fraction of a cycle: it wraps by itself), the table t0 and the morph tf towards t0 + 1
// 2^x and tan(x) without libm (its code is in the flash: called a few times a sub-block, they cost more than the voice's samples on the
// board). seExp2: within 2e-6 relative for |x| < 30; seTan: a Pade (7, 6), within 1e-4 up to 1.42 (fc = 0.45 fs)
SC_INLINE float seExp2(float x) {
    x = x < -30.0f ? -30.0f : (x > 30.0f ? 30.0f : x);
    const int i = (int)(x < 0.0f ? x - 1.0f : x);
    const float f = x - (float)i;
    const float p = 1.0f + f * (0.6931472f + f * (0.2402265f + f * (0.0555041f + f * (0.0096181f + f * 0.0013334f))));
    union { float f; int32_t i; } u; u.i = (i + 127) << 23;
    return p * u.f;
}
SC_INLINE float seTan(float x) {
    const float x2 = x * x;
    return x * (135135.0f - x2 * (17325.0f - x2 * 378.0f)) / (135135.0f - x2 * (62370.0f - x2 * (3150.0f - x2 * 28.0f)));
}
SC_INLINE float seWave(uint32_t ph, const float *a, const float *b, float tf) {
    const uint32_t i = ph >> 24;
    const float fr = (float)((ph >> 8) & 0xFFFFu) * (1.0f / 65536.0f);
    const float va = a[i] + (a[i + 1] - a[i]) * fr;
    if (tf <= 0.0f) return va;
    const float vb = b[i] + (b[i + 1] - b[i]) * fr;
    return va + (vb - va) * tf;
}
SC_INLINE uint32_t sePh(float cycles) { return (uint32_t)(int32_t)(cycles * 16777216.0f) << 8; }   // a modulation (cycles, +-128) as a phase offset
SC_INLINE float seSoftClip(float x) {   // a cubic soft clip, flat past +-1.5 (no division)
    x = seClamp(x, -1.5f, 1.5f);
    return x - 0.148148f * x * x * x;
}

void seStart(uint8_t note, float vel) {
    const float *P = g_sePatch;
    const bool mono = P[SE_MONO] >= 0.5f;
    const float glide = P[SE_GLIDE];
    SeVoice *v = nullptr;
    bool legato = false;
    if (mono) {
        v = &g_se[0];
        for (int i = 1; i < kSeVoices; i++) g_se[i].active = false;
        legato = v->active && v->gate;
    } else {
        int live = 0;
        for (const SeVoice &c : g_se) live += c.active && !c.kill;
        if (live < g_seCap.load(std::memory_order_relaxed)) for (SeVoice &c : g_se) if (!c.active) { v = &c; break; }
        if (!v) for (SeVoice &c : g_se) if (!c.gate && (!v || c.age < v->age)) v = &c;   // the oldest released
        if (!v) { v = &g_se[0]; for (SeVoice &c : g_se) if (c.age < v->age) v = &c; }    // the oldest
    }
    const bool was = v->active;
    v->note = note; v->vel = vel; v->gate = true; v->age = ++g_seAge;
    v->pitchTgt = (float)note;
    if (!was) { v->pitch = (glide > 0.01f && g_seLastNote >= 0) ? (float)g_seLastNote : (float)note; for (uint32_t &p : v->ph) p = 0u; v->fbz = 0; v->ic1 = v->ic2 = 0; v->amp = 0; v->e1 = v->e2 = 0; for (float &x : v->idx) x = 0; }
    else if (glide <= 0.01f) v->pitch = (float)note;
    v->active = true;
    if (!legato) { v->stage1 = 1; v->stage2 = 1; v->e2 = 0.0f; }                 // (e1 goes on from where it is: no click on a steal)
    const float sp = P[SE_DETUNE] * 0.7f;
    v->pan = (v->age & 1) ? sp : -sp;
    const float a = (v->pan + 1.0f) * 0.25f * 3.14159265f;
    v->gl = cosf(a) * 1.4142f; v->gr = sinf(a) * 1.4142f;
    g_seLastNote = note;
}
void seStop(uint8_t note) {
    for (SeVoice &v : g_se) if (v.active && v.gate && v.note == note) { v.gate = false; v.stage1 = 3; v.stage2 = 3; }
}

// The algorithms as routes (2026-12-22, the board: one templated render a algorithm was 0.13 of the block a voice): every algorithm feeds
// a higher operator into lower ones, so one render does all 8. kSeRoute[a]: the routes 4>3 4>2 4>1 3>2 3>1 2>1 (0 / 1); kSeMix[a]: each
// operator's share of the output (x its level for 2..4).
static const uint8_t kSeRoute[SE_ALGOS][6] = {
    {1, 0, 0, 1, 0, 1}, {0, 1, 0, 1, 0, 1}, {1, 0, 0, 0, 1, 1}, {1, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 0, 0}, {1, 0, 0, 1, 0, 0}, {0, 0, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0}};
static const float kSeMix[SE_ALGOS][4] = {
    {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {0.7f, 0, 0.7f, 0},
    {0.55f, 0.55f, 0.55f, 0}, {0.7f, 0.7f, 0, 0}, {0.55f, 0.55f, 0.55f, 0}, {0.45f, 0.45f, 0.45f, 0.45f}};
// Note: kSeRoute's order is the operators 4 3 2 1 = indexes 3 2 1 0: 4>3 = (3,2), 4>2 = (3,1), 4>1 = (3,0), 3>2 = (2,1), 3>1 = (2,0), 2>1 = (1,0).

// One voice over n samples (n a multiple of kSeSub), into L / R (floats)
SC_HOT __attribute__((noinline)) void seVoiceRender(SeVoice &v, float *L, float *R, int n, const float *ctl, int algo) {
    const float *P = g_sePatch;
    const float sr = (float)kSampleRate, isr = 1.0f / sr;
    // the block's constants (ctl: the shared values, see serumRender())
    const float a1 = ctl[0], d1 = ctl[1], r1 = ctl[2], a2 = ctl[3], d2 = ctl[4], r2 = ctl[5], gk = ctl[6];
    const float s1 = P[SE_S1], s2 = P[SE_S2];
    const float rat[4] = {1.0f, kSeRatio[seEnumOf(P[SE_RAT2], SE_RATIOS)], kSeRatio[seEnumOf(P[SE_RAT3], SE_RATIOS)], kSeRatio[seEnumOf(P[SE_RAT4], SE_RATIOS)]};
    const float lvl[4] = {1.0f, P[SE_LVL2], P[SE_LVL3], P[SE_LVL4]};
    const uint8_t *rt = kSeRoute[algo];
    const float mix0 = kSeMix[algo][0], mix1 = kSeMix[algo][1] * lvl[1], mix2 = kSeMix[algo][2] * lvl[2], mix3 = kSeMix[algo][3] * lvl[3];
    const float det = P[SE_DETUNE] * 0.012f;                                  // up to ~20 cents between ops 2 and 3
    const int ftype = seEnumOf(P[SE_FTYPE], SE_FTYPES);
    const float drive = 1.0f + 7.0f * P[SE_DRIVE] * P[SE_DRIVE];
    const float dgain = 1.6f / (0.6f + 0.4f * drive);
    const float reso = P[SE_RESO];
    const float fb = P[SE_FB] * 0.45f;
    const float vgain = (0.45f + 0.55f * v.vel) * P[SE_LEVEL] * 1.6f;
    const float killK = ctl[8 + 2 * (kBlock / kSeSub)];
    const float bend = g_seBend.load(std::memory_order_relaxed);
    const float wheel = ctl[7];
    for (int s0 = 0, sb = 0; s0 < n; s0 += kSeSub, sb++) {
        const float l1 = ctl[8 + sb * 2], l2 = ctl[9 + sb * 2];
        // the envelopes
        if (v.stage1 == 1) { v.e1 += a1; if (v.e1 >= 1.0f) { v.e1 = 1.0f; v.stage1 = 2; } }
        else if (v.stage1 == 2) v.e1 = s1 + (v.e1 - s1) * d1;
        else if (v.stage1 == 3) v.e1 *= r1;
        if (v.kill) v.e1 *= killK;
        if (v.stage2 == 1) { v.e2 += a2; if (v.e2 >= 1.0f) { v.e2 = 1.0f; v.stage2 = 2; } }
        else if (v.stage2 == 2) v.e2 = s2 + (v.e2 - s2) * d2;
        else if (v.stage2 == 3) v.e2 *= r2;
        if ((v.stage1 == 3 || v.kill) && v.e1 < 0.0002f && v.amp < 0.0002f) { v.active = false; v.kill = false; return; }
        v.pitch += (v.pitchTgt - v.pitch) * gk;
        // the matrix
        const float e2 = v.e2;
        float fm = P[SE_FM] + seBip(P[SE_E2FM]) * e2 + seBip(P[SE_L1FM]) * l1 * 0.5f + seBip(P[SE_L2FM]) * l2 * 0.5f
                 + seBip(P[SE_VELFM]) * (v.vel - 0.5f) + wheel * 0.5f;
        fm = seClamp(fm, 0.0f, 1.0f);
        const float index = fm * fm * 4.0f;                                    // cycles of phase at full level
        const float wtOfs = seBip(P[SE_TABLE]) * 7.0f + seBip(P[SE_E2WT]) * e2 * 7.0f + seBip(P[SE_L1WT]) * l1 * 3.5f;
        const float pitch = v.pitch + seCurve(seBip(P[SE_L1PIT])) * 12.0f * l1 + bend;
        const float f0 = 440.0f * seExp2((pitch - 69.0f) * (1.0f / 12.0f));
        uint32_t inc[4]; const float *ta[4], *tb[4]; float tf[4];
        for (int k = 0; k < 4; k++) {
            float m = rat[k]; if (k == 1) m *= 1.0f + det; else if (k == 2) m *= 1.0f - det;
            const float c = seClamp(f0 * m * isr, 0.0f, 0.49f);
            inc[k] = (uint32_t)(c * 4294967296.0f);
            const float pos = seClamp(P[SE_WT1 + k] * 7.0f + wtOfs, 0.0f, 7.0f);
            int t0 = (int)pos; if (t0 > 6) t0 = 6;
            tf[k] = pos - (float)t0;
            if (tf[k] < 0.002f) tf[k] = 0.0f;
            ta[k] = kSeWt[t0]; tb[k] = kSeWt[t0 + 1];
        }
        // the filter's coefficients (TPT SVF)
        const float cutN = P[SE_CUT] + seBip(P[SE_FENV]) * e2 * (6.0f / 9.2f) + seBip(P[SE_L2CUT]) * l2 * (3.0f / 9.2f)
                         + P[SE_KEYTRK] * ((float)v.note - 60.0f) * (1.0f / (12.0f * 9.2f));
        const float fc = seClamp(30.0f * seExp2(seClamp(cutN, 0.0f, 1.0f) * 9.2f), 20.0f, sr * 0.45f);
        const float g = seTan(3.14159265f * fc / sr);
        const float kq = 2.0f - 1.94f * reso;
        const float fa1 = 1.0f / (1.0f + g * (g + kq)), fa2 = g * fa1, fa3 = g * fa2;
        // the ramps: the level, and each route's index (the source's level x the FM index)
        const float ampT = v.e1 * vgain;
        const float da = (ampT - v.amp) * (1.0f / kSeSub);
        float id[4], did[4];
        for (int k = 1; k < 4; k++) { const float t = lvl[k] * index; id[k] = v.idx[k]; did[k] = (t - id[k]) * (1.0f / kSeSub); v.idx[k] = t; }
        float k32 = rt[0] * id[3], k31 = rt[1] * id[3], k30 = rt[2] * id[3], k21 = rt[3] * id[2], k20 = rt[4] * id[2], k10 = rt[5] * id[1];
        const float d32 = rt[0] * did[3], d31 = rt[1] * did[3], d30 = rt[2] * did[3], d21 = rt[3] * did[2], d20 = rt[4] * did[2], d10 = rt[5] * did[1];
        float amp = v.amp;
        uint32_t p0 = v.ph[0], p1 = v.ph[1], p2 = v.ph[2], p3 = v.ph[3];
        float fz = v.fbz, ic1 = v.ic1, ic2 = v.ic2;
        const bool filt = ftype < 3, drv = drive > 1.01f;
        for (int i = 0; i < kSeSub; i++) {
            p0 += inc[0]; p1 += inc[1]; p2 += inc[2]; p3 += inc[3];
            k32 += d32; k31 += d31; k30 += d30; k21 += d21; k20 += d20; k10 += d10;
            const float o3 = seWave(p3 + sePh(fz * fb), ta[3], tb[3], tf[3]);
            fz = o3;
            const float o2 = seWave(p2 + sePh(o3 * k32), ta[2], tb[2], tf[2]);
            const float o1 = seWave(p1 + sePh(o3 * k31 + o2 * k21), ta[1], tb[1], tf[1]);
            const float o0 = seWave(p0 + sePh(o3 * k30 + o2 * k20 + o1 * k10), ta[0], tb[0], tf[0]);
            float x = o0 * mix0 + o1 * mix1 + o2 * mix2 + o3 * mix3;
            // the drive, the filter
            if (drv) x = seSoftClip(x * drive) * dgain;
            if (filt) {
                const float v3 = x - ic2, v1 = fa1 * ic1 + fa2 * v3, v2 = ic2 + fa2 * ic1 + fa3 * v3;
                ic1 = 2.0f * v1 - ic1; ic2 = 2.0f * v2 - ic2;
                x = ftype == 0 ? v2 : (ftype == 1 ? v1 * kq : x - kq * v1 - v2);
            }
            amp += da;
            const float y = x * amp;
            L[s0 + i] += y * v.gl; R[s0 + i] += y * v.gr;
        }
        v.ph[0] = p0; v.ph[1] = p1; v.ph[2] = p2; v.ph[3] = p3;
        v.fbz = fz; v.ic1 = ic1; v.ic2 = ic2; v.amp = amp;
        if (!(fabsf(ic1) < 1e4f) || !(fabsf(ic2) < 1e4f)) { v.ic1 = v.ic2 = 0.0f; }   // (a NaN or a runaway: the filter cleared)
    }
}
}  // namespace

// An LFO's value at its phase, its S&H values
static float seLfoValue(int k, int shape) {
    const float p = g_seLfoPh[k];
    switch (shape) {
    case 0: return metSinT(p * 6.2831853f);
    case 1: return p < 0.5f ? 4.0f * p - 1.0f : 3.0f - 4.0f * p;
    case 2: return 1.0f - 2.0f * p;
    case 3: return p < 0.5f ? 1.0f : -1.0f;
    case 4: return g_seLfoSh[k];
    default: { const float t = p * p * (3.0f - 2.0f * p); return g_seLfoShOld[k] + (g_seLfoSh[k] - g_seLfoShOld[k]) * t; }
    }
}

bool serumRender(q15 *outL, q15 *outR, int n) {
    for (;;) {
        SeEv &e = g_seEv[g_seEvR % kSeEvN];
        if (e.seq.load(std::memory_order_acquire) != g_seEvR + 1) break;
        if (e.type == 1) seStart(e.note, e.vel / 127.0f);
        else if (e.type == 2) seStop(e.note);
        else for (SeVoice &v : g_se) if (v.active) { v.gate = false; v.stage1 = 3; v.stage2 = 3; }
        g_seEvR++;
    }
    int live = 0, kept = 0;
    for (const SeVoice &v : g_se) { live += v.active; kept += v.active && !v.kill; }
    {   // the governor's cap: the quietest voices past it fade out (15 ms)
        const int cap = g_seCap.load(std::memory_order_relaxed);
        while (kept > cap) {
            SeVoice *q = nullptr;
            for (SeVoice &v : g_se) if (v.active && !v.kill && (!q || v.e1 * (v.gate ? 2.0f : 1.0f) < q->e1 * (q->gate ? 2.0f : 1.0f))) q = &v;
            if (!q) break;
            q->kill = true; kept--;
        }
    }
    g_seSounding.store((uint8_t)kept, std::memory_order_relaxed);
    const float *P = g_sePatch;
    // the LFOs advance even when nothing sounds (on the tempo they keep their place)
    constexpr int kMaxSub = kBlock / kSeSub;
    float ctl[9 + 2 * kMaxSub];
    const int nsub = n / kSeSub;
    for (int k = 0; k < 2; k++) {
        const float r = kSeLfoRate[seEnumOf(P[k ? SE_L2RATE : SE_L1RATE], SE_LFO_RATES)];
        const float hz = r < 0.0f ? (g_fxClockBpm / 60.0f) / -r : r;
        const float dph = hz * (float)kSeSub / (float)kSampleRate;
        const int shape = seEnumOf(P[k ? SE_L2SHAPE : SE_L1SHAPE], SE_LFO_SHAPES);
        for (int sb = 0; sb < nsub; sb++) {
            ctl[8 + sb * 2 + k] = seLfoValue(k, shape);
            g_seLfoPh[k] += dph;
            if (g_seLfoPh[k] >= 1.0f) { g_seLfoPh[k] -= (float)(int)g_seLfoPh[k]; g_seLfoShOld[k] = g_seLfoSh[k]; g_seLfoSh[k] = seRand(); }
        }
    }
    if (!live) return false;
    const float sub = (float)kSeSub, sr = (float)kSampleRate;
    {   // the envelopes' coefficients: computed again only when their values (or the rate) change
        static float key[8] = {-1, -1, -1, -1, -1, -1, -1, -1}, cc[8];
        const float k[8] = {P[SE_A1], P[SE_D1], P[SE_R1], P[SE_A2], P[SE_D2], P[SE_R2], P[SE_GLIDE], sr};
        if (memcmp(k, key, sizeof k)) {
            memcpy(key, k, sizeof k);
            auto att = [&](float v) { return sub / (seTime(v, 0.0005f, 4.0f) * sr); };
            auto dec = [&](float v, float lo, float hi) { return expf(-6.9f * sub / (seTime(v, lo, hi) * sr)); };
            cc[0] = att(k[0]); cc[1] = dec(k[1], 0.005f, 6.0f); cc[2] = dec(k[2], 0.005f, 8.0f);
            cc[3] = att(k[3]); cc[4] = dec(k[4], 0.005f, 6.0f); cc[5] = dec(k[5], 0.005f, 8.0f);
            cc[6] = k[6] > 0.01f ? 1.0f - expf(-sub / (seTime(k[6], 0.005f, 0.6f) * 0.3f * sr)) : 1.0f;
            cc[7] = expf(-6.9f * sub / (0.015f * sr));   // (a voice the governor cut: gone in 15 ms)
        }
        for (int i = 0; i < 7; i++) ctl[i] = cc[i];
        ctl[8 + 2 * kMaxSub] = cc[7];
    }
    ctl[7] = g_seWheel.load(std::memory_order_relaxed);
    float L[kBlock], R[kBlock];
    for (int i = 0; i < n; i++) { L[i] = 0.0f; R[i] = 0.0f; }
    const int algo = seEnumOf(P[SE_ALGO], SE_ALGOS);
    for (SeVoice &v : g_se) if (v.active) seVoiceRender(v, L, R, n, ctl, algo);
    const float lvl = 0.28f * 32767.0f * kSerumLevel * g_masterVolume;
    for (int i = 0; i < n; i++) {
        float a = L[i] * lvl, b = R[i] * lvl;
        a = a > 32767.0f ? 32767.0f : (a < -32768.0f ? -32768.0f : a);
        b = b > 32767.0f ? 32767.0f : (b < -32768.0f ? -32768.0f : b);
        outL[i] = (q15)a; outR[i] = (q15)b;
    }
    return true;
}

void audioSerumNote(uint8_t note, uint8_t vel, bool on) {
    const uint32_t t = g_seEvW.fetch_add(1, std::memory_order_relaxed);
    SeEv &e = g_seEv[t % kSeEvN];
    e.type = on ? 1 : 2; e.note = note; e.vel = vel;
    e.seq.store(t + 1, std::memory_order_release);
}
void audioSerumAllOff() {
    const uint32_t t = g_seEvW.fetch_add(1, std::memory_order_relaxed);
    SeEv &e = g_seEv[t % kSeEvN];
    e.type = 3; e.note = 0; e.vel = 0;
    e.seq.store(t + 1, std::memory_order_release);
}
void audioSerumSetPatch(const float *p) { for (int i = 0; i < SE_NP; i++) g_sePatch[i] = p[i]; }
void audioSerumSetParam(int i, float v) { if (i >= 0 && i < SE_NP) g_sePatch[i] = v; }
void audioSerumJoy(float bendSemis, float wheel) { g_seBend.store(bendSemis, std::memory_order_relaxed); g_seWheel.store(wheel, std::memory_order_relaxed); }
int audioSerumSounding() { return g_seSounding.load(std::memory_order_relaxed); }
void audioSerumSetCap(int n) { g_seCap.store(n < 2 ? 2 : (n > kSeVoices ? kSeVoices : n), std::memory_order_relaxed); }
int audioSerumCap() { return g_seCap.load(std::memory_order_relaxed); }
int audioSerumMaxVoices() { return kSeVoices; }

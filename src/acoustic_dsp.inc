// ACOUSTIC: DRUMS2's realistic drums (2026-12-22, the owner: "un mode DRUMS2, comme DRUMS, mais avec des drums beaucoup plus réalistes que
// DRUMS qui sonne un peu cheap"; picked: physical synthesis, a mode of its own). GrvEP's own modal synthesis, no sample, no third-party code:
// a drum is the sum of its body's modes (decaying sines at the inharmonic ratios of a membrane, a bar, a bell...) struck by an exciter (the
// stick or the beater: a click and a noise burst whose brightness follows the velocity), and what rattles with it (a snare's wires: noise
// whose level follows the head's energy). Cymbals are noise through resonant band-passes over six detuned squares (their metal), their
// brightness falling with their level. Each hit varies a little (pitch, level, the strike), as a real hit does; each drum has its place in
// the stereo (the drummer's view) and a share of a small stereo room (a 4-line FDN, PSRAM, taken at the first patch).
// Included by audio_engine.cpp (after machine_dsp.inc: metSinT(), sirExp2()); on the DRUMS bus. The pads: ACOU_PADS (DRUMS's 0..15, DRUMS2's
// 16..31: drums2.inc's DX_ENG). A patch is a MachinePatch (tune, decay, level, model, then tone = the strike's / the metal's brightness,
// noise = the snare's wires / the cymbal's wash / the beater's air, punch = the attack (the stick's hardness, the tension's glide), drive =
// the room's share).
//
//   0 KICK   1 SNARE   2 RIM (cross-stick)   3 TOM   4 CL.HAT   5 OP.HAT   6 PED.HAT   7 RIDE   8 CRASH   9 TAMB   10 SHAKER   11 COWBELL

namespace {
constexpr int kAcVoices = 8;
constexpr int kAcBlockMax = kBlock;
constexpr int kAcModes = 6;
struct AcVoice {
    bool active = false;
    uint8_t pad = 0, model = 0;
    uint32_t age = 0, rng = 1;
    float vel = 1, gl = 0.7f, gr = 0.7f, room = 0, level = 1;
    float amp = 1, ampMul = 1, atk = 1, atkInc = 0;               // the whole voice's envelope (the crash swells in)
    float mph[kAcModes] = {}, minc[kAcModes] = {}, mamp[kAcModes] = {}, mmul[kAcModes] = {};   // the body's modes (sines)
    int nm = 0;
    float gl0 = 0, glMul = 0, glDepth = 0;                        // the tension's glide on the modes (toms, kick), decaying
    float ex = 0, exMul = 0, click = 0;                           // the exciter: a noise burst, a click
    float wire = 0, wireMul = 0, wireAmt = 0, energy = 0;         // the snare's wires (follow the head's energy)
    float hph[6] = {}, hinc[6] = {};                              // a cymbal's metal (squares)
    float s1L = 0, s1B = 0, f1 = 0.1f, q1 = 1;                    // three SVFs (the exciter / the wires / the cymbal's bands)
    float s2L = 0, s2B = 0, f2 = 0.1f, q2 = 1;
    float s3L = 0, s3B = 0, f3 = 0.1f, q3 = 1;
    float lp = 0, lp2 = 0, lpk = 1;                                // a low-pass, one pole (the wires) or two (the cymbal's brightness falling)
    int burst = 0, burstT = 0;                                     // the tambourine's shakes
    float burstInv = 0;                                            // 1 / a shake's length in samples
    uint8_t capFade = 0;                                           // faded out by the load governor's cap (audioAcouSetCap())
};
// the voices (2.5 KB) in PSRAM since 2026-12-22 (the internal heap was ~10 KB after boot: card reads failed): rendered from a local
// copy a block (acBlockT()), taken with the pads' patches by the first audioAcouSetPad(); nothing runs before (acousticRender())
AcVoice (*g_acV)[kAcVoices] = nullptr;
#define g_ac (*g_acV)
MachinePatch *g_acPads = nullptr;   // ACOU_PADS patches, PSRAM (read at a hit only), taken by the first audioAcouSetPad()
uint32_t g_acAge = 0, g_acRng = 0x41434f55u;
std::atomic<uint8_t> g_acSounding{0};
std::atomic<uint8_t> g_acCap{kAcVoices};   // the load governor's cap (feVoiceGovern()): the voices past it, the quietest first, fade out
struct AcHit { std::atomic<uint32_t> seq{0}; uint8_t pad; float vel, tune, decayMul; };
constexpr uint32_t kAcHitN = 32;
AcHit g_acHits[kAcHitN];
AcVoice *g_acHitV = nullptr;   // each hit's voice, made by its sender (acPrepare()), PSRAM, taken with the pads' patches
std::atomic<uint32_t> g_acHitW{0};
uint32_t g_acHitR = 0;
// the room: 4 delay lines of int16 (PSRAM), lengths for 44.1 kHz scaled to the rate, a Householder mix, each line damped
constexpr int kAcModesHi = 4;      // the modes kept per voice above 30 kHz (acPrepare())
constexpr int kAcRoomLines = 4;
constexpr int kAcRoomLen[kAcRoomLines] = {1031, 1327, 1559, 1801};
int16_t *g_acRoom = nullptr;                                       // kAcRoomLines x kAcRoomLen[3]
int g_acRoomPos = 0, g_acRoomN[kAcRoomLines] = {};
float g_acRoomLp[kAcRoomLines] = {};
float g_acRoomY[kAcRoomLines] = {};                               // the room's last output (half rate: the samples between interpolated)
uint32_t g_acRoomSr = 0;
int g_acRoomTail = 0;                                             // blocks the room still rings after the last voice

inline float acNoise(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (float)(int32_t)s * (1.0f / 2147483648.0f); }
inline float acRand(uint32_t &s) { return acNoise(s) * 0.5f + 0.5f; }   // 0..1
inline float acSin(float ph) { return metSinT(ph * kMetTau); }
inline float acDecayMul(float sec) { return expf(-6.9f / (fmaxf(sec, 0.003f) * (float)kSampleRate)); }   // -60 dB after sec
// (2026-12-31, the owner: "même en mode qualité audio ECO [...] le son grésille": at 16 kHz the hats, toms and crash hit full scale) Below
// 30 kHz the filter runs twice a sample: once a sample its bands sat at 0.22 of the rate, near where this form rings then blows up. And
// the noise is spread over 8 kHz instead of 22: x0.6 keeps the same amount of it in a band.
bool g_acX2 = false;                                              // set at each block, acousticRender()
inline float acSvfF(float fc) { const float sr = (float)kSampleRate * (kSampleRate < 30000 ? 2.0f : 1.0f); return fminf(2.0f * sinf(3.14159265f * fminf(fc, sr * 0.22f) / sr), 1.3f); }
inline float acSvf(float &L, float &B, float f, float q, float x, int out) {   // 0 LP 1 BP 2 HP
    if (g_acX2) { L += f * B; B += f * (x - L - q * B); }
    L += f * B;
    const float h = x - L - q * B;
    B += f * h;
    return out == 0 ? L : out == 1 ? B : h;
}
inline float acNz(uint32_t &s) { const float n = acNoise(s); return g_acX2 ? n * 0.6f : n; }

// the stereo place of a drum (the drummer's view: the hats on the left, the ride and the floor tom on the right)
float acPan(int model, float tune) {
    switch (model) {
    case 3: return fminf(0.5f, fmaxf(-0.5f, -0.08f * (tune + 3.0f)));   // a high tom left, the floor tom right
    case 4: case 5: case 6: return -0.38f;
    case 7: return 0.42f;
    case 8: return -0.28f;
    case 9: return 0.3f;
    case 10: return -0.2f;
    case 11: return 0.25f;
    case 1: case 2: return 0.04f;
    default: return 0.0f;
    }
}

void acAddMode(AcVoice *v, float hz, float a, float sec) {
    if (v->nm >= kAcModes || hz <= 0.0f || hz > (float)kSampleRate * 0.45f) return;
    const int i = v->nm++;
    v->minc[i] = hz / (float)kSampleRate; v->mamp[i] = a; v->mmul[i] = acDecayMul(sec);
    v->mph[i] = 0.0f;
}

inline bool acCymbal(uint8_t model) { return model == 7 || model == 8; }   // RIDE, CRASH
// (2026-12-22, the board: a hit's setup took up to 550 us on the audio task, 1.4 ms for a step's few hits: its ~14 KB of code and libm's
// expf / sinf cold in the flash's cache at each hit, twice a block's budget; with SERUM: "saccade" at 44.1 kHz) The new voice is made by
// acPrepare() on the thread that sends the hit (audioAcouHit(): the keys' task, loop()), into the hit's slot; the audio task only
// chokes, picks a voice and copies it (acTrigger()).
void acTrigger(const AcVoice &nv) {
    const uint8_t pad = nv.pad;
    const int model = nv.model;
    // the hats of one kit choke each other (a closed or a pedalled hat closes the open one)
    if (model == 4 || model == 6)
        for (AcVoice &c : g_ac) if (c.active && c.model == 5 && c.pad / 16 == pad / 16) { const float m = acDecayMul(0.03f); if (m < c.ampMul) c.ampMul = m; }
    // (2026-12-22, the owner: "que les RIDE / CRASH soit coupé uniquement par des éléments type hat, pour être réaliste") any hat of the
    // kit grabs its ride and crash (over 80 ms); nothing else cuts them: a new voice takes the oldest that is not a ride / crash (a
    // cymbal only when the 8 voices are all cymbals: the same pad's oldest first), and the load governor spares them (acCymbal())
    if (model == 4 || model == 5 || model == 6)
        for (AcVoice &c : g_ac) if (c.active && acCymbal(c.model) && c.pad / 16 == pad / 16) { const float m = acDecayMul(0.08f); if (m < c.ampMul) c.ampMul = m; }
    // (2026-12-22, "allège le son de DRUMS2 à 44,1 kHz") the same drum struck again: its previous voice fades over 40 ms (a cymbal or a
    // head is one object: a ride played in 8ths stacked a voice of several seconds per hit)
    {
        static float s_reMul = 0.0f; static uint32_t s_reSr = 0;
        if (s_reSr != (uint32_t)kSampleRate) { s_reSr = (uint32_t)kSampleRate; s_reMul = acDecayMul(0.04f); }
        for (AcVoice &c : g_ac) if (c.active && c.pad == pad) {
            if (s_reMul < c.ampMul || c.ampMul >= 1.0f) c.ampMul = s_reMul;
            for (int k = 0; k < c.nm; k++) if (s_reMul < c.mmul[k]) c.mmul[k] = s_reMul;
            if (s_reMul < c.wireMul) c.wireMul = s_reMul;
            c.burst = 0;
        }
    }
    AcVoice *v = nullptr;
    for (AcVoice &c : g_ac) if (!c.active) { v = &c; break; }
    if (!v) for (AcVoice &c : g_ac) if (!acCymbal(c.model) && (!v || c.age < v->age)) v = &c;
    if (!v) for (AcVoice &c : g_ac) if (c.pad == pad && (!v || c.age < v->age)) v = &c;
    if (!v) for (AcVoice &c : g_ac) if (!v || c.age < v->age) v = &c;
    *v = nv;
    v->age = ++g_acAge;
}
// The new voice (any thread: reads the pad's patch, writes only *v and the shared draw g_acRng)
void acPrepare(AcVoice *v, uint8_t pad, float vel, float tuneOfs, float decayMul) {
    const MachinePatch &p = g_acPads[pad];
    const int model = p.model % ACOU_MODELS;
    *v = AcVoice{};
    v->active = true; v->pad = pad; v->model = (uint8_t)model;
    v->rng = (g_acRng = g_acRng * 1664525u + 1013904223u) | 1;
    // each hit a little different: +-8 cents, +-1 dB, the strike's brightness
    const float hum = acNoise(v->rng);
    vel = fmaxf(0.0f, vel) * (1.0f + 0.11f * acNoise(v->rng));
    v->vel = vel;
    // (2026-12-22, the owner: "je veux que chaque percussions soient légèrement différentes") also the decay +-6 %, the strike's
    // brightness +-10 %, and below: where the stick lands (the upper modes' balance), the click, the strike's glide, a cymbal's phases
    const float dec = fminf(fmaxf(p.decay * decayMul * (1.0f + 0.06f * acNoise(v->rng)), 0.02f), 8.0f);
    const float hz0 = 440.0f * exp2f((p.tune + tuneOfs + 0.08f * hum) / 12.0f);
    const float bright = fminf(1.0f, p.tone * (0.55f + 0.45f * fminf(vel, 1.2f)) * (1.0f + 0.1f * acNoise(v->rng)));   // a soft hit is darker
    const float pan = acPan(model, p.tune);
    v->gl = cosf((pan + 1.0f) * 0.25f * 3.14159265f) * 1.4142f; v->gr = sinf((pan + 1.0f) * 0.25f * 3.14159265f) * 1.4142f;
    v->room = p.drive;
    v->level = p.level * 0.01f;
    v->amp = 1.0f; v->ampMul = 1.0f;
    switch (model) {
    case 0: {                                                      // KICK: the batter head's modes, the shell, the beater, the air
        // (2026-12-22, the owner: "les KICK [...] peu consistants": a 55 Hz sine almost alone, nothing a small speaker plays; now the
        // shell's and the head's upper modes louder and longer, the strike's pitch drop deeper, the head driven into harmonics below)
        const float f = hz0 * 0.142f;                              // 62 Hz at tune 0
        acAddMode(v, f, 1.0f, dec);
        acAddMode(v, f * 1.59f, 0.6f, dec * 0.6f);
        acAddMode(v, f * 2.14f, 0.45f, dec * 0.42f);
        acAddMode(v, f * 2.65f, 0.32f, dec * 0.3f);
        acAddMode(v, f * 3.6f, 0.25f, 0.08f + dec * 0.15f);         // the shell's knock
        acAddMode(v, f * 2.0f, 0.5f + 0.4f * p.punch, 0.09f);     // the beater's thump (the head pushed in, the first 100 ms)
        v->gl0 = 1.0f; v->glMul = acDecayMul(0.05f + 0.04f * (1.0f - p.punch)); v->glDepth = 0.6f + 1.4f * p.punch;
        v->ex = 1.0f; v->exMul = acDecayMul(0.006f + 0.008f * (1.0f - p.punch));
        v->click = 0.9f + 1.1f * p.punch;
        v->f1 = acSvfF(1200.0f + 3500.0f * bright); v->q1 = 1.1f;     // the beater's click
        v->f2 = acSvfF(110.0f + 60.0f * p.noise); v->q2 = 0.5f;       // the air through the port
        v->wire = p.noise; v->wireMul = acDecayMul(0.06f + 0.1f * p.noise);
        break;
    }
    case 1: {                                                      // SNARE: the head's modes, the stick, the wires
        const float f = hz0 * 0.43f;                               // ~190 Hz
        static const float kR[5] = {1.0f, 1.59f, 2.14f, 2.30f, 2.65f}, kA[5] = {1.0f, 0.55f, 0.35f, 0.3f, 0.2f};
        for (int k = 0; k < 5; k++) acAddMode(v, f * kR[k], kA[k], dec * (0.55f / (1.0f + 0.7f * k)));
        v->gl0 = 1.0f; v->glMul = acDecayMul(0.012f); v->glDepth = 0.06f + 0.1f * p.punch;
        v->ex = 1.0f; v->exMul = acDecayMul(0.006f + 0.006f * (1.0f - p.punch));
        v->click = 0.5f + 0.8f * p.punch;
        v->f1 = acSvfF(2500.0f + 6000.0f * bright); v->q1 = 0.8f;
        v->wire = 1.0f; v->wireMul = acDecayMul(dec * (0.6f + 0.8f * p.noise)); v->wireAmt = 0.25f + 1.3f * p.noise;
        v->f2 = acSvfF(2600.0f + 3600.0f * bright); v->q2 = 0.75f;    // the wires' band
        v->lpk = 1.0f - expf(-6.2832f * (5000.0f + 4000.0f * bright) / (float)kSampleRate);   // (their highs rolled off)
        v->f3 = acSvfF(1400.0f); v->q3 = 1.0f;                         // (their high-pass)
        break;
    }
    case 2: {                                                      // RIM: the stick across the rim, a woody knock and the head under it
        acAddMode(v, hz0 * 1.2f, 0.8f, 0.035f + 0.04f * dec);
        acAddMode(v, hz0 * 3.1f, 0.6f, 0.025f + 0.02f * dec);
        acAddMode(v, hz0 * 5.4f, 0.35f, 0.015f + 0.01f * dec);
        acAddMode(v, hz0 * 0.44f, 0.4f, 0.05f + 0.1f * dec);
        v->ex = 1.0f; v->exMul = acDecayMul(0.002f);
        v->click = 1.2f;
        v->f1 = acSvfF(3000.0f + 5000.0f * bright); v->q1 = 0.6f;
        break;
    }
    case 3: {                                                      // TOM: the head's modes gliding down from the strike's tension
        const float f = hz0 * 0.25f;                               // 110 Hz at tune 0
        static const float kR[4] = {1.0f, 1.59f, 2.14f, 2.65f}, kA[4] = {1.0f, 0.45f, 0.25f, 0.12f};
        for (int k = 0; k < 4; k++) acAddMode(v, f * kR[k], kA[k], dec / (1.0f + 0.9f * k));
        v->gl0 = 1.0f; v->glMul = acDecayMul(0.07f + 0.08f * (1.0f - p.punch)); v->glDepth = 0.08f + 0.22f * p.punch;
        v->ex = 1.0f; v->exMul = acDecayMul(0.005f + 0.01f * p.noise);
        v->click = 0.4f + 0.6f * p.punch;
        v->f1 = acSvfF(1500.0f + 4000.0f * bright); v->q1 = 0.8f;
        break;
    }
    case 4: case 5: case 6: case 7: case 8: {                      // the cymbals: their metal, their bands, their wash
        static const float kR[6] = {1.0f, 1.3420f, 1.2312f, 1.6532f, 1.9523f, 2.1523f};
        const float base = hz0 * (model == 7 ? 0.82f : model == 8 ? 0.7f : 0.95f);
        for (int k = 0; k < 6; k++) v->hinc[k] = base * kR[k] * (1.0f + 0.004f * acNoise(v->rng)) / (float)kSampleRate;
        const float b = 0.6f + 0.8f * bright;
        if (model == 6) {                                          // PED.HAT: the two plates closing, a chick
            v->f1 = acSvfF(900.0f + 500.0f * bright); v->q1 = 0.7f;
            v->f2 = acSvfF(6500.0f * b); v->q2 = 0.9f;
            v->amp = 1.0f; v->ampMul = acDecayMul(0.05f * decayMul + 0.02f);
        } else if (model == 4) {                                   // CL.HAT
            v->f2 = acSvfF(5600.0f * b); v->q2 = 0.7f;
            v->f3 = acSvfF(8400.0f * b); v->q3 = 0.8f;
            v->ampMul = acDecayMul(dec);
        } else if (model == 5) {                                   // OP.HAT: longer, the plates ringing against each other
            v->f2 = acSvfF(5200.0f * b); v->q2 = 0.6f;
            v->f3 = acSvfF(7800.0f * b); v->q3 = 0.7f;
            v->ampMul = acDecayMul(dec);
        } else if (model == 7) {                                   // RIDE: the ping (bell-like partials) over a quiet wash
            acAddMode(v, hz0 * 0.96f, 0.9f * (1.0f - 0.5f * p.noise), dec * 0.7f);
            acAddMode(v, hz0 * 2.31f, 0.6f, dec * 0.5f);
            acAddMode(v, hz0 * 3.67f, 0.4f, dec * 0.35f);
            acAddMode(v, hz0 * 5.13f, 0.25f, dec * 0.25f);
            v->f2 = acSvfF(3600.0f * b); v->q2 = 0.5f;
            v->f3 = acSvfF(6400.0f * b); v->q3 = 0.6f;
            v->ampMul = acDecayMul(dec);
        } else {                                                   // CRASH: swells in over a few ms, bright, its brightness falling
            v->atk = 0.25f; v->atkInc = 0.75f / (0.006f * (float)kSampleRate);
            v->f2 = acSvfF(3400.0f * b); v->q2 = 0.45f;
            v->f3 = acSvfF(6800.0f * b); v->q3 = 0.55f;
            v->ampMul = acDecayMul(dec);
        }
        v->ex = 1.0f; v->exMul = acDecayMul(0.003f);
        v->click = 0.3f + 0.5f * p.punch;
        v->wireAmt = p.noise;                                      // the wash's share
        v->lpk = 1.0f - expf(-6.2832f * (5000.0f + 5000.0f * bright) / (float)kSampleRate);
        break;
    }
    case 9: {                                                      // TAMB: jingles shaken, two bursts
        static const float kR[6] = {1.0f, 1.17f, 1.39f, 1.61f, 1.83f, 2.07f};
        for (int k = 0; k < 6; k++) v->hinc[k] = hz0 * 9.0f * kR[k] / (float)kSampleRate;
        v->f2 = acSvfF(5500.0f + 2500.0f * bright); v->q2 = 0.45f;
        v->burst = 2; v->burstT = 0;
        v->burstInv = 1.0f / (0.035f * (float)kSampleRate);
        v->lpk = 1.0f - expf(-6.2832f * (6000.0f + 3000.0f * bright) / (float)kSampleRate);   // (not piercing)
        v->ampMul = acDecayMul(dec);
        v->click = 0.4f + 0.5f * p.punch;
        break;
    }
    case 10: {                                                     // SHAKER: grains in a shell, a soft attack
        v->atk = 0.0f; v->atkInc = 1.0f / ((0.008f + 0.02f * (1.0f - p.punch)) * (float)kSampleRate);
        v->f2 = acSvfF(4500.0f + 4000.0f * bright); v->q2 = 0.4f;
        v->lpk = 1.0f - expf(-6.2832f * (6000.0f + 3000.0f * bright) / (float)kSampleRate);
        v->ampMul = acDecayMul(dec);
        break;
    }
    default: {                                                     // COWBELL: a struck bell of metal sheet
        acAddMode(v, hz0 * 1.28f, 1.0f, dec);
        acAddMode(v, hz0 * 1.92f, 0.7f, dec * 0.8f);
        acAddMode(v, hz0 * 3.4f, 0.25f, dec * 0.3f);
        acAddMode(v, hz0 * 4.6f, 0.12f, dec * 0.2f);
        v->ex = 1.0f; v->exMul = acDecayMul(0.002f);
        v->click = 0.8f;
        v->f1 = acSvfF(2500.0f + 3000.0f * bright); v->q1 = 0.6f;
        break;
    }
    }
    {   // each hit its own: the stick a little off centre (the upper modes +-18 %), the click +-15 %, the glide's depth +-15 %
        for (int k = 1; k < v->nm; k++) v->mamp[k] *= 1.0f + 0.18f * acNoise(v->rng);
        v->click *= 1.0f + 0.15f * acNoise(v->rng);
        v->glDepth *= 1.0f + 0.15f * acNoise(v->rng);
        for (int k = 0; k < 6; k++) v->hph[k] = acRand(v->rng);      // a cymbal does not start at the same point of its shimmer
    }
    if (model == 0 || model == 1 || model == 3) {                   // a modal drum lasts as its modes: its envelope only cuts the silence
        v->ampMul = 1.0f;
    } else if (model == 2 || model == 11) v->ampMul = acDecayMul(dec * 1.5f + 0.2f);
    // (2026-12-22, the owner: "allège le son de DRUMS2 à 44,1 kHz") above 30 kHz 4 modes at most: the weakest go, each weighed by its
    // level x its length (a / (1 - mul)); ECO keeps all (it costs ~3x less there)
    if ((float)kSampleRate > 30000.0f)
        while (v->nm > kAcModesHi) {
            int w = 0; float wv = 1e30f;
            for (int k = 0; k < v->nm; k++) { const float e = v->mamp[k] / fmaxf(1e-6f, 1.0f - v->mmul[k]); if (e < wv) { wv = e; w = k; } }
            const int l = --v->nm;
            v->mph[w] = v->mph[l]; v->minc[w] = v->minc[l]; v->mamp[w] = v->mamp[l]; v->mmul[w] = v->mmul[l];
        }
}

// (2026-12-22, the board: 5-7 voices took 0.70-0.83 of the block) Each voice is rendered over the whole block from a local copy, the
// model a constant (acBlock<M>: no switch a sample), no float division (the S3 has none), its faded modes dropped once a block.
inline float acSoft(float x, float b) {   // ~ x / (1 + 2b|x|) without a division: x - b x|x|, flat past its knee 1 / (2b)
    const float k = 0.5f / b;
    x = x > k ? k : (x < -k ? -k : x);
    return x - b * x * fabsf(x);
}
template <int M> __attribute__((always_inline)) inline float acRender(AcVoice &v, float &roomIn) {
    v.amp *= v.ampMul;
    if (v.atk < 1.0f) { v.atk += v.atkInc; if (v.atk > 1.0f) v.atk = 1.0f; }
    // the body's modes (a glide on their pitch from the strike's tension)
    float body = 0.0f, energy = 0.0f;
    float gmul = 1.0f;
    if (v.gl0 > 0.0005f) { v.gl0 *= v.glMul; gmul = 1.0f + v.glDepth * v.gl0; }
    for (int k = 0; k < v.nm; k++) {
        v.mph[k] += v.minc[k] * gmul; if (v.mph[k] >= 1.0f) v.mph[k] -= 1.0f;
        v.mamp[k] *= v.mmul[k];
        body += acSin(v.mph[k]) * v.mamp[k];
        energy += v.mamp[k];
    }
    // the exciter: a noise burst and a click (the first instants)
    float exc = 0.0f;
    if (v.ex > 0.0005f) {
        v.ex *= v.exMul;
        exc = acSvf(v.s1L, v.s1B, v.f1, v.q1, acNz(v.rng) * v.ex * v.click, 1);
    }
    float out = 0.0f;
    switch (M) {
    case 0: {
        float air = 0.0f;
        if (v.wire > 0.0005f) { v.wire *= v.wireMul; air = acSvf(v.s2L, v.s2B, v.f2, v.q2, acNz(v.rng), 0) * v.wire * 0.9f; }
        out = body * 2.2f + exc * 10.0f + air;
        out = acSoft(out, 0.45f);                                  // the head driven: its harmonics carry it on a small speaker
        break;
    }
    case 1: {
        // the wires buzz with the head: noise through their band, its level the head's energy (and their own ring)
        v.wire *= v.wireMul;
        v.energy += (fminf(energy, 1.5f) - v.energy) * 0.02f;
        const float n = acNz(v.rng);
        const float band = acSvf(v.s2L, v.s2B, v.f2, v.q2, n, 1);
        const float hp = acSvf(v.s3L, v.s3B, v.f3, v.q3, band, 2);
        v.lp += (hp - v.lp) * v.lpk;
        const float wires = v.lp * v.wireAmt * (0.35f * v.wire + 0.9f * v.energy) * 2.6f;
        out = body * 0.75f + exc * 1.2f + wires;
        out = acSoft(out, 0.21f);                                  // (the hit's transient a little rounded, as a miked snare)
        if (energy < 0.0006f && v.wire < 0.0006f) v.amp = 0.0f;
        break;
    }
    case 2: case 11: out = body + exc * 1.3f; break;
    case 3: out = body + exc * 5.0f; break;
    case 4: case 5: case 6: case 7: case 8: {
        float m = 0.0f;
        for (int k = 0; k < 6; k++) { v.hph[k] += v.hinc[k]; if (v.hph[k] >= 1.0f) v.hph[k] -= 1.0f; m += v.hph[k] < 0.5f ? 1.0f : -1.0f; }
        const float n = acNz(v.rng);
        const float src = m * (0.17f * (1.0f - 0.5f * v.wireAmt)) + n * (0.45f + 0.6f * v.wireAmt);
        float s;
        if (M == 6) {
            const float chick = acSvf(v.s1L, v.s1B, v.f1, v.q1, n * v.ex * 3.0f, 1);
            s = acSvf(v.s2L, v.s2B, v.f2, v.q2, src, 1) * 1.4f + chick;
        } else {
            const float b1 = acSvf(v.s2L, v.s2B, v.f2, v.q2, src, 1);
            const float b2 = acSvf(v.s3L, v.s3B, v.f3, v.q3, src, 1);
            s = b1 * 1.1f + b2 * 0.8f + exc * 0.6f;
        }
        // the highs rolled off, more as the level falls (a cymbal's highs die first)
        const float kk = v.lpk * (0.3f + 0.7f * fminf(1.0f, v.amp * 1.6f));
        v.lp += (s - v.lp) * kk;
        v.lp2 += (v.lp - v.lp2) * kk;
        out = v.lp2 * 1.25f + body;
        break;
    }
    case 9: {
        float e = 1.0f;
        if (v.burst > 0) {
            const int per = (int)(0.035f * (float)kSampleRate);
            int t = v.burstT; while (t >= per) t -= per;
            e = 1.0f - 0.85f * (float)t * v.burstInv;
            if (++v.burstT >= per * v.burst) v.burst = 0;
            v.amp = fmaxf(v.amp, 0.6f);
        }
        float m = 0.0f;
        for (int k = 0; k < 6; k++) { v.hph[k] += v.hinc[k]; if (v.hph[k] >= 1.0f) v.hph[k] -= 1.0f; m += v.hph[k] < 0.5f ? 1.0f : -1.0f; }
        out = acSvf(v.s2L, v.s2B, v.f2, v.q2, m * 0.12f * acRand(v.rng) + acNz(v.rng) * 0.6f, 1) * e * 2.2f;
        v.lp += (out - v.lp) * v.lpk; out = v.lp * 1.3f;
        break;
    }
    default: out = acSvf(v.s2L, v.s2B, v.f2, v.q2, acNz(v.rng), 1) * 1.8f; v.lp += (out - v.lp) * v.lpk; out = v.lp * 1.3f; break;
    }
    if (v.amp < 0.0004f || (v.nm && energy < 0.0004f && v.ex < 0.0004f && M != 1 && v.wire < 0.0004f && (M <= 3 || M == 11))) { v.active = false; return 0.0f; }
    // each model's make-up (the simulator, 2026-12-22: the kick near DRUMS's, the kit balanced as a miked kit); the kick redone the same day: its RMS ~1 dB over DRUMS's
    static const float kAcGain[ACOU_MODELS] = {2.7f, 0.95f, 1.5f, 1.25f, 1.1f, 0.9f, 1.1f, 0.6f, 0.85f, 0.55f, 0.9f, 1.0f};
    static const float kAcEco[ACOU_MODELS] = {1.0f, 1.1f, 1.0f, 1.0f, 2.0f, 3.2f, 1.2f, 1.15f, 1.5f, 3.6f, 2.2f, 1.0f};   // (16 kHz: what their bands lose above 7 kHz)
    out *= v.amp * v.atk * v.vel * v.level * kAcGain[M] * (g_acX2 ? kAcEco[M] : 1.0f);
    roomIn += out * v.room;
    return out;
}

template <int M> void acBlockT(AcVoice &g, float *sl, float *sr, float *rin, int n) {
    AcVoice v = g;
    for (int i = 0; i < n; i++) {
        float ri = 0.0f;
        const float o = acRender<M>(v, ri);
        if (!v.active) break;
        sl[i] += o * v.gl; sr[i] += o * v.gr; rin[i] += ri;
    }
    for (int k = 0; k < v.nm;) {   // the faded modes
        if (v.mamp[k] < 0.00002f) {
            const int l = --v.nm;
            v.mph[k] = v.mph[l]; v.minc[k] = v.minc[l]; v.mamp[k] = v.mamp[l]; v.mmul[k] = v.mmul[l];
        } else k++;
    }
    g = v;
}
void acBlock(AcVoice &v, float *sl, float *sr, float *rin, int n) {
    switch (v.model) {
    case 0: acBlockT<0>(v, sl, sr, rin, n); break;
    case 1: acBlockT<1>(v, sl, sr, rin, n); break;
    case 2: acBlockT<2>(v, sl, sr, rin, n); break;
    case 3: acBlockT<3>(v, sl, sr, rin, n); break;
    case 4: acBlockT<4>(v, sl, sr, rin, n); break;
    case 5: acBlockT<5>(v, sl, sr, rin, n); break;
    case 6: acBlockT<6>(v, sl, sr, rin, n); break;
    case 7: acBlockT<7>(v, sl, sr, rin, n); break;
    case 8: acBlockT<8>(v, sl, sr, rin, n); break;
    case 9: acBlockT<9>(v, sl, sr, rin, n); break;
    case 10: acBlockT<10>(v, sl, sr, rin, n); break;
    default: acBlockT<11>(v, sl, sr, rin, n); break;
    }
}

void acRoomEnsure() {   // the UI thread (audioAcouSetPad()): never the audio's
    if (g_acRoom) return;
    const size_t n = (size_t)kAcRoomLines * kAcRoomLen[kAcRoomLines - 1];
#ifdef GRVEP_FUSION_USE_PSRAM
    int16_t *b = static_cast<int16_t *>(heap_caps_malloc(n * sizeof(int16_t), MALLOC_CAP_SPIRAM));
#else
    int16_t *b = static_cast<int16_t *>(malloc(n * sizeof(int16_t)));
#endif
    if (!b) return;
    memset(b, 0, n * sizeof(int16_t));
    g_acRoom = b;
}

bool acousticRender(q15 *L, q15 *R, int n) {   // added into L / R
    g_acX2 = kSampleRate < 30000;
    if (!g_acPads) return false;   // (no pad set yet: no voice, no hit)
    for (;;) {
        AcHit &h = g_acHits[g_acHitR % kAcHitN];
        if (h.seq.load(std::memory_order_acquire) != g_acHitR + 1) break;
        if (h.pad < ACOU_PADS && h.vel < 0.0f) {   // a choke (audioAcouChoke(): decayMul = the fade in seconds)
            const float m = acDecayMul(h.decayMul);
            for (AcVoice &v : g_ac) if (v.active && v.pad == h.pad) {
                if (m < v.ampMul || v.ampMul >= 1.0f) v.ampMul = m;
                for (int k = 0; k < v.nm; k++) if (m < v.mmul[k]) v.mmul[k] = m;
                if (m < v.wireMul) v.wireMul = m;
            }
        } else if (h.pad < ACOU_PADS) acTrigger(g_acHitV[g_acHitR % kAcHitN]);
        g_acHitR++;
    }
    {   // the governor's cap
        int cap = g_acCap.load(std::memory_order_relaxed); if (cap < 2) cap = 2;
        for (;;) {
            int live = 0, w = -1; float wv = 1e9f;
            for (int i = 0; i < kAcVoices; i++) {
                const AcVoice &c = g_ac[i];
                if (!c.active || c.capFade) continue;
                live++;
                float x = c.amp * c.vel * c.level * (c.nm ? fminf(1.0f, 4.0f * c.mamp[0]) : 1.0f);
                if (acCymbal(c.model)) x += 1e6f;   // a ride / crash only when nothing else is left to fade

                if (x < wv) { wv = x; w = i; }
            }
            if (live <= cap || w < 0) break;
            AcVoice &c = g_ac[w];
            const float m = acDecayMul(0.015f);
            if (m < c.ampMul) c.ampMul = m;
            for (int k = 0; k < c.nm; k++) if (m < c.mmul[k]) c.mmul[k] = m;
            if (m < c.wireMul) c.wireMul = m;
            c.burst = 0; c.capFade = 1;
        }
    }
    int sounding = 0, live = 0;
    for (const AcVoice &v : g_ac) { sounding += v.active; live += v.active && !v.capFade; }
    g_acSounding.store((uint8_t)live, std::memory_order_relaxed);
    if (sounding) g_acRoomTail = (int)(0.6f * (float)kSampleRate / (float)n);
    else if (g_acRoomTail > 0) g_acRoomTail--;
    if (!sounding && g_acRoomTail <= 0) return false;
    int16_t *room = g_acRoom;
    // (2026-12-22, the owner: "allège le son de DRUMS2 à 44,1 kHz") above 30 kHz the room runs at half rate (its walls cut above ~5 kHz):
    // a step every 2 samples, its input the pair's mean, its output interpolated between steps; its lines' lengths at that rate
    const int rdiv = (float)kSampleRate > 30000.0f ? 2 : 1;
    const float rRate = (float)kSampleRate / (float)rdiv;
    if (room && g_acRoomSr != (uint32_t)kSampleRate) {   // the lines' lengths at this rate
        g_acRoomSr = (uint32_t)kSampleRate;
        for (int k = 0; k < kAcRoomLines; k++) { int L = (int)(kAcRoomLen[k] * rRate / 44100.0f); g_acRoomN[k] = L < 64 ? 64 : (L > kAcRoomLen[kAcRoomLines - 1] ? kAcRoomLen[kAcRoomLines - 1] : L); }
        memset(room, 0, sizeof(int16_t) * (size_t)kAcRoomLines * kAcRoomLen[kAcRoomLines - 1]);
        memset(g_acRoomLp, 0, sizeof g_acRoomLp);
        memset(g_acRoomY, 0, sizeof g_acRoomY);
        g_acRoomPos = 0;
    }
    const float lvl = 0.30f * 32767.0f * kMachineLevel * g_masterVolume;
    const float damp = 1.0f - expf(-6.2832f * 5200.0f / rRate);   // the walls' absorption above ~5 kHz
    constexpr float kFb = 0.62f;                                                 // a short room (~0.35 s)
    const int rl = kAcRoomLen[kAcRoomLines - 1];
    float bl[kAcBlockMax], br[kAcBlockMax], bri[kAcBlockMax];
    if (n > kAcBlockMax) n = kAcBlockMax;
    for (int i = 0; i < n; i++) { bl[i] = 0.0f; br[i] = 0.0f; bri[i] = 0.0f; }
    for (AcVoice &v : g_ac) if (v.active) acBlock(v, bl, br, bri, n);
    for (int i0 = 0; i0 < n; i0 += rdiv) {
        float yo[kAcRoomLines] = {}, yn[kAcRoomLines] = {};
        if (room) {
            float rin = bri[i0];
            if (rdiv == 2 && i0 + 1 < n) rin = 0.5f * (rin + bri[i0 + 1]);
            float y[kAcRoomLines];
            for (int k = 0; k < kAcRoomLines; k++) {
                int rp = g_acRoomPos - g_acRoomN[k]; if (rp < 0) rp += rl;
                const float d = (float)room[k * rl + rp] * (1.0f / 8192.0f);
                g_acRoomLp[k] += (d - g_acRoomLp[k]) * damp;
                y[k] = g_acRoomLp[k];
            }
            const float sum = (y[0] + y[1] + y[2] + y[3]) * 0.5f;   // a Householder mix: y - 2/N sum
            for (int k = 0; k < kAcRoomLines; k++) {
                float w = (y[k] - sum) * kFb + rin * (k & 1 ? -0.5f : 0.5f);
                w = w > 3.9f ? 3.9f : (w < -3.9f ? -3.9f : w);
                room[k * rl + g_acRoomPos] = (int16_t)(w * 8192.0f);
            }
            if (++g_acRoomPos >= rl) g_acRoomPos = 0;
            for (int k = 0; k < kAcRoomLines; k++) { yo[k] = g_acRoomY[k]; yn[k] = y[k]; g_acRoomY[k] = y[k]; }
        }
        for (int j = 0; j < rdiv && i0 + j < n; j++) {
            const int i = i0 + j;
            float sl = bl[i], sr = br[i];
            if (room) {
                // full rate: the step's own output; half rate: the first sample halfway from the last step, the second the step's
                const bool mid = rdiv == 2 && j == 0;
                const float y0 = mid ? 0.5f * (yo[0] + yn[0]) : yn[0], y1 = mid ? 0.5f * (yo[1] + yn[1]) : yn[1];
                const float y2 = mid ? 0.5f * (yo[2] + yn[2]) : yn[2], y3 = mid ? 0.5f * (yo[3] + yn[3]) : yn[3];
                sl += (y0 + y2) * 0.55f;
                sr += (y1 + y3) * 0.55f;
            }
            float a = sl * lvl + (float)L[i], b = sr * lvl + (float)R[i];
            a = a > 32767.0f ? 32767.0f : (a < -32768.0f ? -32768.0f : a);
            b = b > 32767.0f ? 32767.0f : (b < -32768.0f ? -32768.0f : b);
            L[i] = (q15)a; R[i] = (q15)b;
        }
    }
    return true;
}
}  // namespace

void audioAcouSetPad(uint8_t pad, const MachinePatch &p) {   // the UI thread
    if (pad >= ACOU_PADS) return;
    if (!g_acPads) {
#ifdef GRVEP_FUSION_USE_PSRAM
        MachinePatch *b = static_cast<MachinePatch *>(heap_caps_calloc(ACOU_PADS, sizeof(MachinePatch), MALLOC_CAP_SPIRAM));
#else
        MachinePatch *b = static_cast<MachinePatch *>(calloc(ACOU_PADS, sizeof(MachinePatch)));
#endif
        if (!b) return;
#ifdef GRVEP_FUSION_USE_PSRAM
        void *vv = heap_caps_calloc(1, sizeof(AcVoice) * (kAcVoices + kAcHitN), MALLOC_CAP_SPIRAM);   // (the voices, then the hits' prepared ones)
#else
        void *vv = calloc(1, sizeof(AcVoice) * (kAcVoices + kAcHitN));
#endif
        if (!vv) { free(b); return; }
        AcVoice *vs = static_cast<AcVoice *>(vv);
        for (int i = 0; i < kAcVoices + (int)kAcHitN; i++) new (&vs[i]) AcVoice();
        g_acV = reinterpret_cast<AcVoice (*)[kAcVoices]>(vs);
        g_acHitV = vs + kAcVoices;
        g_acPads = b;   // (a hit is posted only after its pad was set: the audio task sees it set; the voices are set before)
    }
    g_acPads[pad] = p;
    acRoomEnsure();
}
void audioAcouHit(uint8_t pad, float velocity, float tuneOfs, float decayMul) {
    if (pad >= ACOU_PADS) return;
    const uint32_t t = g_acHitW.fetch_add(1, std::memory_order_relaxed);
    AcHit &h = g_acHits[t % kAcHitN];
    h.pad = pad; h.vel = velocity; h.tune = tuneOfs; h.decayMul = decayMul;
    if (g_acHitV && g_acPads) acPrepare(&g_acHitV[t % kAcHitN], pad, velocity, tuneOfs, decayMul);   // (the voice made here, not on the audio task)
    else h.pad = 0xFF;   // (no pad set yet: nothing to play)
    h.seq.store(t + 1, std::memory_order_release);
}
void audioAcouChoke(uint8_t pad, float fadeMs) {
    if (pad >= ACOU_PADS) return;
    const uint32_t t = g_acHitW.fetch_add(1, std::memory_order_relaxed);
    AcHit &h = g_acHits[t % kAcHitN];
    h.pad = pad; h.vel = -1.0f; h.tune = 0.0f; h.decayMul = fadeMs * 0.001f;
    h.seq.store(t + 1, std::memory_order_release);
}
void audioAcouSetCap(int n) { g_acCap.store((uint8_t)(n < 2 ? 2 : n > kAcVoices ? kAcVoices : n), std::memory_order_relaxed); }
int audioAcouCap() { return g_acCap.load(std::memory_order_relaxed); }
int audioAcouMaxVoices() { return kAcVoices; }
int audioAcouSounding() { return g_acSounding.load(std::memory_order_relaxed); }

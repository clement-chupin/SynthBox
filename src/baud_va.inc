/* MODE_BAUD's Virtual Analog engine: GrvEP's own, written after Baud Girl's FM-1+VA manual (section 5, "Virtual Analog
 * Presets"; the firmware is closed), in the Felucca-Engines' engine_t form so felucca_host.c plays it like the six
 * others, with their DSP helpers (dsp.c: polyBLEP oscillators, Simper's trapezoidal SVF). Included by felucca_host.c
 * after the engines, never compiled alone.
 *
 * Oscillator: Waveform (Sine / Saw / Tri / Square); Super adds six copies around it and Detune spreads them (a
 * supersaw); Drift detunes each note a little (wilder in the top half, as the manual says); Sub a square an octave
 * down; Noise; PWM sweeps the Square's width. Filter: LP12 / LP24 (two SVFs) / BP / HP, Cutoff 20 Hz .. 20 kHz,
 * Resonance, its own envelope (Envelope = depth up to 6 octaves, Decay 5 ms .. 4 s, Shape = its curve), Velocity and
 * Key Tracking on the cutoff. Amplitude: the preset's DX7-style envelope (four rates and levels, operator 6's in the
 * FM-1's patch), Level (0.74 dB a step) and Velocity to Level. The engine's own envelope ends the voice (ownenv). */

static baud_preset_t va_pp[NPART];           /* each part's playing patch (the knobs edit its cut / res / fenv / fdec) */
#define va_p va_pp[g_pt]

typedef struct {
    uint32_t ph[7], sub, lph;                /* the copies, the sub, PWM's LFO */
    int32_t f[4];                            /* two SVF stages' integrators */
    int32_t nst, drift;                      /* noise state; the note's drift in cents */
    float eg, fe;                            /* amplitude envelope level (0..99), filter envelope (1 -> 0) */
    uint8_t stage;                           /* 1..3 L1 / L2 / L3, 4 release, 0 done */
    int32_t amp_prev;
} va_voice_t;
static va_voice_t *va_v;                     /* [NPART][NVOICE] (the part's: VA_V()), allocated by the host's fe_init() (PSRAM on the board) */

/* the supersaw's copies: pitch offsets (relative), the outer ones furthest */
static const int8_t VA_SPREAD[7] = {-100, -57, -18, 0, 18, 56, 100};

/* DX7-style rate 0..99: the full range (99 levels) in ~6 ms at 99, twice as long every ~6 rates (the DX7's own law: its
 * increment doubles every 4 "qrates", qrate = rate x 41 / 64): ~1.4 s at 50, ~6 min at 0. A rising segment (the attack)
 * is 4 x faster, as the DX7's attack curve. It was 30 s x 2^(-r / 5.5): 25 x too fast at the top, VA PLUCK fell 40 dB in
 * a few milliseconds behind a click. */
static float va_rate_ms(int r) { return 6.0f * exp2f((float)(99 - r) / 6.24f); }
static int32_t va_level_q15(float l)                                              /* EG level 0..99, 0.74 dB a step */
{
    if (l <= 0.5f) return 0;
    return (int32_t)(32767.0f * exp2f((l - 99.0f) * 0.74f / 6.0206f));
}

static void va_note_on(track_t *t, voice_t *v)
{
    va_voice_t *s = &va_v[(t - trk) * NVOICE + (v - t->v)];
    int k;
    for (k = 0; k < 7; k++) s->ph[k] = (uint32_t)(v->age * 2654435761u) * (uint32_t)(k + 1);   /* free-running copies */
    s->f[0] = s->f[1] = s->f[2] = s->f[3] = 0;
    if (!s->nst) s->nst = 0x2468ACE + (int32_t)v->age;
    {   /* Drift: a few cents in the first half, much more above (deliberately unusable at the top) */
        int32_t d = va_p.drift, r = (int32_t)(noise32(&s->nst) >> 22) - 512;   /* -512..511 */
        int32_t span = d <= 50 ? d / 8 : 6 + (d - 50) * (d - 50) / 25;          /* cents: 0..6, then up to ~106 */
        s->drift = r * span / 512;
    }
    s->eg = 0.0f;
    s->fe = 1.0f;
    s->stage = 1;
    s->amp_prev = 0;
}

static int va_done(track_t *t, voice_t *v) { return va_v[(t - trk) * NVOICE + (v - t->v)].stage == 0; }

/* one wave sample of phase ph (Q31-ish as dsp.c's oscillators) */
static inline int32_t va_wave(uint32_t ph, uint32_t inc, uint32_t pw)
{
    switch (va_p.wave) {
    case 1: return osc_sine(ph);
    case 3: return osc_tri(ph);
    case 4: return osc_pulse(ph, inc, pw);
    default: return osc_saw(ph, inc);
    }
}

static void va_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const vmod_t *m)
{
    va_voice_t *s = &va_v[(t - trk) * NVOICE + (v - t->v)];
    const float blk_ms = 1000.0f * (float)CTL / (float)FS;
    uint32_t inc[7], i;
    int32_t g_side, g_mid, amp0, amp1, k;
    /* ---- the amplitude envelope, once per block ---- */
    {
        float target = s->stage >= 1 && s->stage <= 3 ? (float)va_p.level[s->stage - 1] : (float)va_p.level[3];
        int r = s->stage >= 1 && s->stage <= 3 ? va_p.rate[s->stage - 1] : va_p.rate[3];
        float step = 99.0f * blk_ms / va_rate_ms(r) * (s->eg < target ? 4.0f : 1.0f);
        if (!v->gate && s->stage >= 1 && s->stage <= 3) s->stage = 4;   /* key released: the fourth rate to L4 */
        if (s->eg < target) { s->eg += step; if (s->eg >= target) { s->eg = target; if (s->stage < 3) s->stage++; } }
        else if (s->eg > target) { s->eg -= step; if (s->eg <= target) { s->eg = target; if (s->stage < 3) s->stage++; } }
        else if (s->stage < 3) s->stage++;
        if (s->stage == 4 && s->eg <= (float)va_p.level[3] + 0.5f) s->stage = 0;
    }
    amp0 = s->amp_prev;
    {
        /* the attack rises in amplitude (a dB-linear rise stays inaudible most of its time), the rest moves in dB */
        int32_t a = s->stage == 1 && va_p.level[0]
                        ? (int32_t)((float)va_level_q15((float)va_p.level[0]) * s->eg / (float)va_p.level[0])
                        : va_level_q15(s->eg);
        a = mulq15(a, va_level_q15((float)va_p.out));
        if (va_p.vsens) {                                               /* Velocity to Level: 0 flat .. 7 widest */
            int32_t lo = 32767 - va_p.vsens * 32767 / 8;
            a = mulq15(a, lo + (32767 - lo) * v->vel / 127);
        }
        amp1 = s->stage ? a : 0;
        if ((g_killP[t - trk] >> (v - t->v)) & 1) amp1 = 0;   /* GrvEP: over the part's voice cap, faded out this block */
    }
    s->amp_prev = amp1;
    /* ---- pitch: the copies' increments ---- */
    {
        int32_t det = va_p.super ? va_p.detune : 0;
        int32_t cents = det * det * 70 / 10000;                           /* the outer copies: up to +-70 cents */
        for (k = 0; k < 7; k++)
            inc[k] = cents_inc(m->pitch16, s->drift + VA_SPREAD[k] * cents / 100, m->fine);
    }
    g_side = va_p.super * 9000 / 100;                                     /* Q15: the six copies */
    g_mid = 32767 - va_p.super * 9000 / 100;
    /* ---- the filter for this block ---- */
    tsvf_t flt;
    int32_t ftype = va_p.type, fk = 0, on = va_p.cut >= 0;
    if (on) {
        /* Cutoff 0..100 = 20 Hz .. 20 kHz; SVF_G's index is 30 Hz .. 16 kHz over 0..127 (14.02 steps an octave) */
        float oct = log2f(20.0f / 30.0f) + (float)va_p.cut * (log2f(1000.0f) / 100.0f);
        float fe = s->fe;
        if (va_p.shape != 50) fe = powf(fe, 0.5f + (float)va_p.shape / 50.0f);   /* Shape: 0 slow fall .. 100 snappy */
        oct += (float)va_p.fenv * 0.06f * fe;                                    /* Envelope: up to 6 octaves */
        oct += (float)va_p.vel * 0.03f * (float)v->vel / 127.0f;                  /* Velocity: up to 3 octaves */
        oct += (float)va_p.ktr / 100.0f * (float)(v->note - 60) / 12.0f;          /* Key Tracking */
        tsvf_coef(&flt, (int32_t)(oct * 14.02f * 256.0f), va_p.res * 127 / 100);
        fk = ANALOG_K(va_p.res * 127 / 100);
        s->fe *= expf(-blk_ms / (5.0f * exp2f((float)va_p.fdec * 0.0966f)));    /* Decay: 5 ms .. 4 s */
    }
    {
        uint32_t pw = 0x80000000u;
        if (va_p.wave == 4 && va_p.pwm) {                                       /* PWM: a 0.7 Hz sweep of the width, +-25 % */
            int32_t off = (sine_i(s->lph) / 2) * va_p.pwm / 100;                  /* -16383..16383 */
            pw += (uint32_t)(off * 65536);
            s->lph += (uint32_t)(0.7 * CTL / FS * 4294967296.0);
        }
        for (i = 0; i < n; i++) {
            int32_t x = mulq15(va_wave(s->ph[3], inc[3], pw), g_mid);
            if (g_side) {
                int32_t side = 0;
                for (k = 0; k < 7; k++) if (k != 3) side += va_wave(s->ph[k], inc[k], pw);
                x += mulq15(side / 3, g_side);
            }
            for (k = 0; k < 7; k++) s->ph[k] += inc[k];
            if (va_p.sub) { x += mulq15(osc_pulse(s->sub, inc[3] >> 1, 0x80000000u), va_p.sub * 327); s->sub += inc[3] >> 1; }
            if (va_p.noise) x += mulq15((int32_t)(noise32(&s->nst) >> 17) - 16384, va_p.noise * 200);
            if (on) {
                int32_t y = analog_tap(&flt, fk, x >> 1, &s->f[0], &s->f[1], ftype == 2 ? 1u : ftype == 3 ? 2u : 0u);
                if (ftype == 1) y = tsvf_lp(&flt, y, &s->f[2], &s->f[3]);
                x = soft_knee(y, 16000) * 2;
            }
            {
                int32_t a = amp0 + (((amp1 - amp0) * (int32_t)i) >> 5);
                out[i] += mulq15(mulq15(x, a), VOICE_FS) * 2;   /* x peaks near half scale, as the engines' (<< 1) */
            }
        }
    }
}

static const engine_t ENG_VA = {
    .name = "VA",
    .page_title = {"OSC", "FLT"},
    .edit = {
        {"CUT", F_PCT, 0, 100, 100, 0, 0},
        {"RES", F_PCT, 0, 100, 0, 0, 0},
        {"ENV", F_PCT, 0, 100, 0, 0, 0},
        {"DCY", F_PCT, 0, 100, 40, 0, 0},
        {"SUP", F_PCT, 0, 100, 0, 0, 0},
        {"DTN", F_PCT, 0, 100, 50, 0, 0},
        {"DRF", F_PCT, 0, 100, 0, 0, 0},
        {"SUB", F_PCT, 0, 100, 0, 0, 0},
    },
    .presets = 0,
    .npresets = 0,
    .note_on = va_note_on,
    .render = va_render,
    .ownenv = 1,
    .done = va_done,
};

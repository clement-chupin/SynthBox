/* GrvEP's host for the Felucca-Engines (felucca/, MIT, (C) 2026 Leo Kuroshita, Hügelton Instruments) and for MODE_BAUD's
 * VA engine (baud_va.c). See felucca_host.h. The engines are built as one translation unit with their host, in the
 * order felucca/src/felucca_engine.h asks for; their files are vendored unchanged (felucca/README.md).
 *
 * What a host provides and the engines leave to it, done here GrvEP's own way after Felucca's behaviour (its firmware
 * is GPL-3.0 and is not copied): the voice allocator (poly: a free voice, else the oldest released, else the oldest;
 * mono: one voice that slides to a new key while one is held or still ringing, back to the previous key on release), the ADSR (times
 * 1 ms .. 10 s over 0..127 as Felucca's tables: attack linear, decay / release exponential to ~99 % in the time,
 * sustain 0..127), the per-voice modulation (amplitude = ADSR x velocity, the filter envelope = ADSR x the preset's
 * fenv / 128 on the cutoff, an accent above velocity 110 opening it a little more, glide a ~35 ms constant-time slide). */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include "esp_heap_caps.h"
#endif

#define NVOICE 8
#define NPART 2   /* FM1 and FM2 (2026-11-27, the owner: "plusieurs FM1 dans master [...] différents instruments") */
#include "felucca_host.h"
#ifdef FE_RATE_ECO   /* ECO (src/felucca_host_eco.c): 16 kHz since 2026-12-20 (32 kHz from 2026-12-07): the generator at --fs 16000 (the engines' rate constants with it) */
#include "../felucca/src/fe_tables_16k.h"
#else
#include "../felucca/src/fe_tables.h"
#endif
#include "../felucca/src/felucca_engine.h"

enum { P_ATK, P_DEC, P_SUS, P_REL, P_FTYPE, P_FENV, P_MONO, P_E0, P_E1, P_E2, P_E3, P_E4, P_E5, P_E6, P_E7, P_COUNT };
typedef struct track { int16_t p[P_COUNT]; voice_t v[NVOICE]; } track_t;
/* The host's own state is allocated by fe_init(), in internal RAM on the board (PSRAM if there is none: fe_alloc()). WHEEL only uses trk as `t - trk`, which a pointer keeps. */
static track_t *trk;
/* The part the next fe_* call acts on (fe_part(), the audio thread): each part has its own instrument, voices, keys
 * held, slide and joystick. The per-part globals below keep their single-part names through these macros. */
static __thread int g_pt = 0;   /* GrvEP 2026-12-07: per thread: the audio task and audio2 (the second core) render a part each at once */
/* The voices a part may sound (2026-12-07, the owner: "certains instruments de FM1 crash quand on joue plusieurs notes en même temps"):
 * a chord of 8 on the heaviest instruments (VA's supersaw...) took the board's audio core past its block (load 1.1..1.6). The audio
 * side lowers the cap while the render is over budget (audio_engine.cpp, feVoiceGovern()) and raises it back when there is room; a
 * voice above it fades out over one block (g_killP) and a new note takes the oldest voice instead of a free one. */
static uint8_t g_capP[NPART] = {NVOICE, NVOICE};
static uint8_t g_killP[NPART];                      /* bit i: voice i fades out in its next block, then stops */

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "../felucca/src/dsp.c"
#include "../felucca/src/eng_analog.c"
#include "../felucca/src/eng_lofi.c"
#include "../felucca/src/eng_trio.c"
#include "../felucca/src/eng_wheel.c"
#include "../felucca/src/eng_noise.c"
#include "../felucca/src/eng_phase.c"
#include "baud_presets.h"
#include "baud_va.inc"   /* (not .c: every .c file in src/ is a translation unit of its own on the board) */
#include "fm1_bank.inc"
#include "fm1_gain.inc"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

static const engine_t *const ENGS[] = {&ENG_ANALOG, &ENG_LOFI, &ENG_TRIO, &ENG_WHEEL, &ENG_NOISE, &ENG_PHASE, &ENG_VA};
#define NENG ((int)NELEM(ENGS))

static int g_engP[NPART];                 /* the playing engine */
#define g_eng g_engP[g_pt]
static uint32_t g_age = 0;
static uint32_t *g_atk, *g_exp;           /* [128] each: the ADSR's attack step (Q24 a block), decay / release coefficient (Q16) */
static uint8_t g_heldP[NPART][16], g_nheldP[NPART];   /* MONO: the keys held, newest last */
#define g_held g_heldP[g_pt]
#define g_nheld g_nheldP[g_pt]
static volatile int32_t g_joyBendP[NPART], g_joyCutP[NPART];   /* the joystick (fe_set_joy), read by the audio thread */
#define g_joyBend g_joyBendP[g_pt]
#define g_joyCut g_joyCutP[g_pt]
static uint8_t g_slidP[NPART];            /* MONO: the sounding note was reached by a slide (the next one starts anew) */
#define g_slid g_slidP[g_pt]
static uint8_t g_fholdP[NPART];           /* the filter keeps its envelope's peak while a note is held (ACID, fm1_bank.inc) */
#define g_fhold g_fholdP[g_pt]
static int32_t g_last_ampP[NPART][NVOICE];
#define g_last_amp g_last_ampP[g_pt]

/* ---------------------------------------------------------------- names --- */
const char *fe_engine_name(int e) { return e >= 0 && e < NENG ? ENGS[e]->name : ""; }
int fe_inst_count(void) { return FM1_COUNT; }
float fe_inst_gain(int i) { return i >= 0 && i < FM1_COUNT ? FM1_GAIN[i] / 100.0f : 1.0f; }
const char *fe_inst_name(int i) { return i >= 0 && i < FM1_COUNT ? FM1_BANK[i].name : ""; }
int fe_inst_mono(int i)
{
    const fm1_inst_t *in;
    if (i < 0 || i >= FM1_COUNT) return 0;
    in = &FM1_BANK[i];
    if (in->mono >= 0) return in->mono;
    return in->eng == FE_ENG_VA ? in->vp->mono : in->fp->mono;
}
int fe_inst_cat(int i) { return i >= 0 && i < FM1_COUNT ? FM1_BANK[i].cat : 0; }
int fe_inst_engine(int i) { return i >= 0 && i < FM1_COUNT ? FM1_BANK[i].eng : 0; }
int fe_cat_count(void) { return CAT_COUNT; }
const char *fe_cat_name(int c) { return c >= 0 && c < CAT_COUNT ? FM1_CAT[c] : ""; }

/* a knob's parameter: Felucca's engine_t.knob (an index in t->p: P_E0.., P_ATK or P_REL); VA: Cutoff, Resonance,
 * Filter Env, Filter Decay (its edit[0..3]) */
static const char *knob_label_of(int e, int idx)
{
    if (idx >= P_E0 && idx <= P_E7) return ENGS[e]->edit[idx - P_E0].label;
    return idx == P_ATK ? "ATK" : idx == P_DEC ? "DEC" : idx == P_SUS ? "SUS" : idx == P_REL ? "REL" : "-";
}
const char *fe_knob_label(int e, int k)
{
    if (e < 0 || e >= NENG || k < 0 || k > 3) return "-";
    if (e == FE_ENG_VA) return ENG_VA.edit[k].label;
    return knob_label_of(e, ENGS[e]->knob[k]);
}
void fe_knob_range(int e, int k, int *mn, int *mx)
{
    *mn = 0; *mx = 127;
    if (e < 0 || e >= NENG || k < 0 || k > 3) return;
    if (e == FE_ENG_VA) { *mn = ENG_VA.edit[k].min; *mx = ENG_VA.edit[k].max; return; }
    int idx = ENGS[e]->knob[k];
    if (idx >= P_E0 && idx <= P_E7) { *mn = ENGS[e]->edit[idx - P_E0].min; *mx = ENGS[e]->edit[idx - P_E0].max; }
}

/* ------------------------------------------------------------ the state --- */
static void *fe_alloc(size_t n)
{
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    /* internal RAM first since 2026-12-07 (~5 KB: the voices, the VA's, the envelope tables): read and written by every voice of
     * every sample, in PSRAM they made the voices slower, and twice slower again with two cores rendering them (the PSRAM and its
     * cache are shared) */
    void *p = heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!p) p = heap_caps_malloc(n, MALLOC_CAP_SPIRAM);
#else
    void *p = malloc(n);
#endif
    if (p) memset(p, 0, n);
    return p;
}

void fe_init(void)
{
    int v;
    if (trk) return;
    trk = (track_t *)fe_alloc(sizeof(track_t) * NPART);
    va_v = (va_voice_t *)fe_alloc(sizeof(va_voice_t) * NVOICE * NPART);
    g_atk = (uint32_t *)fe_alloc(sizeof(uint32_t) * 256);
    if (!trk || !va_v || !g_atk) { free(trk); free(va_v); free(g_atk); trk = 0; va_v = 0; g_atk = 0; return; }
    g_exp = g_atk + 128;
    for (v = 0; v < 128; v++) {
        double ms = pow(10000.0, v / 127.0), tau = ms / 1000.0 / 4.6;
        double step = (double)(1 << 24) * CTL / (ms * FS / 1000.0);
        double k = 65536.0 * (1.0 - exp(-(double)CTL / (tau * FS)));
        g_atk[v] = step < 1.0 ? 1u : (uint32_t)step;
        g_exp[v] = k < 1.0 ? 1u : k > 65535.0 ? 65535u : (uint32_t)k;
    }
    for (g_pt = NPART - 1; g_pt >= 0; g_pt--) fe_load_inst(0);
    g_pt = 0;
}

void fe_part(int p) { g_pt = p < 0 ? 0 : p >= NPART ? NPART - 1 : p; }

static void voices_clear(void)
{
    memset(trk[g_pt].v, 0, sizeof trk[g_pt].v);
    memset(g_last_amp, 0, sizeof g_last_amp);
    memset(&drw_t[g_pt], 0, sizeof drw_t[g_pt]);     /* WHEEL's own per-part / per-voice state */
    memset(drw_v[g_pt], 0, sizeof drw_v[g_pt]);
    memset(va_v + g_pt * NVOICE, 0, sizeof(va_voice_t) * NVOICE);
    g_nheld = 0;
    g_slid = 0;
}

/* A held load (OMNI's chords, the owner 2026-11-16: "je veux que l'instrument soit continu ... en accord avec ce que doit
 * être un omnicorde"): polyphonic, and the note stays at its level while held — the ADSR's sustain at full (Felucca's
 * engines), the VA's envelope held at its attack level (its L2 = L3 = L1). */
static int g_hold = 0;
void fe_load_inst_hold(int i, int hold)
{
    g_hold = hold;
    fe_load_inst(i);
    g_hold = 0;
}

void fe_load_inst(int i)
{
    track_t *t = &trk[g_pt];
    const fm1_inst_t *in;
    int k;
    if (!trk || i < 0 || i >= FM1_COUNT) return;
    in = &FM1_BANK[i];
    voices_clear();
    g_eng = in->eng;
    memset(t->p, 0, sizeof t->p);
    if (in->eng == FE_ENG_VA) {
        va_p = *in->vp;
        if (in->mono >= 0) va_p.mono = (uint8_t)in->mono;
        t->p[P_MONO] = va_p.mono;
        if (g_hold) { va_p.mono = 0; t->p[P_MONO] = 0; va_p.level[1] = va_p.level[2] = va_p.level[0]; }
        return;
    }
    {
        const preset_t *pr = in->fp;
        for (k = 0; k < 8; k++) t->p[P_E0 + k] = pr->e[k];
        t->p[P_ATK] = pr->env[0];
        t->p[P_DEC] = pr->env[1];
        t->p[P_SUS] = pr->env[2];
        t->p[P_REL] = pr->env[3];
        t->p[P_FENV] = pr->fenv;
        t->p[P_MONO] = in->mono >= 0 ? in->mono : pr->mono;
        t->p[P_FTYPE] = 0;                           /* the presets do not set it: low-pass */
        g_fhold = pr == &GX_ANALOG[GX_ANALOG_ACID];
        if (g_hold) { t->p[P_SUS] = 127; t->p[P_MONO] = 0; }
    }
}

/* Instrument i's own value of knob k, without loading it (the UI's knobs start from it: no jump at the first turn). */
int fe_inst_knob(int i, int k)
{
    const fm1_inst_t *in;
    int idx;
    if (i < 0 || i >= FM1_COUNT || k < 0 || k > 3) return 0;
    in = &FM1_BANK[i];
    if (in->eng == FE_ENG_VA) {
        switch (k) {
        case 0: return in->vp->cut < 0 ? 100 : in->vp->cut;
        case 1: return in->vp->res;
        case 2: return in->vp->fenv;
        default: return in->vp->fdec;
        }
    }
    idx = ENGS[in->eng]->knob[k];
    if (idx >= P_E0 && idx < P_E0 + 8) return in->fp->e[idx - P_E0];
    switch (idx) {
    case P_ATK: return in->fp->env[0];
    case P_DEC: return in->fp->env[1];
    case P_SUS: return in->fp->env[2];
    case P_REL: return in->fp->env[3];
    case P_FENV: return in->fp->fenv;
    case P_MONO: return in->mono >= 0 ? in->mono : in->fp->mono;
    default: return 0;
    }
}

int fe_knob_get(int k)
{
    if (!trk || k < 0 || k > 3) return 0;
    if (g_eng == FE_ENG_VA) {
        switch (k) {
        case 0: return va_p.cut < 0 ? 100 : va_p.cut;
        case 1: return va_p.res;
        case 2: return va_p.fenv;
        default: return va_p.fdec;
        }
    }
    return trk[g_pt].p[ENGS[g_eng]->knob[k]];
}

void fe_knob_set(int k, int v)
{
    int mn, mx;
    if (!trk || k < 0 || k > 3) return;
    fe_knob_range(g_eng, k, &mn, &mx);
    v = v < mn ? mn : v > mx ? mx : v;
    if (g_eng == FE_ENG_VA) {
        switch (k) {
        case 0: va_p.cut = (int8_t)v; break;         /* (a knob turned on a preset with the filter Off switches it on) */
        case 1: va_p.res = (uint8_t)v; break;
        case 2: va_p.fenv = (uint8_t)v; break;
        default: va_p.fdec = (uint8_t)v; break;
        }
        return;
    }
    trk[g_pt].p[ENGS[g_eng]->knob[k]] = (int16_t)v;
}

/* ------------------------------------------------------------ the voices --- */
static void voice_start(voice_t *v, uint8_t note, uint8_t vel)
{
    const engine_t *e = ENGS[g_eng];
    int sounding = v->active && v->stage != 0;
    uint32_t ph0 = v->ph[0], ph1 = v->ph[1], ph2 = v->ph[2];
    int32_t s[8];
    memcpy(s, v->s, sizeof s);
    v->note = note;
    v->vel = vel;
    v->mvel = vel;
    v->gate = 1;
    v->active = 1;
    v->stage = 1;
    v->age = ++g_age;
    v->pitch16 = v->pitch_cur = (int32_t)note * 16;
    v->gstep = 0;
    v->fine = 0;
    if (!sounding) v->env = v->env_out = 0;
    e->note_on(&trk[g_pt], v);
    if (sounding) {                                  /* a retrigger keeps the phases and the engine's keep slots */
        uint32_t k;
        v->ph[0] = ph0; v->ph[1] = ph1; v->ph[2] = ph2;
        for (k = 0; k < 8u; k++)
            if (k != 2u && k != 3u && (e->keep >> k & 1u)) v->s[k] = s[k];
    }
}

void fe_note_on(uint8_t note, uint8_t vel)
{
    track_t *t = &trk[g_pt];
    voice_t *v = 0;
    int i;
    if (!trk) return;
    if (t->p[P_MONO]) {
        voice_t *m = &t->v[0];
        if (g_nheld < sizeof g_held) g_held[g_nheld++] = note;
        /* One slide per pair of notes, a 303's: A then B slides A into B, a C after it is a new note (the owner,
         * 2026-11-17: "on joue la note A qui slide sur B, et C est une nouvelle note"). */
        if (m->active && m->stage && !g_slid) {
            g_slid = 1;
            if (m->gate) { m->note = note; m->pitch16 = (int32_t)note * 16; return; }   /* legato: slide */
            {                                        /* the last note still ringing (released): retrigger, gliding from it */
                const int32_t from = m->pitch_cur;
                voice_start(m, note, vel);
                m->pitch_cur = from;
                return;
            }
        }
        g_slid = 0;
        voice_start(m, note, vel);
        return;
    }
    for (i = 0; i < NVOICE && !v; i++) if (t->v[i].active && t->v[i].note == note) v = &t->v[i];   /* the same key again */
    if (!v && fe_voices_active() >= g_capP[g_pt]) {   /* at the cap: the oldest released, else the oldest (not a free one) */
        for (i = 0; i < NVOICE; i++) if (t->v[i].active && !t->v[i].gate && (!v || t->v[i].age < v->age)) v = &t->v[i];
        if (!v) for (i = 0; i < NVOICE; i++) if (t->v[i].active && (!v || t->v[i].age < v->age)) v = &t->v[i];
    }
    for (i = 0; i < NVOICE && !v; i++) if (!t->v[i].active) v = &t->v[i];
    if (!v) {                                        /* the oldest released, else the oldest */
        for (i = 0; i < NVOICE; i++) if (!t->v[i].gate && (!v || t->v[i].age < v->age)) v = &t->v[i];
        if (!v) for (i = 0; i < NVOICE; i++) if (!v || t->v[i].age < v->age) v = &t->v[i];
    }
    g_killP[g_pt] &= (uint8_t)~(1u << (v - t->v));
    voice_start(v, note, vel);
}

int fe_voices_active(void)
{
    int i, n = 0;
    if (!trk) return 0;
    for (i = 0; i < NVOICE; i++) n += trk[g_pt].v[i].active && !((g_killP[g_pt] >> i) & 1);
    return n;
}
int fe_voice_cap(void) { return g_capP[g_pt]; }
int fe_voice_cap_of(int p) { return g_capP[p < 0 ? 0 : p >= NPART ? NPART - 1 : p]; }
_Static_assert(NVOICE == FE_NVOICE, "felucca_host.h's FE_NVOICE");
void fe_set_voice_cap(int n)
{
    track_t *t = &trk[g_pt];
    int i, over;
    if (!trk) return;
    g_capP[g_pt] = (uint8_t)(n < 1 ? 1 : n > NVOICE ? NVOICE : n);
    for (over = fe_voices_active() - g_capP[g_pt]; over > 0; over--) {   /* the oldest above the cap: released first, then held */
        voice_t *v = 0;
        for (i = 0; i < NVOICE; i++) if (t->v[i].active && !((g_killP[g_pt] >> i) & 1) && !t->v[i].gate && (!v || t->v[i].age < v->age)) v = &t->v[i];
        if (!v) for (i = 0; i < NVOICE; i++) if (t->v[i].active && !((g_killP[g_pt] >> i) & 1) && (!v || t->v[i].age < v->age)) v = &t->v[i];
        if (!v) break;
        g_killP[g_pt] |= (uint8_t)(1u << (v - t->v));
    }
}

static void voice_release(voice_t *v)
{
    v->gate = 0;
    if (v->stage == 1 || v->stage == 2) v->stage = 3;
}

void fe_note_off(uint8_t note)
{
    track_t *t = &trk[g_pt];
    int i, j;
    if (!trk) return;
    if (t->p[P_MONO]) {
        voice_t *m = &t->v[0];
        for (i = 0; i < g_nheld; i++)
            if (g_held[i] == note) { for (j = i + 1; j < g_nheld; j++) g_held[j - 1] = g_held[j]; g_nheld--; break; }
        if (!m->active || m->note != note) return;
        if (g_nheld) {                               /* back to the key still held, gliding */
            m->note = g_held[g_nheld - 1]; m->pitch16 = (int32_t)m->note * 16;
            /* and the next key slides again (2026-12-15, the owner: "si je fais 1 maintenue et 2 2 2 tapoté, on maintienne la note 1
             * avec des glide sur la note 2"): back on a held note, its pair is over; A B C all held keep the rule (C a new note) */
            g_slid = 0;
        }
        else voice_release(m);
        return;
    }
    for (i = 0; i < NVOICE; i++) if (t->v[i].active && t->v[i].gate && t->v[i].note == note) voice_release(&t->v[i]);
}

void fe_all_off(void) { if (trk) voices_clear(); }
void fe_set_joy(int bend16, int cut) { g_joyBend = bend16; g_joyCut = cut; }

/* Felucca's ADSR, once per block: Q24, returned Q15 */
static int32_t env_tick(track_t *t, voice_t *v)
{
    int32_t sus = (int32_t)t->p[P_SUS] << 17;
    switch (v->stage) {
    case 1:
        v->env += (int32_t)g_atk[t->p[P_ATK] & 127];
        if (v->env >= (1 << 24)) { v->env = 1 << 24; v->stage = 2; }
        break;
    case 2:
        v->env += mulq16(sus - v->env, g_exp[t->p[P_DEC] & 127]);
        break;
    case 3:
        v->env -= mulq16(v->env, g_exp[t->p[P_REL] & 127]);
        if (v->env < (1 << 12)) { v->env = 0; v->stage = 0; v->active = 0; }
        break;
    default:
        v->env = 0;
        break;
    }
    return v->env >> 9;
}

/* The render in three steps (2026-12-07): the part's block work, its voices, its post. The voices of a part can be rendered by two
 * cores at once, each a mask of them into its own out (each voice touches only its own state; the stop of a voice over the cap is
 * returned in *stopped, cleared from g_killP by fe_render_stopped() once both are done). fe_render() is the three in turn. */
uint32_t fe_active_mask(void)
{
    uint32_t m = 0;
    int i;
    if (!trk) return 0;
    for (i = 0; i < NVOICE; i++) if (trk[g_pt].v[i].active) m |= 1u << i;
    return m;
}
void fe_render_begin(void)
{
    const engine_t *e = ENGS[g_eng];
    if (trk && e->block) e->block(&trk[g_pt]);
}
int fe_render_voices(int32_t *out, uint32_t mask, uint32_t *stopped)
{
    track_t *t = &trk[g_pt];
    const engine_t *e = ENGS[g_eng];
    int i, nr = 0;
    uint32_t kd = 0;
    if (!trk) return 0;
    for (i = 0; i < NVOICE; i++) {
        voice_t *v = &t->v[i];
        vmod_t m;
        int32_t env;
        if (!((mask >> i) & 1u) || !v->active) continue;
        if (e->ownenv) {                             /* the engine's own envelope (VA): done() once its release has faded */
            if (e->done(t, v)) { v->active = 0; v->stage = 0; v->gate = 0; continue; }
            env = 32767;
        } else {
            env = env_tick(t, v);
            if (e->amp) env = e->amp(t, v, env);
            if (!v->active) continue;
        }
        memset(&m, 0, sizeof m);
        m.envq15 = e->ownenv ? 0 : env;
        if (g_fhold && !e->ownenv) {                 /* the filter at the envelope's peak while held, falling with the release */
            static int32_t pk[NPART][NVOICE];
            int32_t *p = &pk[g_pt][i];
            if (v->stage == 1) *p = env;
            else if (v->stage == 2) { if (env > *p) *p = env; }
            else *p -= (int32_t)(((int64_t)*p * g_exp[t->p[P_REL] & 127]) >> 16);
            m.envq15 = *p;
        }
        m.amp1 = e->ownenv ? env : mulq15(env, v->vel * 258);
        if ((g_killP[g_pt] >> i) & 1) m.amp1 = 0;   /* over the cap: this block fades it out */
        m.amp0 = g_last_amp[i];
        g_last_amp[i] = m.amp1;
        if (v->pitch_cur != v->pitch16) {            /* glide (MONO): a constant-time slide, ~35 ms time constant */
            /* (1/48 of the distance a 32-sample block, a 303's slide; the former ~40 units a block took an octave in
             * ~4 ms, inaudible: "MOOG BASS peut jouer une seule note, sans slide", the owner, 2026-11-16) */
            int32_t d = v->pitch16 - v->pitch_cur, st = d / 48;
            if (!st) st = d > 0 ? 1 : -1;
            v->pitch_cur += st;
        }
        if (!e->ownenv && !env && !m.amp0 && v->stage == 2) {   /* a silent sustain (over the cap: stopped now) */
            if ((g_killP[g_pt] >> i) & 1) { v->active = 0; v->stage = 0; v->gate = 0; kd |= 1u << i; }
            continue;
        }
        m.pitch16 = clamp(v->pitch_cur + g_joyBend, 0, 2047);
        m.inc = pitch_inc((uint32_t)m.pitch16);
        m.cutoff = ((m.envq15 * t->p[P_FENV]) >> 7) + g_joyCut;
        if (v->vel > 110) m.cutoff += (m.envq15 * 24) >> 7;   /* accent */
        m.shape = 64 << 8;
        e->render(t, v, out, CTL, &m);
        nr++;
        if ((g_killP[g_pt] >> i) & 1) { v->active = 0; v->stage = 0; v->gate = 0; g_last_amp[i] = 0; kd |= 1u << i; }
    }
    *stopped |= kd;
    return nr;
}
void fe_render_stopped(uint32_t stopped) { g_killP[g_pt] &= (uint8_t)~stopped; }
int fe_render_end(int32_t *out)
{
    const engine_t *e = ENGS[g_eng];
    if (!trk || !e->post) return 0;
    return (int)e->post(&trk[g_pt], out, CTL);
}
int fe_render(int32_t *out)
{
    uint32_t st = 0;
    int nr;
    if (!trk) return 0;
    fe_render_begin();
    nr = fe_render_voices(out, 0xFFu, &st);
    fe_render_stopped(st);
    return nr + fe_render_end(out);
}

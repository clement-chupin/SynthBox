/* MODE_FELUCA's bank: 128 instruments in 8 categories of 16, merging Felucca's 37 factory sounds (felucca/, their own
 * values, unchanged) and Baud Girl's 16 VA presets (baud_presets.h) with 75 of GrvEP's own on the same engines (the
 * owner, 2026-11-13: "fusionner ... pour obtenir 128 instruments, classés en catégories", to imitate a wide range of
 * instruments). Included by felucca_host.c after the engines, never compiled alone.
 *
 * Felucca's preset form: {name, {E0..E7: the engine's eight parameters}, {ATK DEC SUS REL: 0..127, 1 ms .. 10 s},
 * fenv (-64..63, the ADSR on the cutoff), mono}. The VA's: baud_preset_t (baud_presets.h). A few names are told apart
 * where both firmwares had one (VA PLUCK, PD BRASS, PD ORGAN, WIND NOISE). */

enum { CAT_BASS, CAT_LEAD, CAT_KEYS, CAT_PAD, CAT_ORGAN, CAT_PLUCK, CAT_ENS, CAT_FX, CAT_COUNT };
static const char *const FM1_CAT[CAT_COUNT] = {"BASS", "LEAD", "KEYS", "PAD", "ORGUE", "PLUCK", "ENSEMBLE", "FX"};

/* Mono (the owner, 2026-11-16: "soit il y ait un intérêt aux instruments mono notes, soit ils soient en multi notes"):
 * only the sounds made to slide stay mono (the acid basses, REESE, SYNC BASS, the leads), and they glide from the note
 * still ringing, held or released (felucca_host.c's fe_note_on()); the other basses are polyphonic. Filters opened
 * the same day where the first notes sounded muffled (REESE 35 -> 70, the owner's value; RUBBER BASS, WARM PAD, CELLO,
 * DARK PAD, SYNTH BRASS). */

/* ---- GrvEP's own sounds on Felucca's engines ---- */
/* ANALOG: {WAVE SAW SQR TRI SIN PWM SYNC SUB, DTN, MIX, NOIS, CUT, RES, DRV, KTR} */
#define GX_ANALOG_ACID 13
static const preset_t GX_ANALOG[] = {
    {"MOOG BASS", {0, 6, 64, 0, 40, 50, 30, 64}, {0, 60, 80, 20}, 40, 0},
    {"RUBBER BASS", {1, 0, 0, 0, 50, 90, 10, 64}, {0, 55, 30, 25}, 50, 0},
    {"SQUARE LEAD", {1, 8, 64, 0, 95, 20, 20, 64}, {2, 70, 100, 40}, 10, 1},
    {"HARPSI", {4, 5, 50, 0, 110, 10, 0, 64}, {0, 85, 0, 55}, 10, 0},
    {"FUNK CLAV", {1, 0, 0, 0, 85, 60, 20, 80}, {0, 65, 0, 25}, 40, 0},
    {"POLY KEYS", {0, 15, 64, 0, 70, 10, 0, 64}, {0, 90, 60, 70}, 15, 0},
    {"WARM PAD", {0, 18, 64, 0, 65, 15, 0, 32}, {90, 90, 110, 100}, 15, 0},
    {"PWM PAD", {4, 12, 64, 0, 65, 10, 0, 40}, {85, 90, 115, 100}, 10, 0},
    {"HARP", {2, 0, 0, 0, 100, 0, 0, 64}, {0, 90, 0, 85}, 20, 0},
    {"FLUTE", {3, 0, 0, 20, 90, 0, 0, 64}, {40, 80, 110, 50}, 0, 0},
    {"CLARINET", {1, 0, 0, 5, 70, 20, 0, 64}, {30, 80, 110, 45}, 5, 0},
    {"BRASS STAB", {0, 14, 64, 0, 55, 20, 20, 64}, {0, 70, 30, 40}, 50, 0},
    {"CELLO", {0, 4, 64, 0, 65, 15, 10, 64}, {50, 85, 105, 60}, 5, 0},
    /* Felucca's ACID (ANALOG_PRESETS[4]) unchanged, a copy so the host knows it (GX_ANALOG_ACID): its filter keeps the envelope's peak
     * while the note is held (felucca_host.c's g_fhold). The owner, 2026-12-03: "le filtre reste ouvert"; 2026-12-04: "j'aimais bien la
     * version précédente [...] le problème était que le filtre se fermait une fois s'être ouvert" (a full sustain changed the sound) */
{"ACID", {0, 0, 0, 0, 50, 100, 25, 64}, {0, 55, 20, 30}, 48, 1, FX(20, 0, 45, 15), PAT(1)},
};
/* LOFI: {CHIP 4BIT 4B/2 8BIT 1BIT STEP, WAVE PLS TRI SAW NOIS WRAM, DUTY (WRAM: table x 8), CRSH, SWP, VIB, ARP, TONE} */
static const preset_t GX_LOFI[] = {
    {"TRI BASS 8B", {0, 1, 64, 0, 0, 0, 0, 100}, {0, 60, 100, 20}, 0, 0},
    {"8BIT MAJOR", {2, 0, 64, 0, 0, 0, 2, 120}, {0, 60, 90, 30}, 0, 0},
    {"TOY PIANO", {0, 4, 24, 0, 0, 0, 0, 110}, {0, 80, 0, 50}, 0, 0},
    {"LOFI KEYS", {1, 4, 72, 40, 0, 10, 0, 90}, {0, 85, 40, 50}, 0, 0},
    {"8BIT PAD", {2, 4, 80, 0, 0, 30, 0, 80}, {80, 90, 110, 90}, 0, 0},
    {"8BIT ORGAN", {2, 4, 72, 0, 0, 0, 0, 100}, {0, 64, 127, 30}, 0, 0},
    {"8BIT PLUCK", {0, 0, 64, 0, 0, 0, 0, 110}, {0, 70, 0, 40}, 0, 0},
    {"SIREN", {0, 0, 64, 0, 60, 100, 0, 110}, {0, 64, 127, 40}, 0, 0},
    {"LASER", {2, 2, 64, 0, 127, 0, 0, 110}, {0, 60, 0, 30}, 0, 0},
    {"COIN", {2, 0, 32, 0, 0, 0, 1, 120}, {0, 55, 0, 30}, 0, 0},
};
/* TRIO: {WAVE SAW3 PLS3 PPT SST TRI3 S&T P&S P+N NOIS SYNC SYNCP SYNC3 RING RING3 R+S R+SP, INT2, INT3, DTN, MODE LP BP HP NOT,
 *        CUT, RES, PW} */
static const preset_t GX_TRIO[] = {
    {"SYNC BASS", {9, 7, -12, 0, 0, 70, 40, 64}, {0, 60, 50, 25}, 30, 1},
    {"CLAVINET", {1, 0, 12, 3, 0, 95, 40, 20}, {0, 75, 10, 25}, 30, 0},
    {"HONKY TONK", {0, 0, 0, 14, 0, 92, 20, 64}, {0, 85, 20, 50}, 0, 0},
    {"VOX PAD", {4, 12, 7, 9, 1, 70, 60, 64}, {80, 90, 110, 90}, 10, 0},
    {"FIFTHS PAD", {0, 7, 12, 10, 0, 60, 20, 64}, {85, 90, 110, 95}, 10, 0},
    {"STEEL PAN", {12, 0, 7, 0, 0, 100, 10, 64}, {0, 85, 0, 70}, 0, 0},
    {"AAH CHOIR", {4, 0, 12, 12, 1, 75, 70, 64}, {75, 90, 110, 90}, 0, 0},
    {"GONG", {13, 7, 18, 20, 1, 80, 50, 64}, {0, 110, 0, 105}, 0, 0},
};
/* WHEEL: {REG FLUTE MELLO HOLLW SMOOT 3BAR BLUES GOSPL ROCK TOPS CLARI REED STRNG CHAPL BRITE BASS FULL, SUB, BODY, TOP,
 *         PERC OFF 2ND 3RD 2SOFT 3SOFT 2SLOW 3SLOW, CLICK, DRV, ROTR OFF SLOW FAST} */
static const preset_t GX_WHEEL[] = {
    {"ORGAN BASS", {14, 0, 0, 0, 0, 40, 30, 0}, {0, 64, 127, 30}, 0, 0},
    {"HOLLOW PAD", {2, 0, 2, 0, 0, 0, 0, 1}, {90, 64, 127, 95}, 0, 0},
    {"3 BARS", {4, 0, 0, 0, 0, 40, 0, 1}, {0, 64, 127, 40}, 0, 0},
    {"BLUES ORGAN", {5, 0, 0, 0, 1, 50, 30, 2}, {0, 64, 127, 40}, 0, 0},
    {"MELLOW", {1, 0, 0, 0, 0, 20, 0, 1}, {0, 64, 127, 45}, 0, 0},
    {"SMOOTH", {3, 0, 0, 0, 0, 30, 0, 1}, {0, 64, 127, 45}, 0, 0},
    {"TOPS PERC", {8, 0, 0, 0, 3, 50, 10, 2}, {0, 64, 127, 40}, 0, 0},
    {"REED ORGAN", {10, 0, 0, 0, 0, 10, 10, 0}, {0, 64, 127, 40}, 0, 0},
    {"CHAPEL", {12, 0, 0, 0, 0, 20, 0, 1}, {0, 64, 127, 55}, 0, 0},
    {"BRIGHT ORGAN", {13, 0, 0, 0, 4, 40, 20, 2}, {0, 64, 127, 40}, 0, 0},
    {"CLARI ORGAN", {9, 0, 0, 0, 0, 20, 0, 0}, {0, 64, 127, 45}, 0, 0},
};
/* NOISE: {MODE ANLG DUST LFSR META, COLR, FREQ, RES, TRK, DENS, DRFT, CRSH} */
static const preset_t GX_NOISE[] = {
    {"BREATH PAD", {0, 40, 75, 90, 127, 0, 60, 0}, {95, 90, 120, 95}, 0, 0},
    {"THUNDER", {0, 100, 30, 40, 0, 0, 80, 0}, {10, 100, 60, 95}, 0, 0},
    {"STATIC", {1, 64, 100, 20, 0, 127, 0, 60}, {0, 64, 127, 40}, 0, 0},
    {"BIT NOISE", {2, 0, 100, 0, 127, 90, 0, 60}, {0, 70, 90, 30}, 0, 0},
    {"HOWL", {0, 64, 85, 110, 127, 0, 100, 0}, {100, 90, 110, 100}, 0, 0},
};
/* PHASE: {WAVE SAW SQR PLS DSIN SPLS RSAW RTRI RTRP, WAVE2 - SAW .. RTRP, DCW, ENV, DTN, LINE MIX RING, SUB, FOLD} */
static const preset_t GX_PHASE[] = {
    {"PD BASS", {0, 0, 70, 90, 0, 0, 60, 0}, {0, 60, 50, 25}, 0, 0},
    {"E.PIANO", {3, 0, 45, 80, 4, 0, 0, 0}, {0, 95, 20, 60}, 0, 0},
    {"WURLI", {1, 0, 35, 85, 0, 0, 0, 20}, {0, 90, 30, 50}, 0, 0},
    {"DX PIANO", {3, 4, 55, 95, 6, 0, 20, 0}, {0, 100, 25, 60}, 0, 0},
    {"DIGI PIANO", {4, 4, 40, 85, 5, 0, 0, 0}, {0, 95, 15, 55}, 0, 0},
    {"GLASS PAD", {6, 3, 50, 30, 10, 0, 0, 0}, {85, 95, 110, 95}, 0, 0},
    {"SPACE PAD", {5, 7, 55, 20, 20, 0, 0, 10}, {90, 95, 115, 100}, 0, 0},
    {"CELESTA", {6, 0, 60, 70, 0, 0, 0, 0}, {0, 92, 0, 80}, 0, 0},
    {"VIBES", {3, 0, 30, 60, 3, 0, 0, 0}, {0, 100, 0, 90}, 0, 0},
    {"MARIMBA", {3, 0, 20, 90, 0, 0, 0, 0}, {0, 75, 0, 50}, 0, 0},
    {"KOTO", {2, 0, 50, 85, 0, 0, 0, 15}, {0, 85, 0, 60}, 0, 0},
    {"OBOE", {1, 0, 60, 30, 0, 0, 0, 0}, {25, 80, 105, 40}, 0, 0},
    {"RING DRONE", {5, 8, 60, 0, 30, 1, 30, 40}, {100, 90, 127, 100}, 0, 0},
    {"UFO", {7, 4, 90, 10, 60, 1, 0, 60}, {40, 90, 110, 80}, 0, 0},
};
/* ---- GrvEP's own sounds on the VA engine: {name, wave 1 Sin 2 Saw 3 Tri 4 Sqr, super, detune, drift, sub, noise, pwm,
 *      cut (-1 off), res, type LP12 LP24 BP HP, fenv, fdec, shape, vel, ktr, {R1..R4}, {L1..L4}, level, vsens, mono} ---- */
static const baud_preset_t GX_VA[] = {
    {"REESE", 2, 60, 45, 0, 0, 0, 0, 70, 20, 1, 0, 40, 0, 0, 0, {99, 50, 50, 70}, {99, 95, 95, 0}, 92, 0, 1},
    {"PLUCK BASS", 2, 0, 50, 0, 0, 0, 0, 30, 40, 1, 70, 45, 50, 0, 0, {99, 55, 45, 70}, {99, 70, 0, 0}, 95, 3, 0},
    {"TRANCE LEAD", 2, 70, 55, 0, 0, 0, 0, 75, 20, 0, 20, 50, 0, 0, 0, {99, 60, 40, 60}, {99, 92, 85, 0}, 85, 0, 0},
    {"SOFT PIANO", 3, 20, 20, 0, 0, 0, 0, 70, 0, 0, 30, 60, 0, 0, 0, {99, 50, 35, 55}, {99, 75, 40, 0}, 95, 4, 0},
    {"STAGE KEYS", 1, 30, 30, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 52, 40, 60}, {99, 80, 55, 0}, 95, 3, 0},
    {"GLASS KEYS", 1, 50, 60, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 48, 40, 52}, {99, 72, 48, 0}, 90, 0, 0},
    {"SUPER PAD", 2, 85, 60, 0, 0, 0, 0, 55, 10, 1, 25, 75, 30, 0, 0, {38, 40, 30, 38}, {99, 92, 88, 0}, 78, 0, 0},
    {"DARK PAD", 3, 70, 50, 0, 0, 0, 0, 55, 0, 1, 0, 40, 0, 0, 0, {45, 40, 30, 35}, {99, 95, 90, 0}, 82, 0, 0},   /* R1 35 -> 45: a 2 s attack made it near silent on a short note (2026-11-15) */
    {"SLOW SWEEP", 2, 60, 50, 0, 0, 0, 0, 30, 30, 1, 60, 85, 20, 0, 0, {45, 40, 35, 40}, {99, 90, 85, 0}, 80, 0, 0},
    {"KALIMBA", 1, 0, 50, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {99, 52, 42, 60}, {99, 75, 0, 0}, 99, 3, 0},
    {"SYNTH PLUCK", 2, 30, 30, 0, 0, 0, 0, 45, 30, 1, 70, 45, 0, 0, 0, {99, 55, 42, 65}, {99, 75, 0, 0}, 95, 0, 0},
    {"SAW STRINGS", 2, 75, 45, 0, 0, 0, 0, 65, 0, 0, 10, 70, 0, 0, 0, {55, 45, 40, 50}, {99, 95, 92, 0}, 85, 0, 0},
    {"SYNTH BRASS", 2, 40, 30, 0, 0, 0, 0, 60, 15, 1, 45, 60, 40, 0, 0, {70, 50, 45, 55}, {99, 92, 88, 0}, 90, 0, 0},
    {"DRIFT FX", 4, 50, 100, 90, 0, 0, 0, 60, 50, 1, 80, 70, 0, 0, 0, {80, 40, 30, 40}, {99, 80, 70, 0}, 85, 0, 0},
    /* Baud Girl's DEEP DRONE (BAUD_PRESETS[15], her published data unchanged there) with its attack rate 24 -> 40: ~6 s
     * of attack left a played note near silent (the owner, 2026-11-15: "plein d'instruments font très peu de bruit") */
    {"DEEP DRONE", 3, 70, 52, 0, 0, 0, 0, -1, 0, 0, 0, 40, 0, 0, 0, {40, 26, 22, 28}, {99, 92, 88, 0}, 72, 1, 0},
};

/* ---- the bank ---- */
typedef struct {
    const char *name;
    uint8_t cat, eng;                       /* engine: 0..5 Felucca's (ENGS[]), FE_ENG_VA */
    const preset_t *fp;                     /* Felucca engines */
    const baud_preset_t *vp;                /* VA */
    int8_t mono;                            /* -1: the preset's own flag; 0: polyphonic (a factory bass, see above) */
} fm1_inst_t;
#define FE_(n, c, e, arr, i)  {n, c, e, &arr[i], 0, -1}
#define FEP_(n, c, e, arr, i) {n, c, e, &arr[i], 0, 0}   /* a factory mono preset played polyphonic */
#define VA_(n, c, arr, i)     {n, c, FE_ENG_VA, 0, &arr[i], -1}
enum { E_ANALOG, E_LOFI, E_TRIO, E_WHEEL, E_NOISE, E_PHASE };

static const fm1_inst_t FM1_BANK[] = {
    /* BASS */
    FEP_("SQR BASS", CAT_BASS, E_ANALOG, ANALOG_PRESETS, 2),   FE_("ACID", CAT_BASS, E_ANALOG, GX_ANALOG, GX_ANALOG_ACID),
    FEP_("SUB BASS", CAT_BASS, E_ANALOG, ANALOG_PRESETS, 7),   FEP_("WAVE BASS", CAT_BASS, E_LOFI, LOFI_PRESETS, 1),
    FEP_("FAT BASS", CAT_BASS, E_TRIO, TRIO_PRESETS, 0),       VA_("ACID 303", CAT_BASS, BAUD_PRESETS, 1),
    VA_("SINE SUB", CAT_BASS, BAUD_PRESETS, 3),               VA_("SAW BASS", CAT_BASS, BAUD_PRESETS, 5),
    FE_("MOOG BASS", CAT_BASS, E_ANALOG, GX_ANALOG, 0),       FE_("RUBBER BASS", CAT_BASS, E_ANALOG, GX_ANALOG, 1),
    VA_("REESE", CAT_BASS, GX_VA, 0),                         FE_("PD BASS", CAT_BASS, E_PHASE, GX_PHASE, 0),
    FE_("TRI BASS 8B", CAT_BASS, E_LOFI, GX_LOFI, 0),         FE_("SYNC BASS", CAT_BASS, E_TRIO, GX_TRIO, 0),
    FE_("ORGAN BASS", CAT_BASS, E_WHEEL, GX_WHEEL, 0),        VA_("PLUCK BASS", CAT_BASS, GX_VA, 1),
    /* LEAD */
    FE_("SAW LEAD", CAT_LEAD, E_ANALOG, ANALOG_PRESETS, 0),   FE_("RAVE", CAT_LEAD, E_ANALOG, ANALOG_PRESETS, 6),
    FE_("PULSE LD", CAT_LEAD, E_LOFI, LOFI_PRESETS, 0),       FE_("ARP 8BIT", CAT_LEAD, E_LOFI, LOFI_PRESETS, 2),
    FE_("WAVE LEAD", CAT_LEAD, E_LOFI, LOFI_PRESETS, 3),      FE_("STEP LEAD", CAT_LEAD, E_LOFI, LOFI_PRESETS, 4),
    FE_("ARP LEAD", CAT_LEAD, E_TRIO, TRIO_PRESETS, 1),       FE_("SYNC LEAD", CAT_LEAD, E_TRIO, TRIO_PRESETS, 2),
    FE_("RESO", CAT_LEAD, E_PHASE, PHASE_PRESETS, 3),         VA_("SUPERSAW", CAT_LEAD, BAUD_PRESETS, 0),
    VA_("SQR LEAD", CAT_LEAD, BAUD_PRESETS, 2),               VA_("HARD SYNC", CAT_LEAD, BAUD_PRESETS, 10),
    VA_("FAT FIFTHS", CAT_LEAD, BAUD_PRESETS, 13),            FE_("SQUARE LEAD", CAT_LEAD, E_ANALOG, GX_ANALOG, 2),
    FE_("8BIT MAJOR", CAT_LEAD, E_LOFI, GX_LOFI, 1),          VA_("TRANCE LEAD", CAT_LEAD, GX_VA, 2),
    /* KEYS */
    FE_("SINE KEY", CAT_KEYS, E_ANALOG, ANALOG_PRESETS, 5),   VA_("SOFT KEYS", CAT_KEYS, BAUD_PRESETS, 7),
    FE_("E.PIANO", CAT_KEYS, E_PHASE, GX_PHASE, 1),           FE_("WURLI", CAT_KEYS, E_PHASE, GX_PHASE, 2),
    FE_("CLAVINET", CAT_KEYS, E_TRIO, GX_TRIO, 1),            FE_("HARPSI", CAT_KEYS, E_ANALOG, GX_ANALOG, 3),
    FE_("TOY PIANO", CAT_KEYS, E_LOFI, GX_LOFI, 2),           FE_("DX PIANO", CAT_KEYS, E_PHASE, GX_PHASE, 3),
    VA_("SOFT PIANO", CAT_KEYS, GX_VA, 3),                    VA_("STAGE KEYS", CAT_KEYS, GX_VA, 4),
    FE_("FUNK CLAV", CAT_KEYS, E_ANALOG, GX_ANALOG, 4),       FE_("POLY KEYS", CAT_KEYS, E_ANALOG, GX_ANALOG, 5),
    FE_("LOFI KEYS", CAT_KEYS, E_LOFI, GX_LOFI, 3),           FE_("HONKY TONK", CAT_KEYS, E_TRIO, GX_TRIO, 2),
    FE_("DIGI PIANO", CAT_KEYS, E_PHASE, GX_PHASE, 4),        VA_("GLASS KEYS", CAT_KEYS, GX_VA, 5),
    /* PAD */
    FE_("SOFT PAD", CAT_PAD, E_ANALOG, ANALOG_PRESETS, 1),    FE_("CHIP CHOIR", CAT_PAD, E_TRIO, TRIO_PRESETS, 4),
    VA_("SWEEP PAD", CAT_PAD, BAUD_PRESETS, 9),               VA_("AIR", CAT_PAD, BAUD_PRESETS, 11),
    FE_("WARM PAD", CAT_PAD, E_ANALOG, GX_ANALOG, 6),         VA_("SUPER PAD", CAT_PAD, GX_VA, 6),
    VA_("DARK PAD", CAT_PAD, GX_VA, 7),                       FE_("VOX PAD", CAT_PAD, E_TRIO, GX_TRIO, 3),
    FE_("GLASS PAD", CAT_PAD, E_PHASE, GX_PHASE, 5),          FE_("PWM PAD", CAT_PAD, E_ANALOG, GX_ANALOG, 7),
    FE_("BREATH PAD", CAT_PAD, E_NOISE, GX_NOISE, 0),         FE_("8BIT PAD", CAT_PAD, E_LOFI, GX_LOFI, 4),
    FE_("HOLLOW PAD", CAT_PAD, E_WHEEL, GX_WHEEL, 1),         VA_("SLOW SWEEP", CAT_PAD, GX_VA, 8),
    FE_("SPACE PAD", CAT_PAD, E_PHASE, GX_PHASE, 6),          FE_("FIFTHS PAD", CAT_PAD, E_TRIO, GX_TRIO, 4),
    /* ORGUE */
    FE_("FULL ORGAN", CAT_ORGAN, E_WHEEL, WHEEL_PRESETS, 0),  FE_("JAZZ PERC", CAT_ORGAN, E_WHEEL, WHEEL_PRESETS, 1),
    FE_("GOSPEL", CAT_ORGAN, E_WHEEL, WHEEL_PRESETS, 2),      FE_("ROCK DRIVE", CAT_ORGAN, E_WHEEL, WHEEL_PRESETS, 4),
    FE_("PD ORGAN", CAT_ORGAN, E_PHASE, PHASE_PRESETS, 1),    VA_("BUZZ ORGAN", CAT_ORGAN, BAUD_PRESETS, 8),
    FE_("3 BARS", CAT_ORGAN, E_WHEEL, GX_WHEEL, 2),           FE_("BLUES ORGAN", CAT_ORGAN, E_WHEEL, GX_WHEEL, 3),
    FE_("MELLOW", CAT_ORGAN, E_WHEEL, GX_WHEEL, 4),           FE_("SMOOTH", CAT_ORGAN, E_WHEEL, GX_WHEEL, 5),
    FE_("TOPS PERC", CAT_ORGAN, E_WHEEL, GX_WHEEL, 6),        FE_("REED ORGAN", CAT_ORGAN, E_WHEEL, GX_WHEEL, 7),
    FE_("CHAPEL", CAT_ORGAN, E_WHEEL, GX_WHEEL, 8),           FE_("BRIGHT ORGAN", CAT_ORGAN, E_WHEEL, GX_WHEEL, 9),
    FE_("CLARI ORGAN", CAT_ORGAN, E_WHEEL, GX_WHEEL, 10),     FE_("8BIT ORGAN", CAT_ORGAN, E_LOFI, GX_LOFI, 5),
    /* PLUCK */
    FE_("PLUCK", CAT_PLUCK, E_ANALOG, ANALOG_PRESETS, 8),     FE_("RING BELL", CAT_PLUCK, E_TRIO, TRIO_PRESETS, 3),
    FE_("BELL", CAT_PLUCK, E_PHASE, PHASE_PRESETS, 4),        FE_("WIRE", CAT_PLUCK, E_PHASE, PHASE_PRESETS, 5),
    VA_("GLASS", CAT_PLUCK, BAUD_PRESETS, 4),                 VA_("VA PLUCK", CAT_PLUCK, BAUD_PRESETS, 12),
    VA_("BELL TONE", CAT_PLUCK, BAUD_PRESETS, 14),            FE_("CELESTA", CAT_PLUCK, E_PHASE, GX_PHASE, 7),
    FE_("VIBES", CAT_PLUCK, E_PHASE, GX_PHASE, 8),            FE_("MARIMBA", CAT_PLUCK, E_PHASE, GX_PHASE, 9),
    VA_("KALIMBA", CAT_PLUCK, GX_VA, 9),                      FE_("HARP", CAT_PLUCK, E_ANALOG, GX_ANALOG, 8),
    FE_("8BIT PLUCK", CAT_PLUCK, E_LOFI, GX_LOFI, 6),         FE_("STEEL PAN", CAT_PLUCK, E_TRIO, GX_TRIO, 5),
    VA_("SYNTH PLUCK", CAT_PLUCK, GX_VA, 10),                 FE_("KOTO", CAT_PLUCK, E_PHASE, GX_PHASE, 10),
    /* ENSEMBLE */
    FE_("PWM STR", CAT_ENS, E_ANALOG, ANALOG_PRESETS, 3),     FE_("BRASS", CAT_ENS, E_ANALOG, ANALOG_PRESETS, 9),
    FE_("WIND", CAT_ENS, E_ANALOG, ANALOG_PRESETS, 10),       FE_("STRINGS", CAT_ENS, E_ANALOG, ANALOG_PRESETS, 11),
    FE_("PD BRASS", CAT_ENS, E_PHASE, PHASE_PRESETS, 0),      FE_("STRING", CAT_ENS, E_PHASE, PHASE_PRESETS, 2),
    VA_("WIDE BRASS", CAT_ENS, BAUD_PRESETS, 6),              FE_("SOFT FLUTE", CAT_ENS, E_WHEEL, WHEEL_PRESETS, 3),
    VA_("SAW STRINGS", CAT_ENS, GX_VA, 11),                   VA_("SYNTH BRASS", CAT_ENS, GX_VA, 12),
    FE_("FLUTE", CAT_ENS, E_ANALOG, GX_ANALOG, 9),            FE_("CLARINET", CAT_ENS, E_ANALOG, GX_ANALOG, 10),
    FE_("OBOE", CAT_ENS, E_PHASE, GX_PHASE, 11),              FE_("AAH CHOIR", CAT_ENS, E_TRIO, GX_TRIO, 6),
    FE_("BRASS STAB", CAT_ENS, E_ANALOG, GX_ANALOG, 11),      FE_("CELLO", CAT_ENS, E_ANALOG, GX_ANALOG, 12),
    /* FX */
    FE_("WIND NOISE", CAT_FX, E_NOISE, NOISE_PRESETS, 0),     FE_("RAIN", CAT_FX, E_NOISE, NOISE_PRESETS, 1),
    FE_("ARCADE", CAT_FX, E_NOISE, NOISE_PRESETS, 2),         FE_("METAL", CAT_FX, E_NOISE, NOISE_PRESETS, 3),
    VA_("DEEP DRONE", CAT_FX, GX_VA, 14),              FE_("RING DRONE", CAT_FX, E_PHASE, GX_PHASE, 12),
    FE_("SIREN", CAT_FX, E_LOFI, GX_LOFI, 7),                 FE_("LASER", CAT_FX, E_LOFI, GX_LOFI, 8),
    FE_("THUNDER", CAT_FX, E_NOISE, GX_NOISE, 1),             FE_("STATIC", CAT_FX, E_NOISE, GX_NOISE, 2),
    FE_("BIT NOISE", CAT_FX, E_NOISE, GX_NOISE, 3),           FE_("UFO", CAT_FX, E_PHASE, GX_PHASE, 13),
    FE_("GONG", CAT_FX, E_TRIO, GX_TRIO, 7),                  VA_("DRIFT FX", CAT_FX, GX_VA, 13),
    FE_("HOWL", CAT_FX, E_NOISE, GX_NOISE, 4),                FE_("COIN", CAT_FX, E_LOFI, GX_LOFI, 9),
};
#define FM1_COUNT ((int)NELEM(FM1_BANK))

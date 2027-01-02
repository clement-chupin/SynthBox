// MODE_DRUMS2, named "DRUMS": every drum machine of GrvEP in one (2026-12-08: DRUMS and METAL merged, the owner: "un mode DRUMS2, qui
// viendra fusionner les 2 modes DRUMS et METAL"; 2026-12-09: "rationnaliser les modes de drums [...] renommer DRUMS2 en DRUMS, et
// supprimer définitivement les anciens METAL et DRUMS [...] ALEA, TRIG et MACHINE [...] intégrés leurs fonctionnalités / sons clés dans
// DRUMS"; their modes are gone, git 507a577 has them).
//
// 16 drums, each its MODELE from one list (K4 on the sound's first page): DRUMS's eight cooked sounds (KK1 SN1 CHH OHH ZAP SWP BLP RIS,
// playDrum()), METAL's seven models (SOPHIE's FM percussion, src/metal_sophie.inc, the METAL engine's pads 0..15), MACHINE's sixteen
// (drums synthesized from scratch, src/machine_dsp.inc, its pads 0..15) and SAMPLE: a short file of the card drawn at random (ALEA's walk,
// its history; the sampler's keys 32..39: 8 sample drums at most). The factory kit: 1-8 METAL's first eight, 9-16 DRUMS's eight.
// Two banks of 8 on the pad keys: F4 switches (the same place in the other bank picked).
// The keys (FOLD): the top two rows = 8 steps of the picked drum's pattern, B1 the next 8 (8 / 16 / 32 / 64 steps: F2 held + JY up x2,
// down /2, as every sequencer); the bottom two = the bank's 8 drums (a key plays its drum with its armed alteration and picks it), B2 =
// their 2nd function, the alterations: a drum's key there cycles the alteration it arms (NRM 50% RND DBL, placed on its new steps, played
// at once); a step held + one of them cycles that step's own; F4 held + one: that drum muted.
// B3 = the sound's page (METAL: SON FM GRAIN FILTRE RING; MACHINE: SON TIMBRE; DRUMS: SON); on a SAMPLE drum B3 = a new random sound
// (DE), F4 held + B3 = the one before. K1-K4 the page's values; a step held + K1-K3 = its own pitch / length / level, K4 its condition
// (TRIG's: probabilities, A:B on the pattern's loops, FILL = F4 held, PRE, 1ST; several steps held: all). F4 held + K1 = the pattern's
// GROOVE (TRIG's, Overtone's idea: a weight per step of a cycle, so a step lands early as well as late), K2 its DRIFT.
// Encoder B = the patterns (8, at the bar's end while playing), pushed: clear; F2 REC (a drum played while playing is written on the
// nearest step); the joystick alone: JX every hit's pitch, JY its length; F4 held + JX the patterns, JY down clear.
// The screen: the picked drum's whole pattern in rows of 8 (1 / 2 / 4 / 8 rows), a triangle on the row the keys show.

// DRUMS2 (2026-12-22, the owner: "un mode DRUMS2, comme DRUMS, mais avec des drums beaucoup plus réalistes"; picked: a mode of its own):
// this file is compiled twice, once for DRUMS and once inside namespace dx2 with DX_INST2 defined (main.cpp, after the first): the same
// sequencer, keys and pages with their own patterns, kit and state, its drums the ACOUSTIC models only (src/acoustic_dsp.inc, its pads
// 16..31). DRUMS can pick the ACOUSTIC models too (its pads 0..15).
#undef DX_MODE
#undef DX_ENG
#undef DX_MLO
#undef DX_NAME
#undef DX_Q
#ifdef DX_INST2
#define DX_Q    ::dx2::      // (a call whose argument is a global class, String...: its argument-dependent lookup also finds DRUMS's)
#define DX_MODE MODE_ACOU
#define DX_ENG  16           // its pads on the ACOUSTIC engine
#define DX_MLO  DX_M_ACOU    // its models: the ACOUSTIC ones
#define DX_NAME "DRUMS2"
#else
#define DX_MODE MODE_DRUMS2
#define DX_ENG  0
#define DX_MLO  0
#define DX_NAME "DRUMS"
#define DX_Q
#endif
#define DX_PADS   16
#define DX_MT     8          // a bank's drums (the name stays: POLY's METAL drums are its first 8)
#define DX_STEPS  64
#define DX_PATS   8
#define DX_NOLOCK (-128)
#define DX_ON     1          // st[]: bit 0 on, bits 1-2 the alteration, bits 3-7 the condition (DXC_*)
#define DX_HIST   4          // a sample drum's sounds before (the history)
#define DX_SMP_MAX_SEC 5.0f  // a drawn sample: under 5 s (ALEA's)

// The models, one list: DRUMS's 8, METAL's 7, MACHINE's 16, SAMPLE, ACOUSTIC's 12 (2026-12-22)
#define DX_M_DRUM  0
#define DX_M_METAL 8
#define DX_M_MACH  (DX_M_METAL + METAL_MODELS)
#define DX_M_SMP   (DX_M_MACH + MACHINE_MODELS)
#define DX_M_ACOU  (DX_M_SMP + 1)
#define DX_MODELS  (DX_M_ACOU + ACOU_MODELS)
enum : uint8_t { DXS_DRUM, DXS_METAL, DXS_MACH, DXS_SMP, DXS_ACOU };
static inline uint8_t dxSrcOf(uint8_t m) { return m < DX_M_METAL ? DXS_DRUM : m < DX_M_MACH ? DXS_METAL : m < DX_M_SMP ? DXS_MACH : m == DX_M_SMP ? DXS_SMP : DXS_ACOU; }

// A step's condition (TRIG's): it plays only when it holds
enum : uint8_t { DXC_ALWAYS, DXC_P12, DXC_P25, DXC_P50, DXC_P75,
                 DXC_1_2, DXC_2_2, DXC_1_3, DXC_2_3, DXC_3_3, DXC_1_4, DXC_2_4, DXC_3_4, DXC_4_4,
                 DXC_FILL, DXC_NFILL, DXC_PRE, DXC_NPRE, DXC_1ST, DXC_N1ST, DXC_COUNT };
static const char* const kDxCondName[DXC_COUNT] = {
    "TOUJOURS", "12%", "25%", "50%", "75%", "1:2", "2:2", "1:3", "2:3", "3:3", "1:4", "2:4", "3:4", "4:4",
    "FILL", "!FILL", "PRE", "!PRE", "1ER", "!1ER" };
// The grooves (TRIG's): a weight per step of a cycle (24 = a straight 16th); the cycle keeps its total length.
struct DxGroove { const char* name; uint8_t len; uint8_t w[8]; };
static const DxGroove kDxGrooves[] = {
    { "DROIT", 1, {24} },
    { "SW54", 2, {26, 22} },                       // 16th swing, the 2nd 16th at 54 % of the pair
    { "SW58", 2, {28, 20} },
    { "SW62", 2, {30, 18} },
    { "SW66", 2, {32, 16} },
    { "SW71", 2, {34, 14} },
    { "8S58", 4, {28, 28, 20, 20} },               // 8th swing: the off-beat 8th late, its 16ths between
    { "8S66", 4, {32, 32, 16, 16} },
    { "PUSH", 2, {20, 28} },                       // the off-beat 16ths early
    { "LAZY", 8, {24, 24, 24, 30, 18, 24, 24, 24} },   // steps 5 and 13 (the snare's) laid back
    { "SHFL", 4, {32, 16, 30, 18} },
};
#define DX_GROOVES ((uint8_t)(sizeof kDxGrooves / sizeof kDxGrooves[0]))

struct DxMem {
    uint8_t      st[DX_PATS][DX_PADS][DX_STEPS];
    int8_t       lk[DX_PATS][DX_PADS][DX_STEPS][3];   // a step's own pitch (semitones), length (1/8 octaves), level (%); DX_NOLOCK: the drum's
    uint8_t      len[DX_PATS];                        // 8, 16, 32, 64
    uint8_t      groove[DX_PATS], drift[DX_PATS];     // kDxGrooves[], 0..100 %
    uint8_t      model[DX_PADS];                      // DX_M_*
    MetalPatch   mp[DX_PADS];                         // a METAL drum's patch
    MachinePatch mc[DX_PADS];                         // a MACHINE drum's
    int8_t       dPitch[DX_PADS];                     // a DRUMS / SAMPLE drum: semitones -24..24
    int8_t       dDecay[DX_PADS];                     //   DRUMS: its decay x 2^(v/32), -64..63; SAMPLE: its length (63: whole)
    uint8_t      dLevel[DX_PADS];                     //   0..100 %
    char         path[DX_PADS][128];                  // a SAMPLE drum's file
    uint8_t      arm[DX_PADS];                        // the alteration each drum's key arms (0 NRM 1 50% 2 RND 3 DBL)
    uint8_t      mute[DX_PADS];
};
// The random draw's memory (ALEA's), not saved: each drum's sounds before, the folders short sounds came from, those without any
struct DxPick { char hist[DX_PADS][DX_HIST][128]; uint8_t histN[DX_PADS]; char dirs[16][128]; char dead[8][128]; };
static DxMem*  dxMem = nullptr;                     // PSRAM (~38 KB), dxEnsure()
static DxPick* dxPk = nullptr;                      // PSRAM (~11 KB), at the first draw
static uint8_t dxCur = 0, dxSel = 0, dxPage = 0, dxSnd = 0, dxPlayed = 0;
static int8_t  dxQueued = -1;
static bool    dxRec = false, dxRun = false;
static uint32_t dxBars = 0, dxOrg = 0, dxHits = 0;
static uint32_t dxFlashMs[DX_PADS] = {};
static uint32_t dxDblAt[DX_PADS] = {};               // DBL: the 2nd hit's time (0: none)
static float   dxDblVel[DX_PADS], dxDblSemi[DX_PADS], dxDblDec[DX_PADS];
static float   dxJoyTune = 0.0f, dxJoyDecay = 1.0f;   // the joystick's burst: its pitch (semitones), its rate (dxJoyDecay: hits a beat)
static bool    dxJoyOn = false; static unsigned long dxJoyNextMs = 0; static uint32_t dxJoyHits = 0;
static float    dxLkAcc[4] = {}, dxGrAcc[2] = {};
static uint64_t dxHeld = 0, dxHeldEdit = 0, dxHeldWasOn = 0;   // the step keys held, those edited, those lit when pressed
// The key that pressed each held step (row x 16 + col + 1, 0 none) and since when it is seen up (2026-12-27, the owner: "je me suis
// softlock dans le règlage des paramètres des DRUMS, ça m'affichait K1 PAS ..."): a release recomputed its step from the page / length
// of its own time (B1's page or F2 + JY changed under a held step: the wrong bit cleared, the held one stuck), and a release taken by
// something else (an overlay opened during the hold) never came. The release now clears the step its press set (dxKeyStep[]), and
// dxTick() drops a held step whose key has been up for 0.5 s (dxHeldSweep()).
static uint8_t dxStepKey[DX_STEPS];
static int8_t dxKeyStep[2][KBD_COLS];               // rows 2 / 3's keys: the step they pressed + 1 (0 none)
static uint32_t dxStepUpMs[DX_STEPS];
static uint32_t dxPressMs[DX_STEPS], dxPressMoves[DX_STEPS];
// the conditions and the groove (TRIG's)
static uint32_t dxLoops = 0;                         // the pattern's loops since play (A:B, 1ST)
static bool     dxFiredAny = false, dxPre[DX_PADS] = {};
static uint32_t dxCondSkips = 0;                     // steps a condition kept silent (the runner's)
static bool     dxResetAsk = false;                   // F4 held: the factory kit asked (dxResetPoll())
static uint32_t dxResetAskMs = 0;
static uint32_t dxTickN = 0;                         // the shared clock's steps since play
struct DxPend { int32_t n; uint8_t pat, step; uint32_t at; bool fired; };
static DxPend   dxPend[2] = {{-1, 0, 0, 0, true}, {-1, 0, 0, 0, true}};
static float    dxW[8] = {24};                       // this cycle's weights (the groove + its drift)
static int32_t  dxLastOff = 0;                       // the last step scheduled's offset, ms (the runner's)
// the SAMPLE drums: their key (0..7 of DX_SMP_KEY_BASE), load state
static int8_t   dxSmpKey[DX_PADS];
static bool     dxLoaded[DX_PADS] = {}, dxWantPlay[DX_PADS] = {}, dxStopped[DX_PADS] = {};
static uint32_t dxHitMs[DX_PADS] = {};
// ==================== DRUMS: POLY (2026-12-18, POLY merged here) ====================
// The owner: "fusionner POLY dans DRUMS, ce sera un mode activable via le menu de F2 qui rajoutera simplement une fenêtre B3. On garde
// l'affichage séquenceur de DRUMS actuel. On peut désactiver le mode poly [...] un drums avec poly activé est considéré comme un pattern à
// part entière, par conséquent, le nombre de step n'a plus de réalité concrète". A pattern with POLY on (the BEAT panel's line POLY):
// each drum its own LONGUEUR 1..16 steps (the owner, same day: "en mode Poly, je veux que ce soit sur 16 steps max") and BASE (a step's note value), looping alone on the shared clock read finely (dxPyAdvance());
// B3's first page RYTHME: K1 LONGUEUR, K2 BASE, K3 REMPLISSAGE (one hit a detent, toward an even spread, the steps set by hand kept:
// EUCLI's job, dxPyFill()), K4 ALTERATION (all the drum's steps). The keys, the screen, the steps' settings, conditions: DRUMS's, on the
// picked drum's length (dxLen()). Its own memory (DxPoly, a project line "dxPoly"): a project saved before keeps its DRUMS.
struct DxPoly { uint8_t on[DX_PATS]; uint8_t len[DX_PATS][DX_PADS]; uint8_t rate[DX_PATS][DX_PADS]; };
struct DxPyRate { const char* name; uint8_t num, den; };   // a step = num / den 16ths
#define DX_PY_RATES 8
#define DX_PY_MAXLEN 16   // a drum's LONGUEUR in POLY: 1..16
#define DX_PY_RATE_DEF 1   // 1/16
static const DxPyRate kDxPyRate[DX_PY_RATES] = {
    {"1/32", 1, 2}, {"1/16", 1, 1}, {"1/8", 2, 1}, {"1/4", 4, 1}, {"1/2", 8, 1}, {"1", 16, 1}, {"2", 32, 1}, {"4", 64, 1},
};
static DxPoly*  dxPy = nullptr;                      // PSRAM (~270 bytes), dxEnsure()
static int32_t  dxPyLast[DX_PADS];                   // each drum's last step index fired since the pattern's start (-1: none)
static uint8_t  dxPyPlayed[DX_PADS];                 // each drum's step playing
static uint32_t dxPyHitsOf[DX_PADS] = {};            // (the runner's)
static bool dxPolyOf(uint8_t pat) { return dxPy && dxPy->on[pat % DX_PATS]; }
static bool dxPolyOn() { return dxPolyOf(dxCur); }
static void dxPyReset() { for (int p = 0; p < DX_PADS; p++) { dxPyLast[p] = -1; dxPyPlayed[p] = 0; } }
static const char* const kDxPyName[4] = {"LONGUEUR", "BASE", "REMPLISSAGE", "ALTERATION"};

#ifdef DX_INST2
static const char* const kDxPadName[DX_PADS] = {"KICK", "SNARE", "CL.HAT", "OP.HAT", "TOM 1", "TOM 2", "TOM 3", "CRASH",
                                               "RIM", "SNARE2", "PED.HAT", "RIDE", "COWBELL", "KICK2", "TAMB", "SHAKER"};
#else
static const char* const kDxPadName[DX_PADS] = {"KICK", "RIM", "SNARE", "CLAP", "SNARE2", "LOWTOM", "CL.HH", "FL.TOM",
                                               "KK1", "SN1", "CHH", "OHH", "ZAP", "SWP", "BLP", "RIS"};
#endif
static const char* const kDxAltName[4] = {"NRM", "50%", "RND", "DBL"};
static const char* const kDxDrPar[4] = {"PITCH", "DECAY", "NIVEAU", "MODELE"};
static const char* const kDxSmpPar[4] = {"PITCH", "LONGUEUR", "NIVEAU", "MODELE"};

static inline uint8_t dxSrc(uint8_t pad) { return dxSrcOf(dxMem->model[pad]); }
static inline bool dxIsMetal(uint8_t pad) { return dxMem && dxSrc(pad) == DXS_METAL; }
static inline bool dxOn(uint8_t pat, uint8_t pad, uint8_t s) { return dxMem->st[pat][pad][s] & DX_ON; }
static inline uint8_t dxAlt(uint8_t pat, uint8_t pad, uint8_t s) { return (uint8_t)((dxMem->st[pat][pad][s] >> 1) & 3); }
static inline void dxSetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a) { uint8_t& v = dxMem->st[pat][pad][s]; v = (uint8_t)((v & ~6) | ((a & 3) << 1)); }
static inline uint8_t dxCond(uint8_t pat, uint8_t pad, uint8_t s) { const uint8_t c = (uint8_t)(dxMem->st[pat][pad][s] >> 3); return c < DXC_COUNT ? c : 0; }
static inline void dxSetCond(uint8_t pat, uint8_t pad, uint8_t s, uint8_t c) { uint8_t& v = dxMem->st[pat][pad][s]; v = (uint8_t)((v & 7) | (c << 3)); }
static uint8_t dxLenOf(uint8_t pad) { return !dxMem ? SEQ_DEF_LEN : dxPolyOn() ? (uint8_t)grvClamp((int)dxPy->len[dxCur][pad], 1, DX_PY_MAXLEN) : dxMem->len[dxCur]; }
static uint8_t dxLen() { return dxLenOf(dxSel); }   // (POLY: the picked drum's)
static uint8_t dxPages() { return (uint8_t)((dxLen() + 7) / 8); }
static uint8_t dxFactoryModel(uint8_t pad) {   // the factory kit's model of this drum
#ifdef DX_INST2
    MachinePatch q; acKitPatch(pad, q); return (uint8_t)(DX_M_ACOU + q.model);
#endif
    if (pad >= DX_MT) return (uint8_t)(DX_M_DRUM + pad - DX_MT);
    MetalPatch p; mtFactoryPatch(pad, p); return (uint8_t)(DX_M_METAL + p.model % METAL_MODELS);
}
static const char* dxModelName(uint8_t m) {
    if (m < DX_M_METAL) return kDrum2Labels[m - DX_M_DRUM];
    if (m < DX_M_MACH) return kMtModelName[m - DX_M_METAL];
    if (m < DX_M_SMP) return kMcModelName[m - DX_M_MACH];
    if (m >= DX_M_ACOU) return kAcModelName[(m - DX_M_ACOU) % ACOU_MODELS];
    return "SAMPLE";
}
static const char* dxFamilyName(uint8_t m) { static const char* const k[5] = {"DRUMS", "METAL", "MACHINE", "SAMPLE", "ACOUSTIC"}; return k[dxSrcOf(m)]; }
static const char* dxFileName(uint8_t pad) {
    const char* p = dxMem->path[pad]; if (!p[0]) return "";
    const char* s = strrchr(p, '/'); return s ? s + 1 : p;
}
// The drum's name: the factory kit's own (KICK, RIM...) while it has its factory model, else its model's (a sample: its file)
static const char* dxPadName(uint8_t pad) {
    if (!dxMem) return kDxPadName[pad];
    const uint8_t m = dxMem->model[pad];
    if (m == DX_M_SMP) return dxMem->path[pad][0] ? dxFileName(pad) : "SAMPLE";
    return m == dxFactoryModel(pad) ? kDxPadName[pad] : dxModelName(m);
}
static void dxSendPad(uint8_t i) {
    if (!dxMem || i >= DX_PADS) return;
    if (dxSrc(i) == DXS_METAL) audioMetalSetPad(i, dxMem->mp[i]);
    else if (dxSrc(i) == DXS_MACH) audioMachineSetPad(i, dxMem->mc[i]);
    else if (dxSrc(i) == DXS_ACOU) audioAcouSetPad((uint8_t)(DX_ENG + i), dxMem->mc[i]);   // (an ACOUSTIC drum's patch: mc[])
}
static void dxSmpLoad(uint8_t pad) {   // a SAMPLE drum's file into its key
    if (!dxMem || pad >= DX_PADS || dxSmpKey[pad] < 0 || !dxMem->path[pad][0]) return;
    audioLoadKey(dxMem->path[pad], (uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[pad]));
    dxLoaded[pad] = false;
}
// The SAMPLE drums' keys: each keeps its own, the others get the free ones (8 at most); load: their files loaded again (a project)
static void dxSmpAssign(bool load) {
    if (!dxMem) return;
    bool used[DX_SMP_KEYS] = {};
    for (uint8_t p = 0; p < DX_PADS; p++) {
        if (dxMem->model[p] != DX_M_SMP) { if (dxSmpKey[p] >= 0) audioStopKey((uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[p])); dxSmpKey[p] = -1; continue; }
        if (dxSmpKey[p] >= 0 && !used[dxSmpKey[p]]) used[dxSmpKey[p]] = true; else dxSmpKey[p] = -1;
    }
    for (uint8_t p = 0; p < DX_PADS; p++) {
        if (dxMem->model[p] != DX_M_SMP || dxSmpKey[p] >= 0) continue;
        for (int k = 0; k < DX_SMP_KEYS; k++) if (!used[k]) { used[k] = true; dxSmpKey[p] = (int8_t)k; if (!load) dxSmpLoad(p); break; }
    }
    if (load) for (uint8_t p = 0; p < DX_PADS; p++) dxSmpLoad(p);
}
static int dxSmpCount(int except) { int n = 0; if (dxMem) for (int p = 0; p < DX_PADS; p++) n += p != except && dxMem->model[p] == DX_M_SMP; return n; }

static void dxFactoryPad(uint8_t i) {   // a drum's factory sound (its steps untouched)
    mtFactoryPatch(i, dxMem->mp[i]);
#ifdef DX_INST2
    acKitPatch(i, dxMem->mc[i]);
#else
    mcFactoryPatch(i, dxMem->mc[i]);
#endif
    dxMem->model[i] = dxFactoryModel(i);
    dxMem->dPitch[i] = 0; dxMem->dDecay[i] = 0; dxMem->dLevel[i] = 80;
    dxMem->path[i][0] = 0; dxMem->arm[i] = 0; dxMem->mute[i] = 0;
}
static void dxEnsure() {
    if (dxMem && dxPy) return;
    if (dxMem) { dxPy = (DxPoly*)audioModeMem(sizeof(DxPoly)); if (dxPy) { memset(dxPy, 0, sizeof(DxPoly)); memset(dxPy->len, 16, sizeof dxPy->len); memset(dxPy->rate, DX_PY_RATE_DEF, sizeof dxPy->rate); } return; }
    dxMem = (DxMem*)audioModeMem(sizeof(DxMem));
    if (!dxMem) return;
    memset(dxMem, 0, sizeof(DxMem));
    memset(dxMem->lk, (uint8_t)DX_NOLOCK, sizeof dxMem->lk);
    memset(dxMem->len, g_seqInitLen, sizeof dxMem->len);
    memset(dxSmpKey, -1, sizeof dxSmpKey);
    for (int i = 0; i < DX_PADS; i++) dxFactoryPad((uint8_t)i);
    // pattern 1 empty (as every mode's); 2: METAL's kick and clap, DRUMS's snare and hats; 3: DRUMS's kick, METAL's snare and hats,
    // with alterations; 4: toms against the FX drums
    auto on = [](int pat, int pad, std::initializer_list<int> st, uint8_t alt = 0) {
        for (int s : st) { dxMem->st[pat][pad][s] = (uint8_t)(DX_ON | (alt << 1)); }
    };
#ifdef DX_INST2
    // DRUMS2: a rock beat, a funk groove with ghost notes, a shuffle on the ride, a fill on the toms (a step's level: lk[...][2])
    auto lv = [](int pat, int pad, std::initializer_list<int> st, int level) { for (int s : st) dxMem->lk[pat][pad][s][2] = (int8_t)level; };
    on(1, 0, {0, 8, 10}); on(1, 1, {4, 12}); on(1, 2, {0, 2, 4, 6, 8, 10, 12}); on(1, 3, {14}); on(1, 7, {0});
    lv(1, 2, {2, 6, 10}, 55); lv(1, 7, {0}, 70);
    on(2, 0, {0, 3, 10}); on(2, 1, {4, 7, 9, 12, 15}); on(2, 2, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15});
    lv(2, 1, {7, 9, 15}, 28); lv(2, 2, {1, 3, 5, 7, 9, 11, 13, 15}, 45);
    on(3, 11, {0, 3, 4, 7, 8, 11, 12, 15}); on(3, 10, {4, 12}); on(3, 0, {0, 10}); on(3, 1, {4, 12}); on(3, 9, {7, 15});
    lv(3, 11, {3, 7, 11, 15}, 50); lv(3, 9, {7, 15}, 30); lv(3, 0, {10}, 60);
    on(4, 0, {0, 8}); on(4, 1, {4}); on(4, 2, {0, 2, 4, 6}); on(4, 4, {8, 9}); on(4, 5, {10, 11}); on(4, 6, {12, 13, 14}); on(4, 1, {15}); on(4, 7, {0});
#else
    on(1, 0, {0, 8}); on(1, 9, {4, 12}); on(1, 10, {2, 6, 10, 14}); on(1, 3, {12}, 1);
    on(2, 8, {0, 6, 10}); on(2, 2, {4, 12}); on(2, 6, {0, 2, 4, 6, 8, 10, 12, 14}); on(2, 6, {7}, 2); on(2, 11, {14}, 3);
    on(3, 0, {0, 8}); on(3, 5, {3, 11}); on(3, 7, {6, 14}); on(3, 12, {7}); on(3, 13, {0}); on(3, 14, {10, 15}, 2);
#endif
    for (uint8_t i = 0; i < DX_PADS; i++) dxSendPad(i);
    if (!dxPy && (dxPy = (DxPoly*)audioModeMem(sizeof(DxPoly))) != nullptr) {
        memset(dxPy, 0, sizeof(DxPoly));
        memset(dxPy->len, 16, sizeof dxPy->len);
        memset(dxPy->rate, DX_PY_RATE_DEF, sizeof dxPy->rate);
    }
    dxPyReset();
}

// ==================== DRUMS: the SAMPLE drums' random draw (ALEA's walk, 2026-11-21) ====================
// A random pick walks the card from its root (a random entry per folder, folders and short audio files alike) a few entries per loop()
// pass: never a long stall, never a listing of the whole card. "Short": under DX_SMP_MAX_SEC from the file's header (alAudioSeconds()),
// checked again once loaded. One try in two starts from a folder a short sound came from (or a parent of it); a folder without any is
// not entered again; a sound already on a drum or in its history is drawn again.
#define DX_PICK_TRIES 64
#define DX_HERE_TRIES 6
#define DX_DIVERSE_TRIES 8
enum : uint8_t { DXP_IDLE, DXP_SCAN, DXP_SEEK };
static uint8_t  dxpState = DXP_IDLE, dxpDepth = 0, dxpHere = 0, dxpFails = 0, dxpDiv = 0, dxpDirN = 0, dxpDeadN = 0;
static File     dxpDir;
static String   dxpPath;
static int      dxpCount = 0, dxpTarget = 0, dxpIdx = 0;
static int8_t   dxpPad = -1;
static uint16_t dxpQueue = 0, dxpQuiet = 0;          // the drums waiting for a draw (bits), those whose new sound is not played
static bool dxPickEnsure() {
    if (dxPk) return true;
    if (!(dxPk = (DxPick*)audioModeMem(sizeof(DxPick)))) return false;
    memset(dxPk, 0, sizeof(DxPick));
    return true;
}
static void dxPick(uint8_t pad, bool quiet) {
    if (!dxMem || !sdReady || !dxPickEnsure() || pad >= DX_PADS) return;
    dxpQueue |= (uint16_t)(1u << pad);
    if (quiet) dxpQuiet |= (uint16_t)(1u << pad); else dxpQuiet &= (uint16_t)~(1u << pad);
}
static bool dxpInDir(const char* path, const char* dir) {
    const char* sl = strrchr(path, '/');
    if (!sl) return false;
    const size_t n = (size_t)(sl - path);
    return n ? (strlen(dir) == n && !strncmp(path, dir, n)) : !strcmp(dir, "/");
}
static int dxpDirUses(const char* dir) {
    int k = 0;
    for (uint8_t p = 0; p < DX_PADS; p++) k += dxMem->model[p] == DX_M_SMP && dxMem->path[p][0] && dxpInDir(dxMem->path[p], dir);
    return k;
}
static bool dxpPathUsed(const char* path, uint8_t pad) {
    for (uint8_t p = 0; p < DX_PADS; p++) if (dxMem->model[p] == DX_M_SMP && !strcmp(dxMem->path[p], path)) return true;
    for (uint8_t i = 0; i < dxPk->histN[pad]; i++) if (!strcmp(dxPk->hist[pad][i], path)) return true;
    return false;
}
static void dxpDirLearn(const char* dir) {
    for (uint8_t i = 0; i < dxpDirN; i++) if (!strcmp(dxPk->dirs[i], dir)) return;
    const uint8_t i = dxpDirN < 16 ? dxpDirN++ : (uint8_t)random(16);
    snprintf(dxPk->dirs[i], 128, "%s", dir);
}
static String dxpDirPick() {   // a learned folder (the least used by the drums, ties drawn), or one of its parents
    int best = 1 << 30, n = 0; uint8_t pick = 0;
    for (uint8_t i = 0; i < dxpDirN; i++) {
        const int k = dxpDirUses(dxPk->dirs[i]);
        if (k < best) { best = k; n = 0; }
        if (k == best && random(++n) == 0) pick = i;
    }
    const String leaf = dxPk->dirs[pick];
    int depth = 0;
    for (unsigned i = 1; i < leaf.length(); i++) depth += leaf[i] == '/';
    if (leaf != "/") depth++;
    if (depth < 1) { dxpDepth = 0; return leaf; }
    const int lvl = 1 + (int)random(depth);
    int at = 0;
    for (int l = 0; l < lvl; l++) { const int nx = leaf.indexOf('/', at + 1); at = nx < 0 ? (int)leaf.length() : nx; }
    dxpDepth = (uint8_t)lvl;
    return leaf.substring(0, at);
}
static bool dxpDead(const char* path) { for (uint8_t i = 0; i < dxpDeadN; i++) if (!strcmp(dxPk->dead[i], path)) return true; return false; }
static void dxpDeadLearn(const char* path) {
    if (dxpDead(path) || !strcmp(path, "/")) return;
    const uint8_t i = dxpDeadN < 8 ? dxpDeadN++ : (uint8_t)random(8);
    snprintf(dxPk->dead[i], 128, "%s", path);
}
static bool dxpEligible(const char* n, bool isDir) {
    if (n[0] == '.') return false;
    if (isDir) return strncasecmp(n, "grv", 3) && strcasecmp(n, "System Volume Information");
    return isAudioFile(n);
}
static void dxpOpen() {
    if (dxpDir) dxpDir.close();
    dxpDir = SD.open(dxpPath.c_str());
    dxpCount = dxpIdx = 0; dxpHere = 0;
    dxpState = dxpDir ? DXP_SCAN : DXP_IDLE;
}
static void dxpRestart() { dxpPath = "/"; dxpDepth = 0; dxpOpen(); }
static void dxpFail() {   // this try found nothing: from the root again (or a learned folder), or give up
    if (++dxpFails >= DX_PICK_TRIES) {
        if (dxpDir) dxpDir.close();
        const bool quiet = dxpPad >= 0 && (dxpQuiet & (1u << dxpPad));
        dxpState = DXP_IDLE; dxpPad = -1;
        if (!quiet) bigPopupShow("SAMPLE", "VIDE", "PAS DE SON COURT");
        return;
    }
    if (dxpDirN && (dxpFails & 1)) { dxpPath = dxpDirPick(); dxpOpen(); return; }
    dxpRestart();
}
static void dxHistPush(uint8_t pad, const char* path) {
    uint8_t& n = dxPk->histN[pad];
    if (n >= DX_HIST) { memmove(dxPk->hist[pad][0], dxPk->hist[pad][1], 128 * (DX_HIST - 1)); n = DX_HIST - 1; }
    snprintf(dxPk->hist[pad][n++], 128, "%s", path);
}
static void dxSmpSet(uint8_t pad, const char* path, bool play) {
    snprintf(dxMem->path[pad], sizeof dxMem->path[pad], "%s", path);
    dxSmpLoad(pad);
    dxWantPlay[pad] = play;
}
static void dxpDone(uint8_t pad, const String& full) {
    if (dxpDir) dxpDir.close();
    dxpState = DXP_IDLE; dxpPad = -1;
    if (dxMem->model[pad] != DX_M_SMP) return;   // (its model changed meanwhile)
    if (dxMem->path[pad][0]) dxHistPush(pad, dxMem->path[pad]);
    dxSmpSet(pad, full.c_str(), !(dxpQuiet & (1u << pad)));
    dxpQuiet &= (uint16_t)~(1u << pad);
}
static void dxpTick() {
    if (dxpState == DXP_IDLE) {
        if (!dxpQueue || !sdReady || !dxMem || !dxPk) return;
        for (uint8_t p = 0; p < DX_PADS; p++) if (dxpQueue & (1u << p)) { dxpQueue &= (uint16_t)~(1u << p); dxpPad = (int8_t)p; break; }
        dxpFails = 0; dxpDiv = 0;
        dxpRestart();
        return;
    }
    for (int n = 0; n < 24 && dxpState != DXP_IDLE; n++) {
        bool isDir = false;
        const String full = dxpDir.getNextFileName(&isDir);
        if (!full.length()) {                                  // the end of the folder
            if (dxpState == DXP_SCAN) {
                if (!dxpCount) { dxpDeadLearn(dxpPath.c_str()); dxpFail(); return; }
                dxpTarget = (int)random(dxpCount); dxpIdx = 0;
                dxpDir.close(); dxpDir = SD.open(dxpPath.c_str());
                if (!dxpDir) { dxpFail(); return; }
                dxpState = DXP_SEEK;
            } else { dxpFail(); return; }
            continue;
        }
        const int sl = full.lastIndexOf('/');
        const String name = sl >= 0 ? full.substring(sl + 1) : full;
        if (!dxpEligible(name.c_str(), isDir)) continue;
        const String path = (dxpPath == "/" ? String("/") : dxpPath + "/") + name;
        if (isDir && dxpDeadN && dxpDead(path.c_str())) continue;
        if (dxpState == DXP_SCAN) { dxpCount++; continue; }
        if (dxpIdx++ != dxpTarget) continue;
        if (isDir) {
            if (++dxpDepth > 6) { dxpFail(); return; }
            dxpPath = path; dxpOpen();
            return;
        }
        const char* ext = strrchr(name.c_str(), '.');
        File f = SD.open(path.c_str());
        const float sec = f ? alAudioSeconds(f, ext && !strcasecmp(ext, ".mp3")) : -1.0f;
        if (f) f.close();
        const uint8_t pad = (uint8_t)dxpPad;
        auto another = [&]() {   // another entry of this folder (a drum folder's neighbours are short too), else a new try
            if (dxpCount > 1 && ++dxpHere < DX_HERE_TRIES) {
                dxpTarget = (int)random(dxpCount); dxpIdx = 0;
                dxpDir.close(); dxpDir = SD.open(dxpPath.c_str());
                if (dxpDir) return true;
            }
            dxpFail(); return false;
        };
        if (sec <= 0.0f || sec > DX_SMP_MAX_SEC || !strcmp(path.c_str(), dxMem->path[pad])) { if (another()) continue; return; }
        dxpDirLearn(dxpPath.c_str());
        const int k = dxpDirUses(dxpPath.c_str());   // variety: a folder the drums already use is refused by chance
        if (k && dxpDiv < DX_DIVERSE_TRIES && random(1 + 2 * k) != 0) { dxpDiv++; dxpFail(); return; }
        if (dxpPathUsed(path.c_str(), pad) && dxpFails < DX_PICK_TRIES / 2) { if (another()) continue; return; }
        DX_Q dxpDone(pad, path);
        return;
    }
}
static bool dxSmpBack(uint8_t pad) {   // the sound before
    if (!dxMem || !dxPk || !dxPk->histN[pad]) return false;
    char p[128]; snprintf(p, sizeof p, "%s", dxPk->hist[pad][--dxPk->histN[pad]]);
    dxSmpSet(pad, p, true);
    return true;
}

// ==================== DRUMS: the hits ====================
static bool dxHasLock(uint8_t pat, uint8_t pad, uint8_t step) {
    const int8_t* l = dxMem->lk[pat][pad][step];
    return l[0] != DX_NOLOCK || l[1] != DX_NOLOCK || l[2] != DX_NOLOCK;
}
static int dxLkVal(int k, const int8_t* l) { return l[k] != DX_NOLOCK ? l[k] : (k == 2 ? 85 : 0); }   // (the drum's: +0, x1, 85 %)
// At most 3 sample drums streamed from the card at once (ALEA's: ~70 card reads a second, ~3 streams): a new streamed hit past it
// stops the oldest. The short ones are held whole.
#define DX_MAX_STREAMS 3
static bool dxStreamOn(uint8_t q) {
    if (dxSmpKey[q] < 0) return false;
    const uint8_t k = (uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[q]);
    return !dxStopped[q] && audioKeyStreamed(k) && (audioKeySounding(k) || millis() - dxHitMs[q] < 60);
}
static void dxStreamRoom(uint8_t pad) {
    if (!audioKeyStreamed((uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[pad]))) return;
    for (;;) {
        int n = 0, oldest = -1;
        for (uint8_t q = 0; q < DX_PADS; q++) {
            if (q == pad || !dxStreamOn(q)) continue;
            n++;
            if (oldest < 0 || (long)(dxHitMs[q] - dxHitMs[oldest]) < 0) oldest = q;
        }
        if (n < DX_MAX_STREAMS || oldest < 0) return;
        audioStopKey((uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[oldest]));
        dxStopped[oldest] = true;
    }
}
static float dxSmpLenMs(int dec) { return dec >= 63 ? 0.0f : 30.0f * powf(100.0f, (dec + 64) / 127.0f); }   // (0: the whole sound)
// One hit: vel 0..1 (85 % = a step's own level unset), semi / decMul from the step (and the alterations, the joystick's burst).
static void dxHit(uint8_t pad, float vel, float semi = 0.0f, float decMul = 1.0f) {
    if (!dxMem || pad >= DX_PADS || vel <= 0.001f) return;
    fxRandHit(vel, semi, decMul);   // RAND (the FX library, main.cpp)
    dxFlashMs[pad] = millis(); dxHits++;
    const uint8_t m = dxMem->model[pad];
    switch (dxSrcOf(m)) {
        case DXS_METAL: audioMetalHit(pad, vel, semi, decMul); return;
        case DXS_MACH:  audioMachineHit(pad, vel, semi, decMul); return;
        case DXS_ACOU:  audioAcouHit((uint8_t)(DX_ENG + pad), vel, semi, decMul); return;
        case DXS_SMP: {
            if (dxSmpKey[pad] < 0 || !dxMem->path[pad][0]) return;
            const uint8_t k = (uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[pad]);
            if (!audioKeyLoaded(k)) return;
            dxStreamRoom(pad);
            dxHitMs[pad] = millis(); dxStopped[pad] = false;
            const float ms = dxSmpLenMs(dxMem->dDecay[pad]);
            audioPlayKeyEx(k, constrain(vel / 0.85f * 0.8f, 0.0f, 1.0f), false, dxMem->dPitch[pad] + semi,
                           ms > 0.0f ? ms * decMul : (decMul < 0.99f ? 2000.0f * decMul : 0.0f),
                           dxMem->dLevel[pad] / 80.0f);
            return;
        }
        default: {
            const uint8_t d = (uint8_t)(m - DX_M_DRUM);
            const uint8_t note = (uint8_t)constrain((int)lroundf(kDrum2DefaultPitch[d] + dxMem->dPitch[pad] + semi), 0, 127);
            const float dms = kDrum2DefaultDecay[d] * powf(2.0f, dxMem->dDecay[pad] / 32.0f) * decMul;
            playDrum(d, constrain(dxMem->dLevel[pad] / 100.0f * 1.25f * vel / 0.85f, 0.0f, 2.0f), note, dms);
        }
    }
}
// The drum's sound cut over fadeMs, whatever its engine (MPC's charley: the hat closed at the key's release, 2026-12-18)
static void dxChoke(uint8_t pad, uint8_t fadeMs) {
    if (!dxMem || pad >= DX_PADS) return;
    const uint8_t m = dxMem->model[pad];
    switch (dxSrcOf(m)) {
        case DXS_METAL: audioMetalChoke(pad, fadeMs); return;
        case DXS_MACH:  audioMachineChoke(pad, fadeMs); return;
        case DXS_ACOU:  audioAcouChoke((uint8_t)(DX_ENG + pad), fadeMs); return;
        case DXS_SMP:   if (dxSmpKey[pad] >= 0) audioStopKey((uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[pad])); return;
        default:        audioDrum2Choke((uint8_t)(m - DX_M_DRUM), fadeMs); return;
    }
}
// With its alteration: 50% one time in two, RND a pitch +-12 at random, DBL a 2nd hit half a step later.
static void dxHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float decMul) {
    const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
    switch (alt) {
        case 1: if (random(2)) dxHit(pad, vel, semi, decMul); break;
        case 2: dxHit(pad, vel, semi + (float)((int)random(25) - 12), decMul); break;
        case 3:
            dxHit(pad, vel, semi, decMul);
            dxDblVel[pad] = vel * 0.8f; dxDblSemi[pad] = semi; dxDblDec[pad] = decMul;
            dxDblAt[pad] = millis() + stepMs / 2; if (!dxDblAt[pad]) dxDblAt[pad] = 1;
            break;
        default: dxHit(pad, vel, semi, decMul); break;
    }
}
static void dxHitStep(uint8_t pat, uint8_t pad, uint8_t step) {
    if (frzMuted(FRZ_U_DRUMS) || ::psGated(DX_MODE, 0)) return;   // played from the cache (src/freeze_ui.inc)
    const int8_t* l = dxMem->lk[pat][pad][step];
    dxHitAlt(pad, dxAlt(pat, pad, step), dxLkVal(2, l) / 100.0f * gestSeqVol[0], (float)dxLkVal(0, l), exp2f(dxLkVal(1, l) / 8.0f));
}

// ==================== DRUMS: the sequencer ====================
static bool dxFill() { return currentMode == DX_MODE && g_physHeld[3]; }   // F4 held
static bool dxCondOk(uint8_t p, uint8_t c) {
    bool ok;
    switch (c) {
        case DXC_ALWAYS: return true;
        case DXC_PRE:    return dxPre[p];
        case DXC_NPRE:   return !dxPre[p];
        case DXC_P12: ok = random(100) < 12; break;
        case DXC_P25: ok = random(100) < 25; break;
        case DXC_P50: ok = random(100) < 50; break;
        case DXC_P75: ok = random(100) < 75; break;
        case DXC_FILL:  ok = dxFill(); break;
        case DXC_NFILL: ok = !dxFill(); break;
        case DXC_1ST:   ok = dxLoops == 0; break;
        case DXC_N1ST:  ok = dxLoops > 0; break;
        default: {   // A:B
            static const uint8_t kA[] = {1, 2, 1, 2, 3, 1, 2, 3, 4}, kB[] = {2, 2, 3, 3, 3, 4, 4, 4, 4};
            const uint8_t i = (uint8_t)(c - DXC_1_2);
            ok = i < 9 && (dxLoops % kB[i]) == (uint32_t)(kA[i] - 1);
        }
    }
    dxPre[p] = ok;   // PRE reads the drum's last conditional step (not PRE / !PRE themselves)
    return ok;
}
static void dxFire(uint8_t pat, uint8_t st) {
    if (dxPolyOf(pat)) return;
    if (st == 0 && dxFiredAny) dxLoops++;
    dxFiredAny = true;
    dxPlayed = st;
    for (uint8_t p = 0; p < DX_PADS; p++) {
        if (!dxOn(pat, p, st) || dxMem->mute[p]) continue;
        if (!dxCondOk(p, dxCond(pat, p, st))) { dxCondSkips++; continue; }
        dxHitStep(pat, p, st);
    }
}
// POLY: the pattern's position in 1/1024ths of a 16th (frac: the 16th's part elapsed) -> each drum's step index since the start
static int64_t dxPyPos(uint32_t frac) { return ((int64_t)(dxBars - dxOrg) * 16 + drum2Step) * 1024 + frac; }
static int32_t dxPyIdx(uint8_t pad, int64_t pos) {
    const DxPyRate& r = kDxPyRate[dxPy->rate[dxCur][pad] % DX_PY_RATES];
    return (int32_t)(pos * r.den / ((int64_t)r.num * 1024));
}
static void dxPyAdvance(uint32_t frac) {
    const int64_t pos = dxPyPos(frac);
    dxLoops = dxBars - dxOrg;   // (A:B, 1ST: the bars)
    for (uint8_t p = 0; p < DX_PADS; p++) {
        const int32_t idx = dxPyIdx(p, pos);
        if (idx == dxPyLast[p]) continue;
        dxPyLast[p] = idx;
        const uint8_t st = (uint8_t)(idx % max(1, (int)dxLenOf(p)));
        dxPyPlayed[p] = st;
        if (!dxOn(dxCur, p, st) || dxMem->mute[p]) continue;
        if (!dxCondOk(p, dxCond(dxCur, p, st))) { dxCondSkips++; continue; }
        dxPyHitsOf[p]++;
        dxHitStep(dxCur, p, st);
    }
}
static uint8_t dxSndPages();
static uint8_t dxPlayedOf(uint8_t pad) { return dxPolyOn() ? dxPyPlayed[pad] : dxPlayed; }
// The groove: the cycle's weights again (the drift moves each one by up to +-25 % x DRIFT), then a step's offset from the straight grid
static const DxGroove& dxGr() { return kDxGrooves[dxMem->groove[dxCur] < DX_GROOVES ? dxMem->groove[dxCur] : 0]; }
static void dxGrooveCycle() {
    const DxGroove& g = dxGr();
    for (uint8_t i = 0; i < g.len; i++) dxW[i] = g.w[i] * (1.0f + (dxMem->drift[dxCur] / 100.0f) * 0.25f * (random(-1000, 1001) / 1000.0f));
}
static int32_t dxOffsetMs(uint8_t cs, unsigned long stepMs) {   // cs: the shared clock's step (0..15)
    const DxGroove& g = dxGr();
    if (g.len < 2) return 0;
    const uint8_t c = (uint8_t)(cs % g.len);
    float sum = 0.0f, cum = 0.0f;
    for (uint8_t i = 0; i < g.len; i++) { sum += dxW[i]; if (i < c) cum += dxW[i]; }
    if (sum <= 0.0f) return 0;
    const float off = (float)stepMs * ((float)g.len * cum / sum - (float)c);
    return (int32_t)lroundf(constrain(off, -0.9f * (float)stepMs, 0.9f * (float)stepMs));
}
static bool dxPendHas(int32_t n) { return dxPend[0].n == n || dxPend[1].n == n; }
static void dxSchedule(int32_t n, uint8_t pat, uint8_t st, uint32_t at) {
    int k = dxPend[0].fired ? 0 : dxPend[1].fired ? 1 : ((int32_t)(dxPend[0].at - dxPend[1].at) <= 0 ? 0 : 1);
    if (!dxPend[k].fired) { dxFire(dxPend[k].pat, dxPend[k].step); }   // (never: an offset stays under a step)
    dxPend[k] = {n, pat, st, at, false};
}
// The cache (src/freeze_ui.inc): the pattern and its kit into the signature; its loop in steps, 0 no hit, -1 not a loop short enough
static int dxFrz(uint32_t& h) {
    if (!dxMem || ::psGated(DX_MODE, 0)) return 0;
    const bool poly = dxPolyOn();
    int n = 0, cond = 1;                             // POLY: in 32nds
    for (int p = 0; p < DX_PADS; p++) {
        if (dxMem->mute[p]) continue;
        const int L = dxLenOf((uint8_t)p);
        bool any = false;
        for (int s = 0; s < L; s++) if (dxOn(dxCur, (uint8_t)p, (uint8_t)s)) {
            any = true;
            static const uint8_t kB[] = {2, 2, 3, 3, 3, 4, 4, 4, 4};   // (A:B: the loop B times as long)
            const int c = (int)dxCond(dxCur, (uint8_t)p, (uint8_t)s) - DXC_1_2;
            if (c >= 0 && c < 9) cond = frzLcm(cond, kB[c]);
        }
        if (!any) continue;
        const DxPyRate& r = kDxPyRate[poly ? dxPy->rate[dxCur][p] % DX_PY_RATES : DX_PY_RATE_DEF];
        n = n ? frzLcm(n, poly ? L * r.num * 2 / r.den : L * 2) : (poly ? L * r.num * 2 / r.den : L * 2);
        if (n > 1024) return -1;
    }
    if (!n) return 0;
    n = n % 2 ? n : n / 2;                           // (an odd count of 32nds: twice it)
    if (poly && cond > 1) n = frzLcm(n, 16);         // (POLY: A:B counts bars)
    h = frzHash(h, dxMem->st[dxCur], sizeof dxMem->st[dxCur]); h = frzHash(h, dxMem->lk[dxCur], sizeof dxMem->lk[dxCur]);
    h = frzHash(h, &dxMem->len[dxCur], 1); h = frzHash(h, &dxMem->groove[dxCur], 1); h = frzHash(h, &dxMem->drift[dxCur], 1);
    h = frzHash(h, dxMem->model, offsetof(DxMem, path) - offsetof(DxMem, model)); h = frzHash(h, dxMem->mute, sizeof dxMem->mute);
    for (int p = 0; p < DX_PADS; p++) if (dxMem->model[p] == DX_M_SMP) { h = frzHash(h, dxMem->path[p], strlen(dxMem->path[p])); h = frzHash(h, &dxLoaded[p], 1); }
    if (poly) { h = frzHash(h, dxPy->len[dxCur], DX_PADS); h = frzHash(h, dxPy->rate[dxCur], DX_PADS); }
    h = frzHash(h, &dxOrg, sizeof dxOrg);
    return n * cond;
}
static void dxStepTick() {   // the shared step block (loop()), at each new drum2Step
    if (!dxMem) return;
    if (drum2Step == 0) {
        if (dxRun) dxBars++;
        if (dxQueued >= 0) { dxCur = (uint8_t)dxQueued; dxQueued = -1; dxOrg = dxBars; dxLoops = 0; dxFiredAny = false; dxPyReset(); if (dxPage >= dxPages()) dxPage = 0; if (dxSnd >= dxSndPages()) dxSnd = 0; }
    }
    if (dxPolyOn()) {   // POLY: each drum at its own steps (no groove of DRUMS's own: BEAT's reaches the clock)
        if (!dxRun) { dxRun = true; dxTickN = 0; dxPyReset(); dxPend[0].n = dxPend[1].n = -1; dxPend[0].fired = dxPend[1].fired = true; }
        else dxTickN++;
        dxPyAdvance(0);
        return;
    }
    if (!dxRun) { dxRun = true; dxTickN = 0; dxPend[0].n = dxPend[1].n = -1; dxPend[0].fired = dxPend[1].fired = true; dxGrooveCycle(); }
    else dxTickN++;
    const uint8_t st = (uint8_t)(((dxBars - dxOrg) * 16u + drum2Step) % dxLen());
    if (!dxPendHas((int32_t)dxTickN)) dxFire(dxCur, st);   // (scheduled at the last step: played at its groove's time)
    // the next step at its groove's time (a straight groove: at its own tick)
    const DxGroove& g = dxGr();
    if (g.len < 2) return;
    const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f * bmStepFactor(drum2Step, 0.0f));   // (BEAT's groove: this 16th's real length)
    const uint8_t cs1 = (uint8_t)((drum2Step + 1) % 16);
    if (g.len && (drum2Step % g.len) == g.len - 1) dxGrooveCycle();   // the next cycle's drift
    uint8_t np = dxCur, ns;
    if (cs1 == 0 && dxQueued >= 0) { np = (uint8_t)dxQueued; ns = 0; }
    if (dxPolyOf(np)) return;   // (the next pattern is POLY: its own clock)
    else ns = (uint8_t)(((dxBars - dxOrg) * 16u + drum2Step + 1) % dxLen());
    const int32_t off = dxOffsetMs(cs1, stepMs);
    dxLastOff = off;
    dxSchedule((int32_t)dxTickN + 1, np, ns, millis() + (uint32_t)((int32_t)stepMs + off));
}
static void dxLoopTick() {   // loop(), every mode: the draws, the samples' load state, the groove's steps, DBL's 2nd hits
    if (!dxMem) return;
    dxpTick();
    for (uint8_t p = 0; p < DX_PADS; p++) {
        if (dxMem->model[p] != DX_M_SMP || dxSmpKey[p] < 0 || !dxMem->path[p][0]) { dxLoaded[p] = false; continue; }
        const uint8_t k = (uint8_t)(DX_SMP_KEY_BASE + dxSmpKey[p]);
        dxLoaded[p] = audioKeyLoaded(k);
        if (dxLoaded[p] && audioKeyLengthMs(k) > (uint32_t)(DX_SMP_MAX_SEC * 1000.0f) + 50 && (dxpQueue & (1u << p)) == 0 && dxpPad != (int8_t)p) {
            dxMem->path[p][0] = 0; dxLoaded[p] = false;   // longer than its header said: drawn again
            dxPick(p, !dxWantPlay[p]);
            continue;
        }
        if (dxWantPlay[p] && dxLoaded[p]) { dxWantPlay[p] = false; if (currentMode == DX_MODE) dxHit(p, 0.85f); }
        else if (!dxLoaded[p] && audioKeyError(k) && (dxpQueue & (1u << p)) == 0 && dxpPad != (int8_t)p) {
            dxMem->path[p][0] = 0; audioStopKey(k);       // unreadable: drawn again
            dxPick(p, !dxWantPlay[p]); dxWantPlay[p] = false;
        }
    }
    if (!drum2Playing) {
        dxRun = false; dxBars = dxOrg = 0; dxLoops = 0; dxFiredAny = false;
        dxPend[0].n = dxPend[1].n = -1; dxPend[0].fired = dxPend[1].fired = true;
        for (uint8_t p = 0; p < DX_PADS; p++) dxPre[p] = false;
        dxPyReset();
    }
    const uint32_t now = millis();
    if (dxRun && drum2Playing && dxPolyOn()) {   // POLY: the steps between the 16ths
        const float s16 = 60000.0f / bpmF() / 4.0f;
        const float f = (float)(now - drum2LastStepMs) / s16;
        dxPyAdvance((uint32_t)grvClamp((int)(f * 1024.0f), 0, 1023));
    }
    for (int k = 0; k < 2; k++)
        if (!dxPend[k].fired && (int32_t)(now - dxPend[k].at) >= 0) { dxPend[k].fired = true; dxFire(dxPend[k].pat, dxPend[k].step); }
    for (uint8_t p = 0; p < DX_PADS; p++)
        if (dxDblAt[p] && (int32_t)(now - dxDblAt[p]) >= 0) { dxDblAt[p] = 0; dxHit(p, dxDblVel[p], dxDblSemi[p], dxDblDec[p]); }
}
static void dxQueue(uint8_t pat) {
    pat %= DX_PATS;
    char v[6]; snprintf(v, sizeof v, "P%d", pat + 1);
    if (!drum2Playing || pat == dxCur) { dxCur = pat; dxQueued = -1; dxOrg = dxBars; dxLoops = 0; dxFiredAny = false; if (dxPage >= dxPages()) dxPage = 0; bigPopupShow(DX_NAME "  MOTIF", v, ""); }
    else { dxQueued = (int8_t)pat; bigPopupShow(DX_NAME "  MOTIF", v, "A LA FIN DE LA MESURE"); }
}
// GEST's DRUMS row (2026-12-17, the owner: "dans GEST > DRUM, je n'accède pas réellement au menu DRUMS"): the row shows and picks
// DRUMS's own patterns (no longer DRUM2's), a double tap opens DX_MODE. Picked: at once while stopped, else at the bar's end, no popup.
static void dxGestPick(uint8_t pat) {
    dxEnsure();
    if (!dxMem) return;
    pat %= DX_PATS;
    if (!drum2Playing || pat == dxCur) { dxCur = pat; dxQueued = -1; dxOrg = dxBars; dxLoops = 0; dxFiredAny = false; if (dxPage >= dxPages()) dxPage = 0; }
    else dxQueued = (int8_t)pat;
}
static void dxGestSetNow(uint8_t pat) {   // GEST's SONG: at the transport's start, or stopped (from its step 1)
    dxEnsure();
    if (!dxMem) return;
    pat %= DX_PATS;
    dxCur = pat; dxQueued = -1; dxOrg = dxBars; dxLoops = 0; dxFiredAny = false; if (dxPage >= dxPages()) dxPage = 0;
}
static void dxGestQueueNow(uint8_t pat) { if (dxMem) dxQueued = (int8_t)(pat % DX_PATS); }   // (at a bar's start, before dxStepTick())
static void dxPyClearPat(uint8_t pat) {   // POLY off, every drum 16 steps of 1/16
    if (!dxPy) return;
    dxPy->on[pat] = 0; memset(dxPy->len[pat], 16, sizeof dxPy->len[pat]); memset(dxPy->rate[pat], DX_PY_RATE_DEF, sizeof dxPy->rate[pat]);
}
// A pattern emptied by the user: its steps and their settings only; its length, POLY (each drum's LONGUEUR / BASE) and groove are kept
// (2026-12-27, the owner: "quand je supprime un pattern, je veux garder les paramètres que j'ai set-up dans le menu F2 > beat"). dxGestClear() below resets all of it: GENE's, which writes a whole pattern.
static void dxPatEmpty(uint8_t pat) {
    dxEnsure();
    if (!dxMem) return;
    pat %= DX_PATS;
    memset(dxMem->st[pat], 0, sizeof dxMem->st[pat]);
    memset(dxMem->lk[pat], (uint8_t)DX_NOLOCK, sizeof dxMem->lk[pat]);
}
[[maybe_unused]] static void dxGestClear(uint8_t pat) {
    dxEnsure();
    if (!dxMem) return;
    pat %= DX_PATS;
    memset(dxMem->st[pat], 0, sizeof dxMem->st[pat]);
    memset(dxMem->lk[pat], (uint8_t)DX_NOLOCK, sizeof dxMem->lk[pat]);
    dxMem->len[pat] = g_seqInitLen;
    dxMem->groove[pat] = dxMem->drift[pat] = 0;
    dxPyClearPat(pat);
    if (pat == dxCur) dxPage = 0;
}
static void dxGestCopy(uint8_t src, uint8_t dst) {
    dxEnsure();
    if (!dxMem || src == dst) return;
    src %= DX_PATS; dst %= DX_PATS;
    memcpy(dxMem->st[dst], dxMem->st[src], sizeof dxMem->st[dst]);
    memcpy(dxMem->lk[dst], dxMem->lk[src], sizeof dxMem->lk[dst]);
    dxMem->len[dst] = dxMem->len[src];
    dxMem->groove[dst] = dxMem->groove[src]; dxMem->drift[dst] = dxMem->drift[src];
    if (dxPy) { dxPy->on[dst] = dxPy->on[src]; memcpy(dxPy->len[dst], dxPy->len[src], DX_PADS); memcpy(dxPy->rate[dst], dxPy->rate[src], DX_PADS); }
}
// GEST LIVE, at a bar's start (before dxStepTick(), which applies the queue at once): the next filled pattern of the grid's gn
static void dxGestLiveNext(int gn) {
    if (!dxMem || gn <= 0) return;
    for (int p = 1; p <= gn; p++) { const uint8_t c = (uint8_t)((dxCur + p) % gn); if (dxPatFilled(c)) { if (c != dxCur) dxQueued = (int8_t)c; return; } }
}
static void dxPatStep(int d) { dxEnsure(); if (dxMem) dxQueue((uint8_t)(((dxQueued >= 0 ? dxQueued : dxCur) + d + DX_PATS) % DX_PATS)); }
static uint8_t dxCurPat() { return dxCur; }
static uint8_t dxShownPat() { return (uint8_t)(dxQueued >= 0 ? dxQueued : dxCur); }   // (the pattern queued, else the one playing)
static bool dxPatFilled(uint8_t pat) {   // (MASTER's DRUMS track)
    if (!dxMem) return false;
    for (int p = 0; p < DX_PADS; p++) for (int st = 0; st < DX_STEPS; st++) if (dxMem->st[pat % DX_PATS][p][st] & DX_ON) return true;
    return false;
}
static void dxPatClear() {
    if (!dxMem) return;
    dxPatEmpty(dxCur);
    dxPage = 0;
    msgShow("PATTERN", "EFFACE");
}
// x2: every drum twice as long, the new half a copy of the first (unless it still holds what a /2 hid: it comes back); /2: the rest kept,
// silent. 8 .. 64.
static void dxLenChange(bool twice) {
    dxEnsure();
    if (!dxMem) return;
    if (dxPolyOn()) { bigPopupShow(DX_NAME "  POLY", "PAR DRUM", "B3: RYTHME K1"); return; }
    const uint8_t L = dxLen();
    if (twice && L * 2 > DX_STEPS) { bigPopupShow(DX_NAME "  LONGUEUR", "64 PAS", "LE MAXIMUM"); return; }
    if (!twice && L <= SEQ_DEF_LEN) { bigPopupShow(DX_NAME "  LONGUEUR", "8 PAS", "LE MINIMUM"); return; }
    bool back = false;
    if (twice) {
        for (int p = 0; p < DX_PADS && !back; p++) for (int s = L; s < 2 * L && !back; s++) back = dxMem->st[dxCur][p][s] || dxHasLock(dxCur, (uint8_t)p, (uint8_t)s);
        if (!back) for (int p = 0; p < DX_PADS; p++) for (int s = 0; s < L; s++) {
            dxMem->st[dxCur][p][L + s] = dxMem->st[dxCur][p][s];
            memcpy(dxMem->lk[dxCur][p][L + s], dxMem->lk[dxCur][p][s], 3);
        }
    }
    dxMem->len[dxCur] = (uint8_t)(twice ? L * 2 : L / 2);
    if (dxPage >= dxPages()) dxPage = 0;
    seqLenPopup(DX_NAME, dxMem->len[dxCur], twice, back);
}
// B1: the next 8 steps on the keys
static void dxPageNext() {
    dxPage = (uint8_t)((dxPage + 1) % dxPages());
    char v[12], sub[16]; snprintf(v, sizeof v, "%d / %d", dxPage + 1, dxPages()); snprintf(sub, sizeof sub, "PAS %d-%d", dxPage * 8 + 1, dxPage * 8 + 8);
    bigPopupShow(DX_NAME "  PAGE", v, sub);
}
// B3: the sound's next page (METAL 5, MACHINE 2, DRUMS / SAMPLE 1)
// (by drum and page: MPC's B3 edits its pads' drums with them, 2026-12-18)
static uint8_t dxSndPagesOf(uint8_t p) {
    if (!dxMem) return 1;
    switch (dxSrc(p)) { case DXS_METAL: return MT_PAGES; case DXS_MACH: case DXS_ACOU: return MC_PAGES; default: return 1; }
}
static const char* dxSndLabelOf(uint8_t p, uint8_t snd) {
    if (!dxMem) return "SON";
    switch (dxSrc(p)) { case DXS_METAL: return kMtPageName[snd % MT_PAGES]; case DXS_MACH: case DXS_ACOU: return kMcPageName[snd % MC_PAGES]; default: return "SON"; }
}
static const char* dxParNameOf(uint8_t p, uint8_t snd, int k) {
    switch (dxSrc(p)) {
        case DXS_METAL: return kMtParamName[snd % MT_PAGES][k];
        case DXS_MACH:  return kMcParamName[snd % MC_PAGES][k];
        case DXS_ACOU:  return kAcParamName[snd % MC_PAGES][k];
        case DXS_SMP:   return kDxSmpPar[k];
        default:        return kDxDrPar[k];
    }
}
// (POLY: the page RYTHME first, then the sound's: dxSnd 0 is RYTHME, dxSndReal() the sound's page)
static bool dxRyPage() { return dxPolyOn() && dxSnd == 0; }
static uint8_t dxSndReal() { return (uint8_t)(dxPolyOn() ? (dxSnd ? dxSnd - 1 : 0) : dxSnd); }
static uint8_t dxSndPages() { return (uint8_t)(dxSndPagesOf(dxSel) + (dxPolyOn() ? 1 : 0)); }
static const char* dxSndLabel() { return dxRyPage() ? "RYTHME" : dxSndLabelOf(dxSel, dxSndReal()); }
static void dxSndNext() { dxSnd = (uint8_t)((dxSnd + 1) % dxSndPages()); potPopupShow("PAGE", dxSndLabel()); }
static const char* dxParName(int k) { return dxRyPage() ? kDxPyName[k & 3] : dxParNameOf(dxSel, dxSndReal(), k); }
static void dxBankFlip() {
    dxSel ^= DX_MT;
    if (dxSnd >= dxSndPages()) dxSnd = 0;
    if (dxPage >= dxPages()) dxPage = 0;
    bigPopupShow(DX_NAME "  BANQUE", dxSel < DX_MT ? "1" : "2", dxSel < DX_MT ? "DRUMS 1-8" : "DRUMS 9-16");
}
static void dxAltPopup(uint8_t a, const char* what) { bigPopupShow(what, kDxAltName[a & 3], a == 0 ? "NORMAL" : a == 1 ? "UNE FOIS SUR DEUX" : a == 2 ? "HAUTEUR AU HASARD" : "DOUBLE"); }
static int dxFirstHeld() { for (int s = 0; s < DX_STEPS; s++) if (dxHeld >> s & 1) return s; return -1; }
// A drum's model changed (K4 on the first page): its sound from the new family's factory values (a METAL / MACHINE drum moved within
// its family keeps its settings / its tune and level), a SAMPLE drum gets a key and a sound drawn
static void dxSetModel(uint8_t pad, int m) {
    m = grvClamp(m, DX_MLO, DX_MODELS - 1);
    const uint8_t old = dxMem->model[pad], so = dxSrcOf(old), sn = dxSrcOf((uint8_t)m);
    if (m == old) return;
    if (sn == DXS_SMP && dxSmpCount(pad) >= DX_SMP_KEYS) { bigPopupShow(DX_NAME "  SAMPLE", "8 MAX", "8 DRUMS SAMPLE AU PLUS"); return; }
    dxMem->model[pad] = (uint8_t)m;
    switch (sn) {
        case DXS_METAL: {
            const uint8_t mm = (uint8_t)(m - DX_M_METAL);
            if (so != DXS_METAL) {   // the factory kit's drum of that model, else this drum's patch with it
                int j = -1;
                for (int i = 0; i < METAL_PADS && j < 0; i++) { MetalPatch t; mtFactoryPatch(i, t); if (t.model == mm) j = i; }
                mtFactoryPatch(j >= 0 ? j : pad, dxMem->mp[pad]);
            }
            dxMem->mp[pad].model = mm;
            break;
        }
        case DXS_MACH: {
            const float tune = dxMem->mc[pad].tune, lvl = dxMem->mc[pad].level;
            mcFactoryPatch(m - DX_M_MACH, dxMem->mc[pad]);
            if (so == DXS_MACH) { dxMem->mc[pad].tune = tune; dxMem->mc[pad].level = lvl; }
            break;
        }
        case DXS_ACOU: {
            const float tune = dxMem->mc[pad].tune, lvl = dxMem->mc[pad].level;
            acModelPatch(m - DX_M_ACOU, dxMem->mc[pad]);
            if (so == DXS_ACOU) { dxMem->mc[pad].tune = tune; dxMem->mc[pad].level = lvl; }
            break;
        }
        case DXS_SMP:
            dxMem->dPitch[pad] = 0; dxMem->dDecay[pad] = 63; dxMem->dLevel[pad] = 80;
            break;
        default:
            if (so != DXS_DRUM) { dxMem->dPitch[pad] = 0; dxMem->dDecay[pad] = 0; dxMem->dLevel[pad] = 80; }
            break;
    }
    if (so == DXS_SMP || sn == DXS_SMP) dxSmpAssign(false);
    if (sn == DXS_SMP && !dxMem->path[pad][0]) dxPick(pad, false);
    if (dxSnd >= dxSndPages()) dxSnd = 0;
    dxSendPad(pad);
}

// ==================== DRUMS: the hooks ====================
static CtrlLabels dxLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "BANQUE"};
    if (dxHeld) return {"PAGE", "PITCH", "DUREE", "NIVEAU", "COND", "PLAY", "FX", "REC", "BANQUE"};
    if (!dxMem) return {"PAGE", "-", "-", "-", "-", "PLAY", "FX", "REC", "BANQUE"};
    return {"PAGE", dxParName(0), dxParName(1), dxParName(2), dxParName(3), "PLAY", "FX", "REC", "BANQUE"};
}
static void dxEnter(uint8_t prev) { (void)prev; dxEnsure(); if (dxSnd >= dxSndPages()) dxSnd = 0; if (dxPage >= dxPages()) dxPage = 0; }
static void dxExit(uint8_t next) { (void)next; dxRec = false; dxJoyTune = 0.0f; dxJoyDecay = 1.0f; dxJoyOn = false; dxHeld = dxHeldEdit = dxHeldWasOn = 0; memset(dxKeyStep, 0, sizeof dxKeyStep); dxResetAsk = false; }
// F4 held 1 s: "KIT D'USINE ?" (the owner, 2026-12-10: "explorer pleins de choses [...] ne pas réussir à revenir aux drums originales");
// F4 again: the 16 drums' sounds back to the factory kit (models, METAL / MACHINE patches, pitch / length / level, samples, alterations
// armed, mutes), the patterns kept; anything else cancels. Not while a pattern's step uses FILL (F4 held is its fill).
static void dxResetKit() {
    if (!dxMem) return;
    if (dxpDir) dxpDir.close();
    dxpState = DXP_IDLE; dxpPad = -1; dxpQueue = 0;
    for (uint8_t i = 0; i < DX_PADS; i++) dxFactoryPad(i);
    dxSmpAssign(false);
    for (uint8_t i = 0; i < DX_PADS; i++) dxSendPad(i);
    dxSnd = 0;
    bigPopupShow(DX_NAME, "D'USINE", "LES 16 SONS REMIS");
}
static bool dxUsesFill() {
    for (int p = 0; p < DX_PADS; p++) for (int s = 0; s < dxLen(); s++)
        if (dxOn(dxCur, (uint8_t)p, (uint8_t)s)) { const uint8_t c = dxCond(dxCur, (uint8_t)p, (uint8_t)s); if (c == DXC_FILL || c == DXC_NFILL) return true; }
    return false;
}
static void dxResetPoll() {   // from dxTick (loop())
    const uint32_t now = millis();
    if (dxResetAsk) {
        if (now - dxResetAskMs > 5000) { dxResetAsk = false; return; }
        bigPopupShow("KIT D'USINE ?", "F4: OUI", "LES MOTIFS RESTENT");   // kept on screen while asked
        return;
    }
    if (g_physHeld[3] && g_physPressMs[3] && !g_physJoyUsed[3] && now - g_physPressMs[3] >= 1000 && !dxUsesFill()) {
        g_physJoyUsed[3] = true;   // (its release: no bank switch)
        dxResetAsk = true; dxResetAskMs = now;
    }
}
static void dxButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank
    if (!pressed) return;
    if (dxResetAsk) { dxResetAsk = false; if (btn == 3) dxResetKit(); else s_bigUntilMs = 0; return; }
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { dxRec = !dxRec; msgShow("REC", dxRec ? "ARME" : "OFF"); }
    if (btn == 3) dxBankFlip();
}
// HWV2's B1..B3: the steps' page (hidden at 8 steps), the drums' 2nd function (the alterations), the sound's page (a SAMPLE drum: a new
// sound; F4 held: the one before)
static bool dxModeBtn(int i, char* lbl, size_t n, bool act) {
    if (act && dxResetAsk) { dxResetAsk = false; s_bigUntilMs = 0; act = false; }   // (cancels, does nothing else)
    if (i == 0) {
        if (dxPages() <= 1) return false;
        if (act) dxPageNext();
        snprintf(lbl, n, "PAS%d-%d", dxPage * 8 + 1, dxPage * 8 + 8);
        return true;
    }
#ifdef GRVEP_HWV2
    if (i == 1) { if (act) hwv2SetPage(hwv2Page() ^ 2); snprintf(lbl, n, "%s", (hwv2Page() & 2) ? "ALTER" : "DRUMS"); return true; }
#endif
    if (i == 2) {
        if (dxMem && dxSrc(dxSel) == DXS_SMP) {
            const bool back = g_physHeld[3];
            if (act) {
                if (back) { g_physJoyUsed[3] = true; if (!dxSmpBack(dxSel)) bigPopupShow("SAMPLE", "--", "PAS DE SON AVANT"); }
                else { if (!sdReady) msgShow("SAMPLE", "PAS DE CARTE SD"); dxPick(dxSel, false); }
            }
            snprintf(lbl, n, "%s", back ? "AVANT" : "DE");
            return true;
        }
        if (act) dxSndNext();
        snprintf(lbl, n, "%s", dxSndLabel());
        return true;
    }
    return false;
}
static void dxRecHit(uint8_t pad);
static void dxKey(uint8_t row, uint8_t col, bool pressed) {
    dxEnsure();
    if (!dxMem || row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    if (dxResetAsk) { if (pressed) { dxResetAsk = false; s_bigUntilMs = 0; } return; }   // a key cancels the reset asked, nothing else
    const uint8_t c7 = (uint8_t)(KBD_COLS - 1 - col);
    if (row >= 2) {                                // a step: lit at its press; released untouched and lit before: off
        int8_t& ks = dxKeyStep[row - 2][col];
        uint8_t step;
        if (pressed) {
            step = (uint8_t)(dxPage * 8 + (row == 3 ? 0 : 8) + c7);
            if (step >= dxLen()) { ks = 0; return; }
            ks = (int8_t)(step + 1);
            dxStepKey[step] = (uint8_t)((row * 16 + col + 1) & 0xFF); dxStepUpMs[step] = 0;
        } else {                                   // (the step this key pressed, whatever the page / length now)
            if (!ks) return;
            step = (uint8_t)(ks - 1); ks = 0;
            if (!(dxHeld >> step & 1)) return;     // (already dropped by dxHeldSweep())
        }
        const uint64_t b = 1ull << step;
        uint8_t& v = dxMem->st[dxCur][dxSel][step];
        if (pressed) {
            dxHeld |= b; dxHeldEdit &= ~b;
            if (v & DX_ON) dxHeldWasOn |= b; else { dxHeldWasOn &= ~b; v = (uint8_t)(DX_ON | (dxMem->arm[dxSel] << 1)); }
            dxPressMs[step] = millis(); dxPressMoves[step] = g_kMoves;
        } else {
            if ((dxHeldWasOn & b) && !(dxHeldEdit & b) && !stepKeptOnRelease(dxPressMs[step], dxPressMoves[step])) {
                // a tap on a lit step with another alteration armed: it takes the armed one, its settings kept (the owner, 2026-12-10:
                // "50% sur case 1, puis RND sur case 1 [...] une case remplie de RND"); with the same one: off, its own settings and
                // condition with it
                if (dxAlt(dxCur, dxSel, step) != dxMem->arm[dxSel]) dxSetAlt(dxCur, dxSel, step, dxMem->arm[dxSel]);
                else { v = 0; memset(dxMem->lk[dxCur][dxSel][step], (uint8_t)DX_NOLOCK, 3); }
            }
            dxHeld &= ~b; dxHeldEdit &= ~b; dxHeldWasOn &= ~b;
        }
        return;
    }
    if (!pressed) return;
    const uint8_t pad = (uint8_t)((dxSel & DX_MT) + c7);   // the bank's drum under this key
    if (row == 1) {                                 // the alterations (B2)
        if (dxHeld) {                               // a step held: its own, cycled (several held: from the first's)
            const uint8_t a = (uint8_t)((dxAlt(dxCur, dxSel, (uint8_t)dxFirstHeld()) + 1) & 3);
            for (int s = 0; s < DX_STEPS; s++) if (dxHeld >> s & 1) dxSetAlt(dxCur, dxSel, (uint8_t)s, a);
            dxHeldEdit |= dxHeld;
            dxAltPopup(a, "PAS  ALTERATION");
            return;
        }
        if (g_physHeld[3]) {                        // F4 held: the drum muted
            g_physJoyUsed[3] = true;
            dxMem->mute[pad] ^= 1;
            bigPopupShow(dxPadName(pad), dxMem->mute[pad] ? "MUET" : "ACTIF", "");
            return;
        }
        dxSel = pad;
        dxMem->arm[pad] = (uint8_t)((dxMem->arm[pad] + 1) & 3);
        if (dxSnd >= dxSndPages()) dxSnd = 0;
        dxAltPopup(dxMem->arm[pad], dxPadName(pad));
        dxHitAlt(pad, dxMem->arm[pad], 0.9f, 0.0f, 1.0f);
        return;
    }
    // row 0: the bank's drums (F4 held: that pattern)
    if (g_physHeld[3]) { g_physJoyUsed[3] = true; dxQueue(c7); return; }
    dxSel = pad;
    if (dxSnd >= dxSndPages()) dxSnd = 0;
    if (dxPage >= dxPages()) dxPage = 0;
    dxHitAlt(pad, dxMem->arm[pad], 0.9f, 0.0f, 1.0f);
    dxRecHit(pad);
}
// REC: a drum struck by hand written on its nearest step, with its armed alteration (dxKey(); RACK's focus, src/modes/rack_modes.inc)
static void dxRecHit(uint8_t pad) {
    if (dxRec && drum2Playing && dxMem && pad < DX_PADS) {
        const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
        const bool next = millis() - drum2LastStepMs > stepMs / 2;
        uint8_t s;
        if (dxPolyOn()) {   // POLY: the drum's own nearest step (half a step later rounds up)
            const DxPyRate& rt = kDxPyRate[dxPy->rate[dxCur][pad] % DX_PY_RATES];
            const float f = grvClamp((float)(millis() - drum2LastStepMs) / (float)stepMs, 0.0f, 1.0f);
            const int64_t half = (int64_t)rt.num * 512 / rt.den;
            s = (uint8_t)(dxPyIdx(pad, dxPyPos((uint32_t)(f * 1023.0f)) + half) % max(1, (int)dxLenOf(pad)));
        } else s = (uint8_t)((dxPlayed + (next ? 1 : 0)) % dxLen());
        dxMem->st[dxCur][pad][s] = (uint8_t)(DX_ON | (dxMem->arm[pad] << 1));
    }
}
// The picked drum's value k on its sound page, as shown, and its place in its range. K4 on the first page: the model (one list).
static void dxFmtOf(uint8_t p, uint8_t dxSnd, int k, char* o, size_t n, float* norm) {
    const uint8_t src = dxSrc(p);
    if (dxSnd == 0 && k == 3) {
        const uint8_t m = dxMem->model[p];
        snprintf(o, n, "%s", dxModelName(m)); *norm = (m - DX_MLO) / (float)(DX_MODELS - 1 - DX_MLO); potEnum(DX_MODELS - DX_MLO);
        return;
    }
    if (src == DXS_METAL) { mtFmtP(dxMem->mp[p], kMtSlot[(dxSnd * 4 + k) % (MT_PAGES * 4)], o, n, norm); return; }
    if (src == DXS_MACH) { mcFmtP(dxMem->mc[p], (dxSnd % MC_PAGES) * 4 + k, o, n, norm); return; }
    if (src == DXS_ACOU) { acFmtP(dxMem->mc[p], (dxSnd % MC_PAGES) * 4 + k, o, n, norm); return; }
    switch (k) {
        case 0:  snprintf(o, n, "%+d DEMI", dxMem->dPitch[p]); *norm = (dxMem->dPitch[p] + 24) / 48.0f; break;
        case 1:
            if (src == DXS_SMP) { const float ms = dxSmpLenMs(dxMem->dDecay[p]); if (ms <= 0.0f) snprintf(o, n, "ENTIER"); else snprintf(o, n, "%dMS", (int)ms); }
            else snprintf(o, n, "x%.2f", powf(2.0f, dxMem->dDecay[p] / 32.0f));
            *norm = (dxMem->dDecay[p] + 64) / 127.0f; break;
        case 2:  snprintf(o, n, "%d%%", dxMem->dLevel[p]); *norm = dxMem->dLevel[p] / 100.0f; break;
        default: snprintf(o, n, "-"); *norm = 0.0f; break;
    }
}
// POLY's page RYTHME: the picked drum's value k as shown
static void dxRyFmt(int k, char* o, size_t n, float* norm) {
    const uint8_t pad = dxSel, L = dxLenOf(pad);
    switch (k) {
        case 0: snprintf(o, n, "%d PAS", L); *norm = (L - 1) / (float)(DX_PY_MAXLEN - 1); potEnum(DX_PY_MAXLEN); break;
        case 1: { const uint8_t rt = dxPy->rate[dxCur][pad] % DX_PY_RATES; snprintf(o, n, "%s", kDxPyRate[rt].name); *norm = rt / (float)(DX_PY_RATES - 1); potEnum(DX_PY_RATES); break; }
        case 2: { int c = 0; for (int st = 0; st < L; st++) c += dxOn(dxCur, pad, (uint8_t)st); snprintf(o, n, "%d / %d", c, L); *norm = c / (float)L; potEnum(L + 1); break; }
        default: { const uint8_t a = dxMem->arm[pad] & 3; snprintf(o, n, "%s", kDxAltName[a]); *norm = a / 3.0f; potEnum(4); break; }
    }
}
static void dxFmt(int k, char* o, size_t n, float* norm) { if (dxRyPage()) dxRyFmt(k, o, n, norm); else dxFmtOf(dxSel, dxSndReal(), k, o, n, norm); }
static void dxLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm) {
    const int v = dxLkVal(k, l);
    if (k == 0) { snprintf(o, n, "%+d DEMI", v); *norm = (v + 24) / 48.0f; }
    else if (k == 1) { snprintf(o, n, "x%.2f", exp2f(v / 8.0f)); *norm = (v + 24) / 48.0f; }
    else { snprintf(o, n, "%d%%", v); *norm = v / 100.0f; }
}
static void dxCondFmt(uint8_t c, char* o, size_t n, float* norm) { snprintf(o, n, "%s", kDxCondName[c % DXC_COUNT]); *norm = c / (float)(DXC_COUNT - 1); potEnum(DXC_COUNT); }
static void dxGrFmt(int k, char* o, size_t n, float* norm) {
    if (k == 0) { const uint8_t g = dxMem->groove[dxCur] % DX_GROOVES; snprintf(o, n, "%s", kDxGrooves[g].name); *norm = g / (float)(DX_GROOVES - 1); potEnum(DX_GROOVES); }
    else { snprintf(o, n, "%d%%", dxMem->drift[dxCur]); *norm = dxMem->drift[dxCur] / 100.0f; }
}
static bool dxPotLive(int i, char* out, size_t n, float* norm) {
    if (!dxMem || i < 0 || i > 3) return false;
    if (dxHeld) {
        if (i == 3) { dxCondFmt(dxCond(dxCur, dxSel, (uint8_t)dxFirstHeld()), out, n, norm); return true; }
        dxLkFmt(i, dxMem->lk[dxCur][dxSel][dxFirstHeld()], out, n, norm);
        return true;
    }
    if (g_physHeld[3] && i < 2) { dxGrFmt(i, out, n, norm); return true; }
    dxFmt(i, out, n, norm);
    return true;
}
// Drum p's value k on its sound page snd moved by d (a knob's rawDelta; acc its leftover): true when it changed (DRUMS, MPC's B3)
static bool dxSndEdit(uint8_t p, uint8_t dxSnd, int k, float d, float& acc) {
    const uint8_t src = dxSrc(p);
    if (dxSnd == 0 && k == 3) {                // the model, one list
        acc += d * (float)(DX_MODELS - DX_MLO) * 0.75f;
        const int m = (int)acc; acc -= (float)m;
        if (!m) return false;
        dxSetModel(p, (int)dxMem->model[p] + m);
    } else if (src == DXS_METAL) {
        mtEditP(dxMem->mp[p], kMtSlot[(dxSnd * 4 + k) % (MT_PAGES * 4)], d, acc);
        dxSendPad(p);
    } else if (src == DXS_MACH) {
        mcEditP(dxMem->mc[p], (dxSnd % MC_PAGES) * 4 + k, d, acc);
        dxSendPad(p);
    } else if (src == DXS_ACOU) {
        acEditP(dxMem->mc[p], (dxSnd % MC_PAGES) * 4 + k, d, acc);
        dxSendPad(p);
    } else {
        acc += d * (k == 0 ? 48.0f : k == 1 ? 127.0f : 100.0f);
        const int m = (int)acc; acc -= (float)m;
        if (!m || k == 3) return false;
        if (k == 0) dxMem->dPitch[p] = (int8_t)grvClamp(dxMem->dPitch[p] + m, -24, 24);
        else if (k == 1) dxMem->dDecay[p] = (int8_t)grvClamp(dxMem->dDecay[p] + m, -64, 63);
        else dxMem->dLevel[p] = (uint8_t)grvClamp(dxMem->dLevel[p] + m, 0, 100);
    }
    return true;
}
// REMPLISSAGE: the drum's hits brought to `target` one at a time, the steps set by hand left where they are. An added hit goes on the
// free step farthest from the others (ties: where the Euclidean spread of the new count has one); a removed one is the most crowded
// (ties: one that spread has not, then the last). From an empty drum: 16 steps, 4 hits = 1 5 9 13.
static void dxPyFill(uint8_t pad, int target) {
    const int n = dxLenOf(pad);
    target = grvClamp(target, 0, n);
    uint8_t* st = dxMem->st[dxCur][pad];
    int c = 0; for (int s = 0; s < n; s++) c += st[s] & DX_ON;
    auto euc = [n](int k, int s) { return k > 0 && (s * k) % n < k; };
    auto gap = [&](int s) {   // the distance to the nearest other hit (around the loop)
        int d = n;
        for (int t = 0; t < n; t++) if (t != s && (st[t] & DX_ON)) { const int a = abs(t - s), w = min(a, n - a); if (w < d) d = w; }
        return d;
    };
    while (c < target) {
        int pick = -1, bestKey = -1;
        for (int s = 0; s < n; s++) {
            if (st[s] & DX_ON) continue;
            const int key = gap(s) * 2 + (euc(target, s) ? 1 : 0);
            if (key > bestKey) { bestKey = key; pick = s; }
        }
        if (pick < 0) break;
        st[pick] = (uint8_t)(DX_ON | (dxMem->arm[pad] << 1));
        memset(dxMem->lk[dxCur][pad][pick], (uint8_t)DX_NOLOCK, 3);
        c++;
    }
    while (c > target) {
        int pick = -1, bestKey = -1;
        for (int s = 0; s < n; s++) {
            if (!(st[s] & DX_ON)) continue;
            const int key = (n - gap(s)) * 2 + (euc(target, s) ? 0 : 1);
            if (key >= bestKey) { bestKey = key; pick = s; }
        }
        if (pick < 0) break;
        st[pick] = 0;
        memset(dxMem->lk[dxCur][pad][pick], (uint8_t)DX_NOLOCK, 3);
        c--;
    }
}
static void dxRyEdit(int k, int m) {
    const uint8_t pad = dxSel, L = dxLenOf(pad);
    switch (k) {
        case 0: dxPy->len[dxCur][pad] = (uint8_t)grvClamp(L + m, 1, DX_PY_MAXLEN); if (dxPage >= dxPages()) dxPage = (uint8_t)(dxPages() - 1); break;
        case 1: dxPy->rate[dxCur][pad] = (uint8_t)grvClamp(dxPy->rate[dxCur][pad] + m, 0, DX_PY_RATES - 1); break;
        case 2: { int c = 0; for (int st = 0; st < L; st++) c += dxOn(dxCur, pad, (uint8_t)st); dxPyFill(pad, c + m); break; }
        default: {
            const uint8_t a = (uint8_t)grvClamp((int)(dxMem->arm[pad] & 3) + m, 0, 3);
            dxMem->arm[pad] = a;
            for (int st = 0; st < L; st++) if (dxOn(dxCur, pad, (uint8_t)st)) dxSetAlt(dxCur, pad, (uint8_t)st, a);
            break;
        }
    }
    if ((k == 0 || k == 1) && dxRun && drum2Playing) dxPyLast[pad] = dxPyIdx(pad, dxPyPos(0));   // (a new scale: no hit until its next step)
}
// The BEAT panel's line POLY: the current pattern switched. On: each drum starts at the pattern's length in 16ths (it plays the same);
// off: the classic sequencer (each drum's length / base kept for the next time).
static void dxPolyToggle() {
    dxEnsure();
    if (!dxMem || !dxPy) return;
    const uint8_t on = !dxPy->on[dxCur];
    if (on) {
        bool fresh = true;
        for (int p = 0; p < DX_PADS && fresh; p++) fresh = dxPy->len[dxCur][p] == 16 && dxPy->rate[dxCur][p] == DX_PY_RATE_DEF;
        if (fresh) memset(dxPy->len[dxCur], min((int)dxMem->len[dxCur], DX_PY_MAXLEN), DX_PADS);
    }
    dxPy->on[dxCur] = on;
    dxSnd = 0;
    if (dxPage >= dxPages()) dxPage = 0;
    if (on && dxRun && drum2Playing) { const int64_t pos = dxPyPos(0); for (uint8_t p = 0; p < DX_PADS; p++) dxPyLast[p] = dxPyIdx(p, pos); }
}
static void dxPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    dxEnsure();
    if (!dxMem) return;
    if (dxHeld) {                                  // a step held + K1-K3: its own pitch / length / level, K4 its condition
        static const char* const kN[4] = {"PAS PITCH", "PAS DUREE", "PAS NIVEAU", "PAS COND"};
        for (int k = 0; k < 4; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            dxLkAcc[k] += d * (k == 2 ? 100.0f : k == 3 ? (float)DXC_COUNT : 48.0f);
            const int m = (int)dxLkAcc[k]; dxLkAcc[k] -= (float)m;
            if (!m) continue;
            const uint8_t c0 = dxCond(dxCur, dxSel, (uint8_t)dxFirstHeld());
            for (int s = 0; s < DX_STEPS; s++) if (dxHeld >> s & 1) {
                if (k == 3) { dxSetCond(dxCur, dxSel, (uint8_t)s, (uint8_t)grvClamp((int)c0 + m, 0, DXC_COUNT - 1)); continue; }
                int8_t* l = dxMem->lk[dxCur][dxSel][s];
                l[k] = (int8_t)(k == 2 ? grvClamp(dxLkVal(2, l) + m, 0, 100) : grvClamp(dxLkVal(k, l) + m, -24, 24));
            }
            dxHeldEdit |= dxHeld;
            char vb[16]; float nm;
            if (k == 3) dxCondFmt(dxCond(dxCur, dxSel, (uint8_t)dxFirstHeld()), vb, sizeof vb, &nm);
            else dxLkFmt(k, dxMem->lk[dxCur][dxSel][dxFirstHeld()], vb, sizeof vb, &nm);
            potPopupShow(kN[k], vb);
        }
        return;
    }
    if (g_physHeld[3]) {                           // F4 held + K1 / K2: the pattern's groove / drift
        for (int k = 0; k < 2; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            g_physJoyUsed[3] = true;   // (F4's release does not switch the bank)
            dxGrAcc[k] += d * (k == 0 ? (float)DX_GROOVES : 100.0f);
            const int m = (int)dxGrAcc[k]; dxGrAcc[k] -= (float)m;
            if (!m) continue;
            if (k == 0) dxMem->groove[dxCur] = (uint8_t)grvClamp((int)dxMem->groove[dxCur] + m, 0, DX_GROOVES - 1);
            else dxMem->drift[dxCur] = (uint8_t)grvClamp((int)dxMem->drift[dxCur] + m, 0, 100);
            dxGrooveCycle();
            char vb[16]; float nm; dxGrFmt(k, vb, sizeof vb, &nm);
            potPopupShow(k == 0 ? "GROOVE" : "DRIFT", vb);
        }
        return;
    }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        if (dxRyPage()) {
            float& acc = potAcc(3 + k, DX_MODE * 4096 + 63 * 64 + dxSel);
            static const float kPer[4] = {(float)DX_PY_MAXLEN, (float)DX_PY_RATES, 16.0f, 4.0f};
            acc += d * kPer[k] * (k == 2 ? (float)dxLenOf(dxSel) / 16.0f : 1.0f);
            const int m = (int)acc; acc -= (float)m;
            if (!m) continue;
            dxRyEdit(k, m);
            char vb[16]; float nm; dxRyFmt(k, vb, sizeof vb, &nm);
            potPopupShow(kDxPyName[k], vb);
            continue;
        }
        if (dxSndEdit(dxSel, dxSndReal(), k, d, potAcc(3 + k, DX_MODE * 4096 + dxSnd * 64 + dxSel))) {
            char vb[16]; float nm; dxFmt(k, vb, sizeof vb, &nm);
            potPopupShow(dxParName(k), vb);
        }
    }
}
// The joystick alone (the owner, 2026-12-09: "comme pour l'ancien mode DRUMS, un trigger qui répète le drums, en fréquence et en
// pitch"; DRUM2's drumJoyTick()): pushed past 0.3, the picked drum hits again and again: JX its pitch (+-12 semitones), JY the
// rate on the tempo (down 1/4, 1/8, the centre 1/16, 1/16 triplets, up 1/32). Not recorded in the pattern. jy: positive = up.
static void dxJoySet(float jx, float jy) {
    static const uint8_t kDiv[5] = {1, 2, 4, 6, 8};   // hits a beat
    dxJoyOn = fmaxf(fabsf(jx), fabsf(jy)) >= 0.3f;
    dxJoyTune = fabsf(jx) < 0.15f ? 0.0f : (float)lroundf((jx - (jx > 0 ? 0.15f : -0.15f)) / 0.85f * 12.0f);
    dxJoyDecay = kDiv[jy < -0.7f ? 0 : jy < -0.35f ? 1 : jy <= 0.35f ? 2 : jy <= 0.7f ? 3 : 4];
}
static void dxJoyBurst() {
    if (!dxJoyOn || !dxMem) return;
    const unsigned long now = millis();
    if (dxJoyNextMs && (long)(now - dxJoyNextMs) < 0) return;
    if (!dxMem->mute[dxSel]) dxHit(dxSel, 0.85f, dxJoyTune, 1.0f);
    dxJoyHits++;
    dxJoyNextMs = now + (unsigned long)fmaxf(10.0f, 60000.0f / bpmF() / dxJoyDecay);
}
static void dxHeldSweep() {   // a held step whose key has been up 0.5 s: dropped (its release lost), no tap effect
    if (!dxHeld) return;
    const uint32_t now = millis();
    for (int st = 0; st < DX_STEPS; st++) if (dxHeld >> st & 1) {
        const int k = dxStepKey[st] - 1;
        const bool down = k >= 0 && (k >> 4) < KBD_ROWS && (k & 15) < KBD_COLS && keyState[k >> 4][k & 15];
        if (down) { dxStepUpMs[st] = 0; continue; }
        if (!dxStepUpMs[st]) { dxStepUpMs[st] = now | 1u; continue; }
        if (now - dxStepUpMs[st] < 500) continue;
        const uint64_t b = 1ull << st;
        dxHeld &= ~b; dxHeldEdit &= ~b; dxHeldWasOn &= ~b; dxStepUpMs[st] = 0;
        for (int r = 0; r < 2; r++) for (int c = 0; c < KBD_COLS; c++) if (dxKeyStep[r][c] == st + 1) dxKeyStep[r][c] = 0;
    }
}
static void dxTick() {
    dxResetPoll();
    dxHeldSweep();
    // the joystick alone: the picked drum's burst (dxJoyBurst()); F4 held: the patterns (JX), clear (JY down)
    static bool hx = false, hy = false;
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = constrain(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (fm1ClearAsk) {
        if (!fm1ClearByEnc) { if (jx < -0.6f) fm1ClearSel = 0; else if (jx > 0.6f) fm1ClearSel = 1; }
        return;
    }
    if (seqLenJoy()) { dxJoyOn = false; return; }   // F2 held + JY: x2 / /2
    if (joyUnderHold(3)) {
        if (fabsf(jx) > 0.6f) { if (!hx) dxPatStep(jx > 0 ? 1 : -1); hx = true; } else hx = false;
        if (jy > 0.6f) { if (!hy) fm1ClearAskOpen(10); hy = true; } else hy = false;
        dxJoyOn = false;
        return;
    }
    hx = hy = false;
    if (menuOpen || s_overlay != OVERLAY_NONE || g_physHeld[0] || g_physHeld[1] || g_physHeld[2] || g_physHeld[3]) { dxJoyOn = false; dxJoyNextMs = 0; return; }
    // (the stick at rest: an automation's place, src/auto_rec.inc: it plays the burst again)
    const bool rest = fabsf(jx) < 0.08f && fabsf(jy) < 0.08f;
    dxJoySet(rest && g_autoJoyOn[0] ? g_autoJoyVal[0] : jx, -(rest && g_autoJoyOn[1] ? g_autoJoyVal[1] : jy));
    if (!dxJoyOn) dxJoyNextMs = 0;
    dxJoyBurst();
}
static int dxGridRows() { const int n = dxPages(); return n <= 1 ? 1 : n <= 2 ? 2 : n <= 4 ? 4 : 8; }
static const uint8_t kDxCol[8] = {GC_RED, GC_ORANGE, GC_YELLOW, GC_LIME, GC_CYAN, GC_BLUE, GC_VIOLET, GC_PINK};
static const uint8_t kDxFamCol[4] = {GC_ORANGE, GC_SAND, GC_TEAL, GC_LIME};   // DRUMS METAL MACHINE SAMPLE
static void dxDraw(char* buf, size_t bufN) {
    dxEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (dxQueued >= 0) snprintf(buf, bufN, DX_NAME " %s %d  P%d>P%d", drum2Playing ? "[>]" : "[ ]", bpm, dxCur + 1, dxQueued + 1);
    else               snprintf(buf, bufN, DX_NAME " %s %d  P%d", drum2Playing ? "[>]" : "[ ]", bpm, dxCur + 1);
    oled.drawStr(0, 7, buf);
    if (!dxMem) { oled.setFont(u8g2_font_6x10_tf); oled.drawStr(22, 60, "MEMOIRE PLEINE"); return; }   // (the sequencers' reserve: audioModeMem())
    const uint8_t L = dxLen(), sp = dxSel;
    if (dxPolyOn()) snprintf(buf, bufN, "POLY %d", L);   // (its base: on the page RYTHME)
    else if (dxMem->groove[dxCur]) snprintf(buf, bufN, "%s %d PAS", kDxGrooves[dxMem->groove[dxCur] % DX_GROOVES].name, L);
    else snprintf(buf, bufN, "%d PAS", L);
    oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    oled.drawHLine(0, 9, 128);
#ifndef GRVEP_HWV2
    drawBtnRow(DX_MODE, 17);
    const int gTop = 18;
#else
    const int gTop = 11;
#endif
    // the picked drum's whole pattern, rows of 8: the keys' row marked, the step playing inverted, its alteration a letter, a step with
    // its own settings a line under it, one with a condition a dot in its corner (rows tall enough)
    const int nRows = dxGridRows();
    const int pitch = min(15, (47 - gTop) / nRows), ch = pitch - 1;
    const int gY = gTop + (nRows == 1 ? 7 : 0);
    oled.setFont(u8g2_font_4x6_tf);
    for (int r = 0; r < nRows; r++) {
        const int cy = gY + r * pitch;
        if (r == dxPage) { const int my = cy + ch / 2; oled.drawTriangle(1, my - min(3, ch / 2 + 1), 1, my + min(3, ch / 2 + 1), 6, my); }
        for (int sc = 0; sc < 8; sc++) {
            const uint8_t step = (uint8_t)(r * 8 + sc);
            const int cx = 8 + sc * 15;
            if (step >= L) { oled.drawPixel(cx + 7, cy + ch / 2); continue; }
            const bool on = dxOn(dxCur, sp, step);
            const bool cur = drum2Playing && step == dxPlayedOf(sp);
            const int bh = ch >= 9 ? ch - 3 : ch;
            if (on) oled.drawBox(cx, cy, 14, bh);
            else if (bh >= 5) oled.drawFrame(cx, cy, 14, bh);
            else oled.drawHLine(cx + 4, cy + bh / 2, 6);
            const uint8_t a = on ? dxAlt(dxCur, sp, step) : 0;
            if (a && bh >= 7) {                    // its alteration: 5 / R / 2, cut out of the box
                static const char kAltCh[4][2] = {"", "5", "R", "2"};
                oled.setDrawColor(0); oled.drawStr(cx + 5, cy + bh / 2 + 3, kAltCh[a]); oled.setDrawColor(1);
            } else if (a) { oled.setDrawColor(0); oled.drawPixel(cx + 7, cy + bh / 2); oled.setDrawColor(1); }
            if (on && dxCond(dxCur, sp, step) && bh >= 5) { oled.setDrawColor(0); oled.drawBox(cx + 11, cy + 1, 2, 2); oled.setDrawColor(1); }
            if (cur) { oled.setDrawColor(2); oled.drawBox(cx, cy, 14, bh); oled.setDrawColor(1); }
            if (ch >= 9 && on && dxHasLock(dxCur, sp, step)) oled.drawHLine(cx + 2, cy + ch - 1, 10);
            if ((dxHeld >> step & 1) && bh >= 5) { oled.setDrawColor(2); oled.drawFrame(cx + 2, cy + 1, 10, bh - 2); oled.setDrawColor(1); }
        }
    }
    oled.drawHLine(0, 47, 128);
    // the bank's 8 drums: name, inverted when picked, struck out when muted, flashing when hit
    const uint8_t bank = (uint8_t)(sp & DX_MT);
    const unsigned long now = millis();
    for (uint8_t c = 0; c < 8; c++) {
        const uint8_t p = (uint8_t)(bank + c);
        const int cx = c * 16;
        if (p == sp) { oled.drawBox(cx, 49, 15, 9); oled.setDrawColor(0); }
        else oled.drawFrame(cx, 49, 15, 9);
        const char* pn = dxPadName(p);
        char nm[4] = {pn[0], pn[0] ? pn[1] : (char)0, pn[0] && pn[1] ? pn[2] : (char)0, 0};   // (char: clang, the web build)
        oled.drawStr(cx + 2, 56, nm);
        if (dxMem->mute[p]) oled.drawLine(cx + 1, 57, cx + 13, 50);
        if (now - dxFlashMs[p] < 120) oled.drawHLine(cx + 2, 57, 11);
        oled.setDrawColor(1);
    }
    const uint8_t src = dxSrc(sp);
    oled.setFont(u8g2_font_6x10_tf);
    if (src == DXS_SMP) {
        const bool busy = dxpPad == (int8_t)sp || (dxpQueue & (1u << sp)) || (dxMem->path[sp][0] && !dxLoaded[sp]);
        snprintf(buf, bufN, "%.13s%s", dxMem->path[sp][0] ? dxFileName(sp) : "(AUCUN)", busy ? "..." : "");
    } else {   // its name, then its model's when they differ (the factory drum named after its model: once)
        const char* pn = dxPadName(sp); const char* mn = dxModelName(dxMem->model[sp]);
        snprintf(buf, bufN, "%s %s", pn, (src == DXS_METAL || src == DXS_MACH || src == DXS_ACOU) && strcmp(pn, mn) ? mn : "");
    }
    oled.drawStr(0, 68, buf);
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "ALT %s", kDxAltName[dxMem->arm[sp] & 3]);
    oled.drawStr(0, 77, buf);
    oled.drawRBox(86, 60, 42, 10, 2);
    oled.setDrawColor(0); oled.drawStr(89, 68, dxSndLabel()); oled.setDrawColor(1);
    oled.drawStr(86, 77, dxFamilyName(dxMem->model[sp]));
    for (int k = 0; k < 4; k++) {
        char v[16]; float nm;
        if (dxHeld) {
            static const char* const kN[4] = {"PAS PITCH", "PAS DUREE", "PAS NIV.", "PAS COND"};
            if (k < 3) dxLkFmt(k, dxMem->lk[dxCur][sp][dxFirstHeld()], v, sizeof v, &nm);
            else dxCondFmt(dxCond(dxCur, sp, (uint8_t)dxFirstHeld()), v, sizeof v, &nm);
            snprintf(buf, bufN, GRV_POT_FMT " %-9s %s", GRV_POT_NUM(k), kN[k], v);
        } else if (g_physHeld[3] && k < 2) {
            dxGrFmt(k, v, sizeof v, &nm);
            snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), k == 0 ? "GROOVE" : "DRIFT", v);
        } else {
            dxFmt(k, v, sizeof v, &nm);
            snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), dxParName(k), v);
        }
        oled.drawStr(0, 88 + k * 8, buf);
    }
    oled.setFont(u8g2_font_4x6_tf);
    if (dxRec) { oled.drawRBox(0, 114, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(3, 120, "REC"); oled.setDrawColor(1); }
    oled.drawStr(26, 120, src == DXS_SMP ? "B3 DE  F4+B3 AVANT  F4+K1 GROOVE" : "F4 BANQUE  F4+K1 GROOVE");
    colRect(0, 11, 128, 36, kDxCol[sp & 7]);
    for (int c = 0; c < 8; c++) colRect(c * 16, 48, 16, 10, kDxCol[c]);
    colRect(0, 59, 84, 20, kDxCol[sp & 7]);
    colRect(84, 59, 44, 20, kDxFamCol[src & 3]);
    for (int k = 0; k < 4; k++) colRect(0, 81 + k * 8, 128, 8, GC_POT(k));
    if (dxRec) colRect(0, 113, 24, 8, GC_RED);
    colRect(24, 113, 104, 8, GC_GREY);
}
static bool dxPadUsed(uint8_t pad) {
    for (int s = 0; s < dxLenOf(pad); s++) if (dxOn(dxCur, pad, (uint8_t)s)) return true;
    return false;
}
static const uint8_t kDxAltHue[4] = {80, 40, 213, 128};   // NRM, 50% amber, RND magenta, DBL cyan (DRUMS's)
static void dxLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= KBD_GRID_IDX) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        if (!dxMem) { leds[li] = CHSV(0, 0, 0); continue; }
        const uint8_t col7 = (uint8_t)(KBD_COLS - 1 - c), pad = (uint8_t)((dxSel & DX_MT) + col7), hue = (uint8_t)((pad & 7) * 32);
        if (r >= 2) {
            const uint8_t step = (uint8_t)(dxPage * 8 + (r == 3 ? 0 : 8) + col7), ph = (uint8_t)((dxSel & 7) * 32);
            if (step >= dxLen()) { leds[li] = CHSV(0, 0, 0); continue; }
            const bool on = dxOn(dxCur, dxSel, step), cur = drum2Playing && step == dxPlayedOf(dxSel);
            const uint8_t a = on ? dxAlt(dxCur, dxSel, step) : 0;
            if (keyState[r][c])  leds[li] = CHSV(ph, 200, 255);
            else if (cur && on)  leds[li] = CHSV(0, 0, 255);
            else if (on && (dxHasLock(dxCur, dxSel, step) || dxCond(dxCur, dxSel, step))) leds[li] = CHSV(0, 0, 150);   // its own settings: white
            else if (on && a)    leds[li] = CHSV(kDxAltHue[a], 240, 140);              // an alteration: its colour
            else if (cur)        leds[li] = CHSV(ph, 255, 80);
            else if (on)         leds[li] = CHSV(ph, 240, 140);
            else                 leds[li] = CHSV(ph, 220, 10);
        } else if (r == 1) {                          // the alterations each drum's key arms
            const uint8_t a = dxMem->arm[pad] & 3;
            if (keyState[r][c]) leds[li] = CHSV(kDxAltHue[a], 200, 255);
            else if (dxMem->mute[pad]) leds[li] = CHSV(0, 255, 30);
            else leds[li] = CHSV(kDxAltHue[a], a ? 230 : 120, pad == dxSel ? 140 : 40);
        } else {
            if (keyState[r][c] || now - dxFlashMs[pad] < 80) leds[li] = CHSV(hue, 180, 255);
            else if (dxMem->mute[pad]) leds[li] = CHSV(0, 255, 20);
            else if (pad == dxSel) leds[li] = CHSV(hue, 200, 120);
            else if (dxPadUsed(pad)) leds[li] = CHSV(hue, 220, 70); // (70, not 40: FastLED squares the value on the board, 40 -> 6 on one channel for a pure hue (pads 1 / 7 / 11) but 3 + 3 for the others: those three stood out, 2026-12-23)
            else                   leds[li] = CHSV(0, 0, 0);
        }
    }
}
// After a project's load: the sounds sent, the sample drums' keys and files again
static void dxAfterLoad() {
    if (!dxMem) return;
    for (uint8_t p = 0; p < DX_PADS; p++) { dxSendPad(p); dxWantPlay[p] = false; }
    memset(dxSmpKey, -1, sizeof dxSmpKey);
    dxSmpAssign(true);
    dxQueued = -1;
}
// The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 the length, 4 the keys' page (1-based),
// 5 the sound's page, 6 the picked drum's armed alteration, 7 step 1's alteration, 8 hits played since the start, 9 the bank (0: drums
// 1-8, 1: 9-16), 10 the picked drum muted, 11 REC, 12 step 1's pitch + 100, 13 the picked drum's steps with settings of their own,
// 14 the picked METAL drum's METAL model / else its level, 15 its model (one list), 16 step 1's condition, 17 the pattern's groove,
// 18 its drift, 19 the picked drum's sample loaded, 20 steps a condition kept silent, 21 the last scheduled step's offset + 1000 (ms),
// 22 the sample drums with a file, 23 the draw busy, 24 the picked drum's history
uint32_t simtDrums2(int k) {
    if (!dxMem) dxEnsure();
    if (!dxMem) return 0;
    switch (k) {
        case 0: return dxCur + 1u;
        case 1: return dxSel + 1u;
        case 2: { uint32_t n = 0; for (int s = 0; s < DX_STEPS; s++) n += dxOn(dxCur, dxSel, (uint8_t)s); return n; }
        case 3: return dxLen();
        case 4: return dxPage + 1u;
        case 5: return dxSnd;
        case 6: return dxMem->arm[dxSel];
        case 7: return dxAlt(dxCur, dxSel, 0);
        case 8: return dxHits;
        case 9: return dxSel < DX_MT ? 0u : 1u;
        case 10: return dxMem->mute[dxSel];
        case 11: return dxRec ? 1u : 0u;
        case 12: return (uint32_t)(dxLkVal(0, dxMem->lk[dxCur][dxSel][0]) + 100);
        case 13: { uint32_t n = 0; for (int s = 0; s < DX_STEPS; s++) n += dxOn(dxCur, dxSel, (uint8_t)s) && dxHasLock(dxCur, dxSel, (uint8_t)s); return n; }
        case 14: return dxIsMetal(dxSel) ? (uint32_t)dxMem->mp[dxSel].model : dxMem->dLevel[dxSel];
        case 15: return dxMem->model[dxSel];
        case 16: return dxCond(dxCur, dxSel, 0);
        case 17: return dxMem->groove[dxCur];
        case 18: return dxMem->drift[dxCur];
        case 19: return dxLoaded[dxSel] ? 1u : 0u;
        case 20: return dxCondSkips;
        case 21: return (uint32_t)(dxLastOff + 1000);
        case 22: { uint32_t n = 0; for (int p = 0; p < DX_PADS; p++) n += dxMem->model[p] == DX_M_SMP && dxMem->path[p][0]; return n; }
        case 23: return (dxpState != DXP_IDLE || dxpQueue) ? 1u : 0u;
        case 24: return dxPk ? dxPk->histN[dxSel] : 0u;
        case 27: return dxJoyHits;
        case 29: return dxPatFilled(dxCur) ? 1u : 0u;   // (GEST's DRUMS row)
        case 30: return dxPolyOn() ? 1u : 0u;            // POLY: on, the picked drum's base (kDxPyRate's index), its hits, its step playing
        case 31: return dxPy ? dxPy->rate[dxCur][dxSel] : 0u;
        case 32: return dxPyHitsOf[dxSel];
        case 33: return dxPyPlayed[dxSel] + 1u;
        case 28: return (uint32_t)dxJoyDecay;
        case 26: return (uint32_t)__builtin_popcountll(dxHeld);
        case 25: return (uint32_t)(dxMem->dPitch[dxSel] + 100);   // a DRUMS / SAMPLE drum's own pitch (K1 on SON)
    }
    return 0;
}
// The runner's seq16: DRUMS's patterns of 8 already made go to 16 (the tests written for 16 steps)
void dxSeq16() { if (dxMem) for (int p = 0; p < DX_PATS; p++) if (dxMem->len[p] == 8) dxMem->len[p] = 16; }
// The runner's dxmodel / dxset: the picked drum's model (one list); a file on it (a test's fixed sound instead of a draw)
void simtDrums2Model(int m, int drum) { dxEnsure(); if (dxMem) dxSetModel(drum >= 0 && drum < DX_PADS ? (uint8_t)drum : dxSel, m); }   // (drum -1: the picked one)
bool simtDrums2Sample(const char* path) {
    dxEnsure();
    if (!dxMem) return false;
    if (dxMem->model[dxSel] != DX_M_SMP) { dxpQueue |= (uint16_t)(1u << dxSel); dxSetModel(dxSel, DX_M_SMP); }
    if (dxMem->model[dxSel] != DX_M_SMP) return false;
    dxpQueue &= (uint16_t)~(1u << dxSel);
    if (dxpPad == (int8_t)dxSel) { if (dxpDir) dxpDir.close(); dxpState = DXP_IDLE; dxpPad = -1; }
    if (dxPickEnsure() && dxMem->path[dxSel][0]) dxHistPush(dxSel, dxMem->path[dxSel]);
    dxSmpSet(dxSel, path, false);
    return true;
}

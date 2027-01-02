// MODE_MPC ("MPC"): finger drumming, drum and bass (2026-12-16, the owner: "un mode MPC. Prenant entièrement utilisation du côté finger
// drumming de l'objet [...] tapoter afin de générer des rythmes et des FX en mode drum and bass [...] des touches où à l'appui et au
// relâchement, un son est produit permettant de multiplier les sons joués et la réactivité"; picked: a mode of its own, DRUMS's kit, a
// sound on the press and one on the release set per key, a row of FX held).
//
// 2026-12-18 (the owner: "retire la ligne de FX, je veux du charley, c'est à dire une cymbal qui s'ouvre et qui se ferme selon l'appui
// de la touche"): the top row = 4 CHARLEY pads (13..16, `mpIsHat()`): the press opens the hat (it rings while held: a long DUREE), the
// release closes it (its sound choked over JEU's K2 FERMETURE ms, `dxChoke()`, then the release's chick if it has one); recorded and played
// back the same. The FX row below is gone (its code kept, never reached: structure/CLEANUP.md 3a16).
// Until then: the 4 x 4 (COLS layout): the top row = 4 FX active while held, the 12 keys below = 12 pads (pad 1 bottom-left, as on an MPC):
//   ROLL     the pads held (none: the last one struck) repeated on the tempo's grid, 1/16 by default (JEU's K2), the joystick's Y
//            faster / slower; recorded as hits when REC records
//   FILTRE   the master FILT as a low-pass opening over half a bar (the punch's LP SWEEP, its ramp done here: the punch grid is not open)
//   STUTTER  the punch looper's 1/16 loop of what just played
//   STOP     the punch's TAPESTOP
// Each pad plays one of DRUMS's 16 drums at its press (APPUI) and another, or none, at its release (RELACHE), each its pitch, level and
// length: one finger plays two sounds (a closed hat down, a softer one up: 16ths at the speed of 8ths). The factory kit is drum and bass.
// The keys play at once (dxHit() from the keys' task, as DRUMS's); they also queue the hit for loop() (mpQ*), which records it.
// REC (F2) records the taps on the shared clock into the loop playing (A..D, encoder B; 1 / 2 / 4 bars, B3): a press and its release
// each an event, quantized to K1's grid (the release keeps its gap from the press: the gesture stays); a REC armed while stopped starts
// the clock at the first tap. The loops play on the shared clock in every mode (mpLoopTick()). B2 undoes the last pass (each REC pass,
// each turn of the loop while recording, is a "take"); encoder B pushed: SUPPRIMER (the whole loop).
// B1 the page: JEU (K1 QUANT, K2 ROLL, K3 LONGUEUR, K4 NIVEAU), APPUI / RELACHE (the last pad struck's: K1 SON, K2 PITCH, K3 NIVEAU,
// K4 DUREE). The joystick's X bends every hit +-12 semitones. F4 the drums' bank (2026-12-19, the owner: "je veux que le F4
// vienne changer les drums": DRUMS's sounds 1-8 <-> 9-16 on every pad, its settings kept; `mpMap()`); the metronome is BEAT's panel's. F2 twice: BEAT (MESURES 1 / 2 / 4, groove, swing) as
// in the sequencers. B3 (2026-12-18, the owner: "je veux que B3 servent à accéder aux paramètres du drum en cours, comme dans DRUMS, et
// que le réglage de X bar se fasse via F2 menu double clic"): the DRUM page = the last pad struck's drum (its release's from RELACHE) on
// DRUMS's own sound pages (K4 the model on the first, METAL 5 pages, MACHINE 2: B3 again the next, past the last back where it was);
// it edits DRUMS's kit itself (MPC plays DRUMS's 16 drums).

// MPC2 (2026-12-23, the owner: "je veux un MPC2 se basant sur les drums réalistes de DRUMS2"): this file compiled again inside namespace
// dx2 (main.cpp, MP_INST2), so dxHit() / dxChoke() / dxMem... are DRUMS2's: its pads play DRUMS2's ACOUSTIC kit, its charleys DRUMS2's
// hats / ride / crash (no METAL cymbals: mpIsCy() is false, the sounds stop at DRUMS2's 16), its own loops, kit and state.
#ifdef MP_INST2
#define MP_MODE MODE_MPC2
#define MP_NAME "MPC2"
#define MP_ACOU 1
#define MP_Q    ::dx2::      // (a call with a MetalPatch argument: its argument-dependent lookup also finds MPC's)
#else
#define MP_MODE MODE_MPC
#define MP_NAME "MPC"
#define MP_ACOU 0
#define MP_Q
#endif
#define MP_PADS   16             // (12 until 2026-12-18: + the top row's 4 charleys)
#define MP_HAT0   12             // the first charley pad
#define MP_FX     4
#define MP_LOOPS  4
#define MP_EV     384
#define MP_TPS    24              // ticks a 16th (96 a beat)
#define MP_BAR    (16 * MP_TPS)
#define MP_EV_REL  0x80           // MpEv::f: a release
#define MP_EV_SKIP 0x40           // recorded ahead of the playhead: not played again on this pass
#define MP_EV_BANKB 0x20          // played in F4's bank B (2026-12-23, the owner: "si j'enregistre des pattern sur la bank 1 ou 2, si je change de
                                  // bank, ces patterns ne se transfèrent pas sur l'autre bank"): a hit keeps the sound it was recorded with
#define MP_EV_PAD  0x0F
struct MpSnd { int8_t drum; int8_t semi; uint8_t lvl; int8_t dec; };   // drum -1: none; dec: the length x 2^(dec/16)
struct MpEv  { uint16_t t; uint8_t f; uint8_t take; };
struct MpLoop { uint16_t n; uint8_t bars; uint8_t pad_; MpEv ev[MP_EV]; };
struct MpMem {
    MpSnd  snd[MP_PADS][2];      // [pad][0 the press, 1 the release]
    MpLoop lp[MP_LOOPS];
    uint8_t quant, roll, level, bank;   // bank: F4 (2026-12-19; the metronome's byte before: an older project may load bank B)
    uint8_t hatMs;               // FERMETURE: the charley's close, ms
};
[[maybe_unused]] static const char* const kMpFxName[MP_FX] = {"ROLL", "FILTRE", "STUTTER", "STOP"};
[[maybe_unused]] static const uint8_t kMpFxCol[MP_FX] = {GC_YELLOW, GC_CYAN, GC_VIOLET, GC_RED};
[[maybe_unused]] static const uint8_t kMpFxHue[MP_FX] = {64, 128, 192, 0};
static const char* const kMpQName[3] = {"OFF", "1/16", "1/32"};
static const uint8_t kMpQTicks[3] = {0, MP_TPS, MP_TPS / 2};
#define MP_ROLLS 5
static const char* const kMpRollName[MP_ROLLS] = {"1/8", "1/16", "1/32", "1/8T", "1/16T"};
static const uint8_t kMpRollTicks[MP_ROLLS] = {2 * MP_TPS, MP_TPS, MP_TPS / 2, 32, 16};
static const uint8_t kMpBars[3] = {1, 2, 4};
static const char* const kMpPageName[3] = {"JEU", "APPUI", "RELACHE"};
#define MP_PG_DRUM 3                           // mpPage: B3's page, the drum's sound (mpSnd its page among DRUMS's)

static MpMem*  mpMem = nullptr;                // PSRAM (~6.3 KB), mpEnsure()
static uint8_t mpCur = 0, mpSel = 0, mpPage = 0, mpLast = 0, mpTake = 0;
static uint8_t mpSnd = 0, mpPgBack = 0, mpDrSide = 0;   // B3: the sound page, the page it came from, the press (0) / release (1) drum
static int8_t  mpQueued = -1;
static bool    mpRec = false, mpRun = false, mpAdded = false;
static bool    mpTapStart = false;   // REC armed while stopped: the first tap starts the clock (not after a pause: 2026-12-18, the owner)
static uint32_t mpOrg = 0, mpBarSeen = 0;
static int64_t mpLastPos = -1;                 // the last tick played (from mpOrg's bar)
static volatile uint16_t mpDown = 0;           // the pads held (bit p)
static volatile uint8_t mpFxWant = 0;          // the FX keys held (the keys' task), applied by loop()
static uint8_t mpFxOn = 0;
static uint32_t mpFiltStart = 0;
static uint32_t mpFlash[MP_PADS] = {}, mpFlashRel[MP_PADS] = {};
static uint32_t mpHatOn[MP_PADS] = {};   // a charley's last press (its damping's level)
static uint32_t mpDampHits = 0;          // dampings played (tests)
static int mpLastDrum = -1;              // the last DRUMS drum a hit played (tests: mplastdrum)
static int16_t mpQDelta[MP_PADS] = {};         // each pad's press quantize offset (its release keeps it)
static float   mpJoySemi = 0.0f;
static int8_t  mpRollDiv = 1;                  // the joystick's change of ROLL's rate (x2^(n-1))
static int32_t mpRollLast = -1;
static uint32_t mpRollAnchor = 0;
static uint32_t mpHits = 0, mpRelHits = 0, mpRollHits = 0;
static int32_t mpLastRecT = -1;
static uint32_t mpRunHits = 0;                 // (the runner's: hits since the clock started)                // (the runner's: the last event recorded's tick)
// the keys' task -> loop(): the hits to record
struct MpQ { uint8_t f; uint32_t ms; };
static MpQ mpQ[32];
static volatile uint8_t mpQHead = 0, mpQTail = 0;

static inline MpLoop& mpLp() { return mpMem->lp[mpCur]; }
static inline int mpLen() { return mpLp().bars * MP_BAR; }
static int mpSlotOf(uint8_t row, uint8_t col) {   // the 4 x 4 from its top-left key; -1 = none
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return -1;
    return (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);
}
// slot 4..15 -> pad 0..11 (pad 0 bottom-left, a row up +4)
static inline int mpPadOfSlot(int s) { return (3 - s / 4) * 4 + (s % 4); }   // (the top row: pads 12..15, the charleys)
static inline bool mpIsHat(int p) { return p >= MP_HAT0 && p < MP_PADS; }
static inline int mpSlotOfPad(int p) { return (3 - p / 4) * 4 + (p % 4); }
// MPC's own cymbals (2026-12-18, the owner: "les cymbals dans MPC font trop cheap": the charleys played DRUMS's OHH, the old cooked
// sample): SOPHIE's metallic voices on the METAL engine's free pads 16..20 (DRUMS has 0..15, POLY 24..31), a MpSnd::drum past DRUMS's 16.
// From the original's factory OP.HH / RIDE / CRASH / PED.HH / CL.HH, made rich: no crush (its sample holding was the cheap grit),
// the low-pass open, a short ring for the shimmer.
// The second set (2026-12-19, the owner: "dans MPC, je veux aussi que les cymbals soient modifiées via F4"): F4's bank gives the charleys
// another set (`MpHat2`), on 4 more cymbals: a dark open hat, a china, a splash, a ride's bell.
enum { MP_CY_OHH = DX_PADS, MP_CY_RIDE, MP_CY_CRASH, MP_CY_PED, MP_CY_CHH, MP_CY_DHAT, MP_CY_CHINA, MP_CY_SPLASH, MP_CY_BELL, MP_CY_END };
#define MP_CY_N   (MP_CY_END - DX_PADS)
#define MP_CY_ENG 16                            // the METAL engine's pads 16..20 (the first 5), 48..51 (the 4 of the second set)
static const char* const kMpCyName[MP_CY_N] = {"HAT", "RIDE", "CRSH", "PED", "CHIK", "DHAT", "CHINA", "SPLSH", "BELL"};
static inline int mpCyShared(int k) { return k < 5 ? MP_CY_ENG + k : 48 + (k - 5); }   // cymbal k's shared engine pad
static inline bool mpCyHolds(int k) { return k == 0 || k == MP_CY_DHAT - DX_PADS; }   // an open hat: held while its key is
static inline bool mpIsCy(int d) { return !MP_ACOU && d >= DX_PADS && d < MP_CY_END; }
#define MP_SND_END (MP_ACOU ? DX_PADS : MP_CY_END)   // the sounds a key can pick: MPC2 DRUMS2's 16 alone
// F4's bank: a DRUMS drum played as the other half of the 16 (1-8 <-> 9-16); the charleys their second set (mpSndAt())
static inline int mpBankOf(int b) { return b >= 0 ? b : mpMem ? mpMem->bank : 0; }   // b -1: F4's current bank
static int mpMap(int d, int b = -1) { return mpMem && mpBankOf(b) && d >= 0 && d < DX_PADS ? (d + DX_PADS / 2) % DX_PADS : d; }
// pad p's drum d as played: MPC2's charleys (12..15) take their own drums (their second set is F4's), the pads F4's half
static int mpDrumOf(int p, int d, int b = -1) { return MP_ACOU && p >= 12 && p < 16 ? d : mpMap(d, b); }
struct MpHat2 { MpSnd snd[MP_PADS - MP_HAT0][2]; };   // the charleys' second set (F4's bank), its own block: an older project keeps MpMem
static MpHat2* mpH2 = nullptr;
static void mpH2Factory() {
    static const int8_t k[MP_PADS - MP_HAT0][6] = {          // press drum / semi / level, release drum / semi / level
#if MP_ACOU   // DRUMS2's kit: 2 CL.HAT 3 OP.HAT 7 CRASH 10 PED.HAT 11 RIDE: a darker open hat, a splash (the crash higher), a bell-ish ride, a low crash
        {3, -2, 80, 10, -2, 50}, {7, 5, 70, -1, 0, 0}, {11, 6, 70, -1, 0, 0}, {7, -3, 74, -1, 0, 0}};
#else
        {MP_CY_DHAT, 0, 80, MP_CY_PED, -2, 50}, {MP_CY_CHINA, 0, 72, -1, 0, 0}, {MP_CY_SPLASH, 0, 72, -1, 0, 0}, {MP_CY_BELL, 0, 70, -1, 0, 0}};
#endif
    for (int h = 0; h < MP_PADS - MP_HAT0; h++) {
        mpH2->snd[h][0] = {k[h][0], k[h][1], (uint8_t)k[h][2], (int8_t)(MP_ACOU && h == 0 ? 32 : 0)};   // (MPC2's open hat: DUREE x4)
        mpH2->snd[h][1] = {k[h][3], k[h][4], (uint8_t)k[h][5], 0};
    }
}
static void mpH2Ensure() {
    if (mpH2) return;
    mpH2 = (MpHat2*)audioModeMem(sizeof(MpHat2));
    if (mpH2) mpH2Factory();
}
// pad p's sound (side 0 the press, 1 the release): a charley in F4's bank B takes its second set
static MpSnd& mpSndAt(int p, int side, int b = -1) {
    if (mpIsHat(p) && mpBankOf(b)) { mpH2Ensure(); if (mpH2) return mpH2->snd[p - MP_HAT0][side & 1]; }
    return mpMem->snd[p][side & 1];
}
static const char* mpSndName(int d) { return d < 0 ? "AUCUN" : mpIsCy(d) ? kMpCyName[d - DX_PADS] : d < DX_PADS ? dxPadName((uint8_t)d) : "-"; }
static void mpCyFactory(int i, MetalPatch& p) {
    static const uint8_t kSrc[MP_CY_N] = {10, 15, 13, 8, 6, 10, 13, 13, 15};   // mtFactoryPatch()'s OP.HH RIDE CRASH PED.HH CL.HH, then the 2nd set's
    static const uint8_t kCut[MP_CY_N] = {88, 86, 90, 86, 88, 80, 94, 92, 80};
    static const float   kDec[MP_CY_N] = {0.9f, 2.4f, 2.8f, 0.16f, 0.07f, 1.1f, 1.7f, 0.75f, 1.8f};
    mtFactoryPatch(kSrc[i], p);
    p.crush = 0; p.cutoff = kCut[i]; p.decay = kDec[i];
    p.drive = p.drive > 20 ? p.drive - 20 : 0;
    if (i < 3 || i >= 5) { p.ring_time = 3.5f; p.ring_feedback = 35; p.ring_mix = 18; p.ring_tone = 85; }
    switch (i + DX_PADS) {
        case MP_CY_DHAT:   p.color -= 10; p.metal -= 6; p.tune = -2; p.ring_tone = 60; break;                  // darker, lower
        case MP_CY_CHINA:  p.color = 90; p.metal = 100; p.feedback = 78; p.drive += 12; p.tune = -2; p.ring_feedback = 55; p.ring_mix = 30; break;   // trashy
        case MP_CY_SPLASH: p.color = 86; p.tune = 6; p.ring_time = 2.0f; break;                                  // a short bright crash
        case MP_CY_BELL:   p.color = 58; p.metal = 58; p.feedback = 44; p.tune = 7; p.ring_feedback = 60; p.ring_mix = 34; p.ring_tone = 95; break;   // tonal
        default: break;
    }
}
// Each cymbal's own sound, edited as a METAL drum (2026-12-18, the owner: "dans MPC > Cymbal, j'aimerais pouvoir régler beaucoup plus le
// son, un peu comme le kick où j'ai accès à plein de paramètres"): B3 on a pad whose sound is a cymbal opens METAL's 5 pages (SON FM GRAIN
// FILTRE RING, drum_voices.inc's mtFmtP() / mtEditP()); the factory values above at first; in projects (kPj[]'s "mpCy")
struct MpCyMem { MetalPatch p[MP_CY_N]; };
static MpCyMem* mpCyM = nullptr;
static void mpCyEnsure() {
    if (mpCyM) return;
    mpCyM = (MpCyMem*)audioModeMem(sizeof(MpCyMem));
    if (mpCyM) for (int i = 0; i < MP_CY_N; i++) MP_Q mpCyFactory(i, mpCyM->p[i]);
}
static void mpCyPatch(int i, MetalPatch& p) {
    mpCyEnsure();
    if (mpCyM) p = mpCyM->p[i]; else MP_Q mpCyFactory(i, p);
}
// The damping (2026-12-18, the owner: "a la fermeture de la drum, il y ait un son d'etouffement du son, comme si c'etait une vraie
// cymbal"): a charley whose press is an open cymbal (HAT RIDE CRSH) plays, when released, that cymbal grabbed: the same voice cut short
// and darker, ringless (METAL engine pads 21..23, `MP_Q mpCyMutePatch()`), as loud as what was still ringing (`mpCyDamp()`).
#define MP_CY_MUTE_ENG 21                       // the METAL engine's pads 21..23: HAT RIDE CRSH damped; 52..55 the 2nd set's DHAT CHINA SPLSH BELL
#define MP_CY_MUTE_N   7
static const int8_t kMpCyMuteOf[MP_CY_N] = {0, 1, 2, -1, -1, 3, 4, 5, 6};   // a cymbal's damped version (-1: none, a chick)
static const int8_t kMpCyOfMute[MP_CY_MUTE_N] = {0, 1, 2, 5, 6, 7, 8};
static inline int mpCyMuteEng(int m) { return m < 3 ? MP_CY_MUTE_ENG + m : 52 + (m - 3); }
static void mpCyMutePatch(int m, MetalPatch& p) {
    static const float kDec[MP_CY_MUTE_N] = {0.06f, 0.11f, 0.13f, 0.07f, 0.12f, 0.08f, 0.12f};   // (at the factory decays; scaled with the edited one)
    static const float kRef[MP_CY_MUTE_N] = {0.9f, 2.4f, 2.8f, 1.1f, 1.7f, 0.75f, 1.8f};
    const int i = kMpCyOfMute[m];
    MP_Q mpCyPatch(i, p);
    p.decay = grvClamp(kDec[m] * sqrtf(p.decay / kRef[m]), 0.03f, 0.4f); p.cutoff = p.cutoff > 16 ? p.cutoff - 16 : 0;
    p.ring_mix = 0; p.ring_feedback = 0; p.metal_decay = 0;
}
// Each charley its own engine pads (2026-12-18, the owner: "je veux que les cymbals soient indépendantes les unes des autres"): two charleys
// on HAT shared pad 16, so one's release choked the other and one's hit took the other's voice (a METAL pad hit again takes its own voice).
// Charley h: its press 32 + h, its release 36 + h, its damping 40 + h, loaded with the cymbal its sound names (`mpCyEng()`); the other
// pads keep the shared 16..23. The engine's note follows the pad: a tune offset keeps each cymbal at the pitch it has on its shared pad.
#define MP_HAT_ENG 32
#define MP_HAT_SUS   0.35f   // the open HAT held: the level it stays at (of the hit's)
#define MP_HAT_SUS_S 30.0f   // then its fade to silence, seconds
static int8_t mpEngKind[12];   // what engine pad 32 + i holds: a cymbal 0..MP_CY_N-1, MP_CY_N + a damped one, -1 none
static inline int mpEngNote(int e) { return 36 + (e >= METAL_PADS ? (e - METAL_PADS) & 7 : e); }
// the engine pad for charley h's role (0 press, 1 release, 2 damped) of kind k (a cymbal; damped: its damped index), its patch loaded; *tune the offset
static uint8_t mpCyEng(int h, int role, int k, float* tune) {
    const int slot = role * 4 + h, e = MP_HAT_ENG + slot, key = role == 2 ? MP_CY_N + k : k;
    const int shared = role == 2 ? mpCyMuteEng(k) : mpCyShared(k);
    if (mpEngKind[slot] != key) {
        MetalPatch p;
        if (role == 2) MP_Q mpCyMutePatch(k, p); else MP_Q mpCyPatch(k, p);
        audioMetalSetPad((uint8_t)e, p);
        // the open HAT pressed holds while the key is held (the owner: "allonge la HAT tant que la touche est tenue"): its level stops at
        // MP_HAT_SUS, then fades over MP_HAT_SUS_S; the release's choke ends it. Any press is kept while held (the owner: "si je maintiens
        // un élément ouvert en en jouant un autre, ça peut fermer le premier"): the other hits take the other voices first
        audioMetalSetPadHold((uint8_t)e, role == 0 && mpCyHolds(k) ? MP_HAT_SUS : 0.0f, MP_HAT_SUS_S, role == 0);
        mpEngKind[slot] = (int8_t)key;
    }
    *tune = (float)(mpEngNote(shared) - mpEngNote(e));
    return (uint8_t)e;
}
static void mpCySend() {
    memset(mpEngKind, -1, sizeof mpEngKind);
    for (int i = 0; i < MP_CY_N; i++) { MetalPatch p; MP_Q mpCyPatch(i, p); audioMetalSetPad((uint8_t)mpCyShared(i), p); }
    for (int i = 0; i < MP_CY_MUTE_N; i++) { MetalPatch p; MP_Q mpCyMutePatch(i, p); audioMetalSetPad((uint8_t)mpCyMuteEng(i), p); }
}
// B3's drum: the picked pad's press drum, or its release's (came from RELACHE); -1 none
static int mpDrumEd() {
    if (!mpMem) return -1;
    const int r = mpSndAt(mpSel, 1).drum, a = mpSndAt(mpSel, 0).drum;
    const int d = mpDrumOf(mpSel, mpDrSide && r >= 0 ? r : (a >= 0 ? a : r));
    return d >= 0 && d < MP_SND_END ? d : -1;   // (a DRUMS drum 0..15, or one of MPC's cymbals: DX_PADS + i)
}
// B3's sound editing, a DRUMS drum (DRUMS's own pages) or an MPC cymbal (METAL's 5 pages on its own patch)
static int mpEdPages(int d) { return mpIsCy(d) ? MT_PAGES : dxSndPagesOf((uint8_t)d); }
static const char* mpEdLabel(int d, int pg) { return mpIsCy(d) ? kMtPageName[pg % MT_PAGES] : dxSndLabelOf((uint8_t)d, (uint8_t)pg); }
static const char* mpEdName(int d) { return d < 0 ? "AUCUN" : mpSndName(d); }
static const char* mpEdPar(int d, int pg, int k) { return mpIsCy(d) ? kMtParamName[pg % MT_PAGES][k & 3] : dxParNameOf((uint8_t)d, (uint8_t)pg, k); }
static void mpEdFmt(int d, int pg, int k, char* o, size_t n, float* norm) {
    if (mpIsCy(d)) { MetalPatch p; MP_Q mpCyPatch(d - DX_PADS, p); mtFmtP(p, kMtSlot[(pg % MT_PAGES) * 4 + (k & 3)], o, n, norm); return; }
    dxFmtOf((uint8_t)d, (uint8_t)pg, k, o, n, norm);
}
static bool mpEdEdit(int d, int pg, int k, float dl, float& acc) {
    if (mpIsCy(d)) {
        mpCyEnsure();
        if (!mpCyM) return false;
        MetalPatch& p = mpCyM->p[d - DX_PADS];
        const MetalPatch was = p;
        mtEditP(p, kMtSlot[(pg % MT_PAGES) * 4 + (k & 3)], dl, acc);
        if (!memcmp(&was, &p, sizeof p)) return false;
        mpCySend();   // (the shared pads again; each charley's own ones reloaded at its next hit)
        return true;
    }
    return dxSndEdit((uint8_t)d, (uint8_t)pg, k, dl, acc);
}

static void mpFactoryKit() {
    // pad: press drum / semi / level, release drum / semi / level (DRUMS's factory kit: 0 KICK 1 RIM 2 SNARE 3 CLAP 4 SNARE2 5 LOWTOM
    // 6 CL.HH 7 FL.TOM 8 KK1 9 SN1 10 CHH 11 OHH 12 ZAP 13 SWP 14 BLP 15 RIS)
    // the charleys (13..16), MPC's own cymbals: an open hat closed by the release on its pedal chick, a brighter one on a closed chick,
    // a ride and a crash grabbed (silent close)
    static const int8_t k[MP_PADS][7] = {
#if MP_ACOU   // DRUMS2's kit (0 KICK 1 SNARE 2 CL.HAT 3 OP.HAT 4-6 TOM 1-3 7 CRASH 8 RIM 9 SNARE2 10 PED.HAT 11 RIDE 12 COWBELL 13 KICK2 14 TAMB
              // 15 SHAKER): kicks, snares with their ghosts, closed hats on one finger, toms, tambourine / shaker; the charleys: the open hat
              // closed on its pedal, a brighter one on a closed hat, the ride, the crash
        {0, 0, 100, -1, 0, 0, 0},    {1, 0, 100, 1, 1, 28, 0},    {13, 0, 95, 2, 0, 40, 0},    {9, 0, 100, 8, 0, 35, 0},
        {2, 0, 80, 2, 0, 45, 0},     {2, 3, 70, 2, 2, 35, 0},     {3, 0, 75, 10, 0, 50, 0},    {8, 0, 90, 1, 0, 30, 0},
        {4, 0, 85, -1, 0, 0, 0},     {5, 0, 85, -1, 0, 0, 0},     {6, 0, 85, -1, 0, 0, 0},     {14, 0, 70, 15, 0, 50, 0},
        {3, 0, 80, 10, 0, 55, 32},   {3, 3, 72, 2, 3, 45, 32},    {11, 0, 70, -1, 0, 0, 0},    {7, 0, 75, -1, 0, 0, 0},   // (the open hats DUREE x4: they ring while held)
#else
        {0, 0, 100, -1, 0, 0, 0},    {2, 0, 100, 2, 1, 28, 0},    {8, 0, 95, 10, 0, 40, 0},    {9, 0, 100, 1, 0, 35, 0},
        {6, 0, 80, 10, 0, 45, 0},    {10, 0, 70, 10, 2, 35, 0},   {11, 0, 75, 6, 0, 50, 0},    {3, 0, 90, 4, 0, 30, 0},
        {1, 0, 80, 1, 5, 40, 0},     {4, 0, 95, -1, 0, 0, 0},     {5, 0, 85, 7, 0, 50, 0},     {12, 0, 70, 13, 0, 50, 0},
        {MP_CY_OHH, 0, 80, MP_CY_PED, 0, 55, 0},  {MP_CY_OHH, 3, 72, MP_CY_CHH, 3, 45, 0},
        {MP_CY_RIDE, 0, 70, -1, 0, 0, 0},        {MP_CY_CRASH, 0, 75, -1, 0, 0, 0},
#endif
    };
    for (int p = 0; p < MP_PADS; p++) {
        mpMem->snd[p][0] = {k[p][0], k[p][1], (uint8_t)k[p][2], k[p][6]};
        mpMem->snd[p][1] = {k[p][3], k[p][4], (uint8_t)k[p][5], 0};
    }
}
static void mpEnsure() {
    if (mpMem) return;
    dxEnsure();
    mpMem = (MpMem*)audioModeMem(sizeof(MpMem));
    if (!mpMem) return;
    memset(mpMem, 0, sizeof(MpMem));
    mpFactoryKit();
    mpMem->quant = 1; mpMem->roll = 1; mpMem->level = 100; mpMem->hatMs = 25;
    for (int l = 0; l < MP_LOOPS; l++) mpMem->lp[l].bars = 1;
    // loop B: a two-step (kicks 1 and the 11th 16th, snares 2 and 4, ghost rims) over the closed hat on 8ths, its release on the 16ths between
    auto ev = [](int l, int t, int pad, bool rel) { MpLoop& L = mpMem->lp[l]; if (L.n < MP_EV) L.ev[L.n++] = {(uint16_t)t, (uint8_t)(pad | (rel ? MP_EV_REL : 0)), 0}; };
    ev(1, 0, 0, false); ev(1, 10 * MP_TPS, 0, false); ev(1, 4 * MP_TPS, 1, false); ev(1, 12 * MP_TPS, 1, false);
    ev(1, 7 * MP_TPS, MP_ACOU ? 7 : 8, false); ev(1, 15 * MP_TPS, MP_ACOU ? 7 : 8, false);   // (ghost rims: MPC2's RIM on pad 8)
    for (int s = 0; s < 16; s += 2) { ev(1, s * MP_TPS, 4, false); ev(1, (s + 1) * MP_TPS, 4, true); }
}
// F4 held 1 s, then F4 (main.cpp's rsPoll(), 2026-12-26): the pads' sounds, the charleys' second set, the cymbals and the kit B3's pages
// edit (DRUMS's, MPC2 DRUMS2's) back to the factory; the loops kept
static void mpResetKit() {
    mpEnsure();
    if (!mpMem) return;
    mpFactoryKit();
    mpH2Ensure();
    if (mpH2) mpH2Factory();
#if !MP_ACOU
    mpCyEnsure();
    if (mpCyM) for (int i = 0; i < MP_CY_N; i++) MP_Q mpCyFactory(i, mpCyM->p[i]);
    mpCySend();
#endif
    dxResetKit();
}

// ==================== MPC: the hits ====================
static void mpPlaySnd(const MpSnd& s, float velMul, int pad = -1, bool rel = false, int bank = -1) {   // pad: a charley's, its own engine pads
    if (s.drum < 0 || s.drum >= MP_SND_END || !s.lvl) return;
    const float v = s.lvl / 100.0f * 0.85f * velMul * (mpMem->level / 100.0f);
    if (mpIsCy(s.drum)) {
        float tn = 0.0f, vr = v, sr = s.semi, dr = 1.0f;
        fxRandHit(vr, sr, dr);   // RAND (the FX library)
        const uint8_t e = mpIsHat(pad) ? mpCyEng(pad - MP_HAT0, rel ? 1 : 0, s.drum - DX_PADS, &tn) : (uint8_t)mpCyShared(s.drum - DX_PADS);
        audioMetalHit(e, grvClamp(vr, 0.0f, 1.5f), sr + mpJoySemi + tn, exp2f(s.dec / 16.0f) * dr);
        return;
    }
    mpLastDrum = mpDrumOf(pad, s.drum, bank);
    dxHit((uint8_t)mpDrumOf(pad, s.drum, bank), grvClamp(v, 0.0f, 1.5f), s.semi + mpJoySemi, exp2f(s.dec / 16.0f));
}
// the damping of charley `pad`'s open cymbal, at its release: its level = the press's x what still rings (the cymbal's decay since the press)
static void mpCyDamp(uint8_t pad, float velMul, int bank = -1) {
    const MpSnd& a = mpSndAt(pad, 0, bank);
    const int i = a.drum - DX_PADS;
    if (i < 0 || i >= MP_CY_N || kMpCyMuteOf[i] < 0 || !a.lvl) return;
    MetalPatch cp; MP_Q mpCyPatch(i, cp);
    const float dec = cp.decay * exp2f(a.dec / 16.0f);   // (the cymbal's own decay, as edited)
    const float held = (millis() - mpHatOn[pad]) * 0.001f;
    float left = expf(-4.0f * held / dec);                        // (the ring's amplitude)
    if (mpCyHolds(i)) left = fmaxf(left, MP_HAT_SUS * expf(-9.0f * held / MP_HAT_SUS_S));   // (the HAT held: its floor)
    left = sqrtf(left);                                            // (perceived)
    if (left < 0.08f) return;
    const float v = a.lvl / 100.0f * 0.85f * velMul * (mpMem->level / 100.0f) * 0.7f * left;
    float tn = 0.0f;
    const uint8_t e = mpCyEng(pad - MP_HAT0, 2, kMpCyMuteOf[i], &tn);
    audioMetalHit(e, grvClamp(v, 0.0f, 1.5f), a.semi + mpJoySemi + tn, 1.0f);
    mpDampHits++;
}
static void mpHit(uint8_t pad, bool rel, float velMul = 1.0f, int bank = -1) {   // bank: the one the hit was played in (-1 F4's)
    if (!mpMem || pad >= MP_PADS) return;
    bank = mpBankOf(bank);
    if (rel && mpIsHat(pad)) {   // the charley closed: its open sound choked (then the chick, if any)
        const int8_t d = mpSndAt(pad, 0, bank).drum;
        if (d >= 0 && d < DX_PADS) dxChoke((uint8_t)mpDrumOf(pad, d, bank), mpMem->hatMs);
        else if (mpIsCy(d)) { audioMetalChoke((uint8_t)(MP_HAT_ENG + pad - MP_HAT0), mpMem->hatMs); mpCyDamp(pad, velMul, bank); }   // (its own: the others ring on)
        mpFlashRel[pad] = millis();
    }
    if (!rel && mpIsHat(pad)) mpHatOn[pad] = millis();
    const MpSnd& s = mpSndAt(pad, rel ? 1 : 0, bank);
    if (s.drum < 0) return;
    (rel ? mpFlashRel : mpFlash)[pad] = millis();
    mpHits++; mpRunHits++; if (rel) mpRelHits++;
    mpPlaySnd(s, velMul, pad, rel, bank);
}
static void mpQPush(uint8_t f) {
    const uint8_t nx = (uint8_t)((mpQHead + 1) % 32);
    if (nx == mpQTail) return;
    mpQ[mpQHead] = {f, millis()};
    mpQHead = nx;
}

// ==================== MPC: the clock and the loops ====================
static float mpS16() { return 60000.0f / bpmF() / 4.0f; }
// the shared clock's position in ticks from mpOrg's bar, at the time ms
static int64_t mpPosAt(uint32_t ms) {
    const float f = (float)(int32_t)(ms - (uint32_t)drum2LastStepMs) / mpS16() * MP_TPS;
    const int fr = grvClamp((int)floorf(f), -MP_BAR, MP_TPS - 1);
    return ((int64_t)(g_seqBars - mpOrg) * 16 + drum2Step) * MP_TPS + fr;
}
static inline int64_t mpMod(int64_t a, int64_t m) { a %= m; return a < 0 ? a + m : a; }
static void mpRecord(uint8_t f, int64_t raw, bool fromRoll) {
    MpLoop& L = mpLp();
    const int len = mpLen();
    const uint8_t pad = f & MP_EV_PAD;
    int64_t t = raw;
    if (!fromRoll) {
        if (!(f & MP_EV_REL)) {
            const int q = kMpQTicks[mpMem->quant % 3];
            const int64_t qt = q ? (int64_t)floorf((float)raw / q + 0.5f) * q : raw;
            mpQDelta[pad] = (int16_t)grvClamp((int)(qt - raw), -MP_TPS, MP_TPS);
            t = qt;
        } else t = raw + mpQDelta[pad];
    }
    if (L.n >= MP_EV) { msgShow(MP_NAME, "BOUCLE PLEINE"); return; }
    // ahead of what has played (within half the loop): played live already, not again when the playhead reaches it
    const int64_t ahead = mpMod(t - mpLastPos, len);
    const bool skip = mpLastPos >= 0 && ahead >= 1 && ahead <= len / 2;
    L.ev[L.n++] = {(uint16_t)mpMod(t, len), (uint8_t)(f | (skip ? MP_EV_SKIP : 0)), mpTake};
    mpLastRecT = (int32_t)mpMod(t, len);
    mpAdded = true;
}
// plays the events in (mpLastPos, pos]
static void mpAdvance(int64_t pos) {
    if (pos <= mpLastPos) return;
    MpLoop& L = mpLp();
    const int len = mpLen();
    const int64_t span = pos - mpLastPos < len ? pos - mpLastPos : (int64_t)len;
    for (int i = 0; i < L.n; i++) {
        MpEv& e = L.ev[i];
        if (e.t >= len) continue;
        if (mpMod((int64_t)e.t - (mpLastPos + 1), len) >= span) continue;
        if (e.f & MP_EV_SKIP) { e.f &= ~MP_EV_SKIP; continue; }
        if (frzMuted(FRZ_U_DRUMS) || ::psGated(MP_MODE, 0)) continue;   // played from the cache
        mpHit(e.f & MP_EV_PAD, e.f & MP_EV_REL, 1.0f, (e.f & MP_EV_BANKB) ? 1 : 0);
    }
    if (mpRec && mpLastPos >= 0 && pos / len > mpLastPos / len && mpAdded) { mpTake++; mpAdded = false; }   // a turn: a new take
    mpLastPos = pos;
}
static int mpFrz(uint32_t& h) {   // the cache (src/freeze_ui.inc): the loop and its kit into the signature, its steps (0: empty)
    if (!mpMem || !mpLp().n || (drum2Playing && !mpRun) || ::psGated(MP_MODE, 0)) return 0;
    h = frzHash(h, &mpLp(), offsetof(MpLoop, ev) + sizeof(MpEv) * mpLp().n); h = frzHash(h, mpMem->snd, sizeof mpMem->snd);
    h = frzHash(h, &mpMem->level, 1); h = frzHash(h, &mpMem->hatMs, 1); h = frzHash(h, &mpOrg, sizeof mpOrg);
    if (mpH2) h = frzHash(h, mpH2, sizeof *mpH2);
    if (mpCyM) h = frzHash(h, mpCyM, sizeof *mpCyM);
    if (dxMem) h = frzHash(h, dxMem->model, offsetof(DxMem, path) - offsetof(DxMem, model));
    return mpLp().bars * 16;
}
static void mpStartRun() { mpRunHits = 0; mpRun = true; mpOrg = g_seqBars; mpBarSeen = g_seqBars; mpLastPos = -1; }
static void mpQueue(uint8_t l) {
    l %= MP_LOOPS;
    char v[4] = {(char)('A' + l), 0};
    if (!drum2Playing || l == mpCur) { mpCur = l; mpQueued = -1; mpLastPos = mpRun ? mpPosAt(millis()) : -1; bigPopupShow(MP_NAME "  BOUCLE", v, ""); }
    else { mpQueued = (int8_t)l; bigPopupShow(MP_NAME "  BOUCLE", v, "A LA FIN DE LA MESURE"); }
}
static void mpPatStep(int d) { mpEnsure(); if (mpMem) mpQueue((uint8_t)(((mpQueued >= 0 ? mpQueued : mpCur) + d + MP_LOOPS) % MP_LOOPS)); }
static uint8_t mpCurPat() { return mpCur; }
static void mpPatClear() { if (!mpMem) return; mpLp().n = 0; msgShow("BOUCLE", "EFFACEE"); }
static void mpUndo() {
    if (!mpMem) return;
    MpLoop& L = mpLp();
    if (!L.n) { msgShow("ANNULER", "BOUCLE VIDE"); return; }
    uint8_t top = 0; for (int i = 0; i < L.n; i++) top = max(top, L.ev[i].take);
    int n = 0; for (int i = 0; i < L.n; i++) if (L.ev[i].take != top) L.ev[n++] = L.ev[i];
    char b[24]; snprintf(b, sizeof b, "-%d COUPS", L.n - n);
    L.n = (uint16_t)n;
    msgShow("ANNULER", b);
}

// the FX keys (loop()): on at the press, back at the release
static void mpFxSet(uint8_t k, bool on) {
    switch (k) {
        case 0:   // ROLL: from the grid's next point (playing), at once (stopped)
            mpRollAnchor = millis();
            mpRollLast = drum2Playing && mpRun ? INT32_MIN : -1;
            break;
        case 1: if (on) { fxPunchApply(8); mpFiltStart = millis(); } else fxPunchRevert(8); break;   // LP SWEEP
        case 2: if (on) fxPunchApply(2); else fxPunchRevert(2); break;                                // LOOP 1/16
        case 3: if (on) fxPunchApply(6); else fxPunchRevert(6); break;                                // TAPESTOP
    }
}
static void mpFxSync(uint8_t want) {
    for (uint8_t k = 0; k < MP_FX; k++) {
        const bool w = want >> k & 1, o = mpFxOn >> k & 1;
        if (w != o) { mpFxSet(k, w); mpFxOn ^= (uint8_t)(1 << k); }
    }
}
static int mpRollTicks() {
    int t = kMpRollTicks[mpMem->roll % MP_ROLLS];
    if (mpRollDiv > 1) t /= 2; else if (mpRollDiv < 1) t *= 2;
    return max(4, t);
}
static void mpRollTick(uint32_t now) {
    if (!(mpFxOn & 1) || currentMode != MP_MODE) return;
    const int div = mpRollTicks();
    int32_t gi;
    int64_t pos = 0;
    if (drum2Playing && mpRun) { pos = mpPosAt(now); gi = (int32_t)(pos / div); if (mpRollLast == INT32_MIN) { mpRollLast = gi; return; } }
    else gi = (int32_t)((now - mpRollAnchor) / (mpS16() * div / MP_TPS));
    if (gi == mpRollLast) return;
    mpRollLast = gi;
    const uint16_t held = mpDown;
    const uint16_t pads = held ? held : (uint16_t)(1u << mpLast);
    for (uint8_t p = 0; p < MP_PADS; p++) if (pads >> p & 1) {
        mpHit(p, false, 0.85f); mpRollHits++;
        if (mpRec && drum2Playing && mpRun) mpRecord((uint8_t)(p | (mpMem->bank ? MP_EV_BANKB : 0)), (int64_t)gi * div, true);
    }
}
// loop(), every mode: the queued hits recorded, the FX, the loop played on the shared clock
static void mpLoopTick() {
    if (!mpMem) return;
    const uint32_t now = millis();
    if (currentMode != MP_MODE) mpFxWant = 0;
    mpFxSync(mpFxWant);
    if (mpFxOn & 2) {   // FILTRE: the low-pass opening over half a bar (the punch's LP SWEEP ramp)
        const float t = grvClamp((now - mpFiltStart) * bpm / 120000.0f, 0.0f, 1.0f);
        const float mn = fxSys[0].paramMin[0], mx = fxSys[0].paramMax[0];   // (the built-in FILT, as the punch)
        fxSys[0].params[0] = mn * powf(mx / mn, t);
        applyFxSys(0, true);
    }
    if (!drum2Playing && mpRun) {   // paused: the charleys the loop opened and whose release has not played are closed (the open HAT
        mpRun = false;              // held rang on ~30 s, the owner: "crash et bug dans MPC quand je joue en rec, puis pause, puis je rejoue")
        mpTapStart = false;         // (and a tap no longer starts the clock again: "quand je met sur pause, si je rejoue le moindre drums, ça
                                    // relance le play si jamais le rec est activé"; F1 resumes, recording)
        const uint16_t held = mpDown;
        for (uint8_t p = MP_HAT0; p < MP_PADS; p++) if (!(held >> p & 1)) {
            const int8_t d = mpSndAt(p, 0).drum;
            if (d >= 0 && d < DX_PADS) dxChoke((uint8_t)mpDrumOf(p, d), mpMem->hatMs);
            else if (mpIsCy(d)) audioMetalChoke((uint8_t)(MP_HAT_ENG + p - MP_HAT0), mpMem->hatMs);
        }
    }
    while (mpQTail != mpQHead) {
        const MpQ q = mpQ[mpQTail];
        mpQTail = (uint8_t)((mpQTail + 1) % 32);
        if (!mpRec) continue;
        if (!drum2Playing && mpTapStart && !(q.f & MP_EV_REL) && (currentMode == MP_MODE || currentMode == MODE_RACK)) {   // (RACK: its focus on MPC)   // REC armed, stopped: the first tap starts the clock on it
            mpTapStart = false;
            seqTransportToggle(true);
            mpStartRun();
            mpRecord(q.f, 0, false);
            mpLastPos = 0;   // (heard already)
            continue;
        }
        if (drum2Playing && mpRun) mpRecord(q.f, mpPosAt(q.ms), false);
    }
    if (drum2Playing && !mpRun) mpStartRun();
    mpRollTick(now);
    if (!mpRun) return;
    if (g_seqBars != mpBarSeen) {   // a new bar: the loop queued
        mpBarSeen = g_seqBars;
        if (mpQueued >= 0 && drum2Step == 0) { mpCur = (uint8_t)mpQueued; mpQueued = -1; mpOrg = g_seqBars; mpLastPos = -1; }
    }
    mpAdvance(mpPosAt(now));
}

// ==================== MPC: the hooks ====================
static CtrlLabels mpLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "BANQUE"};
    if (mpPage == 0) return {"PAGE", "QUANT", "FERMETURE", "LONGUEUR", "NIVEAU", "PLAY", "FX", "REC", "BANQUE"};
    if (mpPage == MP_PG_DRUM) {
        const int d = mpDrumEd();
        if (d < 0) return {"PAGE", "-", "-", "-", "-", "PLAY", "FX", "REC", "BANQUE"};
        return {"PAGE", mpEdPar(d, mpSnd, 0), mpEdPar(d, mpSnd, 1), mpEdPar(d, mpSnd, 2), mpEdPar(d, mpSnd, 3), "PLAY", "FX", "REC", "BANQUE"};
    }
    return {"PAGE", "SON", "PITCH", "NIVEAU", "DUREE", "PLAY", "FX", "REC", "BANQUE"};
}
static void mpEnter(uint8_t prev) { (void)prev; mpEnsure(); if (!MP_ACOU) mpCySend(); audioPunchPrepare(); }   // (MPC2: no METAL cymbals)
static void mpExit(uint8_t next) {
    (void)next;
    mpFxWant = 0; mpFxSync(0);
    mpDown = 0; mpJoySemi = 0.0f; mpRollDiv = 1;
}
static void mpButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank
    if (!pressed || !mpMem) return;
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { mpRec = !mpRec; mpTapStart = mpRec && !drum2Playing; if (mpRec) { mpTake++; mpAdded = false; } msgShow("REC", mpRec ? (drum2Playing ? "ARME" : "TAPE POUR LANCER") : "OFF"); }
    if (btn == 3) { mpMem->bank ^= 1; msgShow("BANQUE", MP_ACOU ? (mpMem->bank ? "DRUMS2 9-16 CHARL. 2" : "DRUMS2 1-8 CHARL. 1") : mpMem->bank ? "DRUMS 9-16 CYMB. 2" : "DRUMS 1-8 CYMB. 1"); }
}
static void mpDrumBtn() {
    if (mpPage != MP_PG_DRUM) {
        mpPgBack = mpPage; mpDrSide = mpPage == 2 ? 1 : 0; mpSnd = 0; mpPage = MP_PG_DRUM;
    } else {
        const int d = mpDrumEd();
        if (d < 0 || ++mpSnd >= mpEdPages(d)) { mpSnd = 0; mpPage = mpPgBack; potPopupShow("PAGE", kMpPageName[mpPage]); return; }
    }
    const int d = mpDrumEd();
    char v[24]; snprintf(v, sizeof v, "%s %s", mpEdName(d), d < 0 ? "" : mpEdLabel(d, mpSnd));
    potPopupShow("DRUM", v);
}
[[maybe_unused]] static void mpLenNext() {   // (B3 until 2026-12-18; the bars: BEAT's panel, K3 on JEU)
    MpLoop& L = mpLp();
    int i = 0; while (i < 2 && kMpBars[i] != L.bars) i++;
    L.bars = kMpBars[(i + 1) % 3];
    char v[12]; snprintf(v, sizeof v, "%d MES", L.bars);
    bigPopupShow(MP_NAME "  LONGUEUR", v, "");
}
// HWV2's B1..B3: the page, undo the last pass, the loop's length
static bool mpModeBtn(int i, char* lbl, size_t n, bool act) {
    if (!mpMem) return false;
    if (i == 0) {
        if (act) mpPage = (uint8_t)(mpPage >= 2 ? 0 : mpPage + 1);
        snprintf(lbl, n, "%s", mpPage == MP_PG_DRUM ? "PAGE" : kMpPageName[mpPage]);
        return true;
    }
    if (i == 1) { if (act) mpUndo(); snprintf(lbl, n, "ANNULER"); return true; }
    if (i == 2) {   // the drum's sound pages (DRUMS's B3)
        if (act) mpDrumBtn();
        const int d = mpDrumEd();
        snprintf(lbl, n, "%s", mpPage != MP_PG_DRUM || d < 0 ? "DRUM" : mpEdLabel(d, mpSnd));
        return true;
    }
    return false;
}
static void mpKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task: plays, queues; loop() records)
    if (!mpMem) return;
    const int s = mpSlotOf(row, col);
    if (s < 0) return;
    const int p = mpPadOfSlot(s);
    static uint8_t padBank[MP_PADS];   // the bank each pad was pressed in: its release closes / plays the same set (F4 between the two)
    if (pressed) { mpDown |= (uint16_t)(1u << p); mpLast = (uint8_t)p; mpSel = (uint8_t)p; padBank[p] = mpMem->bank; }
    else mpDown &= (uint16_t)~(1u << p);
    const int b = padBank[p];
    mpHit((uint8_t)p, !pressed, 1.0f, b);
    if (mpSndAt(p, pressed ? 0 : 1, b).drum >= 0 || (!pressed && mpIsHat(p))) mpQPush((uint8_t)(p | (pressed ? 0 : MP_EV_REL) | (b ? MP_EV_BANKB : 0)));   // (a charley's close: recorded)
}
static void mpFmt(int k, char* o, size_t n, float* norm) {
    if (mpPage == 0) {
        switch (k) {
            case 0: snprintf(o, n, "%s", kMpQName[mpMem->quant % 3]); *norm = mpMem->quant / 2.0f; potEnum(3); break;
            case 1: snprintf(o, n, "%d MS", mpMem->hatMs); *norm = (mpMem->hatMs - 5) / 145.0f; break;   // (the charley's close; ROLL's rate until 2026-12-18)
            case 2: { const int b = mpLp().bars; snprintf(o, n, "%d MES", b); *norm = b == 1 ? 0.0f : b == 2 ? 0.5f : 1.0f; potEnum(3); break; }
            default: snprintf(o, n, "%d%%", mpMem->level); *norm = mpMem->level / 150.0f; break;
        }
        return;
    }
    if (mpPage == MP_PG_DRUM) {
        const int d = mpDrumEd();
        if (d < 0 || !dxMem) { snprintf(o, n, "-"); *norm = 0.0f; return; }
        mpEdFmt(d, mpSnd, k, o, n, norm);
        return;
    }
    const MpSnd& s = mpSndAt(mpSel, mpPage - 1);
    switch (k) {
        case 0: snprintf(o, n, "%s", mpSndName(mpDrumOf(mpSel, s.drum))); *norm = (s.drum + 1) / (float)MP_SND_END; potEnum(MP_SND_END + 1); break;
        case 1: snprintf(o, n, "%+d DEMI", s.semi); *norm = (s.semi + 24) / 48.0f; break;
        case 2: snprintf(o, n, "%d%%", s.lvl); *norm = s.lvl / 100.0f; break;
        default: snprintf(o, n, "x%.2f", exp2f(s.dec / 16.0f)); *norm = (s.dec + 32) / 64.0f; break;
    }
}
static bool mpPotLive(int i, char* out, size_t n, float* norm) {
    if (!mpMem || i < 0 || i > 3) return false;
    mpFmt(i, out, n, norm);
    return true;
}
static void mpPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    mpEnsure();
    if (!mpMem) return;
    if (mpPage == MP_PG_DRUM) {   // B3: the drum's sound, DRUMS's own editing
        const int dr = mpDrumEd();
        if (dr < 0 || !dxMem) return;
        for (int k = 0; k < 4; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            if (mpEdEdit(dr, mpSnd, k, d, potAcc(3 + k, MP_MODE * 4096 + 256 + mpSnd * 40 + dr))) {
                char vb[16]; float nm; mpEdFmt(dr, mpSnd, k, vb, sizeof vb, &nm);
                potPopupShow(mpEdPar(dr, mpSnd, k), vb);
            }
        }
        return;
    }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MP_MODE * 4096 + mpPage * 64 + (mpPage ? mpSel : 0));
        static const float kPer[2][4] = {{3, 29, 3, 150}, {MP_SND_END + 1, 48, 100, 64}};
        acc += d * kPer[mpPage ? 1 : 0][k];
        const int m = (int)acc; acc -= (float)m;
        if (!m) continue;
        if (mpPage == 0) {
            switch (k) {
                case 0: mpMem->quant = (uint8_t)grvClamp(mpMem->quant + m, 0, 2); break;
                case 1: mpMem->hatMs = (uint8_t)grvClamp(mpMem->hatMs + 5 * m, 5, 150); break;
                case 2: { MpLoop& L = mpLp(); int i = L.bars == 1 ? 0 : L.bars == 2 ? 1 : 2; L.bars = kMpBars[grvClamp(i + m, 0, 2)]; break; }
                default: mpMem->level = (uint8_t)grvClamp(mpMem->level + m, 0, 150); break;
            }
            continue;
        }
        const bool rel = mpPage == 2;
        MpSnd& s = mpSndAt(mpSel, rel ? 1 : 0);
        switch (k) {
            case 0: s.drum = (int8_t)grvClamp(s.drum + m, rel ? -1 : 0, MP_SND_END - 1); if (s.lvl == 0) s.lvl = 50; mpPlaySnd(s, 1.0f, mpSel); break;
            case 1: s.semi = (int8_t)grvClamp(s.semi + m, -24, 24); break;
            case 2: s.lvl = (uint8_t)grvClamp(s.lvl + m, 0, 100); break;
            default: s.dec = (int8_t)grvClamp(s.dec + m, -32, 32); break;
        }
    }
}
static void mpTick() {
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = constrain(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (fm1ClearAsk) { if (!fm1ClearByEnc) { if (jx < -0.6f) fm1ClearSel = 0; else if (jx > 0.6f) fm1ClearSel = 1; } return; }
    mpJoySemi = fabsf(jx) < 0.08f ? 0.0f : (jx > 0 ? jx - 0.08f : jx + 0.08f) / 0.92f * 12.0f;
    mpRollDiv = (int8_t)(jy < -0.5f ? 2 : jy > 0.5f ? 0 : 1);
}
static void mpDraw(char* buf, size_t bufN) {
    mpEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (!mpMem) { snprintf(buf, bufN, MP_NAME); oled.drawStr(0, 7, buf); oled.setFont(u8g2_font_6x10_tf); oled.drawStr(22, 60, "MEMOIRE PLEINE"); return; }
    MpLoop& L = mpLp();
    if (mpQueued >= 0) snprintf(buf, bufN, MP_NAME " %s %d %c>%c", drum2Playing ? "[>]" : "[ ]", bpm, 'A' + mpCur, 'A' + mpQueued);
    else               snprintf(buf, bufN, MP_NAME " %s %d  %c %dM", drum2Playing ? "[>]" : "[ ]", bpm, 'A' + mpCur, L.bars);
    oled.drawStr(0, 7, buf);
    if (mpRec) { oled.drawRBox(108, 0, 20, 8, 2); oled.setDrawColor(0); oled.drawStr(110, 7, "REC"); oled.setDrawColor(1); }
    else { snprintf(buf, bufN, "Q%s", kMpQName[mpMem->quant % 3]); oled.drawStr(127 - oled.getStrWidth(buf), 7, buf); }
    oled.drawHLine(0, 9, 128);
    // the loop: a lane a pad (pad 1 at the bottom), a press a bar, a release a dot, the playhead
    const int lTop = 11, lH = 2, x0 = 4, w = 124, len = mpLen();
    for (int b = 0; b <= L.bars * 4; b++) oled.drawPixel(x0 + b * (w - 1) / (L.bars * 4), lTop - 1);
    for (int i = 0; i < L.n; i++) {
        const MpEv& e = L.ev[i];
        if (e.t >= len) continue;
        const int p = e.f & 0x0F, x = x0 + (int)((int64_t)e.t * (w - 1) / len), y = lTop + (MP_PADS - 1 - p) * lH;
        if (e.f & MP_EV_REL) oled.drawPixel(x, y + 1); else oled.drawVLine(x, y, lH);
    }
    const unsigned long now = millis();
    for (int p = 0; p < MP_PADS; p++) if (now - mpFlash[p] < 90 || now - mpFlashRel[p] < 90) oled.drawVLine(1, lTop + (MP_PADS - 1 - p) * lH, lH);
    if (drum2Playing && mpRun && mpLastPos >= 0) {
        const int x = x0 + (int)(mpMod(mpLastPos, len) * (w - 1) / len);
        oled.setDrawColor(2); oled.drawVLine(x, lTop, MP_PADS * lH); oled.setDrawColor(1);
    }
    const int lBot = lTop + MP_PADS * lH;
    oled.drawHLine(0, lBot + 1, 128);
    // the keys as on the board: the FX row, then the pads (the press's drum, "+" when the release plays one)
    const int gTop = lBot + 3, cH = 9;
    oled.setFont(u8g2_font_4x6_tf);
    for (int s = 0; s < 16; s++) {
        const int cx = (s % 4) * 32, cy = gTop + (s / 4) * cH;
        bool lit; char t[12];
        {
            const int p = mpPadOfSlot(s);
            const MpSnd& a = mpSndAt(p, 0);
            lit = (mpDown >> p & 1) || now - mpFlash[p] < 90 || now - mpFlashRel[p] < 90;
            const char* nm = a.drum < 0 ? "-" : mpSndName(mpDrumOf(p, a.drum));
            if (mpIsHat(p)) snprintf(t, sizeof t, "%s%.4s", (mpDown >> p & 1) ? "O:" : "C:", nm);   // (the charley: open while held)
            else snprintf(t, sizeof t, "%.5s%s", nm, mpSndAt(p, 1).drum >= 0 ? "+" : "");
            if (p == mpSel) oled.drawFrame(cx, cy, 32, cH);
        }
        if (lit) { oled.drawBox(cx + 1, cy + 1, 30, cH - 2); oled.setDrawColor(0); }
        oled.drawStr(cx + 3, cy + 7, t);
        oled.setDrawColor(1);
    }
    const int pTop = gTop + 4 * cH + 2;
    oled.drawHLine(0, pTop - 1, 128);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawRBox(0, pTop + 1, 40, 9, 2);
    const int dEd = mpDrumEd();
    oled.setDrawColor(0); oled.drawStr(3, pTop + 8, mpPage == MP_PG_DRUM ? (dEd < 0 ? "DRUM" : mpEdLabel(dEd, mpSnd)) : kMpPageName[mpPage]); oled.setDrawColor(1);
    if (mpPage == 0) snprintf(buf, bufN, "%d COUPS", L.n);
    else if (mpPage == MP_PG_DRUM) snprintf(buf, bufN, "P%d %s %s", mpSel + 1, mpDrSide ? "REL" : "APP", mpEdName(dEd));
    else {
        const MpSnd& a = mpSndAt(mpSel, 0); const MpSnd& r = mpSndAt(mpSel, 1);
        snprintf(buf, bufN, "P%d %.5s>%.5s", mpSel + 1, a.drum < 0 ? "-" : mpSndName(mpDrumOf(mpSel, a.drum)), r.drum < 0 ? "-" : mpSndName(mpDrumOf(mpSel, r.drum)));
    }
    oled.drawStr(44, pTop + 8, buf);
    static const char* const kN[2][4] = {{"QUANT", "FERMETURE", "LONGUEUR", "NIVEAU"}, {"SON", "PITCH", "NIVEAU", "DUREE"}};
    const int kY = pTop + 17;
    for (int k = 0; k < 4; k++) {
        char v[16]; float nm;
        mpFmt(k, v, sizeof v, &nm);
        const char* nmK = mpPage == MP_PG_DRUM ? (dEd < 0 ? "-" : mpEdPar(dEd, mpSnd, k)) : kN[mpPage ? 1 : 0][k];
        snprintf(buf, bufN, GRV_POT_FMT " %-8.9s %s", GRV_POT_NUM(k), nmK, v);
        oled.drawStr(0, kY + k * 8, buf);
    }
    s_potEnumN = 0;   // (mpFmt's potEnum() calls are for potLive's catch, not the drawing)
    for (int p = 0; p < MP_PADS; p++) colRect(0, lTop + (MP_PADS - 1 - p) * lH, 128, lH, p == mpSel ? GC_WHITE : kDxCol[p & 7]);
    for (int s = 0; s < 16; s++) {
        const int p = mpPadOfSlot(s);
        const uint8_t c = mpIsHat(p) ? GC_YELLOW : (mpSndAt(p, 0).drum < 0 ? GC_GREY : kDxCol[mpSndAt(p, 0).drum & 7]);
        colRect((s % 4) * 32, gTop + (s / 4) * cH, 32, cH, c);
    }
    colRect(0, pTop, 128, 10, mpPage == 0 ? GC_TEAL : mpPage == 1 ? GC_ORANGE : mpPage == 2 ? GC_LIME : GC_VIOLET);
    for (int k = 0; k < 4; k++) colRect(0, kY - 7 + k * 8, 128, 8, GC_POT(k));
    if (mpRec) colRect(104, 0, 24, 8, GC_RED);
}
static void mpLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= KBD_GRID_IDX) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        const int s = mpSlotOf((uint8_t)r, (uint8_t)c);
        if (!mpMem || s < 0) { leds[li] = CHSV(0, 0, 0); continue; }
        const int p = mpPadOfSlot(s);
        if (mpIsHat(p)) { leds[li] = (mpDown >> p & 1) ? CHSV(40, 120, 255) : CHSV(40, 255, p == mpSel ? 110 : 45); continue; }   // (a charley: gold, bright while open)
        const MpSnd& a = mpSndAt(p, 0);
        const uint8_t hue = (uint8_t)((a.drum < 0 ? 0 : a.drum & 7) * 32);
        if (now - mpFlashRel[p] < 70)                  leds[li] = CHSV(0, 0, 220);            // the release's sound: white
        else if (keyState[r][c] || now - mpFlash[p] < 70) leds[li] = CHSV(hue, 170, 255);
        else if (a.drum < 0)                           leds[li] = CHSV(0, 0, 0);
        else                                           leds[li] = CHSV(hue, 230, p == mpSel ? 110 : 35);
    }
}
// The runner's metrics: 0 the loop (1-based), 1 its events, 2 hits since boot, 3 the picked pad (1-based), 4 the page, 5 REC,
// 6 QUANT, 7 the loop's bars, 8 ROLL's hits, 9 the releases' hits, 10 the FX on (mask), 11 the take, 12 the picked pad's release drum
// (+1, 0 none), 13 F4's bank, 14 the last event recorded's tick (+1, 0 none; 24 a 16th),
// 15 the hits since the clock started, 16 B3's sound page, 17 B3's drum (+1, 0 none)
uint32_t simtMpc(int k) {
#ifndef MP_INST2
    if (currentMode == MODE_MPC2) return ::dx2::simtMpc(k);   // (MPC2's own state)
#endif
    if (!mpMem) mpEnsure();
    if (!mpMem) return 0;
    switch (k) {
        case 0: return mpCur + 1u;
        case 1: return mpLp().n;
        case 2: return mpHits;
        case 3: return mpSel + 1u;
        case 4: return mpPage;
        case 5: return mpRec ? 1u : 0u;
        case 6: return mpMem->quant;
        case 7: return mpLp().bars;
        case 8: return mpRollHits;
        case 9: return mpRelHits;
        case 10: return mpFxOn;
        case 11: return mpTake;
        case 12: return (uint32_t)(mpSndAt(mpSel, 1).drum + 1);
        case 13: return mpMem->bank;
        case 14: return (uint32_t)(mpLastRecT + 1);
        case 15: return mpRunHits;
        case 16: return mpSnd;
        case 17: return (uint32_t)(mpDrumEd() + 1);
        case 18: return mpDampHits;
        case 23: return (uint32_t)(mpLastDrum + 1);
        case 24: return mpMem ? mpMem->snd[mpSel % MP_PADS][0].lvl : 0u;   // the picked pad's press level (F4's factory kit, test 135)
        case 19: case 20: case 21: case 22: return (uint32_t)lroundf(audioMetalPadAmp((uint8_t)(MP_HAT_ENG + k - 19)) * 1000.0f);   // charley 1..4's open voice (x 1000)
    }
    return 0;
}
#undef MP_MODE
#undef MP_NAME
#undef MP_ACOU
#undef MP_SND_END
#undef MP_Q

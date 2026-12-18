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
// K4 DUREE). The joystick's X bends every hit +-12 semitones. F4 the metronome. F2 twice: BEAT (MESURES 1 / 2 / 4, groove, swing) as
// in the sequencers. B3 (2026-12-18, the owner: "je veux que B3 servent à accéder aux paramètres du drum en cours, comme dans DRUMS, et
// que le réglage de X bar se fasse via F2 menu double clic"): the DRUM page = the last pad struck's drum (its release's from RELACHE) on
// DRUMS's own sound pages (K4 the model on the first, METAL 5 pages, MACHINE 2: B3 again the next, past the last back where it was);
// it edits DRUMS's kit itself (MPC plays DRUMS's 16 drums).

#define MP_PADS   16             // (12 until 2026-12-18: + the top row's 4 charleys)
#define MP_HAT0   12             // the first charley pad
#define MP_FX     4
#define MP_LOOPS  4
#define MP_EV     384
#define MP_TPS    24              // ticks a 16th (96 a beat)
#define MP_BAR    (16 * MP_TPS)
#define MP_EV_REL  0x80           // MpEv::f: a release
#define MP_EV_SKIP 0x40           // recorded ahead of the playhead: not played again on this pass
struct MpSnd { int8_t drum; int8_t semi; uint8_t lvl; int8_t dec; };   // drum -1: none; dec: the length x 2^(dec/16)
struct MpEv  { uint16_t t; uint8_t f; uint8_t take; };
struct MpLoop { uint16_t n; uint8_t bars; uint8_t pad_; MpEv ev[MP_EV]; };
struct MpMem {
    MpSnd  snd[MP_PADS][2];      // [pad][0 the press, 1 the release]
    MpLoop lp[MP_LOOPS];
    uint8_t quant, roll, level, metro;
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
static uint32_t mpOrg = 0, mpBarSeen = 0;
static int64_t mpLastPos = -1;                 // the last tick played (from mpOrg's bar)
static volatile uint16_t mpDown = 0;           // the pads held (bit p)
static volatile uint8_t mpFxWant = 0;          // the FX keys held (the keys' task), applied by loop()
static uint8_t mpFxOn = 0;
static uint32_t mpFiltStart = 0;
static uint32_t mpFlash[MP_PADS] = {}, mpFlashRel[MP_PADS] = {};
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
enum { MP_CY_OHH = DX_PADS, MP_CY_RIDE, MP_CY_CRASH, MP_CY_PED, MP_CY_CHH, MP_CY_END };
#define MP_CY_N   (MP_CY_END - DX_PADS)
#define MP_CY_ENG 16                            // the METAL engine's pads 16..20
static const char* const kMpCyName[MP_CY_N] = {"HAT", "RIDE", "CRSH", "PED", "CHIK"};
static inline bool mpIsCy(int d) { return d >= DX_PADS && d < MP_CY_END; }
static const char* mpSndName(int d) { return d < 0 ? "AUCUN" : mpIsCy(d) ? kMpCyName[d - DX_PADS] : dxPadName((uint8_t)d); }
static void mpCyPatch(int i, MetalPatch& p) {
    static const uint8_t kSrc[MP_CY_N] = {10, 15, 13, 8, 6};          // mtFactoryPatch()'s OP.HH RIDE CRASH PED.HH CL.HH
    static const uint8_t kCut[MP_CY_N] = {88, 86, 90, 86, 88};
    static const float   kDec[MP_CY_N] = {0.9f, 2.4f, 2.8f, 0.16f, 0.07f};
    mtFactoryPatch(kSrc[i], p);
    p.crush = 0; p.cutoff = kCut[i]; p.decay = kDec[i];
    p.drive = p.drive > 20 ? p.drive - 20 : 0;
    if (i < 3) { p.ring_time = 3.5f; p.ring_feedback = 35; p.ring_mix = 18; p.ring_tone = 85; }
}
static void mpCySend() { for (int i = 0; i < MP_CY_N; i++) { MetalPatch p; mpCyPatch(i, p); audioMetalSetPad((uint8_t)(MP_CY_ENG + i), p); } }
// B3's drum: the picked pad's press drum, or its release's (came from RELACHE); -1 none
static int mpDrumEd() {
    if (!mpMem) return -1;
    const int r = mpMem->snd[mpSel][1].drum, a = mpMem->snd[mpSel][0].drum;
    const int d = mpDrSide && r >= 0 ? r : (a >= 0 ? a : r);
    return d < DX_PADS ? d : -1;   // (MPC's own cymbals: no DRUMS page)
}

static void mpFactoryKit() {
    // pad: press drum / semi / level, release drum / semi / level (DRUMS's factory kit: 0 KICK 1 RIM 2 SNARE 3 CLAP 4 SNARE2 5 LOWTOM
    // 6 CL.HH 7 FL.TOM 8 KK1 9 SN1 10 CHH 11 OHH 12 ZAP 13 SWP 14 BLP 15 RIS)
    // the charleys (13..16), MPC's own cymbals: an open hat closed by the release on its pedal chick, a brighter one on a closed chick,
    // a ride and a crash grabbed (silent close)
    static const int8_t k[MP_PADS][7] = {
        {0, 0, 100, -1, 0, 0, 0},    {2, 0, 100, 2, 1, 28, 0},    {8, 0, 95, 10, 0, 40, 0},    {9, 0, 100, 1, 0, 35, 0},
        {6, 0, 80, 10, 0, 45, 0},    {10, 0, 70, 10, 2, 35, 0},   {11, 0, 75, 6, 0, 50, 0},    {3, 0, 90, 4, 0, 30, 0},
        {1, 0, 80, 1, 5, 40, 0},     {4, 0, 95, -1, 0, 0, 0},     {5, 0, 85, 7, 0, 50, 0},     {12, 0, 70, 13, 0, 50, 0},
        {MP_CY_OHH, 0, 80, MP_CY_PED, 0, 55, 0},  {MP_CY_OHH, 3, 72, MP_CY_CHH, 3, 45, 0},
        {MP_CY_RIDE, 0, 70, -1, 0, 0, 0},        {MP_CY_CRASH, 0, 75, -1, 0, 0, 0},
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
    ev(1, 7 * MP_TPS, 8, false); ev(1, 15 * MP_TPS, 8, false);
    for (int s = 0; s < 16; s += 2) { ev(1, s * MP_TPS, 4, false); ev(1, (s + 1) * MP_TPS, 4, true); }
}

// ==================== MPC: the hits ====================
static void mpPlaySnd(const MpSnd& s, float velMul) {
    if (s.drum < 0 || s.drum >= MP_CY_END || !s.lvl) return;
    const float v = s.lvl / 100.0f * 0.85f * velMul * (mpMem->level / 100.0f);
    if (mpIsCy(s.drum)) { audioMetalHit((uint8_t)(MP_CY_ENG + s.drum - DX_PADS), grvClamp(v, 0.0f, 1.5f), s.semi + mpJoySemi, exp2f(s.dec / 16.0f)); return; }
    dxHit((uint8_t)s.drum, grvClamp(v, 0.0f, 1.5f), s.semi + mpJoySemi, exp2f(s.dec / 16.0f));
}
static void mpHit(uint8_t pad, bool rel, float velMul = 1.0f) {
    if (!mpMem || pad >= MP_PADS) return;
    if (rel && mpIsHat(pad)) {   // the charley closed: its open sound choked (then the chick, if any)
        const int8_t d = mpMem->snd[pad][0].drum;
        if (d >= 0 && d < DX_PADS) dxChoke((uint8_t)d, mpMem->hatMs);
        else if (mpIsCy(d)) audioMetalChoke((uint8_t)(MP_CY_ENG + d - DX_PADS), mpMem->hatMs);
        mpFlashRel[pad] = millis();
    }
    const MpSnd& s = mpMem->snd[pad][rel ? 1 : 0];
    if (s.drum < 0) return;
    (rel ? mpFlashRel : mpFlash)[pad] = millis();
    mpHits++; mpRunHits++; if (rel) mpRelHits++;
    mpPlaySnd(s, velMul);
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
    const uint8_t pad = f & 0x0F;
    int64_t t = raw;
    if (!fromRoll) {
        if (!(f & MP_EV_REL)) {
            const int q = kMpQTicks[mpMem->quant % 3];
            const int64_t qt = q ? (int64_t)floorf((float)raw / q + 0.5f) * q : raw;
            mpQDelta[pad] = (int16_t)grvClamp((int)(qt - raw), -MP_TPS, MP_TPS);
            t = qt;
        } else t = raw + mpQDelta[pad];
    }
    if (L.n >= MP_EV) { msgShow("MPC", "BOUCLE PLEINE"); return; }
    // ahead of what has played (within half the loop): played live already, not again when the playhead reaches it
    const int64_t ahead = mpMod(t - mpLastPos, len);
    const bool skip = mpLastPos >= 0 && ahead >= 1 && ahead <= len / 2;
    L.ev[L.n++] = {(uint16_t)mpMod(t, len), (uint8_t)(f | (skip ? MP_EV_SKIP : 0)), mpTake};
    mpLastRecT = (int32_t)mpMod(t, len);
    mpAdded = true;
}
static void mpClick(int64_t beat) {
    const bool one = mpMod(beat, 4) == 0;
    playDrum(DRUM2_CH, one ? 0.7f : 0.38f, (uint8_t)(kDrum2DefaultPitch[DRUM2_CH] + (one ? 7 : 0)), kDrum2DefaultDecay[DRUM2_CH] * 0.4f);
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
        mpHit(e.f & 0x0F, e.f & MP_EV_REL);
    }
    if (mpMem->metro && currentMode == MODE_MPC) {
        const int64_t b0 = mpLastPos < 0 ? -1 : mpLastPos / (4 * MP_TPS), b1 = pos / (4 * MP_TPS);
        if (b1 > b0) mpClick(b1);
    }
    if (mpRec && mpLastPos >= 0 && pos / len > mpLastPos / len && mpAdded) { mpTake++; mpAdded = false; }   // a turn: a new take
    mpLastPos = pos;
}
static void mpStartRun() { mpRunHits = 0; mpRun = true; mpOrg = g_seqBars; mpBarSeen = g_seqBars; mpLastPos = -1; }
static void mpQueue(uint8_t l) {
    l %= MP_LOOPS;
    char v[4] = {(char)('A' + l), 0};
    if (!drum2Playing || l == mpCur) { mpCur = l; mpQueued = -1; mpLastPos = mpRun ? mpPosAt(millis()) : -1; bigPopupShow("MPC  BOUCLE", v, ""); }
    else { mpQueued = (int8_t)l; bigPopupShow("MPC  BOUCLE", v, "A LA FIN DE LA MESURE"); }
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
    if (!(mpFxOn & 1) || currentMode != MODE_MPC) return;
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
        if (mpRec && drum2Playing && mpRun) mpRecord(p, (int64_t)gi * div, true);
    }
}
// loop(), every mode: the queued hits recorded, the FX, the loop played on the shared clock
static void mpLoopTick() {
    if (!mpMem) return;
    const uint32_t now = millis();
    if (currentMode != MODE_MPC) mpFxWant = 0;
    mpFxSync(mpFxWant);
    if (mpFxOn & 2) {   // FILTRE: the low-pass opening over half a bar (the punch's LP SWEEP ramp)
        const float t = grvClamp((now - mpFiltStart) * bpm / 120000.0f, 0.0f, 1.0f);
        const float mn = fxList[0].paramMin[0], mx = fxList[0].paramMax[0];
        fxList[0].params[0] = mn * powf(mx / mn, t);
        applyFxEffect(0, true);
    }
    if (!drum2Playing) mpRun = false;
    while (mpQTail != mpQHead) {
        const MpQ q = mpQ[mpQTail];
        mpQTail = (uint8_t)((mpQTail + 1) % 32);
        if (!mpRec) continue;
        if (!drum2Playing && !(q.f & MP_EV_REL) && currentMode == MODE_MPC) {   // REC armed, stopped: the first tap starts the clock on it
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
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "METRO"};
    if (mpPage == 0) return {"PAGE", "QUANT", "FERMETURE", "LONGUEUR", "NIVEAU", "PLAY", "FX", "REC", "METRO"};
    if (mpPage == MP_PG_DRUM) {
        const int d = mpDrumEd();
        if (d < 0) return {"PAGE", "-", "-", "-", "-", "PLAY", "FX", "REC", "METRO"};
        return {"PAGE", dxParNameOf((uint8_t)d, mpSnd, 0), dxParNameOf((uint8_t)d, mpSnd, 1), dxParNameOf((uint8_t)d, mpSnd, 2), dxParNameOf((uint8_t)d, mpSnd, 3), "PLAY", "FX", "REC", "METRO"};
    }
    return {"PAGE", "SON", "PITCH", "NIVEAU", "DUREE", "PLAY", "FX", "REC", "METRO"};
}
static void mpEnter(uint8_t prev) { (void)prev; mpEnsure(); mpCySend(); audioPunchPrepare(); }
static void mpExit(uint8_t next) {
    (void)next;
    mpFxWant = 0; mpFxSync(0);
    mpDown = 0; mpJoySemi = 0.0f; mpRollDiv = 1;
}
static void mpButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the metronome
    if (!pressed || !mpMem) return;
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) { mpRec = !mpRec; if (mpRec) { mpTake++; mpAdded = false; } msgShow("REC", mpRec ? (drum2Playing ? "ARME" : "TAPE POUR LANCER") : "OFF"); }
    if (btn == 3) { mpMem->metro ^= 1; msgShow("METRONOME", mpMem->metro ? "ON" : "OFF"); }
}
static void mpDrumBtn() {
    if (mpPage != MP_PG_DRUM) {
        mpPgBack = mpPage; mpDrSide = mpPage == 2 ? 1 : 0; mpSnd = 0; mpPage = MP_PG_DRUM;
    } else {
        const int d = mpDrumEd();
        if (d < 0 || ++mpSnd >= dxSndPagesOf((uint8_t)d)) { mpSnd = 0; mpPage = mpPgBack; potPopupShow("PAGE", kMpPageName[mpPage]); return; }
    }
    const int d = mpDrumEd();
    char v[24]; snprintf(v, sizeof v, "%s %s", d < 0 ? "AUCUN" : dxPadName((uint8_t)d), d < 0 ? "" : dxSndLabelOf((uint8_t)d, mpSnd));
    potPopupShow("DRUM", v);
}
[[maybe_unused]] static void mpLenNext() {   // (B3 until 2026-12-18; the bars: BEAT's panel, K3 on JEU)
    MpLoop& L = mpLp();
    int i = 0; while (i < 2 && kMpBars[i] != L.bars) i++;
    L.bars = kMpBars[(i + 1) % 3];
    char v[12]; snprintf(v, sizeof v, "%d MES", L.bars);
    bigPopupShow("MPC  LONGUEUR", v, "");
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
        snprintf(lbl, n, "%s", mpPage != MP_PG_DRUM || d < 0 ? "DRUM" : dxSndLabelOf((uint8_t)d, mpSnd));
        return true;
    }
    return false;
}
static void mpKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task: plays, queues; loop() records)
    if (!mpMem) return;
    const int s = mpSlotOf(row, col);
    if (s < 0) return;
    const int p = mpPadOfSlot(s);
    if (pressed) { mpDown |= (uint16_t)(1u << p); mpLast = (uint8_t)p; mpSel = (uint8_t)p; }
    else mpDown &= (uint16_t)~(1u << p);
    mpHit((uint8_t)p, !pressed);
    if (mpMem->snd[p][pressed ? 0 : 1].drum >= 0 || (!pressed && mpIsHat(p))) mpQPush((uint8_t)(p | (pressed ? 0 : MP_EV_REL)));   // (a charley's close: recorded)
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
        dxFmtOf((uint8_t)d, mpSnd, k, o, n, norm);
        return;
    }
    const MpSnd& s = mpMem->snd[mpSel][mpPage - 1];
    switch (k) {
        case 0: snprintf(o, n, "%s", mpSndName(s.drum)); *norm = (s.drum + 1) / (float)MP_CY_END; potEnum(MP_CY_END + 1); break;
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
            if (dxSndEdit((uint8_t)dr, mpSnd, k, d, potAcc(3 + k, MODE_MPC * 4096 + 256 + mpSnd * 16 + dr))) {
                char vb[16]; float nm; dxFmtOf((uint8_t)dr, mpSnd, k, vb, sizeof vb, &nm);
                potPopupShow(dxParNameOf((uint8_t)dr, mpSnd, k), vb);
            }
        }
        return;
    }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_MPC * 4096 + mpPage * 64 + (mpPage ? mpSel : 0));
        static const float kPer[2][4] = {{3, 29, 3, 150}, {MP_CY_END + 1, 48, 100, 64}};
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
        MpSnd& s = mpMem->snd[mpSel][rel ? 1 : 0];
        switch (k) {
            case 0: s.drum = (int8_t)grvClamp(s.drum + m, rel ? -1 : 0, MP_CY_END - 1); if (s.lvl == 0) s.lvl = 50; mpPlaySnd(s, 1.0f); break;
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
    if (!mpMem) { snprintf(buf, bufN, "MPC"); oled.drawStr(0, 7, buf); oled.setFont(u8g2_font_6x10_tf); oled.drawStr(22, 60, "MEMOIRE PLEINE"); return; }
    MpLoop& L = mpLp();
    if (mpQueued >= 0) snprintf(buf, bufN, "MPC %s %d %c>%c", drum2Playing ? "[>]" : "[ ]", bpm, 'A' + mpCur, 'A' + mpQueued);
    else               snprintf(buf, bufN, "MPC %s %d  %c %dM", drum2Playing ? "[>]" : "[ ]", bpm, 'A' + mpCur, L.bars);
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
            const MpSnd& a = mpMem->snd[p][0];
            lit = (mpDown >> p & 1) || now - mpFlash[p] < 90 || now - mpFlashRel[p] < 90;
            const char* nm = a.drum < 0 ? "-" : mpSndName(a.drum);
            if (mpIsHat(p)) snprintf(t, sizeof t, "%s%.4s", (mpDown >> p & 1) ? "O:" : "C:", nm);   // (the charley: open while held)
            else snprintf(t, sizeof t, "%.5s%s", nm, mpMem->snd[p][1].drum >= 0 ? "+" : "");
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
    oled.setDrawColor(0); oled.drawStr(3, pTop + 8, mpPage == MP_PG_DRUM ? (dEd < 0 ? "DRUM" : dxSndLabelOf((uint8_t)dEd, mpSnd)) : kMpPageName[mpPage]); oled.setDrawColor(1);
    if (mpPage == 0) snprintf(buf, bufN, "%d COUPS", L.n);
    else if (mpPage == MP_PG_DRUM) snprintf(buf, bufN, "P%d %s %s", mpSel + 1, mpDrSide ? "REL" : "APP", dEd < 0 ? "AUCUN" : dxPadName((uint8_t)dEd));
    else {
        const MpSnd& a = mpMem->snd[mpSel][0]; const MpSnd& r = mpMem->snd[mpSel][1];
        snprintf(buf, bufN, "P%d %.5s>%.5s", mpSel + 1, a.drum < 0 ? "-" : mpSndName(a.drum), r.drum < 0 ? "-" : mpSndName(r.drum));
    }
    oled.drawStr(44, pTop + 8, buf);
    static const char* const kN[2][4] = {{"QUANT", "FERMETURE", "LONGUEUR", "NIVEAU"}, {"SON", "PITCH", "NIVEAU", "DUREE"}};
    const int kY = pTop + 17;
    for (int k = 0; k < 4; k++) {
        char v[16]; float nm;
        mpFmt(k, v, sizeof v, &nm);
        const char* nmK = mpPage == MP_PG_DRUM ? (dEd < 0 ? "-" : dxParNameOf((uint8_t)dEd, mpSnd, k)) : kN[mpPage ? 1 : 0][k];
        snprintf(buf, bufN, GRV_POT_FMT " %-8.9s %s", GRV_POT_NUM(k), nmK, v);
        oled.drawStr(0, kY + k * 8, buf);
    }
    s_potEnumN = 0;   // (mpFmt's potEnum() calls are for potLive's catch, not the drawing)
    for (int p = 0; p < MP_PADS; p++) colRect(0, lTop + (MP_PADS - 1 - p) * lH, 128, lH, p == mpSel ? GC_WHITE : kDxCol[p & 7]);
    for (int s = 0; s < 16; s++) {
        const int p = mpPadOfSlot(s);
        const uint8_t c = mpIsHat(p) ? GC_YELLOW : (mpMem->snd[p][0].drum < 0 ? GC_GREY : kDxCol[mpMem->snd[p][0].drum & 7]);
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
        if (idx < 0 || idx >= NUM_LEDS + 4) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        const int s = mpSlotOf((uint8_t)r, (uint8_t)c);
        if (!mpMem || s < 0) { leds[li] = CHSV(0, 0, 0); continue; }
        const int p = mpPadOfSlot(s);
        if (mpIsHat(p)) { leds[li] = (mpDown >> p & 1) ? CHSV(40, 120, 255) : CHSV(40, 255, p == mpSel ? 110 : 45); continue; }   // (a charley: gold, bright while open)
        const MpSnd& a = mpMem->snd[p][0];
        const uint8_t hue = (uint8_t)((a.drum < 0 ? 0 : a.drum & 7) * 32);
        if (now - mpFlashRel[p] < 70)                  leds[li] = CHSV(0, 0, 220);            // the release's sound: white
        else if (keyState[r][c] || now - mpFlash[p] < 70) leds[li] = CHSV(hue, 170, 255);
        else if (a.drum < 0)                           leds[li] = CHSV(0, 0, 0);
        else                                           leds[li] = CHSV(hue, 230, p == mpSel ? 110 : 35);
    }
}
// The runner's metrics: 0 the loop (1-based), 1 its events, 2 hits since boot, 3 the picked pad (1-based), 4 the page, 5 REC,
// 6 QUANT, 7 the loop's bars, 8 ROLL's hits, 9 the releases' hits, 10 the FX on (mask), 11 the take, 12 the picked pad's release drum
// (+1, 0 none), 13 the metronome, 14 the last event recorded's tick (+1, 0 none; 24 a 16th),
// 15 the hits since the clock started, 16 B3's sound page, 17 B3's drum (+1, 0 none)
uint32_t simtMpc(int k) {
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
        case 12: return (uint32_t)(mpMem->snd[mpSel][1].drum + 1);
        case 13: return mpMem->metro;
        case 14: return (uint32_t)(mpLastRecT + 1);
        case 15: return mpRunHits;
        case 16: return mpSnd;
        case 17: return (uint32_t)(mpDrumEd() + 1);
    }
    return 0;
}

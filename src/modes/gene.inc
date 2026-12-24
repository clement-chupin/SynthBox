// MODE_GENE ("GENE"): an automatic genetic music generator (2026-12-18, the owner: "je veux fusionner les modes NOOB et GEN, utilisé au
// mieux les B1-3, utiliser les instruments de FM1 / DX7. Le but de ce nouveau mode serait un générateur de musique génétique automatique.
// Supprime le mode MOD"). It takes MOD's place (the enum, the GENER tab); NOOB and GEN are off the menu (their code kept: CLEANUP 3a17).
//
// A genome = a 4-bar phrase: a chord progression (a scale degree a bar), drums (kick / snare / closed / open hat as 16-step masks, the 4th
// bar its own fill), a bass (a chord tone a step), a melody (two 16-step motifs A / B and a form: A B A' rest... A' = A moved with the
// chord), chord stabs (a rhythm, a length, a voicing), the instruments (an FM1 synth for the bass, a DX7 patch for the melody and chords).
// The notes are degrees of the GAMME / TONIQUE (FX twice; the chromatic scale: the natural minor), so everything stays in key.
// Eight genomes live at once. The one playing (the current) loops for DUREE (4 / 8 / 16 bars), then a child is born: one parent the current
// (continuity, 60 %) or a tournament's winner, the other a tournament's winner (the fitter of 3), each lane from one or the other, then
// mutated (MUTATION %); it replaces the least fit (never the current nor the best) and plays next. Steady-state: the music changes a bit at
// each phrase and drifts toward what scores well.
// The fitness (automatic, 0..100): kick on the one, snare on 2 and 4, hats as dense as DENSITE, syncopation as COMPLEXITE; the bass with the
// kicks and on the roots; a melody moving by steps, in range, ending on a chord tone, breathing; a progression from the tonic to a cadence;
// plus the owner's votes (GARDER +1, SUIVANT -1).
//
// GENE as GEST (2026-12-18, the owner: "j'aimerais pouvoir accéder aux instruments en question. Que GENE soit interfacé avec les patterns
// et instruments qu'il contrôle afin de pouvoir naviguer entre eux. Ce serait très similaire au mode GEST"; picked: a 3 x 4 grid of its
// own, B1 GARDER). The current genome is WRITTEN into real patterns: DRUMS's (kick, snare, hats on DRUMS's drums 1 / 3 / 7, 64 steps),
// FM1's (the bass) and DX7's (the chords and the melody, 4 notes a step), patterns 5..8 (GE_PAT0 + a column) of each, never 1..4; FM1's
// and DX7's instruments are the genome's (or the SONS page's). Those tracks' own sequencers play them on the shared clock, in any mode;
// the evolution runs only while GENE is shown. The write column (`GeMem::col`) is the one GENE rewrites at each child; B1 GARDER keeps it
// (`kept`: never written again, a vote up) and GENE moves to the next free column (the rows following it jump there at the phrase).
// Keys (COLS, the 4 x 4; since 2026-12-18 pm, the owner: "pour les 4 pistes : un mute/unmute, un mutation, un cancel mutation, et un
// pattern suivant"): a column a lane (DRUMS BASSE MELODIE ACCORDS), from the top MUTE (the lane left out of every column, `mute`), MUTATION
// (that lane of the column it plays mutated, written at once), ANNULER (its last mutation undone, 4 kept a lane), SUIVANT (its track on the
// next column of 5..8; MELODIE and ACCORDS share DX7's; the write column: the track follows GENE again), a double tap on SUIVANT opens
// DRUMS / FM1 / DX7 on it (B1 held or encoder B's push: back to GENE, as from GEST). Each column keeps the genome written there (`colG`), so a
// mute / an undo writes it again. Encoder B turned =
// every row to the next column, pushed = NOUVELLE POPULATION (pushed again). B1 GARDER / LIBERER (a kept column picked: freed), B2 SUIVANT
// (a vote down, the next child at the bar), B3 BOND (a child mutated hard), F1 PLAY, F2 GEL (no evolution), F3 FX, F4 the page
// (EVOLUTION: K1 MUTATION, K2 DENSITE, K3 COMPLEXITE, K4 DUREE; SONS: K1 the FM1 bass, K2 the DX7 patch (AUTO = the genes'; an instrument
// changed in FM1 / DX7 is kept: locked), K3 the melody's octave, K4 the drums' level). The joystick's X bends both instruments.
#define GE_POP    8
#define GE_STEPS  16
#define GE_BARS   4
#define GE_LANES  4
#define GE_REST   (-1)
#define GE_HOLD   (-2)
#define GE_COLS   4                                  // the columns: patterns 5..8
#define GE_DX_VOICES 4   // the DX7's voices while GENE is shown (6: the releases piled up, ~90 us a voice on the board)
#define GE_UNDO   4                                  // ANNULER: a lane's last mutations
// DRUMS's factory METAL drums 1, 3, 7 (KICK SNARE CL.HH; the open hat = the closed one long). Not its DRUMS sounds 9-12: on the Pads
// engine (samples mapped from the flash) they took ~360 us a block on core 1 beside the DX7; METAL renders on core 0 under load.
enum { GE_KICK = 0, GE_SNARE = 2, GE_CHH = 6 };
static const char* const kGeLane[GE_LANES] = {"DRUMS", "BASSE", "MELODIE", "ACCORDS"};
static const char* const kGeLaneS[GE_LANES] = {"DRM", "BAS", "MEL", "ACC"};
static const uint8_t kGeLaneCol[GE_LANES] = {GC_ORANGE, GC_GREEN, GC_CYAN, GC_VIOLET};
static const uint8_t kGeLaneHue[GE_LANES] = {20, 96, 140, 200};
static const char* const kGeRoman[7] = {"I", "II", "III", "IV", "V", "VI", "VII"};
static const uint8_t kGeDur[3] = {4, 8, 16};

struct GeGene {
    uint16_t kick, snare, hat, ohat, fillK, fillS;   // drums: 16-step masks (bars 1-3), the 4th bar's kick / snare
    uint8_t  prog[GE_BARS];                          // a scale degree a bar (0 = the tonic)
    int8_t   bass[GE_STEPS];                         // a chord tone (0 root, 1 third, 2 fifth, 3 octave) or GE_REST
    int8_t   mA[GE_STEPS], mB[GE_STEPS];             // the melody's motifs: a degree 0..13, GE_REST or GE_HOLD
    uint8_t  form[GE_BARS];                          // 0 A, 1 B, 2 A' (moved with the chord), 3 rest
    uint16_t chRhy;                                  // the chord stabs
    uint8_t  chLen, voicing;                         // the stabs' length (steps), 0 triad 1 seventh 2 sus2 3 open
    int16_t  fmInst, dxInst;                         // the bass's FM1 synth, the DX7 patch
    int8_t   votes;                                  // the owner's: +1 a like, -1 a skip
    uint8_t  fit;                                    // the fitness, 0..100 (votes included)
    uint16_t born;                                   // its generation
};
struct GeMem {
    GeGene pop[GE_POP];
    uint8_t mut, dens, cplx, dur;                    // EVOLUTION: % / % / % / kGeDur index
    int16_t lockFm, lockDx;                          // SONS: -1 AUTO (the genes'), else that instrument
    int8_t  oct;                                     // the melody's octave shift
    uint8_t drumLvl;                                 // %
    uint8_t col, kept;                               // the write column (0..3), the kept ones (bits)
    // the 16 keys (2026-12-18, the owner: "pour les 4 pistes : un mute/unmute, un mutation, un cancel mutation, et un pattern suivant"):
    GeGene  colG[GE_COLS];                           // the genome each column (pattern 5..8) holds, as written
    uint8_t colOk;                                   // the columns written (bits)
    uint8_t mute;                                    // the lanes muted (bits): not written into any column
    struct { GeGene g; int8_t col; } undo[GE_LANES][GE_UNDO];   // each lane's mutations, the newest last: the genome before, its column
    uint8_t undoN[GE_LANES];
};
static GeMem*   geMem = nullptr;
static uint8_t  geCur = 0, gePage = 0, geBar = 0, geBarsIn = 0;
static int8_t   geWant = -1;                         // a genome picked (encoder B / BOND): from the next phrase
static bool     geFrozen = false, geStarted = false, geJumpNow = false, geInit = false;
static uint16_t geGen = 0;
static uint32_t geRngS = 0x6E6E6531u;
static int16_t  geLoadedFm = -1, geLoadedDx = -1;
static uint32_t geChildren = 0, geDirty = 0;
static float    geJoyX = 0.0f;
static uint16_t geReq = 0;                  // the keys' MUTE / MUTATION / ANNULER asked (bit action x 4 + lane), done by geTick()
// the grid (GEST's): rows DRUMS / FM1 / DX7, columns = patterns GE_PAT0..+3 of each
#define GE_PAT0 4
enum { GE_R_DRUMS, GE_R_FM1, GE_R_DX7, GE_ROWS };
static const char* const kGeRow[GE_ROWS] = {"DRM", "FM1", "DX7"};
static const uint8_t kGeRowCol[GE_ROWS] = {GC_ORANGE, GC_GREEN, GC_CYAN};
static const uint8_t kGeRowHue[GE_ROWS] = {20, 96, 140};
static uint8_t  geFollow = 0;                        // the rows following the write column
static uint8_t  geSel = 0;                           // the column last picked (B1 LIBERER on a kept one)

static inline uint32_t geRng() { geRngS ^= geRngS << 13; geRngS ^= geRngS >> 17; geRngS ^= geRngS << 5; return geRngS; }
static inline int geRand(int n) { return n > 0 ? (int)(geRng() % (uint32_t)n) : 0; }
static inline bool geChance(int pct) { return geRand(100) < pct; }
static inline int geBits(uint16_t m) { int n = 0; while (m) { n += m & 1; m >>= 1; } return n; }

// ==================== GENE: the scale ====================
static Scale geScale() { const Scale s = (Scale)g_set.scale; return s == SCALE_CHROMATIC || s >= SCALE_COUNT ? SCALE_MINOR : s; }
static uint8_t geNote(int deg, int oct) {   // a scale degree (may be negative or past the octave) at octave oct (4 = middle C's)
    const Scale s = geScale();
    const int n = scaleSizeOf(s);
    int o = deg >= 0 ? deg / n : -((n - 1 - deg) / n);
    const int d = deg - o * n;
    return (uint8_t)grvClamp(12 * (oct + 1 + o) + noteMap.getRoot() + scaleInterval(s, d), 12, 120);
}
static int geSize() { return scaleSizeOf(geScale()); }
static int geChordTone(int root, int t, uint8_t voicing) {   // chord tone t (0 root, 1 third, 2 fifth, 3 the 4th note) in scale degrees
    static const int8_t kV[4][4] = {{0, 2, 4, 7}, {0, 2, 4, 6}, {0, 1, 4, 7}, {0, 4, 7, 9}};
    return root + kV[voicing & 3][t & 3];
}

// ==================== GENE: the genes ====================
static int geFmCount() { return fe_inst_count(); }
static int geRandomFm() {   // a synth of FM1's bank, a bass's when the bank has a bass category
    const int n = geFmCount();
    if (n <= 0) return 0;
    for (int tries = 0; tries < 24; tries++) {
        const int i = geRand(n);
        const char* c = fe_cat_name(fe_inst_cat(i));
        if (c && strstr(c, "BAS")) return i;
    }
    return geRand(n);
}
static int geRandomDx() { const int n = audioDxCount(); return n > 0 ? geRand(n) : 0; }
static uint16_t geRandMask(int hits, int bias) {   // hits spread over 16, on the 8ths more often unless bias (syncopation %)
    uint16_t m = 0;
    for (int k = 0; k < hits * 3 && geBits(m) < hits; k++) {
        const int s = geRand(16);
        if ((s & 1) && !geChance(bias)) continue;
        m |= (uint16_t)(1u << s);
    }
    return m;
}
static void geRandDrums(GeGene& g) {
    const int d = geMem->dens, c = geMem->cplx;
    g.kick = (uint16_t)(1u | geRandMask(1 + geRand(3), c));
    g.snare = (uint16_t)((geChance(85) ? (1u << 4 | 1u << 12) : (1u << 12)) | (geChance(c) ? geRandMask(1, c) & ~1u : 0));
    const int hats = 4 + d * 12 / 100;
    g.hat = hats >= 8 && geChance(60) ? (hats >= 14 ? 0xFFFF : 0x5555) : geRandMask(hats, c);
    g.ohat = geChance(50) ? (uint16_t)(1u << (2 + 4 * geRand(4))) : 0;
    g.hat &= (uint16_t)~g.ohat;
    g.fillK = (uint16_t)(g.kick | geRandMask(geRand(3), 70));
    g.fillS = (uint16_t)(g.snare | geRandMask(1 + geRand(4), 80) | (geChance(40) ? 0xF000 : 0));
}
static void geRandBass(GeGene& g) {
    const int n = 3 + geMem->dens * 7 / 100;
    for (int s = 0; s < GE_STEPS; s++) g.bass[s] = GE_REST;
    for (int s = 0; s < GE_STEPS; s++) if ((g.kick >> s & 1) && geChance(80)) g.bass[s] = 0;   // (with the kicks, on the root)
    for (int k = 0, guard = 0; k < n && guard < 64; guard++) {
        const int s = geRand(16);
        if (g.bass[s] != GE_REST) continue;
        if ((s & 1) && !geChance(geMem->cplx)) continue;
        static const uint8_t kT[8] = {0, 0, 0, 2, 2, 3, 1, 0};
        g.bass[s] = (int8_t)kT[geRand(8)]; k++;
    }
}
static void geRandMotif(int8_t* m) {
    const int notes = 3 + geMem->dens * 7 / 100;
    int deg = geRand(8);
    for (int s = 0; s < GE_STEPS; s++) m[s] = GE_REST;
    int placed = 0;
    for (int s = 0; s < GE_STEPS; s++) {
        const bool on = geRand(16) < notes + ((s & 3) == 0 ? 3 : 0) - ((s & 1) && !geChance(geMem->cplx) ? 4 : 0);
        if (!on) { if (s > 0 && m[s - 1] != GE_REST && geChance(35)) m[s] = GE_HOLD; continue; }
        const int r = geRand(100);
        deg += r < 35 ? 1 : r < 70 ? -1 : r < 80 ? 0 : r < 90 ? 2 : -2 + (geChance(geMem->cplx / 3) ? geRand(9) - 4 : 0);
        deg = grvClamp(deg, 0, 13);
        m[s] = (int8_t)deg; placed++;
    }
    if (!placed) m[0] = (int8_t)deg;
}
static void geRandMelody(GeGene& g) {
    geRandMotif(g.mA); geRandMotif(g.mB);
    static const uint8_t kForms[6][4] = {{0, 1, 0, 1}, {0, 0, 1, 0}, {0, 2, 0, 1}, {0, 1, 2, 3}, {0, 0, 2, 1}, {0, 3, 0, 1}};
    memcpy(g.form, kForms[geRand(6)], GE_BARS);
}
static void geRandChords(GeGene& g) {
    static const uint8_t kProg[8][4] = {{0, 5, 3, 4}, {0, 3, 4, 0}, {0, 5, 2, 6}, {0, 4, 5, 3}, {0, 3, 0, 4}, {0, 6, 5, 4}, {0, 2, 3, 4}, {0, 5, 3, 6}};
    memcpy(g.prog, kProg[geRand(8)], GE_BARS);
    if (geChance(30)) g.prog[1 + geRand(3)] = (uint8_t)geRand(7);
    g.chRhy = geChance(40) ? (uint16_t)1u : geRandMask(1 + geRand(4), geMem->cplx);
    g.chRhy |= 1u;
    g.chLen = (uint8_t)(g.chRhy == 1 ? 16 : 2 + geRand(5));
    g.voicing = (uint8_t)geRand(4);
}
static void geRandLane(GeGene& g, int lane) {
    switch (lane) {
        case 0: geRandDrums(g); break;
        case 1: geRandBass(g); break;
        case 2: geRandMelody(g); break;
        default: geRandChords(g); break;
    }
}

// ==================== GENE: the fitness ====================
static int geClose(int v, int target, int span) { const int d = abs(v - target); return d >= span ? 0 : 100 * (span - d) / span; }   // 0..100
static uint8_t geEval(GeGene& g) {
    const int dens = geMem->dens, cplx = geMem->cplx, n = geSize();
    int f = 0;
    // drums (25)
    f += (g.kick & 1) ? 5 : 0;
    f += geClose(geBits(g.kick), 3, 4) * 4 / 100;
    f += ((g.snare >> 4 & 1) ? 3 : 0) + ((g.snare >> 12 & 1) ? 3 : 0) - ((g.snare & 1) ? 3 : 0);
    f += geClose(geBits(g.hat | g.ohat), 4 + dens * 12 / 100, 8) * 5 / 100;
    const int sync = geBits((uint16_t)((g.kick | g.snare) & 0xAAAA)) * 100 / max(1, geBits((uint16_t)(g.kick | g.snare)));
    f += geClose(sync, cplx * 6 / 10, 60) * 5 / 100;
    // bass (20)
    int bn = 0, bk = 0, br = 0;
    for (int s = 0; s < GE_STEPS; s++) if (g.bass[s] != GE_REST) { bn++; if (g.kick >> s & 1) bk++; if (g.bass[s] == 0 || g.bass[s] == 3) br++; }
    f += bn ? bk * 8 / bn : 0;
    f += bn ? (br * 100 / bn >= 40 ? 6 : 2) : 0;
    f += geClose(bn, 3 + dens * 7 / 100, 6) * 6 / 100;
    // melody (35)
    int steps = 0, leaps = 0, moves = 0, lo = 99, hi = -99, mn = 0, rests = 0, last = -1, prev = -100, same = 0;
    for (int b = 0; b < GE_BARS; b++) {
        if (g.form[b] == 3) { rests += 4; continue; }
        const int8_t* m = g.form[b] == 1 ? g.mB : g.mA;
        const int sh = g.form[b] == 2 ? (int)g.prog[b] - (int)g.prog[0] : 0;
        for (int s = 0; s < GE_STEPS; s++) {
            if (m[s] == GE_REST) { rests++; continue; }
            if (m[s] == GE_HOLD) continue;
            const int d = m[s] + sh;
            mn++; lo = min(lo, d); hi = max(hi, d); last = d;
            if (prev > -100) { const int iv = abs(d - prev); moves++; if (iv <= 2) steps++; if (iv > 4) leaps++; if (!iv) same++; }
            prev = d;
        }
    }
    f += moves ? steps * 12 / moves : 0;
    f -= moves ? min(6, leaps * 12 / moves) : 0;
    f -= moves && same * 100 / moves > 40 ? 3 : 0;
    f += mn && hi - lo <= 9 ? 5 : 1;
    if (last >= 0) { const int r = ((int)g.prog[3] % n + n) % n, t = ((last - r) % n + n) % n; f += t == 0 ? 6 : (t == 2 || t == 4) ? 4 : 0; }
    f += geClose(mn, (3 + dens * 7 / 100) * 3, 12) * 6 / 100;
    f += rests >= 8 ? 3 : 0;
    { int diff = 0; for (int s = 0; s < GE_STEPS; s++) diff += (g.mA[s] != g.mB[s]); f += diff >= 4 && diff <= 12 ? 3 : 0; }
    // chords (20)
    f += g.prog[0] == 0 ? 6 : 0;
    f += (g.prog[3] == 4 || g.prog[3] == 0 || g.prog[3] == 6) ? 6 : 0;
    { bool seen[7] = {}; int k = 0; for (int b = 0; b < GE_BARS; b++) { const int d = g.prog[b] % 7; if (!seen[d]) { seen[d] = true; k++; } } f += k >= 3 ? 4 : k * 1; }
    for (int b = 1; b < GE_BARS; b++) if (g.prog[b] == g.prog[b - 1]) f -= 2;
    f += geClose(geBits(g.chRhy), 1 + cplx * 4 / 100, 4) * 4 / 100;
    // the owner's votes
    f += g.votes * 15;
    g.fit = (uint8_t)grvClamp(f, 0, 100);
    return g.fit;
}

// ==================== GENE: the evolution ====================
static void geRandomGene(GeGene& g) {
    memset(&g, 0, sizeof g);
    for (int l = 0; l < GE_LANES; l++) geRandLane(g, l == 1 ? 0 : l);   // (the drums first: the bass follows the kicks)
    geRandBass(g);
    g.fmInst = (int16_t)geRandomFm(); g.dxInst = (int16_t)geRandomDx();
    g.born = geGen;
    geEval(g);
}
static void geMutate(GeGene& g, int rate) {   // rate 0..100
    auto flip = [&](uint16_t& m, int pct) { for (int s = 0; s < 16; s++) if (geChance(pct)) m ^= (uint16_t)(1u << s); };
    const int r = rate / 6;
    flip(g.kick, r / 2); g.kick |= 1u;
    flip(g.snare, r / 3); flip(g.hat, r); flip(g.ohat, r / 3); g.hat &= (uint16_t)~g.ohat;
    flip(g.fillK, r); flip(g.fillS, r);
    for (int s = 0; s < GE_STEPS; s++) if (geChance(r)) g.bass[s] = g.bass[s] == GE_REST ? (int8_t)geRand(4) : (geChance(50) ? GE_REST : (int8_t)geRand(4));
    auto mm = [&](int8_t* m) {
        for (int s = 0; s < GE_STEPS; s++) if (geChance(r)) {
            const int k = geRand(4);
            if (m[s] >= 0 && k < 3) m[s] = (int8_t)grvClamp(m[s] + (k == 0 ? 1 : k == 1 ? -1 : (geRand(5) - 2)), 0, 13);
            else m[s] = m[s] >= 0 ? (geChance(50) ? GE_REST : GE_HOLD) : (int8_t)geRand(14);
        }
        if (m[0] == GE_HOLD) m[0] = GE_REST;
    };
    mm(g.mA); mm(g.mB);
    if (geChance(rate / 4)) g.form[geRand(GE_BARS)] = (uint8_t)geRand(4);
    if (geChance(rate / 4)) g.prog[1 + geRand(3)] = (uint8_t)geRand(7);
    if (geChance(rate / 5)) flip(g.chRhy, 15), g.chRhy |= 1u;
    if (geChance(rate / 6)) g.voicing = (uint8_t)geRand(4);
    if (geChance(rate / 6)) g.chLen = (uint8_t)grvClamp((int)g.chLen + geRand(5) - 2, 1, 16);
    if (geChance(rate / 8)) g.fmInst = (int16_t)geRandomFm();
    if (geChance(rate / 8)) g.dxInst = (int16_t)geRandomDx();
}
static int geTournament(int k, int avoid) {
    int best = -1;
    for (int i = 0; i < k; i++) {
        int c = geRand(GE_POP);
        if (c == avoid) c = (c + 1) % GE_POP;
        if (best < 0 || geMem->pop[c].fit > geMem->pop[best].fit) best = c;
    }
    return best;
}
static int geBest() { int b = 0; for (int i = 1; i < GE_POP; i++) if (geMem->pop[i].fit > geMem->pop[b].fit) b = i; return b; }
static void geChild(GeGene& c, int rate) {   // c (a slot) = a child of the current or the fittest, and another
    const int a = geChance(60) ? geCur : geTournament(3, -1), b = geTournament(3, a);
    const GeGene& A = geMem->pop[a]; const GeGene& B = geMem->pop[b];
    GeGene k = A;
    if (geChance(50)) { k.kick = B.kick; k.snare = B.snare; k.hat = B.hat; k.ohat = B.ohat; k.fillK = B.fillK; k.fillS = B.fillS; }
    if (geChance(50)) memcpy(k.bass, B.bass, sizeof k.bass);
    if (geChance(50)) { memcpy(k.mA, B.mA, sizeof k.mA); }
    if (geChance(50)) { memcpy(k.mB, B.mB, sizeof k.mB); memcpy(k.form, B.form, sizeof k.form); }
    if (geChance(30)) memcpy(k.prog, B.prog, sizeof k.prog);
    if (geChance(50)) { k.chRhy = B.chRhy; k.chLen = B.chLen; k.voicing = B.voicing; }
    if (geChance(30)) k.fmInst = B.fmInst;
    if (geChance(30)) k.dxInst = B.dxInst;
    geMutate(k, rate);
    k.votes = 0; k.born = ++geGen;
    geEval(k);
    c = k;
    geChildren++;
}
static int geWorst() {   // the least fit, never the current nor the best
    const int best = geBest();
    int w = -1;
    for (int i = 0; i < GE_POP; i++) if (i != geCur && i != best && (w < 0 || geMem->pop[i].fit < geMem->pop[w].fit)) w = i;
    return w < 0 ? (geCur + 1) % GE_POP : w;
}
static void geAllOff() {}
// The CPU (board, 2026-12-18): the DX7's 6 voices held by overlapping chords and their tails took ~600 us of the 1451, the drums' open
// hats ~500: each lane is kept small: bass and melody monophonic, a chord of 3 cut by the next, the DX7's release shortened (REL %).
constexpr int kGeDxRel = 35;
static void geLoadSounds() {   // the current genome's instruments (or the SONS page's) on FM1's and DX7's tracks, when they change
    const GeGene& g = geMem->pop[geCur];
    const int fm = geMem->lockFm >= 0 ? geMem->lockFm : g.fmInst, dx = geMem->lockDx >= 0 ? geMem->lockDx : g.dxInst;
    if (fm < geFmCount() && (fm != fmT[0].inst || fm != geLoadedFm)) { fmT[0].inst = fm; audioFeAllOff(0); audioFeLoad(fm, false, 0); fmT[0].knobAcc[0] = -1.0f; }
    if (dx < audioDxCount() && (dx != fmT[1].inst || dx != geLoadedDx)) { fmT[1].inst = dx; audioFeAllOff(1); audioFeLoad(dx, false, 1); audioFeKnob(3, kGeDxRel, 1); fmT[1].knobAcc[0] = -1.0f; }
    geLoadedFm = (int16_t)fm; geLoadedDx = (int16_t)dx;
}
// ==================== GENE: the genome written into DRUMS / FM1 / DX7's patterns ====================
static uint8_t geFmStore(int midi, uint8_t t) {   // a synth's pattern notes are stored without the track's octave (fmStepPlay())
    int n = midi - 12 * fmT[t].oct;
    while (n < 1) n += 12;
    while (n > 127) n -= 12;
    return (uint8_t)n;
}
static void geFmPut(Fm1Step* P, int step, uint8_t note, int len, int vel) {
    Fm1Step& st = P[step];
    int k = 0;
    while (k < FM1_POLY && st.note[k] && st.note[k] != note) k++;
    if (k >= FM1_POLY) return;
    st.note[k] = note; st.len[k] = (uint8_t)grvClamp(len, 1, 64); st.vel[k] = (uint8_t)grvClamp(vel, 1, 127);
}
static void geWrite(int col) {   // column col's genome (colG) into its patterns, the muted lanes left out
    if (!geMem || !dxMem) return;
    col %= GE_COLS;
    const uint8_t p = (uint8_t)(GE_PAT0 + col);
    const GeGene& g = geMem->colG[col];
    const uint8_t mu = geMem->mute;
    // DRUMS: 4 bars of 16 on DRUMS's drums 1 / 3 / 7 (KICK SNARE CL.HH), a step's level its own; the open hat = the closed one x4 long, a
    // tone lower (the next hit on that drum takes its voice: the choke)
    dxGestClear(p);
    dxMem->len[p] = 64;
    const float L = geMem->drumLvl / 100.0f;
    auto hit = [&](uint8_t pad, int st, float lvl, int8_t semi, int8_t len) {
        dxMem->st[p][pad][st] = DX_ON;
        int8_t* l = dxMem->lk[p][pad][st];
        l[0] = semi; l[1] = len; l[2] = (int8_t)grvClamp((int)lroundf(lvl * 100.0f * L), 1, 100);
    };
    for (int b = 0; b < GE_BARS && !(mu & 1); b++) {
        const uint16_t k = b == 3 ? g.fillK : g.kick, sn = b == 3 ? g.fillS : g.snare;
        for (int s = 0; s < GE_STEPS; s++) {
            const int st = b * GE_STEPS + s;
            if (k >> s & 1) hit(GE_KICK, st, 0.9f, DX_NOLOCK, DX_NOLOCK);
            if (sn >> s & 1) hit(GE_SNARE, st, s == 4 || s == 12 ? 0.85f : 0.45f, DX_NOLOCK, DX_NOLOCK);
            if (g.ohat >> s & 1) hit(GE_CHH, st, 0.5f, -1, 16);
            else if (g.hat >> s & 1) hit(GE_CHH, st, (s & 3) == 0 ? 0.6f : 0.4f, DX_NOLOCK, DX_NOLOCK);
        }
    }
    // FM1: the bass, until the next one (4 steps at most)
    Fm1Step* B = fm1Pats[p];
    memset(B, 0, sizeof(Fm1Step) * FM1_STEPS);
    fmT[0].len[p] = 64;
    // DX7: the chords (3 notes, cut by the next stab) and the melody (one note, until the next)
    Fm1Step* D = fm2Pats[p];
    memset(D, 0, sizeof(Fm1Step) * FM1_STEPS);
    fmT[1].len[p] = 64;
    for (int b = 0; b < GE_BARS; b++) {
        const int root = g.prog[b];
        for (int s = 0; s < GE_STEPS; s++) {
            const int st = b * GE_STEPS + s;
            if (!(mu & 2) && g.bass[s] != GE_REST) {
                int len = 1; while (len < 4 && s + len < GE_STEPS && g.bass[s + len] == GE_REST) len++;
                geFmPut(B, st, geFmStore(geNote(geChordTone(root, g.bass[s], 0), 2), 0), len, 102);
            }
            if (!(mu & 8) && (g.chRhy >> s & 1)) {
                int gap = 1; while (gap < 16 && !(g.chRhy >> ((s + gap) & 15) & 1)) gap++;
                const int len = min(min((int)g.chLen, gap), 4);
                // a shell voicing, the bass has the root: the third and the fifth (a seventh: the third and the seventh). Two DX7 voices,
                // not three: with the melody, 3 at most (the board, 2026-12-18: a DX7 voice ~90 us of the 1451; 4 + FM1's bass crackled)
                const int t2 = g.voicing == 1 ? 3 : 2;
                geFmPut(D, st, geFmStore(geNote(geChordTone(root, 1, g.voicing), 4), 1), len, 52);
                geFmPut(D, st, geFmStore(geNote(geChordTone(root, t2, g.voicing), 4), 1), len, 52);
            }
            if (!(mu & 4) && g.form[b] != 3) {
                const int8_t* m = g.form[b] == 1 ? g.mB : g.mA;
                if (m[s] >= 0) {
                    const int sh = g.form[b] == 2 ? root - (int)g.prog[0] : 0;
                    int len = 1; while (s + len < GE_STEPS && m[s + len] == GE_HOLD) len++;
                    geFmPut(D, st, geFmStore(geNote(m[s] + sh, 5 + geMem->oct), 1), len, 89);
                }
            }
        }
    }
    g_patFilled[2][p] = true;
    g_patFilled[SEQ_FM2][p] = true;
}
static void geUndoDrop(int col) {   // the mutations kept for column col forgotten (another genome written there)
    for (int l = 0; l < GE_LANES; l++) {
        int n = 0;
        for (int i = 0; i < geMem->undoN[l]; i++) if (geMem->undo[l][i].col != col) geMem->undo[l][n++] = geMem->undo[l][i];
        geMem->undoN[l] = (uint8_t)n;
    }
}
static void geAssign(int col) {   // the current genome into column col (written)
    col %= GE_COLS;
    geMem->colG[col] = geMem->pop[geCur];
    geMem->colOk |= (uint8_t)(1 << col);
    geUndoDrop(col);
    geWrite(col);
}
static void geWriteAll() { for (int c = 0; c < GE_COLS; c++) if (geMem->colOk >> c & 1) geWrite(c); }
static uint8_t geRowPat(int r) {   // the pattern a row plays (or will, queued)
    if (r == GE_R_DRUMS) return dxMem ? dxShownPat() : 0;
    const uint8_t t = (uint8_t)(r - 1);
    return fmT[t].queued >= 0 ? (uint8_t)fmT[t].queued : gestActPat[fmSi(t)];
}
static int geRowCol(int r) { const int p = geRowPat(r) - GE_PAT0; return p >= 0 && p < GE_COLS ? p : -1; }
static void geRowSet(int r, int col, bool realign = false) {   // the row plays column col (queued at the bar while playing)
    const uint8_t pat = (uint8_t)(GE_PAT0 + col % GE_COLS);
    if (r == GE_R_DRUMS) { if (realign && drum2Playing) dxGestQueueNow(pat); else dxGestPick(pat); return; }
    const uint8_t t = (uint8_t)(r - 1);
    if (realign && drum2Playing) fmT[t].queued = (int8_t)pat;   // (the same pattern too: it starts again from its step 1, fmQueueApply())
    else fmQueueAny(t, pat);
}
static void geFollowAll() { for (int r = 0; r < GE_ROWS; r++) if (geFollow >> r & 1) geRowSet(r, geMem->col, true); }
static void geSetCur(int i) {
    geCur = (uint8_t)(i % GE_POP);
    geBarsIn = 0;
    geAssign(geMem->col);
    geLoadSounds();
}
static void geEvolve(int rate) {   // a child born, written into the write column, played next
    const int w = geWorst();
    geChild(geMem->pop[w], rate);
    geSetCur(w);
}
static void geNewPop() {
    if (!geMem) return;
    for (int i = 0; i < GE_POP; i++) geRandomGene(geMem->pop[i]);
    geGen = 0; geChildren = 0; geWant = -1;
    geSetCur(geBest());
    bigPopupShow("GENE", "NOUVELLE", "POPULATION");
}
static void geEnsure() {
    if (geMem) return;
    dxEnsure();
    geMem = (GeMem*)audioModeMem(sizeof(GeMem));
    if (!geMem) return;
    memset(geMem, 0, sizeof(GeMem));
    geMem->mut = 30; geMem->dens = 50; geMem->cplx = 40; geMem->dur = 1;
    geMem->lockFm = geMem->lockDx = -1; geMem->drumLvl = 90;
    geRngS ^= millis() * 2654435761u;
    for (int i = 0; i < GE_POP; i++) geRandomGene(geMem->pop[i]);
    geCur = (uint8_t)geBest();
}

// ==================== GENE: the phrase (the shared clock) ====================
static void geBarStart() {
    if (!geStarted) { geStarted = true; geBar = 0; geBarsIn = 0; }
    else { geBar = (uint8_t)((geBar + 1) % GE_BARS); geBarsIn++; }
    if (geBar != 0 && !geJumpNow) return;
    if (geJumpNow) { geJumpNow = false; geBar = 0; }
    if (geWant >= 0) { const int w = geWant; geWant = -1; geSetCur(w); }   // (a genome asked)
    else if (!geFrozen && geBarsIn >= kGeDur[geMem->dur % 3]) geEvolve(geMem->mut);
    geFollowAll();   // the rows following GENE: its column, from its step 1 (the phrase and the patterns stay aligned)
}
static void geStepPlay() {   // the shared clock's step block (main.cpp, before the tracks play), every mode: it evolves only in GENE
    if (!geMem || currentMode != MODE_GENE) return;
    if ((drum2Step & 15) == 0) geBarStart();
}
static void geLoopTick() {   // loop(), every mode
    if (!geMem) return;
    if (!drum2Playing && geStarted) geStarted = false;
}

// ==================== GENE: the hooks ====================
static void geEnter(uint8_t prev) {
    (void)prev;
    geEnsure();
    audioFeVoiceMax(0, 1);   // (FM1's bass mono while GENE is shown: its tail no longer a 2nd voice; FM1's own entry gives them back)
    audioDxVoiceMax(GE_DX_VOICES);   // (the DX7: the chord's 2 notes + the melody + one release; past it the oldest is stolen)
    geStarted = false; geWant = -1; geJumpNow = false;
    if (!geMem) return;
    if (!geInit) {   // the first time: the tracks to GENE's column, its genome written, its instruments
        geInit = true;
        geMem->col = 0; geSel = 0;
        geAssign(geMem->col);
        geLoadSounds();
        geFollow = (1 << GE_ROWS) - 1;
        for (int r = 0; r < GE_ROWS; r++) geRowSet(r, geMem->col);
        return;
    }
    // back from FM1 / DX7: an instrument changed there is kept (locked on the SONS page)
    if (geLoadedFm >= 0 && fmT[0].inst != geLoadedFm && !fm1IsKit(fmT[0].inst) && fmT[0].inst < geFmCount()) geMem->lockFm = (int16_t)fmT[0].inst;
    if (geLoadedDx >= 0 && fmT[1].inst != geLoadedDx && fmT[1].inst < audioDxCount()) geMem->lockDx = (int16_t)fmT[1].inst;
    geLoadedFm = (int16_t)fmT[0].inst; geLoadedDx = (int16_t)fmT[1].inst;
    geFollow = 0;   // a row moved elsewhere (in DRUMS / FM1 / DX7) no longer follows GENE
    for (int r = 0; r < GE_ROWS; r++) if (geRowCol(r) == geMem->col) geFollow |= (uint8_t)(1 << r);
}
static void geExit(uint8_t next) {
    (void)next;
    audioFeVoiceMax(0, 0);
    audioDxVoiceMax(0);
    if (geJoyX != 0.0f) { audioFeJoy(0.0f, 0.0f, 0); audioFeJoy(0.0f, 0.0f, 1); }
    geStarted = false; geJoyX = 0.0f;
}
static CtrlLabels geLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "GEL", "FX", "PAGE"};
    if (gePage == 0) return {"-", "MUTATION", "DENSITE", "COMPLEXITE", "DUREE", "PLAY", "GEL", "FX", "SONS"};
    return {"-", "BASSE FM1", "LEAD DX7", "OCTAVE", "DRUMS", "PLAY", "GEL", "FX", "EVOL"};
}
static void geButton(uint8_t btn, bool pressed) {   // the logical buttons (kId): 1 GEL (F2), 2 FX (F3), 3 the page (F4)
    if (!pressed || !geMem) return;
    if (btn == 1) { geFrozen = !geFrozen; msgShow("EVOLUTION", geFrozen ? "GELEE" : "EN MARCHE"); }
    if (btn == 2) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 3) { gePage ^= 1; potPopupShow("PAGE", gePage ? "SONS" : "EVOLUTION"); }
}
static bool geSelKept() { return geMem && geSel != geMem->col && (geMem->kept >> geSel & 1); }
static void geKeep() {   // B1 GARDER: the write column kept, GENE on the next free one (the rows following it: there at the phrase)
    const int c = geMem->col;
    int n = -1;
    for (int i = 1; i < GE_COLS && n < 0; i++) { const int k = (c + i) % GE_COLS; if (!(geMem->kept >> k & 1)) n = k; }
    if (n < 0) { bigPopupShow("GRILLE PLEINE", "B1 SUR UNE COLONNE", "GARDEE: LIBERER"); return; }
    GeGene& g = geMem->pop[geCur];
    g.votes = (int8_t)min(3, g.votes + 1); geEval(g);
    geMem->kept |= (uint8_t)(1 << c);
    geMem->col = (uint8_t)n; geSel = (uint8_t)n;
    geAssign(n);   // (the current genome goes on there: nothing changes until the next child)
    if (!drum2Playing || !geStarted) for (int r = 0; r < GE_ROWS; r++) if (geFollow >> r & 1) geRowSet(r, n);
    char b[16]; snprintf(b, sizeof b, "PATTERN %d GARDE", GE_PAT0 + c + 1);
    char b2[20]; snprintf(b2, sizeof b2, "GENE SUR LE %d", GE_PAT0 + n + 1);
    bigPopupShow("GARDER", b, b2);
}
// HWV2's B1..B3: GARDER / LIBERER, SUIVANT (a vote down, the next child at the bar), BOND (a child mutated hard, at the bar)
static bool geModeBtn(int i, char* lbl, size_t n, bool act) {
    if (!geMem) return false;
    GeGene& g = geMem->pop[geCur];
    if (i == 0) {
        const bool fr = geSelKept();
        if (act) {
            if (fr) { geMem->kept &= (uint8_t)~(1 << geSel); char b[16]; snprintf(b, sizeof b, "PATTERN %d", GE_PAT0 + geSel + 1); bigPopupShow("LIBERER", b, "GENE PEUT L'ECRIRE"); }
            else geKeep();
        }
        snprintf(lbl, n, "%s", fr ? "LIBERER" : "GARDER"); return true;
    }
    if (i == 1) {
        if (act) {
            g.votes = (int8_t)max(-3, g.votes - 1); geEval(g);
            if (drum2Playing && geStarted) geJumpNow = true; else geEvolve(geMem->mut);
            msgShow("SUIVANT", drum2Playing ? "A LA MESURE" : "");
        }
        snprintf(lbl, n, "SUIVANT"); return true;
    }
    if (i == 2) {
        if (act) {
            const int w = geWorst();
            geChild(geMem->pop[w], 90);
            if (drum2Playing && geStarted) { geWant = (int8_t)w; geJumpNow = true; } else geSetCur(w);
            msgShow("BOND", "MUTATION FORTE");
        }
        snprintf(lbl, n, "BOND"); return true;
    }
    return false;
}
static int geSlotOf(uint8_t row, uint8_t col) {   // the 4 x 4 from its top-left key; -1 = none
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return -1;
    return (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);
}
static void gePickCol(int r, int c) {   // a grid cell: row r plays column c (the write column: it follows GENE again)
    geRowSet(r, c);
    if (c == geMem->col) geFollow |= (uint8_t)(1 << r); else geFollow &= (uint8_t)~(1 << r);
    geSel = (uint8_t)c;
}
// The 16 keys: a column a lane (DRM BAS MEL ACC), from the top MUTE / MUTATION / ANNULER / SUIVANT. The first three are asked here and done
// by geTick() (loop(): the patterns and the undo kept by one task); SUIVANT at once (as GEST's grid), a double tap opens its track's mode.
static const uint8_t kGeLaneRow[GE_LANES] = {GE_R_DRUMS, GE_R_FM1, GE_R_DX7, GE_R_DX7};
static int geLaneCol(int l) { const int c = geRowCol(kGeLaneRow[l]); return c >= 0 ? c : geMem->col; }   // the column the lane plays
static void geCopyLane(GeGene& d, const GeGene& s, int l) {
    switch (l) {
        case 0: d.kick = s.kick; d.snare = s.snare; d.hat = s.hat; d.ohat = s.ohat; d.fillK = s.fillK; d.fillS = s.fillS; break;
        case 1: memcpy(d.bass, s.bass, sizeof d.bass); break;
        case 2: memcpy(d.mA, s.mA, sizeof d.mA); memcpy(d.mB, s.mB, sizeof d.mB); memcpy(d.form, s.form, sizeof d.form); break;
        default: memcpy(d.prog, s.prog, sizeof d.prog); d.chRhy = s.chRhy; d.chLen = s.chLen; d.voicing = s.voicing; break;
    }
}
static void geLaneSet(int col, int l, const GeGene& src) {   // lane l of column col from src, written (the current genome too there)
    geCopyLane(geMem->colG[col], src, l);
    if (col == geMem->col) { geCopyLane(geMem->pop[geCur], src, l); geEval(geMem->pop[geCur]); }
    geWrite(col);
}
static uint32_t geMutations = 0;
static void geLaneAct(int a, int l) {   // a: 0 MUTE, 1 MUTATION, 2 ANNULER
    if (a == 0) {
        geMem->mute ^= (uint8_t)(1 << l);
        geWriteAll();
        potPopupShow(kGeLane[l], (geMem->mute >> l & 1) ? "MUET" : "ACTIF");
        return;
    }
    const int col = geLaneCol(l);
    if (a == 1) {
        if (!(geMem->colOk >> col & 1)) { geMem->colG[col] = geMem->pop[geCur]; geMem->colOk |= (uint8_t)(1 << col); }
        const GeGene& was = geMem->colG[col];
        GeGene t = was, n = was;
        for (int k = 0; k < 8; k++) {   // (a mutation that changes something in that lane)
            t = was; geMutate(t, max(60, (int)geMem->mut));
            n = was; geCopyLane(n, t, l);
            if (memcmp(&n, &was, sizeof n)) break;
        }
        uint8_t& u = geMem->undoN[l];
        if (u == GE_UNDO) { memmove(&geMem->undo[l][0], &geMem->undo[l][1], sizeof geMem->undo[l][0] * (GE_UNDO - 1)); u--; }
        geMem->undo[l][u].g = was; geMem->undo[l][u].col = (int8_t)col; u++;
        geLaneSet(col, l, n);
        geMutations++;
        char v[16]; snprintf(v, sizeof v, "MUTATION P%d", GE_PAT0 + col + 1);
        potPopupShow(kGeLane[l], v);
        return;
    }
    uint8_t& u = geMem->undoN[l];
    if (!u) { potPopupShow(kGeLane[l], "RIEN A ANNULER"); return; }
    u--;
    const int uc = geMem->undo[l][u].col;
    geLaneSet(uc, l, geMem->undo[l][u].g);
    char v[16]; snprintf(v, sizeof v, "ANNULE P%d", GE_PAT0 + uc + 1);
    potPopupShow(kGeLane[l], v);
}
static void geKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task: no card work)
    if (!geMem || !pressed) return;
    const int s = geSlotOf(row, col);
    if (s < 0) return;
    const int a = s / 4, l = s % 4;
    if (a < 3) { __atomic_fetch_or(&geReq, (uint16_t)(1u << (a * 4 + l)), __ATOMIC_ACQ_REL); return; }
    // SUIVANT: the lane's track on its next column (MELODIE and ACCORDS: DX7's, together); a double tap: that track's mode on the column
    // the first tap picked (main.cpp's loop() switches; back with B1 held / encoder B's push, as from GEST)
    const int r = kGeLaneRow[l];
    static uint32_t lastMs = 0; static int lastS = -1;
    const uint32_t now = millis();
    if (s == lastS && now - lastMs < 350) {
        gestDrillDown = true; gestDrillBack = MODE_GENE;
        gestDrillFm = r == GE_R_DX7 ? 1 : 0;
        gestDrillTarget = r == GE_R_DRUMS ? MODE_DRUMS2 : MODE_FELUCA;
        lastMs = 0; lastS = -1;
        return;
    }
    lastMs = now; lastS = s;
    const int c = (geLaneCol(l) + 1) % GE_COLS;
    gePickCol(r, c);
    char v[16]; snprintf(v, sizeof v, "P%d%s", GE_PAT0 + c + 1, c == geMem->col ? " GENE" : (geMem->kept >> c & 1) ? " GARDE" : "");
    potPopupShow(kGeRow[r], v);
}
static void geFmt(int k, char* o, size_t n, float* norm) {
    if (gePage == 0) {
        switch (k) {
            case 0: snprintf(o, n, "%d%%", geMem->mut); *norm = geMem->mut / 100.0f; break;
            case 1: snprintf(o, n, "%d%%", geMem->dens); *norm = geMem->dens / 100.0f; break;
            case 2: snprintf(o, n, "%d%%", geMem->cplx); *norm = geMem->cplx / 100.0f; break;
            default: snprintf(o, n, "%d MES", kGeDur[geMem->dur % 3]); *norm = (geMem->dur % 3) / 2.0f; potEnum(3); break;
        }
        return;
    }
    switch (k) {
        case 0: {
            const int f = geMem->lockFm;
            if (f < 0) snprintf(o, n, "AUTO %.9s", fe_inst_name(geMem->pop[geCur].fmInst)); else snprintf(o, n, "%.12s", fe_inst_name(f));
            *norm = (f + 1) / (float)max(1, geFmCount()); break;
        }
        case 1: {
            const int d = geMem->lockDx;
            if (d < 0) snprintf(o, n, "AUTO %.9s", audioDxName(geMem->pop[geCur].dxInst)); else snprintf(o, n, "%.12s", audioDxName(d));
            *norm = (d + 1) / (float)max(1, audioDxCount()); break;
        }
        case 2: snprintf(o, n, "%+d", geMem->oct); *norm = (geMem->oct + 2) / 4.0f; break;
        default: snprintf(o, n, "%d%%", geMem->drumLvl); *norm = geMem->drumLvl / 100.0f; break;
    }
}
static bool gePotLive(int i, char* out, size_t n, float* norm) {
    if (!geMem || i < 0 || i > 3) return false;
    geFmt(i, out, n, norm);
    return true;
}
static void gePots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    geEnsure();
    if (!geMem) return;
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_GENE * 4096 + gePage * 64);
        static const float kPer[2][4] = {{100, 100, 100, 3}, {60, 60, 4, 100}};
        acc += d * kPer[gePage][k];
        const int m = (int)acc; acc -= (float)m;
        if (!m) continue;
        if (gePage == 0) {
            switch (k) {
                case 0: geMem->mut = (uint8_t)grvClamp(geMem->mut + m, 0, 100); break;
                case 1: geMem->dens = (uint8_t)grvClamp(geMem->dens + m, 0, 100); for (GeGene& g : geMem->pop) geEval(g); break;
                case 2: geMem->cplx = (uint8_t)grvClamp(geMem->cplx + m, 0, 100); for (GeGene& g : geMem->pop) geEval(g); break;
                default: geMem->dur = (uint8_t)grvClamp(geMem->dur + m, 0, 2); break;
            }
        } else {
            switch (k) {
                case 0: geMem->lockFm = (int16_t)grvClamp(geMem->lockFm + m, -1, geFmCount() - 1); geLoadSounds(); break;
                case 1: geMem->lockDx = (int16_t)grvClamp(geMem->lockDx + m, -1, audioDxCount() - 1); geLoadSounds(); break;
                case 2: geMem->oct = (int8_t)grvClamp(geMem->oct + m, -2, 2); geDirty = millis(); break;
                default: geMem->drumLvl = (uint8_t)grvClamp(geMem->drumLvl + m, 0, 100); geDirty = millis(); break;
            }
        }
        char vb[20]; float nm; geFmt(k, vb, sizeof vb, &nm);
        static const char* const kN[2][4] = {{"MUTATION", "DENSITE", "COMPLEXITE", "DUREE"}, {"BASSE FM1", "LEAD DX7", "OCTAVE", "DRUMS"}};
        potPopupShow(kN[gePage][k], vb);
    }
}
static void geTick() {
    if (geDirty && millis() - geDirty > 250) { geDirty = 0; if (geMem) geWriteAll(); }   // (K3 / K4 of SONS: the columns written again)
    if (geMem) { const uint16_t q = __atomic_exchange_n(&geReq, (uint16_t)0, __ATOMIC_ACQ_REL); if (q) { for (int i = 0; i < 12; i++) if (q >> i & 1) geLaneAct(i / 4, i % 4); } }
    if (fm1ClearAsk) return;
    const float jx = constrain(cachedJoyX / 64.0f, -1.0f, 1.0f);
    const float b = fabsf(jx) < 0.08f ? 0.0f : jx;
    if (fabsf(b - geJoyX) > 0.01f) { geJoyX = b; audioFeJoy(b, 0.0f, 0); audioFeJoy(b, 0.0f, 1); }
}
// encoder B (main.cpp's hwv2PatStep / the clear popup, fm1ClearSi 14): every row to the next column
static void gePatStep(int d) {
    if (!geMem) return;
    const int c = ((geSel + d) % GE_COLS + GE_COLS) % GE_COLS;
    for (int r = 0; r < GE_ROWS; r++) gePickCol(r, c);
    char v[8]; snprintf(v, sizeof v, "P%d", GE_PAT0 + c + 1);
    bigPopupShow("GENE", v, c == geMem->col ? "GENE ECRIT ICI" : (geMem->kept >> c & 1) ? "GARDE" : "");
}
static uint8_t geCurPat() { return geSel; }

static void geDraw(char* buf, size_t bufN) {
    geEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    if (!geMem) { oled.drawStr(0, 7, "GENE"); oled.drawStr(22, 60, "MEMOIRE PLEINE"); return; }
    const GeGene& g = geMem->pop[geCur];
    snprintf(buf, bufN, "GENE %s %d  G%d #%d", drum2Playing ? "[>]" : "[ ]", bpm, geGen, geCur + 1);
    oled.drawStr(0, 7, buf);
    if (geFrozen) { oled.drawRBox(106, 0, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(108, 7, "GEL"); oled.setDrawColor(1); }
    else { snprintf(buf, bufN, "%d", g.fit); oled.drawStr(127 - oled.getStrWidth(buf), 7, buf); }
    oled.drawHLine(0, 9, 128);
    // the grid: rows DRUMS / FM1 / DX7, columns = patterns 5..8; a row's pattern playing inverted, the write column "G", a kept one a lock
    const int gTop = 11, cH = 9, gx = 18, cW = 27;
    oled.setFont(u8g2_font_4x6_tf);
    for (int r = 0; r < GE_ROWS; r++) {
        const int y = gTop + r * cH, pc = geRowCol(r);
        oled.drawStr(0, y + 6, kGeRow[r]);
        for (int c = 0; c < GE_COLS; c++) {
            const int x = gx + c * cW;
            const bool on = c == pc;
            if (on) { oled.drawBox(x, y, cW - 2, cH - 1); oled.setDrawColor(0); }
            else oled.drawFrame(x, y, cW - 2, cH - 1);
            snprintf(buf, bufN, "P%d%s", GE_PAT0 + c + 1, c == geMem->col ? " G" : (geMem->kept >> c & 1) ? " *" : "");
            oled.drawStr(x + 3, y + 6, buf);
            oled.setDrawColor(1);
        }
    }
    oled.drawFrame(gx + geSel * cW - 1, gTop - 1, cW, GE_ROWS * cH + 1);
    const int lTop = gTop + GE_ROWS * cH + 2;
    oled.drawHLine(0, lTop - 1, 128);
    // the 4 lanes of the current, this bar
    const int bar = geStarted ? geBar : 0, x0 = 18, sw = 6, lh = 6;
    for (int l = 0; l < GE_LANES; l++) {
        const int y = lTop + l * lh, lc = geLaneCol(l);
        const GeGene& g = (geMem->colOk >> lc & 1) ? geMem->colG[lc] : geMem->pop[geCur];   // (the genome the lane plays)
        oled.drawStr(0, y + 6, kGeLaneS[l]);
        if (geMem->mute >> l & 1) { oled.drawHLine(0, y + 3, 13); oled.drawStr(x0 + 30, y + 6, "- MUET -"); continue; }
        for (int s = 0; s < GE_STEPS; s++) {
            const int x = x0 + s * sw;
            switch (l) {
                case 0: {
                    const uint16_t k = bar == 3 ? g.fillK : g.kick, sn = bar == 3 ? g.fillS : g.snare;
                    if (k >> s & 1) oled.drawBox(x, y + 4, 5, 2);
                    if (sn >> s & 1) oled.drawBox(x, y + 1, 5, 2);
                    else if ((g.hat | g.ohat) >> s & 1) oled.drawPixel(x + 2, y + ((g.ohat >> s & 1) ? 0 : 1));
                    break;
                }
                case 1: if (g.bass[s] != GE_REST) oled.drawBox(x, y + 4 - g.bass[s] * 4 / 3, 5, 2); break;
                case 2: {
                    if (g.form[bar] == 3) break;
                    const int8_t* m = g.form[bar] == 1 ? g.mB : g.mA;
                    if (m[s] >= 0) oled.drawBox(x, y + 4 - m[s] * 4 / 13, 5, 2);
                    else if (m[s] == GE_HOLD) oled.drawHLine(x - 1, y + 3, 6);
                    break;
                }
                default: if (g.chRhy >> s & 1) oled.drawBox(x, y + 1, min(g.chLen, (uint8_t)(GE_STEPS - s)) * sw - 1, 4); break;
            }
        }
    }
    if (drum2Playing && geStarted) {
        const int x = x0 + (drum2Step & 15) * sw;
        oled.setDrawColor(2); oled.drawBox(x - 1, lTop, sw, GE_LANES * lh); oled.setDrawColor(1);
    }
    const int pr = lTop + GE_LANES * lh + 1;
    oled.drawHLine(0, pr, 128);
    // the progression, this bar framed
    for (int b = 0; b < GE_BARS; b++) {
        const int x = b * 32;
        snprintf(buf, bufN, "%s%s", kGeRoman[g.prog[b] % 7], g.form[b] == 3 ? "" : g.form[b] == 1 ? " B" : g.form[b] == 2 ? " A'" : " A");
        if (b == bar && geStarted) { oled.drawBox(x, pr + 2, 31, 8); oled.setDrawColor(0); }
        oled.drawStr(x + 2, pr + 8, buf);
        oled.setDrawColor(1);
    }
    oled.setFont(u8g2_font_5x7_tf);
    const int iy = pr + 17;
    snprintf(buf, bufN, "FM1 %.20s", fe_inst_name(fmT[0].inst)); oled.drawStr(0, iy, buf);
    snprintf(buf, bufN, "DX7 %.20s", audioDxName(fmT[1].inst)); oled.drawStr(0, iy + 8, buf);
    static const char* const kN[2][4] = {{"MUTATION", "DENSITE", "COMPLEXITE", "DUREE"}, {"BASSE", "LEAD", "OCTAVE", "DRUMS"}};
    const int kY = iy + 16;
    for (int k = 0; k < 4; k++) {
        char v[20]; float nm;
        geFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %-10s %s", GRV_POT_NUM(k), kN[gePage][k], v);
        oled.drawStr(0, kY + k * 8, buf);
    }
    s_potEnumN = 0;
    for (int r = 0; r < GE_ROWS; r++) colRect(0, gTop + r * cH, 128, cH, kGeRowCol[r]);
    for (int l = 0; l < GE_LANES; l++) colRect(0, lTop + l * lh, 128, lh, kGeLaneCol[l]);
    colRect(0, pr + 1, 128, 10, GC_TEAL);
    colRect(0, iy - 7, 128, 8, GC_GREEN);
    colRect(0, iy + 1, 128, 8, GC_CYAN);
    for (int k = 0; k < 4; k++) colRect(0, kY - 7 + k * 8, 128, 8, GC_POT(k));
    if (geFrozen) colRect(104, 0, 24, 8, GC_BLUE);
}
static void geLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= KBD_GRID_IDX) continue;
        const int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        const int s = geSlotOf((uint8_t)r, (uint8_t)c);
        if (!geMem || s < 0) { leds[li] = CHSV(0, 0, 0); continue; }
        const int a = s / 4, l = s % 4, h = kGeLaneHue[l];
        if (keyState[r][c]) { leds[li] = CHSV(h, 120, 255); continue; }
        switch (a) {
            case 0: leds[li] = (geMem->mute >> l & 1) ? CHSV(0, 255, 50) : CHSV(h, 255, 200); break;   // MUTE: the lane's colour, red muted
            case 1: leds[li] = CHSV(h, 255, 90); break;                                               // MUTATION
            case 2: leds[li] = geMem->undoN[l] ? CHSV(0, 0, 80) : CHSV(0, 0, 0); break;               // ANNULER: white while it can
            default: leds[li] = geLaneCol(l) == geMem->col ? CHSV(h, 200, 160) : CHSV(0, 0, 70); break;   // SUIVANT: white off GENE's column
        }
    }
}
// The runner's metrics: 0 the generation, 1 the current (1-based), 2 its fitness, 3 the DX7 notes of the write column's pattern, 4 its
// DRUMS hits, 5 GEL, 6 the page, 7 its votes, 8 FM1's instrument, 9 DX7's patch, 10 bars into the current, 11 the rows following GENE,
// 12 the best fitness, 13 the mean fitness, 14 children born, 15 the genome asked (1-based, 0 none), 16 the write column (1-based),
// 17 the kept columns (bits), 18 the column picked (1-based), 19-21 DRUMS / FM1 / DX7's pattern (1-based), 22 FM1 notes of the write column,
// 23 the lanes muted (bits), 24 the keys' mutations, 25 the mutations ANNULER can undo
int simtGene(int k) {
    geEnsure();
    if (!geMem) return -1;
    const uint8_t p = (uint8_t)(GE_PAT0 + geMem->col);
    switch (k) {
        case 0: return geGen;
        case 1: return geCur + 1;
        case 2: return geMem->pop[geCur].fit;
        case 3: case 22: {
            const Fm1Step* P = k == 3 ? fm2Pats[p] : fm1Pats[p]; int n = 0;
            for (int st = 0; st < FM1_STEPS; st++) for (int j = 0; j < FM1_POLY; j++) n += P[st].note[j] != 0;
            return n;
        }
        case 4: { if (!dxMem) return 0; int n = 0; for (int d = 0; d < DX_PADS; d++) for (int st = 0; st < DX_STEPS; st++) n += dxMem->st[p][d][st] & DX_ON; return n; }
        case 5: return geFrozen;
        case 6: return gePage;
        case 7: return geMem->pop[geCur].votes;
        case 8: return fmT[0].inst;
        case 9: return fmT[1].inst;
        case 10: return geBarsIn;
        case 11: return geFollow;
        case 12: return geMem->pop[geBest()].fit;
        case 13: { int t = 0; for (const GeGene& g : geMem->pop) t += g.fit; return t / GE_POP; }
        case 14: return (int)geChildren;
        case 15: return geWant + 1;
        case 16: return geMem->col + 1;
        case 17: return geMem->kept;
        case 18: return geSel + 1;
        case 19: return dxMem ? dxCur + 1 : 0;
        case 20: return gestActPat[2] + 1;
        case 21: return gestActPat[SEQ_FM2] + 1;
        case 23: return geMem->mute;
        case 24: return (int)geMutations;
        case 25: { int n = 0; for (int l = 0; l < GE_LANES; l++) n += geMem->undoN[l]; return n; }
    }
    return 0;
}

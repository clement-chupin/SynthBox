// ==================== MODE_JAM ("JAM") — a drummer on two axes, after GarageBand's (2026-12-31) ====================
// The owner: "j'ai testé GarageBand [...] Loud / Soft and Simple / Complex are the two axes of the XY pad [...] J'aimerais que tu me fasses ce
// mode en utilisant les touches du clavier avec par conséquent 16 patterns différents que je peux sélectionner". The 4 x 4: left to right =
// SIMPLE .. COMPLEXE, bottom to top = DOUX .. FORT. A key = a groove of 4 bars in the style picked, heard from the next step: complexity
// lets more hits in (each step of a style's lines has the column it comes in at), loudness is the drummer's touch: softer hits, a rim
// for the snare, the hats closed; louder: open hats, the ride, a crash on the 1.
// GrvEP's own grooves. They are written into a pattern of DRUMS2 (the realistic kit) or DRUMS (encoder B pushed: the other kit): its sequencer
// plays them, here and in every mode, and the tracks' cache takes them.
// The buttons (2026-12-31, the owner: "B1, B2, B3 qui serviront à manipuler, sauvegarder et supprimer les patterns. Et les fonctions F1, F2,
// F3, F4 pour play, variation, fx, et drums modification"): B1 the next pattern of the 8 (at the bar's end), B2 SAUVER (a picker: B1 / B / the
// joystick / the two top rows of keys the destination, B2 or B pushed OK, B3 cancels), B3 SUPPR (B3 again), F2 another variation, F4 opens
// DRUMS2 / DRUMS on the pattern (B1 held / encoder B pushed there: back here).
// **JAM only rewrites an empty pattern or its own draft** (jmWritable(): JmRec's checksum of what it wrote, not saved yet): a pattern saved,
// made by hand or edited in DRUMS stays as it is, the next groove goes to a draft in another pattern. A pattern JAM wrote remembers its
// point, style and knobs (JmRec): they come back with it.
// K1 BREAKS (how much of the 4th bar), K2 CHARLEY (fewer / more), K3 SWING, K4 VARIATION (chance hits, per bar). Encoder B / the joystick's
// X, Y: the style / the point. LEDs: green simple .. red complex, brighter louder, the point white.
#define JM_STYLES 8
struct JmStyle { const char* name; const char *kick, *kickB, *snare, *hat, *perc; uint8_t percRole; bool ride; };
// a step: '.' none, '0'..'3' from that column on, 'a'..'d' the same as a ghost, 'A'..'D' accented. kickB: the 2nd and 4th bars
enum { JR_KICK, JR_SNARE, JR_RIM, JR_CLAP, JR_CH, JR_OH, JR_RIDE, JR_CRASH, JR_TOM1, JR_TOM2, JR_TOM3, JR_PERC, JR_N };
static const JmStyle kJmStyle[JM_STYLES] = {
    {"ROCK",    "A......1A.2...3.", "A..3..1.A.2...1.", "....A..c....A.dc", "0.0.0.0.0.0.0.0.", "..3...3...3...3.", JR_PERC, true},
    {"POP",     "A.....1.A.....2.", "A.....1.A..2..3.", "....A..d....A..c", "0.1.0.1.0.1.0.1.", "1...1...1...1...", JR_PERC, false},
    {"FUNK",    "A..1..2...A..3..", "A.2...1...A...3.", ".c..A..bd.b.A..c", "0202020202020202", "...3..3....3..3.", JR_PERC, false},
    {"HIP HOP", "A......1..0..2..", "A..2...1..0....3", "....A.....d.A..c", "0.0.0.020.0.0302", "..........3...3.", JR_PERC, false},
    {"HOUSE",   "A...A...A...A...", "A...A...A...A..3", "....A.......A..d", "3.0.3.0.3.0.3.01", "..2..3..2..3..2.", JR_CLAP, false},
    {"TECHNO",  "A...A...A...A...", "A...A...A..2A.3.", "............1...", "..0...0...0...0.", "1..2..1..2..1.2.", JR_TOM1, false},
    {"DNB",     "A.........A.....", "A..3......A..2..", "....A..c.d..A..b", "0.0.0.020.0.0302", "2..3..2..3..2...", JR_PERC, true},
    {"TRAP",    "A......1..A..2..", "A..2......A.1..3", "........A......d", "0.0.0202000.0333", "......3.......3.", JR_RIM, false},
};
static uint8_t jmStyle = 0, jmX = 1, jmY = 2, jmKit = 0, jmFill = 50, jmHat = 50, jmSwing = 0, jmVar = 30;   // jmKit 0 DRUMS2, 1 DRUMS
static uint32_t jmSeed = 1, jmSeedWas = 1; static uint8_t jmVarWas = 30;   // (F2's variation undone when a 2nd tap opens BEAT)
static volatile int8_t jmAsk = -1;                   // a key (the keys' task): the point asked, taken by jmTick()
static bool jmDirty = false, jmBorn = false;
struct JmRec { uint32_t hash, seed; uint8_t style, x, y, fill, hat, swing, var, saved; };   // what JAM wrote in a pattern (hash 0: nothing)
struct JmRecs { JmRec r[2][8]; };
PSRAM_TABLE(jmRecsT, JmRecs);
#define jmRecs PSRAM_TAB(jmRecsT)
enum { JS_EMPTY, JS_DRAFT, JS_SAVED, JS_HAND };
static uint8_t jmState = JS_EMPTY, jmFilledMask = 0;  // the current pattern's; the patterns with steps (jmSync())
static int8_t  jmSaveTo = -1;                        // B2's picker: the destination (-1: closed)
static int8_t  jmTrashK = -1, jmTrashP = 0; static uint32_t jmTrashAt = 0;   // a draft saved elsewhere: emptied a little later (its next step may be scheduled)
// each role's drum in DRUMS2's / DRUMS's factory kit
static const uint8_t kJmDrum[2][JR_N] = {{0, 1, 8, 9, 2, 3, 11, 7, 4, 5, 6, 14}, {0, 2, 1, 3, 6, 11, 11, 11, 7, 5, 5, 14}};

static uint32_t jmRnd(uint32_t& s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static DxMem* jmM(int k) { return k ? dxMem : reinterpret_cast<DxMem*>(dx2::dxMem); }
static int  jmCur(int k) { return k ? dxShownPat() : dx2::dxShownPat(); }
static bool jmFilled(int k, int p) { return k ? dxPatFilled((uint8_t)p) : dx2::dxPatFilled((uint8_t)p); }
static void jmEmpty(int k, int p) { if (k) dxPatEmpty((uint8_t)p); else dx2::dxPatEmpty((uint8_t)p); }
static void jmGo(int k, int p) {        // now: the bars go on where they are (stopped: from its step 1)
    if (!drum2Playing) { if (k) dxGestSetNow((uint8_t)p); else dx2::dxGestSetNow((uint8_t)p); return; }
    if (k) { dxCur = (uint8_t)p; dxQueued = -1; if (dxPage >= dxPages()) dxPage = 0; }
    else { dx2::dxCur = (uint8_t)p; dx2::dxQueued = -1; if (dx2::dxPage >= dx2::dxPages()) dx2::dxPage = 0; }
}
static uint32_t jmHash(int k, int p) {
    const DxMem* m = jmM(k); if (!m) return 0;
    uint32_t h = 2166136261u;
    auto add = [&](const void* d, size_t n) { const uint8_t* b = (const uint8_t*)d; for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 16777619u; };
    add(m->st[p], sizeof m->st[p]); add(m->lk[p], sizeof m->lk[p]); add(&m->len[p], sizeof m->len[p]); add(&m->groove[p], 1); add(&m->drift[p], 1);
    return h | 1u;
}
static int jmStateOf(int k, int p) {
    if (!jmFilled(k, p)) return JS_EMPTY;
    const JmRec& r = jmRecs.r[k][p];
    return !r.hash || r.hash != jmHash(k, p) ? JS_HAND : r.saved ? JS_SAVED : JS_DRAFT;
}
static bool jmWritable(int k, int p) { const int s = jmStateOf(k, p); return s == JS_EMPTY || s == JS_DRAFT; }
static int jmDraftSlot(int k) {         // where a new groove goes when the current pattern is kept: the draft, else the last empty one (-1: none)
    for (int p = 0; p < 8; p++) if (jmStateOf(k, p) == JS_DRAFT) return p;
    for (int p = 7; p >= 0; p--) if (!jmFilled(k, p)) return p;
    return -1;
}
// The pattern shown followed (changed here, in DRUMS, in GEST; edited): its state, and JAM's settings when it is one of JAM's
static void jmSync(bool now) {
    static int8_t wasK = -1, wasP = -1; static uint32_t at = 0;
    const int k = jmKit, p = jmCur(k);
    const bool moved = k != wasK || p != wasP;
    if (!now && !moved && millis() - at < 300) return;
    at = millis(); wasK = (int8_t)k; wasP = (int8_t)p;
    jmState = (uint8_t)jmStateOf(k, p);
    jmFilledMask = 0;
    for (int i = 0; i < 8; i++) if (jmFilled(k, i)) jmFilledMask |= (uint8_t)(1 << i);
    if (!moved || jmDirty || (jmState != JS_DRAFT && jmState != JS_SAVED)) return;
    const JmRec& r = jmRecs.r[k][p];
    jmStyle = r.style % JM_STYLES; jmX = r.x & 3; jmY = r.y & 3; jmFill = r.fill; jmHat = r.hat; jmSwing = r.swing; jmVar = r.var; jmSeed = r.seed;
}
// The groove of the point into g[role][step] (0..100, 0: none), 64 steps
static void jmBuild(uint8_t (*g)[64]) {
    memset(g, 0, (size_t)JR_N * 64);
    const JmStyle& S = kJmStyle[jmStyle];
    uint32_t rs = jmSeed * 2654435761u + jmStyle * 977u + jmX * 131u + jmY * 17u + 1u;
    static const float kLoud[4] = {0.38f, 0.58f, 0.78f, 1.0f};
    const float L = kLoud[jmY];
    auto put = [&](int role, int st, float v) { const int x = grvClamp((int)lroundf(v * L * 100.0f), 6, 100); if (x > g[role][st]) g[role][st] = (uint8_t)x; };
    // a line's step: its level (0: not at this column)
    auto level = [&](char c, int col) -> float {
        if (c >= '0' && c <= '3') return c - '0' <= col ? 0.82f : 0.0f;
        if (c >= 'a' && c <= 'd') return c - 'a' <= col ? 0.34f : 0.0f;
        if (c >= 'A' && c <= 'D') return c - 'A' <= col ? 1.0f : 0.0f;
        return 0.0f;
    };
    const int fill = jmFill < 8 ? 0 : jmFill < 35 ? 2 : jmFill < 60 ? 4 : jmFill < 85 ? 8 : 16;
    const int hatCol = grvClamp(jmX + (jmHat < 20 ? -2 : jmHat < 40 ? -1 : jmHat > 80 ? 2 : jmHat > 60 ? 1 : 0), -1, 3);
    const int snare = jmY == 0 ? JR_RIM : JR_SNARE, cym = S.ride && jmY == 3 && jmX >= 1 ? JR_RIDE : JR_CH;
    for (int b = 0; b < 4; b++) for (int s = 0; s < 16; s++) {
        const int st = b * 16 + s;
        if (b == 3 && s >= 16 - fill) continue;
        const float hum = 1.0f + ((float)(jmRnd(rs) % 100) - 50.0f) * 0.0016f;
        float v = level((b & 1 ? S.kickB : S.kick)[s], jmX); if (v > 0) put(JR_KICK, st, v * hum);
        v = level(S.snare[s], jmX); if (v > 0) { put(v < 0.5f ? JR_SNARE : snare, st, v * hum); if (jmY == 3 && v > 0.9f && (jmStyle == 4 || jmStyle == 7)) put(JR_CLAP, st, 0.8f); }
        v = level(S.hat[s], hatCol);
        if (v > 0 && jmHat >= 5) {
            const bool open = jmY >= 2 && s % 4 == 2 && ((jmStyle == 4 || jmStyle == 5) || (jmX >= 2 && s == 14 && (b & 1)) || (jmY == 3 && cym == JR_CH && s == 6));
            put(open ? JR_OH : cym, st, v * (s % 4 == 0 ? 0.85f : s % 4 == 2 ? 0.68f : 0.45f) * hum);
        }
        v = level(S.perc[s], jmX - 1 + (jmY == 3)); if (v > 0) put(S.percRole, st, v * 0.55f * hum);
        if (jmVar && jmX >= 1 && jmRnd(rs) % 1000 < (uint32_t)(jmVar * jmX)) {    // VARIATION: a hit the style has not written
            if (s % 2) put(jmRnd(rs) & 1 ? JR_SNARE : JR_CH, st, 0.3f); else if (s % 4 == 2) put(JR_KICK, st, 0.7f);
        }
    }
    if (jmY == 3) put(JR_CRASH, 0, 0.8f);
    if (fill) for (int i = 0; i < fill; i++) {                                   // the break: the snare, then down the toms, louder
        const int st = 64 - fill + i, dens = jmX >= 2 ? 1 : 2;
        const float up = 0.55f + 0.45f * (float)(i + 1) / (float)fill;
        if (i % 4 == 0) put(JR_KICK, st, 0.8f);
        if (i % dens && jmRnd(rs) % 100 >= (uint32_t)(20 + jmX * 15)) continue;
        const int part = i * 4 / fill;
        put(jmX == 0 ? snare : part == 0 ? snare : part == 1 ? JR_TOM1 : part == 2 ? JR_TOM2 : JR_TOM3, st, up);
    }
}
static void jmWriteTo(DxMem* m, int p, const uint8_t (*g)[64]) {
    memset(m->st[p], 0, sizeof m->st[p]);
    memset(m->lk[p], (uint8_t)DX_NOLOCK, sizeof m->lk[p]);
    m->len[p] = 64; m->drift[p] = 0;
    m->groove[p] = (uint8_t)(jmSwing < 10 ? 0 : grvClamp(1 + (jmSwing - 10) * 5 / 91, 1, 5));   // (DROIT, SW54 .. SW71)
    for (int r = 0; r < JR_N; r++) for (int s = 0; s < 64; s++) if (g[r][s]) {
        const uint8_t d = kJmDrum[jmKit][r];
        m->st[p][d][s] = DX_ON;
        if (m->lk[p][d][s][2] == DX_NOLOCK || m->lk[p][d][s][2] < (int8_t)g[r][s]) m->lk[p][d][s][2] = (int8_t)g[r][s];
    }
}
static void jmWrite() {
    static uint8_t g[JR_N][64];
    jmDirty = false;
    dxEnsure(); dx2::dxEnsure();
    if (!dxMem || !dx2::dxMem) return;
    const int k = jmKit, was = jmCur(k);
    int p = was;
    if (!jmWritable(k, p)) p = jmDraftSlot(k);
    if (p < 0) { msgShow("8 MOTIFS PLEINS", "B3: SUPPRIMER"); return; }
    jmBuild(g);
    if (k) dxGestClear((uint8_t)p); else dx2::dxGestClear((uint8_t)p);
    jmWriteTo(jmM(k), p, g);
    if (p != was || (k ? dxQueued : dx2::dxQueued) >= 0) jmGo(k, p);
    jmRecs.r[k][p] = {jmHash(k, p), jmSeed, jmStyle, jmX, jmY, jmFill, jmHat, jmSwing, jmVar, 0};
    if (p != was) { char b[16]; snprintf(b, sizeof b, "MOTIF %d", p + 1); msgShow("BROUILLON", b); }
    jmDirty = true; jmSync(true); jmDirty = false;            // (its settings are the ones just written: not read back)
}
static void jmPick(int x, int y) { jmX = (uint8_t)grvClamp(x, 0, 3); jmY = (uint8_t)grvClamp(y, 0, 3); jmDirty = true; }
static void jmStyleStep(int d) {
    jmStyle = (uint8_t)(((int)jmStyle + d % JM_STYLES + JM_STYLES) % JM_STYLES); jmDirty = true;
    char b[8]; snprintf(b, sizeof b, "%d/%d", jmStyle + 1, JM_STYLES); potPopupShow(kJmStyle[jmStyle].name, b);
}
static CtrlLabels jmLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "VARIER", "FX", "DRUMS"};
    return {"STYLE", "BREAKS", "CHARLEY", "SWING", "VARIATION", "PLAY", "VARIER", "FX", "DRUMS"};
}
static void jmEnter(uint8_t) {
    dxEnsure(); dx2::dxEnsure();
    jmAsk = -1; jmSaveTo = -1;
    // (the first time: a groove at once, if the pattern shown is empty. After: only what is asked, a pattern erased stays empty)
    if (!jmBorn && jmStateOf(jmKit, jmCur(jmKit)) == JS_EMPTY) jmDirty = true;
    jmBorn = true;
    jmSync(true);
}
static void jmExit(uint8_t) { if (jmDirty) jmWrite(); jmSaveTo = -1; }
static void jmVary() {
    jmSeedWas = jmSeed; jmVarWas = jmVar;
    jmSeed = jmSeed * 1664525u + 1013904223u; if (jmVar < 20) jmVar = 30;
    jmDirty = true; msgShow("JAM", "VARIATION");
}
static void jmVaryUndo() { jmSeed = jmSeedWas; jmVar = jmVarWas; jmDirty = true; }   // (BEAT opened by F2's 2nd tap)
static void jmOpenDrums() {              // the kit's own mode on this pattern; back here as from GEST
    if (jmDirty) jmWrite();
    jmGo(jmKit, jmCur(jmKit));
    gestDrillDown = true; gestDrillBack = MODE_JAM;
    gestDrillTarget = jmKit ? MODE_DRUMS2 : MODE_ACOU;       // (loop() switches)
}
static void jmButton(uint8_t btn, bool pressed) {
    if (!pressed) return;
    if ((btn == 1 || btn == 3) && jmSaveTo >= 0) { jmSaveTo = -1; return; }   // (the picker: cancelled)
    if (btn == 1) jmVary();
    else if (btn == 2) { const OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0; if (old != OVERLAY_FX) s_overlay = OVERLAY_FX; }
    else if (btn == 3) jmOpenDrums();
}
// B2's picker
static void jmSaveOpen() {
    if (jmDirty) jmWrite();
    const int k = jmKit, p = jmCur(k);
    if (!jmFilled(k, p)) { msgShow("MOTIF VIDE", "RIEN A SAUVER"); return; }
    jmSaveTo = (int8_t)((p + 1) & 7);
    for (int i = 0; i < 8; i++) if (i != p && !jmFilled(k, i)) { jmSaveTo = (int8_t)i; break; }
}
static void jmSaveStep(int d) { jmSaveTo = (int8_t)(((jmSaveTo + d) % 8 + 8) % 8); }
static void jmSaveDo() {
    const int k = jmKit, src = jmCur(k), dst = jmSaveTo;
    jmSaveTo = -1;
    if (dst < 0) return;
    const int st = jmStateOf(k, src);
    if (dst != src) {
        if (k) dxGestCopy((uint8_t)src, (uint8_t)dst); else dx2::dxGestCopy((uint8_t)src, (uint8_t)dst);
        jmRecs.r[k][dst] = jmRecs.r[k][src];
        if (st == JS_DRAFT) { jmTrashK = (int8_t)k; jmTrashP = (int8_t)src; jmTrashAt = millis() + 600; }
        jmGo(k, dst);                                        // (the same steps: heard without a cut)
    }
    JmRec& r = jmRecs.r[k][dst];
    if (st == JS_HAND) r.hash = 0; else { r.hash = jmHash(k, dst); r.saved = 1; }
    jmSync(true);
    char b[24]; snprintf(b, sizeof b, "%s MOTIF %d", k ? "DRUMS" : "DRUMS2", dst + 1); msgShow("SAUVE", b);
}
static void jmPatNext() {
    if (jmDirty) jmWrite();
    const int k = jmKit, p = (jmCur(k) + 1) & 7;
    if (k) dxGestPick((uint8_t)p); else dx2::dxGestPick((uint8_t)p);
    jmSync(true);
    char b[16]; snprintf(b, sizeof b, "%d/8", p + 1);
    potPopupShow(jmState == JS_EMPTY ? "MOTIF VIDE" : "MOTIF", b);
}
static void jmKitSwap() {                // encoder B pushed: the other kit takes the groove, the one left falls silent (its saved patterns kept)
    if (jmDirty) jmWrite();
    const int k = jmKit, p = jmCur(k);
    if (jmStateOf(k, p) == JS_DRAFT) jmEmpty(k, p);
    else if (jmFilled(k, p)) for (int i = 7; i >= 0; i--) if (!jmFilled(k, i)) { jmGo(k, i); break; }
    jmKit ^= 1; jmWrite(); msgShow("KIT", jmKit ? "DRUMS" : "DRUMS2");
}
static void jmPushB() { if (jmSaveTo >= 0) jmSaveDo(); else jmKitSwap(); }
static void jmKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task: loop() writes the pattern)
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    jmAsk = (int8_t)((KBD_COLS - 1 - col) + row * 4);         // (row 0: the bottom)
}
static uint8_t* jmVal(int k) { return k == 0 ? &jmFill : k == 1 ? &jmHat : k == 2 ? &jmSwing : &jmVar; }
static bool jmPotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3) return false;
    const int v = *jmVal(i);
    if (i == 0) snprintf(out, n, "%s", v < 8 ? "SANS" : v < 35 ? "1/2 TEMPS" : v < 60 ? "1 TEMPS" : v < 85 ? "2 TEMPS" : "1 MESURE");
    else if (i == 1) snprintf(out, n, "%s", v < 5 ? "SANS" : v < 20 ? "--" : v < 40 ? "-" : v <= 60 ? "STYLE" : v <= 80 ? "+" : "++");
    else snprintf(out, n, "%d%%", v);
    if (norm) *norm = v / 100.0f;
    return true;
}
static void jmPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_JAM * 4096);
        acc += d * 100.0f;
        const int m = (int)acc; acc -= (float)m;
        if (!m) continue;
        *jmVal(k) = (uint8_t)grvClamp((int)*jmVal(k) + m, 0, 100); jmDirty = true;
    }
}
static void jmTick() {
    if (menuOpen) jmSaveTo = -1;
    if (jmAsk >= 0) {
        const int a = jmAsk, x = a % 4, y = a / 4; jmAsk = -1;
        if (jmSaveTo < 0) jmPick(x, y);
        else if (y >= 2) {                                   // the picker: the two top rows = patterns 1..8; a free one, or the same key again: done
            const int p = (3 - y) * 4 + x; const bool again = p == jmSaveTo;
            jmSaveTo = (int8_t)p;
            if (again || !jmFilled(jmKit, p)) jmSaveDo();
        }
    }
    if (jmTrashK >= 0 && (int32_t)(millis() - jmTrashAt) >= 0) {
        if (jmCur(jmTrashK) != jmTrashP && jmStateOf(jmTrashK, jmTrashP) == JS_DRAFT) { jmEmpty(jmTrashK, jmTrashP); jmSync(true); }
        jmTrashK = -1;
    }
    if (!menuOpen && s_overlay == OVERLAY_NONE && !fm1ClearAsk) {
        const float jx = grvClamp(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = grvClamp(cachedJoyY / 64.0f, -1.0f, 1.0f);
        const bool xDom = fabsf(jx) >= fabsf(jy);
        const int dx = seJoyRep(0, xDom ? jx : 0.0f), dy = seJoyRep(1, xDom ? 0.0f : jy);
        if (jmSaveTo >= 0) { if (dx) jmSaveStep(dx); if (dy) jmSaveStep(dy * 4); }
        else { if (dx) jmPick(jmX + dx, jmY); if (dy) jmPick(jmX, jmY - dy); }
    }
    static uint32_t last = 0;
    if (jmDirty && millis() - last > 60) { last = millis(); jmWrite(); }   // (a knob turned: 16 writes a second at most)
    jmSync(false);
}
static bool jmModeBtn(int i, char* lbl, size_t n, bool act) {
    const bool ask = fm1ClearAsk && fm1ClearByEnc, sv = jmSaveTo >= 0;
    if (i == 0) { if (act) { if (ask) fm1ClearAskClose(false); else if (sv) jmSaveStep(1); else jmPatNext(); } snprintf(lbl, n, sv ? "SUIV" : "MOTIF"); return true; }
    if (i == 1) { if (act) { if (ask) fm1ClearAskClose(false); else if (sv) jmSaveDo(); else jmSaveOpen(); } snprintf(lbl, n, sv ? "OK" : "SAUVER"); return true; }
    if (act) {
        if (ask) { fm1ClearSel = 0; fm1ClearAskClose(true); jmDirty = false; jmSync(true); }
        else if (sv) jmSaveTo = -1;
        else if (!fm1ClearAsk) {
            if (jmDirty) jmWrite();
            jmGo(jmKit, jmCur(jmKit));                       // (one queued: it is the one shown, and the one cleared)
            fm1ClearAskOpen(jmKit ? 10 : 15); fm1ClearSel = 0; fm1ClearByEnc = true; s_fm1ClearByB3 = true;
        }
    }
    snprintf(lbl, n, sv ? "ANNULER" : "SUPPR");
    return true;
}
static bool jmEnc(int eb) { if (!eb) return false; if (jmSaveTo >= 0) jmSaveStep(eb); else jmStyleStep(eb); return true; }
static const uint8_t kJmCol[4] = {GC_GREEN, GC_YELLOW, GC_ORANGE, GC_RED};
static void jmDraw(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "JAM  %s", kJmStyle[jmStyle].name); oled.drawStr(0, 7, buf);
    snprintf(buf, bufN, "%s P%d", jmKit ? "DRUMS" : "DRUMS2", jmCur(jmKit) + 1); oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    oled.drawHLine(0, 9, 128);
    // the pad: 16 cells, a disc as big as it is loud, as many dots as it is complex
    const int x0 = 30, y0 = 19, cw = 17, ch = 13;
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(x0, 17, "SIMPLE"); oled.drawStr(x0 + 4 * cw - 1 - oled.getStrWidth("COMPLEXE"), 17, "COMPLEXE");
    oled.drawStr(8, y0 + 9, "FORT"); oled.drawStr(8, y0 + 3 * ch + 9, "DOUX");
    if (jmSaveTo >= 0) {                                     // B2's picker over the pad
        colRect(0, 11, 128, 60, GC_WHITE);
        oled.setDrawColor(0); oled.drawBox(0, 11, 128, 60); oled.setDrawColor(1);
        oled.setFont(u8g2_font_5x7_tf);
        snprintf(buf, bufN, "SAUVER P%d VERS", jmCur(jmKit) + 1); oled.drawStr(4, 20, buf);
        for (int i = 0; i < 8; i++) {
            const int cx = 4 + (i & 3) * 30, cy = 24 + (i >> 2) * 17; const bool sel = i == jmSaveTo, full = jmFilledMask >> i & 1;
            if (sel) oled.drawBox(cx, cy, 28, 15); else oled.drawFrame(cx, cy, 28, 15);
            oled.setDrawColor(sel ? 0 : 1);
            snprintf(buf, bufN, "%d", i + 1); oled.setFont(u8g2_font_5x7_tf); oled.drawStr(cx + 3, cy + 10, buf);
            oled.setFont(u8g2_font_4x6_tf); oled.drawStr(cx + 9, cy + 10, full ? "PRIS" : "VIDE");
            oled.setDrawColor(1);
            colRect(cx, cy, 28, 15, full ? GC_ORANGE : GC_GREEN);
        }
        oled.drawStr(4, 67, jmSaveTo == jmCur(jmKit) ? "GARDE ICI" : jmFilledMask >> jmSaveTo & 1 ? "REMPLACE CE MOTIF !" : "MOTIF LIBRE");
    } else
    for (int y = 0; y < 4; y++) for (int x = 0; x < 4; x++) {
        const int cx = x0 + x * cw, cy = y0 + (3 - y) * ch; const bool sel = x == jmX && y == jmY && (jmState == JS_DRAFT || jmState == JS_SAVED);
        if (sel) oled.drawBox(cx, cy, cw - 1, ch - 1); else oled.drawFrame(cx, cy, cw - 1, ch - 1);
        oled.setDrawColor(sel ? 0 : 1);
        const int r = 1 + y;
        for (int d = 0; d <= x; d++) oled.drawBox(cx + 2 + d * 3, cy + ch - 3 - r * 2 + 1, 2, r * 2 - 1);
        oled.setDrawColor(1);
        colRect(cx, cy, cw - 1, ch - 1, kJmCol[x]);
    }
    // the 8 patterns (filled: a number in a box; the current one yellow) and what the current one is
    static const char* const kSt[4] = {"VIDE", "BROUILLON", "SAUVE", "FAIT MAIN"};
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(0, 79, kSt[jmState & 3]); colRect(0, 73, 60, 7, jmState == JS_DRAFT ? GC_ORANGE : jmState == JS_SAVED ? GC_GREEN : GC_WHITE);
    for (int i = 0; i < 8; i++) {
        const int cx = 64 + i * 8; const bool full = jmFilledMask >> i & 1;
        if (full) { oled.drawBox(cx, 73, 7, 7); oled.setDrawColor(0); }
        snprintf(buf, bufN, "%d", i + 1); oled.drawStr(cx + 2, 79, buf); oled.setDrawColor(1);
        colRect(cx, 73, 8, 7, i == jmCur(jmKit) ? GC_YELLOW : full ? GC_CYAN : GC_GREY);
    }
    // K1-K4
    for (int k = 0; k < 4; k++) {
        const int y = 82 + k * 7; float nv = 0; char v[16];
        static const char* const kN[4] = {"BREAKS", "CHARLEY", "SWING", "VARIATION"};
        jmPotLive(k, v, sizeof v, &nv);
        snprintf(buf, bufN, GRV_POT_FMT " %s", GRV_POT_NUM(k), kN[k]); oled.drawStr(0, y + 5, buf);
        oled.drawStr(92 - oled.getStrWidth(v), y + 5, v);
        oled.drawFrame(95, y, 33, 5); oled.drawBox(96, y + 1, (int)lroundf(nv * 31.0f), 3);
        colRect(0, y - 1, 128, 7, GC_POT(k));
    }
    // the bar playing: kick, snare, hats, the rest
    const DxMem* m = jmKit ? dxMem : reinterpret_cast<const DxMem*>(dx2::dxMem);
    const int p = jmCur(jmKit);
    if (m) {
        const int at = drum2Playing ? (jmKit ? dxPlayed : dx2::dxPlayed) & 63 : -1, bar = at < 0 ? 0 : at / 16;
        static const uint8_t kRow[4] = {JR_KICK, JR_SNARE, JR_CH, JR_TOM1};
        for (int r = 0; r < 4; r++) for (int s = 0; s < 16; s++) {
            int lv = 0;
            for (int q = kRow[r]; q < (r < 3 ? kRow[r + 1] : JR_N); q++) { const uint8_t d = kJmDrum[jmKit][q]; if (m->st[p][d][bar * 16 + s] & DX_ON) lv = std::max(lv, (int)m->lk[p][d][bar * 16 + s][2]); }
            const int X = s * 8, Y = 112 + r * 4;
            if (lv) oled.drawBox(X, Y, 2 + lv * 5 / 100, 3); else oled.drawPixel(X, Y + 1);
            if (at >= 0 && at % 16 == s && r == 3) oled.drawHLine(X, 127, 7);
        }
        colRect(0, 111, 128, 17, GC_CYAN);
    }
}
static void jmLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        if (idx < 0 || idx >= KBD_GRID_IDX) continue;
        const int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        if (c < KBD_COLS - 4) { leds[li] = CRGB::Black; continue; }
        const int x = KBD_COLS - 1 - c, y = r;
        if (jmSaveTo >= 0) {                                  // the picker: free green, taken orange, the destination white (b, r, g)
            const int q = (3 - y) * 4 + x;
            leds[li] = y < 2 ? CRGB(0, 0, 0) : q == jmSaveTo ? CRGB(255, 255, 255) : jmFilledMask >> q & 1 ? CRGB(0, 120, 40) : CRGB(0, 0, 90);
            continue;
        }
        if (x == jmX && y == jmY && (jmState == JS_DRAFT || jmState == JS_SAVED)) { leds[li] = CRGB(255, 255, 255); continue; }
        static const uint8_t kRgb[4][3] = {{0, 255, 40}, {255, 200, 0}, {255, 90, 0}, {255, 0, 0}};
        const int v = 25 + y * y * 14;
        leds[li] = CRGB((uint8_t)(kRgb[x][2] * v / 255), (uint8_t)(kRgb[x][0] * v / 255), (uint8_t)(kRgb[x][1] * v / 255));   // (b, r, g: as the strips show it)
    }
}
// The runner / bridge: 0 the style, 1 x, 2 y, 3 the kit, 4 its pattern (1-based), 5 its hits, 6 the mean level of its snares, 7 its hits in the 4th bar, 8 its state (JS_*),
// 9 the picker's destination (1-based, 0: closed), 10 the patterns filled (a bit each)
int simtJam(int what) {
    const DxMem* m = jmKit ? dxMem : reinterpret_cast<const DxMem*>(dx2::dxMem);
    const int p = jmCur(jmKit);
    int n = 0, sum = 0, all = 0, last = 0;
    if (m) for (int d = 0; d < DX_PADS; d++) for (int s = 0; s < 64; s++) if (m->st[p][d][s] & DX_ON) { n++; last += s >= 48; sum += m->lk[p][d][s][2]; all++; }
    switch (what) { case 0: return jmStyle; case 1: return jmX; case 2: return jmY; case 3: return jmKit; case 4: return p + 1; case 5: return n; case 6: return all ? sum / all : 0; case 8: return jmStateOf(jmKit, p); case 9: return jmSaveTo + 1; case 10: { int k = 0; for (int i = 0; i < 8; i++) if (jmFilled(jmKit, i)) k |= 1 << i; return k; } default: return last; }
}

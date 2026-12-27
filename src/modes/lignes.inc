// ==================== MODE_LIGNES ("LIGNES"): the two inputs at once, each its gain and its own FX (2026-12-27) ====================
// The owner: "Je veux un mode comme sample permettant de lire les entrées audio, mais cette fois-ci les 2 entrées audio en même temps,
// régler le gain de chacune des entrées audio, et ainsi que mettre des FX, mais de manière indépendante sur les 2 lignes". SAMPL tab,
// after DUO (HWV2: the first board has no input). The sound: audio_engine.cpp's "LIGNES" section (lnBlock()); line A = input 1 (the
// codec's left ADC), B = input 2 (its right), as DUO's codec_es8388_dual().
// - GAIN 0..+36 dB a line (encoders A / B, 1 dB a detent, 3 turned fast): the PGA's 3 dB steps up to +24, the rest digital.
// - 8 FX cells a line, any module of F3's library each (kFxLib[] but RAND; its own instance and values): the 4 x 4 keys' left half =
//   A's cells, the right half = B's, in reading order = the order of the chain. A key = its cell on / off and picked (F3's way, the CPU
//   checked as F3's); the joystick picks without switching; K1-K4 = the cell's page (B1 the next page, B2 its module from the library:
//   B / JY the list, B2 or B pushed picks, B3 or A pushed cancels; B3 its factory values).
// - F4: the MIX page (K1 / K2 the levels 0..200 %, K3 / K4 the balances; B1 / B2 mute A / B, B3 the levels back); held 1 s: LIGNES back
//   to its factory state (rsWhat()). Encoder A's / B's push: mute A / B. F1 ECOUTE (off: nothing runs), F2 REC (the mix to the card:
//   DJ's /REC/MIXnnn.wav, as DUO's F4), F3 F3's FX over the whole.
// Kept in the flash ("grvep"/"lignes": 1 s after the last change and at the exit) and in the projects (kPj[] "lignes"). A cell's module
// is made at its switch-on and at the mode's entry, freed at its switch-off and at the exit (the shared arena: RACK's room).

static constexpr int LN_CELLS = 16;                 // 8 a line: line = ci / 8, its place k = ci % 8
static constexpr int kLnEngCell0 = 16;              // audioLibFxSet()'s first LIGNES cell (audio_engine.cpp's kLnCell0)
static constexpr uint32_t kLnMagic = 0x4C4E4501u;   // (a layout change: another value, the saved state left for the factory's)
struct LnCellSave { uint8_t lib, page, on, pad; float v[MOD_PARAM_MAX]; };
struct LnSaved {
    uint32_t magic;
    int8_t gainDb[2]; uint8_t vol[2]; int8_t pan[2]; uint8_t mute[2];
    uint8_t sel, pad[3];
    LnCellSave cell[LN_CELLS];
};
PSRAM_TABLE(s_lnT, LnSaved);
#define s_ln PSRAM_TAB(s_lnT)
static bool     s_lnOn = true;          // ECOUTE (not kept: on at each entry, as DUO)
static bool     s_lnMix = false;        // K1-K4 on the MIX page
static bool     s_lnList = false;       // B2's list of modules open
static int      s_lnListAt = 0;         // its cursor (a kFxLib[] index)
static float    s_lnKn[4];              // the picked cell's page as 0..1 (an enum's steps kept fractional, F3's way)
static float    s_lnMixKn[4];           // the MIX page's: the levels 0..1 = 0..200 %, the balances 0..1 = -100..+100
static volatile int s_lnReq = -1;       // a key's cell to switch (the keys' task asks, lnTick() does it)
static uint32_t s_lnSaveAt = 0;         // the flash written then (0: nothing pending)
static int8_t   s_lnPgaSent[2] = {-1, -1};
static float    s_lnPk[2][2];           // the meters (input after its gain, the line's output), falling
static uint8_t  s_lnClipShow[2];        // ticks left showing a clip
static bool     s_lnPjLoaded = false;   // a project's LIGNES loaded: kept in the flash at the next entry
static const uint8_t kLnFactoryLib[8] = {12, 1, 0, 6, 3, 7, 5, 2};   // COMPRESS DRIVE / FILT EQ / CHORUS PHASER / DELAY REVERB

static inline int lnLib(int ci) { const int l = s_ln.cell[ci].lib; return l < FX_LIB_N && l != FX_LIB_RAND ? l : 0; }
static rack_slot_t lnSlot(int ci) {   // the cell's module and values as rack.c reads them
    rack_slot_t s{};
    s.type = kFxLib[lnLib(ci)].type;
    for (int i = 0; i < MOD_PARAM_MAX; i++) s.v[i] = s_ln.cell[ci].v[i];
    return s;
}
static void lnSlotStore(int ci, const rack_slot_t& s) { for (int i = 0; i < MOD_PARAM_MAX; i++) s_ln.cell[ci].v[i] = s.v[i]; }
static int lnParams(int ci, uint8_t* out) {   // the values its pages show (F3's fxCellParams(): rack.c's order, a filter's envelope left out)
    const module_type_t t = (module_type_t)kFxLib[lnLib(ci)].type;
    uint8_t ord[MOD_PARAM_MAX];
    const int no = rackMpOrder(t, ord);
    int n = 0;
    for (int k = 0; k < no && n < MOD_PARAM_MAX; k++) {
        if (t == MOD_FILTER && ord[k] >= MP_FL_ENVAMT && ord[k] <= MP_FL_RCV) continue;
        out[n++] = ord[k];
    }
    return n;
}
static int lnPages(int ci) { uint8_t l[MOD_PARAM_MAX]; const int n = lnParams(ci, l); return n > 4 ? (n + 3) / 4 : 1; }
static int lnMp(int ci, int k) {   // the value at K1+k of the page shown: its index in v[], -1 none
    uint8_t l[MOD_PARAM_MAX]; const int n = lnParams(ci, l);
    const int i = s_ln.cell[ci].page * 4 + k;
    return k >= 0 && k < 4 && i < n ? l[i] : -1;
}
static int lnEnumN(int ci, int mp) {   // an enum's count (0: continuous)
    const rack_slot_t s = lnSlot(ci);
    if (mp < 0 || rack_mparam_is_continuous((module_type_t)s.type, mp)) return 0;
    return rackEnumCount(&s, mp);
}
static void lnLoadKnobs() {   // K1-K4's positions <- the picked cell's page, the MIX page's values
    const int ci = s_ln.sel;
    const rack_slot_t s = lnSlot(ci);
    for (int k = 0; k < 4; k++) { const int mp = lnMp(ci, k); s_lnKn[k] = mp < 0 ? 0.0f : rackParamNorm(&s, mp); }
    for (int c = 0; c < 2; c++) { s_lnMixKn[c] = s_ln.vol[c] / 200.0f; s_lnMixKn[2 + c] = (s_ln.pan[c] + 100) / 200.0f; }
}
// a cell's name on the grid (7 letters at most in the 4 x 6 font; FILT and DRIVE show their type, F3's way)
static const char* lnCellName(int ci) {
    static char b[10];
    const int lib = lnLib(ci);
    const uint8_t t = kFxLib[lib].type;
    if (t == MOD_FILTER || t == MOD_DRIVE) {
        rack_slot_t s = lnSlot(ci);
        rack_mparam_format(&s, t == MOD_FILTER ? (int)MP_FL_TYPE : (int)MP_DV_TYPE, b, sizeof b);
        for (char* q = b; *q; q++) *q = (char)toupper((unsigned char)*q);
        return b;
    }
    switch (t) {
        case MOD_COMP: return "COMP"; case MOD_SPECTRAL: return "SPECTR"; case MOD_ENSEMBLE: return "ENSEMB"; case MOD_HADAMARD: return "HADAM";
        default: return kFxLib[lib].name;
    }
}
static const char* lnCellTitle(int ci) {   // "A3 DELAY"
    static char b[20];
    snprintf(b, sizeof b, "%c%d %s", 'A' + ci / 8, ci % 8 + 1, kFxLib[lnLib(ci)].name);
    return b;
}

// ---- the state: the factory's, the flash's ----
static void lnCellSetLib(int ci, int lib) {   // a module of the library in the cell, at its factory values, page 1 (its on: the caller's)
    if (lib < 0 || lib >= FX_LIB_N || lib == FX_LIB_RAND) lib = 0;
    LnCellSave& x = s_ln.cell[ci];
    x.lib = (uint8_t)lib; x.page = 0;
    rack_slot_t s{};
    s.type = kFxLib[lib].type;
    for (int i = 0; i < rack_mparam_count((module_type_t)s.type); i++) rack_mparam_reset(&s, i);
    lnSlotStore(ci, s);
}
static void lnCellReset(int ci) {   // B3: its factory values, the page kept
    rack_slot_t s = lnSlot(ci);
    for (int i = 0; i < rack_mparam_count((module_type_t)s.type); i++) rack_mparam_reset(&s, i);
    lnSlotStore(ci, s);
}
static void lnFactory() {   // every cell off with the factory's chain, +12 dB, the levels at 100 %, centred
    memset(&s_ln, 0, sizeof(LnSaved));
    s_ln.magic = kLnMagic;
    for (int c = 0; c < 2; c++) { s_ln.gainDb[c] = 12; s_ln.vol[c] = 100; s_ln.pan[c] = 0; s_ln.mute[c] = 0; }
    for (int ci = 0; ci < LN_CELLS; ci++) lnCellSetLib(ci, kLnFactoryLib[ci % 8]);
}
static void lnEnsure() {   // the first time: the flash's state, else the factory's
    if (s_ln.magic == kLnMagic) return;
    size_t n = 0;
    Preferences prefs;
    if (prefs.begin("grvep", true)) { n = prefs.getBytes("lignes", &s_ln, sizeof(LnSaved)); prefs.end(); }
    if (n != sizeof(LnSaved) || s_ln.magic != kLnMagic) { lnFactory(); return; }
    for (int c = 0; c < 2; c++) {
        s_ln.gainDb[c] = (int8_t)grvClamp((int)s_ln.gainDb[c], 0, 36); s_ln.vol[c] = (uint8_t)grvClamp((int)s_ln.vol[c], 0, 200);
        s_ln.pan[c] = (int8_t)grvClamp((int)s_ln.pan[c], -100, 100); s_ln.mute[c] = s_ln.mute[c] ? 1 : 0;
    }
    if (s_ln.sel >= LN_CELLS) s_ln.sel = 0;
    for (int ci = 0; ci < LN_CELLS; ci++) {
        LnCellSave& x = s_ln.cell[ci];
        if (x.lib >= FX_LIB_N || x.lib == FX_LIB_RAND) { lnCellSetLib(ci, kLnFactoryLib[ci % 8]); x.on = 0; }
        if (x.page >= lnPages(ci)) x.page = 0;
        x.on = x.on ? 1 : 0;
    }
}
static void lnSave() {
    s_lnSaveAt = 0;
    if (s_ln.magic != kLnMagic) return;
    Preferences prefs;
    if (prefs.begin("grvep", false)) { prefs.putBytes("lignes", &s_ln, sizeof(LnSaved)); prefs.end(); }
}
static void lnDirty() { s_lnSaveAt = millis() + 1000; if (!s_lnSaveAt) s_lnSaveAt = 1; }

// ---- the engine ----
static void lnApply() {   // the gains (the PGA's part to the codec when it changed), the levels, ECOUTE
    int pga[2], dig[2];
    for (int c = 0; c < 2; c++) { const int g = s_ln.gainDb[c]; pga[c] = g >= 24 ? 24 : g / 3 * 3; dig[c] = g - pga[c]; }
    if (pga[0] != s_lnPgaSent[0] || pga[1] != s_lnPgaSent[1]) {
        codec_es8388_dual(pga[0], pga[1]);
        s_lnPgaSent[0] = (int8_t)pga[0]; s_lnPgaSent[1] = (int8_t)pga[1];
    }
    for (int c = 0; c < 2; c++) audioLinesLine(c, powf(10.0f, dig[c] / 20.0f), s_ln.vol[c] / 100.0f, s_ln.pan[c] / 100.0f, s_ln.mute[c] != 0);
    audioLinesSet(s_lnOn);
}
static bool lnPost(int ci) {   // the cell's module and values to the engine, on or off as it stands (false: no memory for it, left off)
    const rack_slot_t s = lnSlot(ci);
    LnCellSave& x = s_ln.cell[ci];
    if (!audioLibFxSet(kLnEngCell0 + ci, s.type, s.v, MOD_PARAM_MAX, x.on != 0) && x.on) {
        x.on = 0;
        msgShow(lnCellTitle(ci), "MEMOIRE PLEINE");
        return false;
    }
    return true;
}
// Its CPU share for the check at its switch-on: F3's measures (kFxCostUs[]: the master's, stereo); a mono pair (FILTER / SAT / COMB),
// DRIVE and TAPE compute one side on a line still mono (no stereo module on before it in the line) or in MONO
static bool lnStereoKind(int lib) {
    switch (kFxLib[lib].type) { case MOD_REVERB: case MOD_CHORUS: case MOD_FLANGER: case MOD_PHASER: case MOD_DELAY: case MOD_ENSEMBLE: case MOD_HADAMARD: return true; default: return false; }
}
static float lnCost(int ci) {
    const int lib = lnLib(ci), line = ci / 8;
    bool st = false;
    for (int k = 0; k < ci % 8; k++) { const int j = line * 8 + k; if (s_ln.cell[j].on && lnStereoKind(lnLib(j))) st = true; }
    float sc = 1.0f;
    if (!st || g_set.mono) switch (kFxLib[lib].type) { case MOD_FILTER: case MOD_DRIVE: case MOD_TAPE: case MOD_COMB: case MOD_SAT: sc = 0.55f; break; default: break; }
    return kFxCostUs[lib] * sc / 1451.0f;
}
static bool lnCpuOk(int ci) {
    const float cost = lnCost(ci);
    if (audioLoad() > 0.0f && audioLoad() + cost > fxLoadMax()) {
        char b[16]; snprintf(b, sizeof b, "CPU %d%%", (int)lroundf(audioLoad() * 100.0f));
        msgShow("FX REFUSE", b);
        return false;
    }
    return true;
}
static void lnPick(int ci) { s_ln.sel = (uint8_t)ci; s_lnMix = false; lnLoadKnobs(); }
static void lnToggle(int ci) {   // a key: its cell picked and switched on / off
    if (ci < 0 || ci >= LN_CELLS) return;
    lnPick(ci);
    LnCellSave& x = s_ln.cell[ci];
    if (!x.on && !lnCpuOk(ci)) return;
    x.on = !x.on;
    lnPost(ci);
    lnDirty();
}
static void lnPickMove(int dx, int dy) {   // the joystick: X a column (past the edge the next / previous row), Y a row
    int r = (s_ln.sel % 8) / 2, c = (s_ln.sel >= 8 ? 2 : 0) + (s_ln.sel & 1);
    if (dx) { c += dx; if (c > 3) { c = 0; r = (r + 1) % 4; } else if (c < 0) { c = 3; r = (r + 3) % 4; } }
    if (dy) r = (r + dy + 4) % 4;
    lnPick((c >= 2 ? 8 : 0) + r * 2 + (c & 1));
}
static void lnMute(int c) {
    s_ln.mute[c] ^= 1;
    lnApply(); lnDirty();
    msgShow(c ? "LIGNE B" : "LIGNE A", s_ln.mute[c] ? "MUTE" : "ON");
}
static void lnMixReset() {
    for (int c = 0; c < 2; c++) { s_ln.vol[c] = 100; s_ln.pan[c] = 0; s_ln.mute[c] = 0; }
    lnLoadKnobs(); lnApply(); lnDirty();
    msgShow("MIX", "NIVEAUX D'USINE");
}
// ---- B2's list: the library's modules (RAND left out: no sound) ----
static int lnListNext(int at, int d) {
    for (int i = 0; i < FX_LIB_N; i++) { at = (at + d + FX_LIB_N) % FX_LIB_N; if (at != FX_LIB_RAND) return at; }
    return at;
}
static void lnListOpen() { s_lnList = true; s_lnListAt = lnLib(s_ln.sel); }
static void lnListMove(int d) { const int s = d > 0 ? 1 : -1; for (int i = 0; i < abs(d); i++) s_lnListAt = lnListNext(s_lnListAt, s); }
static void lnListPick() {   // the module picked into the cell, at its factory values (on again if it was, the CPU checked)
    s_lnList = false;
    const int ci = s_ln.sel;
    if (s_lnListAt == lnLib(ci)) return;
    const bool was = s_ln.cell[ci].on != 0;
    if (was) { s_ln.cell[ci].on = 0; lnPost(ci); }   // (the old module freed first: the arena)
    lnCellSetLib(ci, s_lnListAt);
    if (was && lnCpuOk(ci)) { s_ln.cell[ci].on = 1; lnPost(ci); }
    lnLoadKnobs(); lnDirty();
    msgShow(lnCellTitle(ci), was && !s_ln.cell[ci].on ? "COUPE" : "");
}
// F4 held (rsWhat() / rsDo()): every cell off with the factory's chain, the gains, levels and balances back
static void lnFactoryAll() {
    for (int ci = 0; ci < LN_CELLS; ci++) audioLibFxSet(kLnEngCell0 + ci, 0, nullptr, 0, false);
    lnFactory();
    s_lnMix = s_lnList = false;
    lnLoadKnobs(); lnApply(); lnDirty();
}

// ==================== LIGNES HOOKS ====================
static CtrlLabels lnLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), s_lnOn ? "ECOUTE" : "COUPE", djRecording() ? "STOP" : "REC", "FX", "MIX"};
    if (s_lnMix) return {"-", "VOL A", "VOL B", "PAN A", "PAN B", s_lnOn ? "ECOUTE" : "COUPE", djRecording() ? "STOP" : "REC", "FX", "MIX"};
    const char* k[4];
    for (int i = 0; i < 4; i++) { const int mp = lnMp(s_ln.sel, i); k[i] = mp < 0 ? "-" : rack_mparam_label((module_type_t)kFxLib[lnLib(s_ln.sel)].type, mp); }
    return {"-", k[0], k[1], k[2], k[3], s_lnOn ? "ECOUTE" : "COUPE", djRecording() ? "STOP" : "REC", "FX", "MIX"};
}
static void lnEnter(uint8_t prev) {
    (void)prev;
    lnEnsure();
    audioInputSetMonitor(0.0f);
    s_lnOn = true; s_lnMix = false; s_lnList = false; s_lnReq = -1;
    s_lnPgaSent[0] = s_lnPgaSent[1] = -1;
    memset(s_lnPk, 0, sizeof s_lnPk); memset(s_lnClipShow, 0, sizeof s_lnClipShow);
    if (s_lnPjLoaded) {   // (a project's: checked as the flash's, kept there)
        s_lnPjLoaded = false;
        if (s_ln.magic != kLnMagic) lnFactory();
        lnDirty();
    }
    lnApply();
    for (int ci = 0; ci < LN_CELLS; ci++) if (s_ln.cell[ci].on) lnPost(ci);   // (the cells left on: made again; no memory: left off, said)
    lnLoadKnobs();
}
static void lnExit(uint8_t next) {
    (void)next;
    if (djRecording()) djRecToggle();             // (the mix's take closed)
    audioLinesSet(false);
    for (int ci = 0; ci < LN_CELLS; ci++) audioLibFxSet(kLnEngCell0 + ci, 0, nullptr, 0, false);   // (the modules back to the arena)
    codec_es8388_input(1, 12);                    // (MICRO sets its own again at its entry)
    s_lnReq = -1; s_lnList = false;
    if (s_lnSaveAt) lnSave();
}
static void lnPlay() { s_lnOn = !s_lnOn; lnApply(); msgShow("ECOUTE", s_lnOn ? "ON" : "COUPEE"); }   // F1 / PLAY
static void lnButton(uint8_t btn, bool pressed) {   // F2 REC, F4 the MIX page (F1: lnPlay(); F3: the FX, fxTriggerBtn())
    if (!pressed) return;
    if (btn == 1) djRecToggle();
    else if (btn == 3) { s_lnMix = !s_lnMix; s_lnList = false; lnLoadKnobs(); }
}
// the 4 x 4 from its top-left key (as DUO's): the left half line A's cells, the right half B's, each half in reading order
static void lnKey(uint8_t row, uint8_t col, bool pressed) {
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int r = KBD_NOTE_ROWS - 1 - row, c = KBD_COLS - 1 - col;   // r 0 the top row, c 0 the left column
    s_lnReq = (c >= 2 ? 8 : 0) + r * 2 + (c & 1);                    // (lnTick() does it: a module made / freed is not the keys' task's job)
}
static bool lnFmtVal(int i, char* out, size_t n) {   // K1+i's value as the screen writes it (the MIX page's, or the cell picked's)
    if (s_lnMix) {
        const int c = i & 1;
        if (i < 2) snprintf(out, n, "%d%%", s_ln.vol[c]);
        else if (s_ln.pan[c] == 0) snprintf(out, n, "C");
        else snprintf(out, n, "%c%d", s_ln.pan[c] < 0 ? (g_grvLang ? 'L' : 'G') : (g_grvLang ? 'R' : 'D'), abs(s_ln.pan[c]));   // (gauche / droite; EN: L / R)
        return true;
    }
    const int mp = lnMp(s_ln.sel, i);
    if (mp < 0) return false;
    rack_slot_t s = lnSlot(s_ln.sel);
    rack_mparam_format(&s, mp, out, (int)n);
    return true;
}
static bool lnPotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3 || s_lnList || !lnFmtVal(i, out, n)) return false;
    if (s_lnMix) { *norm = s_lnMixKn[i]; return true; }
    *norm = constrain(s_lnKn[i], 0.0f, 1.0f);
    const int en = lnEnumN(s_ln.sel, lnMp(s_ln.sel, i));
    if (en > 1) potEnum(en);
    return true;
}
static void lnPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    if (s_overlay != OVERLAY_NONE || s_lnList) return;
    bool ch = false;
    if (s_lnMix) {
        for (int k = 0; k < 4; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            s_lnMixKn[k] = constrain(s_lnMixKn[k] + d, 0.0f, 1.0f);
            const int c = k & 1;
            if (k < 2) s_ln.vol[c] = (uint8_t)lroundf(s_lnMixKn[k] * 200.0f);
            else s_ln.pan[c] = (int8_t)(lroundf(s_lnMixKn[k] * 200.0f) - 100);
            ch = true;
        }
        if (ch) { lnApply(); lnDirty(); }
        return;
    }
    const int ci = s_ln.sel;
    rack_slot_t s = lnSlot(ci);
    bool sync = false;
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0001f) continue;
        const int mp = lnMp(ci, k);
        if (mp < 0) continue;
        const int en = lnEnumN(ci, mp);
        float& nv = s_lnKn[k];
        if (en > 1) {   // an enum: its index steps (potEnum() in lnPotLive() makes the knob's catch step it)
            const int cur = (int)lroundf(constrain(nv, 0.0f, 1.0f) * (float)(en - 1));
            const int nx = grvClamp((int)lroundf(constrain(nv + d, 0.0f, 1.0f) * (float)(en - 1)), 0, en - 1);
            if (nx == cur) { nv = constrain(nv + d, 0.0f, 1.0f); continue; }
            nv = (float)nx / (float)(en - 1);
            s.v[mp] = (float)nx;
        } else { nv = constrain(nv + d, 0.0f, 1.0f); rack_mparam_set_norm(&s, mp, nv); }
        if ((s.type == MOD_DELAY || s.type == MOD_DELAY2) && (mp == MP_DL_TIME || mp == MP_DL_SYNC)) { dlSyncEdited(&s, mp); sync = true; }   // (Time by hand: the Sync off; the Sync: its Time)
        ch = true;
    }
    if (!ch) return;
    lnSlotStore(ci, s);
    if (sync) lnLoadKnobs();
    if (s_ln.cell[ci].on) lnPost(ci);
    lnDirty();
}
static void lnEnc(int ea, int eb) {   // HWV2's encoders: A's / B's gain (the list open: its cursor)
    if (s_lnList) { if (ea + eb) lnListMove(ea + eb); return; }
    const int e[2] = {ea, eb};
    for (int c = 0; c < 2; c++) if (e[c]) {
        const int step = abs(e[c]) > 1 ? 3 : 1;
        s_ln.gainDb[c] = (int8_t)grvClamp((int)s_ln.gainDb[c] + e[c] * step, 0, 36);
        char v[12]; snprintf(v, sizeof v, "+%d dB", s_ln.gainDb[c]);
        msgShow(c ? "GAIN B" : "GAIN A", v);
    }
    lnApply(); lnDirty();
}
static void lnPush(int c) {   // encoder A's / B's push: mute A / B (the list open: B picks, A cancels)
    if (s_lnList) { if (c) lnListPick(); else s_lnList = false; return; }
    lnMute(c & 1);
}
static bool lnModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3
    if (s_lnList) {
        if (act) { if (i == 1) lnListPick(); else if (i == 2) s_lnList = false; }
        snprintf(lbl, n, "%s", i == 0 ? "-" : i == 1 ? "CHOISIR" : "ANNULER");
        return true;
    }
    if (s_lnMix) {
        if (act) { if (i < 2) lnMute(i); else lnMixReset(); }
        if (i < 2) snprintf(lbl, n, "%s %c", s_ln.mute[i] ? "ON" : "MUTE", 'A' + i);
        else snprintf(lbl, n, "RESET");
        return true;
    }
    const int ci = s_ln.sel;
    if (act) {
        if (i == 0) {
            const int np = lnPages(ci);
            if (np > 1) { s_ln.cell[ci].page = (uint8_t)((s_ln.cell[ci].page + 1) % np); lnLoadKnobs(); lnDirty(); }
        } else if (i == 1) lnListOpen();
        else { lnCellReset(ci); lnLoadKnobs(); if (s_ln.cell[ci].on) lnPost(ci); lnDirty(); msgShow(lnCellTitle(ci), "REGLAGES D'USINE"); }
    }
    if (i == 0) { if (lnPages(ci) > 1) snprintf(lbl, n, "PAGE %d", s_ln.cell[ci].page + 1); else snprintf(lbl, n, "-"); }
    else snprintf(lbl, n, "%s", i == 1 ? "MODULE" : "RESET");
    return true;
}
static void lnTick() {
    {   // a key's cell (asked by the keys' task): the list open, the key closes it and does nothing else
        const int rq = s_lnReq;
        if (rq >= 0) { s_lnReq = -1; if (s_lnList) s_lnList = false; else lnToggle(rq); }
    }
    static uint32_t nx = 0, ny = 0;
    if (!menuOpen && s_overlay == OVERLAY_NONE) {   // the joystick: the cell picked, or the list's cursor
        if (s_lnList) { if (const int d = joyStepY(ny)) lnListMove(d); }
        else {
            if (const int d = joyStepY(ny)) lnPickMove(0, d);
            const float jx = cachedJoyX / 64.0f;
            const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
            const uint32_t ms = millis();
            if (!dx) nx = 0; else if (!nx || (int32_t)(ms - nx) >= 0) { lnPickMove(dx, 0); nx = ms + (nx ? 200 : 400); }
        }
    }
    for (int c = 0; c < 2; c++) for (int o = 0; o < 2; o++) {   // the meters
        const float p = audioLinesPeak(c, o != 0) / 32767.0f;
        s_lnPk[c][o] = p > s_lnPk[c][o] ? p : s_lnPk[c][o] * 0.9f;
    }
    const uint8_t cl = audioLinesClip();
    for (int c = 0; c < 2; c++) { if ((cl >> c) & 1) s_lnClipShow[c] = 100; else if (s_lnClipShow[c]) s_lnClipShow[c]--; }
    if (s_lnSaveAt && (int32_t)(millis() - s_lnSaveAt) >= 0) lnSave();
    djRecDrain();
}
static CRGB lnLed(uint8_t hue, uint8_t sat, uint8_t val) {   // (the strips show code (r, g, b) as (g, b, r): noteLedColour()'s note)
    const CRGB c = CHSV(hue, sat, val);
    return CRGB(c.b, c.r, c.g);
}
static void lnLeds() {   // a cell on: its line's colour (A orange, B cyan; a muted line red), off: dim, the cell picked white
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int li = crdToIdx((KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c), 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int rr = KBD_NOTE_ROWS - 1 - r, cc = KBD_COLS - 1 - c;
        const int ci = (cc >= 2 ? 8 : 0) + rr * 2 + (cc & 1), line = ci / 8;
        const bool on = s_ln.cell[ci].on != 0;
        if (ci == s_ln.sel && !s_lnMix) leds[li] = on ? CRGB(220, 220, 220) : CRGB(50, 50, 50);
        else if (s_ln.mute[line]) leds[li] = lnLed(0, 255, on ? 140 : 20);
        else leds[li] = lnLed(line ? 128 : 20, 230, on ? 200 : 25);
    }
}
static void lnDraw(char* buf, size_t bufN) {
#ifndef GRVEP_HWV2
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 40, "Pas d'entree audio");
    oled.drawStr(0, 50, "sur ce synthe.");
    (void)buf; (void)bufN;
    return;
#endif
    // the two lines: name, gain (MUTE), the meters (E the input after its gain, S the line's output), level and balance
    for (int c = 0; c < 2; c++) {
        const int x = c * 65, w = 63;
        const uint8_t col = c ? GC_CYAN : GC_ORANGE;
        oled.setFont(u8g2_font_5x7_tf);
        snprintf(buf, bufN, "%c  E%d", 'A' + c, c + 1);
        oled.drawStr(x + 1, 17, buf);
        if (s_ln.mute[c]) snprintf(buf, bufN, "MUTE"); else snprintf(buf, bufN, "+%ddB", s_ln.gainDb[c]);
        oled.drawStr(x + w - oled.getStrWidth(buf), 17, buf);
        colRect(x, 10, w + 1, 8, s_ln.mute[c] ? GC_RED : col);
        oled.setFont(u8g2_font_4x6_tf);
        for (int o = 0; o < 2; o++) {   // E (the input after its gain) above S (the line's output); the bar from x + 8 (its colour's 4-pixel strips clear of the letter)
            const int y = 19 + o * 6;
            const float p = s_lnPk[c][o];
            const float db = p > 0.001f ? 20.0f * log10f(p) : -60.0f;
            const int bw = w - 8, len = (int)lroundf(constrain((db + 48.0f) / 48.0f, 0.0f, 1.0f) * (float)(bw - 2));
            oled.drawStr(x + 1, y + 4, o ? "S" : "E");
            oled.drawFrame(x + 8, y, bw, 5);
            if (len > 0) oled.drawBox(x + 9, y + 1, len, 3);
            const uint8_t mc = (o == 0 && s_lnClipShow[c]) ? GC_RED : db > -6.0f ? GC_YELLOW : GC_GREEN;
            colRect(x + 8, y, bw, 5, mc);
        }
        if (s_ln.pan[c] == 0) snprintf(buf, bufN, "VOL %d%%  C", s_ln.vol[c]);
        else snprintf(buf, bufN, "VOL %d%%  %c%d", s_ln.vol[c], s_ln.pan[c] < 0 ? (g_grvLang ? 'L' : 'G') : (g_grvLang ? 'R' : 'D'), abs(s_ln.pan[c]));
        oled.drawStr(x + 1, 36, buf);
        if (s_lnClipShow[c]) { oled.drawStr(x + w - oled.getStrWidth("CLIP"), 36, "CLIP"); colRect(x + w - 16, 31, 17, 6, GC_RED); }
    }
    // the 16 cells as the keys: line A's on the left, B's on the right, lit when on, the cell picked white
    oled.setFont(u8g2_font_4x6_tf);
    for (int ci = 0; ci < LN_CELLS; ci++) {
        const int r = (ci % 8) / 2, cc = (ci >= 8 ? 2 : 0) + (ci & 1);
        const bool picked = ci == s_ln.sel && !s_lnMix;
        keyCell(cc, 37 + r * 8, 0, lnCellName(ci), s_ln.cell[ci].on != 0, picked ? GC_WHITE : s_ln.mute[ci / 8] ? GC_RED : ci >= 8 ? GC_CYAN : GC_ORANGE);
    }
    oled.drawVLine(64, 37, 32);
    // under them: the list of modules (B2), the MIX page, or the cell picked's page (K1-K4, each its value and gauge)
    oled.setFont(u8g2_font_5x7_tf);
    const int ty = 70;
    if (s_lnList) {
        snprintf(buf, bufN, "MODULE %c%d", 'A' + s_ln.sel / 8, s_ln.sel % 8 + 1);
        oled.drawStr(1, ty + 7, buf);
        colRect(0, ty, 128, 8, GC_YELLOW);
        const int rows = 5;   // (80..124: the modes' screen ends at row 127)
        int idx[FX_LIB_N]; int n = 0, at = 0;
        for (int i = 0; i < FX_LIB_N; i++) if (i != FX_LIB_RAND) { if (i == s_lnListAt) at = n; idx[n++] = i; }
        int top = at - rows / 2; if (top > n - rows) top = n - rows; if (top < 0) top = 0;
        for (int k = 0; k < rows && top + k < n; k++) {
            const int fi = idx[top + k], y = ty + 10 + k * 9;
            const bool here = fi == s_lnListAt;
            if (here) { oled.drawBox(0, y, 128, 9); oled.setDrawColor(0); }
            snprintf(buf, bufN, "%s%s", fi == lnLib(s_ln.sel) ? "* " : "  ", kFxLib[fi].name);
            oled.drawStr(2, y + 7, buf);
            oled.setDrawColor(1);
            if (here) colRect(0, y, 128, 9, GC_YELLOW);
        }
        return;
    }
    char val[16];
    const char* names[4];
    float norm[4];
    bool has[4];
    if (s_lnMix) {
        oled.drawStr(1, ty + 7, "MIX  NIVEAUX / BALANCE");
        colRect(0, ty, 128, 8, GC_GREEN);
        static const char* const kMixN[4] = {"VOL A", "VOL B", "PAN A", "PAN B"};
        for (int k = 0; k < 4; k++) { names[k] = kMixN[k]; norm[k] = s_lnMixKn[k]; has[k] = true; }
    } else {
        const int ci = s_ln.sel, np = lnPages(ci);
        oled.drawStr(1, ty + 7, lnCellTitle(ci));
        if (np > 1) { snprintf(buf, bufN, "%d/%d", s_ln.cell[ci].page + 1, np); oled.drawStr(127 - oled.getStrWidth(buf), ty + 7, buf); }
        const char* st = s_ln.cell[ci].on ? "ON" : "OFF";
        oled.drawStr(np > 1 ? 92 : 112, ty + 7, st);
        colRect(0, ty, 128, 8, ci >= 8 ? GC_CYAN : GC_ORANGE);
        for (int k = 0; k < 4; k++) {
            const int mp = lnMp(ci, k);
            has[k] = mp >= 0;
            names[k] = has[k] ? rack_mparam_label((module_type_t)kFxLib[lnLib(ci)].type, mp) : "";
            norm[k] = has[k] ? constrain(s_lnKn[k], 0.0f, 1.0f) : 0.0f;
        }
    }
    for (int k = 0; k < 4; k++) {   // (rows of 12: the 4th's gauge ends at row 127, the strip under it)
        const int y = ty + 10 + k * 12;
        if (!has[k]) continue;
        snprintf(buf, bufN, "K%d %s", k + 1, names[k]);
        oled.drawStr(1, y + 7, buf);
        val[0] = 0;
        lnFmtVal(k, val, sizeof val);
        oled.drawStr(127 - oled.getStrWidth(val), y + 7, val);
        oled.drawFrame(1, y + 9, 126, 3);
        const int gl = (int)lroundf(norm[k] * 124.0f);
        if (gl > 0) oled.drawHLine(2, y + 10, gl);
        colRect(0, y, 128, 12, GC_POT(k));
    }
}
// The runner's metrics (simtLines()): 0 ECOUTE, 1 / 2 A's / B's gain (dB), 3 / 4 their PGA (dB), 5 / 6 muted, 7 the cell picked,
// 8 the MIX page, 9 the list open, 10 its cursor (kFxLib[]), 11 the cells on (bit per cell), 12 / 13 the levels (%), 14 / 15 the
// balances, 16 the cell picked's module (kFxLib[]), 17 its page, 18 the lines stereo (bit per line), 19 the pages of the cell picked,
// 100 + c cell c's module, 200 + k the cell picked's value K1+k (x 1000, 0..1), 300 + k its v[] (x 1000, the rack's units)
int simtLines(int k) {
    lnEnsure();
    switch (k) {
        case 0: return s_lnOn; case 1: return s_ln.gainDb[0]; case 2: return s_ln.gainDb[1];
        case 3: case 4: { const int g = s_ln.gainDb[k - 3]; return g >= 24 ? 24 : g / 3 * 3; }
        case 5: return s_ln.mute[0]; case 6: return s_ln.mute[1]; case 7: return s_ln.sel; case 8: return s_lnMix; case 9: return s_lnList;
        case 10: return s_lnListAt;
        case 11: { int m = 0; for (int ci = 0; ci < LN_CELLS; ci++) if (s_ln.cell[ci].on) m |= 1 << ci; return m; }
        case 12: return s_ln.vol[0]; case 13: return s_ln.vol[1]; case 14: return s_ln.pan[0]; case 15: return s_ln.pan[1];
        case 16: return lnLib(s_ln.sel); case 17: return s_ln.cell[s_ln.sel].page; case 18: return audioLinesStereo();
        case 19: return lnPages(s_ln.sel);
        default: break;
    }
    if (k >= 100 && k < 100 + LN_CELLS) return lnLib(k - 100);
    if (k >= 200 && k < 204) return (int)lroundf(s_lnKn[k - 200] * 1000.0f);
    if (k >= 300 && k < 300 + MOD_PARAM_MAX) return (int)lroundf(s_ln.cell[s_ln.sel].v[k - 300] * 1000.0f);
    return 0;
}

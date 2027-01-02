// ==================== MODE_TRACKS ("PISTES") — 4 modes = the 4 tracks of a musical project (2026-12-31) ====================
// The owner: "un système de menu carrousel où j'aurai accès à uniquement 4 modes différents. Je pourrais visualiser en amont le mode via un
// screen du mode [...] défiler entre 1, 2, 3 et 4 et rentrer dans le mode afin d'en modifier les paramètres [...] différents assemblages de 4
// modes que j'entends uniquement entre eux [...] plusieurs templates de projets musicaux".
// 8 projects of 4 tracks (a track = a mode, FM1 and DX7 apart), each remembering the pattern of each track and its BPM. While PISTES is on
// (g_psOn: from its entry to F4 SORTIR) **only the project's 4 modes are heard** (psGated(): the others' sequencers ask for no note; the
// mode shown always plays), and the menu's gestures (encoder A pushed, F1 / PLAY held) in any mode come back here, on the track left
// (psMenuCatch()); from here they open the whole menu.
// **PISTES is a world of its own** (same day, the owner: "je veux que PISTE soit isolé, que quand je suis dans le menu principal, si je rentre
// dans un mode, je n'entende pas le mode piste, et si je ressors, je ressors dans le menu principal"): a mode picked in the menu (or F4 SORTIR)
// leaves it (psLeave()): the transport stops, the BPM and the patterns from before are back, and from then on only the modes opened from the
// menu are heard outside (psMain, a bit a kind): what was played in PISTES stays silent there until its mode is opened.
// The carousel: each track's own screen at 3/4, captured as it was left (psCapture(), the display task), before that its picture of
// src/mode_shots.inc (tools/mode_shots.py). Encoder B / JX: the track; B pushed or F2: in. Keys, from the top: row 1 a track
// opened, row 2 its mute, rows 3-4 the project 1..8. K1-K4 the 4 tracks' levels (MASTER's). JY the track's pattern. F1 PLAY, F3 FX,
// B1 the next project (at the bar's end while playing), B2 CHANGER (B the mode, B2 / B pushed OK, B3 back), B3 MUTE.
// Kept in the flash ("grvep"/"tracks") and in the projects of REC / LOAD.
#ifdef GRVEP_HWV2
#include "../mode_shots.inc"
struct PsKind { uint8_t mode, ed; MenuItem item; const uint8_t* shot; uint16_t shotN; };
#define PS_SHOT(n) kShot##n, (uint16_t)sizeof(kShot##n)
static const PsKind kPsKind[] = {   // (tools/mode_shots.py's order; saved by index: append only)
    {MODE_FELUCA, 0, MENU_FELUCA, PS_SHOT(FM1)}, {MODE_FELUCA, 1, MENU_FM2, PS_SHOT(DX7)}, {MODE_RACK, 0, MENU_RACK, PS_SHOT(RACK)},
    {MODE_SERUM, 0, MENU_SERUM, PS_SHOT(SERUM)}, {MODE_ONDE, 0, MENU_ONDE, PS_SHOT(ONDE)}, {MODE_DRUMS2, 0, MENU_DRUMS2, PS_SHOT(DRUMS)},
    {MODE_ACOU, 0, MENU_ACOU, PS_SHOT(DRUMS2)}, {MODE_JAM, 0, MENU_JAM, PS_SHOT(JAM)}, {MODE_MPC, 0, MENU_MPC, PS_SHOT(MPC)},
    {MODE_MPC2, 0, MENU_MPC2, PS_SHOT(MPC2)}, {MODE_SIREN, 0, MENU_SIREN, PS_SHOT(SIREN)}, {MODE_SS2, 0, MENU_SS2, PS_SHOT(SAMPS)},
    {MODE_SLICER, 0, MENU_SLICER, PS_SHOT(SLICER)},
};
enum { PK_FM1, PK_DX7, PK_RACK, PK_SERUM, PK_ONDE, PK_DRUMS, PK_DRUMS2, PK_JAM, PK_MPC, PK_MPC2, PK_SIREN, PK_SAMPS, PK_SLICER, PK_N };
static_assert(sizeof(kPsKind) / sizeof(kPsKind[0]) == PK_N, "kPsKind");
#define PS_PROJ 8
struct PsMem { uint8_t ver, cur, slot[PS_PROJ][4], pat[PS_PROJ][4], bpm[PS_PROJ]; };   // pat 255 / bpm 0: not set yet (what plays goes on)
static const uint8_t kPsDef[PS_PROJ][4] = {
    {PK_DRUMS2, PK_FM1, PK_DX7, PK_SERUM}, {PK_JAM, PK_ONDE, PK_FM1, PK_SIREN}, {PK_DRUMS, PK_SERUM, PK_ONDE, PK_RACK}, {PK_MPC2, PK_DX7, PK_FM1, PK_SLICER},
    {PK_JAM, PK_SERUM, PK_DX7, PK_SAMPS}, {PK_MPC, PK_RACK, PK_FM1, PK_SIREN}, {PK_DRUMS2, PK_ONDE, PK_RACK, PK_SLICER}, {PK_DRUMS, PK_FM1, PK_DX7, PK_SIREN}};
static PsMem ps = {};
static uint8_t psAct = 0;                        // the project heard (ps.cur from the next bar)
static uint8_t psTrk = 0, psMute = 0;            // the track in the middle; the mutes (a bit a track, this session's)
static bool psUsed = false;                      // PISTES opened since the boot (before: nothing is held back outside)
static uint16_t psMain = 0;                      // the kinds opened outside, from the menu
static uint8_t psOutPat[PK_N], psOutBpm = 0;     // outside's patterns and BPM, back at psLeave()
static int8_t  psEdit = -1;                      // B2: the mode proposed for this track (-1: closed)
static bool psDirty = false; static uint32_t psDirtyAt = 0;
static uint8_t* psShot = nullptr;                // 4 screens of 128 x 128, 4 bits a pixel (32 KB of PSRAM, from the first entry)
static uint8_t  psShotKind[4] = {255, 255, 255, 255}; static volatile bool psShotLive[4] = {};
static volatile uint32_t psShotGen = 0;
static uint32_t psInAt = 0;                      // the mode shown since
static volatile int8_t psAsk = -1;               // a key (the keys' task), done by psTick()
static bool psFresh = false;                      // just entered: the first frame composes nothing
static float psPos = 0.0f; static uint32_t psPosMs = 0;

static void psInit() {                           // the flash's, once
    if (ps.ver) return;
    PsMem m = {};
    Preferences prefs; size_t n = 0;
    if (prefs.begin("grvep", true)) { n = prefs.getBytes("tracks", &m, sizeof m); prefs.end(); }
    if (n == sizeof m && m.ver == 1) ps = m;
    else { ps.ver = 1; ps.cur = 0; memcpy(ps.slot, kPsDef, sizeof kPsDef); memset(ps.pat, 255, sizeof ps.pat); memset(ps.bpm, 0, sizeof ps.bpm); }
    ps.cur &= 7; psAct = ps.cur;
    for (auto& p : ps.slot) for (uint8_t& k : p) if (k >= PK_N) k = 0;
}
static void psTouched() { psDirty = true; psDirtyAt = millis(); }
static const char* psName(int k) { return menuLabels[kPsKind[k].item]; }
static int psKindShown() {                       // the current mode's kind (-1: none)
    for (int k = 0; k < PK_N; k++) if (kPsKind[k].mode == currentMode && (currentMode != MODE_FELUCA || kPsKind[k].ed == fmEd)) return k;
    return -1;
}
static int psSlotOf(int k) { for (int i = 0; i < 4; i++) if (k >= 0 && ps.slot[ps.cur][i] == k) return i; return -1; }

// ---- what is heard: true = this sequencer keeps its place and asks for no note. `mode` and, for FM1 / DX7, its track
static bool psHas(int k) { for (int i = 0; i < 4; i++) if (ps.slot[psAct][i] == k && !((psMute >> i) & 1)) return true; return false; }
static bool psGated(uint8_t mode, uint8_t ed) {
    if (!g_psOn && !psUsed) return false;
    auto has = [](int k) { return g_psOn ? psHas(k) : ((psMain >> k) & 1) != 0; };
    if (currentMode == MODE_GENE || currentMode == MODE_GEST) return false;                       // (they conduct the others)
    if (currentMode == mode && (mode != MODE_FELUCA || ed == fmEd)) return false;                 // the mode shown
    int k = -1;
    for (int i = 0; i < PK_N && k < 0; i++) if (kPsKind[i].mode == mode && kPsKind[i].ed == ed) k = i;
    if (k < 0) return g_psOn;
    if (has(k)) return false;
    if (k == (jmKit ? PK_DRUMS : PK_DRUMS2) && (has(PK_JAM) || currentMode == MODE_JAM)) return false;   // JAM plays through DRUMS2 / DRUMS
    if (has(PK_RACK) || currentMode == MODE_RACK) {                                              // a mode placed in the rack
        const uint8_t r = audioRackRoute();
        if ((k == PK_FM1 && (r & 1)) || (k == PK_DX7 && (r & 2)) || ((k == PK_DRUMS || k == PK_MPC) && (r & 4)) || (k == PK_SIREN && (r & 8))) return false;
    }
    return true;
}
static uint8_t psUnitsGated() {                  // the units (src/freeze_ui.inc) that hold notes and are silent now
    static const struct { uint8_t u, mode, ed; } kU[] = {{FRZ_U_FM1, MODE_FELUCA, 0}, {FRZ_U_DX7, MODE_FELUCA, 1}, {FRZ_U_RACK, MODE_RACK, 0}, {FRZ_U_SERUM, MODE_SERUM, 0}, {FRZ_U_ONDE, MODE_ONDE, 0}, {FRZ_U_SIREN, MODE_SIREN, 0}};
    uint8_t m = 0; for (auto& e : kU) if (psGated(e.mode, e.ed)) m |= (uint8_t)(1 << e.u);
    return m;
}

// ---- each track's pattern
static int psPatOf(int k) {
    auto fm = [](int t) { return (int)(fmT[t].queued >= 0 ? fmT[t].queued : gestActPat[fmSi((uint8_t)t)]); };
    switch (k) {
        case PK_FM1: return fm(0);
        case PK_DX7: return fm(1);
        case PK_RACK: return rkQueued >= 0 ? rkQueued : rkCur;
        case PK_SERUM: return serseq::rkQueued >= 0 ? serseq::rkQueued : serseq::rkCur;
        case PK_ONDE: return ondeseq::rkQueued >= 0 ? ondeseq::rkQueued : ondeseq::rkCur;
        case PK_DRUMS: return dxShownPat();
        case PK_DRUMS2: return dx2::dxShownPat();
        case PK_JAM: return jmCur(jmKit);
        case PK_MPC: return mpQueued >= 0 ? mpQueued : mpCur;
        case PK_MPC2: return dx2::mpQueued >= 0 ? dx2::mpQueued : dx2::mpCur;
        case PK_SIREN: return srMixPat();
        case PK_SAMPS: return gestActPat[3];
        default: return slqQueued >= 0 ? slqQueued : slqCur;
    }
}
static int psPats(int k) { return k == PK_RACK || k == PK_SERUM || k == PK_ONDE || k == PK_SLICER || k == PK_MPC || k == PK_MPC2 ? 4 : 8; }
static void psPatGo(int k, int p) {              // at the bar's end while playing
    const int d = p - psPatOf(k);
    if (!d || p >= psPats(k)) return;
    switch (k) {
        case PK_FM1: case PK_DX7: fmQueueAny((uint8_t)(k == PK_DX7), (uint8_t)p); break;
        case PK_RACK: rkPatStep(d); break;
        case PK_SERUM: serseq::rkPatStep(d); break;
        case PK_ONDE: ondeseq::rkPatStep(d); break;
        case PK_DRUMS: dxGestPick((uint8_t)p); break;
        case PK_DRUMS2: dx2::dxGestPick((uint8_t)p); break;
        case PK_JAM: if (jmKit) dxGestPick((uint8_t)p); else dx2::dxGestPick((uint8_t)p); break;
        case PK_MPC: mpPatStep(d); break;
        case PK_MPC2: dx2::mpPatStep(d); break;
        case PK_SIREN: srMixStep(d); break;
        case PK_SAMPS: seqPatSelect(3, (uint8_t)p); break;
        default: slqPatStep(d); break;
    }
}
static void psRemember() {                       // the project left / looked at again: its patterns, its BPM
    const PsMem was = ps;
    for (int i = 0; i < 4; i++) ps.pat[ps.cur][i] = (uint8_t)psPatOf(ps.slot[ps.cur][i]);
    ps.bpm[ps.cur] = (uint8_t)grvClamp((int)bpm, 0, 255);
    if (memcmp(&was, &ps, sizeof ps)) psTouched();
}

// ---- the screens
static uint8_t* psShotAt(int i) { return psShot + i * 8192; }
static void psShotDefault(int i, int k) {        // its picture of the flash
    if (!psShot) return;
    uint8_t* o = psShotAt(i); const PsKind& K = kPsKind[k]; int at = 0;
    for (int p = 0; p < K.shotN && at < 16384; p++) {
        const uint8_t c = K.shot[p] & 15; int n = K.shot[p] >> 4;
        if (!n && ++p < K.shotN) n = K.shot[p] + 16;
        for (; n > 0 && at < 16384; n--, at++) o[at >> 1] = (at & 1) ? (uint8_t)((o[at >> 1] & 0x0F) | (c << 4)) : (uint8_t)((o[at >> 1] & 0xF0) | c);
    }
    psShotKind[i] = (uint8_t)k; psShotLive[i] = false; psShotGen = psShotGen + 1;
}
static void psShotsFit() { for (int i = 0; i < 4; i++) if (psShotKind[i] != ps.slot[ps.cur][i]) psShotDefault(i, ps.slot[ps.cur][i]); }
static void psCapture() {                        // the display task, a frame complete: a track's screen kept (every 1.2 s)
    static uint32_t at = 0;
    if (!g_psOn || !psShot || menuOpen || s_overlay != OVERLAY_NONE || fm1ClearAsk || pjIsOpen() || millis() - psInAt < 900 || millis() - at < 1200) return;
    const int i = psSlotOf(psKindShown());
    if (i < 0 || psShotKind[i] != ps.slot[ps.cur][i]) return;
    at = millis();
    const uint8_t* b = oled.getBufferPtr(); uint8_t* o = psShotAt(i);
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x += 2) {
        const uint8_t bit = (uint8_t)(1 << (y & 7)); const uint8_t* c = b + (y / 8) * 128 + x;
        o[(y * 128 + x) >> 1] = (uint8_t)((colPixel(x, y, (c[0] & bit) != 0) & 15) | (colPixel(x + 1, y, (c[1] & bit) != 0) << 4));
    }
    psShotLive[i] = true; psShotGen = psShotGen + 1;
}
// The carousel into the photo layer: screens of 96 x 96 (4 pixels -> 3, averaged), 104 apart, the neighbours dimmed
#define PS_CY 13
static void psCompose(float pos) {
    if (!psShot || !s_phBuf) return;
    // (the PSRAM is slow: the source's rows are copied, each line is made in internal RAM and written whole)
    static uint16_t line[128]; static uint8_t two[2][64];
    for (int y = 0; y < 96; y++) memset(s_phBuf + (PS_CY + y) * 128, 0, 256);
    static const uint8_t kA[3] = {0, 1, 2}, kW[3] = {3, 2, 1};                                    // dst 0: 3/4 s0 + 1/4 s1, 1: half s1 + half s2, 2: 1/4 s2 + 3/4 s3
    uint8_t pal[16][3]; for (int c = 0; c < 16; c++) { pal[c][0] = (uint8_t)(g_grvPal[c] >> 16); pal[c][1] = (uint8_t)(g_grvPal[c] >> 8); pal[c][2] = (uint8_t)g_grvPal[c]; }
    for (int k = -1; k <= 1; k++) {
        const int at = (int)lroundf(pos) + k, i = ((at % 4) + 4) % 4, x0 = 16 + (int)lroundf(((float)at - pos) * 104.0f);
        if (x0 <= -96 || x0 >= 128) continue;
        const bool mid = x0 > -36 && x0 < 68;
        const uint8_t* s = psShotAt(i);
        const uint32_t ac = g_grvPal[modeAccent((AppMode)kPsKind[psShotKind[i] < PK_N ? psShotKind[i] : 0].mode) & 15];
        const uint16_t edge = (uint16_t)(((ac >> 8) & 0xF800) | ((ac >> 5) & 0x07E0) | ((ac >> 3) & 0x1F));
        auto px = [&](int x, int q) -> const uint8_t* { return pal[(two[q][x >> 1] >> ((x & 1) * 4)) & 15]; };
        const int xa = std::max(0, -x0), xb = std::min(96, 128 - x0);
        for (int y = 0; y < 96; y++) {
            const int sy = y / 3 * 4 + kA[y % 3], wy = kW[y % 3];
            memcpy(two[0], s + sy * 64, 64); memcpy(two[1], s + (sy + 1) * 64, 64);
            uint16_t* o = line;
            for (int x = xa; x < xb; x++) {
                if (y == 0 || y == 95 || x == 0 || x == 95) { o[x0 + x] = mid ? edge : (uint16_t)((edge >> 1) & 0x7BEF); continue; }
                const int sx = x / 3 * 4 + kA[x % 3], wx = kW[x % 3];
                const uint8_t *a = px(sx, 0), *b = px(sx + 1, 0), *c = px(sx, 1), *d = px(sx + 1, 1);
                if (a == b && a == c && a == d) {                                                  // (a flat patch: most of a screen)
                    if (a == pal[0]) { o[x0 + x] = 0; continue; }
                }
                int v[3];
                for (int q = 0; q < 3; q++) {
                    v[q] = ((a[q] * wx + b[q] * (4 - wx)) * wy + (c[q] * wx + d[q] * (4 - wx)) * (4 - wy)) >> 4;
                    v[q] = mid ? std::min(255, v[q] * 5 / 4) : v[q] * 2 / 5;
                }
                o[x0 + x] = (uint16_t)(((v[0] & 0xF8) << 8) | ((v[1] & 0xFC) << 3) | (v[2] >> 3));
            }
            memcpy(s_phBuf + (PS_CY + y) * 128 + x0 + xa, line + x0 + xa, (size_t)(xb - xa) * 2);
        }
    }
}

// ---- moves
static void psTrack(int d) { if (psEdit < 0) { psTrk = (uint8_t)((psTrk + d + 40) & 3); psPos -= d > 0 && psTrk == 0 ? 4.0f : d < 0 && psTrk == 3 ? -4.0f : 0.0f; } }
static void psOpen() {
    if (psEdit >= 0) return;
    psRemember();
    const PsKind& K = kPsKind[ps.slot[ps.cur][psTrk]];
    psMute &= (uint8_t)~(1 << psTrk);            // (a track opened is a track wanted)
    gestDrillReturn = true;                      // (switchMode(): nothing that sounds is cut)
    dispatchMenuItem(K.item);
}
static void psProject(int p) {
    if (psEdit >= 0) return;
    p &= 7;
    if (p != ps.cur) {
        psRemember();
        ps.cur = (uint8_t)p; psMute = 0; psTouched();
        for (int i = 0; i < 4; i++) if (ps.pat[p][i] != 255) psPatGo(ps.slot[p][i], ps.pat[p][i]);
        psShotsFit();
        if (!drum2Playing) { psAct = ps.cur; if (ps.bpm[p] >= 40) bpm = ps.bpm[p]; }
    }
    char b[12]; snprintf(b, sizeof b, "%d/%d", p + 1, PS_PROJ); potPopupShow("PROJET", b);
}
static void psStep() {                           // the shared step block, before the tracks: a bar's start, the project picked takes over
    if (drum2Step != 0 || psAct == ps.cur) return;
    psAct = ps.cur;
    if (g_psOn && ps.bpm[psAct] >= 40) bpm = ps.bpm[psAct];
}
static void psEditMove(int d) {                  // the next mode no other track has
    const int from = psEdit;
    for (int n = 0; n < PK_N; n++) {
        psEdit = (int8_t)(((psEdit + d) % PK_N + PK_N) % PK_N);
        const int at = psSlotOf(psEdit);
        if (at < 0 || at == psTrk) break;
    }
    if (psEdit != from) psShotDefault(psTrk, psEdit);
}
static void psEditEnd(bool ok) {
    if (psEdit < 0) return;
    if (ok && ps.slot[ps.cur][psTrk] != psEdit) { ps.slot[ps.cur][psTrk] = (uint8_t)psEdit; ps.pat[ps.cur][psTrk] = 255; psTouched(); }
    psEdit = -1; psShotsFit();
}
static void psMuteFlip(int i) { psMute ^= (uint8_t)(1 << i); }
static void psLeave() {
    if (!g_psOn) return;
    psEditEnd(false); psRemember();
    if (drum2Playing) seqTransportToggle(true);
    for (int k = 0; k < PK_N; k++) psPatGo(k, psOutPat[k]);
    if (psOutBpm >= 40) bpm = psOutBpm;
    g_psOn = false; psMute = 0;
}
// A mode opened from the menu (dispatchMenuItem()): heard outside from now on
static void psMenuPicked(uint8_t item) {
    if (g_psOn) return;
    for (int k = 0; k < PK_N; k++) if (kPsKind[k].item == item) psMain |= (uint16_t)(1u << k);
    if (item == MENU_GENE) psMain |= (1u << PK_FM1) | (1u << PK_DX7) | (1u << PK_DRUMS);
    if (item == MENU_GEST) psMain |= (1u << PK_FM1) | (1u << PK_DX7) | (1u << PK_DRUMS) | (1u << PK_SAMPS);
}
static void psQuit() {                           // F4: the whole menu
    psLeave();
    menuOpen = true; menuRow = 0; menuCol = 0; menuOnTabBar = true; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
}
// The menu opened from another mode while PISTES is on: here instead (loop(), before anything draws)
static void psMenuCatch() {
    static bool was = false;
    if (menuOpen && !was && g_psOn && currentMode != MODE_TRACKS) { menuOpen = false; gestDrillDown = false; gestDrillReturn = true; switchMode(MODE_TRACKS); }
    was = menuOpen;
}

static CtrlLabels psLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "OUVRIR", "FX", "SORTIR"};
    return {"-", "PISTE 1", "PISTE 2", "PISTE 3", "PISTE 4", "PLAY", "OUVRIR", "FX", "SORTIR"};
}
static void psEnter(uint8_t prev) {
    psInit();
    if (!psShot) { psShot = (uint8_t*)smpBigAlloc(4 * 8192); if (psShot) memset(psShot, 0, 4 * 8192); }
    if (!s_phBuf) { s_phBuf = (uint16_t*)smpBigAlloc(128 * 160 * 2); if (s_phBuf) memset(s_phBuf, 0, 128 * 160 * 2); }   // (MEDIA's picture: one buffer for both)
    const bool fresh = !g_psOn;
    if (fresh) {                                 // from outside: its patterns and BPM put aside, the project's set
        if (!psUsed) for (int k = 0; k < PK_N; k++) if (kPsKind[k].mode == prev && (prev != MODE_FELUCA || kPsKind[k].ed == fmEd)) psMain |= (uint16_t)(1u << k);
        for (int k = 0; k < PK_N; k++) psOutPat[k] = (uint8_t)psPatOf(k);
        psOutBpm = (uint8_t)grvClamp((int)bpm, 0, 255);
        g_psOn = psUsed = true; psAct = ps.cur; psMute = 0;
        for (int i = 0; i < 4; i++) if (ps.pat[ps.cur][i] != 255) psPatGo(ps.slot[ps.cur][i], ps.pat[ps.cur][i]);
        if (ps.bpm[ps.cur] >= 40) bpm = ps.bpm[ps.cur];
    }
    for (int i = 0; i < 4; i++) { const PsKind& K = kPsKind[ps.slot[ps.cur][i]]; if (K.mode == prev && (prev != MODE_FELUCA || K.ed == fmEd)) psTrk = (uint8_t)i; }
    psRemember();
    psEdit = -1; psAsk = -1; psPos = psTrk; psPosMs = millis();
    psShotsFit(); psShotGen = psShotGen + 1; psFresh = true;
}
static void psExit(uint8_t) { psEditEnd(false); colPhotoShow(nullptr, 0); }
static void psButton(uint8_t btn, bool pressed) {
    if (!pressed) return;
    if (btn == 1) { if (psEdit >= 0) psEditEnd(true); else psAsk = 16; }   // (psTick() opens it: the button's release must not reach the mode opened)
    else if (btn == 2) { const OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0; if (old != OVERLAY_FX) s_overlay = OVERLAY_FX; }
    else if (btn == 3) { if (psEdit >= 0) psEditEnd(false); else psAsk = 17; }
}
static void psKey(uint8_t row, uint8_t col, bool pressed) {
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    psAsk = (int8_t)((KBD_COLS - 1 - col) + (3 - row) * 4);   // (0..3: the top row)
}
static int psBusOf(int i) { static const uint8_t kB[PK_N] = {MIX_FM1, MIX_FM2, MIX_RACK, MIX_303, MIX_SYNTH, MIX_DRUMS, MIX_DRUMS, MIX_DRUMS, MIX_DRUMS, MIX_DRUMS, MIX_SIREN, MIX_SAMPLES, MIX_SAMPLES}; return kB[ps.slot[ps.cur][i]]; }
static bool psPotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3) return false;
    const int b = psBusOf(i);
    if (mixDb[b] <= kMixDbMin + 0.01f) snprintf(out, n, "OFF"); else snprintf(out, n, "%+.1fdB", mixDb[b]);
    if (norm) *norm = (mixDb[b] - kMixDbMin) / (kMixDbMax - kMixDbMin);
    return true;
}
static void psPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) >= 0.0005f) mixGainApply(psBusOf(k), d * (kMixDbMax - kMixDbMin) / kMixDbPerTurn);
    }
}
static void psTick() {                           // the mode shown
    if (psAsk >= 0) {
        const int a = psAsk; psAsk = -1;
        if (a == 16) { psOpen(); return; }
        if (a == 17) { psQuit(); return; }
        if (psEdit >= 0) psEditEnd(false);
        else if (a < 4) { psTrk = (uint8_t)a; psOpen(); return; }
        else if (a < 8) psMuteFlip(a - 4);
        else psProject(a - 8);
    }
    if (menuOpen || s_overlay != OVERLAY_NONE) return;
    const float jx = grvClamp(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = grvClamp(cachedJoyY / 64.0f, -1.0f, 1.0f);
    const bool xDom = fabsf(jx) >= fabsf(jy);
    const int dx = seJoyRep(0, xDom ? jx : 0.0f), dy = seJoyRep(1, xDom ? 0.0f : jy);
    if (dx) { if (psEdit >= 0) psEditMove(dx); else psTrack(dx); }
    if (dy) {
        if (psEdit >= 0) psEditMove(dy);
        else {
            const int k = ps.slot[ps.cur][psTrk], n = psPats(k), p = (psPatOf(k) + dy + n) % n;
            psPatGo(k, p);
            char b[12]; snprintf(b, sizeof b, "%d/%d", p + 1, n); potPopupShow("MOTIF", b);
        }
    }
}
static void psLoopTick() {                       // loop(), every mode
    static uint8_t gated = 0, wasMode = 255, wasEd = 255;
    if (wasMode != currentMode || wasEd != fmEd) { wasMode = currentMode; wasEd = fmEd; psInAt = millis(); }
    if (g_psOn && !drum2Playing && psAct != ps.cur) { psAct = ps.cur; if (ps.bpm[psAct] >= 40) bpm = ps.bpm[psAct]; }
    const uint8_t g = psUsed ? psUnitsGated() : 0;
    for (int u = 0; u < FRZ_UNITS; u++) if ((g & ~gated) >> u & 1) frzSilence(u);   // just left out: what its sequencer holds ends
    gated = g;
#if defined(GRVEP_HW_TEST) && !defined(SIMULATOR)
    if (hwTestSession()) psDirty = false;        // (the USB test bridge: the owner's projects are not written)
#endif
    if (psDirty && millis() - psDirtyAt > 2000) {
        psDirty = false;
        Preferences prefs; if (prefs.begin("grvep", false)) { prefs.putBytes("tracks", &ps, sizeof ps); prefs.end(); }
    }
}
static bool psEnc(int eb) { if (!eb) return false; if (psEdit >= 0) psEditMove(eb > 0 ? 1 : -1); else psTrack(eb > 0 ? 1 : -1); return true; }
static void psPushB() { if (psEdit >= 0) psEditEnd(true); else psOpen(); }
static bool psModeBtn(int i, char* lbl, size_t n, bool act) {
    const bool ed = psEdit >= 0;
    if (i == 0) { if (act) { if (ed) psEditMove(1); else psProject(ps.cur + 1); } snprintf(lbl, n, ed ? "SUIV" : "PROJET"); return true; }
    if (i == 1) { if (act) { if (ed) psEditEnd(true); else psEdit = (int8_t)ps.slot[ps.cur][psTrk]; } snprintf(lbl, n, ed ? "OK" : "CHANGER"); return true; }
    if (act) { if (ed) psEditEnd(false); else psMuteFlip(psTrk); }
    snprintf(lbl, n, ed ? "ANNULER" : (psMute >> psTrk & 1) ? "REMETTRE" : "MUTE");
    return true;
}
static void psDraw(char* buf, size_t bufN) {
    const uint32_t now = millis();
    { const float dt = (float)std::min<uint32_t>(200, now - psPosMs); psPosMs = now; psPos += ((float)psTrk - psPos) * (1.0f - expf(-dt / 70.0f)); if (fabsf((float)psTrk - psPos) < 0.01f) psPos = psTrk; }
    static float was = -9; static uint32_t wasGen = 0, wasPal = 0; static uint32_t gen = 0;
    // (the frame drawn by switchMode() itself shows the picture of the last time: the sequencer's step may be waiting)
    if (psFresh) psFresh = false;
    else if (was != psPos || wasGen != psShotGen || wasPal != g_grvThemeGen) { was = psPos; wasGen = psShotGen; wasPal = g_grvThemeGen; psCompose(psPos); gen++; }
    if (s_phBuf && psShot) colPhotoShow(s_phBuf, 0x50000000u + gen);
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "PROJET %d", ps.cur + 1); oled.drawStr(0, 7, buf);
    if (psAct != ps.cur) snprintf(buf, bufN, "A LA MESURE");
    else if (psEdit >= 0) snprintf(buf, bufN, "PISTE %d: %s ?", psTrk + 1, psName(psEdit));
    else snprintf(buf, bufN, "PISTE %d: %s", psTrk + 1, psName(ps.slot[ps.cur][psTrk]));
    oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    oled.drawHLine(0, 9, 128);
    // the 4 tracks: number and name, the pattern, the level
    oled.setFont(u8g2_font_4x6_tf);
    for (int i = 0; i < 4; i++) {
        const int x = i * 32, k = i == psTrk && psEdit >= 0 ? psEdit : ps.slot[ps.cur][i], b = psBusOf(i); const bool mute = psMute >> i & 1, sel = i == psTrk;
        const uint8_t ac = modeAccent((AppMode)kPsKind[k].mode);
        colRect(x, 111, 32, 8, sel ? GC_BLACK : ac, sel ? ac : GC_BLACK);
        colRect(x, 119, 32, 9, mute ? GC_RED : GC_POT(i), GC_BLACK);
        const char* nm = psName(k);
        oled.drawStr(x + (32 - oled.getStrWidth(nm)) / 2, 118, nm);
        if (mute) { oled.drawStr(x + 8, 126, "MUTE"); continue; }
        snprintf(buf, bufN, "%d", psPatOf(k) + 1); oled.drawStr(x + 2, 126, buf);
        const int w = (int)lroundf((mixDb[b] - kMixDbMin) / (kMixDbMax - kMixDbMin) * 21.0f), mt = (int)lroundf((mixMeter[b] - kMixMeterFloor) / -kMixMeterFloor * 21.0f);
        oled.drawFrame(x + 8, 121, 23, 4); oled.drawVLine(x + 8 + grvClamp(w, 0, 22), 120, 6);
        if (mt > 0) oled.drawHLine(x + 9, 122, grvClamp(mt, 0, 21)), oled.drawHLine(x + 9, 123, grvClamp(mt, 0, 21));
    }
}
static void psLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        if (idx < 0 || idx >= KBD_GRID_IDX) continue;
        const int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        if (c < KBD_COLS - 4) { leds[li] = CRGB::Black; continue; }
        const int x = KBD_COLS - 1 - c, y = 3 - r;                                                // (y 0: the top row)
        uint32_t rgb; int v;
        if (y == 0) { rgb = kGrvPalette[modeAccent((AppMode)kPsKind[ps.slot[ps.cur][x]].mode) & 15]; v = x == psTrk ? 255 : 70; }
        else if (y == 1) { rgb = psMute >> x & 1 ? 0xFF0000 : 0x00FF00; v = 70; }
        else { const int p = (y - 2) * 4 + x; rgb = 0xFFFFFF; v = p == ps.cur ? 255 : 18; }
        leds[li] = CRGB((uint8_t)((rgb & 255) * v / 255), (uint8_t)((rgb >> 16) * v / 255), (uint8_t)((rgb >> 8 & 255) * v / 255));   // (b, r, g: as the strips show it)
    }
}
// The runner / bridge: 0 on, 1 the project (1-based), 2 the track (1-based), 3 its kind (PK_*), 4 the kinds silent (a bit each), 5 its
// screen captured, 6 the mode proposed (-1), 7 the project heard, 8 the mutes, 9 its pattern (1-based)
int simtTracks(int what) {
    psInit();
    const int k = ps.slot[ps.cur][psTrk];
    switch (what) {
        case 0: return g_psOn; case 1: return ps.cur + 1; case 2: return psTrk + 1; case 3: return k;
        case 4: { int m = 0; for (int i = 0; i < PK_N; i++) if (psGated(kPsKind[i].mode, kPsKind[i].ed)) m |= 1 << i; return m; }
        case 5: return psShotLive[psTrk]; case 6: return psEdit; case 7: return psAct + 1; case 8: return psMute; default: return psPatOf(k) + 1;
    }
}
#else   // the first board: not offered (no colour screen, no encoder)
struct PsMem { uint8_t ver; };
static PsMem ps = {};
static bool psGated(uint8_t, uint8_t) { return false; }
static void psStep() {}
static void psLoopTick() {}
static void psMenuCatch() {}
static void psLeave() {}
static void psMenuPicked(uint8_t) {}
static bool psPotLive(int, char*, size_t, float*) { return false; }
static CtrlLabels psLabels() { return {"-", "-", "-", "-", "-", "-", "-", "-", "-"}; }
static void psEnter(uint8_t) {}
static void psExit(uint8_t) {}
static void psButton(uint8_t, bool) {}
static void psKey(uint8_t, uint8_t, bool) {}
static void psPots() {}
static void psTick() {}
static void psDraw(char*, size_t) {}
static void psLeds() {}
int simtTracks(int) { return 0; }
#endif

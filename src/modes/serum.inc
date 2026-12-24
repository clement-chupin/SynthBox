// ==================== MODE_SERUM ("SERUM") — a 4-operator wavetable FM synth for techno (2026-12-22) ====================
// The owner: "inspire toi des firmware custom de m wave fm1 afin de me faire un mode serum, afin d'avoir un synthé accédant à des sons
// modulaires FM techno" (picked: a new FM engine). The sound: src/serum_dsp.inc (4 operators on 8 wavetables, 8 algorithms, a filter,
// 2 envelopes, 2 LFOs, a matrix of 8 routes); its 44 values: src/serum_params.h. This file: the presets, the pages (11 of 4 = K1-K4),
// the screen, the controls. The sequencer is RACK's (src/modes/rack_seq.inc compiled again in namespace serseq, main.cpp).
// HWV2: F1 PLAY, F2 REC (held + JY: the length; twice: BEAT), F3 FX (twice: GAMME), F4 the octave (twice: ARPEGE); B1 / B2 the previous /
// next pattern, B3 the next page; encoder B turned = the preset, pushed = "SUPPRIMER PAT" (fm1ClearSi 16), turned while pushed = the page;
// the joystick: X bends +-2 semitones, Y up = more FM (the "wheel"), Y down = the filter closed a little.

#include "../serum_params.h"
#include "../serum_tables.h"   // (the screen draws operator 1's wave; a second copy of the tables in the flash, 8 KB)

// ---- the presets ----
struct SePv { uint8_t p; float v; };
struct SePreset { const char* name; uint8_t cat; SePv pv[18]; };
#define SE_N(i, n) seEnumNorm((i), (n))
#define SE_W(t) ((float)(t) / 7.0f)            // a wavetable: 0 SINE 1 TRI 2 SAW 3 SQUARE 4 PULSE 5 ORGAN 6 VOX 7 METAL
#define SE_R(i) SE_N((i), SE_RATIOS)          // a ratio's index in kSeRatio (3 = x1, 6 = x2, 8 = x2.76, 9 = x3)
#define SE_ALG(a) SE_N((a), SE_ALGOS)
#define SE_LR(i) SE_N((i), SE_LFO_RATES)      // 0 8 BARS .. 8 1/32 (on the tempo), 9 0.1 Hz .. 15 16 Hz
#define SE_LS(i) SE_N((i), SE_LFO_SHAPES)     // 0 SIN 1 TRI 2 DENT 3 CARRE 4 HASARD 5 LISSE
#define SE_FT(i) SE_N((i), SE_FTYPES)         // 0 LP 1 BP 2 HP 3 OFF
#define SE_END {255, 0}
static const char* const kSeCat[5] = {"BASS", "LEAD", "STAB", "PAD", "FX"};
static const SePreset kSePresets[] = {
    // BASS
    {"ACID FM", 0, {{SE_MONO, 1}, {SE_GLIDE, .3f}, {SE_FM, .25f}, {SE_E2FM, .82f}, {SE_D2, .35f}, {SE_CUT, .42f}, {SE_RESO, .72f}, {SE_FENV, .82f},
                    {SE_D1, .4f}, {SE_S1, .6f}, {SE_WT1, SE_W(2)}, {SE_DRIVE, .4f}, {SE_DETUNE, 0}, SE_END}},
    {"SUB TECHNO", 0, {{SE_MONO, 1}, {SE_FM, .12f}, {SE_E2FM, .68f}, {SE_D2, .15f}, {SE_LVL2, .5f}, {SE_CUT, .5f}, {SE_RESO, .1f}, {SE_D1, .5f},
                       {SE_S1, .9f}, {SE_DETUNE, 0}, {SE_LEVEL, .8f}, SE_END}},
    {"REESE FM", 0, {{SE_MONO, 1}, {SE_ALGO, SE_ALG(4)}, {SE_FM, .22f}, {SE_WT1, SE_W(2)}, {SE_WT2, SE_W(2)}, {SE_WT3, SE_W(2)}, {SE_DETUNE, .8f},
                     {SE_RAT3, SE_R(3)}, {SE_CUT, .52f}, {SE_L2CUT, .66f}, {SE_L2RATE, SE_LR(2)}, {SE_L2SHAPE, SE_LS(1)}, {SE_S1, 1}, {SE_R1, .25f}, SE_END}},
    {"RUBBER", 0, {{SE_MONO, 1}, {SE_ALGO, SE_ALG(1)}, {SE_RAT2, SE_R(4)}, {SE_FM, .38f}, {SE_E2FM, .76f}, {SE_D2, .22f}, {SE_D1, .3f}, {SE_S1, .5f},
                   {SE_R1, .2f}, {SE_CUT, .6f}, {SE_DETUNE, 0}, SE_END}},
    {"WOBBLE", 0, {{SE_MONO, 1}, {SE_FM, .2f}, {SE_L1FM, .9f}, {SE_L1RATE, SE_LR(7)}, {SE_L1SHAPE, SE_LS(0)}, {SE_CUT, .45f}, {SE_RESO, .45f},
                   {SE_L2CUT, .85f}, {SE_L2RATE, SE_LR(6)}, {SE_L2SHAPE, SE_LS(1)}, {SE_WT2, SE_W(3)}, {SE_S1, 1}, {SE_DETUNE, .1f}, SE_END}},
    {"FM DONK", 0, {{SE_ALGO, SE_ALG(0)}, {SE_RAT2, SE_R(9)}, {SE_FM, .3f}, {SE_E2FM, .85f}, {SE_D2, .12f}, {SE_D1, .28f}, {SE_S1, 0}, {SE_R1, .2f},
                    {SE_CUT, .62f}, {SE_DETUNE, 0}, {SE_LEVEL, .8f}, SE_END}},
    // LEAD
    {"METAL LEAD", 1, {{SE_MONO, 1}, {SE_GLIDE, .2f}, {SE_RAT2, SE_R(8)}, {SE_FM, .42f}, {SE_WT4, SE_W(7)}, {SE_FB, .4f}, {SE_CUT, .8f},
                       {SE_L1PIT, .53f}, {SE_L1RATE, SE_LR(13)}, {SE_A1, .1f}, {SE_S1, .9f}, SE_END}},
    {"SCREAM", 1, {{SE_MONO, 1}, {SE_FB, .9f}, {SE_FM, .55f}, {SE_DRIVE, .7f}, {SE_FTYPE, SE_FT(1)}, {SE_RESO, .5f}, {SE_CUT, .6f},
                   {SE_L2CUT, .7f}, {SE_L2RATE, SE_LR(6)}, {SE_S1, 1}, {SE_LEVEL, .6f}, SE_END}},
    {"SYNC SWEEP", 1, {{SE_MONO, 1}, {SE_GLIDE, .15f}, {SE_ALGO, SE_ALG(0)}, {SE_RAT2, SE_R(12)}, {SE_WT1, SE_W(2)}, {SE_WT2, SE_W(2)}, {SE_FM, .2f},
                       {SE_E2FM, .9f}, {SE_A2, .1f}, {SE_D2, .6f}, {SE_S2, .2f}, {SE_CUT, .75f}, {SE_S1, .9f}, SE_END}},
    {"DIGI VOX", 1, {{SE_WT1, SE_W(6)}, {SE_E2WT, .2f}, {SE_A2, .3f}, {SE_D2, .55f}, {SE_FM, .18f}, {SE_RAT2, SE_R(6)}, {SE_L1WT, .7f},
                     {SE_L1RATE, SE_LR(11)}, {SE_CUT, .78f}, {SE_A1, .05f}, {SE_S1, .85f}, {SE_R1, .35f}, SE_END}},
    {"HOOVER", 1, {{SE_MONO, 1}, {SE_GLIDE, .35f}, {SE_ALGO, SE_ALG(4)}, {SE_WT1, SE_W(2)}, {SE_WT2, SE_W(2)}, {SE_WT3, SE_W(4)}, {SE_DETUNE, 1},
                   {SE_RAT4, SE_R(1)}, {SE_FM, .3f}, {SE_L1PIT, .54f}, {SE_L1RATE, SE_LR(12)}, {SE_CUT, .7f}, {SE_S1, 1}, {SE_R1, .4f}, SE_END}},
    // STAB
    {"DUB CHORD", 2, {{SE_ALGO, SE_ALG(4)}, {SE_FM, .28f}, {SE_E2FM, .72f}, {SE_D2, .22f}, {SE_D1, .3f}, {SE_S1, 0}, {SE_R1, .38f}, {SE_CUT, .52f},
                      {SE_RESO, .3f}, {SE_FENV, .7f}, {SE_WT1, SE_W(3)}, {SE_DETUNE, .4f}, SE_END}},
    {"RAVE ORGAN", 2, {{SE_ALGO, SE_ALG(7)}, {SE_WT1, SE_W(5)}, {SE_WT2, SE_W(5)}, {SE_RAT2, SE_R(6)}, {SE_RAT3, SE_R(9)}, {SE_RAT4, SE_R(11)},
                       {SE_LVL2, .6f}, {SE_LVL3, .4f}, {SE_LVL4, .3f}, {SE_D1, .32f}, {SE_S1, .2f}, {SE_R1, .3f}, {SE_DETUNE, .6f}, {SE_CUT, .72f}, SE_END}},
    {"PERC STAB", 2, {{SE_RAT2, SE_R(9)}, {SE_FM, .48f}, {SE_E2FM, .9f}, {SE_D2, .1f}, {SE_D1, .3f}, {SE_S1, 0}, {SE_R1, .25f}, {SE_CUT, .7f},
                      {SE_WT2, SE_W(1)}, {SE_LEVEL, 1}, SE_END}},
    {"MINIMAL BLIP", 2, {{SE_ALGO, SE_ALG(2)}, {SE_RAT2, SE_R(11)}, {SE_RAT3, SE_R(14)}, {SE_FM, .35f}, {SE_E2FM, .8f}, {SE_D2, .08f}, {SE_D1, .25f},
                         {SE_S1, 0}, {SE_R1, .18f}, {SE_FTYPE, SE_FT(1)}, {SE_CUT, .66f}, {SE_RESO, .4f}, {SE_LEVEL, 1}, SE_END}},
    {"CHORD FOLD", 2, {{SE_ALGO, SE_ALG(3)}, {SE_FB, .3f}, {SE_FM, .32f}, {SE_E2FM, .75f}, {SE_D2, .25f}, {SE_WT1, SE_W(3)}, {SE_WT3, SE_W(2)},
                       {SE_D1, .35f}, {SE_S1, .1f}, {SE_R1, .4f}, {SE_DRIVE, .5f}, {SE_CUT, .58f}, {SE_DETUNE, .5f}, SE_END}},
    // PAD
    {"FM PAD", 3, {{SE_ALGO, SE_ALG(3)}, {SE_FM, .2f}, {SE_L1FM, .62f}, {SE_L1RATE, SE_LR(1)}, {SE_A1, .55f}, {SE_D1, .7f}, {SE_S1, .8f}, {SE_R1, .62f},
                   {SE_DETUNE, .55f}, {SE_CUT, .6f}, {SE_WT1, SE_W(1)}, SE_END}},
    {"GLASS", 3, {{SE_ALGO, SE_ALG(2)}, {SE_RAT2, SE_R(15)}, {SE_RAT3, SE_R(9)}, {SE_FM, .24f}, {SE_A1, .4f}, {SE_S1, .7f}, {SE_R1, .66f},
                  {SE_E2FM, .6f}, {SE_A2, .5f}, {SE_D2, .7f}, {SE_CUT, .85f}, {SE_DETUNE, .4f}, SE_END}},
    {"DARK DRONE", 3, {{SE_RAT2, SE_R(1)}, {SE_FM, .42f}, {SE_FB, .25f}, {SE_L2CUT, .8f}, {SE_L2RATE, SE_LR(1)}, {SE_L2SHAPE, SE_LS(5)}, {SE_A1, .6f},
                       {SE_S1, 1}, {SE_R1, .8f}, {SE_CUT, .42f}, {SE_RESO, .45f}, {SE_WT1, SE_W(2)}, {SE_DETUNE, .6f}, SE_END}},
    {"TABLE SWEEP", 3, {{SE_WT1, 0}, {SE_WT2, 0}, {SE_E2WT, .95f}, {SE_A2, .65f}, {SE_D2, .75f}, {SE_S2, .5f}, {SE_R2, .6f}, {SE_FM, .22f},
                        {SE_A1, .45f}, {SE_S1, .9f}, {SE_R1, .6f}, {SE_CUT, .7f}, {SE_DETUNE, .5f}, SE_END}},
    // FX
    {"CLANG", 4, {{SE_ALGO, SE_ALG(2)}, {SE_RAT2, SE_R(17)}, {SE_RAT3, SE_R(8)}, {SE_FM, .68f}, {SE_D1, .5f}, {SE_S1, 0}, {SE_R1, .5f},
                  {SE_WT2, SE_W(7)}, {SE_CUT, .85f}, {SE_LEVEL, .6f}, SE_END}},
    {"BELL", 4, {{SE_RAT2, SE_R(10)}, {SE_FM, .34f}, {SE_E2FM, .7f}, {SE_D2, .6f}, {SE_D1, .72f}, {SE_S1, 0}, {SE_R1, .62f}, {SE_CUT, .9f}, SE_END}},
    {"NOISE HIT", 4, {{SE_FB, .8f}, {SE_FM, .7f}, {SE_RAT4, SE_R(19)}, {SE_D1, .25f}, {SE_S1, 0}, {SE_R1, .2f}, {SE_FTYPE, SE_FT(1)}, {SE_CUT, .62f},
                      {SE_RESO, .3f}, {SE_LEVEL, 1}, SE_END}},
    {"LASER", 4, {{SE_MONO, 1}, {SE_L1PIT, .95f}, {SE_L1RATE, SE_LR(12)}, {SE_L1SHAPE, SE_LS(2)}, {SE_FM, .35f}, {SE_RAT2, SE_R(6)}, {SE_D1, .3f},
                  {SE_S1, 0}, {SE_R1, .2f}, {SE_CUT, .8f}, SE_END}},
    {"S&H BLEEP", 4, {{SE_L1SHAPE, SE_LS(4)}, {SE_L1RATE, SE_LR(7)}, {SE_L1WT, .9f}, {SE_L1FM, .82f}, {SE_FM, .25f}, {SE_D1, .45f}, {SE_S1, .5f},
                      {SE_R1, .2f}, {SE_WT1, SE_W(3)}, {SE_CUT, .7f}, {SE_RESO, .4f}, SE_END}},
};
#define SE_NPRESETS ((int)(sizeof kSePresets / sizeof kSePresets[0]))

// The values every preset starts from
static void seDefault(float* P) {
    static const SePv kDef[] = {
        {SE_FM, .35f}, {SE_TABLE, .5f}, {SE_CUT, .75f}, {SE_RESO, .15f},
        {SE_ALGO, SE_ALG(0)}, {SE_FB, 0}, {SE_RAT2, SE_R(3)}, {SE_RAT3, SE_R(6)},
        {SE_RAT4, SE_R(3)}, {SE_LVL2, .7f}, {SE_LVL3, .5f}, {SE_LVL4, .3f},
        {SE_WT1, 0}, {SE_WT2, 0}, {SE_WT3, 0}, {SE_WT4, 0},
        {SE_FTYPE, SE_FT(0)}, {SE_DRIVE, 0}, {SE_FENV, .5f}, {SE_KEYTRK, .5f},
        {SE_A1, 0}, {SE_D1, .5f}, {SE_S1, .8f}, {SE_R1, .3f},
        {SE_A2, 0}, {SE_D2, .4f}, {SE_S2, 0}, {SE_R2, .3f},
        {SE_L1RATE, SE_LR(5)}, {SE_L1SHAPE, SE_LS(0)}, {SE_L2RATE, SE_LR(4)}, {SE_L2SHAPE, SE_LS(1)},
        {SE_E2FM, .5f}, {SE_E2WT, .5f}, {SE_L1FM, .5f}, {SE_L1WT, .5f},
        {SE_L1PIT, .5f}, {SE_L2CUT, .5f}, {SE_L2FM, .5f}, {SE_VELFM, .5f},
        {SE_MONO, 0}, {SE_GLIDE, 0}, {SE_DETUNE, .2f}, {SE_LEVEL, .7f},
    };
    for (const SePv& d : kDef) P[d.p] = d.v;
}

// ---- the mode's state (saved in projects: sePatch, sePreset) ----
static float   sePatch[SE_NP];
static int16_t sePreset = 0;
static uint8_t sePage = 0;
static bool    seInit = false;
static int     seJoyBendSent = 0;
static std::atomic<uint16_t> seKeyMask{0};   // the note keys held (set on the keys' task)
static bool seJoySound = false;

static void seSend() { audioSerumSetPatch(sePatch); }
static void seLoadPreset(int i) {
    sePreset = (int16_t)((i % SE_NPRESETS + SE_NPRESETS) % SE_NPRESETS);
    seDefault(sePatch);
    for (const SePv& v : kSePresets[sePreset].pv) { if (v.p >= SE_NP) break; sePatch[v.p] = v.v; }
    seSend();
}
static void seEnsureInit() { if (!seInit) { seInit = true; seLoadPreset(0); } }

static const char* const kSePageName[SE_PAGES] = {"SON", "OPERATEURS", "OPERATEURS 2", "TABLES", "FILTRE", "AMPLI", "ENV 2", "LFO",
                                                  "MATRICE A", "MATRICE B", "JEU"};
static const char* const kSeParName[SE_NP] = {
    "FM", "TABLE", "CUTOFF", "RESO",
    "ALGO", "FEEDBK", "RATIO 2", "RATIO 3",
    "RATIO 4", "NIV 2", "NIV 3", "NIV 4",
    "TABLE 1", "TABLE 2", "TABLE 3", "TABLE 4",
    "FILTRE", "DRIVE", "ENV>FILT", "SUIVI",
    "ATTAQUE", "DECAY", "SUSTAIN", "RELACHE",
    "ATTAQUE", "DECAY", "SUSTAIN", "RELACHE",
    "VIT LFO1", "FORME 1", "VIT LFO2", "FORME 2",
    "ENV2>FM", "ENV2>TAB", "LFO1>FM", "LFO1>TAB",
    "LFO1>PIT", "LFO2>CUT", "LFO2>FM", "VEL>FM",
    "JEU", "GLIDE", "DETUNE", "NIVEAU",
};
static const char* const kSeAlgoStr[SE_ALGOS] = {"4>3>2>1", "4+3>2>1", "4>3>1<2", "4>3 + 2>1", "4>1,2,3", "4>3>2 + 1", "4>1 + 2 + 3", "1+2+3+4"};
static const char* const kSeWtShort[SE_WT_COUNT] = {"SIN", "TRI", "SAW", "SQR", "PULS", "ORG", "VOX", "MTL"};
static const char* const kSeFtName[SE_FTYPES] = {"LP", "BP", "HP", "OFF"};
static const char* const kSeLfoShape[SE_LFO_SHAPES] = {"SIN", "TRI", "DENT", "CARRE", "HASARD", "LISSE"};
static const char* const kSeLfoRateName[SE_LFO_RATES] = {"8 MES", "4 MES", "2 MES", "1 MES", "1/2", "1/4", "1/8", "1/16", "1/32",
                                                        "0.1HZ", "0.3HZ", "1HZ", "2HZ", "4HZ", "8HZ", "16HZ"};
// How many values a parameter has (0: continuous)
static int seEnumN(int p) {
    switch (p) {
        case SE_ALGO: return SE_ALGOS;
        case SE_RAT2: case SE_RAT3: case SE_RAT4: return SE_RATIOS;
        case SE_FTYPE: return SE_FTYPES;
        case SE_L1RATE: case SE_L2RATE: return SE_LFO_RATES;
        case SE_L1SHAPE: case SE_L2SHAPE: return SE_LFO_SHAPES;
        case SE_MONO: return 2;
        default: return 0;
    }
}
static bool seBipolar(int p) { return (p >= SE_E2FM && p <= SE_VELFM) || p == SE_TABLE || p == SE_FENV; }
static void seFmtTime(char* o, size_t n, float s) { if (s < 1.0f) snprintf(o, n, "%dMS", (int)lroundf(s * 1000.0f)); else snprintf(o, n, "%.1fS", s); }
static void seFmt(int p, char* o, size_t n) {
    const float v = sePatch[p];
    const auto tm = [](float x, float lo, float hi) { return lo * powf(hi / lo, x); };
    switch (p) {
        case SE_ALGO: snprintf(o, n, "%d %s", seEnumOf(v, SE_ALGOS) + 1, kSeAlgoStr[seEnumOf(v, SE_ALGOS)]); return;
        case SE_RAT2: case SE_RAT3: case SE_RAT4: snprintf(o, n, "x%g", (double)kSeRatio[seEnumOf(v, SE_RATIOS)]); return;
        case SE_WT1: case SE_WT2: case SE_WT3: case SE_WT4: {
            const float pos = v * 7.0f; const int t = (int)lroundf(pos);
            snprintf(o, n, "%s%s", kSeWtShort[t], fabsf(pos - t) > 0.05f ? (pos > t ? "+" : "-") : ""); return;
        }
        case SE_CUT: { const float hz = 30.0f * exp2f(v * 9.2f); if (hz < 1000) snprintf(o, n, "%dHZ", (int)hz); else snprintf(o, n, "%.1fK", hz / 1000.0f); return; }
        case SE_FTYPE: snprintf(o, n, "%s", kSeFtName[seEnumOf(v, SE_FTYPES)]); return;
        case SE_A1: case SE_A2: seFmtTime(o, n, tm(v, 0.0005f, 4.0f)); return;
        case SE_D1: case SE_D2: seFmtTime(o, n, tm(v, 0.005f, 6.0f)); return;
        case SE_R1: case SE_R2: seFmtTime(o, n, tm(v, 0.005f, 8.0f)); return;
        case SE_L1RATE: case SE_L2RATE: snprintf(o, n, "%s", kSeLfoRateName[seEnumOf(v, SE_LFO_RATES)]); return;
        case SE_L1SHAPE: case SE_L2SHAPE: snprintf(o, n, "%s", kSeLfoShape[seEnumOf(v, SE_LFO_SHAPES)]); return;
        case SE_MONO: snprintf(o, n, "%s", v >= 0.5f ? "MONO" : "POLY"); return;
        case SE_GLIDE: if (v <= 0.01f) snprintf(o, n, "OFF"); else seFmtTime(o, n, tm(v, 0.005f, 0.6f)); return;
        default: break;
    }
    if (seBipolar(p)) snprintf(o, n, "%+d", (int)lroundf((v - 0.5f) * 200.0f));
    else snprintf(o, n, "%d%%", (int)lroundf(v * 100.0f));
}
static void seSetParam(int p, float v) { sePatch[p] = v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); audioSerumSetParam(p, sePatch[p]); }
static void sePageStep(int d) { sePage = (uint8_t)((sePage + d % SE_PAGES + SE_PAGES) % SE_PAGES); char b[8]; snprintf(b, sizeof b, "%d/%d", sePage + 1, SE_PAGES); potPopupShow(kSePageName[sePage], b); }
static void sePresetStep(int d) {
    seLoadPreset(sePreset + d);
    char b[24]; snprintf(b, sizeof b, "%s %d", kSeCat[kSePresets[sePreset].cat], sePreset + 1);
    potPopupShow(b, kSePresets[sePreset].name);
}

// ---- the hooks ----
static CtrlLabels seLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "REC", "FX", "OCT"};
    const int b = sePage * 4;
    return {"-", kSeParName[b], kSeParName[b + 1], kSeParName[b + 2], kSeParName[b + 3], "PLAY", "REC", "FX", "OCT"};
}
static void seEnter(uint8_t) {
    seEnsureInit();
    seSend();
    serseq::rkEnsure();
}
static void seExit(uint8_t) {
    audioSerumJoy(0.0f, 0.0f); seJoyBendSent = 0; seKeyMask = 0; seJoySound = false;
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++)
        if (activeNotes[r][c]) { seNoteOff(activeNotes[r][c]); activeNotes[r][c] = 0; }
    if (!drum2Playing) audioSerumAllOff();
}
static void sePlay() { seqTransportToggle(true); }
static void seButton(uint8_t btn, bool pressed) {   // the logical buttons (kId): 1 REC (F2), 2 FX (F3), 3 the octave (F4)
    if (!pressed) return;
    if (btn == 1) serseq::rkRecToggle();
    if (btn == 2) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 3) { noteMap.nextOctave(); char ob[8]; snprintf(ob, sizeof ob, "%+d", noteMap.getOctave()); potPopupShow("OCTAVE", ob); }
}
static void seKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task)
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    {   const uint16_t b = (uint16_t)(1u << ((row * KBD_COLS + col) & 15));
        if (pressed) seKeyMask.fetch_or(b); else seKeyMask.fetch_and((uint16_t)~b); }
    if (arpKey(row, col, pressed)) return;   // the arpeggiator (src/arp_menu.inc)
    const uint8_t note = noteMap.getMidiNote(row, col);
    if (pressed && chordOn(currentMode)) {   // GAMME's chords (src/scale_menu.inc)
        uint8_t ch[4];
        const int n = chordKeyOn(row, col, note, 108, ch);
        activeNotes[row][col] = 0;
        for (int i = 0; i < n; i++) serseq::rkRecordPress(row, col, (uint8_t)grvClamp((int)ch[i] - 12 * noteMap.getOctave(), 1, 127), 108);
        seChordRec(row, col, n);
        return;
    }
    if (!pressed && chordKeyHeld(row, col)) { chordKeyOff(row, col); seChordRelease(row, col); return; }
    if (pressed) {
        activeNotes[row][col] = note; seNoteOn(note, 0.85f);
        serseq::rkRecordPress(row, col, (uint8_t)grvClamp((int)note - 12 * noteMap.getOctave(), 1, 127), 108);
    } else {
        if (activeNotes[row][col]) { seNoteOff(activeNotes[row][col]); activeNotes[row][col] = 0; }
        serseq::rkRecordRelease(row, col);
    }
}
static bool sePotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3) return false;
    seEnsureInit();
    const int p = sePage * 4 + i;
    seFmt(p, out, n);
    const int en = seEnumN(p);
    if (en) { potEnum(en); if (norm) *norm = seEnumNorm(seEnumOf(sePatch[p], en), en); }
    else if (norm) *norm = sePatch[p];
    return true;
}
static void sePots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    seEnsureInit();
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        const int p = sePage * 4 + k;
        const int en = seEnumN(p);
        if (en) {
            float& acc = potAcc(3 + k, MODE_SERUM * 4096 + p);
            acc += d * (float)en;
            const int m = (int)acc; acc -= (float)m;
            if (!m) continue;
            seSetParam(p, seEnumNorm(grvClamp(seEnumOf(sePatch[p], en) + m, 0, en - 1), en));
        } else seSetParam(p, sePatch[p] + d);
    }
}
// The joystick (2026-12-22, the owner: "je veux que le joystick facilite la navigation"): no key held, JX = the page, JY = the preset
// (down the next), a step a push, repeated while held; REC stopped: JX the step cursor. A note key held: the sound (JX bend +-2, JY up
// more FM), kept until the stick is back at the centre; in step entry with keys held, JX their notes' length.
static int seJoyRep(int axis, float v) {   // a step a push: 350 ms, then every 160 ms (90 after 1.2 s)
    static bool h[2] = {false, false}; static uint32_t t0[2] = {0, 0}, nx[2] = {0, 0};
    if (fabsf(v) <= 0.6f) { h[axis] = false; return 0; }
    const uint32_t now = millis();
    if (!h[axis]) { h[axis] = true; t0[axis] = now; nx[axis] = now + 350; return v > 0 ? 1 : -1; }
    if ((int32_t)(now - nx[axis]) >= 0) { nx[axis] = now + (now - t0[axis] > 1200 ? 90 : 160); return v > 0 ? 1 : -1; }
    return 0;
}
static void seJoySoundOff() { if (seJoyBendSent) { seJoyBendSent = 0; audioSerumJoy(0.0f, 0.0f); } }
static void seTick() {
    seEnsureInit();
    if (menuOpen) return;
    const float jx = grvClamp(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = grvClamp(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (s_overlay == OVERLAY_FX) return;
    if (seqLenJoy()) return;
    if (serseq::rkStepKeysHeld()) { serseq::rkStepJoy(jx); return; }
    const bool centred = fabsf(jx) < 0.08f && fabsf(jy) < 0.08f;
    if (seKeyMask.load() && !centred) seJoySound = true;
    else if (centred) seJoySound = false;
    if (seJoySound) {
        const float bx = fabsf(jx) < 0.08f ? 0.0f : jx;
        const float up = jy < -0.08f ? -jy : 0.0f;
        const int key = (int)lroundf(bx * 100.0f) * 1000 + (int)lroundf(up * 100.0f);
        if (key != seJoyBendSent) { seJoyBendSent = key; audioSerumJoy(bx * 2.0f, up); }
        return;
    }
    seJoySoundOff();
    if (seKeyMask.load()) return;   // a key held, the stick at the centre: nothing to navigate
    // the dominant axis only (a diagonal push does not move both)
    const bool xDom = fabsf(jx) >= fabsf(jy);
    const int dx = seJoyRep(0, xDom ? jx : 0.0f), dy = seJoyRep(1, xDom ? 0.0f : jy);
    if (dx) {
        if (serseq::rkRec && !drum2Playing && serseq::rkSeq) {   // step entry: the cursor
            const int L = serseq::rkLen();
            serseq::rkCursor = (uint8_t)((serseq::rkCursor + dx + L) % L);
        } else sePageStep(dx);
    }
    if (dy) sePresetStep(dy);
}
// The operator 1's wave at its table position, over w pixels
static void seDrawWave(int x0, int y0, int w, int h) {
    const float pos = grvClamp(sePatch[SE_WT1] * 7.0f + (sePatch[SE_TABLE] - 0.5f) * 14.0f, 0.0f, 7.0f);
    int t0 = (int)pos; if (t0 > 6) t0 = 6;
    const float tf = pos - (float)t0;
    int py = -1;
    for (int x = 0; x < w; x++) {
        const int i = x * SE_WT_N / w;
        const float v = kSeWt[t0][i] + (kSeWt[t0 + 1][i] - kSeWt[t0][i]) * tf;
        const int y = y0 + h / 2 - (int)lroundf(v * (float)(h / 2 - 1));
        if (py >= 0) oled.drawLine(x0 + x - 1, py, x0 + x, y); else oled.drawPixel(x0 + x, y);
        py = y;
    }
}
static void seDraw(char* buf, size_t bufN) {
    seEnsureInit();
    serseq::rkEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    serseq::rkHeader(buf, bufN);
    oled.drawStr(0, 7, buf);
    snprintf(buf, bufN, "%dV", audioSerumSounding());
    oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    if (serseq::rkRec) colRect(0, 0, 128, 8, GC_RED);
    oled.drawHLine(0, 9, 128);
    // the preset
    const SePreset& pr = kSePresets[sePreset];
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "%s %02d", kSeCat[pr.cat], sePreset + 1);
    oled.drawStr(0, 18, buf);
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(40, 20, pr.name);
    colRect(0, 11, 128, 10, GC_ORANGE);
#ifdef GRVEP_HWV2
    // HWV2 (2026-12-22, the owner: "comme pour FM1 et DX7, supprimer l'affichage de bpm afin d'avoir assez de place pour afficher un
    // séquenceur plus complet"): the top compacted to y 81, FM1's piano roll under it down to y 151 (the strip keeps only B1-B3)
    oled.setFont(u8g2_font_4x6_tf);
    const int al = seEnumOf(sePatch[SE_ALGO], SE_ALGOS);
    snprintf(buf, bufN, "ALGO %d", al + 1); oled.drawStr(0, 28, buf);
    snprintf(buf, bufN, "FM %d%%", (int)lroundf(sePatch[SE_FM] * 100.0f)); oled.drawStr(0, 35, buf);
    oled.drawFrame(52, 23, 76, 15);
    seDrawWave(53, 24, 74, 13);
    colRect(52, 23, 76, 15, GC_TEAL);
    oled.drawHLine(0, 39, 128);
    snprintf(buf, bufN, "%d/%d %s", sePage + 1, SE_PAGES, kSePageName[sePage]);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 47, buf);
    oled.setFont(u8g2_font_4x6_tf);
    for (int k = 0; k < 4; k++) {
        const int p = sePage * 4 + k, y = 49 + k * 8;
        snprintf(buf, bufN, GRV_POT_FMT " %s", GRV_POT_NUM(k), kSeParName[p]);
        oled.drawStr(0, y + 6, buf);
        seFmt(p, buf, bufN);
        oled.drawStr(84 - oled.getStrWidth(buf), y + 6, buf);
        const int en = seEnumN(p);
        const float nv = en ? (float)seEnumOf(sePatch[p], en) / (float)(en - 1) : sePatch[p];
        oled.drawFrame(88, y + 1, 40, 6);
        if (seBipolar(p)) { const int c = 108, e = 88 + 1 + (int)lroundf(nv * 37.0f); oled.drawBox(std::min(c, e), y + 2, abs(e - c) + 1, 4); }
        else oled.drawBox(89, y + 2, (int)lroundf(nv * 38.0f), 4);
        colRect(0, y, 128, 8, GC_POT(k));
    }
    // the sequencer: the page of the cursor (stopped) or of the playhead
    {
        SeqRollView v{};
        v.L = serseq::rkLen(); v.poly = RK_POLY; v.cur = serseq::rkStep; v.cursor = serseq::rkCursor;
        v.patIdx = serseq::rkCur; v.queued = serseq::rkQueued; v.oct = 12 * noteMap.getOctave();
        v.playing = drum2Playing; v.curShown = !drum2Playing; v.rec = serseq::rkRec; v.kit = false;
        v.page = ((v.playing ? v.cur : v.cursor) / FM1_PAGE) * FM1_PAGE;
        v.infoY = 88; v.top = 90; v.H = 57; v.ovY = 148;
        const serseq::RkSeq* q = serseq::rkSeq;
        const int pc = serseq::rkCur;
        if (q) seqRollDraw(v, [&](int st, int k) { return (int)q->st[pc][st].note[k]; }, [&](int st, int k) { return (int)q->st[pc][st].len[k]; });
    }
#else
    // the algorithm and the wave
    oled.setFont(u8g2_font_4x6_tf);
    const int al = seEnumOf(sePatch[SE_ALGO], SE_ALGOS);
    snprintf(buf, bufN, "ALGO %d", al + 1); oled.drawStr(0, 29, buf);
    oled.drawStr(0, 37, kSeAlgoStr[al]);
    snprintf(buf, bufN, "FM %d%%", (int)lroundf(sePatch[SE_FM] * 100.0f)); oled.drawStr(0, 45, buf);
    oled.drawFrame(52, 23, 76, 26);
    seDrawWave(53, 24, 74, 24);
    colRect(52, 23, 76, 26, GC_TEAL);
    // the page and K1-K4
    oled.drawHLine(0, 51, 128);
    snprintf(buf, bufN, "%d/%d %s", sePage + 1, SE_PAGES, kSePageName[sePage]);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 60, buf);
    oled.setFont(u8g2_font_4x6_tf);
    for (int k = 0; k < 4; k++) {
        const int p = sePage * 4 + k, y = 63 + k * 9;
        snprintf(buf, bufN, GRV_POT_FMT " %s", GRV_POT_NUM(k), kSeParName[p]);
        oled.drawStr(0, y + 6, buf);
        seFmt(p, buf, bufN);
        oled.drawStr(84 - oled.getStrWidth(buf), y + 6, buf);
        const int en = seEnumN(p);
        const float nv = en ? (float)seEnumOf(sePatch[p], en) / (float)(en - 1) : sePatch[p];
        oled.drawFrame(88, y + 1, 40, 6);
        if (seBipolar(p)) { const int c = 108, e = 88 + 1 + (int)lroundf(nv * 37.0f); oled.drawBox(std::min(c, e), y + 2, abs(e - c) + 1, 4); }
        else oled.drawBox(89, y + 2, (int)lroundf(nv * 38.0f), 4);
        colRect(0, y, 128, 8, GC_POT(k));
    }
    // the pattern: 16 steps shown (the page of the cursor or the playhead)
    const int L = serseq::rkLen(), cur = drum2Playing ? serseq::rkStep : serseq::rkCursor, pg = cur / 16;
    const int sy = 101;
    for (int s = 0; s < 16; s++) {
        const int st = pg * 16 + s, x = s * 8;
        if (st >= L) break;
        bool has = false;
        if (serseq::rkSeq) for (int k = 0; k < RK_POLY; k++) has |= serseq::rkSeq->st[serseq::rkCur][st].note[k] != 0;
        if (st == cur) oled.drawBox(x, sy, 7, 8);
        else if (has) oled.drawBox(x + 1, sy + 2, 5, 4);
        else oled.drawFrame(x + 2, sy + 3, 3, 2);
    }
    colRect(0, sy, 128, 8, serseq::rkRec ? GC_RED : GC_YELLOW);
    if (L > 16) { snprintf(buf, bufN, "PAGE %d/%d", pg + 1, (L + 15) / 16); oled.drawStr(0, 118, buf); }
#endif
}

// HWV2's B1..B3: the previous / next pattern, the next page
static bool seModeBtn(int i, char* lbl, size_t n, bool act) {
    if (i == 0) { if (act) serseq::rkPatStep(-1); snprintf(lbl, n, "PAT-"); return true; }
    if (i == 1) { if (act) serseq::rkPatStep(1); snprintf(lbl, n, "PAT+"); return true; }
    if (i == 2) { if (act) sePageStep(1); snprintf(lbl, n, "PAGE"); return true; }
    return false;
}
// Encoder B: turned = the preset, turned while pushed = the page (pushed alone: the clear popup, hwv2PatSi() 16)
static bool seEnc(int eb, bool pushedTurn) {
    if (!eb) return false;
    if (pushedTurn) sePageStep(eb); else sePresetStep(eb);
    return true;
}

// The runner / bridge: 0 the preset, 1 the page, 2 voices sounding, 3 a param x 1000 (what 100 + p)
int simtSerum(int what) {
    seEnsureInit();
    if (what >= 100 && what < 100 + SE_NP) return (int)lroundf(sePatch[what - 100] * 1000.0f);
    switch (what) {
        case 0: return sePreset;
        case 1: return sePage;
        case 2: return audioSerumSounding();
        case 3: return SE_NPRESETS;
        default: return 0;
    }
}
void simtSerumPreset(int i) { seEnsureInit(); seLoadPreset(i); }
static void seNoteOn(uint8_t note, float vel) { audioSerumNote(note, (uint8_t)grvClamp((int)lroundf(vel * 127.0f), 1, 127), true); }
static void seNoteOff(uint8_t note) { audioSerumNote(note, 0, false); }

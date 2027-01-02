// ==================== MODE_ONDE ("ONDE") — shapes bent and folded, on screen as they sound (2026-12-31) ====================
// The owner: "j'aimais beaucoup le repliage de wave shape proposé par le mode 303S, j'aimerais un mode me permettant de manipuler les formes
// de ce que je joue sur les touches tout en les visualisant sur mon écran [...] des sons expérimentaux, mais intéressants [...] le moog
// grandmother". The sound: src/onde_dsp.inc. The screen: the wave folded, computed here with the values the voice has now (cyan), and one real
// cycle out of the filter (yellow); every knob, envelope and the joystick move it.
// The joystick: no key held JX = the module (9 of 4 values: K1-K4), JY = the preset; a key held JX bends (+-2 semitones), JY up folds more,
// kept until the stick is back at the centre. HWV2 (2027-01-01, the owner: "utiliser l'encodeur pour le choix de pattern, afin de libérer B1 et B2,
// pour accéder à des presets et changer de page de paramètres"): encoder B turned the pattern, pushed SUPPRIMER PAT, turned while pushed the
// module; B1 the presets' list (B turned / the joystick: heard at once; B1 or B pushed OK, B3 cancels), B2 the next module, B3 MUTER: some values moved a little at random; B3 held (2027-01-02): a compass, the joystick's direction = how hard (HAUT NORMALISE, DROITE 30,
// BAS 60, GAUCHE 100 %), a push = a mutation. F4 held: ORIGINE, the preset again. F1 PLAY F2 REC F3 FX F4 the octave; GAMME, BEAT,
// ARPEGE; the sequencer is RACK's (rack_seq.inc in namespace ondeseq).
#include "../onde_params.h"
struct OdPv { uint8_t p; float v; };
struct OdPreset { const char* name; OdPv pv[20]; };
#define OD_E(i, n) (((float)(i) + 0.5f) / (float)(n))
static constexpr OdPreset kOdPresets[] = {   // (what is not listed: odDefault())
    {"PLIURE",      {{OD_FOLD, .35f}, {OD_E2FOLD, .75f}, {OD_CUT, .8f}, {OD_D, .5f}, {OD_S, .3f}}},
    {"GRAND-MERE",  {{OD_SHAPE, .5f}, {OD_SHAPE2, .5f}, {OD_MIX, .5f}, {OD_DET, .57f}, {OD_CUT, .42f}, {OD_RESO, .35f}, {OD_E2CUT, .78f}, {OD_D, .45f}, {OD_S, .35f}, {OD_GLIDE, .3f}, {OD_SPRING, .35f}, {OD_MONO, .25f}, {OD_OCT, OD_E(1, 5)}}},
    {"BASSE 24DB",  {{OD_SHAPE, 1}, {OD_SHAPE2, .5f}, {OD_MIX, .4f}, {OD_INT, OD_E(12, 49)}, {OD_CUT, .3f}, {OD_RESO, .3f}, {OD_E2CUT, .8f}, {OD_D, .58f}, {OD_S, .15f}, {OD_MONO, .25f}, {OD_OCT, OD_E(1, 5)}, {OD_GLIDE, .15f}}},
    {"ACID PLIE",   {{OD_SHAPE, .5f}, {OD_CUT, .28f}, {OD_RESO, .85f}, {OD_E2CUT, .82f}, {OD_D, .55f}, {OD_S, .1f}, {OD_FOLD, .2f}, {OD_MONO, .25f}, {OD_GLIDE, .25f}, {OD_OCT, OD_E(1, 5)}}},
    {"SYNCHRO",     {{OD_SHAPE, .5f}, {OD_SHAPE2, .5f}, {OD_SYNC, 1}, {OD_MIX, 1}, {OD_INT, OD_E(31, 49)}, {OD_M2PIT, .0f}, {OD_CUT, .75f}, {OD_FOLD, .15f}, {OD_E2FOLD, .7f}, {OD_MONO, .25f}, {OD_D, .5f}, {OD_S, .5f}}},
    {"CUIVRE",      {{OD_SHAPE, .5f}, {OD_SHAPE2, .5f}, {OD_MIX, .5f}, {OD_DET, .55f}, {OD_CUT, .35f}, {OD_E2CUT, .8f}, {OD_A, .45f}, {OD_D, .55f}, {OD_S, .7f}, {OD_R, .4f}}},
    {"CLOCHE FM",   {{OD_FM, .55f}, {OD_MIX, 1}, {OD_INT, OD_E(43, 49)}, {OD_D, .78f}, {OD_S, 0}, {OD_R, .6f}, {OD_SPRING, .5f}, {OD_CUT, .9f}}},
    {"ANNEAU",      {{OD_RING, 1}, {OD_INT, OD_E(30, 49)}, {OD_DET, .7f}, {OD_FOLD, .3f}, {OD_D, .7f}, {OD_S, .45f}, {OD_SPRING, .4f}, {OD_CUT, .85f}}},
    {"BOUCHE",      {{OD_CURVE, OD_E(6, 8)}, {OD_FOLD, .3f}, {OD_M2FOLD, .35f}, {OD_MRATE, .35f}, {OD_CUT, .75f}, {OD_A, .3f}, {OD_S, .8f}, {OD_R, .4f}}},
    {"ORGUE CASSE", {{OD_CURVE, OD_E(5, 8)}, {OD_FOLD, .22f}, {OD_WARP, .7f}, {OD_CUT, .8f}, {OD_S, 1}, {OD_M2WARP, .2f}, {OD_MRATE, .6f}}},
    {"METAL PLIE",  {{OD_CURVE, OD_E(7, 8)}, {OD_FOLD, .5f}, {OD_E2FOLD, .2f}, {OD_D, .68f}, {OD_S, .25f}, {OD_HPF, .35f}, {OD_CUT, .95f}, {OD_SPRING, .3f}}},
    {"RESPIRE",     {{OD_FOLD, .4f}, {OD_M2FOLD, .6f}, {OD_M2WARP, .5f}, {OD_MRATE, .15f}, {OD_A, .6f}, {OD_S, .9f}, {OD_R, .7f}, {OD_CUT, .7f}, {OD_SPRING, .5f}, {OD_SHAPE2, .0f}, {OD_MIX, .4f}, {OD_DET, .56f}}},
    {"HASARD S+H",  {{OD_MSHAPE, OD_E(4, 5)}, {OD_MRATE, .6f}, {OD_M2CUT, .8f}, {OD_M2FOLD, .4f}, {OD_RESO, .6f}, {OD_CUT, .5f}, {OD_SHAPE, .5f}, {OD_S, .8f}, {OD_SPRING, .3f}}},
    {"PWM LARGE",   {{OD_SHAPE, 1}, {OD_PW, .3f}, {OD_M2PW, .6f}, {OD_MRATE, .4f}, {OD_SHAPE2, 1}, {OD_MIX, .4f}, {OD_DET, .58f}, {OD_CUT, .55f}, {OD_A, .4f}, {OD_S, .8f}, {OD_R, .5f}}},
    {"SONAR",       {{OD_SHAPE, 0}, {OD_FOLD, .1f}, {OD_RESO, .92f}, {OD_CUT, .5f}, {OD_E2CUT, .7f}, {OD_D, .72f}, {OD_S, .1f}, {OD_R, .7f}, {OD_SPRING, 1}, {OD_HPF, .2f}}},
    {"TEMPETE",     {{OD_NOISE, .8f}, {OD_FOLD, .6f}, {OD_M2FOLD, .8f}, {OD_M2CUT, .7f}, {OD_MRATE, .2f}, {OD_RESO, .7f}, {OD_CUT, .5f}, {OD_S, 1}, {OD_A, .6f}, {OD_R, .7f}, {OD_SPRING, .6f}}},
};
#define OD_NPRESETS ((int)(sizeof kOdPresets / sizeof kOdPresets[0]))
static void odDefault(float* P) {
    static const float d[OD_NP] = {0, .5f, 0, OD_E(2, 5),  0, OD_E(24, 49), .5f, 0,  0, 0, 0, 0,  0, .5f, 0, .5f,  .8f, .1f, .5f, 0,
                                   .02f, .5f, .6f, .35f,  0, .55f, 0, 0,  0, 0, 0, .3f,  1, 0, 0, .75f};
    memcpy(P, d, sizeof d);
}
static float   odPatch[OD_NP];
static int16_t odPreset = 0;
static uint8_t odMod = 0;
static bool    odList = false;          // the presets' list (B1, HWV2), what it found: B3 gives it back
static float   odBak[OD_NP];
static int16_t odBakPreset = 0;
static bool    odInit = false, odJoySound = false;
static int     odJoySent = 0;
static std::atomic<uint16_t> odKeyMask{0};
struct OdMod { const char* name; uint8_t col; };
static const OdMod kOdMods[OD_NP / 4] = {{"ONDE 1", GC_CYAN}, {"ONDE 2", GC_CYAN}, {"MELANGE", GC_GREEN}, {"PLI", GC_PINK}, {"FILTRE", GC_VIOLET},
                                         {"ENVELOPPE", GC_ORANGE}, {"MODULATION", GC_YELLOW}, {"MOD VERS", GC_YELLOW}, {"JEU", GC_TEAL}};
#define OD_MODS (OD_NP / 4)
static const char* const kOdPar[OD_NP] = {"FORME", "TORDRE", "LARGEUR", "OCTAVE", "FORME", "INTERV", "DETUNE", "OSC 1<>2", "SYNCHRO", "FM", "ANNEAU", "BRUIT",
    "PLI", "DECALAGE", "COURBE", "ENV>PLI", "COUPURE", "RESO", "ENV>FILT", "COUPE-BAS", "ATTAQUE", "DECAY", "SUSTAIN", "RELACHE",
    "FORME", "VITESSE", "VERS NOTE", "VERS FILT", "VERS PLI", "VERS LARG", "VERS TORD", "SUIVI", "VOIX", "GLIDE", "RESSORT", "NIVEAU"};
static void odSend() { audioOndeSetPatch(odPatch); }
static void odLoad(int i) {
    odPreset = (int16_t)((i % OD_NPRESETS + OD_NPRESETS) % OD_NPRESETS);
    odDefault(odPatch);
    bool first = true;
    for (const OdPv& v : kOdPresets[odPreset].pv) { if (!first && v.p == 0 && v.v == 0.0f) break; odPatch[v.p] = v.v; first = false; }
    odSend();
}
static void odEnsure() { if (!odInit) { odInit = true; odLoad(0); } }
static int odEnumN(int p) {
    switch (p) { case OD_OCT: return OD_OCTS; case OD_INT: return OD_INTS; case OD_SYNC: case OD_MONO: return 2; case OD_CURVE: return OD_CURVES; case OD_MSHAPE: return OD_MSHAPES; default: return 0; }
}
static bool odBip(int p) { return p == OD_WARP || p == OD_DET || p == OD_BIAS || p == OD_E2FOLD || p == OD_E2CUT; }
static void odFmt(int p, char* o, size_t n) {
    static const char* const kC[OD_CURVES] = {"SINUS", "TRIANGLE", "SCIE", "CARRE", "PULSE", "ORGUE", "VOIX", "METAL"};
    static const char* const kM[OD_MSHAPES] = {"SINUS", "TRIANGLE", "SCIE", "CARRE", "HASARD"};
    const float v = odPatch[p];
    auto tm = [&](float hi) { const float s = 0.005f * powf(hi / 0.005f, v); if (s < 1.0f) snprintf(o, n, "%dMS", (int)lroundf(s * 1000.0f)); else snprintf(o, n, "%.1fS", s); };
    switch (p) {
        case OD_SHAPE: case OD_SHAPE2: snprintf(o, n, "%s", v < .15f ? "TRI" : v < .35f ? "TRI-SCIE" : v < .65f ? "SCIE" : v < .85f ? "SCIE-CAR" : "CARRE"); return;
        case OD_OCT: snprintf(o, n, "%+d", odEnumOf(v, OD_OCTS) - 2); return;
        case OD_INT: snprintf(o, n, "%+d ST", odEnumOf(v, OD_INTS) - 24); return;
        case OD_DET: snprintf(o, n, "%+d CT", (int)lroundf((v - .5f) * 100.0f)); return;
        case OD_SYNC: snprintf(o, n, "%s", v >= .5f ? "ON" : "OFF"); return;
        case OD_CURVE: snprintf(o, n, "%s", kC[odEnumOf(v, OD_CURVES)]); return;
        case OD_MSHAPE: snprintf(o, n, "%s", kM[odEnumOf(v, OD_MSHAPES)]); return;
        case OD_MONO: snprintf(o, n, "%s", v < .5f ? "MONO" : "4 VOIX"); return;
        case OD_CUT: { const float hz = 24.0f * exp2f(v * 9.6f); if (hz < 1000) snprintf(o, n, "%dHZ", (int)hz); else snprintf(o, n, "%.1fK", hz / 1000.0f); return; }
        case OD_HPF: { const int hz = (int)(16.0f * exp2f(v * 7.3f)); if (v < .01f) snprintf(o, n, "OFF"); else snprintf(o, n, "%dHZ", hz); return; }
        case OD_MRATE: { const float hz = 0.05f * exp2f(v * 9.64f); snprintf(o, n, hz < 10 ? "%.2fHZ" : "%.0fHZ", hz); return; }
        case OD_A: { const float s = 0.0005f * powf(10000.0f, v); if (s < 1.0f) snprintf(o, n, "%dMS", (int)lroundf(s * 1000.0f)); else snprintf(o, n, "%.1fS", s); return; }
        case OD_D: case OD_R: tm(8.0f); return;
        case OD_GLIDE: if (v <= .01f) snprintf(o, n, "OFF"); else tm(0.8f); return;
        default: break;
    }
    if (odBip(p)) snprintf(o, n, "%+d", (int)lroundf((v - .5f) * 200.0f)); else snprintf(o, n, "%d%%", (int)lroundf(v * 100.0f));
}
static void odSet(int p, float v) { odPatch[p] = grvClamp(v, 0.0f, 1.0f); audioOndeSetParam(p, odPatch[p]); }
static void odModStep(int d) { odMod = (uint8_t)(((int)odMod + d % OD_MODS + OD_MODS) % OD_MODS); }
static void odPresetStep(int d) { odLoad(odPreset + d); char b[12]; snprintf(b, sizeof b, "%d/%d", odPreset + 1, OD_NPRESETS); potPopupShow(kOdPresets[odPreset].name, b); }
static void odListOpen() { odEnsure(); memcpy(odBak, odPatch, sizeof odBak); odBakPreset = odPreset; odList = true; }
static void odListClose(bool keep) {
    if (!odList) return;
    odList = false;
    if (!keep) { memcpy(odPatch, odBak, sizeof odPatch); odPreset = odBakPreset; odSend(); }
}
static void odMutate() {   // MUTER: a third of the values moved by up to +-15 %, the lists by chance; the level, the voices kept
    for (int p = 0; p < OD_NP; p++) {
        if (p == OD_LEVEL || p == OD_MONO || p == OD_OCT || random(3)) continue;
        const int n = odEnumN(p);
        if (n) { if (random(3) == 0) odPatch[p] = odEnumNorm((int)random(n), n); }
        else odPatch[p] = grvClamp(odPatch[p] + (float)((int)random(301) - 150) * 0.001f, 0.0f, 1.0f);
    }
    if (odPatch[OD_CUT] < .2f) odPatch[OD_CUT] = .35f;   // (never a mute one)
    odSend();
    msgShow("ONDE", "MUTATION");
}

// B3 held: the compass (2027-01-02, the owner: "un popup en mode boussole pour que selon la direction du joystick, ça mute avec un degré
// d'intensité (10%, 30%, 60%, 100%)"): each push of the stick away from the centre is one mutation at that direction's degree
// Up, since the same day (the owner: "supprimer l'option 10%, afin d'avoir une option "normalize", qui rapproche le son actuel d'un son plus
// classique. On obtient des sons intéressants, mais un peu dégénérés"): odNormalize().
static const uint8_t kOdDeg[4] = {0, 30, 60, 100};   // up (0: normalise), right, down, left
static bool    odCompass = false, odJoyWait = false;  // open; the stick must come back to the centre before it acts again
static int8_t  odCompDir = -1;                        // the direction mutated last (lit)
static uint8_t odMuts = 0;                            // mutations since it opened
static void odMutateBy(int pct) {   // every value moved pct % of the way to a random one, a list drawn again with that chance; octave, voices, level kept
    const float k = (float)pct * 0.01f;
    for (int p = 0; p < OD_NP; p++) {
        if (p == OD_LEVEL || p == OD_MONO || p == OD_OCT) continue;
        const int n = odEnumN(p);
        if (n) { if ((int)random(100) < pct) odPatch[p] = odEnumNorm((int)random(n), n); continue; }
        float t = (float)random(1001) * 0.001f;
        if (p == OD_A) t *= 0.5f;                       // (an attack of seconds or a shut filter: nothing heard)
        if (p == OD_R) t *= 0.7f;
        if (p == OD_CUT) t = 0.35f + 0.65f * t;
        if (p == OD_HPF) t *= 0.4f;
        odPatch[p] += (t - odPatch[p]) * k;
    }
    odSend();
}
// A third of the way towards a plain subtractive sound, from what the sound is: its wave to the nearest of triangle / saw / square, its
// interval to the nearest unison / fifth / octave; the folder, FM, ring, noise and modulations fading, the filter and the envelope to usual
// places; octave, voices, level, the mix of the two waves and the lists kept. Three or four pushes: a classic sound.
static void odNormalize() {
    static const struct { uint8_t p; float v; } kT[] = {
        {OD_WARP, .5f}, {OD_PW, 0}, {OD_DET, .53f}, {OD_FM, 0}, {OD_RING, 0}, {OD_NOISE, 0}, {OD_FOLD, 0}, {OD_BIAS, .5f}, {OD_E2FOLD, .5f},
        {OD_CUT, .62f}, {OD_RESO, .2f}, {OD_E2CUT, .62f}, {OD_HPF, 0}, {OD_A, .05f}, {OD_D, .5f}, {OD_S, .6f}, {OD_R, .35f},
        {OD_M2PIT, 0}, {OD_M2CUT, 0}, {OD_M2FOLD, 0}, {OD_M2PW, 0}, {OD_M2WARP, 0}, {OD_GLIDE, 0}, {OD_SPRING, .15f}};
    auto to = [](int p, float v) { odPatch[p] += (v - odPatch[p]) * 0.35f; if (fabsf(odPatch[p] - v) < 0.02f) odPatch[p] = v; };
    for (const auto& t : kT) to(t.p, t.v);
    for (int p : {(int)OD_SHAPE, (int)OD_SHAPE2}) to(p, roundf(odPatch[p] * 2.0f) * 0.5f);
    const int st = odEnumOf(odPatch[OD_INT], OD_INTS) - 24;
    int best = 0;
    for (int c : {-24, -12, -5, 0, 7, 12, 19, 24}) if (abs(c - st) < abs(best - st)) best = c;
    odPatch[OD_INT] = odEnumNorm(best + 24, OD_INTS);
    odPatch[OD_SYNC] = odEnumNorm(0, 2);
    odSend();
}
static void odBtnHold(int i, bool on) {
    if (i != 2) return;
    if (on) { odCompDir = -1; odMuts = 0; }
    odCompass = on; odJoyWait = true;
}
static void odCompassTick(float jx, float jy) {
    if (odJoyWait) return;
    const float ax = fabsf(jx), ay = fabsf(jy);
    if (std::max(ax, ay) < 0.6f) return;
    odCompDir = ax > ay ? (jx > 0 ? 1 : 3) : (jy < 0 ? 0 : 2);
    odJoyWait = true; odMuts++;
    if (kOdDeg[odCompDir]) odMutateBy(kOdDeg[odCompDir]); else odNormalize();
}

static CtrlLabels odLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "REC", "FX", "OCT"};
    return {"-", kOdPar[odMod * 4], kOdPar[odMod * 4 + 1], kOdPar[odMod * 4 + 2], kOdPar[odMod * 4 + 3], "PLAY", "REC", "FX", "OCT"};
}
static void odEnter(uint8_t) { odEnsure(); odSend(); ondeseq::rkEnsure(); }
static void odExit(uint8_t) {
    odList = odCompass = odJoyWait = false;
    audioOndeJoy(0.0f, 0.0f); odJoySent = 0; odKeyMask = 0; odJoySound = false;
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++)
        if (activeNotes[r][c]) { odNoteOff(activeNotes[r][c]); activeNotes[r][c] = 0; }
    if (!drum2Playing) audioOndeAllOff();
}
static void odPlay() { seqTransportToggle(true); }
static void odButton(uint8_t btn, bool pressed) {
    if (!pressed) return;
    if (btn == 1) ondeseq::rkRecToggle();
    if (btn == 2) { const OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0; if (old != OVERLAY_FX) s_overlay = OVERLAY_FX; }
    if (btn == 3) octStepShow();
}
static void odKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task)
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS) return;
    {   const uint16_t b = (uint16_t)(1u << ((row * KBD_COLS + col) & 15));
        if (pressed) odKeyMask.fetch_or(b); else odKeyMask.fetch_and((uint16_t)~b); }
    if (arpKey(row, col, pressed)) return;
    const uint8_t note = noteMap.getMidiNote(row, col);
    if (pressed && chordOn(currentMode)) {
        uint8_t ch[4];
        const int n = chordKeyOn(row, col, note, 108, ch);
        activeNotes[row][col] = 0;
        for (int i = 0; i < n; i++) ondeseq::rkRecordPress(row, col, (uint8_t)grvClamp((int)ch[i] - 12 * noteMap.getOctave(), 1, 127), 108);
        seChordRec(row, col, n);
        return;
    }
    if (!pressed && chordKeyHeld(row, col)) { chordKeyOff(row, col); odChordRelease(row, col); return; }
    if (pressed) {
        activeNotes[row][col] = note; odNoteOn(note, 0.85f);
        ondeseq::rkRecordPress(row, col, (uint8_t)grvClamp((int)note - 12 * noteMap.getOctave(), 1, 127), 108);
    } else {
        if (activeNotes[row][col]) { odNoteOff(activeNotes[row][col]); activeNotes[row][col] = 0; }
        ondeseq::rkRecordRelease(row, col);
    }
}
static bool odPotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3) return false;
    odEnsure();
    const int p = odMod * 4 + i, en = odEnumN(p);
    odFmt(p, out, n);
    if (en) { potEnum(en); if (norm) *norm = odEnumNorm(odEnumOf(odPatch[p], en), en); }
    else if (norm) *norm = odPatch[p];
    return true;
}
static void odPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    odEnsure();
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        const int p = odMod * 4 + k, en = odEnumN(p);
        if (en) {
            float& acc = potAcc(3 + k, MODE_ONDE * 4096 + p);
            acc += d * (float)en;
            const int m = (int)acc; acc -= (float)m;
            if (m) odSet(p, odEnumNorm(grvClamp(odEnumOf(odPatch[p], en) + m, 0, en - 1), en));
        } else odSet(p, odPatch[p] + d);
    }
}
static void odTick() {
    odEnsure();
    if (menuOpen || s_overlay == OVERLAY_FX) { odCompass = false; return; }
    if (seqLenJoy()) return;
    const float jx = grvClamp(cachedJoyX / 64.0f, -1.0f, 1.0f), jy = grvClamp(cachedJoyY / 64.0f, -1.0f, 1.0f);
    if (odCompass || odJoyWait) {
        if (odJoySent) { odJoySent = 0; audioOndeJoy(0.0f, 0.0f); }
        if (fabsf(jx) < 0.2f && fabsf(jy) < 0.2f) odJoyWait = false;
        if (odCompass) odCompassTick(jx, jy);
        return;
    }
    if (ondeseq::rkStepKeysHeld()) { ondeseq::rkStepJoy(jx); return; }
    const bool centred = fabsf(jx) < 0.08f && fabsf(jy) < 0.08f;
    if (odKeyMask.load() && !centred) odJoySound = true; else if (centred) odJoySound = false;
    if (odJoySound) {
        const float bx = fabsf(jx) < 0.08f ? 0.0f : jx, up = jy < -0.08f ? -jy : 0.0f;
        const int key = (int)lroundf(bx * 100.0f) * 1000 + (int)lroundf(up * 100.0f);
        if (key != odJoySent) { odJoySent = key; audioOndeJoy(bx * 2.0f, up); }
        return;
    }
    if (odJoySent) { odJoySent = 0; audioOndeJoy(0.0f, 0.0f); }
    if (odKeyMask.load()) return;
    const bool xDom = fabsf(jx) >= fabsf(jy);
    const int dx = seJoyRep(0, xDom ? jx : 0.0f), dy = seJoyRep(1, xDom ? 0.0f : jy);
    if (odList) { if (dx) odLoad(odPreset + 8); if (dy) odLoad(odPreset + dy); return; }   // (two columns of 8)
    if (dx) {
        if (ondeseq::rkRec && !drum2Playing && ondeseq::rkSeq) { const int L = ondeseq::rkLen(); ondeseq::rkCursor = (uint8_t)((ondeseq::rkCursor + dx + L) % L); }
        else odModStep(dx);
    }
    if (dy) odPresetStep(dy);
}
// The wave after the folder at phase p, with the values v[] = fold, bias, warp, width (the voice's own while it sounds)
static float odWaveAt(float p, const float v[4]) {
    const float a = odShape(odWarp(p, v[2]), odPatch[OD_SHAPE], v[3]);
    const float r2 = exp2f((float)(odEnumOf(odPatch[OD_INT], OD_INTS) - 24) / 12.0f);
    float q = p * r2 + a * odPatch[OD_FM] * odPatch[OD_FM] * 0.6f; q -= floorf(q);
    const float b = odShape(q, odPatch[OD_SHAPE2], 0.5f);
    float y = a + (b - a) * odPatch[OD_MIX];
    y += (a * b - y) * odPatch[OD_RING];
    float ph = y * odFoldGain(v[0]) + v[1]; ph -= floorf(ph);
    const float f = kSeWt[odEnumOf(odPatch[OD_CURVE], OD_CURVES)][(int)(ph * SE_WT_N) & (SE_WT_N - 1)];
    return y + (f - y) * (v[0] > 0.1f ? 1.0f : v[0] * 10.0f);
}
static void odScopeDraw(int x0, int y0, int w, int h) {
    float v[4];
    const bool on = audioOndeSounding() > 0;
    audioOndeLive(v);
    if (!on) { v[0] = odPatch[OD_FOLD]; v[1] = (odPatch[OD_BIAS] - .5f); v[2] = (odPatch[OD_WARP] - .5f) * 2.0f; v[3] = .5f - .46f * odPatch[OD_PW]; }
    const int cy = y0 + h / 2; const float am = (float)(h / 2 - 2);
#ifdef GRVEP_HWV2
    colBgBegin();
    for (int x = 0; x < w; x += 16) for (int y = y0; y < y0 + h; y += 6) colBgRect(x0 + x, y, 1, 1, GC_GREY);
    colBgRect(x0, cy, w, 1, GC_GREY);
#endif
    auto trace = [&](int pass, auto val) {
        int py = 0;
        for (int x = 0; x < w; x++) {
            const int y = cy - (int)lroundf(grvClamp(val(x), -1.1f, 1.1f) * am * 0.9f);
            if (!x) py = y;
            const int a = std::min(y, py), b = std::max(y, py);
#ifdef GRVEP_HWV2
            colBgRect(x0 + x, a, 1, b - a + 1, pass ? GC_YELLOW : GC_CYAN);
#else
            if (!pass) oled.drawVLine(x0 + x, a, b - a + 1); else oled.drawPixel(x0 + x, y);
#endif
            py = y;
        }
    };
    trace(0, [&](int x) { return odWaveAt(fmodf((float)x * 2.0f / (float)w, 1.0f), v); });          // two cycles
    const int8_t* sc = audioOndeScope();
    if (on && sc) trace(1, [&](int x) { return sc[128 + ((x * 256 / w) & 127)] * 0.01f; });
}
#ifdef GRVEP_HWV2
static void odCompassDraw(char* buf, size_t bufN) {   // under the scope: the wave is seen changing
    oled.drawRFrame(2, 60, 124, 82, 3);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(8, 70, "MUTATION");
    colRect(4, 62, 60, 9, GC_PINK);
    if (odMuts) { snprintf(buf, bufN, "x%d", odMuts); oled.drawStr(120 - oled.getStrWidth(buf), 70, buf); }
    static const uint8_t col[4] = {GC_CYAN, GC_YELLOW, GC_ORANGE, GC_RED};
    static const int8_t dx[4] = {0, 38, 0, -38}, dy[4] = {-26, 0, 26, 0};
    const int cx = 64, cy = 103;
    oled.drawCircle(cx, cy, 9);
    oled.drawDisc(cx + (int)lroundf(grvClamp(cachedJoyX / 64.0f, -1.0f, 1.0f) * 5.0f), cy + (int)lroundf(grvClamp(cachedJoyY / 64.0f, -1.0f, 1.0f) * 5.0f), 3);
    for (int i = 0; i < 4; i++) {
        const int x = cx + dx[i], y = cy + dy[i];
        const int hw = i ? 14 : 26;
        if (i) snprintf(buf, bufN, "%d%%", kOdDeg[i]); else snprintf(buf, bufN, "NORMALISE");
        if (i == odCompDir) { oled.drawRBox(x - hw, y - 6, hw * 2, 12, 2); oled.setDrawColor(0); } else oled.drawRFrame(x - hw, y - 6, hw * 2, 12, 2);
        oled.drawStr(x - oled.getStrWidth(buf) / 2, y + 4, buf);
        oled.setDrawColor(1);
        colRect(x - hw, y - 6, hw * 2, 12, col[i]);
    }
}
#endif
static void odDraw(char* buf, size_t bufN) {
    odEnsure();
    ondeseq::rkEnsure();
    oled.setFont(u8g2_font_5x7_tf);
    ondeseq::rkHeader(buf, bufN);
    oled.drawStr(0, 7, buf);
    if (ondeseq::rkRec) colRect(0, 0, 128, 8, GC_RED);
    oled.drawHLine(0, 9, 128);
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "%02d %s", odPreset + 1, kOdPresets[odPreset].name);
    oled.drawStr(0, 17, buf);
    snprintf(buf, bufN, "%dV", audioOndeSounding()); oled.drawStr(127 - oled.getStrWidth(buf), 17, buf);
    colRect(0, 11, 128, 7, GC_ORANGE);
    odScopeDraw(0, 19, 128, 39);
#ifdef GRVEP_HWV2
    g_stripSlim = g_stripF = true;   // (the strip: F1-F4 on y 144, B1-B3)
    if (odList) {
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(0, 67, "PRESETS");
        colRect(0, 60, 128, 8, GC_ORANGE);
        oled.setFont(u8g2_font_4x6_tf);
        for (int i = 0; i < OD_NPRESETS; i++) {
            const int x = (i / 8) * 64, y = 71 + (i % 8) * 8;
            snprintf(buf, bufN, "%02d %s", i + 1, kOdPresets[i].name);
            if (i == odPreset) { oled.drawBox(x, y, 63, 8); oled.setDrawColor(0); }
            oled.drawStr(x + 2, y + 7, buf);
            oled.setDrawColor(1);
            colRect(x, y, 64, 8, i == odPreset ? GC_YELLOW : GC_WHITE);
        }
        return;
    }
#endif
#ifdef GRVEP_HWV2
    if (odCompass) { odCompassDraw(buf, bufN); return; }
#endif
    // the module: its place among the others, its name
    for (int m = 0; m < OD_MODS; m++) { if (m == odMod) oled.drawBox(74 + m * 6, 61, 5, 5); else oled.drawFrame(75 + m * 6, 62, 3, 3); }
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 67, kOdMods[odMod].name);
    colRect(0, 60, 128, 8, kOdMods[odMod].col);
    oled.setFont(u8g2_font_4x6_tf);
    for (int k = 0; k < 4; k++) {
        const int p = odMod * 4 + k, y = 69 + k * 8, en = odEnumN(p);
        snprintf(buf, bufN, GRV_POT_FMT " %s", GRV_POT_NUM(k), kOdPar[p]); oled.drawStr(0, y + 6, buf);
        odFmt(p, buf, bufN); oled.drawStr(86 - oled.getStrWidth(buf), y + 6, buf);
        const float nv = en ? (float)odEnumOf(odPatch[p], en) / (float)(en - 1) : odPatch[p];
        oled.drawFrame(88, y + 1, 40, 6);
        if (odBip(p)) { const int e = 89 + (int)lroundf(nv * 37.0f); oled.drawBox(std::min(108, e), y + 2, abs(e - 108) + 1, 4); }
        else oled.drawBox(89, y + 2, (int)lroundf(nv * 38.0f), 4);
        colRect(0, y, 128, 8, GC_POT(k));
    }
#ifdef GRVEP_HWV2
    SeqRollView v{};
    v.L = ondeseq::rkLen(); v.poly = RK_POLY; v.cur = ondeseq::rkStep; v.cursor = ondeseq::rkCursor;
    v.patIdx = ondeseq::rkCur; v.queued = ondeseq::rkQueued; v.oct = 12 * noteMap.getOctave();
    v.playing = drum2Playing; v.curShown = !drum2Playing; v.rec = ondeseq::rkRec; v.kit = false;
    v.page = ((v.playing ? v.cur : v.cursor) / FM1_PAGE) * FM1_PAGE;
    v.infoY = 108; v.top = 110; v.H = 29; v.ovY = 140;
    const ondeseq::RkSeq* q = ondeseq::rkSeq; const int pc = ondeseq::rkCur;
    if (q) seqRollDraw(v, [&](int st, int k) { return (int)q->st[pc][st].note[k]; }, [&](int st, int k) { return (int)q->st[pc][st].len[k]; });
    g_stripSlim = g_stripF = true;
#endif
}
static bool odModeBtn(int i, char* lbl, size_t n, bool act) {
    if (act && fm1ClearAsk && fm1ClearByEnc) { fm1ClearAskClose(false); act = false; }   // ("SUPPRIMER PAT" asked: cancelled, nothing else)
    if (odList) {
        if (i == 1) return false;
        if (act) odListClose(i == 0);
        snprintf(lbl, n, i == 0 ? "OK" : "ANNULER");
        return true;
    }
    if (i == 0) { if (act) odListOpen(); snprintf(lbl, n, "PRESETS"); return true; }
    if (i == 1) { if (act) odModStep(1); snprintf(lbl, n, "PAGE%d/%d", odMod + 1, OD_MODS); return true; }
    if (i == 2) { if (act) odMutate(); snprintf(lbl, n, "MUTER"); return true; }
    return false;
}
static bool odEnc(int eb, bool pushedTurn) {
    if (!eb) return false;
    if (odList) odLoad(odPreset + eb);
    else if (pushedTurn) odModStep(eb);
    else ondeseq::rkPatStep(eb > 0 ? 1 : -1);
    return true;
}
static bool odHoldBtn() { return !odList && !fm1ClearAsk; }   // (B3 in the list / the clear popup acts at its press)
static bool odPushB() { if (!odList) return false; odListClose(true); return true; }   // B pushed: the list's OK
static bool odPushA() { if (!odList) return false; odListClose(false); return true; }  // A pushed: cancelled (not the menu)
static void odNoteOn(uint8_t note, float vel) { audioOndeNote(note, (uint8_t)grvClamp((int)lroundf(vel * 127.0f), 1, 127), true); }
static void odNoteOff(uint8_t note) { audioOndeNote(note, 0, false); }
// The runner / bridge: 6 the compass (1 + its mutations), 5 the list open, 0 the preset, 1 the module, 2 voices, 3 the presets' count, 4 the fold now x 1000, 100 + p a value x 1000
int simtOnde(int what) {
    odEnsure();
    if (what >= 100 && what < 100 + OD_NP) return (int)lroundf(odPatch[what - 100] * 1000.0f);
    if (what == 4) { float v[4]; audioOndeLive(v); return (int)lroundf(v[0] * 1000.0f); }
    if (what == 5) return odList;
    if (what == 6) return odCompass ? 1 + odMuts : 0;
    return what == 0 ? odPreset : what == 1 ? odMod : what == 2 ? audioOndeSounding() : OD_NPRESETS;
}
void simtOndePreset(int i) { odEnsure(); odLoad(i); }
void simtOndeSet(int p, float v) { odEnsure(); if (p >= 0 && p < OD_NP) odSet(p, v); }

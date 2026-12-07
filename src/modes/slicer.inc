// MODE_SLICER (2026-12-04, the owner: "un mode SLICER, qui prend un sample, détecte les éléments saillants, le découpe en 8, et map sur 8
// boutons ces portions, et 8 boutons en mode reverse"). SAMPL tab.
//
// The sample sits on GRANU's engine, in a slot of its own (GRAN2_SLICER_IDX: GRANU keeps its 4): audioLoadGranular2Source(), then 8 equal
// slices at once (playable while the transients are looked for), then audioSlicerDetect(): the loader task reads the converted file once
// (an envelope every 256 frames, ~6 ms; the first kSlcMaxSec), takes the 7 strongest rises apart from each other as the cuts after the
// first sound, each refined to the sample (the first one above the attack's level, 0.7 ms before it), the last slice ending with the sound.
// Fewer than 8 rises: the longest slices halved. The cuts can then be moved: K4 all of them, encoder B the last slice played.
//
//   keys       rows 1-2 (top): slices 1-8 forward; rows 3-4: the same 8 reversed
//   F1         the whole sample from slice 1 (again: stop); a run picked (B3): the run started / stopped
//   F2 the files   F3 FX   F4 the options (the cuts detected / equal, the run's division and chances, the level, the slices reset)
//   B1         play mode: ONCE (the slice to its end) / HELD (while the key is held) / LOOP (looped while held)
//   B2         CHOKE: one slice at a time (else up to 6 at once; in a run: each step cuts the one before)
//   B3         the run (2026-12-07, the owner: "laisser dérouler le sample avec différents paramètres permettant d'en faire un vrai
//              rythme"): MANUEL (the keys) / SUITE 1..8 / ENVERS 8..1 / PING back and forth / ALEA, a slice a step on the tempo (F4:
//              1/4..1/32), each step maybe reversed, the last one repeated, or a rest (F4's chances); a key in a run plays its slice and the
//              run goes on from it. B1..B3 held 0.5 s: what they do, in a popup (the owner: "je ne comprends pas la fonctionnalité CHOKE")
//   K1-K4      the last slice played's own START, END, SPEED (varispeed, semitones) and PITCH (semitones, the duration kept: MICRO's
//              shifter on the Pads' bus C, set by the slice played last) (2026-12-07, the owner: "de manière similaire au mode SAMPLE")
//   encoder B  turned: the last slice played's start (1 ms a detent, 8 fast); in F4: the line (A its value); pushed: the files (in
//              them: open / load; in F4: the value +)
// The files are DJ's browser (dj.inc: the same list and folder, ".." to go up).
// The input instead of a file (2026-12-05, the owner: "pouvoir choisir d'enregistrer une entrée audio au lieu de choisir un sample"): the
// browser's first line, "ENREGISTRER L'ENTREE", records the device's input as MICRO sets it (input 1 / 2, gain, channel, noise gate; no
// monitor) to /REC/SLICEnnn.wav with its live .smp (MICRO's SmpLiveWriter: loadable at once), 60 s at most; a key, F1, F2, encoder B's
// push or B1-B3 stops it, and the take is loaded and cut as a file would be, raised to -1 dBFS at playback (audioGranular2SetBoost()).

#define SL_IDX      GRAN2_SLICER_IDX
#define SL_OSC      40              // granular voices 40..47: one per slice (a slice hit again restarts its own)

static uint8_t  slState = 0;        // 0 nothing, 1 loading, 2 looking for the transients, 3 ready, 4 failed
static bool     slBrowsing = false, slAuto = true, slChoke = false, slWhole = false;
static uint8_t  slMode = 0;         // 0 ONCE, 1 HELD, 2 LOOP
static char     slName[40] = "", slFile[128] = "";
static float    slCut[9];           // the cuts found (fractions of the sample; [8] its end)
static float    slA[8], slB[8];     // each slice's window (fractions of the sample): start, end (from the cuts, then each its own)
static float    slSpd[8] = {}, slPit[8] = {};   // each slice's speed (semitones, varispeed) and pitch (semitones, the duration kept)
static float    slLevel = 0.9f;
static uint8_t  slRun = 0;          // B3: 0 MANUEL, 1 SUITE, 2 ENVERS, 3 PING, 4 ALEA
static bool     slRunOn = false;
static uint8_t  slDiv = 1;          // the run's step: 1/4 1/8 1/16 1/32
static uint8_t  slPRev = 0, slPRep = 0, slPSil = 0;   // the run's chances (%): a step reversed, the last slice repeated, a rest
static uint32_t slRunNext = 0, slRunSteps = 0;
static int      slRunPos = 0, slRunDir = 1, slRunLast = -1;
static bool     slOpt = false;      // F4: the options
static uint8_t  slOptCur = 0;
static int8_t   slHelp = -1;        // B1..B3 held: its explanation shown
#define SL_RUN_OSC  (SL_OSC + 8)    // the run's voice with CHOKE on (each step cuts the one before, on time)
static int8_t   slSel = 0;          // the last slice played
static uint32_t slHitMs[16] = {}, slHitDur[16] = {};   // the keys' LEDs: when hit, for how long (ms)
static uint32_t slLenMs = 0;
static uint8_t  slWave[128];
static float    slBoost = 1.0f;     // the loaded sample's voices raised (a recorded take), applied once it is ready
// recording the input (the browser's first line)
static bool     slRec = false, slRecLine = false;   // recording / the browser's cursor on "ENREGISTRER"
static File     slRecF;
static SmpLiveWriter slRecLive;
static uint32_t slRecN = 0, slRecMs = 0;
static int32_t  slRecPk = 0;
static int      slRecNext = -1;
static float    slRecPeak = 0.0f;
#define kSlRecMax (60u * (uint32_t)audioSampleRate())   // (the run-time rate)

static void slWins() { for (int i = 0; i < 8; i++) { slA[i] = slCut[i]; slB[i] = slCut[i + 1]; } }   // the windows back on the cuts
static void slEqual() { for (int i = 0; i <= 8; i++) slCut[i] = i / 8.0f; slWins(); }
static float slStart(int i) { return slA[i]; }    // slice i's start (fraction)
static float slMinF() { return slLenMs ? 10.0f / (float)slLenMs : 0.002f; }   // a window's shortest: 10 ms
static void slApply() {                           // the windows to the engine
    if (slState < 2) return;
    audioSetGranular2Windows(SL_IDX, slA, slB, 8);
}
static void slStopAll() { for (int i = 0; i <= 8; i++) audioStopGranular2(SL_OSC + i); slWhole = false; }
static void slLoad(const char* path, const char* name) {
    slStopAll();
    snprintf(slFile, sizeof slFile, "%s", path);
    snprintf(slName, sizeof slName, "%s", name);
    audioLoadGranular2Source(path, SL_IDX);
    slState = 1; slLenMs = 0; slSel = 0; slRunOn = false;
    memset(slSpd, 0, sizeof slSpd); memset(slPit, 0, sizeof slPit);
    memset(slWave, 0, sizeof slWave);
    slEqual();
    slBrowsing = false;
    slBoost = 1.0f;
    msgShow("SLICER", "CHARGEMENT");
}
static void slBrowseOpen() {
    slBrowsing = true;
    slRecLine = false;
    char d[96] = "/";                             // DJ's list, in the loaded file's folder, on that file
    const char* sl = strrchr(slFile, '/');
    if (sl && sl > slFile) { const size_t n = (size_t)(sl - slFile) < sizeof d - 1 ? (size_t)(sl - slFile) : sizeof d - 1; memcpy(d, slFile, n); d[n] = 0; }
    if (!s_djBrN || (slFile[0] && strcmp(d, s_djPath))) {
        djBrowse(d);
        if (sl) for (int i = 0; i < s_djBrN; i++) if (!strcmp(s_djBr[i], sl + 1)) { s_djBrCur = i; djBrowseMove(0); break; }
    }
    if (!s_djBrN) slRecLine = true;               // (nothing to load: the input)
}
static void slBrowseMove(int d) {                 // the list, "ENREGISTRER L'ENTREE" above its first entry
    if (!d) return;
    if (slRecLine) { if (d > 0 && s_djBrN) { slRecLine = false; s_djBrCur = 0; djBrowseMove(d - 1); } return; }
    if (d < 0 && s_djBrCur + d < 0) { slRecLine = true; s_djBrCur = 0; s_djBrTop = 0; return; }
    djBrowseMove(d);
}
// ---- the input recorded instead of a file ----
static void slRecPath(int n, char* o, size_t z) { snprintf(o, z, "/REC/SLICE%03d.wav", n + 1); }
static void slRecDrain() {
    if (!slRecF) return;
    int16_t* const buf = g_ioScratch;   // (512 used)
    for (int k = 0; k < 16 && slRecN < kSlRecMax; k++) {
        int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        if (slRecN + (uint32_t)n > kSlRecMax) n = (int)(kSlRecMax - slRecN);
        slRecF.write((const uint8_t*)buf, (size_t)n * 2);
        if (slRecLive.active()) slRecLive.write(buf, n);
        slRecN += (uint32_t)n;
        for (int j = 0; j < n; j++) { const int32_t a = buf[j] < 0 ? -(int32_t)buf[j] : buf[j]; if (a > slRecPk) slRecPk = a; }
    }
}
static volatile bool slRecStopReq = false;      // a key asked the take to stop (slTick() does it)
static void slRecStart() {
    if (!sdReady) { msgShow("SLICER", "PAS DE CARTE SD"); return; }
    slStopAll();
    slBrowsing = false;
    SD.mkdir("/REC");
    char p[28];
    if (slRecNext < 0) { slRecNext = 0; for (;;) { slRecPath(slRecNext, p, sizeof p); if (!SD.exists(p)) break; slRecNext++; } }
    slRecPath(slRecNext, p, sizeof p);
    slRecF = SD.open(p, FILE_WRITE);
    if (!slRecF) { msgShow("SLICER", "ECRITURE IMPOSSIBLE"); return; }
    micWavHeader(slRecF, 0);
    if (!slRecLive.begin(p)) Serial.println("[SLICER] no live .smp: the take will be converted");
    micApply();                                   // MICRO's input settings (its monitor is off outside MICRO)
    audioRecSource(0);
    if (!audioRecStart()) { slRecF.close(); slRecLive.abort(); SD.remove(p); msgShow("SLICER", "PLUS DE MEMOIRE"); return; }
    slRec = true; slRecStopReq = false; slRecN = 0; slRecPk = 0; slRecMs = millis(); slRecPeak = 0.0f;
    audioInputPeak();
    Serial.printf("[SLICER] recording %s\n", p);
}
static void slRecStop() {
    if (!slRec) return;
    audioRecStop();
    slRecDrain(); slRecDrain();
    slRec = false;
    audioInputSetGate(0.0f, 1.0f);
    char p[28]; slRecPath(slRecNext, p, sizeof p);
    slRecF.seek(0); micWavHeader(slRecF, slRecN); slRecF.close();
    if (slRecN < (audioSampleRate() / 10)) { slRecLive.abort(); SD.remove(p); msgShow("SLICER", "TROP COURT"); return; }   // (under 0.1 s)
    int32_t pk = slRecPk;
    if (slRecLive.active() && !slRecLive.finish(44 + slRecN * 2, &pk)) Serial.println("[SLICER] live .smp failed: converted");
    Serial.printf("[SLICER] %lu samples recorded, peak %ld\n", (unsigned long)slRecN, (long)pk);
    slRecNext++;
    slLoad(p, p + 5);
    slBoost = pk > 0 ? grvClamp(29205.0f / (float)pk, 1.0f, 64.0f) : 1.0f;   // -1 dBFS at playback
}
static void slBrowsePick() {                      // the cursor's entry: the input recorded, a folder opened, a file loaded
    if (slRecLine) { slRecStart(); return; }
    char p[96];
    if (!djEntryPath(p, sizeof p)) return;
    if (!strcmp(s_djBr[s_djBrCur], "..") || s_djBrDir[s_djBrCur]) { djOpen(); return; }
    slLoad(p, s_djBr[s_djBrCur]);
}
static void slNextFile() {                        // B3: the next audio file of the folder (unused since 2026-12-07: B3 = the run; CLEANUP)
    if (!s_djBrN) slBrowseOpen(), slBrowsing = false;
    for (int k = 1; k <= s_djBrN; k++) {
        const int i = (s_djBrCur + k) % s_djBrN;
        if (s_djBrDir[i]) continue;
        s_djBrCur = i;
        char p[96];
        if (djEntryPath(p, sizeof p)) slLoad(p, s_djBr[i]);
        return;
    }
    msgShow("SLICER", "PAS DE FICHIER");
}

static int slKeyOf(int slice, bool rev) { return ((slice >> 2) + (rev ? 2 : 0)) * 4 + (slice & 3); }   // the key showing a slice
// a slice played: osc -1 its own voice (a slice hit again restarts its own), at UINT32_MAX now, else on the audio clock (the run)
static void slPlay(int slice, bool rev, int key, uint32_t at = UINT32_MAX, int osc = -1) {
    if (slState < 2 || slice < 0 || slice > 7) return;
    if (at == UINT32_MAX && slChoke) for (int i = 0; i <= 8; i++) if (i != slice) audioStopGranular2(SL_OSC + i);
    if (slWhole) { audioStopGranular2(SL_OSC + 0); slWhole = false; }
    const uint8_t note = (uint8_t)grvClamp(69 + (int)lroundf(slSpd[slice]), 0, 127);
    audioKeyPitchShift(roundf(slPit[slice]));     // (one shifter: the slice played last sets it)
    audioPlayGranular2((uint8_t)(osc >= 0 ? osc : SL_OSC + slice), SL_IDX, (uint8_t)slice, rev, slLevel, slMode == 2 ? 1 : 0, 0, at, note);
    slSel = (int8_t)slice;
    if (key >= 0 && key < 16) {
        slHitMs[key] = millis();
        slHitDur[key] = slMode && at == UINT32_MAX ? 0xFFFFFFFFu
                      : (uint32_t)((slB[slice] - slA[slice]) * slLenMs / exp2f(roundf(slSpd[slice]) / 12.0f));
    }
}
// ---- the run (B3, F1) ----
static const char* const kSlRun[5] = {"MANUEL", "SUITE", "ENVERS", "PING", "ALEA"};
static const char* const kSlDiv[4] = {"1/4", "1/8", "1/16", "1/32"};
static uint32_t slStepMs() { return (uint32_t)(60000.0f / (float)(bpm ? bpm : 120) / (float)(1 << slDiv)); }
static void slRunFrom(int slice) {                // the next step after this slice
    switch (slRun) {
        case 2: slRunPos = (slice + 7) % 8; break;
        case 3: slRunPos = slice + slRunDir; if (slRunPos > 7) { slRunDir = -1; slRunPos = 6; } else if (slRunPos < 0) { slRunDir = 1; slRunPos = 1; } break;
        default: slRunPos = (slice + 1) % 8; break;
    }
}
static void slRunStep(uint32_t at) {
    int s;
    if (slRunLast >= 0 && (int)random(100) < slPRep) s = slRunLast;   // the last slice again (a stutter)
    else {
        s = slRun == 4 ? (int)random(8) : slRunPos;
        if (slRun != 4) slRunFrom(s);
    }
    slRunLast = s;
    slRunSteps++;
    const int osc = slChoke ? SL_RUN_OSC : SL_OSC + s;
    if ((int)random(100) < slPSil) { if (slChoke) audioStopGranular2(SL_RUN_OSC, at); return; }   // a rest (CHOKE: the step before cut)
    const bool rev = (int)random(100) < slPRev;
    const int key = slKeyOf(s, rev);
    slPlay(s, rev, key, at, osc);
    const uint32_t st = slStepMs();
    if (slChoke && slHitDur[key] > st) slHitDur[key] = st;
}
static void slRunStart(bool on) {
    slRunOn = on && slRun && slState >= 2;
    if (!slRunOn) { slStopAll(); return; }
    slStopAll();
    slRunPos = slRun == 2 ? 7 : 0; slRunDir = 1; slRunLast = -1; slRunSteps = 0;
    slRunNext = audioClockMs() + 10;
}
static void slRunTick() {                         // loop(): the steps 15 ms ahead, on the audio clock (exact on the beat)
    if (!slRunOn || slState < 2) return;
    const uint32_t now = audioClockMs();
    if ((int32_t)(slRunNext - now) < -200) slRunNext = now + 5;   // (fell behind: a long pass)
    for (int g = 0; g < 4 && (int32_t)(slRunNext - now) <= 15; g++) { slRunStep(slRunNext); slRunNext += slStepMs(); }
}

static CtrlLabels slLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FICH", "FX", "OPT."};
    return {"-", "DEBUT", "FIN", "VITESSE", "PITCH", "PLAY", "FICH", "FX", "OPT."};
}
static void slEnter(uint8_t prev) {
    (void)prev;
    audioGranular2SetBus(3);                      // the slices through the pitch shifter (straight through at 0)
    audioKeyPitchShift(0.0f);
    if (slState == 0) slBrowseOpen();
}
static void slExit(uint8_t next) {
    (void)next; slRecStop(); slRunOn = false; slStopAll(); slOpt = false; slHelp = -1;
    audioGranular2SetBus(0);
    audioKeyPitchShift(0.0f);
}
static void slPlayBtn() {                         // F1: a run picked: started / stopped; else the whole sample, from slice 1
    if (slRec) { slRecStop(); return; }
    if (slState < 2) return;
    if (slRun) { slRunStart(!slRunOn); msgShow(kSlRun[slRun], slRunOn ? "LANCE" : "ARRET"); return; }
    if (slWhole) { slStopAll(); return; }
    slStopAll();
    audioKeyPitchShift(0.0f);
    audioPlayGranular2(SL_OSC + 0, SL_IDX, 0, false, slLevel, 2, 0, UINT32_MAX, 69);
    slWhole = true;
}
// ---- F4: the options ----
enum { SO_CUTS, SO_DIV, SO_REV, SO_REP, SO_SIL, SO_LVL, SO_RESET, SO_N };
static const char* const kSlOptName[SO_N] = {"COUPES", "DIVISION", "INVERSER", "REPETER", "SILENCE", "NIVEAU", "PORTIONS"};
static void slCutsToggle() {
    if (slState < 2) return;
    slAuto = !slAuto;
    if (slAuto) { audioSlicerDetect(SL_IDX); slState = 2; }
    else { slEqual(); slState = 3; }
    slWins();
    slApply();
    msgShow("COUPES", slAuto ? "DETECTEES" : "EGALES");
}
static void slOptChange(int d) {
    switch (slOptCur) {
        case SO_CUTS: slCutsToggle(); break;
        case SO_DIV: slDiv = (uint8_t)grvClamp((int)slDiv + d, 0, 3); break;
        case SO_REV: slPRev = (uint8_t)grvClamp((int)slPRev + 10 * d, 0, 100); break;
        case SO_REP: slPRep = (uint8_t)grvClamp((int)slPRep + 10 * d, 0, 100); break;
        case SO_SIL: slPSil = (uint8_t)grvClamp((int)slPSil + 10 * d, 0, 100); break;
        case SO_LVL: slLevel = grvClamp(slLevel + 0.05f * d, 0.05f, 1.0f); break;
        default:     // the slices back on the cuts, speed and pitch 0
            slWins(); memset(slSpd, 0, sizeof slSpd); memset(slPit, 0, sizeof slPit); slApply();
            msgShow("PORTIONS", "REINITIALISEES");
            break;
    }
}
static void slOptValue(int i, char* o, size_t n) {
    switch (i) {
        case SO_CUTS: snprintf(o, n, "%s", slAuto ? "DETECTEES" : "EGALES"); break;
        case SO_DIV: snprintf(o, n, "%s", kSlDiv[slDiv]); break;
        case SO_REV: snprintf(o, n, "%d%%", slPRev); break;
        case SO_REP: snprintf(o, n, "%d%%", slPRep); break;
        case SO_SIL: snprintf(o, n, "%d%%", slPSil); break;
        case SO_LVL: snprintf(o, n, "%d%%", (int)lroundf(slLevel * 100.0f)); break;
        default: snprintf(o, n, "REINIT."); break;
    }
}
static void slButton(uint8_t btn, bool pressed) {   // the logical buttons: 1 the files, 3 the options (2 is the FX)
    if (!pressed) return;
    if (slRec && btn != 2) { slRecStop(); return; }   // (the FX stay the FX's)
    if (btn == 1) { slOpt = false; if (slBrowsing) slBrowsing = false; else slBrowseOpen(); }
    if (btn == 3) { slOpt = !slOpt; if (slOpt) slBrowsing = false; }
}
static void slKey(uint8_t row, uint8_t col, bool pressed) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int r = KBD_NOTE_ROWS - 1 - row, c = KBD_COLS - 1 - col;   // r 0 the top row
    const int slice = (r & 1) * 4 + c, key = r * 4 + c;
    const bool rev = r >= 2;
    if (slRec) { if (pressed) slRecStopReq = true; return; }   // (the keys' task: the card's work is slTick()'s, in loop())
    if (slBrowsing) { if (pressed) slBrowsing = false; else return; }
    if (pressed && slOpt) slOpt = false;
    if (pressed) { slPlay(slice, rev, key); if (slRunOn) { slRunFrom(slice); slRunLast = slice; } }
    else if (slMode) { audioStopGranular2(SL_OSC + slice); slHitDur[key] = 0; }
}
static void slFmt(int k, char* o, size_t n, float* norm) {   // the last slice played's own values
    const int s = slSel;
    switch (k) {
        case 0: snprintf(o, n, "%.3fs", slA[s] * slLenMs / 1000.0f); *norm = slA[s]; break;
        case 1: snprintf(o, n, "%.3fs", slB[s] * slLenMs / 1000.0f); *norm = slB[s]; break;
        case 2: snprintf(o, n, "x%.2f", exp2f(roundf(slSpd[s]) / 12.0f)); *norm = (slSpd[s] + 12.0f) / 24.0f; break;
        default: snprintf(o, n, "%+d", (int)lroundf(slPit[s])); *norm = (slPit[s] + 12.0f) / 24.0f; break;
    }
}
static bool slPotLive(int i, char* out, size_t n, float* norm) { if (i < 0 || i > 3 || slState < 2) return false; slFmt(i, out, n, norm); return true; }
static void slPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    if (slState < 2) return;
    static const char* const kName[4] = {"DEBUT", "FIN", "VITESSE", "PITCH"};
    const int s = slSel;
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        switch (k) {
            case 0: slA[s] = grvClamp(slA[s] + d, 0.0f, slB[s] - slMinF()); slApply(); break;
            case 1: slB[s] = grvClamp(slB[s] + d, slA[s] + slMinF(), 1.0f); slApply(); break;
            case 2: slSpd[s] = grvClamp(slSpd[s] + d * 24.0f, -12.0f, 12.0f); break;
            default: slPit[s] = grvClamp(slPit[s] + d * 24.0f, -12.0f, 12.0f); audioKeyPitchShift(roundf(slPit[s])); break;   // (live)
        }
        char vb[16], t[16]; float nm; slFmt(k, vb, sizeof vb, &nm);
        snprintf(t, sizeof t, "%s %d", kName[k], s + 1);
        potPopupShow(t, vb);
    }
}
static bool slEnc(int ea, int eb) {               // true: A taken (the options); else A stays the tempo
    if (slBrowsing) { if (eb) slBrowseMove(eb); return false; }
    if (slOpt) {
        if (eb) slOptCur = (uint8_t)grvClamp((int)slOptCur + eb, 0, SO_N - 1);
        if (ea) { if (slOptCur == SO_CUTS || slOptCur == SO_RESET) slOptChange(1); else for (int i = 0; i < abs(ea) && i < 12; i++) slOptChange(ea > 0 ? 1 : -1); }
        return true;
    }
    if (!eb || slState < 2 || !slLenMs) return false;
    static uint32_t last = 0;
    const uint32_t now = millis();
    const float k = (abs(eb) > 1 || now - last < 40) ? 8.0f : 1.0f; last = now;
    slA[slSel] = grvClamp(slA[slSel] + eb * k / (float)slLenMs, 0.0f, slB[slSel] - slMinF());   // 1 ms a detent
    slApply();
    char v[24]; snprintf(v, sizeof v, "%.3f s", slA[slSel] * slLenMs / 1000.0f);
    char t[16]; snprintf(t, sizeof t, "DEBUT %d", slSel + 1);
    msgShow(t, v);
    return false;
}
static void slPush() {                            // encoder B pushed (the joystick's click on the first board)
    if (slRec) { slRecStop(); return; }
    if (slOpt) { slOptChange(1); return; }
    if (slBrowsing) slBrowsePick(); else slBrowseOpen();
}
static bool slModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3 (acting at their release: held, slBtnHold())
    static const char* const kMode[3] = {"UNE FOIS", "TENU", "BOUCLE"};
    if (slRec) { if (act) slRecStop(); snprintf(lbl, n, "STOP"); return true; }
    if (i == 0) { if (act) { slMode = (uint8_t)((slMode + 1) % 3); msgShow("JEU", kMode[slMode]); } snprintf(lbl, n, "%s", kMode[slMode]); return true; }
    if (i == 1) { if (act) { slChoke = !slChoke; msgShow("CHOKE", slChoke ? "ON" : "OFF"); } snprintf(lbl, n, "%s", slChoke ? "CHK ON" : "CHOKE"); return true; }
    if (i == 2) {   // the run (was the next file, slNextFile(), until 2026-12-07)
        if (act) {
            slRun = (uint8_t)((slRun + 1) % 5);
            if (!slRun && slRunOn) slRunStart(false);
            char t[24]; snprintf(t, sizeof t, "DEROULE %s", kSlRun[slRun]);
            msgShow(t, !slRun ? "LES TOUCHES" : slRunOn ? "EN COURS" : "F1: LANCER");
        }
        snprintf(lbl, n, "%s", kSlRun[slRun]);
        return true;
    }
    return false;
}
static void slBtnHold(int i, bool on) { slHelp = on ? (int8_t)i : (int8_t)-1; }   // B1..B3 held: what it does (main.cpp's hwv2QuickTick())
static void slTick() {
    if (slRec) {
        slRecDrain();
        const float pk = audioInputPeak() / 32768.0f;
        slRecPeak = pk > slRecPeak ? pk : slRecPeak * 0.9f;
        if (slRecN >= kSlRecMax) { slRecStop(); msgShow("SLICER", "60 S: ARRET"); }
        else if (slRecStopReq) slRecStop();
    }
    if (slState == 1) {
        float sec = 0.0f; uint8_t err = 0;
        if (audioGranular2LoadInfo(SL_IDX, &sec, &err) == SAMPLE_FAILED) { slState = 4; msgShow("SLICER", "ERREUR DE LECTURE"); return; }
        if (audioIsGranular2Ready(SL_IDX) && audioComputeGranular2Slices(SL_IDX, 8, nullptr) > 0) {
            audioGranular2SetBoost(SL_IDX, slBoost);
            slLenMs = audioGranular2SampleLenMs(SL_IDX);
            audioGranular2ViewWave(SL_IDX, 0.0f, 1.0f, slWave);
            slEqual();
            if (slAuto) { audioSlicerDetect(SL_IDX); slState = 2; } else slState = 3;
            slApply();
        }
    } else if (slState == 2) {
        float c[9];
        const int r = audioSlicerResult(c);
        if (r != 0) {
            if (r > 0) { memcpy(slCut, c, sizeof slCut); slWins(); } else { slEqual(); msgShow("DETECTION", "COUPES EGALES"); }
            slState = 3;
            slApply();
        }
    }
    if (slState >= 2) audioGranular2ViewWave(SL_IDX, 0.0f, 1.0f, slWave);
    slRunTick();
    if (slBrowsing) {                             // the joystick's Y moves the cursor (HWV2 too since 2026-12-05: as encoder B)
        static uint32_t next = 0;
        const float jy = cachedJoyY / 64.0f;      // (positive: down)
        if (fabsf(jy) < 0.4f) next = 0;
        else if (!next || (int32_t)(millis() - next) >= 0) { slBrowseMove(jy > 0 ? 1 : -1); next = millis() + (next ? 90 : 350); }
    }
}
static void slDrawBrowser(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 7, "SLICER - FICHIER");
    colRect(0, 0, 128, 8, GC_GREEN);
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "%.31s", s_djPath);
    oled.drawStr(0, 15, buf);
    colRect(0, 8, 128, 8, GC_GREY);
    {   // the input instead of a file
        if (slRecLine) { oled.drawBox(0, 16, 128, 8); oled.setDrawColor(0); }
        oled.drawDisc(4, 19, 2);
        oled.drawStr(9, 22, "ENREGISTRER L'ENTREE");
        oled.setDrawColor(1);
        colRect(0, 16, 128, 8, GC_RED);
    }
    for (int i = 0; i < 12; i++) {
        const int e = s_djBrTop + i;
        if (e >= s_djBrN) break;
        const int y = 31 + i * 8;
        if (e == s_djBrCur && !slRecLine) { oled.drawBox(0, y - 7, 128, 8); oled.setDrawColor(0); }
        snprintf(buf, bufN, s_djBrDir[e] ? "[%.28s]" : " %.29s", s_djBr[e]);
        oled.drawStr(1, y - 1, buf);
        oled.setDrawColor(1);
    }
    if (!s_djBrN) oled.drawStr(0, 38, sdReady ? "(DOSSIER VIDE)" : "(PAS DE CARTE SD)");
    colRect(0, 24, 128, 96, GC_WHITE);
    oled.drawStr(0, 127, "ENC B: LISTE  POUSSOIR: CHARGER");
    colRect(0, 120, 128, 8, GC_GREY);
}
static const uint8_t kSlHue[8] = {0, 20, 42, 64, 96, 128, 160, 200};
static void slDraw(char* buf, size_t bufN) {
    if (slBrowsing) { slDrawBrowser(buf, bufN); return; }
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 10); oled.setDrawColor(1);   // (the common header's line)
    const bool hw = s_overlay == OVERLAY_NONE && colBgBegin();
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "%.18s", slRec ? "ENTREE" : slState ? slName : "SLICER");
    oled.drawStr(0, 7, buf);
    const char* st = slRec ? "REC" : slState == 1 ? "CHARGE" : slState == 2 ? "ANALYSE" : slState == 4 ? "ERREUR" : slState ? (slAuto ? "AUTO" : "EGAL") : "VIDE";
    oled.drawStr(127 - oled.getStrWidth(st), 7, st);
    colRect(0, 0, 128, 8, slState == 4 || slRec ? GC_RED : GC_GREEN);
    // the sample (48 px), the 8 slices: their cuts, their numbers, the last one played lit
    const int wy = 8, wh = 48;
    if (slRec) {                                  // recording: the time, the input's level
        const float sec = (millis() - slRecMs) / 1000.0f;
        oled.setFont(u8g2_font_6x10_tf);
        snprintf(buf, bufN, "REC  %d:%04.1f", (int)(sec / 60.0f), fmodf(sec, 60.0f));
        oled.drawStr(64 - oled.getStrWidth(buf) / 2, wy + 18, buf);
        const float db = slRecPeak > 0.0001f ? 20.0f * log10f(slRecPeak) : -60.0f;
        const int w = grvClamp((int)((db + 48.0f) / 48.0f * 110.0f), 0, 110);
        oled.drawFrame(8, wy + 24, 112, 8);
        oled.drawBox(9, wy + 25, w, 6);
        oled.setFont(u8g2_font_4x6_tf);
        oled.drawStr(64 - oled.getStrWidth("TOUCHE / F1 / POUSSOIR: STOP") / 2, wy + 43, "TOUCHE / F1 / POUSSOIR: STOP");
        colRect(0, wy, 128, wh, GC_RED);
    } else if (slState >= 2) {
        const int xs = (int)(slA[slSel] * 128.0f), xe = (int)(slB[slSel] * 128.0f);
        wavePaint(hw, 0, wy, 128, wh, slWave, -1, GC_GREEN, false);
        if (!hw) { oled.setDrawColor(2); oled.drawBox(xs, wy, xe > xs ? xe - xs : 1, 3); oled.setDrawColor(1); }
        else for (int x = xs; x < xe && x < 128; x++) for (int j = 0; j < 3; j++) colBgPx(x, wy + j, GC_WHITE);
        oled.setFont(u8g2_font_4x6_tf);
        for (int i = 0; i < 8; i++) {
            const int x = grvClamp((int)(slStart(i) * 128.0f), 0, 127);
            waveMark(hw, x, wy, wh, i == slSel ? GC_WHITE : GC_CYAN, i != slSel);
            char t[2] = {(char)('1' + i), 0};
            oled.drawStr(grvClamp(x + 2, 0, 124), wy + wh - 1, t);
        }
        if (slState == 2) { oled.setDrawColor(0); oled.drawBox(36, wy + 18, 56, 10); oled.setDrawColor(1); colBgRect(36, wy + 18, 56, 10, GC_UNSET); oled.drawStr(44, wy + 26, "ANALYSE..."); }
    } else {
        oled.setFont(u8g2_font_5x7_tf);
        const char* m = slState == 1 ? "CHARGEMENT..." : slState == 4 ? "ERREUR DE LECTURE" : "F2: UN SAMPLE OU L'ENTREE";
        oled.drawStr(64 - oled.getStrWidth(m) / 2, wy + 26, m);
        colRect(0, wy, 128, wh, slState == 4 ? GC_RED : GC_GREY);
    }
    // the run, the slice picked: its start and length
    oled.setFont(u8g2_font_4x6_tf);
    if (slRun) snprintf(buf, bufN, "%s %s%s", kSlRun[slRun], kSlDiv[slDiv], slRunOn ? " >" : "");
    else snprintf(buf, bufN, "MANUEL%s", slChoke ? " CHOKE" : "");
    oled.drawStr(0, 63, buf);
    if (slState >= 2 && slLenMs) {
        snprintf(buf, bufN, "T%d %.2fs %dms", slSel + 1, slA[slSel] * slLenMs / 1000.0f, (int)lroundf((slB[slSel] - slA[slSel]) * slLenMs));
        oled.drawStr(127 - oled.getStrWidth(buf), 63, buf);
    }
    colRect(0, 56, 128, 8, GC_WHITE);
    // the knobs, in their colours
    for (int k = 0; k < 4; k++) {
        static const char* const kN[4] = {"DEBUT", "FIN", "VIT", "PITCH"};
        char v[12]; float nm; slFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %s %s", GRV_POT_NUM(k), kN[k], v);
        oled.drawStr((k & 1) * 64, 71 + (k >> 1) * 8, buf);
        colRect((k & 1) * 64, 64 + (k >> 1) * 8, 64, 8, GC_POT(k));
    }
    // F1-F4
    const char* fTxt[4] = {slRec || slWhole || slRunOn ? "STOP" : "PLAY", slRec ? "STOP" : "FICH", "FX", "OPT."};
    const bool fOn[4] = {slWhole || slRec || slRunOn, slRec, s_overlay != OVERLAY_NONE, slOpt};
    fKeysDraw(88, fTxt, fOn);
    if (slRec) colRect(0, 88, 64, 8, GC_RED);
    // the 16 keys: slices 1-8, then reversed
    const uint32_t now = millis();
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) {
        const int slice = (r & 1) * 4 + c, key = r * 4 + c;
        char t[8]; snprintf(t, sizeof t, r >= 2 ? "<%d" : "%d>", slice + 1);
        const bool on = slHitDur[key] && now - slHitMs[key] < slHitDur[key];
        keyCell(c, 96 + r * 8, 0, t, on, r >= 2 ? GC_ORANGE : GC_CYAN);
    }
    if (slOpt) {                                  // F4: the options, over the knobs and the keys
        oled.setDrawColor(0); oled.drawBox(0, 56, 128, 72); oled.setDrawColor(1);
        colBgRect(0, 56, 128, 72, GC_UNSET);
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(0, 63, "OPTIONS (F4: FERMER)");
        colRect(0, 56, 128, 8, GC_YELLOW);
        for (int i = 0; i < SO_N; i++) {
            const int y = 71 + i * 7;
            char v[16]; slOptValue(i, v, sizeof v);
            if (i == slOptCur) { oled.drawBox(0, y - 6, 128, 7); oled.setDrawColor(0); }
            oled.drawStr(2, y, kSlOptName[i]);
            oled.drawStr(126 - oled.getStrWidth(v), y, v);
            oled.setDrawColor(1);
        }
        colRect(0, 64, 128, 64, GC_WHITE);
    }
    if (slHelp >= 0) {                            // B1..B3 held: what it does
        static const char* const kHelp[3][6] = {
            {"B1: LE JEU DES TOUCHES", "UNE FOIS: LA PORTION", "  JUSQU'AU BOUT", "TENU: TANT QUE LA TOUCHE", "  EST TENUE", "BOUCLE: EN BOUCLE, TENUE"},
            {"B2: CHOKE", "ON: UNE PORTION COUPE", "  CELLE QUI SONNE", "  (UNE SEULE A LA FOIS)", "OFF: SE SUPERPOSENT", "DEROULE: UN PAS COUPE"},
            {"B3: LE DEROULE (F1)", "SUITE 1>8  ENVERS 8>1", "PING: ALLER-RETOUR", "ALEA: AU HASARD", "UNE PORTION PAR PAS", "F4: PAS, CHANCES"}};
        oled.setDrawColor(0); oled.drawBox(2, 30, 124, 62); oled.setDrawColor(1);
        colBgRect(2, 30, 124, 62, GC_UNSET);
        oled.drawFrame(2, 30, 124, 62);
        oled.setFont(u8g2_font_5x7_tf);
        for (int l = 0; l < 6; l++) oled.drawStr(6, 40 + l * 9, kHelp[slHelp][l]);
        colRect(2, 30, 124, 62, GC_CYAN);
    }
}
static void slLeds() {
    const uint32_t now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4 || slState < 2) continue;
        const int rr = KBD_NOTE_ROWS - 1 - r, cc = KBD_COLS - 1 - c;
        const int slice = (rr & 1) * 4 + cc, key = rr * 4 + cc;
        const bool on = keyState[r][c] || (slHitDur[key] && now - slHitMs[key] < slHitDur[key]);
        leds[li] = CHSV(kSlHue[slice], rr >= 2 ? 150 : 240, on ? 255 : slice == slSel ? 70 : 25);
    }
}
// The runner's metrics (simtSlicer()): 0 the state, 1..9 the cuts as played (ms; 9 the end), 10 the play mode, 11 choke, 12 the slice
// picked, 13 browsing, 14 auto, 15 the sample's length (ms), 16 the browser's cursor
int32_t simtSlicer(int k) {
    if (k >= 1 && k <= 9) return (int32_t)lroundf((k < 9 ? slStart(k - 1) : slCut[8]) * (float)slLenMs);
    switch (k) {
        case 0: return slState;
        case 10: return slMode;
        case 11: return slChoke;
        case 12: return slSel;
        case 13: return slBrowsing;
        case 14: return slAuto;
        case 15: return (int32_t)slLenMs;
        case 16: return s_djBrCur;
        case 17: return slRec;
        case 18: return slRecLine;
        case 19: return (int32_t)lroundf(slBoost * 100.0f);
        case 20: return slRun;
        case 21: return slRunOn;
        case 22: return (int32_t)slRunSteps;
        case 23: return slOpt;
        case 24: return slOptCur;
        case 25: return slHelp;
        case 26: return (int32_t)lroundf(slSpd[slSel]);
        case 27: return (int32_t)lroundf(slPit[slSel]);
        case 28: return (int32_t)lroundf(slB[slSel] * (float)slLenMs);
        case 29: return slDiv;
    }
    return 0;
}
void simtSlicerLoad(const char* path) {
    const char* nm = strrchr(path, '/');
    slLoad(path, nm ? nm + 1 : path);
}
void simtSlicerEnc(int n) { slEnc(0, n); }
void simtSlicerPush() { slPush(); }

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
//   B2         the cut (2026-12-08, the owner: "B2 = choix de découpage du sample, (8/8 en normal/reverse ou 16 normal)"): 8 slices
//              forward on rows 1-2 and reversed on rows 3-4, or 16 slices forward on the 16 keys
//   B3         BREAK (2026-12-08: MODE_BREAK merged in, see slBrk; the next file before, CLEANUP 3a7; CHOKE and the run are F4's)
//   F4         the options: the run (2026-12-07, "laisser dérouler le sample [...] un vrai rythme": MANUEL / SUITE / ENVERS / PING /
//              ALEA, a slice a step on the tempo, F1 starts it), CHOKE (one slice at a time), the cuts, the run's division and
//              chances, the level, the slices reset. B turned / the joystick's Y the line, A turned / the joystick's X the value.
//              B1..B3 held 0.5 s: what they do, in a popup.
//   joystick   (2026-12-08, "utiliser le joystick en SLICER") X: the sounding slices' speed bent live (+-12 semitones, back at the
//              centre); Y: a roll of the last slice played (up forward, down reversed; the further, the faster: 1/8 .. 1/32)
//   live       (2026-12-08, "modifier une section en même temps qu'on la joue") K1-K3 and encoder B move the sounding slice's
//              window and speed as it plays (audioGranular2Live(): the voice goes on, no restart)
//   K1-K4      the last slice played's own START, END, SPEED (varispeed, semitones) and PITCH (semitones, the duration kept: MICRO's
//              shifter on the Pads' bus C, set by the slice played last) (2026-12-07, the owner: "de manière similaire au mode SAMPLE")
//   encoder B  turned: the last slice played's start (1 ms a detent, 8 fast); in F4: the line (A its value); pushed: the files (in
//              them: open / load; in F4: the value +)
// The files are DJ's browser (dj.inc: the same list and folder, ".." to go up).
//
// STONE, GRANU, BREAK and SLICER merged (2026-12-10, the owner: "fusionner les modes STONE, GRANU, BREAK et SLICER : SLICER sera le nom du
// nouveau mode [...] GRANU est un algorithme différent de SLICER, je veux conserver les 2 [...] un mode pitch play, où les 16 touches jouent
// le sample à une fréquence différente, ce que faisait le mode STONE [...] Intégrer le switch de pitch play sur un double clic de F4 [...]
// la possibilité de contrôler le start et end du sample"):
//   encoders A / B  the window's start / end on the file (STONE's: a pixel of the view a detent, 8 fast); the slices are cut in it (300 ms
//              after the last detent: equal or detected in it); F1 alone plays it (looped)
//   B3         the algorithm: PORTIONS (the slices, F4's DEROULE) / BREAK (the generator) / GRANU (GRANU's grains on the window: its buffer
//              holds the whole window, its rate lowered past 2.6 s; K1-K4 TAILLE DENSITE PITCH SPRAY, the rest in F4; the keys = the slices'
//              places, F1 the drone, B1 MAINTIEN, B2 FREEZE)
//   F4 x2      PITCH PLAY (also F4's first line, ON / OFF): the keys in fourths (the GAMME of FX x2), the tonic C4 = the sample's own pitch: PORTIONS stopped, each key
//              plays the window (F4's PITCH: or the slice picked) at its pitch, B1's mode, polyphonic; a run (DEROULE / BREAK) going,
//              the last key held transposes it; GRANU: a grain voice a key (6) at the position
//   F4 CLAVIER  a key while a run goes: AU PAS (BREAK's: held, its slice replaces the next steps; released, the run where it would be)
//              or IMMEDIAT (its slice at once, the run going on from it, its steps counted from that moment)
// The input instead of a file (2026-12-05, the owner: "pouvoir choisir d'enregistrer une entrée audio au lieu de choisir un sample"): the
// browser's first line, "ENREGISTRER L'ENTREE", records the device's input as MICRO sets it (input 1 / 2, gain, channel, noise gate; no
// monitor) to /REC/SLICEnnn.wav with its live .smp (MICRO's SmpLiveWriter: loadable at once), 60 s at most; a key, F1, F2, encoder B's
// push or B1-B3 stops it, and the take is loaded and cut as a file would be, raised to -1 dBFS at playback (audioGranular2SetBoost()).

#define SL_IDX      GRAN2_SLICER_IDX
#define SL_OSC      40              // granular voices 40..47: one per slice (a slice hit again restarts its own)

static uint8_t  slState = 0;        // 0 nothing, 1 loading, 2 looking for the transients, 3 ready, 4 failed
static bool     slBrowsing = false, slAuto = true, slChoke = false, slWhole = false;
static uint8_t  slN = 8;            // B2: 8 slices (forward + reversed) or 16 (forward)
static uint8_t  slMode = 0;         // 0 ONCE, 1 HELD, 2 LOOP
static char     slName[40] = "", slFile[128] = "";
static float    slCut[17];          // the cuts found (fractions of the sample; [slN] its end)
static float    slA[16], slB[16];     // each slice's window (fractions of the sample): start, end (from the cuts, then each its own)
static float    slSpd[16] = {}, slPit[16] = {};   // each slice's speed (semitones, varispeed) and pitch (semitones, the duration kept)
static float    slLevel = 0.9f;
static uint8_t  slRun = 0;          // F4: 0 MANUEL, 1 SUITE, 2 ENVERS, 3 PING, 4 ALEA
static bool     slRunOn = false;
static uint8_t  slDiv = 1;          // the run's step: 1/4 1/8 1/16 1/32
static uint8_t  slPRev = 0, slPRep = 0, slPSil = 0;   // the run's chances (%): a step reversed, the last slice repeated, a rest
static uint32_t slRunNext = 0, slRunSteps = 0;
// BREAK (2026-12-08, the owner: "fusionner SLICER et BREAK : intégré dans SLICER le mode BREAK, accessible via B3, qui permet de lire les
// portions selon des paramètres (Complexe, roll, retrig...). Il faudra garder le RSD/SYNC de BREAK, à intégrer dans F4"): MODE_BREAK's
// generator (BB Gen's slice_select, main.cpp's breakSelectNext()) on SLICER's slices. B3 = the BREAK view: K1-K4 its COMPLEXITE, ANCRE,
// ROLL, RETRIG; F1 starts it (a step every 1/8 by default: F4's DIVISION; SYNC: the sample's length / the slices); a key held forces its
// slice (and direction) at the next step (last pressed first, as BREAK's grid); one voice (each step cuts the one before), its RETRIG
// rolls (2, 3, 4 or 8 hits in the step). F4: SYNC, RSD (a new seed: a new pattern while BOUCLE repeats one), BOUCLE (the generator
// starts again from its seed every 1, 2 or 4 bars: a pattern that repeats; OFF: always new, as BREAK).
static uint8_t  slAlgo = 0;         // B3: 0 PORTIONS, 1 BREAK (its generator), 2 GRANU (2026-12-10)
#define slBrk (slAlgo == 1)
static float    slW0 = 0.0f, slW1 = 1.0f;   // the window on the file (encoders A / B): the slices are cut in it, F1 / PITCH PLAY play it
static uint32_t slWinAt = 0;        // the window moved: cut again 300 ms after the last detent
static bool     slPitch = false;    // F4 twice: PITCH PLAY
static uint8_t  slKeysMode = 0;     // F4 CLAVIER: 0 AU PAS, 1 IMMEDIAT
static bool     slPpSlice = false;  // F4 PITCH: the window (false) or the slice picked
static float    slTransp = 0.0f;    // PITCH PLAY over a run: the last key held's semitones
static uint32_t slF4At = 0;         // F4's last tap (a second one within 350 ms, nothing between: PITCH PLAY)
static uint8_t  slPpId[20]; static int8_t slPpSemis[20]; static uint8_t slPpN = 0;   // PITCH PLAY's keys held (last on top)
static bool     slPjPending = false; // a project loaded its file: its cuts / windows applied once loaded (no detection)
#ifdef GRVEP_HWV2
int hwv2NotesStride();                      // (src/hwv2/hwv2_map.cpp: a row of the NOTES layout, in notes)
#endif
#define SL_WIN      16              // the engine's 17th window: the whole window (GRAN2_MAX_SLICES 17)
// GRANU (the old MODE_GRAIN's engine, audio_engine.cpp's "GRANU" section, on the window)
static float    slgSize = 90.0f, slgDens = 24.0f, slgPitch = 0.0f, slgSpray = 0.05f, slgSpread = 0.3f, slgDetune = 0.0f, slgShape = 0.0f;
static float    slgRev = 0.0f, slgSpeed = 1.0f, slgSpeedKept = 0.25f, slgAtk = 30.0f, slgRel = 600.0f;
static bool     slgHold = false, slgDrone = false, slgOpen = false;   // (MAINTIEN, FREEZE and DRONE went on 2026-12-26: unused)
// GRANU played as BREAK (2026-12-26, the owner: "le mécanisme de Maintien on / off et freeze on / off via B1 et B2 est archaïque, j'aimerais
// que comme pour le mode break, la totalité du sample se joue, et que appuyer sur les touches permette de sélectionner momentanément une
// portion sur laquelle se concentrer / faire varier l'algorithme granulaire [...] un B2 permettant d'avoir plusieurs pages"): F1 (the
// transport) plays the whole window, a playhead at VITESSE (F4 SYNC: the window over 1..16 bars, the playhead set back at their start);
// a key held = the FOCUS (B1): NUAGE (the grains anywhere in its slice), BOUCLE (a playhead of their own looping it), FIGE (at its
// start), SAUT (the playhead jumps there and goes on); the FOCUS page's values (size / density x, pitch +) take over while a key is held,
// and the grains move from the playhead to the slices and back over FONDU (a share of the grains, then all). Stopped, a key held plays
// its slice alone. B2 = the K1-K4 page: GRAIN, LECTURE, FOCUS, ENVELOPPE.
static uint8_t  slgPage = 0, slgFocus = 1, slgBars = 0;      // B2's page; B1's focus 0 NUAGE 1 BOUCLE 2 FIGE 3 SAUT; F4 SYNC (kSlgBars index)
static float    slgFSize = 1.0f, slgFDens = 1.0f, slgFPitch = 0.0f, slgFFade = 120.0f;   // FOCUS: size x, density x, pitch +, FONDU (ms)
static float    slgMorph = 0.0f; static uint32_t slgMorphAt = 0, slgLastMask = 0;
static const uint8_t kSlgBars[6] = {0, 1, 2, 4, 8, 16};
static int      s_slgVisLo = 65535, s_slgVisHi = -1;   // (simtSlicer 53 / 54)
static uint32_t slgSet = 0, slgHeld = 0;          // GRANU's slices: latched (MAINTIEN), held (bits by slice)
static char     slgFile[128] = ""; static float slgW0 = -1.0f, slgW1 = -1.0f;   // what the buffer holds
static int8_t   slgVoKey[6] = {-1, -1, -1, -1, -1, -1}; static uint32_t slgVoAt[6] = {};
static float    slBrkCx = 0.5f, slBrkAnc = 0.5f, slBrkRoll = 0.3f, slBrkRet = 0.15f;   // K1-K4 (BREAK's P4-P7)
static bool     slBrkSync = false;  // F4 SYNC: a step = the sample's length / the slices (BREAK's B4 held)
static uint32_t slBrkSeed = 0x1234567u, slBrkRng = 0x1234567u;
static uint8_t  slBrkLoop = 0;      // F4 BOUCLE: 0 OFF, 1 / 2 / 4 bars
static uint8_t  slBrkCur = 0;       // the slice the generator holds
static uint32_t slBrkCount = 0;     // its steps since F1
static uint32_t slBrkSubAt = 0, slBrkSubStep = 0, slBrkSubHits = 0;
static uint8_t  slBrkSubLeft = 0, slBrkSubSlice = 0;
static bool     slBrkSubRev = false;
static int8_t   slBrkHeld[8]; static bool slBrkHeldRev[8]; static uint8_t slBrkHeldN = 0;   // the keys held (last on top)
// A key tapped and released before the next step still takes it (2026-12-11, the owner: "en SLICER > BREAK, quand j'appuie sur une touche,
// ça force l'algorithme à lire la portion en question": a tap shorter than the step was lost); -1 none
static volatile int8_t slBrkTap = -1; static volatile bool slBrkTapRev = false;
static uint32_t slForcedN = 0; static int8_t slForcedLast = -1;   // (the test runner: steps the keyboard took, the last one's slice)
static bool slKeyForced(int& sl, bool& rev) {      // the step's slice from the keyboard: a key held (last on top), else the last tap (once)
    if (slBrkHeldN) { sl = slBrkHeld[slBrkHeldN - 1]; rev = slBrkHeldRev[slBrkHeldN - 1]; slBrkTap = -1; }
    else {
        const int t = slBrkTap;
        if (t < 0 || t >= slN) return false;
        sl = t; rev = slBrkTapRev; slBrkTap = -1;
    }
    slForcedN++; slForcedLast = (int8_t)sl;
    return true;
}
static int      slRunPos = 0, slRunDir = 1, slRunLast = -1;
static bool     slOpt = false;      // F4: the options
static uint8_t  slOptCur = 0;
static int8_t   slHelp = -1;        // B1..B3 held: its explanation shown
#define SL_RUN_OSC  (SL_OSC + 16)   // the run's voice with CHOKE on (each step cuts the one before, on time)
#define SL_ROLL_OSC (SL_OSC + 17)   // the joystick's roll
static int8_t   slSel = 0;          // the last slice played
static uint32_t slHitMs[16] = {}, slHitDur[16] = {};   // the keys' LEDs: when hit, for how long (ms)
static uint32_t slLenMs = 0;
static uint8_t  slWave[128], slWaveAvg[128];   // (the peaks, the mean levels: wavePaint()'s body, 2026-12-22)
static float    slBoost = 1.0f;     // the loaded sample's voices raised (a recorded take), applied once it is ready
// A REC take (2026-12-27, the owner: "ça bug un peu quand je fais FM1 et/ou DRUMS > record via B1 > utiliser de ce record dans le SLICER.
// Je veux un système robuste et optimisé, qui permet une expérience utilisateur libre et creative"): a take picked while it records waits
// ("PRISE EN COURS", the loader leaves it alone until it is closed) and follows it when it becomes master.wav; it plays at the level it
// was heard (audioRecReplayBoost(), as SAMPL); a loop's steps (its boucle.txt) are the AUTO cuts' grid; the browser offers the last take
// on the line under ENREGISTRER L'ENTREE ("EN COURS P031/master" while it records, then "PRISE P031/master").
static uint16_t slGrid = 0;          // the file is a REC loop of that many steps (0: none)
static bool     slBoostSet = false;  // slBoost given (the input's take, a project): kept when the file is ready
static const char* slErr = "ERREUR DE LECTURE";   // state 4: why
static bool     slTakeLine = false;  // the browser's cursor on the take's line
static char     slTakeOffered[64] = "";   // (the take the browser last put its cursor on)
static uint32_t slSrcGen = 0;        // its source's audioGranular2LoadGen() when it was ready (read again while SLICER was away: cut again)
// recording the input (the browser's first line)
static bool     slRec = false, slRecLine = false;   // recording / the browser's cursor on "ENREGISTRER"
PSRAM_TABLE(slRecW, RecWav);   // (PSRAM: ~420 bytes each)
#define slRecW PSRAM_TAB(slRecW)
//                    // the take's WAV (PARAM's format) and its live .smp (2026-12-25)
static uint32_t slRecN = 0, slRecMs = 0;
static int32_t  slRecPk = 0;
static float    slRecPeak = 0.0f;
#define kSlRecMax (60u * (uint32_t)audioSampleRate())   // (the run-time rate)

static void slWins() { for (int i = 0; i < slN; i++) { slA[i] = slCut[i]; slB[i] = slCut[i + 1]; } }   // the windows back on the cuts
static void slEqual() { for (int i = 0; i <= slN; i++) slCut[i] = slW0 + (slW1 - slW0) * (float)i / slN; slWins(); }
static float slStart(int i) { return slA[i]; }    // slice i's start (fraction)
static float slMinF() { return slLenMs ? 10.0f / (float)slLenMs : 0.002f; }   // a window's shortest: 10 ms
static void slApply() {                           // the windows to the engine
    if (slState < 2) return;
    float a[GRAN2_MAX_SLICES], b[GRAN2_MAX_SLICES];   // the slices, then the window (SL_WIN; the slots between: the window too)
    for (int i = 0; i < GRAN2_MAX_SLICES; i++) { a[i] = i < slN ? slA[i] : slW0; b[i] = i < slN ? slB[i] : slW1; }
    audioSetGranular2Windows(SL_IDX, a, b, GRAN2_MAX_SLICES);
}
static void slRecut() {                           // the slices in the window again: equal, or detected in it
    if (slState < 2) { slEqual(); return; }
    slEqual();
    if (slAuto) { audioSlicerDetect(SL_IDX, slN, slW0, slW1, slGrid); slState = 2; } else slState = 3;
    slApply();
}
static void slgAllOff();
static void slStopAll() { for (int i = 0; i < 24; i++) audioStopGranular2(SL_OSC + i); slWhole = false; slgAllOff(); }
static void slLoad(const char* path, const char* name) {
    slStopAll();
    snprintf(slFile, sizeof slFile, "%s", path);
    snprintf(slName, sizeof slName, "%s", name);
    audioLoadGranular2Source(path, SL_IDX);
    slState = 1; slLenMs = 0; slSel = 0; slRunOn = false; slPjPending = false;
    slW0 = 0.0f; slW1 = 1.0f; slWinAt = 0;
    memset(slSpd, 0, sizeof slSpd); memset(slPit, 0, sizeof slPit);
    memset(slWave, 0, sizeof slWave); memset(slWaveAvg, 0, sizeof slWaveAvg);
    slEqual();
    slBrowsing = false;
    slBoost = 1.0f; slBoostSet = false; slGrid = 0;
    msgShow("SLICER", "CHARGEMENT");
}
// The REC panel's take for the browser's second line: the one recording, else the last one closed (gone from the card: none)
static bool slTakeOk = false;                     // (looked at when the browser opens: SD.exists() is not for the drawing)
static const char* slTakePath() { return !slTakeOk ? "" : g_takeRec[0] ? g_takeRec : g_takeDone; }
static void slTakeName(const char* p, char* o, size_t n) {   // "P031/master" (the header shows 14 letters)
    const char* a = strrchr(p, '/');
    const char* b = a;
    while (b && b > p && b[-1] != '/') b--;
    snprintf(o, n, "%s", b ? b : p);
    char* d = strrchr(o, '.');
    if (d && !strchr(d, '/')) *d = 0;
}
static int slBrRows() { return slTakePath()[0] ? 11 : 12; }   // the list's lines under the top ones
static void slBrFit() {                           // (djBrowseMove() keeps the cursor within 12 lines)
    const int r = slBrRows();
    if (s_djBrCur >= s_djBrTop + r) s_djBrTop = s_djBrCur - r + 1;
}
static void slBrowseOpen() {
    slBrowsing = true;
    slRecLine = slTakeLine = false;
    char d[96] = "/";                             // DJ's list, in the loaded file's folder, on that file
    const char* sl = strrchr(slFile, '/');
    if (sl && sl > slFile) { const size_t n = (size_t)(sl - slFile) < sizeof d - 1 ? (size_t)(sl - slFile) : sizeof d - 1; memcpy(d, slFile, n); d[n] = 0; }
    static uint32_t seen = 0; char pd[40];
    const bool prj = prjBrowseSeed(seen, pd, sizeof pd);   // (a project opened since: its folder, where its sounds are)
    if (prj && (!sl || strncmp(slFile, pd, strlen(pd)))) djBrowseFirst(pd);
    else if (!s_djBrN || !strncmp(s_djPath, "/PROJETS/", 9) || (slFile[0] && strcmp(d, s_djPath))) {   // (a project's folder grows: read again)
        if (!slFile[0] && s_djBrN) snprintf(d, sizeof d, "%s", s_djPath);
        djBrowse(d);
        if (sl) for (int i = 0; i < s_djBrN; i++) if (!strcmp(s_djBr[i], sl + 1)) { s_djBrCur = i; djBrowseMove(0); break; }
    }
    slTakeOk = g_takeRec[0] || (g_takeDone[0] && sdReady && SD.exists(g_takeDone));
    const char* tk = slTakePath();
    if (tk[0] && strcmp(tk, slFile) && strcmp(tk, slTakeOffered)) {   // a take not offered yet: the cursor on it
        slTakeLine = true;
        snprintf(slTakeOffered, sizeof slTakeOffered, "%s", tk);
    } else if (!s_djBrN) slRecLine = true;        // (nothing to load: the input)
    slBrFit();
}
static void slBrowseMove(int d) {                 // the list; above its first entry the last take, then "ENREGISTRER L'ENTREE"
    if (!d) return;
    const int top = slTakePath()[0] ? 2 : 1;      // (the lines above the list: the input, the take)
    int i = slRecLine ? 0 : slTakeLine ? 1 : top + s_djBrCur;
    i = grvClamp(i + d, 0, top + s_djBrN - 1);
    slRecLine = i == 0;
    slTakeLine = top == 2 && i == 1;
    if (i >= top) djBrowseMove(i - top - s_djBrCur);
    else { s_djBrCur = 0; s_djBrTop = 0; }
    slBrFit();
}
// ---- the input recorded instead of a file ----
static void slRecDrain() {
    if (!slRecW.active()) return;
    int16_t* const buf = g_ioScratch;   // (512 frames: 1024 samples in stereo)
    for (int k = 0; k < 16 && slRecN < kSlRecMax; k++) {
        int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        if (slRecN + (uint32_t)n > kSlRecMax) n = (int)(kSlRecMax - slRecN);
        slRecW.write(buf, n);
        slRecN += (uint32_t)n;
    }
}
static volatile bool slRecStopReq = false;      // a key asked the take to stop (slTick() does it)
static void slRecStart() {
    if (!sdReady) { msgShow("SLICER", "PAS DE CARTE SD"); return; }
    slStopAll();
    slBrowsing = false;
    char p[48]; recNewPath("SLICE", p, sizeof p);   // (the open project's folder, else /REC)
    if (!recWavOpen(slRecW, p, true)) { slRecW.abort(); msgShow("SLICER", "ECRITURE IMPOSSIBLE"); return; }
    micApply();                                   // MICRO's input settings (its monitor is off outside MICRO)
    audioRecSource(0);
    if (!audioRecStart(slRecW.channels())) { slRecW.abort(); msgShow("SLICER", "PLUS DE MEMOIRE"); return; }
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
    char p[48]; snprintf(p, sizeof p, "%s", slRecW.path());
    if (slRecN < (audioSampleRate() / 10)) { slRecW.abort(); msgShow("SLICER", "TROP COURT"); return; }   // (under 0.1 s)
    int32_t pk = 0;
    if (!slRecW.finish(&pk)) {   // a write lost: thrown away, not loaded broken
        Serial.printf("[SLICER] %s: %lu writes failed or wrong when read back, take removed\n", p, (unsigned long)slRecW.errors());
        slRecW.remove();
        msgShow("CARTE", "ECRITURE PERDUE: REESSAYER");
        return;
    }
    Serial.printf("[SLICER] %lu samples recorded, peak %ld\n", (unsigned long)slRecN, (long)pk);
    slLoad(p, recBase(p));
    slBoost = pk > 0 ? grvClamp(29205.0f / (float)pk, 1.0f, 64.0f) : 1.0f;   // -1 dBFS at playback
    slBoostSet = true;
}
static void slBrowsePick() {                      // the cursor's entry: the input recorded, a folder opened, a file loaded
    if (slRecLine) { slRecStart(); return; }
    if (slTakeLine) {                             // the REC panel's take (recording: it waits for its end)
        const char* tk = slTakePath();
        if (!tk[0]) return;
        char path[64], nm[40];
        snprintf(path, sizeof path, "%s", tk);
        slTakeName(path, nm, sizeof nm);
        slTakeLine = false;
        slLoad(path, nm);
        return;
    }
    char p[96];
    if (!djEntryPath(p, sizeof p)) return;
    if (!strcmp(s_djBr[s_djBrCur], "..") || s_djBrDir[s_djBrCur]) { djOpen(); return; }
    slLoad(p, s_djBr[s_djBrCur]);
}

static int slKeyOf(int slice, bool rev) { return slN == 16 ? slice : ((slice >> 2) + (rev ? 2 : 0)) * 4 + (slice & 3); }   // the key showing a slice
static void slKeySlice(int key, int& slice, bool& rev) {   // key 0 the top row's left: its slice
    if (slN == 16) { slice = key; rev = false; return; }
    const int r = key >> 2;
    slice = (r & 1) * 4 + (key & 3); rev = r >= 2;
}
static float   slBend = 0.0f;                     // the joystick's X: semitones added to every slice's speed
static uint8_t slNoteOf(int slice) {               // a slice's note (69: its own speed); SL_WIN the window's
    return (uint8_t)grvClamp(69 + (int)lroundf((slice < 16 ? slSpd[slice] : 0.0f) + slBend + slTransp), 0, 127);
}
// What each voice plays (the live edits go to the voices playing the slice edited): its slice and direction, -1 silent
static int8_t  slVoSlice[24];                     // (voices 40..63: the slices / PITCH PLAY's keys, the run, the roll, PITCH PLAY's 17..19)
static bool    slVoRev[24];
static int8_t  slVoSemis[24];                     // PITCH PLAY: the key's semitones over the slice's note
static uint32_t slVoUntil[24];                    // until when it may sound (millis(); the held modes: until the release)
static uint32_t slLiveMask = 0;                   // the voices to send again (slLiveSend(), every 30 ms at most)
static void slLiveSlice(int slice) {              // a slice edited: the voices playing it
    const uint32_t now = millis();
    for (int o = 0; o < 24; o++) if (slVoSlice[o] == slice && (int32_t)(slVoUntil[o] - now) > 0) slLiveMask |= 1u << o;
}
static void slLiveSend() {
    static uint32_t last = 0;
    const uint32_t now = millis();
    if (!slLiveMask || now - last < 30) return;
    last = now;
    for (int o = 0; o < 24; o++) if (slLiveMask & (1u << o)) {
        const int sl = slVoSlice[o];
        if (sl >= 0 && (sl < slN || sl == SL_WIN) && (int32_t)(slVoUntil[o] - now) > 0)
            audioGranular2Live((uint8_t)(SL_OSC + o), SL_IDX, (uint8_t)sl, slVoRev[o], slMode == 2 ? 1 : 0,
                               (uint8_t)grvClamp((int)slNoteOf(sl) + slVoSemis[o], 0, 127));
    }
    slLiveMask = 0;
}
// a slice played: osc -1 its own voice (a slice hit again restarts its own), at UINT32_MAX now, else on the audio clock (the run)
static void slPlay(int slice, bool rev, int key, uint32_t at = UINT32_MAX, int osc = -1, int semis = 0) {
    if (slState < 2 || slice < 0 || (slice >= slN && slice != SL_WIN)) return;
    const int o = osc >= 0 ? osc : SL_OSC + slice;
    if (at == UINT32_MAX && slChoke && !slPitch) for (int i = 0; i < 24; i++) if (SL_OSC + i != o) { audioStopGranular2(SL_OSC + i); slVoSlice[i] = -1; }
    if (slWhole) { audioStopGranular2(SL_RUN_OSC); slWhole = false; }
    const uint8_t note = (uint8_t)grvClamp((int)slNoteOf(slice) + semis, 0, 127);
    if (currentMode == MODE_SLICER) audioKeyPitchShift(slice < 16 ? roundf(slPit[slice]) : 0.0f);   // (one shifter: the slice played last sets it;
                                                  //  not MICRO's from the pattern in the background)
    audioPlayGranular2((uint8_t)o, SL_IDX, (uint8_t)slice, rev, slLevel, slMode == 2 ? 1 : 0, 0, at, note);
    const float a0 = slice < 16 ? slA[slice] : slW0, b0 = slice < 16 ? slB[slice] : slW1;
    const uint32_t dur = slMode && at == UINT32_MAX ? 0xFFFFFFFFu
                       : (uint32_t)((b0 - a0) * slLenMs / exp2f((float)(note - 69) / 12.0f));
    if (o >= SL_OSC && o < SL_OSC + 24) {
        slVoSlice[o - SL_OSC] = (int8_t)slice; slVoRev[o - SL_OSC] = rev; slVoSemis[o - SL_OSC] = (int8_t)semis;
        slVoUntil[o - SL_OSC] = dur == 0xFFFFFFFFu ? millis() + 0x7FFFFFFFu : millis() + dur + 250;   // (a run's step: ahead by 15 ms)
    }
    if (slice < 16) slSel = (int8_t)slice;
    if (key >= 0 && key < 16) {
        slHitMs[key] = millis();
        slHitDur[key] = dur;
    }
}
// ---- SLICER's sequencer (2026-12-22, the owner: "je veux que B1 et B2 soit utilisé pour les play et rec classique dans les patterns,
// on utilise déja le clic encodeur pour sélectionné le sample"; picked: a sequencer of its own, as FM1's): 4 patterns of 16..64 steps,
// 2 slices a step (each its length in steps, reversed or not), on the shared clock (slqStepPlay() from the shared step block: it plays
// in the background as FM1's). F1 = PLAY (the shared clock), F2 = REC: playing, a PORTIONS key lands on the nearest step (its length
// from its release); stopped, step entry at the cursor (the same slice there again: taken off). The patterns: F4's MOTIF / EFFACER;
// the length: BEAT's PAS (F2 twice) or F2 held + JY. TENU / BOUCLE (B1) stop each slice after its length, 1 FOIS lets it end. ----
#define SLQ_PATS  4
#define SLQ_STEPS 64
#define SLQ_POLY  2
struct SlqStep { uint8_t ev[SLQ_POLY], len[SLQ_POLY], skip; };   // ev: 0 none, else 1 + the slice (0..15), 0x40 reversed
struct SlqMem  { SlqStep st[SLQ_PATS][SLQ_STEPS]; uint8_t len[SLQ_PATS]; };   // ~1.3 KB, PSRAM
static SlqMem*  slqMem = nullptr;
static uint8_t  slqCur = 0;
static int8_t   slqQueued = -1;
static uint32_t slqOrg = 0, slqStepCount = 0, slqHits = 0;
static bool     slqRec = false;
static uint8_t  slqCursor = 0, slqStepAt = 255, slqHeld = 0, slqStep = 0;
static unsigned long slqLastMs = 0;
static uint32_t slqClrAt = 0;                      // F4 EFFACER pushed once: pushed again within 3 s clears
static int8_t   slqOnOsc[8] = {-1, -1, -1, -1, -1, -1, -1, -1}; static uint8_t slqOnLeft[8];   // the slices the pattern holds (TENU / BOUCLE): their voice, steps left
struct SlqRecKey { uint8_t step, slot; uint32_t start; bool on; };
static SlqRecKey slqRecKey[16];

static bool slqEnsure() {
    if (slqMem) return true;
    slqMem = (SlqMem*)smpBigAlloc(sizeof(SlqMem));
    if (!slqMem) return false;
    memset(slqMem, 0, sizeof(SlqMem));
    memset(slqMem->len, 16, sizeof slqMem->len);
    memset(slqOnOsc, -1, sizeof slqOnOsc);
    return true;
}
static int slqLen() { return slqMem ? slqMem->len[slqCur] : 16; }
static uint8_t slqPos() { const uint32_t a = seqAbsStep(); return (uint8_t)((a >= slqOrg ? a - slqOrg : 0) % slqLen()); }
static void slqAllOff() {
    for (int i = 0; i < 8; i++) if (slqOnOsc[i] >= 0) { audioStopGranular2((uint8_t)slqOnOsc[i]); slqOnOsc[i] = -1; }
}
static bool slqFilled(int p) {
    if (!slqMem) return false;
    for (int s = 0; s < slqMem->len[p]; s++) for (int k = 0; k < SLQ_POLY; k++) if (slqMem->st[p][s].ev[k]) return true;
    return false;
}
static void slqPatClear() {
    if (!slqEnsure()) return;
    slqAllOff();
    memset(slqMem->st[slqCur], 0, sizeof slqMem->st[slqCur]);
    slqCursor = 0;   // (its length kept)
    char b[24]; snprintf(b, sizeof b, "MOTIF %d EFFACE", slqCur + 1);
    msgShow("SLICER", b);
}
static void slqPatStep(int d) {
    if (!slqEnsure()) return;
    const int base = slqQueued >= 0 ? slqQueued : slqCur;
    const uint8_t p = (uint8_t)((base + d + SLQ_PATS) % SLQ_PATS);
    if (drum2Playing && p != slqCur) slqQueued = (int8_t)p;
    else { slqQueued = -1; slqCur = p; slqCursor = 0; }
}
// From the shared tick, at each new step.
static void slqStepPlay() {
    if (!slqMem) return;
    if (drum2Step == 0 && slqQueued >= 0) { slqCur = (uint8_t)slqQueued; slqQueued = -1; slqOrg = seqAbsStep(); }
    slqStepCount++;
    slqLastMs = millis();
    for (int i = 0; i < 8; i++) if (slqOnOsc[i] >= 0 && --slqOnLeft[i] == 0) { audioStopGranular2((uint8_t)slqOnOsc[i]); slqOnOsc[i] = -1; }
    slqStep = slqPos();
    if (psGated(MODE_SLICER, 0)) return;   // PISTES: not one of the project's tracks
    SlqStep& st = slqMem->st[slqCur][slqStep];
    for (int k = 0; k < SLQ_POLY; k++) {
        if (!st.ev[k]) continue;
        if (st.skip & (1 << k)) { st.skip &= (uint8_t)~(1 << k); continue; }   // just recorded ahead: it already sounds
        const int slice = (st.ev[k] & 0x3F) - 1;
        const bool rev = st.ev[k] & 0x40;
        if (slState < 2 || slice < 0 || slice >= slN) continue;
        slPlay(slice, rev, slKeyOf(slice, rev));
        slqHits++;
        if (slMode) {                              // TENU / BOUCLE: stopped after its length
            const int o = SL_OSC + slice;
            int f = -1;
            for (int i = 0; i < 8; i++) if (slqOnOsc[i] == o) f = i;
            for (int i = 0; i < 8 && f < 0; i++) if (slqOnOsc[i] < 0) f = i;
            if (f >= 0) { slqOnOsc[f] = (int8_t)o; slqOnLeft[f] = st.len[k] ? st.len[k] : 1; }
        }
    }
}
// Every slTick() / loop() pass: the transport stopped, the pattern's slices end; started, the pattern from its start.
static void slqPoll() {
    static bool was = false;
    if (was && !drum2Playing) slqAllOff();
    if (!drum2Playing && slqQueued >= 0) { slqCur = (uint8_t)slqQueued; slqQueued = -1; }
    if (!was && drum2Playing) slqOrg = seqAbsStep();
    was = drum2Playing;
}
static void slqRecToggle() {
    if (!slqEnsure()) return;
    slqRec = !slqRec;
    if (slqRec && !drum2Playing) { slqHeld = 0; slqStepAt = 255; slqCursor = (uint8_t)(slqCursor % slqLen()); }
    msgShow("REC", slqRec ? (drum2Playing ? "EN DIRECT" : "PAS A PAS") : "OFF");
}
static void slqLenChange(bool twice) {
    if (!slqEnsure()) return;
    const int len = slqLen();
    if (twice ? len >= SLQ_STEPS : len <= 16) { bigPopupShow("SLICER  LONGUEUR", twice ? "64 PAS" : "16 PAS", twice ? "LE MAXIMUM" : "LE MINIMUM"); return; }
    bool back = false;
    if (twice) {
        for (int s = len; s < len * 2 && !back; s++) for (int k = 0; k < SLQ_POLY; k++) back |= slqMem->st[slqCur][s].ev[k] != 0;
        if (!back) memcpy(&slqMem->st[slqCur][len], &slqMem->st[slqCur][0], sizeof(SlqStep) * len);
    }
    slqMem->len[slqCur] = (uint8_t)(twice ? len * 2 : len / 2);
    slqCursor = (uint8_t)(slqCursor % slqLen());
    seqLenPopup("SLICER", slqLen(), twice, back);
}
static int slqSlot(SlqStep& st, uint8_t ev) {
    for (int k = 0; k < SLQ_POLY; k++) if (st.ev[k] == ev) return k;
    for (int k = 0; k < SLQ_POLY; k++) if (!st.ev[k]) return k;
    return SLQ_POLY - 1;
}
// A PORTIONS key under REC (the keys' task: memory only).
static void slqRecordPress(int key, int slice, bool rev) {
    if (!slqRec || !slqMem || key < 0 || key >= 16) return;
    const uint8_t ev = (uint8_t)((1 + slice) | (rev ? 0x40 : 0));
    if (!drum2Playing) {   // step entry: the first key of a press on the cursor, which moves on; keys pressed meanwhile join it
        if (!slqHeld) {
            SlqStep& c = slqMem->st[slqCur][slqCursor];
            for (int k = 0; k < SLQ_POLY; k++) if (c.ev[k] == ev) {   // already there: taken off, the cursor stays
                c.ev[k] = c.len[k] = 0; c.skip &= (uint8_t)~(1 << k);
                slqStepAt = 255; slqHeld++;
                return;
            }
            slqStepAt = slqCursor; slqCursor = (uint8_t)((slqCursor + 1) % slqLen());
        }
        slqHeld++;
        if (slqStepAt == 255) return;
        SlqStep& st = slqMem->st[slqCur][slqStepAt];
        const int s = slqSlot(st, ev);
        st.ev[s] = ev; st.len[s] = 1; st.skip &= (uint8_t)~(1 << s);
        return;
    }
    const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
    const bool next = millis() - slqLastMs > stepMs / 2;
    const uint8_t at = (uint8_t)((slqStep + (next ? 1 : 0)) % slqLen());
    SlqStep& st = slqMem->st[slqCur][at];
    const int s = slqSlot(st, ev);
    st.ev[s] = ev; st.len[s] = 1;
    if (next) st.skip |= (uint8_t)(1 << s); else st.skip &= (uint8_t)~(1 << s);
    slqRecKey[key] = {at, (uint8_t)s, slqStepCount + (next ? 1u : 0u), true};
}
static void slqRecordRelease(int key) {
    if (key < 0 || key >= 16) return;
    if (slqHeld) slqHeld--;
    SlqRecKey& k = slqRecKey[key];
    if (!k.on || !slqMem) { k.on = false; return; }
    k.on = false;
    uint32_t held = slqStepCount >= k.start ? slqStepCount - k.start : 0;
    const unsigned long stepMs = (unsigned long)(60000.0f / bpmF() / 4.0f);
    if (millis() - slqLastMs > stepMs / 2) held++;
    slqMem->st[slqCur][k.step].len[k.slot] = (uint8_t)grvClamp((int)held, 1, slqLen());
}
static int slqCount() {   // the events of the pattern
    int n = 0;
    if (slqMem) for (int s = 0; s < slqLen(); s++) for (int k = 0; k < SLQ_POLY; k++) n += slqMem->st[slqCur][s].ev[k] != 0;
    return n;
}
// ---- BREAK's generator ----
static float slBrkRand() { uint32_t x = slBrkRng; x ^= x << 13; x ^= x >> 17; x ^= x << 5; slBrkRng = x ? x : 1u; return (float)(slBrkRng >> 8) * (1.0f / 16777216.0f); }
static float slBrkAnchorW(int slice) {             // BB Gen's "Anchor" curve, over the slices (8 points, spread over 16)
    static const float kLocked[8] = {0.0f, 0.5f, 1.0f, 0.7f, 0.0f, 0.5f, 1.0f, 1.2f};
    return (1.0f - slBrkAnc) + kLocked[(slice * 8 / slN) & 7] * slBrkAnc;
}
static int slBrkSelect(int beat) {                 // main.cpp's breakSelectNext() (BB Gen's brk_select_next), on slN slices
    if (slBrkRand() < 1.0f - slBrkRoll) {          // MOVE: a jump weighted by COMPLEXITE x the anchor, else the beat's own slice
        const float w = grvClamp(slBrkCx * slBrkAnchorW(beat), 0.0f, 1.0f);
        if (slBrkRand() < w) return grvClamp((int)(slBrkRand() * slN), 0, slN - 1);
        return beat;
    }
    if (slBrkRand() < 0.05f) return (slBrkCur + 2 + (int)(slBrkRand() * 3.0f)) % slN;   // STAY: an escape 2-4 ahead,
    if (slBrkRand() < 1.0f - grvClamp(slBrkAnchorW(slBrkCur), 0.0f, 1.0f)) return slBrkCur;   // the same again,
    return (slBrkCur + (slBrkRand() < 0.5f ? slN - 1 : 1)) % slN;                        // or a step aside
}
static void slBrkHeldSet(int slice, bool rev, bool on) {   // the keys held: last pressed on top
    for (int i = 0; i < slBrkHeldN; i++) if (slBrkHeld[i] == slice && slBrkHeldRev[i] == rev) {
        for (int j = i; j < slBrkHeldN - 1; j++) { slBrkHeld[j] = slBrkHeld[j + 1]; slBrkHeldRev[j] = slBrkHeldRev[j + 1]; }
        slBrkHeldN--; break;
    }
    if (on && slBrkHeldN < 8) { slBrkHeld[slBrkHeldN] = (int8_t)slice; slBrkHeldRev[slBrkHeldN] = rev; slBrkHeldN++; }
}
static uint32_t slStepMsNow();
static void slBrkStep(uint32_t at) {
    if (slBrkLoop) {                               // BOUCLE: the generator again from its seed every 1 / 2 / 4 bars
        const uint32_t per = (uint32_t)(slBrkLoop == 3 ? 4 : slBrkLoop) * (slBrkSync ? (uint32_t)slN : (4u << slDiv));   // (a bar: 4 x 2^div steps; SYNC: the slices)
        if (slBrkCount % per == 0) { slBrkRng = slBrkSeed; slBrkCur = 0; }
    }
    const int beat = (int)(slBrkCount % slN);
    slBrkCount++;
    slRunSteps++;
    int s; bool rev;
    const bool forced = slKeyForced(s, rev);
    if (forced) slBrkRand();
    else { s = slBrkSelect(beat); rev = slBrkRand() * 100.0f < slPRev; }
    slBrkCur = (uint8_t)s;
    const uint32_t st = slStepMsNow();
    slBrkSubLeft = 0;
    if (slBrkRand() < slBrkRet) {                  // RETRIG: 2, 3, 4 or 8 hits in the step
        static const uint8_t kRates[4] = {2, 3, 4, 8};
        const uint8_t r = kRates[(int)(slBrkRand() * 4.0f) & 3];
        slBrkSubLeft = r - 1; slBrkSubStep = st / r; slBrkSubAt = at + slBrkSubStep; slBrkSubSlice = (uint8_t)s; slBrkSubRev = rev;
    }
    if (!forced && slBrkRand() * 100.0f < slPSil) { audioStopGranular2(SL_RUN_OSC, at); slBrkSubLeft = 0; return; }   // a rest
    const int key = slKeyOf(s, rev);
    slPlay(s, rev, key, at, SL_RUN_OSC);
    if (slHitDur[key] > st) slHitDur[key] = st;
}
static void slBrkSubTick(uint32_t now) {           // the RETRIG's hits, on the audio clock
    for (int g = 0; g < 8 && slBrkSubLeft && (int32_t)(slBrkSubAt - now) <= 15; g++) {
        const float lv = slLevel; slLevel *= 0.85f;
        const int key = slKeyOf(slBrkSubSlice, slBrkSubRev);
        slPlay(slBrkSubSlice, slBrkSubRev, key, slBrkSubAt, SL_RUN_OSC);
        slLevel = lv;
        if (slHitDur[key] > slBrkSubStep) slHitDur[key] = slBrkSubStep;
        slBrkSubAt += slBrkSubStep; slBrkSubLeft--; slBrkSubHits++;
    }
}
// ---- the run (F4's DEROULE or BREAK, F1) ----
static const char* const kSlRun[5] = {"MANUEL", "SUITE", "ENVERS", "PING", "ALEA"};
static const char* const kSlDiv[4] = {"1/4", "1/8", "1/16", "1/32"};
static uint32_t slStepMs() { return (uint32_t)(60000.0f / (float)(bpm ? bpm : 120) / (float)(1 << slDiv)); }
static uint32_t slStepMsNow() {                    // BREAK's SYNC: the sample's length / the slices (each slice whole), 20 ms at least
    if (slBrk && slBrkSync && slLenMs) return slLenMs / slN > 20 ? slLenMs / slN : 20;
    return slStepMs();
}
static void slRunFrom(int slice) {                // the next step after this slice
    switch (slRun) {
        case 2: slRunPos = (slice + slN - 1) % slN; break;
        case 3: slRunPos = slice + slRunDir; if (slRunPos > slN - 1) { slRunDir = -1; slRunPos = slN - 2; } else if (slRunPos < 0) { slRunDir = 1; slRunPos = 1; } break;
        default: slRunPos = (slice + 1) % slN; break;
    }
}
static void slRunStep(uint32_t at) {
    int s;
    if (slRunLast >= 0 && (int)random(100) < slPRep) s = slRunLast;   // the last slice again (a stutter)
    else {
        s = slRun == 4 ? (int)random(slN) : slRunPos;
        if (slRun != 4) slRunFrom(s);
    }
    slRunSteps++;
    int h; bool hr;
    if (slKeyForced(h, hr)) {                     // CLAVIER AU PAS: a key held (or tapped) takes the step (the run goes on under it)
        const int osc = slChoke ? SL_RUN_OSC : SL_OSC + h;
        const int key = slKeyOf(h, hr);
        slPlay(h, hr, key, at, osc);
        const uint32_t st = slStepMs();
        if (slHitDur[key] > st) slHitDur[key] = st;
        return;
    }
    slRunLast = s;
    const int osc = slChoke ? SL_RUN_OSC : SL_OSC + s;
    if ((int)random(100) < slPSil) { if (slChoke) audioStopGranular2(SL_RUN_OSC, at); return; }   // a rest (CHOKE: the step before cut)
    const bool rev = (int)random(100) < slPRev;   // (16 slices: the slice's own key lit)
    const int key = slKeyOf(s, rev);
    slPlay(s, rev, key, at, osc);
    const uint32_t st = slStepMs();
    if (slChoke && slHitDur[key] > st) slHitDur[key] = st;
}
static void slRunStart(bool on) {
    slRunOn = on && (slRun || slBrk) && slAlgo != 2 && slState >= 2;
    slBrkSubLeft = 0;
    if (!slRunOn) { slStopAll(); return; }
    slStopAll();
    slRunPos = slRun == 2 ? slN - 1 : 0; slRunDir = 1; slRunLast = -1; slRunSteps = 0;
    slBrkCount = 0; slBrkCur = 0; slBrkRng = slBrkSeed;
    slRunNext = audioClockMs() + 10;
}
static void slRunTick() {                         // loop(): the steps 15 ms ahead, on the audio clock (exact on the beat)
    if (!slRunOn || slState < 2) return;
    const uint32_t now = audioClockMs();
    if ((int32_t)(slRunNext - now) < -200) slRunNext = now + 5;   // (fell behind: a long pass)
    if (slBrk) slBrkSubTick(now);
    for (int g = 0; g < 4 && (int32_t)(slRunNext - now) <= 15; g++) {
        if (slBrk) slBrkStep(slRunNext); else slRunStep(slRunNext);
        slRunNext += slStepMsNow();
        if (slBrk) slBrkSubTick(now);
    }
}

// ---- GRANU (the algorithm 2): GRANU's engine on the window ----
static float slgPosOf(float f) {                  // a place of the file (fraction) -> the buffer's (the buffer holds the window's start)
    const uint32_t len = audioGrainLen(), rate = audioGrainRate();
    if (!len || !rate || !slLenMs) return 0.0f;
    const float bufFrac = ((float)len / (float)rate) / ((float)slLenMs / 1000.0f);
    return grvClamp((f - audioGrainFrom()) / (bufFrac > 0.0001f ? bufFrac : 0.0001f), 0.0f, 0.999f);
}
static void slgAllOff() {
    slgSet = slgHeld = 0; slgLastMask = 0; slgMorph = 0.0f;
    if (!slgOpen) return;
    audioGrainDroneParts(nullptr, nullptr, 0);
    for (int v = 0; v < 7; v++) audioGrainNote(v, -100);
    for (auto& k : slgVoKey) k = -1;
    slgDrone = false;
}
// The cloud (each pass and at each key): the drone voice (6) plays while the transport does or a key is held; its parts = the slices held
// (kept while FONDU brings the grains back to the playhead after the release), none = the playhead (POSITION 0 + the scan).
static void slgCloud() {
    if (!slgOpen) return;
    const uint32_t held = slgFocus == 3 ? 0u : slgHeld;   // (SAUT: no parts, the playhead jumped)
    if (held) slgLastMask = held;
    else if (slgMorph <= 0.0f || !drum2Playing) slgLastMask = 0;
    const uint32_t m = held ? held : slgLastMask;
    static uint32_t sentM = 0xFFFFFFFFu; static int sentN = -1; static float sentA0 = -1.0f, sentB0 = -1.0f;
    float a[16], b[16]; int n = 0;
    for (int i = 0; i < slN && i < 16 && n < 16; i++) if ((m >> i) & 1) { a[n] = slgPosOf(slA[i]); b[n] = slgPosOf(slB[i]); if (b[n] < a[n]) { const float t = a[n]; a[n] = b[n]; b[n] = t; } n++; }
    if (m != sentM || n != sentN || (n && (a[0] != sentA0 || b[0] != sentB0))) {   // (sent when it changes: BOUCLE's playhead starts again at a new set)
        audioGrainDroneParts(a, b, n);
        sentM = m; sentN = n; sentA0 = n ? a[0] : -1.0f; sentB0 = n ? b[0] : -1.0f;
    }
    audioGrainNote(6, (drum2Playing || slgHeld) ? 0 : -100);
}
static float slgFileOf(float bufF) {              // a place of the buffer (fraction) -> the file's
    const uint32_t len = audioGrainLen(), rate = audioGrainRate();
    if (!len || !rate || !slLenMs) return slW0;
    return audioGrainFrom() + bufF * ((float)len / (float)rate) / ((float)slLenMs / 1000.0f);
}
static float slgSyncSpeed() {                     // SYNC: the window over N bars
    const float win = (slW1 - slW0) * (float)slLenMs / 1000.0f, bar = 240.0f / (float)(bpm ? bpm : 120);
    return slgBars ? win / ((float)kSlgBars[slgBars] * bar) : 0.0f;
}
static float slgSpeedNow() { return slgBars ? slgSyncSpeed() : (fabsf(slgSpeed) < 0.025f ? 0.0f : slgSpeed); }
static void slgPlayheadToStart() { if (slgOpen) audioGrainScanTo(slgPosOf(slW0)); }
// GRANU's buffer holds ~2.6 s at 44.1 kHz (the board's arena). Until 2026-12-11 the window was cut to it in GRANU; the owner: "quand je
// passe de BREAK à GRANU, ça réduit beaucoup la zone utilisé dans mon sample, je veux utilisé la totalité du sample à chaque fois": the
// window is kept, the buffer holds all of it, its frames averaged by 2, 3... (audioGrainLoad(..., fit): the rate lowered, 16 at most).
static void slWinMoved();
static void slgSync() {                           // the buffer: opened in GRANU, the window loaded (again: moved), freed outside
    const bool want = slAlgo == 2 && slState >= 2 && currentMode == MODE_SLICER;
    if (!want) { if (slgOpen) { slgAllOff(); audioGrainOpen(false); slgOpen = false; slgFile[0] = 0; } return; }
    if (!slgOpen) { audioGrainOpen(true); slgOpen = true; slgFile[0] = 0; }
    if (strcmp(slgFile, slFile) || ((slgW0 != slW0 || slgW1 != slW1) && !slWinAt)) {
        snprintf(slgFile, sizeof slgFile, "%s", slFile); slgW0 = slW0; slgW1 = slW1;
        audioGrainLoad(slFile, slW0, slW1, true);
    }
}
static void slgParams() {                         // the settings to the engine (each pass: a sequence lock, cheap)
    if (!slgOpen) return;
    if (slgBars > 5) slgBars = 0; slgFocus &= 3; slgPage &= 3;   // (a project's values)
    const uint32_t now = millis();
    const float dt = slgMorphAt ? (float)(now - slgMorphAt) : 0.0f; slgMorphAt = now;
    const float tgt = slgHeld ? 1.0f : 0.0f;          // FONDU: the focus taken / left
    if (slgFFade < 1.0f) slgMorph = tgt;
    else slgMorph = tgt > slgMorph ? fminf(tgt, slgMorph + dt / slgFFade) : fmaxf(tgt, slgMorph - dt / slgFFade);
    const float m = slgMorph;
    audioGrainFocus(slgFocus == 3 ? 0.0f : drum2Playing ? m : 1.0f, slgFocus == 3 ? 0 : slgFocus);
    const float jy = cachedJoyY / 64.0f;
    audioGrainParams(0.0f, slgSize * powf(slgFSize, m), slgDens * powf(slgFDens, m), slgPitch + slgFPitch * m, slgSpray, slgSpread, slgDetune,
                     slgShape, slgRev, slgSpeedNow(), slLevel, 0.5f, slgAtk, slgRel, slBend, fabsf(jy) < 0.12f ? 0.0f : jy * 0.25f);
}
static int slgVoiceFor(int key) {                 // the key's voice, else a free one, else the oldest
    for (int v = 0; v < 6; v++) if (slgVoKey[v] == key) return v;
    int best = 0;
    for (int v = 0; v < 6; v++) { if (slgVoKey[v] < 0) return v; if ((int32_t)(slgVoAt[v] - slgVoAt[best]) < 0) best = v; }
    return best;
}
static void slgKey(int key, int semis, float pos, bool on) {   // a grain voice (pos < 0: the position, the last slice's)
    if (!slgOpen) return;
    if (on) {
        const int v = slgVoiceFor(key);
        slgVoKey[v] = (int8_t)key; slgVoAt[v] = millis();
        audioGrainNotePos(v, semis, pos);
        return;
    }
    if (slgHold) return;
    for (int v = 0; v < 6; v++) if (slgVoKey[v] == key) { audioGrainNote(v, -100); slgVoKey[v] = -1; }
}
static const char* const kSlgPage[4] = {"GRAIN", "LECTURE", "FOCUS", "ENVELOPPE"};
static const char* const kSlgName[4][4] = {{"TAILLE", "DENSITE", "PITCH", "SPRAY"}, {"VITESSE", "SPREAD", "DETUNE", "ENVERS"},
                                           {"F.TAILLE", "F.DENSITE", "F.PITCH", "FONDU"}, {"FORME", "ATTAQUE", "RELACHE", "NIVEAU"}};
static const char* const kSlgShort[4][4] = {{"TAILLE", "DENS", "PITCH", "SPRAY"}, {"VIT", "SPREAD", "DETUNE", "ENVERS"},
                                            {"F.TAIL", "F.DENS", "F.PIT", "FONDU"}, {"FORME", "ATK", "REL", "NIV"}};
static const char* const kSlgFocus[4] = {"NUAGE", "BOUCLE", "FIGE", "SAUT"};
static float lg2n(float v, float lo, float hi) { return grvClamp(log2f(v / lo) / log2f(hi / lo), 0.0f, 1.0f); }
static void slgFmt(int k, char* o, size_t n, float* norm) {   // the page's K1-K4
    switch (slgPage * 4 + k) {
        case 0: snprintf(o, n, "%dms", (int)lroundf(slgSize)); *norm = lg2n(slgSize, 5.0f, 1000.0f); break;
        case 1: snprintf(o, n, "%.0f/s", slgDens); *norm = lg2n(slgDens, 1.0f, 100.0f); break;
        case 2: snprintf(o, n, "%+d", (int)lroundf(slgPitch)); *norm = (slgPitch + 24.0f) / 48.0f; break;
        case 3: snprintf(o, n, "%d%%", (int)lroundf(slgSpray * 100.0f)); *norm = slgSpray; break;
        case 4: if (slgBars) snprintf(o, n, "SYNC"); else if (slgSpeedNow() == 0.0f) snprintf(o, n, "FIGE"); else snprintf(o, n, "x%.2f", slgSpeed);
                *norm = (slgSpeed + 2.0f) / 4.0f; break;
        case 5: snprintf(o, n, "%d%%", (int)lroundf(slgSpread * 100.0f)); *norm = slgSpread; break;
        case 6: snprintf(o, n, "%dct", (int)lroundf(slgDetune)); *norm = slgDetune / 100.0f; break;
        case 7: snprintf(o, n, "%d%%", (int)lroundf(slgRev * 100.0f)); *norm = slgRev; break;
        case 8: snprintf(o, n, "x%.2f", slgFSize); *norm = lg2n(slgFSize, 0.25f, 4.0f); break;
        case 9: snprintf(o, n, "x%.2f", slgFDens); *norm = lg2n(slgFDens, 0.25f, 4.0f); break;
        case 10: snprintf(o, n, "%+d", (int)lroundf(slgFPitch)); *norm = (slgFPitch + 24.0f) / 48.0f; break;
        case 11: snprintf(o, n, "%dms", (int)lroundf(slgFFade)); *norm = slgFFade / 2000.0f; break;
        case 12: snprintf(o, n, "%d%%", (int)lroundf(slgShape * 100.0f)); *norm = slgShape; break;
        case 13: snprintf(o, n, "%dms", (int)lroundf(slgAtk)); *norm = lg2n(slgAtk, 2.0f, 4000.0f); break;
        case 14: snprintf(o, n, "%dms", (int)lroundf(slgRel)); *norm = lg2n(slgRel, 10.0f, 8000.0f); break;
        default: snprintf(o, n, "%d%%", (int)lroundf(slLevel * 100.0f)); *norm = slLevel; break;
    }
}
static void slgEdit(int k, float d) {             // a knob's move (d: a whole travel = 1)
    switch (slgPage * 4 + k) {
        case 0: slgSize = grvClamp(slgSize * exp2f(d * 7.64f), 5.0f, 1000.0f); break;
        case 1: slgDens = grvClamp(slgDens * exp2f(d * 6.64f), 1.0f, 100.0f); break;
        case 2: slgPitch = grvClamp(slgPitch + d * 48.0f, -24.0f, 24.0f); break;
        case 3: slgSpray = grvClamp(slgSpray + d, 0.0f, 1.0f); break;
        case 4: slgSpeed = grvClamp(slgSpeed + d * 4.0f, -2.0f, 2.0f); break;
        case 5: slgSpread = grvClamp(slgSpread + d, 0.0f, 1.0f); break;
        case 6: slgDetune = grvClamp(slgDetune + d * 100.0f, 0.0f, 100.0f); break;
        case 7: slgRev = grvClamp(slgRev + d, 0.0f, 1.0f); break;
        case 8: slgFSize = grvClamp(slgFSize * exp2f(d * 4.0f), 0.25f, 4.0f); break;
        case 9: slgFDens = grvClamp(slgFDens * exp2f(d * 4.0f), 0.25f, 4.0f); break;
        case 10: slgFPitch = grvClamp(slgFPitch + d * 48.0f, -24.0f, 24.0f); break;
        case 11: slgFFade = grvClamp(slgFFade + d * 2000.0f, 0.0f, 2000.0f); break;
        case 12: slgShape = grvClamp(slgShape + d, 0.0f, 1.0f); break;
        case 13: slgAtk = grvClamp(slgAtk * exp2f(d * 10.97f), 2.0f, 4000.0f); break;
        case 14: slgRel = grvClamp(slgRel * exp2f(d * 9.64f), 10.0f, 8000.0f); break;
        default: slLevel = grvClamp(slLevel + d, 0.0f, 1.0f); break;
    }
}

static CtrlLabels slLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "REC", "FX", "OPT."};
    if (slBrk) return {"-", "COMPLEX", "ANCRE", "ROLL", "RETRIG", "PLAY", "REC", "FX", "OPT."};
    if (slAlgo == 2) return {"-", kSlgName[slgPage][0], kSlgName[slgPage][1], kSlgName[slgPage][2], kSlgName[slgPage][3], "PLAY", "REC", "FX", "OPT."};
    return {"-", "DEBUT", "FIN", "VITESSE", "PITCH", "PLAY", "REC", "FX", "OPT."};
}
static void slEnter(uint8_t prev) {
    (void)prev;
    memset(slVoSlice, -1, sizeof slVoSlice); memset(slVoSemis, 0, sizeof slVoSemis); slLiveMask = 0; slBend = 0.0f;
    slTransp = 0.0f; slPpN = 0; slBrkHeldN = 0; slBrkTap = -1;
    audioGranular2SetBus(3);                      // the slices through the pitch shifter (straight through at 0)
    audioKeyPitchShift(0.0f);
    if (slState == 0) slBrowseOpen();
}
static void slExit(uint8_t next) {
    (void)next; slRecStop(); slRunOn = false; slStopAll(); slOpt = false; slHelp = -1; slBrkHeldN = 0; slBrkTap = -1; slBrkSubLeft = 0; slPpN = 0; slTransp = 0.0f;
    if (slgOpen) { audioGrainOpen(false); slgOpen = false; slgFile[0] = 0; }
    audioGranular2SetBus(0);
    audioKeyPitchShift(0.0f);
}
static void seqTransportToggle(bool local);
// F1 (2026-12-22): PLAY = the shared clock (SLICER's pattern, every sequencer's with it); a run picked (DEROULE, BREAK) follows it
// (slTick()). The window looped by F1 went (PITCH PLAY's keys still loop it); GRANU's drone is F4's DRONE.
static void slPlayBtn() {
    if (slRec) { slRecStop(); return; }
    slqEnsure();
    seqTransportToggle(true);
}
// ---- F4: the options (each algorithm its lines) ----
enum { SO_RUN, SO_SYNC, SO_RSD, SO_BLOOP, SO_CHOKE, SO_CUTS, SO_DIV, SO_REV, SO_REP, SO_SIL, SO_LVL, SO_RESET,
       SO_KEYS, SO_PP, SO_GSPEED, SO_GSPREAD, SO_GDETUNE, SO_GSHAPE, SO_GREV, SO_GATK, SO_GREL, SO_GLONG, SO_PPON,
       SO_PAT, SO_PCLR, SO_GDRONE, SO_GSYNC, SO_N };
static const char* const kSlOptName[SO_N] = {"DEROULE", "BREAK SYNC", "BREAK RSD", "BREAK BOUCLE", "CHOKE", "COUPES", "DIVISION", "INVERSER",
                                             "REPETER", "SILENCE", "NIVEAU", "PORTIONS", "CLAVIER", "PITCH SUR", "VITESSE", "SPREAD",
                                             "DETUNE", "FORME", "ENVERS", "ATTAQUE", "RELACHE", "BUFFER", "PITCH PLAY",
                                             "MOTIF", "EFFACER MOTIF", "DRONE", "SYNC"};
static int slOptList(uint8_t* ids) {              // the lines of the algorithm picked (PITCH PLAY first in each, 2026-12-11: the owner did not find the
                                                  //  double tap)
    static const uint8_t kPor[] = {SO_PPON, SO_RUN, SO_KEYS, SO_CHOKE, SO_CUTS, SO_DIV, SO_REV, SO_REP, SO_SIL, SO_PP, SO_LVL, SO_RESET, SO_PAT, SO_PCLR};
    static const uint8_t kBrk[] = {SO_PPON, SO_SYNC, SO_RSD, SO_BLOOP, SO_KEYS, SO_CUTS, SO_DIV, SO_REV, SO_SIL, SO_PP, SO_LVL, SO_RESET, SO_PAT, SO_PCLR};
    static const uint8_t kGrn[] = {SO_PPON, SO_GSYNC, SO_CUTS, SO_GLONG, SO_PAT, SO_PCLR};   // (the grains' values: B2's pages since 2026-12-26)
    const uint8_t* l = slAlgo == 1 ? kBrk : slAlgo == 2 ? kGrn : kPor;
    const int n = slAlgo == 1 ? (int)sizeof kBrk : slAlgo == 2 ? (int)sizeof kGrn : (int)sizeof kPor;
    memcpy(ids, l, (size_t)n);
    return n;
}
static int slOptId() { uint8_t ids[SO_N]; const int n = slOptList(ids); return ids[grvClamp((int)slOptCur, 0, n - 1)]; }
static int slOptCount() { uint8_t ids[SO_N]; return slOptList(ids); }
static bool slOptOnce(int i) { return i == SO_CUTS || i == SO_RESET || i == SO_CHOKE || i == SO_SYNC || i == SO_RSD || i == SO_KEYS || i == SO_PP || i == SO_GLONG || i == SO_PPON || i == SO_PCLR || i == SO_GDRONE; }   // a push / a toggle
static void slCutsToggle() {
    if (slState < 2) return;
    slAuto = !slAuto;
    slRecut();
    msgShow("COUPES", slAuto ? "DETECTEES" : "EGALES");
}
static void slSetN(uint8_t n) {                   // B2: 8 slices (forward + reversed) or 16 (forward)
    slStopAll();
    slN = n;
    memset(slSpd, 0, sizeof slSpd); memset(slPit, 0, sizeof slPit);
    if (slSel >= slN) slSel = 0;
    if (slRunPos >= slN) slRunPos = 0;
    slRecut();
}
static void slPitchSet(bool on);
static void slOptChange(int d) {
    slF4At = 0;
    switch (slOptId()) {
        case SO_RUN:
            slRun = (uint8_t)((slRun + (d > 0 ? 1 : 4)) % 5);
            if (!slRun && slRunOn) slRunStart(false);
            break;
        case SO_SYNC: slBrkSync = !slBrkSync; msgShow("BREAK SYNC", slBrkSync ? "LONGUEUR / PORTIONS" : "TEMPO"); break;
        case SO_RSD:                               // a new seed (BREAK's B4): a new pattern
            slBrkSeed = (uint32_t)(millis() ^ (micros() << 8) ^ 0x9E3779B9u) | 1u;
            slBrkRng = slBrkSeed;
            msgShow("BREAK RSD", "NOUVEAU MOTIF");
            break;
        case SO_BLOOP: slBrkLoop = (uint8_t)grvClamp((int)slBrkLoop + d, 0, 3); break;
        case SO_GSYNC: slgBars = (uint8_t)((slgBars + d + 6) % 6); if (slgBars && drum2Playing) slgPlayheadToStart(); break;
        case SO_CHOKE: slChoke = !slChoke; break;
        case SO_CUTS: slCutsToggle(); break;
        case SO_DIV: slDiv = (uint8_t)grvClamp((int)slDiv + d, 0, 3); break;
        case SO_REV: slPRev = (uint8_t)grvClamp((int)slPRev + 10 * d, 0, 100); break;
        case SO_REP: slPRep = (uint8_t)grvClamp((int)slPRep + 10 * d, 0, 100); break;
        case SO_SIL: slPSil = (uint8_t)grvClamp((int)slPSil + 10 * d, 0, 100); break;
        case SO_LVL: slLevel = grvClamp(slLevel + 0.05f * d, 0.05f, 1.0f); break;
        case SO_KEYS: slKeysMode ^= 1; slBrkHeldN = 0; slBrkTap = -1; break;
        case SO_PP: slPpSlice = !slPpSlice; break;
        case SO_PPON: slPitchSet(!slPitch); break;
        case SO_PAT: slqPatStep(d); break;
        case SO_PCLR:                              // pushed twice within 3 s
            if (slqClrAt && millis() - slqClrAt < 3000) { slqClrAt = 0; slqPatClear(); }
            else slqClrAt = millis() ? millis() : 1;
            break;
        case SO_GDRONE: if (slgOpen) { slgDrone = !slgDrone; slgCloud(); } break;
        case SO_GSPEED: slgSpeed = grvClamp(roundf((slgSpeed + 0.05f * d) * 20.0f) / 20.0f, -2.0f, 2.0f); if (slgSpeed != 0.0f) slgSpeedKept = slgSpeed; break;
        case SO_GSPREAD: slgSpread = grvClamp(slgSpread + 0.05f * d, 0.0f, 1.0f); break;
        case SO_GDETUNE: slgDetune = grvClamp(slgDetune + 5.0f * d, 0.0f, 100.0f); break;
        case SO_GSHAPE: slgShape = grvClamp(slgShape + 0.05f * d, 0.0f, 1.0f); break;
        case SO_GREV: slgRev = grvClamp(slgRev + 0.05f * d, 0.0f, 1.0f); break;
        case SO_GATK: slgAtk = grvClamp(d > 0 ? slgAtk * 1.25f : slgAtk / 1.25f, 2.0f, 4000.0f); break;
        case SO_GREL: slgRel = grvClamp(d > 0 ? slgRel * 1.25f : slgRel / 1.25f, 10.0f, 8000.0f); break;
        case SO_GLONG: audioGrainLong(!audioGrainIsLong()); slgFile[0] = 0; break;   // (the buffer read again)
        default:     // the slices back on the cuts, speed and pitch 0
            slWins(); memset(slSpd, 0, sizeof slSpd); memset(slPit, 0, sizeof slPit); slApply();
            msgShow("PORTIONS", "REINITIALISEES");
            break;
    }
}
static void slOptValue(int i, char* o, size_t n) {
    switch (i) {
        case SO_RUN: snprintf(o, n, "%s%s", kSlRun[slRun], slRunOn ? " >" : ""); break;
        case SO_SYNC: snprintf(o, n, "%s", slBrkSync ? "ON" : "OFF"); break;
        case SO_RSD: snprintf(o, n, "%04X", (unsigned)(slBrkSeed & 0xFFFF)); break;
        case SO_BLOOP: { static const char* const k[4] = {"OFF", "1 MES", "2 MES", "4 MES"}; snprintf(o, n, "%s", k[slBrkLoop & 3]); break; }
        case SO_CHOKE: snprintf(o, n, "%s", slChoke ? "ON" : "OFF"); break;
        case SO_CUTS: snprintf(o, n, "%s", slAuto ? "DETECTEES" : "EGALES"); break;
        case SO_DIV: snprintf(o, n, "%s", kSlDiv[slDiv]); break;
        case SO_REV: snprintf(o, n, "%d%%", slPRev); break;
        case SO_REP: snprintf(o, n, "%d%%", slPRep); break;
        case SO_SIL: snprintf(o, n, "%d%%", slPSil); break;
        case SO_LVL: snprintf(o, n, "%d%%", (int)lroundf(slLevel * 100.0f)); break;
        case SO_KEYS: snprintf(o, n, "%s", slKeysMode ? "IMMEDIAT" : "AU PAS"); break;
        case SO_PP: snprintf(o, n, "%s", slPpSlice ? "PORTION" : "FENETRE"); break;
        case SO_PPON: snprintf(o, n, "%s", slPitch ? "ON" : "OFF"); break;
        case SO_PAT:
            if (slqQueued >= 0) snprintf(o, n, "%d > %d", slqCur + 1, slqQueued + 1);
            else snprintf(o, n, "%d/%d%s", slqCur + 1, SLQ_PATS, slqFilled(slqCur) ? "" : " VIDE");
            break;
        case SO_PCLR: snprintf(o, n, "%s", slqClrAt && millis() - slqClrAt < 3000 ? "ENCORE: OUI" : "POUSSER"); break;
        case SO_GDRONE: snprintf(o, n, "%s", slgDrone ? "ON" : "OFF"); break;
        case SO_GSYNC: if (slgBars) snprintf(o, n, "%d MES", kSlgBars[slgBars]); else snprintf(o, n, "OFF"); break;
        case SO_GSPEED: if (slgSpeed == 0.0f) snprintf(o, n, "FREEZE"); else snprintf(o, n, "x%.2f", slgSpeed); break;
        case SO_GSPREAD: snprintf(o, n, "%d%%", (int)lroundf(slgSpread * 100.0f)); break;
        case SO_GDETUNE: snprintf(o, n, "%dct", (int)lroundf(slgDetune)); break;
        case SO_GSHAPE: snprintf(o, n, "%d%%", (int)lroundf(slgShape * 100.0f)); break;
        case SO_GREV: snprintf(o, n, "%d%%", (int)lroundf(slgRev * 100.0f)); break;
        case SO_GATK: snprintf(o, n, "%dms", (int)lroundf(slgAtk)); break;
        case SO_GREL: snprintf(o, n, "%dms", (int)lroundf(slgRel)); break;
        case SO_GLONG: {                          // (the rate the window got: lowered when it is long)
            const uint32_t r = audioGrainRate();
            if (audioGrainState() == 3 && r) snprintf(o, n, "%s %uK", audioGrainIsLong() ? "LONG" : "NORM", (unsigned)((r + 500) / 1000));
            else snprintf(o, n, "%s", audioGrainIsLong() ? "LONG" : "NORMAL");
            break;
        }
        default: snprintf(o, n, "REINIT."); break;
    }
}
// PITCH PLAY (F4 twice): the keys in fourths (the NOTES layout, main.cpp's hwv2LayoutFor()), the GAMME's notes
bool slPitchOn() { return slPitch && currentMode == MODE_SLICER; }
static int slSemisOf(int note) { return note - 60 - noteMap.getRoot() - 12 * noteMap.getOctave(); }   // (the tonic of C4 = the sample's own pitch; the
                                                                                                    //  octave other modes left: none here)
static bool slPpRunByKeys = false;                // PITCH PLAY: the run its keys started (stopped with the last key)
static void slPitchSet(bool on) {
    if (slPpRunByKeys) slRunStart(false);
    slStopAll();
    slPitch = on; slPpN = 0; slTransp = 0.0f; slBrkHeldN = 0; slBrkTap = -1; slPpRunByKeys = false;
    msgShow("PITCH PLAY", on ? "ON" : "OFF");
}
static void slButton(uint8_t btn, bool pressed) {   // the logical buttons: 1 REC (the files: encoder B's push since 2026-12-22), 3 the options
    if (!pressed) return;
    if (slRec && btn != 2) { slRecStop(); return; }   // (the FX stay the FX's)
    if (btn == 1) { slOpt = false; slBrowsing = false; slqRecToggle(); }
    if (btn == 3) {                               // F4: the options; twice within 350 ms: PITCH PLAY (the options as they were)
        static bool optBefore = false;
        const uint32_t now = millis();
        if (slF4At && now - slF4At < 350) { slF4At = 0; slOpt = optBefore; slPitchSet(!slPitch); return; }
        slF4At = now ? now : 1; optBefore = slOpt;
        slOpt = !slOpt; if (slOpt) { slBrowsing = false; slOptCur = (uint8_t)grvClamp((int)slOptCur, 0, slOptCount() - 1); }
    }
}
static void slPpHeldSet(uint8_t id, int semis, bool on) {   // PITCH PLAY's keys held over a run: the last one transposes it
    for (int i = 0; i < slPpN; i++) if (slPpId[i] == id) { for (int j = i; j < slPpN - 1; j++) { slPpId[j] = slPpId[j + 1]; slPpSemis[j] = slPpSemis[j + 1]; } slPpN--; break; }
    if (on && slPpN < 20) { slPpId[slPpN] = id; slPpSemis[slPpN] = (int8_t)semis; slPpN++; }
    slTransp = slPpN ? (float)slPpSemis[slPpN - 1] : 0.0f;
    const uint32_t now = millis();                // (the voices sounding take it)
    for (int o = 0; o < 24; o++) if (slVoSlice[o] >= 0 && (int32_t)(slVoUntil[o] - now) > 0) slLiveMask |= 1u << o;
}
// PITCH PLAY: a key = F1 at its pitch, while held (2026-12-11, the owner: "le pitch play disponible pour Portion, Break et Granu, [...] comme
// si on faisait un F1 mais dans 16 notes différentes"): PORTIONS the window looped (F4 PITCH: the slice picked), a voice a key; a run
// (DEROULE, BREAK) started by the first key, transposed by the last one held, stopped when none is held (a run F1 started goes on, at its
// pitch again); GRANU the drone's grains (at POSITION), a voice a key (6).
static void slPitchKey(uint8_t row, uint8_t col, bool pressed) {
    const uint8_t id = (uint8_t)((KBD_COLS - 1 - col) * KBD_NOTE_ROWS + row);   // (NoteMap's index: 0 the bottom-left key)
    const int semis = slSemisOf(noteMap.getMidiNote(row, col));
    if (slAlgo == 2) { slgKey(100 + id, semis, -1.0f, pressed); return; }
    if (slRunOn || slRun || slBrk) {               // a run: the keys transpose it, the first one starts it
        if (pressed && !slRunOn) { slRunStart(true); slPpRunByKeys = slRunOn; slPpN = 0; }
        slPpHeldSet(id, semis, pressed);
        if (!slPpN && slPpRunByKeys) { slPpRunByKeys = false; slRunStart(false); }
        return;
    }
    const int o = SL_OSC + (id < 16 ? id : 17 + (id - 16) % 3);   // (ids 16..18: voices 57..59)
    if (pressed) { const uint8_t m = slMode; slMode = 2; slPlay(slPpSlice ? slSel : SL_WIN, false, -1, UINT32_MAX, o, semis); slMode = m; }   // (looped, as F1)
    else { audioStopGranular2((uint8_t)o); slVoUntil[o - SL_OSC] = millis(); }
}
static void slKey(uint8_t row, uint8_t col, bool pressed) {
    slF4At = 0;
    if (slRec) { if (pressed) slRecStopReq = true; return; }   // (the keys' task: the card's work is slTick()'s, in loop())
    if (slBrowsing) { if (pressed) slBrowsing = false; else return; }
    if (pressed && slOpt) slOpt = false;
    if (slPitch) { if (row < KBD_NOTE_ROWS && col < KBD_COLS && slState >= 2) slPitchKey(row, col, pressed); return; }
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int r = KBD_NOTE_ROWS - 1 - row, c = KBD_COLS - 1 - col;   // r 0 the top row
    const int key = r * 4 + c;
    int slice; bool rev;
    slKeySlice(key, slice, rev);
    if (slAlgo == 2) {                            // GRANU: a key held = the focus on its slice (B1), back to the playhead at its release
        if (slState < 2) return;
        const uint32_t bit = 1u << (slice & 15);
        if (pressed) {
            slgHeld |= bit; slSel = (int8_t)slice; slHitMs[key] = millis(); slHitDur[key] = 0xFFFFFFFFu;
            if (slgFocus == 3) audioGrainScanTo(slgPosOf(slA[slice]));   // SAUT: the playhead there (an atomic: fine on the keys' task)
        } else {
            slHitDur[key] = 0;
            bool other = false;   // (another key on the same slice, held: 8 + 8's reversed row)
            for (int k = 0; k < 16; k++) { int s2; bool r2; slKeySlice(k, s2, r2); if (k != key && s2 == slice && slHitDur[k] == 0xFFFFFFFFu) other = true; }
            if (!other) slgHeld &= ~bit;
        }
        slgCloud();
        return;
    }
    if (slRunOn && slKeysMode == 0) {             // AU PAS: the key held takes the next steps (BREAK's grid, DEROULE too)
        slBrkHeldSet(slice, rev, pressed);
        if (pressed) { slBrkTap = (int8_t)slice; slBrkTapRev = rev; }
        if (pressed) { slSel = (int8_t)slice; slHitMs[key] = millis(); slHitDur[key] = slStepMsNow(); }
        return;
    }
    if (slRunOn) {                                // IMMEDIAT: its slice now, the run on from it, its steps from now
        if (!pressed) return;
        const int osc = slBrk || slChoke ? SL_RUN_OSC : SL_OSC + slice;
        slPlay(slice, rev, key, UINT32_MAX, osc);
        if (slBrk) slBrkCur = (uint8_t)slice; else { slRunFrom(slice); slRunLast = slice; }
        slBrkSubLeft = 0;
        slRunNext = audioClockMs() + slStepMsNow();
        return;
    }
    if (pressed) { slPlay(slice, rev, key); if (slqRec) slqRecordPress(key, slice, rev); }
    else {
        if (slqRec || slqHeld) slqRecordRelease(key);
        if (slMode) { audioStopGranular2(SL_OSC + slice); slHitDur[key] = 0; slVoUntil[slice] = millis(); }
    }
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
static float* slBrkParam(int k) { return k == 0 ? &slBrkCx : k == 1 ? &slBrkAnc : k == 2 ? &slBrkRoll : &slBrkRet; }
static void slBrkFmt(int k, char* o, size_t n, float* norm) { *norm = *slBrkParam(k); snprintf(o, n, "%d%%", (int)lroundf(*norm * 100.0f)); }
static bool slPotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3) return false;
    if (slBrk) { slBrkFmt(i, out, n, norm); return true; }
    if (slAlgo == 2) { slgFmt(i, out, n, norm); return true; }
    if (slState < 2) return false;
    slFmt(i, out, n, norm); return true;
}
static void slPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    if (slBrk) {                                  // BREAK: its generator's COMPLEXITE, ANCRE, ROLL, RETRIG
        static const char* const kB[4] = {"COMPLEXITE", "ANCRE", "ROLL", "RETRIG"};
        for (int k = 0; k < 4; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            float* p = slBrkParam(k);
            *p = grvClamp(*p + d, 0.0f, 1.0f);
            char vb[16]; float nm; slBrkFmt(k, vb, sizeof vb, &nm);
            potPopupShow(kB[k], vb);
        }
        return;
    }
    if (slAlgo == 2) {                            // GRANU: the page's values (B2)
        for (int k = 0; k < 4; k++) {
            const float d = pots[3 + k].rawDelta;
            if (fabsf(d) < 0.0005f) continue;
            slgEdit(k, d);
            char vb[16]; float nm; slgFmt(k, vb, sizeof vb, &nm);
            potPopupShow(kSlgName[slgPage][k], vb);
        }
        return;
    }
    if (slState < 2) return;
    static const char* const kName[4] = {"DEBUT", "FIN", "VITESSE", "PITCH"};
    const int s = slSel;
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        switch (k) {
            case 0: slA[s] = grvClamp(slA[s] + d, 0.0f, slB[s] - slMinF()); slApply(); slLiveSlice(s); break;   // (live: the sounding
            case 1: slB[s] = grvClamp(slB[s] + d, slA[s] + slMinF(), 1.0f); slApply(); slLiveSlice(s); break;   //  slice follows)
            case 2: slSpd[s] = grvClamp(slSpd[s] + d * 24.0f, -12.0f, 12.0f); slLiveSlice(s); break;
            default: slPit[s] = grvClamp(slPit[s] + d * 24.0f, -12.0f, 12.0f); audioKeyPitchShift(roundf(slPit[s])); break;   // (live)
        }
        char vb[16], t[16]; float nm; slFmt(k, vb, sizeof vb, &nm);
        snprintf(t, sizeof t, "%s %d", kName[k], s + 1);
        potPopupShow(t, vb);
    }
}
// The view (STONE's): the whole file, or 3 x the window around it when the window is short (0.5 s at least)
static void slView(float* v0, float* v1) {
    const float w = slW1 - slW0, minW = slLenMs ? 500.0f / (float)slLenMs : 0.05f;
    float vw = 3.0f * w; if (vw < minW) vw = minW;
    if (vw >= 0.75f) { *v0 = 0.0f; *v1 = 1.0f; return; }
    float c = 0.5f * (slW0 + slW1), a = c - 0.5f * vw;
    if (a < 0.0f) a = 0.0f; if (a + vw > 1.0f) a = 1.0f - vw;
    *v0 = a; *v1 = a + vw;
}
static void slWinMoved() {                        // the window moved: the window's voices follow at once, the cuts after the last detent
    slWinAt = millis(); if (!slWinAt) slWinAt = 1;
    if (!slAuto) slEqual();                       // (equal cuts: at once, cheap)
    slApply();
    slLiveSlice(SL_WIN);
    for (int i = 0; i < slN; i++) slLiveSlice(i);
}
static bool slEnc(int ea, int eb) {               // true: A taken (the window's start; the options' value)
    slF4At = 0;
    if (slBrowsing) { if (eb) slBrowseMove(eb); return true; }
    if (slOpt) {
        const int n = slOptCount();
        if (eb) slOptCur = (uint8_t)grvClamp((int)slOptCur + eb, 0, n - 1);
        if (ea) { if (slOptOnce(slOptId())) slOptChange(1); else for (int i = 0; i < abs(ea) && i < 12; i++) slOptChange(ea > 0 ? 1 : -1); }
        return true;
    }
    if ((!ea && !eb) || slState < 2 || !slLenMs) return true;
    static uint32_t last = 0;                     // A the start, B the end: a pixel of the view a detent (8 turned fast)
    const uint32_t now = millis();
    const float k = (abs(ea) + abs(eb) > 1 || now - last < 40) ? 8.0f : 1.0f; last = now;
    float v0, v1; slView(&v0, &v1);
    const float px = (v1 - v0) / 128.0f, minW = 10.0f / (float)slLenMs;
    if (ea) slW0 = grvClamp(slW0 + ea * k * px, 0.0f, slW1 - minW);
    if (eb) slW1 = grvClamp(slW1 + eb * k * px, slW0 + minW, 1.0f);
    slWinMoved();
    char v[28]; snprintf(v, sizeof v, "%.3f - %.3f s", slW0 * slLenMs / 1000.0f, slW1 * slLenMs / 1000.0f);
    msgShow(ea ? "DEBUT" : "FIN", v);
    return true;
}
static void slPush() {                            // encoder B pushed (the joystick's click on the first board)
    if (slRec) { slRecStop(); return; }
    if (slOpt) { slOptChange(1); return; }
    if (slBrowsing) slBrowsePick(); else slBrowseOpen();
}
static const char* const kSlAlgo[3] = {"PORTIONS", "BREAK", "GRANU"};
static bool slModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3 (acting at their release: held, slBtnHold())
    static const char* const kMode[3] = {"UNE FOIS", "TENU", "BOUCLE"};
    if (slRec) { if (act) slRecStop(); snprintf(lbl, n, "STOP"); return true; }
    if (slAlgo == 2 && i == 0) {                  // GRANU: B1 the focus of a key held, B2 K1-K4's page (2026-12-26)
        if (act) { slgFocus = (uint8_t)((slgFocus + 1) % 4); slgCloud(); msgShow("FOCUS", kSlgFocus[slgFocus]); }
        snprintf(lbl, n, "%s", kSlgFocus[slgFocus]);
        return true;
    }
    if (slAlgo == 2 && i == 1) {
        if (act) { slgPage = (uint8_t)((slgPage + 1) % 4); msgShow("PAGE", kSlgPage[slgPage]); }
        snprintf(lbl, n, "%s", slgPage == 3 ? "ENVEL." : kSlgPage[slgPage]);
        return true;
    }
    static const char* const kModeS[3] = {"1 FOIS", "TENU", "BOUCLE"};   // (the strip: "UNE FOIS" ran into B2's label)
    if (i == 0) { if (act) { slMode = (uint8_t)((slMode + 1) % 3); msgShow("JEU", kMode[slMode]); } snprintf(lbl, n, "%s", kModeS[slMode]); return true; }
    if (i == 1) {   // the cut (CHOKE until 2026-12-08: F4 now)
        if (act) { slSetN(slN == 8 ? 16 : 8); msgShow("DECOUPE", slN == 8 ? "8 + 8 INVERSEES" : "16 PORTIONS"); }
        snprintf(lbl, n, "%s", slN == 8 ? "8+8" : "16");
        return true;
    }
    if (i == 2) {   // the algorithm (2026-12-10: PORTIONS / BREAK / GRANU; BREAK alone since 2026-12-08)
        if (act) {
            slRunStart(false); slStopAll();
            slAlgo = (uint8_t)((slAlgo + 1) % 3);
            slBrkHeldN = 0; slBrkTap = -1; slBrkSubLeft = 0; slPpN = 0; slTransp = 0.0f;
            slOptCur = 0;
            msgShow("LECTURE", slAlgo == 1 ? "BREAK - F1: LANCER" : slAlgo == 2 ? "GRANU - F1: LANCER" : "PORTIONS");
            if (slAlgo == 1 && drum2Playing) slRunStart(true);   // (the run follows the transport)
        }
        snprintf(lbl, n, "%s", slAlgo == 0 ? "PORTION" : kSlAlgo[slAlgo]);
        return true;
    }
    return false;
}
// The joystick (2026-12-08): X bends the sounding slices' speed (+-12 semitones, back at the centre), Y rolls the last slice
// played (up forward, down reversed; 1/8, 1/16 then 1/32 of a beat the further it goes), on the audio clock as the run.
// GRANU: X bends the grains, Y scrubs the position (slgParams()).
static uint32_t slRollNext = 0, slRollSteps = 0;
static void slJoy() {
    const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
    const float ax = fabsf(jx) < 0.12f ? 0.0f : (jx - (jx > 0 ? 0.12f : -0.12f)) / 0.88f;
    const float bend = roundf(grvClamp(ax, -1.0f, 1.0f) * 12.0f);
    if (bend != slBend) {                         // a semitone a step: the voices sounding take it
        slBend = bend;
        const uint32_t now = millis();
        for (int o = 0; o < 24; o++) if (slVoSlice[o] >= 0 && (int32_t)(slVoUntil[o] - now) > 0) slLiveMask |= 1u << o;
    }
    if (slAlgo == 2) return;
    const float ay = fabsf(jy);
    if (ay < 0.35f) { slRollNext = 0; return; }
    const int div = ay < 0.6f ? 1 : ay < 0.85f ? 2 : 3;   // 1/8 1/16 1/32
    const uint32_t step = (uint32_t)(60000.0f / (float)(bpm ? bpm : 120) / (float)(1 << div));
    const uint32_t now = audioClockMs();
    if (!slRollNext || (int32_t)(slRollNext - now) < -200) slRollNext = now + 5;
    for (int g = 0; g < 4 && (int32_t)(slRollNext - now) <= 15; g++) {
        const bool rev = jy > 0;                  // (positive: down)
        slPlay(slSel, rev, slKeyOf(slSel, rev), slRollNext, SL_ROLL_OSC);
        slRollSteps++;
        const int key = slKeyOf(slSel, rev);
        if (slHitDur[key] > step) slHitDur[key] = step;
        slRollNext += step;
    }
}
static void slBtnHold(int i, bool on) { slHelp = on ? (int8_t)i : (int8_t)-1; }   // B1..B3 held: what it does (main.cpp's hwv2QuickTick())
// BOUCLEnnn.txt (its tracks' too: BOUCLEnnn_DRUMS.wav), or an older folder's boucle.txt, beside a REC loop (project.inc's pjLoopInfoWrite(): "PAS 16 BPM 120.00 MS 2000"): its steps, when the file is that loop
// (its length within 2 %: a free take recorded in the folder afterwards is not)
static uint16_t slGridOf(const char* path, uint32_t lenMs) {
    if (strncmp(path, "/PROJETS/", 9) || !lenMs) return 0;
    const char* sl = strrchr(path, '/');
    char p[112];
    if (!strncmp(sl + 1, "BOUCLE", 6)) snprintf(p, sizeof p, "%.*s/%.9s.txt", (int)(sl - path), path, sl + 1);
    else snprintf(p, sizeof p, "%.*s/boucle.txt", (int)(sl - path), path);
    File f = SD.open(p, FILE_READ);
    if (!f) return 0;
    char t[64];
    const int n = f.read((uint8_t*)t, sizeof t - 1);
    f.close();
    if (n <= 0) return 0;
    t[n] = 0;
    int steps = 0; float bpm = 0.0f; unsigned long ms = 0;
    if (sscanf(t, "PAS %d BPM %f MS %lu", &steps, &bpm, &ms) != 3 || steps < 1 || steps > 1024 || !ms) return 0;
    const unsigned long d = lenMs > ms ? lenMs - ms : ms - lenMs;
    return d <= ms / 50 + 20 ? (uint16_t)steps : 0;
}
static void slTakeFollow() {   // a REC take picked while it recorded (audio.wav), closed as master.wav beside its tracks
    if (slState != 1 && slState != 4) return;
    if (!g_takeFrom[0] || strcmp(slFile, g_takeFrom) || !strcmp(g_takeFrom, g_takeDone)) return;
    char path[64], nm[40];
    snprintf(path, sizeof path, "%s", g_takeDone);
    slTakeName(path, nm, sizeof nm);
    slLoad(path, nm);
}
static void slTick() {
    if (slRec) {
        slRecDrain();
        const float pk = audioInputPeak() / 32768.0f;
        slRecPeak = pk > slRecPeak ? pk : slRecPeak * 0.9f;
        if (slRecN >= kSlRecMax) { slRecStop(); msgShow("SLICER", "60 S: ARRET"); }
        else if (slRecStopReq) slRecStop();
    }
    if (slState >= 2 && (recWavBusy(slFile) || audioGranular2LoadGen(SL_IDX) != slSrcGen)) {   // its file recorded again (REC's
        slStopAll(); slRunOn = false; slState = 1;                                                     //  panel, the same folder): read again
    }
    slTakeFollow();
    if (slState == 1) {
        float sec = 0.0f; uint8_t err = 0;
        if (audioGranular2LoadInfo(SL_IDX, &sec, &err) == SAMPLE_FAILED) {
            slErr = !SD.exists(slFile) ? "FICHIER ABSENT" : err == KEY_ERR_FORMAT ? "ERREUR: FORMAT" : err == KEY_ERR_EMPTY ? "FICHIER VIDE"
                  : err == KEY_ERR_ALLOC ? "ERREUR: MEMOIRE" : "ERREUR: CARTE SD";
            slState = 4; msgShow("SLICER", slErr); return;
        }
        if (audioIsGranular2Ready(SL_IDX) && audioComputeGranular2Slices(SL_IDX, 8, nullptr) > 0) {
            slLenMs = audioGranular2SampleLenMs(SL_IDX);
            if (!slBoostSet) {   // a REC take at the level it was heard; an input's take of /REC at -1 dBFS (the others are normalised)
                const int32_t pk = audioGranular2Peak(SL_IDX);
                slBoost = recIsOutTake(slFile) ? audioRecReplayBoost()
                        : smpIsTake(slFile) && pk > 0 ? grvClamp(29205.0f / (float)pk, 1.0f, 64.0f) : 1.0f;
            }
            slGrid = slGridOf(slFile, slLenMs);
            slSrcGen = audioGranular2LoadGen(SL_IDX);
            audioGranular2SetBoost(SL_IDX, slBoost);
            slState = 3;
            if (slPjPending) { slPjPending = false; slApply(); }   // (a project's cuts and windows: kept as saved)
            else slRecut();
        }
    } else if (slState == 2) {
        float c[17];
        const int r = audioSlicerResult(c);
        if (r != 0) {
            if (r > 0) { memcpy(slCut, c, (slN + 1) * sizeof(float)); slWins(); } else { slEqual(); msgShow("DETECTION", "COUPES EGALES"); }
            slState = 3;
            slApply();
        }
    }
    if (slWinAt && millis() - slWinAt > 300 && slState != 2) { slWinAt = 0; if (slAuto) slRecut(); }   // (the window settled: cut again)
    if (slState >= 2) { float v0, v1; slView(&v0, &v1); audioGranular2ViewWave(SL_IDX, v0, v1, slWave, slWaveAvg); }
    slgSync();
    {   // GRANU: the transport started = the playhead at the window's start; SYNC: again at each N bars' start
        static bool was = false; static uint32_t bar = 0;
        if (slgOpen && drum2Playing && (!was || (slgBars && g_seqBars != bar && g_seqBars % kSlgBars[slgBars] == 0))) slgPlayheadToStart();
        was = drum2Playing; bar = g_seqBars;
    }
    slgParams();
    if (slAlgo == 2 && !slPitch) slgCloud();   // (each pass: the slices' places follow a recut / the buffer's load, the transport)
    if (slgOpen) {   // (the tests: the grains' places seen since the last read)
        uint16_t pos[24]; uint8_t amp[24];
        const int ng = audioGrainVis(pos, amp, 24);
        for (int i = 0; i < ng; i++) { s_slgVisLo = std::min(s_slgVisLo, (int)pos[i]); s_slgVisHi = std::max(s_slgVisHi, (int)pos[i]); }
    }
    {   // a run (DEROULE, BREAK) follows the shared clock: started / stopped with it (PITCH PLAY's keys may start one while stopped)
        static bool was = false;
        if (drum2Playing != was && (slRun || slBrk)) {
            if (drum2Playing) { if (!slRunOn) slRunStart(true); slPpRunByKeys = false; }   // (a run the keys started: the transport's now)
            else if (slRunOn) { slRunStart(false); slPpRunByKeys = false; }
        }
        was = drum2Playing;
    }
    slRunTick();
    if (seqLenJoy()) {}                           // F2 held + JY: the pattern's length x2 / /2
    else if (slOpt) {                                  // F4: the joystick's Y the line, X the value (as encoders B / A)
        static uint32_t nY = 0, nX = 0;
        const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
        const int dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0, dx = jx > 0.6f ? 1 : jx < -0.6f ? -1 : 0;
        const uint32_t now = millis();
        if (!dy) nY = 0; else if (!nY || (int32_t)(now - nY) >= 0) { slOptCur = (uint8_t)grvClamp((int)slOptCur + dy, 0, slOptCount() - 1); nY = now + (nY ? 150 : 350); }
        if (!dx) nX = 0;
        else if (!nX || (int32_t)(now - nX) >= 0) {
            const bool once = slOptOnce(slOptId());   // (a toggle: once a push)
            if (!once || !nX) slOptChange(once ? 1 : dx);
            nX = now + (nX ? 150 : 350);
        }
    } else if (!slBrowsing && !slRec && slState >= 2 && s_overlay == OVERLAY_NONE) slJoy();
    slLiveSend();
    if (slBrowsing) {                             // the joystick's Y moves the cursor (HWV2 too since 2026-12-05: as encoder B)
        static uint32_t next = 0;
        const float jy = cachedJoyY / 64.0f;      // (positive: down)
        if (fabsf(jy) < 0.4f) next = 0;
        else if (!next || (int32_t)(millis() - next) >= 0) { slBrowseMove(jy > 0 ? 1 : -1); next = millis() + (next ? 90 : 350); }
    }
}
// ---- in projects (2026-12-10, the owner: "ajoute les réglages de SLICER dans les projets"): the file, its window, cuts, each slice's
// settings, the algorithm and every option; a load reloads the file and applies them once it is ready (slPjPending: no detection) ----
struct SlSaved {
    char    file[128], name[40];
    float   boost, w0, w1, cut[17], a[16], b[16], spd[16], pit[16], level;
    uint8_t n, mode, run, div, pRev, pRep, pSil, algo, keys, auto_, choke, ppSlice, brkSync, brkLoop, glong, sel;
    uint32_t brkSeed;
    float   brk[4], g[11];   // BREAK's K1-K4; GRANU's size dens pitch spray spread detune shape rev speed atk rel
};
static void slPjGather(SlSaved& o) {
    memset(&o, 0, sizeof o);
    if (slState == 0 || slState == 4 || slRec) return;   // (no file: an empty name, the load leaves SLICER as it is)
    snprintf(o.file, sizeof o.file, "%s", slFile); snprintf(o.name, sizeof o.name, "%s", slName);
    o.boost = slBoost; o.w0 = slW0; o.w1 = slW1; o.level = slLevel;
    memcpy(o.cut, slCut, sizeof o.cut); memcpy(o.a, slA, sizeof o.a); memcpy(o.b, slB, sizeof o.b);
    memcpy(o.spd, slSpd, sizeof o.spd); memcpy(o.pit, slPit, sizeof o.pit);
    o.n = slN; o.mode = slMode; o.run = slRun; o.div = slDiv; o.pRev = slPRev; o.pRep = slPRep; o.pSil = slPSil; o.algo = slAlgo;
    o.keys = slKeysMode; o.auto_ = slAuto; o.choke = slChoke; o.ppSlice = slPpSlice; o.brkSync = slBrkSync; o.brkLoop = slBrkLoop;
    o.glong = audioGrainIsLong(); o.sel = (uint8_t)slSel; o.brkSeed = slBrkSeed;
    o.brk[0] = slBrkCx; o.brk[1] = slBrkAnc; o.brk[2] = slBrkRoll; o.brk[3] = slBrkRet;
    const float g[11] = {slgSize, slgDens, slgPitch, slgSpray, slgSpread, slgDetune, slgShape, slgRev, slgSpeed, slgAtk, slgRel};
    memcpy(o.g, g, sizeof g);
}
static void slPjApply(SlSaved& o) {
    o.file[127] = 0; o.name[39] = 0;
    if (!o.file[0] || !SD.exists(o.file)) return;   // (none, or gone from the card: SLICER left as it is)
    if (currentMode == MODE_SLICER) { slRunOn = false; slOpt = false; }
    slLoad(o.file, o.name);
    slBrowsing = false;
    slN = o.n == 16 ? 16 : 8;
    slBoost = o.boost > 0.0f && o.boost < 100.0f ? o.boost : 1.0f;
    slBoostSet = true;
    slW0 = grvClamp(o.w0, 0.0f, 1.0f); slW1 = grvClamp(o.w1, slW0, 1.0f);
    memcpy(slCut, o.cut, sizeof slCut); memcpy(slA, o.a, sizeof slA); memcpy(slB, o.b, sizeof slB);
    memcpy(slSpd, o.spd, sizeof slSpd); memcpy(slPit, o.pit, sizeof slPit);
    slLevel = grvClamp(o.level, 0.0f, 1.0f);
    slMode = o.mode % 3; slRun = o.run % 5; slDiv = o.div & 3; slPRev = std::min<uint8_t>(o.pRev, 100); slPRep = std::min<uint8_t>(o.pRep, 100);
    slPSil = std::min<uint8_t>(o.pSil, 100); slAlgo = o.algo % 3; slKeysMode = o.keys & 1; slAuto = o.auto_; slChoke = o.choke;
    slPpSlice = o.ppSlice; slBrkSync = o.brkSync; slBrkLoop = o.brkLoop <= 4 ? o.brkLoop : 0;
    if (audioGrainIsLong() != (bool)o.glong) audioGrainLong(o.glong);
    slSel = (int8_t)(o.sel < slN ? o.sel : 0);
    slBrkSeed = slBrkRng = o.brkSeed ? o.brkSeed : 0x1234567u;
    slBrkCx = o.brk[0]; slBrkAnc = o.brk[1]; slBrkRoll = o.brk[2]; slBrkRet = o.brk[3];
    float* g[11] = {&slgSize, &slgDens, &slgPitch, &slgSpray, &slgSpread, &slgDetune, &slgShape, &slgRev, &slgSpeed, &slgAtk, &slgRel};
    for (int i = 0; i < 11; i++) *g[i] = o.g[i];
    slgFile[0] = 0;
    slPjPending = true;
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
    const char* tk = slTakePath();
    const int rows = slBrRows(), y0 = tk[0] ? 39 : 31;
    if (tk[0]) {   // the REC panel's take: the one recording, else the last one
        char nm[40]; slTakeName(tk, nm, sizeof nm);
        if (slTakeLine) { oled.drawBox(0, 24, 128, 8); oled.setDrawColor(0); }
        oled.drawTriangle(2, 25, 2, 30, 6, 27);
        snprintf(buf, bufN, "%s %.20s", g_takeRec[0] ? "EN COURS" : "PRISE", nm);
        oled.drawStr(9, 30, buf);
        oled.setDrawColor(1);
        colRect(0, 24, 128, 8, GC_YELLOW);
    }
    for (int i = 0; i < rows; i++) {
        const int e = s_djBrTop + i;
        if (e >= s_djBrN) break;
        const int y = y0 + i * 8;
        if (e == s_djBrCur && !slRecLine && !slTakeLine) { oled.drawBox(0, y - 7, 128, 8); oled.setDrawColor(0); }
        snprintf(buf, bufN, s_djBrDir[e] ? "[%.28s]" : " %.29s", s_djBr[e]);
        oled.drawStr(1, y - 1, buf);
        oled.setDrawColor(1);
    }
    if (!s_djBrN) oled.drawStr(0, y0 + 7, sdReady ? "(DOSSIER VIDE)" : "(PAS DE CARTE SD)");
    colRect(0, y0 - 7, 128, rows * 8, GC_WHITE);
    oled.drawStr(0, 127, "ENC B: LISTE  POUSSOIR: CHARGER");
    colRect(0, 120, 128, 8, GC_GREY);
}
static uint8_t slHue(int slice) { return (uint8_t)(slice * (slN == 16 ? 14 : 28)); }   // (8: 0..196, as before; 16 the same span)
static void slDraw(char* buf, size_t bufN) {
    if (slBrowsing) { slDrawBrowser(buf, bufN); return; }
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 10); oled.setDrawColor(1);   // (the common header's line)
    const bool hw = s_overlay == OVERLAY_NONE && colBgBegin();
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "%.14s", slRec ? "ENTREE" : slState ? slName : "SLICER");
    oled.drawStr(0, 7, buf);
    char stb[20];
    if (slState == 3 && !slRec) snprintf(stb, sizeof stb, "%s%s %d", slPitch ? "PITCH " : "", slAlgo == 2 ? "GRANU" : slAlgo == 1 ? "BREAK" : (slAuto ? (slGrid ? "GRILLE" : "AUTO") : "EGAL"), slN);
    const char* st = slRec ? "REC" : slState == 1 ? (recWavBusy(slFile) ? "PRISE" : "CHARGE") : slState == 2 ? "ANALYSE" : slState == 4 ? "ERREUR" : slState ? stb : "VIDE";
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
        float v0, v1; slView(&v0, &v1);           // (the whole file, or 3 x a short window around it)
        const float vs = 128.0f / (v1 - v0 > 0.0001f ? v1 - v0 : 0.0001f);
        auto px = [&](float f) { return grvClamp((int)((f - v0) * vs), 0, 127); };
        const int xs = px(slA[slSel]), xe = px(slB[slSel]), wa = px(slW0), wb = px(slW1);
        wavePaint(hw, 0, wy, 128, wh, slWave, -1, slAlgo == 2 ? GC_VIOLET : GC_GREEN, false, wa, wb, slWaveAvg);
        if (!hw) { oled.setDrawColor(2); oled.drawBox(xs, wy, xe > xs ? xe - xs : 1, 3); oled.setDrawColor(1); }
        else for (int x = xs; x < xe && x < 128; x++) for (int j = 0; j < 3; j++) colBgPx(x, wy + j, GC_WHITE);
        if (slGrid && slGrid <= 128) {            // a REC loop: its steps under the waveform (the beats longer)
            for (int k = 0; k <= slGrid; k++) {
                const float f = (float)k / (float)slGrid;
                if (f < v0 || f > v1) continue;
                const int x = px(f), h = k % 4 ? 2 : 4;
                for (int j = 0; j < h; j++) { if (hw) colBgPx(x, wy + wh - 1 - j, GC_GREY); else oled.drawPixel(x, wy + wh - 1 - j); }
            }
        }
        waveMark(hw, wa, wy, wh, GC_YELLOW); waveMark(hw, wb > 0 ? wb - 1 : 0, wy, wh, GC_YELLOW);   // the window's edges
        if (!hw) { oled.drawVLine(wa, wy, wh); oled.drawVLine(wb > 0 ? wb - 1 : 0, wy, wh); }
        if (slAlgo == 2 && slgOpen && audioGrainState() == 3 && (drum2Playing || slgHeld)) {   // GRANU: the playhead
            const int xp = std::min(px(slgFileOf(audioGrainScan())), 126);
            const uint8_t hc = slgHeld && slgFocus != 3 ? GC_GREY : GC_WHITE;   // (grey: the grains on the focus, the playhead behind)
            waveMark(hw, xp, wy, wh, hc); waveMark(hw, xp + 1, wy, wh, hc);
            oled.drawTriangle(xp - 2, wy, xp + 3, wy, xp, wy + 3);
            if (!hw) { oled.drawVLine(xp, wy, wh); oled.drawVLine(xp + 1, wy, wh); }
        }
        oled.setFont(u8g2_font_4x6_tf);
        for (int i = 0; i < slN; i++) {
            const int x = px(slStart(i));
            waveMark(hw, x, wy, wh, i == slSel ? GC_WHITE : GC_CYAN, i != slSel);
            if (slN == 16 && i != slSel) continue;  // (16: only the picked one's number, they would overlap)
            char t[4]; snprintf(t, sizeof t, "%d", i + 1);
            oled.drawStr(grvClamp(x + 2, 0, 128 - oled.getStrWidth(t)), wy + wh - 1, t);
        }
        if (slState == 2) { oled.setDrawColor(0); oled.drawBox(36, wy + 18, 56, 10); oled.setDrawColor(1); colBgRect(36, wy + 18, 56, 10, GC_UNSET); oled.drawStr(44, wy + 26, "ANALYSE..."); }
    } else {
        oled.setFont(u8g2_font_5x7_tf);
        char lm[28];
        const char* m = slState == 4 ? slErr : slState != 1 ? "CLIC B: UN SAMPLE / L'ENTREE" : lm;
        if (slState == 1) {   // where the load is: the take still recording, its conversion, its reading
            uint8_t pct = 0, err = 0;
            const uint8_t ls = audioGranular2LoadStage(SL_IDX, &pct, &err);
            if (recWavBusy(slFile)) snprintf(lm, sizeof lm, "PRISE EN COURS...");
            else if (ls == KLS_CONVERT) snprintf(lm, sizeof lm, "CONVERSION %u%%", (unsigned)pct);
            else if (ls == KLS_QUEUED) snprintf(lm, sizeof lm, "EN ATTENTE");
            else snprintf(lm, sizeof lm, "CHARGEMENT...");
        }
        oled.drawStr(64 - oled.getStrWidth(m) / 2, wy + 26, m);
        if (slState == 1 && recWavBusy(slFile)) {
            oled.setFont(u8g2_font_4x6_tf);
            const char* m2 = "CHARGE A LA FIN DE LA PRISE";
            oled.drawStr(64 - oled.getStrWidth(m2) / 2, wy + 36, m2);
            oled.setFont(u8g2_font_5x7_tf);
        }
        colRect(0, wy, 128, wh, slState == 4 ? GC_RED : GC_GREY);
    }
    // the run, the slice picked: its start and length
    oled.setFont(u8g2_font_4x6_tf);
    if (slAlgo == 2) { if (slgBars) snprintf(buf, bufN, "%s S%d", kSlgFocus[slgFocus], kSlgBars[slgBars]); else snprintf(buf, bufN, "%s", kSlgFocus[slgFocus]); }
    else if (slBrk) snprintf(buf, bufN, "BREAK %s%s%s", slBrkSync ? "SYNC" : kSlDiv[slDiv], slRunOn ? " >" : "", slBrkLoop ? " BCL" : "");
    else if (slRun) snprintf(buf, bufN, "%s %s%s%s", kSlRun[slRun], kSlDiv[slDiv], slRunOn ? " >" : "", slChoke ? " CHK" : "");
    else if (slBend) snprintf(buf, bufN, "JOY %+d", (int)slBend);
    else snprintf(buf, bufN, "MANUEL%s", slChoke ? " CHOKE" : "");
    // the pattern (2026-12-22): "P1 05/16" (the cursor's step under REC stopped), REC in red; then the algorithm's line
    char sq[20];
    const int sqStep = slqRec && !drum2Playing ? slqCursor : drum2Playing ? slqStep : slqCursor;
    snprintf(sq, sizeof sq, "P%d%s %02d/%d%s", slqCur + 1, slqQueued >= 0 ? ">" : "", sqStep + 1, slqLen(), slqRec ? " REC" : "");
    const int sqW = oled.getStrWidth(sq);
    oled.drawStr(0, 63, sq);
    oled.drawStr(sqW + 4, 63, buf);
    const int lineEnd = sqW + 4 + oled.getStrWidth(buf);
    if (slState >= 2 && slLenMs) {               // the window: its start and length (where there is room)
        snprintf(buf, bufN, "%.2fs +%.2fs", slW0 * slLenMs / 1000.0f, (slW1 - slW0) * slLenMs / 1000.0f);
        if (oled.getStrWidth(buf) > 124 - lineEnd) snprintf(buf, bufN, "+%.2fs", (slW1 - slW0) * slLenMs / 1000.0f);
        if (oled.getStrWidth(buf) <= 124 - lineEnd) oled.drawStr(127 - oled.getStrWidth(buf), 63, buf);
    }
    colRect(0, 56, 128, 8, GC_WHITE);
    colRect(0, 56, sqW + 2, 8, slqRec ? GC_RED : drum2Playing ? GC_YELLOW : GC_ORANGE);
    // the knobs, in their colours
    for (int k = 0; k < 4; k++) {
        static const char* const kN[4] = {"DEBUT", "FIN", "VIT", "PITCH"};
        static const char* const kNB[4] = {"COMPLX", "ANCRE", "ROLL", "RETRIG"};
        char v[12]; float nm;
        if (slBrk) slBrkFmt(k, v, sizeof v, &nm); else if (slAlgo == 2) slgFmt(k, v, sizeof v, &nm); else slFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %s %s", GRV_POT_NUM(k), slBrk ? kNB[k] : slAlgo == 2 ? kSlgShort[slgPage][k] : kN[k], v);
        oled.drawStr((k & 1) * 64, 71 + (k >> 1) * 8, buf);
        colRect((k & 1) * 64, 64 + (k >> 1) * 8, 64, 8, GC_POT(k));
        continue;
        snprintf(buf, bufN, GRV_POT_FMT " %s %s", GRV_POT_NUM(k), kN[k], v);
        oled.drawStr((k & 1) * 64, 71 + (k >> 1) * 8, buf);
        colRect((k & 1) * 64, 64 + (k >> 1) * 8, 64, 8, GC_POT(k));
    }
    // F1-F4
    const char* fTxt[4] = {slRec || drum2Playing ? "STOP" : "PLAY", slRec ? "STOP" : "REC", "FX", slPitch ? "PITCH" : "OPT."};
    const bool fOn[4] = {slRec || drum2Playing, slRec || slqRec, s_overlay != OVERLAY_NONE, slOpt || slPitch};
    fKeysDraw(88, fTxt, fOn);
    if (slRec) colRect(0, 88, 64, 8, GC_RED);
    // the 16 keys: slices 1-8, then reversed (or 16 slices)
    const uint32_t now = millis();
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) {
        const int key = r * 4 + c;
        if (slPitch) {                            // PITCH PLAY: each key's semitones (0: the sample's own pitch)
#ifdef GRVEP_HWV2
            const int idx = (3 - r) * hwv2NotesStride() + c;
#else
            const int idx = (3 - r) * 4 + c;
#endif
            const int sm = slSemisOf(noteMap.getMidiNoteByIdx(idx));
            char t[8]; snprintf(t, sizeof t, "%+d", sm);
            keyCell(c, 96 + r * 8, 0, t, false, sm == 0 ? GC_YELLOW : (sm % 12 == 0 ? GC_ORANGE : GC_VIOLET));
            continue;
        }
        int slice; bool rev;
        slKeySlice(key, slice, rev);
        char t[8]; snprintf(t, sizeof t, slAlgo == 2 ? "G%d" : rev ? "<%d" : "%d>", slice + 1);
        const bool on = slHitDur[key] && now - slHitMs[key] < slHitDur[key];
        keyCell(c, 96 + r * 8, 0, t, on, slAlgo == 2 ? GC_VIOLET : rev ? GC_ORANGE : GC_CYAN);
    }
    if (slOpt) {                                  // F4: the options, over the knobs and the keys
        oled.setDrawColor(0); oled.drawBox(0, 56, 128, 72); oled.setDrawColor(1);
        colBgRect(0, 56, 128, 72, GC_UNSET);
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(0, 63, "OPTIONS (F4: FERMER)");
        colRect(0, 56, 128, 8, GC_YELLOW);
        uint8_t ids[SO_N]; const int no = slOptList(ids);
        const int vis = 9, top = grvClamp((int)slOptCur - vis / 2, 0, no > vis ? no - vis : 0);   // (9 shown, scrolled)
        for (int i = top; i < top + vis && i < no; i++) {
            const int y = 71 + (i - top) * 7;
            char v[16]; slOptValue(ids[i], v, sizeof v);
            if (i == slOptCur) { oled.drawBox(0, y - 6, 128, 7); oled.setDrawColor(0); }
            oled.drawStr(2, y, kSlOptName[ids[i]]);
            oled.drawStr(126 - oled.getStrWidth(v), y, v);
            oled.setDrawColor(1);
        }
        colRect(0, 64, 128, 64, GC_WHITE);
    }
    if (slHelp >= 0) {                            // B1..B3 held: what it does
        static const char* const kHelp[3][6] = {
            {"B1: LE JEU DES TOUCHES", "UNE FOIS: LA PORTION", "  JUSQU'AU BOUT", "TENU: TANT QUE LA TOUCHE", "  EST TENUE", "BOUCLE: EN BOUCLE, TENUE"},
            {"B2: LA DECOUPE", "8+8: 8 PORTIONS EN HAUT,", "  LES MEMES INVERSEES", "  EN BAS", "16: 16 PORTIONS", "  A L'ENDROIT"},
            {"B3: LA LECTURE", "PORTIONS: LES TOUCHES,", "  F4 DEROULE", "BREAK: LE GENERATEUR", "GRANU: LES GRAINS, F1", "F4 X2: PITCH PLAY"}};
        static const char* const kHelpG[2][6] = {   // GRANU's B1 / B2
            {"B1: LE FOCUS D'UNE TOUCHE", "NUAGE: GRAINS DANS LA CASE", "BOUCLE: LA CASE BOUCLEE", "FIGE: FIGE A SON DEBUT", "SAUT: LA TETE Y SAUTE", "PAGE FOCUS: SES REGLAGES"},
            {"B2: LA PAGE DE K1-K4", "GRAIN: TAILLE DENS PITCH", "LECTURE: VITESSE SPREAD..", "FOCUS: PENDANT UNE TOUCHE", "ENVELOPPE: FORME ATK REL", "  ET LE NIVEAU"}};
        const char* const* h = slAlgo == 2 && slHelp < 2 ? kHelpG[slHelp] : kHelp[slHelp];
        oled.setDrawColor(0); oled.drawBox(2, 30, 124, 62); oled.setDrawColor(1);
        colBgRect(2, 30, 124, 62, GC_UNSET);
        oled.drawFrame(2, 30, 124, 62);
        oled.setFont(u8g2_font_5x7_tf);
        for (int l = 0; l < 6; l++) oled.drawStr(6, 40 + l * 9, h[l]);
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
        if (slPitch) {                            // PITCH PLAY: the notes (the NOTES layout's LED mapping): the tonic brighter
            if (slState < 2) continue;
            const int sm = slSemisOf(noteMap.getMidiNote((uint8_t)r, (uint8_t)c));
            leds[li] = keyState[r][c] ? CRGB(255, 255, 255) : CHSV(slAlgo == 2 ? 200 : 140, 220, (sm % 12 + 12) % 12 == 0 ? 90 : 25);
            continue;
        }
        if (c < KBD_COLS - 4 || slState < 2) continue;
        const int rr = KBD_NOTE_ROWS - 1 - r, cc = KBD_COLS - 1 - c;
        const int key = rr * 4 + cc;
        int slice; bool rev;
        slKeySlice(key, slice, rev);
        const bool on = keyState[r][c] || (slHitDur[key] && now - slHitMs[key] < slHitDur[key]);
        leds[li] = CHSV(slHue(slice), rev ? 150 : 240, on ? 255 : slice == slSel ? 70 : 25);
    }
}
// The runner's metrics (simtSlicer()): 30 the slices (8 / 16), 31 the joystick's bend, 32 the roll's hits, 100 + i slice i's start; 0 the state, 1..9 the cuts as played (ms; 9 the end), 10 the play mode, 11 choke, 12 the slice
// picked, 13 browsing, 14 auto, 15 the sample's length (ms), 16 the browser's cursor
int32_t simtSlicer(int k) {
    if (k >= 1 && k <= 9) return (int32_t)lroundf((k < 9 ? slStart(k - 1) : slCut[slN]) * (float)slLenMs);   // (9: the end)
    if (k >= 100 && k < 100 + 16) return (int32_t)lroundf(slStart(k - 100) * (float)slLenMs);   // any slice's start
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
        case 30: return slN;
        case 31: return (int32_t)slBend;
        case 32: return (int32_t)slRollSteps;
        case 33: return slBrk;
        case 34: return slBrkSync;
        case 35: return (int32_t)(slBrkSeed & 0xFFFF);
        case 36: return slBrkLoop;
        case 37: return (int32_t)slBrkSubHits;
        case 38: return (int32_t)lroundf(slBrkCx * 100.0f);
        case 39: return slBrkCur;
        case 40: return (int32_t)slStepMsNow();
        case 41: return slAlgo;
        case 42: return slPitch;
        case 43: return (int32_t)lroundf(slW0 * (float)slLenMs);   // the window (ms)
        case 44: return (int32_t)lroundf(slW1 * (float)slLenMs);
        case 45: return slKeysMode;
        case 46: return (int32_t)lroundf(slTransp);
        case 47: return slgOpen ? (int32_t)audioGrainState() : -1;
        case 48: return slOptId();
        case 49: return (int32_t)slForcedN;
        case 50: return slForcedLast;
        case 51: return slgFocus;                        // GRANU: the focus (B1), the slices held
        case 52: return __builtin_popcount(slgHeld);
        case 55: return slqCur;                         // the sequencer (2026-12-22): the pattern, its events, its length, REC, the cursor,
        case 56: return slqCount();                     //  the steps' hits played, slice+1 of the cursor's step's first event (0 none)
        case 57: return slqLen();
        case 58: return slqRec;
        case 59: return slqCursor;
        case 60: return (int32_t)slqHits;
        case 61: return slqMem ? (slqMem->st[slqCur][slqCursor].ev[0] & 0x3F) : 0;
        case 62: { int m = 0; if (slqMem) for (int st = 0; st < slqLen(); st++) for (int q = 0; q < SLQ_POLY; q++) if (slqMem->st[slqCur][st].ev[q]) m = std::max(m, (int)slqMem->st[slqCur][st].len[q]); return m; }
        case 63: return slgPage;                         // GRANU (2026-12-26): B2's page, SYNC's bars, the playhead (x 1000 of the buffer; -1 closed), FONDU's share x 1000, the speed x 100
        case 64: return kSlgBars[slgBars];
        case 65: return slgOpen ? (int32_t)lroundf(audioGrainScan() * 1000.0f) : -1;
        case 66: return (int32_t)lroundf(slgMorph * 1000.0f);
        case 67: return (int32_t)lroundf(slgSpeedNow() * 100.0f);
        case 68: return slGrid;                          // a REC take (2026-12-27): the loop's steps (its grid), the cursor on the browser's
        case 69: return slTakeLine;                      //  take line, the take's name compared (1: the file loaded is g_takeDone)
        case 70: return g_takeDone[0] && !strcmp(slFile, g_takeDone);
        case 53: case 54: {   // the grains' places in the buffer since the last read (slTick() keeps them): the lowest, the highest (x 1000)
            const int lo = s_slgVisLo, hi = s_slgVisHi;
            if (k == 54) { s_slgVisLo = 65535; s_slgVisHi = -1; }   // (read lo then hi: the window starts again)
            return hi < 0 ? -1 : (k == 53 ? lo : hi) * 1000 / 65534;
        }
    }
    return 0;
}
void simtSlicerLoad(const char* path) {
    const char* nm = strrchr(path, '/');
    slLoad(path, nm ? nm + 1 : path);
}
void simtSlicerEnc(int n) { slEnc(0, n); }
void simtSlicerPush() { slPush(); }

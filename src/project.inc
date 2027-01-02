// REC and LOAD (2026-12-04, the owner: "une fonctionnalité REC dans tous les modes, qui permet de choisir d'enregistrer sur la carte sd :
// l'audio, la config actuelle (l'instrument choisi, le pattern édité, les paramètres, les automations de paramètres...), un screenshot de
// l'écran actuel" + "un mode LOAD qui vient charger une config, et qui nous place dans le dernier mode sélectionné"; picked: B1 + B3
// together open REC, a config is the whole project).
//
// THE OPEN PROJECT (2027-01-02, the owner: "un gestionnaire de projet un peu mieux [...] quand j'enregistre une config, ça me crée un
// dossier spécifique à cette config, ou si j'enregistre des samples, ces samples vont dans ce dossier [...] réutilisant ces samples pour
// d'autres modes [...] quand on enregistre une config, on enregistre aussi un screenshot"): one folder, /PROJETS/Pnnn/, stays open (g_prjNum,
// main.cpp) from its first save or its load until NOUVEAU or another load. In it: projet.grv (the config; projet.bak the one before),
// ecran.bmp, nom.txt, infos.txt (for a computer: the name, the mode, the tempo, the sounds used from elsewhere), and every recording made
// since, whatever the mode (recNewPath(): MIC, IN, LOOP, SLICE, GRAIN, MIX; the panel's PRISE and BOUCLE with its tracks). The sounds a
// config uses that were recorded elsewhere (/REC, another project) are copied in at its save (pjCopyTick()).
//
// REC (HWV2: B1 + B3 pressed together, hwv2QuickTick()): a panel over the mode, B1 the AUDIO (the output: started, stopped by B1 again
// from the panel; twice: one loop), B2 the CONFIG with the SCREEN (the next frame without the panel, a 24-bit BMP), B3 NOUVEAU (the
// project closed: the next save makes another folder). A key, an F key or encoder A's push closes it.
// The project file: "GRVPROJ1", then entries [name length u8][name][size u32][bytes], each a variable of the table below (kPj[]): a
// load reads the entries it knows whose size has not changed and skips the others (a later firmware reads an older file, a struct
// that grew is left at its value). After the load, the engines are told (FX chain, mixer, FM instruments and knobs, METAL / MACHINE /
// SIREN pads, the sequencers' live patterns, ALEA / SAMPS / SAMPL's files) and the saved mode is entered.
// Not saved: DJ's files and windows (SLICER's are, 2026-12-10, LOOP's too, 2027-01-02), DR2 /
// I303's own state, the settings (PARAM: flash).

#define PJ_DIR "/PROJETS"
#define s_pjNum g_prjNum                       // the open project's folder (-1: none)
static bool     s_pjOpen = false;
static bool     s_pjCfgDone = false, s_pjShotDone = false;
static volatile bool s_pjRec = false;          // the audio being recorded
PSRAM_TABLE(s_pjRecW, RecWav);   // the take's WAV (PARAM's format, 2026-12-25; PSRAM: ~420 bytes)
#define s_pjRecW PSRAM_TAB(s_pjRecW)
//
static volatile uint32_t s_pjRecN = 0;
static uint32_t s_pjRecMs = 0;
static int      s_pjRecNum = -1;
// One loop (2026-12-23, the owner: "si je double clic sur B1 pour lancer un enregistrement audio, je veux que ça lance un enregistrement,
// mais d'une seule boucle sur les 8, 16, 32 ou 64 step. on devra donc attendre le début de la prochaine 0/x pour enregistrer jusqu'à x/x"):
// B1 tapped twice in the panel = the free recording the first tap started is dropped, the take waits for the mode's pattern to come back
// to its step 1 (or the transport to start), then records exactly its length (L steps at the tempo) and stops on its own.
static volatile uint8_t s_pjLoop = 0;          // 0 none, 1 waiting for 0/L, 2 recording the loop
static int      s_pjLoopLen = 16;              // L, steps
static uint32_t s_pjLoopN = 0;                 // its length in samples
static char     s_pjRecPath[48] = "";
// A loop's tracks (2026-12-24, the owner: "si jamais il y a plusieurs pistes, je veux qu'il y ai un .wav master, et un .wav par pistes
// jouées"): at the loop's start, the MASTER buses heard while it waited (the loop's length + 1.5 s; nothing heard: the transport starts
// with it, every bus) are recorded beside the master, each into piste_NAME.wav; at the end the silent ones are removed, and with two
// tracks or more left the master is master.wav (else audio.wav alone, as before).
PSRAM_TABLE(s_pjStemW, RecWav[MIX_COUNT]);   // the loop's tracks (mono, at PARAM's rate)
#define s_pjStemW PSRAM_TAB(s_pjStemW)
//
static int      s_pjStemKept = -1;
static int16_t* s_pjStemBuf = nullptr;         // [512 frames][tracks] + a track's 512 (PSRAM, while one loop records)
static const char* const kPjStemName[MIX_COUNT] = { "ONDE", "DRUMS", "SAMPLES", "SERUM", "FM1", "DX7", "RACK", "SIREN" };
static volatile bool s_pjShotWant = false, s_pjShotReady = false;
static bool     s_pjShotAsk = false;            // the next frame drawn is without the panel, then captured (pjDraw())
static uint8_t* s_pjShot = nullptr;            // 128 x 160 palette indexes, 4 bits each (10 KB, taken for one screenshot, freed after)
static char     s_pjMsg[24] = "";
static char     s_pjName[16] = "";              // the open project's name (drawn when its folder is made)

// ---- MODE_LOAD's list (also the REC panel's 4th choice) ----
#define LD_MAX 64
PSRAM_TABLE(s_ldNum, int16_t[LD_MAX]);
#define s_ldNum PSRAM_TAB(s_ldNum)
PSRAM_TABLE(s_ldMode, char[LD_MAX][12]);
#define s_ldMode PSRAM_TAB(s_ldMode)
PSRAM_TABLE(s_ldHas, uint8_t[LD_MAX]);          // bit 0 the screen
#define s_ldHas PSRAM_TAB(s_ldHas)
PSRAM_TABLE(s_ldName, char[LD_MAX][16]);       // its name (nom.txt: "LOUP ROUGE"; empty: none)
#define s_ldName PSRAM_TAB(s_ldName)
static int      s_ldN = 0, s_ldCur = 0;
static int      s_ldPrev = -2;                  // the screen read for (s_ldCur)
static uint16_t* s_ldPrevImg = nullptr;         // its 128 x 160 RGB565 (PSRAM, shared with the capture's buffer)
static bool     s_ldPrevOk = false;

// ---- what a project holds ----
static bool    pjFxOn[FX_GRID];      // F3's cells on (2026-12-23: their modules and values in "fxCells")
static uint8_t pjFxOrd[sizeof(fxOrderList)], pjFxOrdN = 0;
static int     pjFeKnob[FM_TRACKS][4];
PSRAM_TABLE(pjSmpPath, char[KBD_NOTE_ROWS][KBD_COLS][96]);   // (3 KB: PSRAM, as the other tables of the UI)
#define pjSmpPath PSRAM_TAB(pjSmpPath)
static uint8_t pjMode = 0;
static bool    s_pjMicGot = false;   // the project held SAMPL's keys (a project saved before 2026-12-10 did not: the keys left as they are)
static char    pjModeName[12];
PSRAM_TABLE(pjSlicer, SlSaved);   // SLICER's file and settings (2026-12-10; 0.9 KB: PSRAM)
#define pjSlicer PSRAM_TAB(pjSlicer)
static bool    s_pjSlGot = false;
PSRAM_TABLE(pjLoop, LpSaved);     // LOOP's layers and window (2027-01-02)
#define pjLoop PSRAM_TAB(pjLoop)
static bool    s_pjLpGot = false;
static bool    s_pjFxGot = false;   // the project holds F3's cells (2026-12-23)
struct PjVar { const char* name; void* (*ptr)(bool load); uint32_t size; };
#define PJV(x)          {#x, [](bool) -> void* { return (void*)&(x); }, (uint32_t)sizeof(x)}
#define PJM(nm, get, n) {nm, [](bool ld) -> void* { get }, (uint32_t)(n)}
static const PjVar kPj[] = {
    PJV(pjMode), PJV(pjModeName), PJV(bpm), PJV(gVolLocal), PJV(g_seqInitLen),
    PJV(g_set.groove), PJV(g_set.swing), PJV(g_set.human),   // BEAT's groove (src/beat_menu.inc)
    // the sequencers' bank (DRUMS2 / 303S / SYNS / SAMPS, FM1 / FM2's patterns), the patterns playing
    PJV(g_drumPats), PJV(g_303sPats), PJV(g_synsPats), PJV(g_sampsPats), PJV(g_patFilled), PJV(gestActPat), PJV(gestSeqVol),
    PJV(fm1Pats), PJV(fm2Pats), PJV(fmT), PJV(fmEd), PJV(pjFeKnob),
    PJV(drum2Pitch), PJV(drum2Decay), PJV(drum2Volume),
    PJV(ss2Path), PJV(ss2PadAlt), PJV(ss2Pitch), PJV(ss2Len), PJV(ss2VolDb), PJV(ss2Rnd),
    PJV(t303Cutoff), PJV(t303Reso), PJV(t303EnvMod), PJV(t303Decay), PJV(t303Wave), PJV(t303Oct), PJV(t303Patch),
    PJV(t303SustainOn), PJV(t303SlideOn), PJV(t303Duration), PJV(t303ToneIdx),
    PJV(pjSmpPath),
    // SAMPL's keys on HWV2 (MODE_MICRO: its takes / files and their windows; 2026-12-10, the owner: "le chargement d'une config de SAMPLE
    // ne remap pas les samples aux boutons correctement": only /REC/MICKEYS.TXT kept them, the last state, whatever the project)
    PJM("micSlot", micMapLoad(); if (ld) s_pjMicGot = true; return (void*)s_micSlot;, sizeof(s_micSlot)),
    PJM("micPath", micMapLoad(); (void)ld; return (void*)s_micPath;, MIC_SLOTS * 96),
    // SIREN, DRUMS (DRUMS2's code), POLY: their memory (made at the load if the mode was never entered); a project saved before the
    // drum modes merged (2026-12-09) keeps TRIBE / TRIG / ALEA / METAL / MACHINE's entries, skipped (unknown names)
    PJM("srMem", if (ld) srEnsure(); return srMem;, sizeof(SrMem)),
    PJM("lignes", if (ld) { lnEnsure(); s_lnPjLoaded = true; } return (void*)&s_ln;, sizeof(LnSaved)),   // LIGNES (2026-12-27): its two lines' gains, levels, 16 cells
    PJV(srCur), PJV(srDlyMs), PJV(srFb), PJV(srTone), PJV(srRvb),
    PJM("dxMem", if (ld) dxEnsure(); return dxMem;, sizeof(DxMem)),
    PJV(dxCur),
    PJM("dxPoly", if (ld) dxEnsure(); return dxPy;, sizeof(DxPoly)),   // DRUMS's POLY (2026-12-18)
    PJM("dx2Mem", if (ld) dx2::dxEnsure(); return dx2::dxMem;, sizeof(dx2::DxMem)),   // DRUMS2 (2026-12-22)
    PJV(dx2::dxCur),
    PJM("dx2Poly", if (ld) dx2::dxEnsure(); return dx2::dxPy;, sizeof(dx2::DxPoly)),
    PJM("pyMem", if (ld) pyEnsure(); return pyMem;, sizeof(PyMem)),   // POLY (2026-12-09)
    PJM("mpMem", if (ld) mpEnsure(); return mpMem;, sizeof(MpMem)),   // MPC (2026-12-16)
    PJM("mpCy", if (ld) mpCyEnsure(); return mpCyM;, sizeof(MpCyMem)),   // MPC's cymbals' sounds (2026-12-18)
    PJM("mpHat2", if (ld) mpH2Ensure(); return mpH2;, sizeof(MpHat2)),   // MPC's charleys' second set (F4, 2026-12-19)
    PJM("mp2Mem", if (ld) dx2::mpEnsure(); return dx2::mpMem;, sizeof(MpMem)),   // MPC2 (2026-12-23)
    PJM("mp2Hat2", if (ld) dx2::mpH2Ensure(); return dx2::mpH2;, sizeof(MpHat2)),
    PJV(pyCur),
    PJM("slicer", if (ld) s_pjSlGot = true; return (void*)&pjSlicer;, sizeof(SlSaved)),   // SLICER (2026-12-10)
    PJM("loop", if (ld) s_pjLpGot = true; return (void*)&pjLoop;, sizeof(LpSaved)),   // LOOP (2027-01-02)
    PJV(slgPage), PJV(slgFocus), PJV(slgBars), PJV(slgFSize), PJV(slgFDens), PJV(slgFPitch), PJV(slgFFade),   // SLICER > GRANU's pages (2026-12-26)
    PJV(grFile), PJV(grPos), PJV(grSize), PJV(grDens), PJV(grPitch), PJV(grSpray), PJV(grSpread), PJV(grDetune), PJV(grShape), PJV(grRev), PJV(grSpeed),   // GRANU (2026-12-08)
    // the FX (their settings and the chain's order), the LFOs on them (FX > LFO, MOD), the mixer, the automation lanes, RACK
    // (2026-12-23: F3's cells are RACK modules, "fxCells"; an older project's FX entries are skipped: the FX stay as they are)
    PJM("fxCells", if (ld) s_pjFxGot = true; return (void*)g_fxCell;, sizeof(FxCell) * FX_GRID), PJV(pjFxOn), PJV(pjFxOrd), PJV(pjFxOrdN),
    PJM("gModSlots3", (void)ld; return (void*)gModSlots;, sizeof(gModSlots)),
    PJV(mixDb), PJM("mixMute", (void)ld; return (void*)const_cast<bool*>(mixMute);, sizeof(mixMute)),
    PJM("auto", if (ld && !s_auto && (s_auto = (AutoLane*)audioModeMem(sizeof(AutoLane) * AUTO_LANES))) memset(s_auto, 0, sizeof(AutoLane) * AUTO_LANES);
                return s_auto;, sizeof(AutoLane) * AUTO_LANES),
    PJV(s_autoOrder),
    PJV(gestSong),   // GEST's SONG (2026-12-17)
    PJM("rack", if (ld) audioRackEnter(); return audioRack();, sizeof(rack_t)),
    PJM("rackpar", if (ld) audioRackEnter(); return audioRack() ? (void*)audioRackParams() : nullptr;, sizeof(synth_params_t)),
    PJM("rkSeq", if (ld) rkEnsure(); return rkSeq;, sizeof(RkSeq)),   // RACK's patterns (2026-12-10, src/modes/rack_seq.inc)
    PJV(rkCur),
    PJM("slSeq", if (ld) slqEnsure(); return slqMem;, sizeof(SlqMem)),   // SLICER's patterns (2026-12-22)
    PJV(slqCur),
    PJM("micSeq", if (ld) smqEnsure(); return smqMem;, sizeof(SmqMem)),   // SAMPL's patterns (2026-12-22)
    PJV(smqCur),
    PJM("seSeq", if (ld) serseq::rkEnsure(); return serseq::rkSeq;, sizeof(serseq::RkSeq)),   // SERUM's patterns, its sound (2026-12-22)
    {"seCur", [](bool) -> void* { return (void*)&serseq::rkCur; }, (uint32_t)sizeof(serseq::rkCur)},
    PJM("sePatch", if (ld) seEnsureInit(); return (void*)sePatch;, sizeof(sePatch)),
    PJV(sePreset),
    PJM("odSeq", if (ld) ondeseq::rkEnsure(); return ondeseq::rkSeq;, sizeof(ondeseq::RkSeq)),   // ONDE's patterns, its sound; JAM's point (2026-12-31)
    {"odCur", [](bool) -> void* { return (void*)&ondeseq::rkCur; }, (uint32_t)sizeof(ondeseq::rkCur)},
    PJM("odPatch", if (ld) odEnsure(); return (void*)odPatch;, sizeof(odPatch)),
    PJV(odPreset),
    PJV(jmStyle), PJV(jmX), PJV(jmY), PJV(jmKit), PJV(jmFill), PJV(jmHat), PJV(jmSwing), PJV(jmVar), PJV(jmSeed), PJM("jmRecs", return jmRecs.r;, sizeof(JmRecs)), PJV(ps),
};
#undef PJV
#undef PJM

static void pjGather() {   // the values kept elsewhere into the table's variables
    for (uint8_t si = 0; si < SEQ_NSEQ; si++) seqPatStore(si);
    if (currentMode == MODE_FELUCA) fmT[fmEd].oct = noteMap.getOctave();
    for (int c = 0; c < FX_GRID; c++) { fxCellStore(c); pjFxOn[c] = fxList[c].active; }
    memcpy(pjFxOrd, fxOrderList, sizeof pjFxOrd); pjFxOrdN = fxOrderCount;
    for (int t = 0; t < FM_TRACKS; t++) for (int k = 0; k < 4; k++) pjFeKnob[t][k] = audioFeKnobValue(k, t);
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) snprintf(pjSmpPath[r][c], sizeof pjSmpPath[r][c], "%s", sampleMap[r][c].c_str());
    slPjGather(pjSlicer);
    lpPjGather(pjLoop);
    pjMode = (uint8_t)currentMode;
    snprintf(pjModeName, sizeof pjModeName, "%s", currentMode == MODE_FELUCA ? (fmEd ? "FM2" : "FM1") : kModes[currentMode].name);
}

// ---- the names (nom.txt beside projet.grv: two words of src/preset_words.inc) ----
#include "preset_words.inc"
static void psRandomName(char* out, size_t n) { snprintf(out, n, "%s %s", kPsNoun[random(PS_NOUNS)], kPsAdj[random(PS_ADJS)]); }
static bool psWriteName(int num, const char* name) {
    SdWriteGuard g_;   // (the card's write reserve, include/sd_reserve.h)
    char p[48]; snprintf(p, sizeof p, PJ_DIR "/P%03d/nom.txt", num);
    File f = SD.open(p, FILE_WRITE);
    if (!f) return false;
    const size_t l = strlen(name);
    const bool ok = f.write((const uint8_t*)name, l) == l;
    f.close();
    return ok;
}
static void psReadName(int num, char* out, size_t n) {
    out[0] = 0;
    char p[48]; snprintf(p, sizeof p, PJ_DIR "/P%03d/nom.txt", num);
    File f = SD.open(p, FILE_READ);
    if (!f) return;
    const int r = f.read((uint8_t*)out, n - 1);
    f.close();
    out[r > 0 ? r : 0] = 0;
    for (char* c = out; *c; c++) if (*c == '\r' || *c == '\n') { *c = 0; break; }
}
static int psWordIdx(const char* const* list, int n, const char* w, size_t l) {   // a word's place in its list (-1: not there)
    for (int i = 0; i < n; i++) if (strlen(list[i]) == l && !strncmp(list[i], w, l)) return i;
    return -1;
}

static const char* s_pjErr = "";   // why the last save failed (the panel's line)
// The next folder's number: past the highest one there (a preset deleted leaves its number unused, so the newest stays the highest)
static int pjNextNum() {
    int hi = 0;
    File dir = SD.open(PJ_DIR); bool isDir = false;
    for (String full = dir && dir.isDirectory() ? dir.getNextFileName(&isDir) : String(); full.length(); full = dir.getNextFileName(&isDir)) {
        const char* nm = strrchr(full.c_str(), '/'); nm = nm ? nm + 1 : full.c_str();
        if (isDir && (nm[0] == 'P' || nm[0] == 'p')) hi = std::max(hi, atoi(nm + 1));
    }
    if (dir) dir.close();
    if (hi < 999) return hi + 1;
    char p[32];   // (999 taken: the first free number)
    for (int k = 1; k < 1000; k++) { snprintf(p, sizeof p, PJ_DIR "/P%03d", k); if (!SD.exists(p)) return k; }
    return -1;
}
// The open project changed (-1: none): the recorders' folder, its name, whether it holds sounds
static int prjSounds(int num) {   // the WAV / MP3 files of a project's folder
    char p[32]; snprintf(p, sizeof p, PJ_DIR "/P%03d", num);
    int k = 0;
    File dir = SD.open(p); bool isDir = false;
    for (String full = dir && dir.isDirectory() ? dir.getNextFileName(&isDir) : String(); full.length(); full = dir.getNextFileName(&isDir))
        if (!isDir && recBase(full.c_str())[0] != '.' && isAudioFile(recBase(full.c_str()))) k++;
    if (dir) dir.close();
    return k;
}
static void prjSet(int num) {
    g_prjNum = num; g_prjGen++;
    g_prjSounds = num >= 0 && prjSounds(num) > 0;
    s_pjName[0] = 0;
    if (num >= 0) psReadName(num, s_pjName, sizeof s_pjName);
}
static bool pjFolder(char* out, size_t n) {   // the open project's folder, made (with its name) when there is none
    if (!sdReady) { s_pjErr = "PAS DE CARTE SD"; return false; }
    if (!SD.exists(PJ_DIR) && !SD.mkdir(PJ_DIR)) { s_pjErr = "CARTE: ECRITURE REFUSEE"; Serial.printf("[PROJ] mkdir %s failed\n", PJ_DIR); return false; }
    char p[32];
    if (s_pjNum >= 0) {   // (its folder gone, another card: a new one)
        snprintf(p, sizeof p, PJ_DIR "/P%03d", s_pjNum);
        if (!SD.exists(p)) prjSet(-1);
    }
    if (s_pjNum < 0) {
        const int k = pjNextNum();
        if (k < 0) { s_pjErr = "999 PROJETS: PLEIN"; return false; }
        snprintf(p, sizeof p, PJ_DIR "/P%03d", k);
        // (a card whose FAT is damaged reads its files but cannot give a new one room: the owner's, 2026-12-04)
        if (!SD.mkdir(p)) { Serial.printf("[PROJ] mkdir %s failed (the card refuses to write)\n", p); s_pjErr = "CARTE: ECRITURE REFUSEE"; return false; }
        char nm[16]; psRandomName(nm, sizeof nm); psWriteName(k, nm);   // (renamed in LOAD)
        prjSet(k);
        snprintf(s_pjName, sizeof s_pjName, "%s", nm);
    }
    snprintf(out, n, PJ_DIR "/P%03d", s_pjNum);
    return true;
}

// ---- the sounds a config uses ----
// Every path a mode holds, as it holds it (fn(path, its room)): SAMPL's keys, LOOP's layers, SLICER, GRANU, SAMPS's pads, DRUMS / DRUMS2's
// SAMPLE drums. A mode that keeps a file in projects goes here.
template <class F> static void pjRefs(F fn) {
    if (s_micPath) for (int k = 0; k < MIC_SLOTS; k++) if (s_micSlot[k].take == MIC_FILE) fn(s_micPath[k], sizeof s_micPath[k]);
    for (int i = 0; i < lpN; i++) fn(lpFile[i], sizeof lpFile[i]);
    fn(slFile, sizeof slFile);
    fn(grFile, sizeof grFile);
    for (int i = 0; i < SS2_SLOTS; i++) fn(ss2Path[i], sizeof ss2Path[i]);
    if (dxMem) for (int i = 0; i < DX_PADS; i++) fn(dxMem->path[i], sizeof dxMem->path[i]);
    if (dx2::dxMem) for (int i = 0; i < DX_PADS; i++) fn(dx2::dxMem->path[i], sizeof dx2::dxMem->path[i]);
}
// The copies of a save: the recordings it uses from /REC or another project, into its folder. projet.grv is written at once with the
// paths they will have; the copies go on in the background (pjCopyTick(), 8 KB a loop() pass, none while something records), each with its
// .smp cache (no conversion at its next load), and the modes' paths follow when a file is whole. One that fails: the config is written
// again with what is really there. A config whose copy was cut (power off) finds the file under /REC at its load (pjFindMoved()).
static int s_cpN = 0, s_cpCur = 0, s_cpOk = 0;
struct PjCopy { char src[96], dst[64]; uint8_t st; };   // st: 0 to copy, 1 whole (the paths to follow), 2 failed, 3 done
#define PJ_COPIES 64
static PjCopy*  s_cp = nullptr;                    // (10 KB of PSRAM, from a save to its last copy)
static void pjCopyFree() { s_cpN = 0; free(s_cp); s_cp = nullptr; }
static bool     s_cpOn = false, s_cpSmp = false;   // copying; the cache of the current one
static uint32_t s_cpSize = 0, s_cpAt = 0;
static File     s_cpIn, s_cpOut;
static bool pjCopying() { return s_cpOn; }
static uint32_t pjFileSize(const char* p) { File f = SD.open(p, FILE_READ); if (!f) return 0; const uint32_t n = (uint32_t)f.size(); f.close(); return n; }
static void pjCopyPlan(const char* dir) {
    s_cpN = s_cpCur = s_cpOk = 0;
    if (!s_cp) s_cp = (PjCopy*)smpBigAlloc(sizeof(PjCopy) * PJ_COPIES);
    if (!s_cp) { Serial.println("[PROJ] no memory for the copies"); return; }
    const size_t dl = strlen(dir);
    pjRefs([&](char* path, size_t) {
        if (strncmp(path, "/REC/", 5) && strncmp(path, "/PROJETS/", 9)) return;      // (the card's library stays where it is)
        if (!strncmp(path, dir, dl) && path[dl] == '/') return;                       // (here already)
        for (int i = 0; i < s_cpN; i++) if (!strcmp(s_cp[i].src, path)) return;
        if (s_cpN >= PJ_COPIES || strlen(path) >= sizeof s_cp[0].src || recWavBusy(path) || !SD.exists(path)) return;
        PjCopy& c = s_cp[s_cpN];
        snprintf(c.src, sizeof c.src, "%s", path);
        const char* b = recBase(path); const char* dot = strrchr(b, '.');
        const int bl = dot ? (int)(dot - b) : (int)strlen(b);
        const uint32_t size = pjFileSize(path);
        for (int k = 1; k < 100; k++) {   // its name, else NAME_2, _3: another sound has it
            if (k == 1) snprintf(c.dst, sizeof c.dst, "%s/%.40s", dir, b);
            else snprintf(c.dst, sizeof c.dst, "%s/%.*s_%d%.5s", dir, std::min(bl, 32), b, k, dot ? dot : "");
            bool taken = false;
            for (int i = 0; i < s_cpN; i++) taken |= !strcmp(s_cp[i].dst, c.dst);
            if (taken) continue;
            c.st = 0;
            if (!SD.exists(c.dst)) break;
            if (size && pjFileSize(c.dst) == size) { c.st = 1; break; }               // (copied by an earlier save)
        }
        s_cpN++;
    });
}
static void pjCopySwap(bool toDst, int only = -1) {   // the modes' paths: the source <-> the copy
    pjRefs([&](char* path, size_t n) {
        for (int i = 0; i < s_cpN; i++) {
            if (only >= 0 && i != only) continue;
            const char* from = toDst ? s_cp[i].src : s_cp[i].dst; const char* to = toDst ? s_cp[i].dst : s_cp[i].src;
            if (strcmp(path, from)) continue;
            if (path == slFile && !strcmp(slgFile, slFile)) snprintf(slgFile, sizeof slgFile, "%s", to);   // (GRANU's buffer: the same sound)
            snprintf(path, n, "%s", to);
            return;
        }
    });
}
static void pjFindMoved() {   // after a load: a sound missing from its project's folder, still in /REC
    pjRefs([&](char* path, size_t n) {
        if (strncmp(path, "/PROJETS/", 9) || SD.exists(path)) return;
        char p[64]; snprintf(p, sizeof p, "/REC/%.48s", recBase(path));
        if (SD.exists(p)) { Serial.printf("[PROJ] %s missing: %s\n", path, p); snprintf(path, n, "%s", p); }
    });
}
// infos.txt: what the folder is, read on a computer
static void pjWriteInfos(const char* dir) {
    char p[48]; snprintf(p, sizeof p, "%s/infos.txt", dir);
    File f = SD.open(p, FILE_WRITE);
    if (!f) return;
    f.setBufferSize(512);
    char l[160];
    auto put = [&] { f.write((const uint8_t*)l, strlen(l)); };
    snprintf(l, sizeof l, "PROJET P%03d  %s\r\nMODE %s\r\nBPM %.1f\r\n", s_pjNum, s_pjName, pjModeName, (double)bpmF()); put();
    bool head = false;
    const size_t dl = strlen(dir);
    pjRefs([&](char* path, size_t) {
        if (!path[0] || !strncmp(path, dir, dl)) return;
        if (!head) { head = true; snprintf(l, sizeof l, "\r\nSONS UTILISES HORS DU DOSSIER\r\n"); put(); }
        snprintf(l, sizeof l, "%s\r\n", path); put();
    });
    f.close();
}

// One write of projet.grv; its bytes' checksum (FNV-1a) and size, to compare with a read back
static bool pjWriteConfig(const char* p, uint32_t& sum, uint32_t& size) {
    File f = SD.open(p, FILE_WRITE);
    if (!f) return false;
    sum = 2166136261u; size = 0;
    auto put = [&](const void* d, size_t n) {
        const uint8_t* b = (const uint8_t*)d;
        for (size_t i = 0; i < n; i++) sum = (sum ^ b[i]) * 16777619u;
        size += (uint32_t)n;
        return f.write(b, n) == n;
    };
    bool ok = put("GRVPROJ1", 8);
    for (const PjVar& v : kPj) {
        const void* d = v.ptr(false);
        if (!d) continue;   // (a mode never entered: nothing of it to keep)
        const uint8_t l = (uint8_t)strlen(v.name);
        ok = ok && put(&l, 1) && put(v.name, l) && put(&v.size, 4) && put(d, v.size);
    }
    f.close();
    return ok;
}
// The file read back whole: the same size and checksum
static bool pjCheckConfig(const char* p, uint32_t sum, uint32_t size) {
    File c = SD.open(p, FILE_READ);
    if (!c) return false;
    uint8_t* buf = (uint8_t*)g_ioScratch;   // (2048 bytes)
    uint32_t h = 2166136261u, n = 0;
    for (;;) {
        const int got = c.read(buf, 2048);
        if (got <= 0) break;
        for (int i = 0; i < got; i++) h = (h ^ buf[i]) * 16777619u;
        n += (uint32_t)got;
    }
    c.close();
    return n == size && h == sum;
}

static bool pjSaveConfig(bool again = false) {   // again: after a copy that failed, with the paths as they are
    char dir[32], p[48], bak[48];
    if (!pjFolder(dir, sizeof dir)) return false;
    snprintf(p, sizeof p, "%s/projet.grv", dir);
    snprintf(bak, sizeof bak, "%s/projet.bak", dir);
    if (!again) {
        // SAMPL's takes of /REC by their number -> by their path, as a file (B3 then takes them off the key, the WAV stays)
        micMapLoad();
        if (s_micPath) for (int k = 0; k < MIC_SLOTS; k++) if (s_micSlot[k].take >= 0) {
            micTakePath(s_micSlot[k].take, s_micPath[k], sizeof s_micPath[k]);
            s_micSlot[k].take = MIC_FILE;
        }
        pjCopyPlan(dir);
        SD.remove(bak); if (SD.exists(p)) SD.rename(p, bak);   // (the config before: kept)
        pjCopySwap(true);
    }
    pjGather();
    // written, then read back whole and written again if it differs (2026-12-10): with the internal RAM short (SAMPL's 16 takes
    // loaded), a sector of the card's writes could be lost without an error (FatFs's buffers are in the PSRAM: each write needs a
    // small DMA block of internal RAM); the file then began with zeros and its LOAD said "FICHIER ABIME"
    bool ok = false;
    for (int t = 0; t < 3 && !ok; t++) {
        uint32_t sum = 0, size = 0;
        if (t) { SD.remove(p); delay(50); }
        if (!pjWriteConfig(p, sum, size)) { Serial.printf("[PROJ] %s: WRITE FAILED (try %d)\n", p, t + 1); continue; }
        ok = pjCheckConfig(p, sum, size);
        Serial.printf("[PROJ] %s %s (try %d, %u bytes)\n", p, ok ? "saved" : "read back differs", t + 1, (unsigned)size);
    }
    if (ok) pjWriteInfos(dir);
    if (!again) pjCopySwap(false);
    if (!ok) {
        s_pjErr = "CARTE: ECRITURE PERDUE";
        if (!again) { pjCopyFree(); if (SD.exists(bak)) { SD.remove(p); SD.rename(bak, p); } }
        return false;
    }
    if (!s_pjName[0]) { psRandomName(s_pjName, sizeof s_pjName); psWriteName(s_pjNum, s_pjName); }   // (an older folder without one)
    if (!again && s_cpN) { s_cpOn = true; s_cpCur = 0; s_cpSmp = false; }
    else if (!again) pjCopyFree();
    return true;
}
static void pjCopyPart(char* o, size_t n) { snprintf(o, n, PJ_DIR "/P%03d/copie.tmp", s_pjNum); }
static void pjCopyAbort() {   // the card gone
    if (!s_cpOn) return;
    s_cpIn.close(); s_cpOut.close();
    s_cpOn = false; pjCopyFree();
}
static void pjCopyTick() {   // loop(), the write reserve held: a step of the copies
    if (!s_cpOn || recAnyOpen() || s_pjRec) return;
    char tmp[48], a[96], b[64];
    pjCopyPart(tmp, sizeof tmp);
    if (s_cpCur >= s_cpN) {   // the end
        s_cpOn = false;
        int bad = 0;
        for (int i = 0; i < s_cpN; i++) bad += s_cp[i].st == 2;
        if (s_cpOk) { g_prjSounds = true; g_prjGen++; s_micDirty = true; }
        if (bad) { pjSaveConfig(true); snprintf(s_pjMsg, sizeof s_pjMsg, "%d SONS NON COPIES", bad); }
        else snprintf(s_pjMsg, sizeof s_pjMsg, "%d SONS COPIES", s_cpOk);
        msgShow("PROJET", s_pjMsg);
        Serial.printf("[PROJ] copies: %d done, %d failed\n", s_cpOk, bad);
        pjCopyFree();
        return;
    }
    PjCopy& c = s_cp[s_cpCur];
    auto next = [&](uint8_t st) {
        c.st = st;
        if (st == 1) { pjCopySwap(true, s_cpCur); s_cpOk++; }
        s_cpSmp = false; s_cpCur++;
    };
    if (c.st == 1) { next(1); return; }
    if (s_cpSmp) { smpCachePath(c.src, a, sizeof a); smpCachePath(c.dst, b, sizeof b); }
    else { snprintf(a, sizeof a, "%s", c.src); snprintf(b, sizeof b, "%s", c.dst); }
    if (!s_cpIn) {
        if (s_cpSmp) SD.remove(b);
        if (s_cpSmp && !SD.exists(a)) { next(1); return; }
        s_cpIn = SD.open(a, FILE_READ);
        if (s_cpIn) { s_cpIn.setBufferSize(512); s_cpSize = (uint32_t)s_cpIn.size(); s_cpAt = 0; s_cpOut = SD.open(tmp, FILE_WRITE); }
        if (!s_cpIn || !s_cpOut) { s_cpIn.close(); s_cpOut.close(); next(s_cpSmp ? 1 : 2); return; }
        s_cpOut.setBufferSize(512);
    }
    bool ok = true;
    for (int i = 0; i < 4 && ok && s_cpAt < s_cpSize; i++) {
        const size_t n = std::min<uint32_t>(2048, s_cpSize - s_cpAt);
        ok = s_cpIn.read((uint8_t*)g_ioScratch, n) == (int)n && s_cpOut.write((const uint8_t*)g_ioScratch, n) == n;
        s_cpAt += (uint32_t)n;
    }
    if (ok && s_cpAt < s_cpSize) return;
    s_cpIn.close(); s_cpOut.close();
    if (ok) ok = pjFileSize(tmp) == s_cpSize && SD.rename(tmp, b);
    if (!ok) { SD.remove(tmp); Serial.printf("[PROJ] copy %s -> %s FAILED\n", a, b); }
    if (s_cpSmp) next(1);                       // (without its cache: converted at its next load)
    else if (ok) s_cpSmp = true;
    else next(2);
}

// The engines told what the variables now say, then the saved mode entered.
static void pjApply() {
    if (s_pjLpGot) lpPjApply(pjLoop);
    pjFindMoved();
    if (s_pjSlGot && !strncmp(pjSlicer.file, "/PROJETS/", 9) && !SD.exists(pjSlicer.file)) {
        char p[64]; snprintf(p, sizeof p, "/REC/%.48s", recBase(pjSlicer.file));
        if (SD.exists(p)) snprintf(pjSlicer.file, sizeof pjSlicer.file, "%s", p);
    }
    // the FX: off, then the saved ones on in their order
    if (s_pjFxGot) {   // the cells' modules and values, those saved on, in the saved order; the built-in ones as they are
        for (int c = 0; c < FX_GRID; c++) {
            if (g_fxCell[c].lib >= FX_LIB_N || g_fxCell[c].s.type != kFxLib[g_fxCell[c].lib].type) fxCellSetLib(c, g_fxGrid[c]);
            if (g_fxCell[c].page >= fxCellPages(c)) g_fxCell[c].page = 0;
            fxList[c].name = kFxLib[g_fxCell[c].lib].name;
            g_fxGrid[c] = g_fxCell[c].lib;
            fxCellLoadPage(c);
            fxList[c].active = pjFxOn[c];
        }
        uint8_t sys[sizeof(fxOrderList)], n = 0;   // the built-in FX on now, in their order, then the cells in the saved order
        for (int i = 0; i < fxOrderCount; i++) if (fxOrderList[i] < FX_SYS_N) sys[n++] = fxOrderList[i];
        fxOrderCount = 0;
        for (int i = 0; i < n; i++) fxOrderList[fxOrderCount++] = sys[i];
        for (int i = 0; i < pjFxOrdN && i < (int)sizeof(pjFxOrd); i++) {
            const int e = pjFxOrd[i];
            if (e >= 32 && e < 32 + FX_GRID && fxList[e - 32].active) fxOrderAdd((uint8_t)e);
        }
        for (int c = 0; c < FX_GRID; c++) if (fxList[c].active) fxOrderAdd((uint8_t)(32 + c));
        grvSettingsChanged();
    }
    audioSetFxOrder(fxOrderList, fxOrderCount);
    applyAllFx();
    mixDirty = true;
    // the sequencers' live patterns, FM1 / FM2's instruments (their knobs after: the instrument load resets them)
    for (uint8_t si = 0; si < SEQ_NSEQ; si++) seqPatLoad(si);
    rkAllOff();   // RACK's sequence: its notes off, from its saved pattern's start
    if (rkCur >= RK_PATS) rkCur = 0;
    if (rkSeq) for (int p = 0; p < RK_PATS; p++) { uint8_t& l = rkSeq->len[p]; if (l < 16 || l > RK_STEPS || (l & (l - 1))) l = 16; }
    rkQueued = -1; rkRec = false; rkCursor = 0; rkStepHeld = 0; rkStepAt = 255; rkOrg = seqAbsStep();
    memset(rkRecKey, 0, sizeof rkRecKey);
    serseq::rkAllOff();   // SERUM's: the same
    if (serseq::rkCur >= RK_PATS) serseq::rkCur = 0;
    if (serseq::rkSeq) for (int p = 0; p < RK_PATS; p++) { uint8_t& l = serseq::rkSeq->len[p]; if (l < 16 || l > RK_STEPS || (l & (l - 1))) l = 16; }
    serseq::rkQueued = -1; serseq::rkRec = false; serseq::rkCursor = 0; serseq::rkStepHeld = 0; serseq::rkStepAt = 255; serseq::rkOrg = seqAbsStep();
    memset(serseq::rkRecKey, 0, sizeof serseq::rkRecKey);
    seEnsureInit();   // (a project without SERUM: its first preset)
    if (sePreset < 0 || sePreset >= SE_NPRESETS) sePreset = 0;
    for (float& v : sePatch) if (!(v >= 0.0f && v <= 1.0f)) v = 0.5f;
    seSend();
    ondeseq::rkAllOff();   // ONDE's: the same
    if (ondeseq::rkCur >= RK_PATS) ondeseq::rkCur = 0;
    if (ondeseq::rkSeq) for (int p = 0; p < RK_PATS; p++) { uint8_t& l = ondeseq::rkSeq->len[p]; if (l < 16 || l > RK_STEPS || (l & (l - 1))) l = 16; }
    ondeseq::rkQueued = -1; ondeseq::rkRec = false; ondeseq::rkCursor = 0; ondeseq::rkStepHeld = 0; ondeseq::rkStepAt = 255; ondeseq::rkOrg = seqAbsStep();
    memset(ondeseq::rkRecKey, 0, sizeof ondeseq::rkRecKey);
    odEnsure();   // (a project without ONDE: its first preset)
    if (odPreset < 0 || odPreset >= OD_NPRESETS) odPreset = 0;
    for (float& v : odPatch) if (!(v >= 0.0f && v <= 1.0f)) v = 0.5f;
    odSend();
    slqAllOff();   // SLICER's patterns: lengths checked, from the start
    if (slqCur >= SLQ_PATS) slqCur = 0;
    smqAllOff();
    if (smqCur >= SMQ_PATS) smqCur = 0;
    if (smqMem) for (int i = 0; i < SMQ_PATS; i++) if (smqMem->len[i] < 16 || smqMem->len[i] > SMQ_STEPS) smqMem->len[i] = 16;
    smqQueued = -1; smqRec = false; smqCursor = 0; smqHeld = 0; smqStepAt = 255; smqOrg = seqAbsStep();
    if (slqMem) for (int p = 0; p < SLQ_PATS; p++) { uint8_t& l = slqMem->len[p]; if (l < 16 || l > SLQ_STEPS || (l & (l - 1))) l = 16; }
    slqQueued = -1; slqRec = false; slqCursor = 0; slqHeld = 0; slqStepAt = 255; slqOrg = seqAbsStep();
    for (int t = 0; t < FM_TRACKS; t++) {
        FmTrack& T = fmT[t];
        T.queued = T.view = -1; T.rec = false; T.cursor = 0; T.org = seqAbsStep();
        memset(T.onNote, 0, sizeof T.onNote); memset(T.onLeft, 0, sizeof T.onLeft); memset(T.recKey, 0, sizeof T.recKey);
        T.knobAcc[0] = -1.0f;
        if (!fm1IsKit(T.inst)) audioFeLoad(T.inst, false, t);   // (a kit: loaded at FM1's entry)
    }
    feKnobAcc[0] = -1.0f;
    if (fmEd > 1) fmEd = 0;
    // the pads' sounds
    dxAfterLoad();   // (DRUMS: its sounds, its sample drums' files)
    dx2::dxAfterLoad();   // (DRUMS2's)
    if (pyMem) { for (uint8_t p = 0; p < PY_MT; p++) pySendPad(p); pyQueued = -1; pyResetIdx(); }
    srSendFx();
    srQueued = -1;
    if (s_auto) for (int i = 0; i < AUTO_LANES; i++) s_auto[i].rec = false;
    s_autoRecOn = false;
    if (audioRack()) { audioRackApply(); if (pjMode != MODE_RACK) audioRackExit(); }
    // the files: SAMPL's keys (SAMPS reloads its own at its entry)
    if (pjMode == MODE_SAMPLE) {
        audioClearAllKeys();
        s_amKeys = 0;
        for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
            sampleMap[r][c] = pjSmpPath[r][c];
            if (pjSmpPath[r][c][0]) audioLoadKey(pjSmpPath[r][c], (uint8_t)(r * KBD_COLS + c));
        }
    }
    // SAMPL's keys (HWV2): a take or a file gone from the card leaves its key empty; the map written back (MICKEYS.TXT); the mode's entry
    // loads them
    if (s_pjMicGot && s_micPath) {
        char p[24];
        for (int k = 0; k < MIC_SLOTS; k++) {
            MicSlot& m = s_micSlot[k];
            s_micPath[k][95] = 0;
            if (m.take == MIC_FILE) { if (!s_micPath[k][0] || !SD.exists(s_micPath[k])) m.take = -1; }
            else if (m.take >= 0) { micTakePath(m.take, p, sizeof p); if (!SD.exists(p)) m.take = -1; }
            else m.take = -1;
            if (m.take != MIC_FILE) s_micPath[k][0] = 0;
        }
        micMapSave();   // (in SAMPL already: switchMode() leaves it and enters it again, which loads the keys)
    }
    if (s_pjSlGot) slPjApply(pjSlicer);   // SLICER's file reloaded, its settings applied once it is ready
    // The mode by its name (the enum's numbers moved when the drum modes merged, 2026-12-09; DRUMS2 is DRUMS now, the old
    // DRUMS / METAL / TRIG / ALEA / MACHN open it), else by its number from a project saved before names were kept.
    AppMode m = MODE_COUNT;
    if (!strcmp(pjModeName, "FM1") || !strcmp(pjModeName, "FM2")) m = MODE_FELUCA;
    else if (!strcmp(pjModeName, "METAL") || !strcmp(pjModeName, "TRIG")
          || !strcmp(pjModeName, "ALEA") || !strcmp(pjModeName, "MACHN")) m = MODE_DRUMS2;
    else if (!strcmp(pjModeName, "BEAT")) m = MODE_MICRO;   // BEAT deleted (2026-12-22): its sequences are SAMPL's
    else if (pjModeName[0]) for (int i = 0; i < MODE_COUNT; i++) if (!strcmp(kModes[i].name, pjModeName)) { m = (AppMode)i; break; }
    if (m == MODE_COUNT) m = pjMode < MODE_COUNT ? (AppMode)pjMode : MODE_FELUCA;
    if (m == MODE_LOAD) m = MODE_FELUCA;
    if (m == MODE_FELUCA) fmOpen(fmEd); else switchMode(m);
    if (m == MODE_FELUCA) noteMap.setOctave(fmT[fmEd].oct);
    // FM1 / FM2's knobs last: entering FM1 loads its instrument again (its own values)
    for (int t = 0; t < FM_TRACKS; t++) if (!fm1IsKit(fmT[t].inst)) for (int k = 0; k < 4; k++) audioFeKnob(k, pjFeKnob[t][k], t);
    feKnobAcc[0] = -1.0f;
}

// A project file read: the known entries of the right size written in place (0: read; < 0 an error)
static int pjLoadFile(const char* path) {
    File f = SD.open(path, FILE_READ);
    if (!f) return -1;
    s_pjFxGot = false;
    char mg[8];
    const int gotH = f.read((uint8_t*)mg, 8);
    if (gotH != 8 || memcmp(mg, "GRVPROJ1", 8)) {
        Serial.printf("[PROJ] %s: no GRVPROJ1 header (read %d: %02x %02x %02x %02x %02x %02x %02x %02x, size %u)\n", path, gotH,
                      (uint8_t)mg[0], (uint8_t)mg[1], (uint8_t)mg[2], (uint8_t)mg[3], (uint8_t)mg[4], (uint8_t)mg[5], (uint8_t)mg[6], (uint8_t)mg[7], (unsigned)f.size());
        f.close(); return -2;
    }
    memset(pjSmpPath, 0, sizeof pjSmpPath);
    pjMode = MODE_FELUCA; pjModeName[0] = 0;
    s_pjMicGot = false; s_pjSlGot = false; s_pjLpGot = false;
    int known = 0, skipped = 0;
    for (;;) {
        uint8_t l; char nm[40]; uint32_t sz;
        if (f.read(&l, 1) != 1) break;
        if (l >= sizeof nm || f.read((uint8_t*)nm, l) != l || f.read((uint8_t*)&sz, 4) != 4) {
            Serial.printf("[PROJ] %s: entry header unreadable at %u (name length %u)\n", path, (unsigned)f.position(), l);
            f.close(); return -3;
        }
        nm[l] = 0;
        const PjVar* v = nullptr;
        for (const PjVar& e : kPj) if (!strcmp(e.name, nm)) { v = &e; break; }
        void* d = v && v->size == sz ? v->ptr(true) : nullptr;
        if (d) {
            const int got = f.read((uint8_t*)d, sz);
            if (got != (int)sz) { Serial.printf("[PROJ] %s: %s read %d of %u bytes at %u\n", path, nm, got, (unsigned)sz, (unsigned)f.position()); f.close(); return -4; }
            known++;
        }
        else { f.seek(f.position() + sz); skipped++; }
    }
    f.close();
    Serial.printf("[PROJ] %s: %d entries read, %d skipped\n", path, known, skipped);
    return 0;
}

// ---- the screen ----
static void pjCaptureFrame() {   // the display task, the frame complete (strip included): its palette indexes
    if (!s_pjShotWant || !s_pjShot) return;
    const uint8_t* b = oled.getBufferPtr();
    for (int y = 0; y < 160; y++) for (int x = 0; x < 128; x++) {
#ifdef GRVEP_HWV2
        const uint8_t c = (uint8_t)(colPixel(x, y, (b[(y / 8) * 128 + x] >> (y & 7)) & 1) & 15);
#else
        const uint8_t c = (y < 64 && (b[(y / 8) * 128 + x] >> (y & 7)) & 1) ? 1 : 0;
#endif
        uint8_t& d = s_pjShot[(y * 128 + x) >> 1];
        d = (x & 1) ? (uint8_t)((d & 0x0F) | (c << 4)) : (uint8_t)((d & 0xF0) | c);
    }
    s_pjShotWant = false;
    s_pjShotReady = true;
}
static bool pjWriteShot() {
    SdWriteGuard g_;
    char dir[32], p[48];
    if (!s_pjShot || !pjFolder(dir, sizeof dir)) return false;
    snprintf(p, sizeof p, "%s/ecran.bmp", dir);
    File f = SD.open(p, FILE_WRITE);
    if (!f) return false;
    const uint32_t W = 128, H = 160, row = W * 3, img = row * H;
    uint8_t h[54] = {'B', 'M'};
    auto le = [&](int o, uint32_t v, int n) { for (int i = 0; i < n; i++) h[o + i] = (uint8_t)(v >> (8 * i)); };
    le(2, 54 + img, 4); le(10, 54, 4); le(14, 40, 4); le(18, W, 4); le(22, H, 4); le(26, 1, 2); le(28, 24, 2); le(34, img, 4);
    bool ok = f.write(h, 54) == 54;
    uint8_t* line = (uint8_t*)g_ioScratch;   // (384 bytes of its 2048)
    for (int y = (int)H - 1; y >= 0 && ok; y--) {   // bottom-up, BGR
        for (uint32_t x = 0; x < W; x++) {
            const uint8_t i = (uint8_t)((s_pjShot[(y * 128 + x) >> 1] >> ((x & 1) * 4)) & 15);
#ifdef GRVEP_HWV2
            const uint32_t c = g_grvPal[i];
#else
            const uint32_t c = i ? 0xFFFFFFu : 0;
#endif
            line[x * 3 + 0] = (uint8_t)c; line[x * 3 + 1] = (uint8_t)(c >> 8); line[x * 3 + 2] = (uint8_t)(c >> 16);
        }
        ok = f.write(line, row) == row;
    }
    f.close();
    return ok;
}

// ---- the audio ----
// The card's side of a take (2026-12-24, the owner: "il y a un ralentissement lors de l'enregistrement de l'audio"): the ring's frames go to
// the card from a task of its own ("pjRec", priority 2 under loop()'s 3, its stack in PSRAM as "smpLoad"), not from loop(): a write that
// waited on the card (a cluster found, the tracks' files opened) held loop(), the sequencer's steps with it (late notes, then caught up)
// and the screen. loop() keeps what needs no card: the loop's start (the ring emptied, the tracks started) and the waiting's frames dropped.
// What both touch (the files, the take's state) under a lock: loop()'s start / stop / finish wait for the task's current pass. The
// simulator runs the task's pass from pjTick() (its test runner renders between loop()'s passes).
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
static SemaphoreHandle_t s_pjMtx = nullptr;
struct PjLock { PjLock() { if (s_pjMtx) xSemaphoreTake(s_pjMtx, portMAX_DELAY); } ~PjLock() { if (s_pjMtx) xSemaphoreGive(s_pjMtx); } };
#else
struct PjLock { PjLock() {} };
#endif
static std::atomic<bool> s_pjDoneReq{false};      // the task: the loop is whole (loop() finishes the take)
static std::atomic<bool> s_pjStemPrepReq{false};  // loop(): one loop armed, open the tracks' files
static std::atomic<bool> s_pjStemReady{false};    // the task: they are open
static std::atomic<int>  s_pjStemOn{0};           // the tracks recording (set at the loop's start)
static int16_t* s_pjIoBuf = nullptr;              // the task's 512 frames, 2 channels at most (PSRAM)
// A loop's seam (2027-01-02, the owner: "si on le loop, on entend le changement"): the take started and ended on a 2 ms fade to silence,
// a hole at every turn. The last 10 ms now cross into the 10 ms heard just BEFORE the take's first frame (kept in the ring while it waits),
// so the end runs into the start; the file's start is whole (a key starting it fades it in: PadBlob::soft).
static constexpr uint32_t kPjSeamMax = 480;
static uint32_t s_pjSeam = 0;                     // this loop's seam in frames (10 ms)
static uint32_t s_pjPreN = 0;                     // its frames already taken out of the ring (the task)
static void pjStemPath(int bus, char* p, size_t n) {
    const char* sl = strrchr(s_pjRecPath, '/');
    snprintf(p, n, "%.*s/BOUCLE%03d_%s.wav", sl ? (int)(sl - s_pjRecPath) : 0, s_pjRecPath, s_pjRecNum, kPjStemName[bus]);
}
static void pjStemsPrepare() {   // the task: a file per bus (those left out at the loop's start are removed at its end)
    s_pjStemPrepReq = false;
    if (!s_pjStemBuf) s_pjStemBuf = (int16_t*)smpBigAlloc((size_t)(512 * (MIX_COUNT + 1) + kPjSeamMax * MIX_COUNT) * 2);   // (+ the seam's)
    if (!s_pjStemBuf) return;
    SdWriteGuard g_;
    // only the buses heard lately (all of them when none yet: the transport starts with the loop), each with a 512-byte stdio buffer
    // (2026-12-24, the board: 9 files at the default 4 KB took the internal RAM, the card's bounce buffers then failed "not enough mem"
    // and the take was lost: audio.wav of 0 bytes, /PROJETS/P020..P022)
    const uint32_t loopMs = (uint32_t)((float)s_pjLoopLen * 15000.0f / bpmF());
    uint8_t mask = audioRecStemActive(loopMs + 1500);
    if (!mask) mask = 0xFF;
    char p[64];
    for (int b = 0; b < MIX_COUNT; b++) {
        if (!(mask & (1 << b)) || s_pjStemW[b].active()) continue;
        pjStemPath(b, p, sizeof p);
        if (!recWavOpen(s_pjStemW[b], p, false, true)) { s_pjStemW[b].abort(); Serial.printf("[PROJ] %s: not opened\n", p); continue; }
    }
    s_pjStemReady = true;
}
static void pjStemsClose(bool keep) {   // loop(), locked: the heard tracks' headers, every other file removed
    const int on = s_pjStemOn;
    bool heard[MIX_COUNT] = {};
    int kept = 0;
    if (keep) for (int i = 0; i < on; i++) { const int bus = audioRecStemBus(i); if (bus >= 0 && audioRecStemPeak(i) > 16) { heard[bus] = true; kept++; } }
    if (kept < 2) { memset(heard, 0, sizeof heard); kept = 0; }   // (one track heard: the master is it)
    char p[64];
    for (int b = 0; b < MIX_COUNT; b++) {
        if (!s_pjStemW[b].active()) continue;
        if (!heard[b]) { s_pjStemW[b].abort(); continue; }
        if (!s_pjStemW[b].finish()) { Serial.printf("[PROJ] %s: written wrong, removed\n", s_pjStemW[b].path()); s_pjStemW[b].remove(); kept--; }
    }
    s_pjStemKept = on ? kept : -1;
    audioRecStemsStop();
    free(s_pjStemBuf); s_pjStemBuf = nullptr;
    s_pjStemOn = 0; s_pjStemReady = false; s_pjStemPrepReq = false;
}
static void pjStemsStart() {   // loop(), the loop's start: the buses heard while it waited (see s_pjStemW)
    s_pjStemOn = 0; s_pjStemKept = -1;
    if (!s_pjStemPrepReq && !s_pjStemReady) return;           // (the files could not be made)
    const uint32_t loopMs = (uint32_t)((float)s_pjLoopLen * 15000.0f / bpmF());
    uint8_t mask = audioRecStemActive(loopMs + 1500);
    if (!mask) mask = 0xFF;                                    // (nothing heard yet: the transport starts with the loop)
    if (s_pjStemReady) { uint8_t open = 0; for (int b = 0; b < MIX_COUNT; b++) if (s_pjStemW[b].active()) open |= (uint8_t)(1 << b); mask &= open; }
    if (!(mask & (mask - 1))) return;                          // one track: the master is it
    const int n = audioRecStemsStart(mask);
    if (n < 2) { audioRecStemsStop(); return; }
    s_pjStemOn = n;
}
static constexpr uint32_t kPjFade = 96;   // ~2 ms
static int16_t pjFade(int16_t x, uint32_t pos) {   // the sample at pos of a free take, faded in
    return pos >= kPjFade ? x : (int16_t)((int32_t)x * (int32_t)pos / (int32_t)kPjFade);
}
static int16_t pjSeam(int16_t x, const int16_t* pre, int ch, int c, uint32_t pos) {   // the sample at pos of a loop: its last s_pjSeam frames into pre
    if (pos + s_pjSeam < s_pjLoopN || pos >= s_pjLoopN) return x;
    const int32_t k = (int32_t)(pos + s_pjSeam - s_pjLoopN), d = (int32_t)s_pjSeam;   // 0 .. d - 1
    return (int16_t)(((int32_t)x * (d - 1 - k) + (int32_t)pre[k * ch + c] * (k + 1)) / d);
}
static void pjWriterStep() {   // the task's pass (locked): the ring's frames to the card
    if (s_pjStemPrepReq && !s_pjStemReady) pjStemsPrepare();
    if (!s_pjRec || s_pjDoneReq || s_pjLoop == 1 || !s_pjIoBuf) return;   // (waiting for 0/L: loop() drops the frames)
    const int on = s_pjStemOn;
    if (on && (!s_pjStemReady || !s_pjStemBuf)) return;        // (its files still being opened: the ring holds them)
    SdWriteGuard g_;
    int16_t* const buf = s_pjIoBuf;
    for (int k = 0; k < 16; k++) {
        int16_t* const pre = s_pjIoBuf + 512 * 2;                          // the 10 ms before the loop: the master's, the tracks'
        int16_t* const preSt = s_pjStemBuf ? s_pjStemBuf + (size_t)512 * (MIX_COUNT + 1) : nullptr;
        if (s_pjLoop == 2 && s_pjPreN < s_pjSeam) {
            const int want = (int)(s_pjSeam - s_pjPreN), c = audioRecChannels();
            const int got = on ? audioRecTakeStems(pre + (size_t)s_pjPreN * c, preSt + (size_t)s_pjPreN * on, want)
                               : audioRecTake(pre + (size_t)s_pjPreN * c, want);
            if (got <= 0) break;
            s_pjPreN += (uint32_t)got;
            continue;
        }
        int n = on ? audioRecTakeStems(buf, s_pjStemBuf, 512) : audioRecTake(buf, 512);
        if (n <= 0) break;
        if (s_pjLoop == 2 && s_pjRecN + (uint32_t)n > s_pjLoopN) n = (int)(s_pjLoopN - s_pjRecN);
        // a free take: a 2 ms fade at its start (2026-12-24, the owner: "un petit claquement au début": the take starts on
        // what already sounded, 3890 at its first sample)
        const bool edge = s_pjLoop != 2 && s_pjRecN < kPjFade;
        const bool seam = s_pjLoop == 2 && s_pjSeam && s_pjRecN + (uint32_t)n + s_pjSeam > s_pjLoopN;
        const int ch = audioRecChannels();
        if (edge) for (int f = 0; f < n * ch; f++) buf[f] = pjFade(buf[f], s_pjRecN + (uint32_t)(f / ch));
        if (seam) for (int f = 0; f < n; f++) for (int c = 0; c < ch; c++) buf[f * ch + c] = pjSeam(buf[f * ch + c], pre, ch, c, s_pjRecN + (uint32_t)f);
        if (on) {   // each track's samples out of the frames
            int16_t* const one = s_pjStemBuf + (size_t)512 * MIX_COUNT;
            for (int i = 0; i < on; i++) {
                const int bus = audioRecStemBus(i);
                if (bus < 0 || !s_pjStemW[bus].active()) continue;
                for (int f = 0; f < n; f++) one[f] = s_pjStemBuf[(size_t)f * on + i];
                if (seam) for (int f = 0; f < n; f++) one[f] = pjSeam(one[f], preSt, on, i, s_pjRecN + (uint32_t)f);
                s_pjStemW[bus].write(one, n);
            }
        }
        s_pjRecW.write(buf, n);
        s_pjRecN += (uint32_t)n;
        if (s_pjLoop == 2 && s_pjRecN >= s_pjLoopN) { s_pjDoneReq = true; return; }   // x/x: the loop is whole
    }
}
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
static void pjRecTask(void*) {
    for (;;) {
        { PjLock l_; pjWriterStep(); }
        vTaskDelay(pdMS_TO_TICKS(8));
    }
}
#endif
static bool pjWriterStart() {   // the task and its buffer, at the first take
    if (!s_pjIoBuf) s_pjIoBuf = (int16_t*)smpBigAlloc((512 + kPjSeamMax) * 2 * 2);   // (512 frames, stereo; the seam's)
    if (!s_pjIoBuf) return false;
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    if (!s_pjMtx) {
        s_pjMtx = xSemaphoreCreateMutex();
        if (!s_pjMtx) return false;
        if (xTaskCreatePinnedToCoreWithCaps(pjRecTask, "pjRec", 6144, nullptr, 2, nullptr, tskNO_AFFINITY, MALLOC_CAP_SPIRAM) != pdPASS) {
            vSemaphoreDelete(s_pjMtx); s_pjMtx = nullptr; return false;
        }
    }
#endif
    return true;
}
// the loop's length: the shown mode's pattern (FM1 / DX7, MPC's bars, BEAT's PAS elsewhere), 16 steps where there is none
static int pjLoopLen() {
    int L = -1;
    if (currentMode == MODE_FELUCA) L = fmLen(fmEd);
    else if (currentMode == MODE_MPC) L = (int)simtMpc(7) * 16;
    else if (currentMode == MODE_MPC2) L = (int)dx2::simtMpc(7) * 16;
    else L = seqCurLen();
    return L > 0 ? L : 16;
}
static int pjLoopPos() {   // where the pattern is, 0..L-1
    if (currentMode == MODE_FELUCA) return fmPos(fmEd) % s_pjLoopLen;
    return (int)(((uint32_t)g_seqBars * 16u + drum2Step) % (uint32_t)s_pjLoopLen);
}
// Where the loop starts (2027-01-02): on the GRID, not where loop() happened to run the step: a 0/L run 10 ms late, the next one on time,
// put the next turn's first hit at the loop's end (a double attack at the wrap). pjLoopMark(), before the step's notes, notes the
// recording's place and the step's lateness; 2 ms more (the millisecond, a block), so a step's hit never falls before the cut.
static uint32_t s_pjMarkHead = 0, s_pjMarkLate = 0;
static bool s_pjPre = false;                          // the step before 0/L passed: the tracks are in the ring
static constexpr uint32_t kPjLateMax = 30;            // ms
static uint32_t pjLoopKeep() { return audioSampleRate() * (kPjLateMax + 14) / 1000; }   // the frames the ring keeps while it waits
static void pjLoopMark() {
    if (!s_pjRec || s_pjLoop != 1) return;
    s_pjMarkHead = audioRecHead();
    const uint32_t late = millis() - drum2LastStepMs;
    s_pjMarkLate = late < kPjLateMax ? late : kPjLateMax;
}
static void pjLoopBegin() {   // loop() (the step block), no card: 0/L, the ring's older frames dropped; the loop from now
    const uint32_t sr = audioSampleRate(), start = s_pjMarkHead - (s_pjMarkLate * sr / 1000 + sr / 500);
    s_pjSeam = sr / 100 < kPjSeamMax ? sr / 100 : kPjSeamMax;
    const uint32_t at = audioRecDropTo(start - s_pjSeam);
    if ((int32_t)(at - (start - s_pjSeam)) > 0) {     // (the ring did not hold that much: a shorter seam)
        const int32_t left = (int32_t)(start - at);
        s_pjSeam = left > 0 ? (uint32_t)left : 0;
    }
    s_pjPreN = 0; s_pjPre = false;
    audioRecStemPeakReset();                          // (a track heard only before 0/L is not kept)
    s_pjRecN = 0; s_pjRecMs = millis();
    s_pjLoopN = (uint32_t)lroundf((float)s_pjLoopLen * 15.0f / bpmF() * (float)audioSampleRate());
    s_pjLoop = 2;                                     // (last: the task writes from here)
    snprintf(s_pjMsg, sizeof s_pjMsg, "BOUCLE EN COURS");
}
// the shared clock's step block (main.cpp), after the step's notes: the loop's start at the pattern's step 1
// (only here, 2026-12-27: a loop started by B1's second tap or by pjTick() when the pattern was "at its step 1" began wherever in that
// step the tap fell, 17 ms after the downbeat in the simulator: the bar's first hit cut, the next one's attack at the loop's end, every
// slice of it off the grid. Here the step's notes are queued and nothing of them rendered yet: the loop starts on their first frame.)
static void pjLoopStep() {
    if (!s_pjRec || s_pjLoop != 1) { s_pjPre = false; return; }
    const int pos = pjLoopPos();
    // (armed while stopped: the pattern's first turn is heard, the second recorded: the first one starts from silence, without the
    //  echoes and the notes still ringing that the next turn brings, and a loop of it was heard changing at each turn)
    if (pos == s_pjLoopLen - 1) { pjStemsStart(); s_pjPre = true; }   // (a step ahead: the tracks' 10 ms before 0/L too)
    else if (pos == 0 && s_pjPre) pjLoopBegin();
}
// The take for SLICER / SAMPL at once (2026-12-27, the owner: "ça bug un peu quand je fais FM1 et/ou DRUMS > record via B1 > utiliser
// de ce record dans le SLICER. Je veux un système robuste et optimisé"): the master take writes its .smp while it records (RecWav's live
// .smp: no conversion, playable the moment it closes); its path stays reserved until pjRecFinish() is done (and master.wav's, which a
// loop may replace), so the sample loader waits instead of reading half a file (audio_engine.cpp's scanSources()); g_takeFrom /
// g_takeDone tell a mode holding audio.wav that it became master.wav; a loop writes boucle.txt beside it ("PAS 16 BPM 120.00 MS 2000"):
// SLICER cuts such a file on its steps.
static void pjMasterPath(char* o, size_t n) {   // what the take is called once it is a loop
    const char* sl = strrchr(s_pjRecPath, '/');
    snprintf(o, n, "%.*s/BOUCLE%03d.wav", sl ? (int)(sl - s_pjRecPath) : 0, s_pjRecPath, s_pjRecNum);
}
static void pjLoopInfoWrite(uint32_t frames, uint32_t rate) {   // loop(), the card's write reserve held: boucle.txt beside the loop
    char p[64]; const char* sl = strrchr(s_pjRecPath, '/');
    snprintf(p, sizeof p, "%.*s/BOUCLE%03d.txt", sl ? (int)(sl - s_pjRecPath) : 0, s_pjRecPath, s_pjRecNum);
    char t[48];
    const int n = snprintf(t, sizeof t, "PAS %d BPM %.2f MS %lu\n", s_pjLoopLen, (double)bpmF(),
                           (unsigned long)(rate ? (uint64_t)frames * 1000u / rate : 0));
    File f = SD.open(p, FILE_WRITE);
    if (!f) { Serial.printf("[PROJ] %s: not written\n", p); return; }
    f.setBufferSize(512);
    if (f.write((const uint8_t*)t, (size_t)n) != (size_t)n) Serial.printf("[PROJ] %s: write failed\n", p);
    f.close();
}
static void pjRecFinish() {   // loop(), locked: the take closed (its length in the WAV's header)
    SdWriteGuard g_;
    audioRecStop();
    s_pjRec = false;
    const int loop = s_pjLoop;
    const bool wavOk = s_pjRecW.finish();
    if (!wavOk) { Serial.printf("[PROJ] %s: %lu writes failed or wrong when read back, removed\n", s_pjRecPath, (unsigned long)s_pjRecW.errors()); s_pjRecW.remove(); }
    char fin[64]; snprintf(fin, sizeof fin, "%s", s_pjRecPath);   // (where the take ends: PRISEnnn, a loop BOUCLEnnn)
    bool renamed = false;
    if (s_pjStemOn || s_pjStemReady || s_pjStemPrepReq) {
        pjStemsClose(loop == 2 && s_pjRecN >= s_pjLoopN);
        if (s_pjStemKept >= 2) Serial.printf("[PROJ] loop: master + %d tracks, %lu lost\n", s_pjStemKept, (unsigned long)audioRecLost());
    }
    if (loop == 2 && wavOk) {   // PRISEnnn -> BOUCLEnnn, its tracks beside it
        char p[64]; pjMasterPath(p, sizeof p);
        SD.remove(p);
        if (!SD.rename(s_pjRecPath, p)) Serial.printf("[PROJ] %s: not renamed\n", p);
        else { smpCacheRename(s_pjRecPath, p); snprintf(fin, sizeof fin, "%s", p); renamed = true; }   // (its live .smp with it)
    }
    if (loop == 2 && wavOk) pjLoopInfoWrite(s_pjRecW.frames(), s_pjRecW.rate());
    if (loop == 2 && s_pjStemKept >= 2) { snprintf(s_pjMsg, sizeof s_pjMsg, "MASTER + %d PISTES", s_pjStemKept); msgShow("BOUCLE ENREGISTREE", s_pjMsg); }
    else if (loop == 2) { snprintf(s_pjMsg, sizeof s_pjMsg, "BOUCLE %d PAS OK", s_pjLoopLen); msgShow("BOUCLE ENREGISTREE", s_pjMsg); }
    else if (loop == 1) { SD.remove(s_pjRecPath); snprintf(s_pjMsg, sizeof s_pjMsg, "BOUCLE ANNULEE"); }   // (nothing recorded yet)
    else snprintf(s_pjMsg, sizeof s_pjMsg, "AUDIO %lus", (unsigned long)(s_pjRecN / audioSampleRate()));
    if (!wavOk && loop != 1) { snprintf(s_pjMsg, sizeof s_pjMsg, "CARTE: ECRITURE PERDUE"); msgShow("REC", s_pjMsg); }
    if (wavOk && loop != 1) {   // (SLICER / SAMPL holding audio.wav while it recorded: where it is now)
        snprintf(g_takeFrom, sizeof g_takeFrom, "%s", s_pjRecPath);
        snprintf(g_takeDone, sizeof g_takeDone, "%s", fin);
        g_takeGen++;
    }
    // (last: the loader may read them now; audio.wav renamed stays reserved, gone: a mode holding it waits and follows it to master.wav
    //  instead of failing on a missing file first; the next take reserves its own path)
    recPathReserve(0, nullptr); recPathReserve(1, renamed ? s_pjRecPath : nullptr);
    g_takeRec[0] = 0;
    s_pjLoop = 0;
    s_pjDoneReq = false;
}
static void pjRecToggle() {
    SdWriteGuard g_;
    if (s_pjRec) {
        PjLock l_;
        if (!s_pjDoneReq) pjWriterStep();   // (what the ring still holds; it may close a whole loop)
        pjRecFinish();
        return;
    }
    if (djRecording()) { snprintf(s_pjMsg, sizeof s_pjMsg, "DJ ENREGISTRE DEJA"); return; }
    if (!pjWriterStart()) { snprintf(s_pjMsg, sizeof s_pjMsg, "PLUS DE MEMOIRE"); return; }
    char dir[32], p[48];
    if (!pjFolder(dir, sizeof dir)) { snprintf(s_pjMsg, sizeof s_pjMsg, "%s", s_pjErr); return; }
    // (PRISE and BOUCLE share their numbers; the card's folder read at each take: a loop renames its file)
    s_pjRecNum = std::max(recHighest("PRISE"), recHighest("BOUCLE")) + 1;
    snprintf(p, sizeof p, "%s/PRISE%03d.wav", dir, s_pjRecNum);
    g_prjSounds = true;
    PjLock l_;
    snprintf(s_pjRecPath, sizeof s_pjRecPath, "%s", p);
    s_pjLoop = 0; s_pjDoneReq = false;
    recPathReserve(1, p);                       // (busy until pjRecFinish() is done: see pjMasterPath())
    if (!recWavOpen(s_pjRecW, p, true)) { s_pjRecW.abort(); recPathReserve(1, nullptr); snprintf(s_pjMsg, sizeof s_pjMsg, "CARTE: ECRITURE REFUSEE"); return; }
    audioRecSource(1);
    if (!audioRecStart(s_pjRecW.channels())) { s_pjRecW.abort(); recPathReserve(1, nullptr); snprintf(s_pjMsg, sizeof s_pjMsg, "PLUS DE MEMOIRE"); return; }
    s_pjRecN = 0; s_pjRecMs = millis();
    s_pjRec = true;
    snprintf(g_takeRec, sizeof g_takeRec, "%s", p);
    snprintf(s_pjMsg, sizeof s_pjMsg, "AUDIO EN COURS");
}

// ---- the panel ----
// The panel's 4th choice (2026-12-05, the owner: "une 4ème option de load config, ce serait un accès beaucoup plus simple que le mode
// dédié"): encoder B (turned or pushed) or F4 shows the projects in the panel, B turned picks, B pushed (or B1) loads; B3 / F4 back.
static bool s_pjList = false;
static void ldScan();
static void ldMove(int d);
static void ldLoad();
static void pjListOpen() { ldScan(); s_pjList = true; }
static void pjEnc(int d) { if (!s_pjList) pjListOpen(); else ldMove(d); }
static void pjPushB() {
    if (!s_pjList) { pjListOpen(); return; }
    if (!s_ldN) return;
    s_pjOpen = false; s_pjList = false;
    ldLoad();
}
static void pjFnKey(uint8_t f) {   // F1..F4 (0..3) while the panel is open: F4 the list (again: back), the others close it
    if (f == 3) { if (s_pjList) s_pjList = false; else pjListOpen(); }
    else { s_pjOpen = false; s_pjList = false; }
}
static void pjBtnLabel(int i, char* lbl, size_t n) {
    if (s_pjList) snprintf(lbl, n, "%s", i == 0 ? "CHARGER" : i == 2 ? "RETOUR" : "-");
    else snprintf(lbl, n, "%s", i == 0 ? "AUDIO" : i == 1 ? "CONFIG" : "NOUVEAU");
}
static void pjOpen() {
    s_pjList = false;
    s_pjOpen = true;
    s_pjCfgDone = s_pjShotDone = false;
    s_pjMsg[0] = 0;
}
static void pjClose() { s_pjOpen = false; s_pjList = false; }
static bool pjIsOpen() { return s_pjOpen; }
static void pjButton(int i) {   // B1..B3 while the panel is open
    SdWriteGuard g_;
    if (s_pjList) { if (i == 0) pjPushB(); else if (i == 2) s_pjList = false; return; }   // (the list: B1 loads, B3 back)
    if (i == 0) {
        if (s_pjRec && !s_pjLoop && millis() - s_pjRecMs < 400) {   // B1 tapped twice: one loop instead (the first tap's start dropped)
            SdWriteGuard g2_;
            PjLock l_;
            s_pjRecW.abort();
            if (!recWavOpen(s_pjRecW, s_pjRecPath, true)) {             // (made again: emptied)
                s_pjRecW.abort(); audioRecStop(); s_pjRec = false; recPathReserve(1, nullptr); g_takeRec[0] = 0;
                snprintf(s_pjMsg, sizeof s_pjMsg, "CARTE: ECRITURE REFUSEE"); return;
            }
            { char m[64]; pjMasterPath(m, sizeof m); recPathReserve(0, m); }   // (the loop may end as master.wav: the old one left alone)
            s_pjRecN = 0;
            s_pjLoopLen = pjLoopLen();
            s_pjLoop = 1;
            s_pjStemPrepReq = true;                                 // (the task opens the tracks' files while it waits)
            snprintf(s_pjMsg, sizeof s_pjMsg, "BOUCLE: ATTENTE 0/%d", s_pjLoopLen);   // (the step block starts it: pjLoopStep())
        } else pjRecToggle();
    }
    else if (pjCopying()) snprintf(s_pjMsg, sizeof s_pjMsg, "COPIE EN COURS...");
    else if (i == 1) {
        s_pjErr = "CARTE: ECRITURE REFUSEE";
        s_pjCfgDone = pjSaveConfig();
        snprintf(s_pjMsg, sizeof s_pjMsg, "%s", s_pjCfgDone ? "CONFIG OK" : s_pjErr);
        // its screen: the next frame, without the panel (its 10 KB taken now, given back once written)
        if (s_pjCfgDone) {
            if (!s_pjShot) s_pjShot = (uint8_t*)smpBigAlloc(128 * 160 / 2);
            if (s_pjShot) s_pjShotAsk = true;
            else { snprintf(s_pjMsg, sizeof s_pjMsg, "OK, SANS L'ECRAN"); Serial.println("[PROJ] screenshot: no 10 KB free"); }
        }
    }
    else {   // the project closed: the next config / take makes another folder (what plays stays as it is)
        prjSet(-1);
        s_pjCfgDone = false;
        snprintf(s_pjMsg, sizeof s_pjMsg, "B2: NOUVEAU DOSSIER");
    }
}
static void pjTick() {   // loop()
    SdWriteGuard g_;
    if (!drum2Playing) s_pjPre = false;
    if (s_pjRec && s_pjLoop == 1) audioRecDropTo(audioRecHead() - pjLoopKeep());   // (waiting for 0/L: dropped but the last ones, no card)
#if !(defined(ESP_PLATFORM) && !defined(SIMULATOR))
    { PjLock l_; pjWriterStep(); }   // (the board: the task "pjRec")
#endif
    if (s_pjDoneReq) { PjLock l_; if (s_pjRec) pjRecFinish(); else s_pjDoneReq = false; }
    static uint32_t s_joyNext = 0;   // the panel open: the joystick's Y = encoder B turned (the projects' list)
    if (s_pjOpen) { if (const int d = joyStepY(s_joyNext)) pjEnc(d); } else s_joyNext = 0;
    pjCopyTick();
    static uint32_t s_shotAskMs = 0;
    const bool shot = s_pjShotAsk || s_pjShotWant;
    if (shot && !s_shotAskMs) { s_shotAskMs = millis(); drawScreen(true); }   // (a frame now: pjDraw() leaves the panel out of it, the display task captures it)
    if (!shot) s_shotAskMs = 0;
    else if ((int32_t)(millis() - s_shotAskMs) > 1000) { s_pjShotAsk = s_pjShotWant = false; s_shotAskMs = 0; free(s_pjShot); s_pjShot = nullptr; snprintf(s_pjMsg, sizeof s_pjMsg, "OK, SANS L'ECRAN"); }
    if (s_pjShotReady) {
        s_pjShotReady = false;
        s_pjShotDone = pjWriteShot();
        free(s_pjShot); s_pjShot = nullptr;
        if (!s_pjShotDone) snprintf(s_pjMsg, sizeof s_pjMsg, "OK, SANS L'ECRAN");
    }
}
static void pjDraw() {   // drawScreen(), over the mode
    // a config's screen: this frame as the mode draws it (drawScreen() holds the display: the frame before it has been sent)
    if (s_pjShotAsk) { s_pjShotAsk = false; s_pjShotWant = true; return; }
    if (s_pjRec && !s_pjOpen) {   // recording: a red tag in the corner
        char b[16]; const uint32_t s = (millis() - s_pjRecMs) / 1000;
        if (s_pjLoop == 1) snprintf(b, sizeof b, "REC 0/%d", s_pjLoopLen);
        else if (s_pjLoop == 2) snprintf(b, sizeof b, "REC %lu/%d", (unsigned long)(s_pjLoopN ? (uint64_t)s_pjRecN * s_pjLoopLen / s_pjLoopN + 1 : 0), s_pjLoopLen);
        else snprintf(b, sizeof b, "REC %lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60));
        oled.setFont(u8g2_font_5x7_tf);
        const int w = oled.getStrWidth(b) + 4;
        oled.setDrawColor(0); oled.drawBox(128 - w, 0, w, 9); oled.setDrawColor(1);
        oled.drawStr(128 - w + 2, 7, b);
        colRect(128 - w, 0, w, 9, GC_RED);
    }
    if (!s_pjOpen) return;
    const int x = 8, y = 26, w = 112, h = 92;
    if (s_pjList) {   // the projects (LOAD's list), the picked one loaded by B pushed
        oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
        oled.drawFrame(x, y, w, h);
        oled.drawBox(x, y, w, 12);
        oled.setFont(u8g2_font_6x10_tf);
        oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "CHARGER"); oled.setDrawColor(1);
        oled.setFont(u8g2_font_5x7_tf);
        colRect(x, y, w, h, GC_WHITE);
        colRect(x, y, w, 16, GC_CYAN);
        if (!s_ldN) { oled.drawStr(x + 4, y + 30, "AUCUN PROJET"); return; }
        const int rows = 7, top = s_ldCur < rows ? 0 : s_ldCur - rows + 1;
        char b[32];
        for (int k = 0; k < rows && top + k < s_ldN; k++) {
            const int i = top + k, ly = y + 23 + k * 9;
            if (s_ldName[i][0]) snprintf(b, sizeof b, "P%03d %s", s_ldNum[i], s_ldName[i]);
            else snprintf(b, sizeof b, "P%03d %s", s_ldNum[i], s_ldMode[i]);
            if (i == s_ldCur) { oled.drawBox(x + 2, ly - 7, w - 4, 9); oled.setDrawColor(0); }
            oled.drawStr(x + 5, ly, b);
            oled.setDrawColor(1);
            if (i == s_ldCur) colRect(x, ly - 7, w, 9, GC_YELLOW);
        }
        oled.drawStr(x + 4, y + h - 3, "B: CHOISIR, POUSSER");
        return;
    }
    oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
    oled.drawFrame(x, y, w, h);
    oled.drawBox(x, y, w, 12);
    oled.setFont(u8g2_font_6x10_tf);
    char b[32];
    if (s_pjNum >= 0) snprintf(b, sizeof b, "PROJET P%03d", s_pjNum); else snprintf(b, sizeof b, "SANS PROJET");
    oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, b); oled.setDrawColor(1);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(x + 4, y + 21, s_pjNum >= 0 ? s_pjName : "B2 EN CREE UN");
    if (s_pjRec && s_pjLoop == 1) snprintf(b, sizeof b, "B1 BOUCLE: 0/%d...", s_pjLoopLen);
    else if (s_pjRec && s_pjLoop == 2) snprintf(b, sizeof b, "B1 BOUCLE %lu/%d", (unsigned long)(s_pjLoopN ? (uint64_t)s_pjRecN * s_pjLoopLen / s_pjLoopN + 1 : 0), s_pjLoopLen);
    else if (s_pjRec) { const uint32_t s = (millis() - s_pjRecMs) / 1000; snprintf(b, sizeof b, "B1 AUDIO: STOP %lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60)); }
    else snprintf(b, sizeof b, "B1 AUDIO (X2 BOUCLE)");
    oled.drawStr(x + 4, y + 34, b);
    oled.drawStr(x + 4, y + 45, s_pjCfgDone ? "B2 CONFIG  OK" : "B2 CONFIG + ECRAN");
    oled.drawStr(x + 4, y + 56, "B3 NOUVEAU PROJET");
    oled.drawStr(x + 4, y + 67, "B / F4: CHARGER");
    if (pjCopying()) {   // the sounds coming into the folder
        snprintf(b, sizeof b, "COPIE SONS %d/%d", std::min(s_cpCur + 1, s_cpN), s_cpN); oled.drawStr(x + 4, y + 79, b);
        oled.drawFrame(x + 4, y + 83, w - 8, 5);
        oled.drawBox(x + 5, y + 84, (int)((uint64_t)(w - 10) * (s_cpSize ? s_cpAt : 0) / (s_cpSize ? s_cpSize : 1)), 3);
    } else if (s_pjMsg[0]) oled.drawStr(x + 4, y + 83, s_pjMsg);
    colRect(x, y, w, h, GC_WHITE);
    colRect(x, y, w, 12, GC_RED);
    colRect(x + 1, y + 13, w - 2, 9, s_pjNum >= 0 ? GC_YELLOW : GC_GREY);
    colRect(x + 1, y + 27, w - 2, 8, s_pjRec ? GC_RED : GC_WHITE);
    colRect(x + 1, y + 38, w - 2, 8, s_pjCfgDone ? GC_GREEN : GC_WHITE);
    colRect(x + 1, y + 60, w - 2, 8, GC_CYAN);
}

// ==================== MODE_LOAD: the presets' manager ====================
// The projects of /PROJETS (the folders holding a projet.grv, newest first), each its name (2026-12-08, the owner: "un mode de gestion
// des preset enregistrés, permettant de les charger / supprimer / renommer [...] via une combinaison de 2 mots parmi une grande liste").
// The list: encoder B / the joystick's Y / the keys pick one (the picked key again: loaded), B pushed or B1 / F1 load it (its mode
// entered), B2 / F2 NOMMER, B3 / F4 SUPPRIMER (B3 again: the folder removed; anything else cancels). Naming: two wheels, encoder A the
// noun, B the adjective (the joystick: X the wheel, Y its word), B1 / B pushed OK, B2 HASARD (both drawn), B3 ANNULER.
// The card's work (load, nom.txt, the removal) is done by ldTick() (loop()): the keys' hook only asks (it runs on the keys' task).
static void ldScan() {
    s_ldN = 0; s_ldCur = 0; s_ldPrev = -2;
    if (!sdReady) return;
    File dir = SD.open(PJ_DIR); bool isDir = false;
    for (String full = dir && dir.isDirectory() ? dir.getNextFileName(&isDir) : String(); full.length() && s_ldN < LD_MAX; full = dir.getNextFileName(&isDir)) {
        const char* nm = strrchr(full.c_str(), '/'); nm = nm ? nm + 1 : full.c_str();
        if (!isDir || (nm[0] != 'P' && nm[0] != 'p')) continue;
        const int k = atoi(nm + 1);
        char p[48]; snprintf(p, sizeof p, PJ_DIR "/%s/projet.grv", nm);
        File f = SD.open(p, FILE_READ);
        if (!f) continue;
        // the mode's name: the file's 2nd entry (pjMode, then pjModeName)
        char mode[12] = "?"; char mg[8]; uint8_t l; char en[40]; uint32_t sz;
        if (f.read((uint8_t*)mg, 8) == 8 && !memcmp(mg, "GRVPROJ1", 8)) {
            for (int e = 0; e < 3; e++) {
                if (f.read(&l, 1) != 1 || l >= sizeof en || f.read((uint8_t*)en, l) != l || f.read((uint8_t*)&sz, 4) != 4) break;
                en[l] = 0;
                if (!strcmp(en, "pjModeName") && sz == sizeof mode) { f.read((uint8_t*)mode, sz); mode[sizeof mode - 1] = 0; break; }
                f.seek(f.position() + sz);
            }
        }
        f.close();
        s_ldNum[s_ldN] = (int16_t)k;
        snprintf(s_ldMode[s_ldN], sizeof s_ldMode[0], "%s", mode);
        snprintf(p, sizeof p, PJ_DIR "/%s/ecran.bmp", nm); s_ldHas[s_ldN] = SD.exists(p) ? 1 : 0;
        psReadName(k, s_ldName[s_ldN], sizeof s_ldName[0]);
        s_ldN++;
    }
    if (dir) dir.close();
    for (int i = 1; i < s_ldN; i++)   // newest (the highest number) first
        for (int j = i; j > 0 && s_ldNum[j] > s_ldNum[j - 1]; j--) {
            std::swap(s_ldNum[j], s_ldNum[j - 1]); std::swap(s_ldHas[j], s_ldHas[j - 1]);
            char t[16]; memcpy(t, s_ldMode[j], 12); memcpy(s_ldMode[j], s_ldMode[j - 1], 12); memcpy(s_ldMode[j - 1], t, 12);
            memcpy(t, s_ldName[j], 16); memcpy(s_ldName[j], s_ldName[j - 1], 16); memcpy(s_ldName[j - 1], t, 16);
        }
}
static void ldReadPreview();
static uint8_t  s_ldView = 0;                   // 0 the list, 1 naming the picked one
static bool     s_ldDelAsk = false;             // SUPPRIMER asked (B3 again confirms)
static int      s_rnW[2] = {0, 0};              // naming: the noun's, the adjective's place in their lists
static uint8_t  s_rnCol = 0;                    // the wheel the joystick turns
static volatile uint8_t s_ldReq = 0;            // asked from a hook: 1 load, 2 delete, 3 the name written
static int      s_ldLastReq = 0;                // (the test runner: the last request done)

static void ldLoad() {
    if (s_ldCur >= s_ldN) { msgShow("LOAD", "AUCUN PROJET"); return; }
    if (pjCopying()) { msgShow("LOAD", "COPIE EN COURS..."); return; }
    char p[48]; snprintf(p, sizeof p, PJ_DIR "/P%03d/projet.grv", s_ldNum[s_ldCur]);
    const int r = pjLoadFile(p);
    if (r < 0) { msgShow("LOAD", r == -1 ? "LECTURE IMPOSSIBLE" : "FICHIER ABIME"); return; }
    prjSet(s_ldNum[s_ldCur]);   // (the open project: what is recorded now goes in its folder)
    pjApply();
    char b[24];
    if (s_ldName[s_ldCur][0]) snprintf(b, sizeof b, "%s", s_ldName[s_ldCur]);
    else snprintf(b, sizeof b, "P%03d %s", s_ldNum[s_ldCur], s_ldMode[s_ldCur]);
    msgShow("PROJET CHARGE", b);
}
static void ldRescanAt(int num) {   // the list read again, the cursor on that folder (or where it was)
    const int was = s_ldCur;
    ldScan();
    s_ldCur = s_ldN ? std::min(was, s_ldN - 1) : 0;
    for (int i = 0; i < s_ldN; i++) if (s_ldNum[i] == num) { s_ldCur = i; break; }
}
PSRAM_TABLE(s_ldDelNames, char[16][96]);   // (2026-12-22: PSRAM, the internal heap was ~10 KB)
static bool ldDeleteNow() {   // the picked folder: its files, then itself (never anything outside it)
    if (s_ldCur >= s_ldN || pjCopying()) return false;
    const int num = s_ldNum[s_ldCur];
    char dirp[32]; snprintf(dirp, sizeof dirp, PJ_DIR "/P%03d", num);
    if (num == g_prjNum) { if (s_pjRec || recAnyOpen()) return false; prjSet(-1); }   // (the open one: closed)
    auto& names = PSRAM_TAB(s_ldDelNames);   // (16 at a time: listed first, removed after the listing is closed)
    bool ok = true;
    for (int pass = 0; pass < 64 && ok; pass++) {
        File dir = SD.open(dirp);
        bool isDir = false;
        ok = dir && dir.isDirectory();
        int n = 0;
        if (ok) for (String full = dir.getNextFileName(&isDir); full.length() && n < 16; full = dir.getNextFileName(&isDir)) {
            if (isDir) { ok = false; continue; }   // (a folder inside: not ours, the preset's folder kept)
            snprintf(names[n++], sizeof names[0], "%s/%s", dirp, recBase(full.c_str()));
        }
        if (dir) dir.close();
        if (!n) break;
        for (int i = 0; i < n; i++) {
            if (isAudioFile(names[i])) { char c[64]; smpCachePath(names[i], c, sizeof c); SD.remove(c); }   // (its .smp cache)
            if (!SD.remove(names[i])) ok = false;
        }
    }
    if (ok) ok = SD.rmdir(dirp);
    Serial.printf("[PROJ] %s %s\n", dirp, ok ? "removed" : "REMOVAL FAILED");
    ldRescanAt(-1);
    return ok;
}
static void ldNameOpen() {
    if (s_ldCur >= s_ldN) return;
    const char* nm = s_ldName[s_ldCur];
    const char* sp = strchr(nm, ' ');
    const int a = sp ? psWordIdx(kPsNoun, PS_NOUNS, nm, (size_t)(sp - nm)) : -1;
    const int b = sp ? psWordIdx(kPsAdj, PS_ADJS, sp + 1, strlen(sp + 1)) : -1;
    s_rnW[0] = a >= 0 ? a : (int)random(PS_NOUNS);
    s_rnW[1] = b >= 0 ? b : (int)random(PS_ADJS);
    s_rnCol = 0;
    s_ldView = 1;
}
static void ldNameStep(int col, int d) {   // a wheel turned (stops at its list's ends)
    const int n = col ? PS_ADJS : PS_NOUNS;
    s_rnW[col] = grvClamp(s_rnW[col] + d, 0, n - 1);
    s_rnCol = (uint8_t)col;
}
static void ldNameRandom() { s_rnW[0] = (int)random(PS_NOUNS); s_rnW[1] = (int)random(PS_ADJS); }
static void ldNameSaveNow() {
    if (s_ldCur >= s_ldN) { s_ldView = 0; return; }
    char nm[16]; snprintf(nm, sizeof nm, "%s %s", kPsNoun[s_rnW[0]], kPsAdj[s_rnW[1]]);
    const int num = s_ldNum[s_ldCur];
    if (psWriteName(num, nm)) { snprintf(s_ldName[s_ldCur], sizeof s_ldName[0], "%s", nm); msgShow("NOM", nm); if (num == g_prjNum) snprintf(s_pjName, sizeof s_pjName, "%s", nm); }
    else msgShow("NOM", "ECRITURE REFUSEE");
    s_ldView = 0;
}
// The three actions, from any hook (done by ldTick())
static void ldAskLoad() { if (s_ldN) s_ldReq = 1; }
static void ldB1() {
    if (s_ldView == 1) { s_ldReq = 3; return; }
    s_ldDelAsk = false;
    ldAskLoad();
}
static void ldB2() {
    if (s_ldView == 1) { ldNameRandom(); return; }
    s_ldDelAsk = false;
    ldNameOpen();
}
static void ldB3() {
    if (s_ldView == 1) { s_ldView = 0; return; }   // ANNULER
    if (!s_ldN) return;
    if (s_ldDelAsk) { s_ldDelAsk = false; s_ldReq = 2; } else s_ldDelAsk = true;
}
static void ldPushB() { if (s_ldView == 1) s_ldReq = 3; else if (s_ldDelAsk) s_ldDelAsk = false; else ldAskLoad(); }
static void ldMove(int d) { s_ldDelAsk = false; if (s_ldN) s_ldCur = (s_ldCur + d % s_ldN + s_ldN) % s_ldN; }
// Encoders (HWV2, main.cpp): naming, A the noun and B the adjective (a fast turn x4); the list, B the cursor. True: A was taken.
static bool ldEnc(int ea, int eb) {
    if (s_ldView == 1) {
        static uint32_t lastA = 0, lastB = 0;
        const uint32_t now = millis();
        if (ea) { ldNameStep(0, ea * ((abs(ea) > 1 || now - lastA < 40) ? 4 : 1)); lastA = now; }
        if (eb) { ldNameStep(1, eb * ((abs(eb) > 1 || now - lastB < 40) ? 4 : 1)); lastB = now; }
        return true;
    }
    if (eb) ldMove(eb);
    return false;
}
static void ldEnter(uint8_t prev) { (void)prev; s_ldView = 0; s_ldDelAsk = false; s_ldReq = 0; ldScan(); }
// The old buttons (HWV1's B1 / B2 / B4; HWV2's F1 / F2 / F4)
static void ldButton(uint8_t btn, bool pressed) {
    if (!pressed) return;
    if (btn == 0) ldB1(); else if (btn == 1) ldB2(); else if (btn == 3) ldB3();
}
static bool ldModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3
    if (act) { if (i == 0) ldB1(); else if (i == 1) ldB2(); else ldB3(); }
    if (s_ldView == 1) snprintf(lbl, n, "%s", i == 0 ? "OK" : i == 1 ? "HASARD" : "ANNULER");
    else snprintf(lbl, n, "%s", i == 0 ? "CHARGER" : i == 1 ? "NOMMER" : s_ldDelAsk ? "OUI" : "SUPPR");
    return true;
}
static void ldKey(uint8_t row, uint8_t col, bool pressed) {   // the 16 keys: the list's first 16 (the picked key again: loaded)
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    if (s_ldView == 1) return;
    if (s_ldDelAsk) { s_ldDelAsk = false; return; }   // (a key cancels the removal, does nothing else)
    const int i = (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);
    if (i >= s_ldN) return;
    if (i == s_ldCur) ldAskLoad(); else s_ldCur = i;
}
static void ldPots() {}
static void ldTick() {
    static uint32_t next = 0, nextX = 0;
    if (!pjIsOpen() && !menuOpen) {
        if (s_ldView == 1) {   // naming: the joystick's X the wheel, Y its word
            const float jx = cachedJoyX / 64.0f;
            const int dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
            if (!dx) nextX = 0; else if (!nextX) { s_rnCol = dx > 0 ? 1 : 0; nextX = 1; }
            if (const int d = joyStepY(next)) ldNameStep(s_rnCol, -d);   // (up: the previous word)
        } else if (const int d = joyStepY(next)) ldMove(d);
    }
    const uint8_t r = s_ldReq;
    if (r) {
        s_ldReq = 0; s_ldLastReq = r;
        if (r == 1) ldLoad();
        else if (r == 2) { const bool ok = ldDeleteNow(); msgShow(ok ? "PROJET SUPPRIME" : "SUPPRESSION", ok ? "" : "REFUSEE"); }
        else if (r == 3) ldNameSaveNow();
    }
    ldReadPreview();
}
static CtrlLabels ldLabels() {
    if (s_ldView == 1) return {"-", "-", "-", "-", "-", "OK", "HASARD", "-", "ANNULER"};
    return {"-", "-", "-", "-", "-", "CHARGER", "NOMMER", "-", s_ldDelAsk ? "OUI" : "SUPPR"};
}
static int s_ldSounds = 0;                       // the picked one's sounds
static void ldReadPreview() {   // the picked project's sounds and its screen, if any
    if (s_ldPrev == s_ldCur) return;
    s_ldPrev = s_ldCur; s_ldPrevOk = false;
    s_ldSounds = s_ldCur < s_ldN ? prjSounds(s_ldNum[s_ldCur]) : 0;
    if (s_ldCur >= s_ldN || !(s_ldHas[s_ldCur] & 1)) return;
    if (!s_ldPrevImg) s_ldPrevImg = (uint16_t*)smpBigAlloc(128 * 160 * 2);
    if (!s_ldPrevImg) return;
    char p[48]; snprintf(p, sizeof p, PJ_DIR "/P%03d/ecran.bmp", s_ldNum[s_ldCur]);
    File f = SD.open(p, FILE_READ);
    if (!f) return;
    uint8_t* line = (uint8_t*)g_ioScratch;
    bool ok = f.seek(54);
    for (int y = 159; y >= 0 && ok; y--) {
        ok = f.read(line, 384) == 384;
        for (int x = 0; x < 128 && ok; x++)
            s_ldPrevImg[y * 128 + x] = (uint16_t)(((line[x * 3 + 2] & 0xF8) << 8) | ((line[x * 3 + 1] & 0xFC) << 3) | (line[x * 3] >> 3));
    }
    f.close();
    s_ldPrevOk = ok;
}
static void ldLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int li = crdToIdx((KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c), 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int i = (KBD_NOTE_ROWS - 1 - r) * 4 + (KBD_COLS - 1 - c);   // 0 = the top-left key
        if (i < s_ldN) leds[li] = i == s_ldCur ? CRGB(200, 200, 200) : CRGB(0, 0, 40);   // (the strip: code (r, g, b) seen as (g, b, r))
    }
}
static void ldDrawNaming() {   // two wheels: the noun, the adjective; the picked words in the middle, boxed
    char b[32];
    oled.setFont(u8g2_font_6x10_tf);
    snprintf(b, sizeof b, "NOMMER P%03d", s_ldCur < s_ldN ? s_ldNum[s_ldCur] : 0);
    oled.drawStr(2, 9, b);
    oled.drawHLine(0, 11, 128);
    colRect(0, 0, 128, 11, GC_CYAN);
#ifdef GRVEP_HWV2
    const int half = 3, cy = 62, dy = 10;
#else
    const int half = 1, cy = 32, dy = 10;
#endif
    for (int col = 0; col < 2; col++) {
        const char* const* list = col ? kPsAdj : kPsNoun;
        const int n = col ? PS_ADJS : PS_NOUNS, cx = col ? 96 : 32;
        for (int k = -half; k <= half; k++) {
            const int i = s_rnW[col] + k;
            if (i < 0 || i >= n) continue;
            const int y = cy + k * dy;
            if (!k) {
                oled.setFont(u8g2_font_6x10_tf);
                const int w = oled.getStrWidth(list[i]);
                oled.drawBox(cx - 31, y - 9, 62, 12);
                oled.setDrawColor(0); oled.drawStr(cx - w / 2, y, list[i]); oled.setDrawColor(1);
                colRect(cx - 32, y - 9, 64, 12, s_rnCol == col ? GC_YELLOW : GC_WHITE);
            } else {
                oled.setFont(u8g2_font_5x7_tf);
                oled.drawStr(cx - oled.getStrWidth(list[i]) / 2, y - 1, list[i]);
                colRect(cx - 32, y - 8, 64, 9, GC_GREY);
            }
        }
    }
#ifdef GRVEP_HWV2
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(4, 18 + 3, "A: NOM");
    oled.drawStr(124 - oled.getStrWidth("B: ADJECTIF"), 18 + 3, "B: ADJECTIF");
    colRect(0, 14, 128, 9, GC_GREY);
    snprintf(b, sizeof b, "%s %s", kPsNoun[s_rnW[0]], kPsAdj[s_rnW[1]]);
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawFrame(0, 98, 128, 16);
    oled.drawStr(64 - oled.getStrWidth(b) / 2, 110, b);
    colRect(0, 98, 128, 16, GC_GREEN);
#endif
}
static void ldDraw(char* buf, size_t bufN) {
    (void)buf; (void)bufN;
    if (s_ldView == 1) { ldDrawNaming(); return; }
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(2, 9, "PROJETS");
    oled.setFont(u8g2_font_5x7_tf);
    char b[32];
    if (s_ldN) { snprintf(b, sizeof b, "%d", s_ldN); oled.drawStr(126 - oled.getStrWidth(b), 8, b); }
    oled.drawHLine(0, 11, 128);
    colRect(0, 0, 128, 11, GC_CYAN);
    if (!sdReady) { oled.drawStr(4, 40, "PAS DE CARTE SD"); return; }
    if (!s_ldN) { oled.drawStr(4, 40, "AUCUN PROJET"); oled.drawStr(4, 52, "B1 + B3: ENREGISTRER"); return; }
    // the list on the left: 10 lines around the cursor, each its name (or its folder and mode when it has none)
    const int rows = 10, top = s_ldCur < rows / 2 ? 0 : s_ldCur - rows / 2 + 1 > s_ldN - rows ? (s_ldN - rows > 0 ? s_ldN - rows : 0) : s_ldCur - rows / 2 + 1;
    for (int k = 0; k < rows && top + k < s_ldN; k++) {
        const int i = top + k, y = 21 + k * 9;
        if (s_ldName[i][0]) snprintf(b, sizeof b, "%s", s_ldName[i]);
        else snprintf(b, sizeof b, "P%03d %s", s_ldNum[i], s_ldMode[i]);
        if (i == s_ldCur) { oled.drawBox(0, y - 7, 79, 9); oled.setDrawColor(0); }
        oled.drawStr(2, y, b);
        oled.setDrawColor(1);
        colRect(0, y - 7, 80, 9, i == s_ldCur ? GC_YELLOW : GC_WHITE);
    }
    // on the right, the picked one: its saved screen (a third of its size), its folder, its mode, what it holds
    const int px = 83, py = 14;
    oled.drawFrame(px - 1, py - 1, 45, 55);
#ifdef GRVEP_HWV2
    if (s_ldPrevOk && s_ldPrevImg && colBgBegin()) {
        for (int y = 0; y < 53; y++) for (int x = 0; x < 43; x++) {
            const uint16_t c = s_ldPrevImg[(y * 3 + 1) * 128 + x * 3 + 1];
            int best = 0; long bd = 1L << 30;   // the nearest of the palette's colours
            for (int k = 0; k < GC_COUNT; k++) {
                const uint32_t q = g_grvPal[k];
                const long dr = (long)((c >> 8) & 0xF8) - (long)((q >> 16) & 0xFF), dg = (long)((c >> 3) & 0xFC) - (long)((q >> 8) & 0xFF), db = (long)((c << 3) & 0xF8) - (long)(q & 0xFF);
                const long dd = dr * dr + dg * dg + db * db;
                if (dd < bd) { bd = dd; best = k; }
            }
            colBgRect(px + x, py + y, 1, 1, (uint8_t)best);
        }
    } else
#endif
        oled.drawStr(px + 8, py + 28, "-");
    snprintf(b, sizeof b, "P%03d", s_ldNum[s_ldCur]); oled.drawStr(px, 79, b);
    oled.drawStr(px, 88, s_ldMode[s_ldCur]);
    colRect(px - 3, 72, 48, 18, GC_WHITE);
    if (s_ldSounds) { snprintf(b, sizeof b, "%d SONS", s_ldSounds); oled.drawStr(px, 97, b); colRect(px - 3, 90, 48, 8, GC_RED); }
    if (s_ldDelAsk) {   // the removal asked: B3 again
        const int x = 10, y = 40, w = 108, h = 44;
        oled.setDrawColor(0); oled.drawBox(x, y, w, h); oled.setDrawColor(1);
        oled.drawFrame(x, y, w, h);
        oled.drawBox(x, y, w, 12);
        oled.setFont(u8g2_font_6x10_tf);
        oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "SUPPRIMER ?"); oled.setDrawColor(1);
        oled.setFont(u8g2_font_5x7_tf);
        if (s_ldName[s_ldCur][0]) snprintf(b, sizeof b, "P%03d %s", s_ldNum[s_ldCur], s_ldName[s_ldCur]);
        else snprintf(b, sizeof b, "P%03d %s", s_ldNum[s_ldCur], s_ldMode[s_ldCur]);
        oled.drawStr(x + 4, y + 24, b);
        if (s_ldSounds) { snprintf(b, sizeof b, "B3: OUI, ET %d SONS", s_ldSounds); oled.drawStr(x + 4, y + 36, b); }
        else oled.drawStr(x + 4, y + 36, "B3: OUI  AUTRE: NON");
        colRect(x, y, w, h, GC_WHITE);
        colRect(x, y, w, 16, GC_RED);
    }
}

// The test runner's metrics (pjopen, pjcount, pjnum, pjcfg, pjshot, pjrec, pjaudios, pjknob1)
long simtProj(int what) {
    switch (what) {
        case 0: return s_pjOpen;
        case 1: ldScan(); return s_ldN;
        case 2: return s_pjNum;
        case 3: return s_pjCfgDone;
        case 4: return s_pjShotDone;
        case 5: return s_pjRec;
        case 6: return (long)(s_pjRecN / 441);   // the audio recorded, in 1/100 s
        case 7: return audioFeKnobValue(0, fmEd);
        case 8: return s_ldView;                                                   // LOAD: 1 naming
        case 9: return s_ldDelAsk;                                                 // ... the removal asked
        case 10: return s_ldCur < s_ldN ? s_ldNum[s_ldCur] : -1;                   // ... the picked folder's number
        case 11: return s_ldCur < s_ldN && s_ldName[s_ldCur][0];                   // ... it has a name
        case 12: return s_rnW[0];                                                  // ... the naming wheels
        case 13: return s_rnW[1];
        case 14: {                                                                 // ... the picked one's name, as its two words' places
            if (s_ldCur >= s_ldN) return -1;
            const char* nm = s_ldName[s_ldCur]; const char* sp = strchr(nm, ' ');
            if (!sp) return -1;
            return psWordIdx(kPsNoun, PS_NOUNS, nm, (size_t)(sp - nm)) * 1000 + psWordIdx(kPsAdj, PS_ADJS, sp + 1, strlen(sp + 1));
        }
        case 15: return s_ldLastReq;
        case 16: return s_pjLoop;                                                  // one loop: 1 waiting, 2 recording
        case 17: return s_pjLoopLen;
        case 18: return (long)s_pjRecN;                                            // the samples written
        case 19: return (long)s_pjLoopN;                                           // ... a loop's length in samples
        case 20: return s_pjStemOn;                                                 // the loop's tracks recording
        case 21: return s_pjStemKept;                                              // ... kept at its end (-1: none tried)
        case 22: return pjCopying() ? s_cpN - s_cpCur : 0;                         // the sounds still to copy
        case 23: return g_prjNum >= 0 ? prjSounds(g_prjNum) : -1;                  // the open project's sounds
        case 24: {                                                                 // the sounds the modes hold outside the open project (/REC, others)
            int k = 0; char d[24]; recDir(d, sizeof d);
            pjRefs([&](char* path, size_t) { if ((!strncmp(path, "/REC/", 5) || !strncmp(path, "/PROJETS/", 9)) && strncmp(path, d, strlen(d))) k++; });
            return k;
        }
        default: return -1;
    }
}

// ---- the card pulled out / put back while running (2026-12-05, the owner: "je veux pouvoir retirer et remettre la carte sd en cours
// d'utilisation"): loop()'s hot-swap poll calls these. Lost: every recording closed (what it wrote is kept as far as the card took it),
// the sampler's open files closed, the samples stopped; the synths, sequencers and the mode go on. Back: mounted again, the browser read.
static void sdCardLost() {
    { PjLock l_; if (s_pjRec) { audioRecStop(); s_pjRec = false; s_pjLoop = 0; s_pjDoneReq = false; s_pjRecW.finish(); if (s_pjStemOn || s_pjStemReady || s_pjStemPrepReq) pjStemsClose(false); } }
    recPathReserve(0, nullptr); recPathReserve(1, nullptr); g_takeRec[0] = 0;
    micRecStop();
    lpRecEnd(false);
    if (s_djRec) { audioRecStop(); s_djRec = false; s_djRecW.finish(); }
    duoTsLive(0); duoTsLive(1);
    s_pjShotAsk = s_pjShotWant = false;
    pjCopyAbort();
    audioDJPlayPause(false);
    audioStopAllSamples();
    audioSSCloseFiles();
    audioDJCloseFiles();
    msgShow("CARTE SD", "RETIREE");
}
static void sdCardBack() {
    msgShow("CARTE SD", "OK");
}

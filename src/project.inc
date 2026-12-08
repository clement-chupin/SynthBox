// REC and LOAD (2026-12-04, the owner: "une fonctionnalité REC dans tous les modes, qui permet de choisir d'enregistrer sur la carte sd :
// l'audio, la config actuelle (l'instrument choisi, le pattern édité, les paramètres, les automations de paramètres...), un screenshot de
// l'écran actuel" + "un mode LOAD qui vient charger une config, et qui nous place dans le dernier mode sélectionné"; picked: B1 + B3
// together open REC, a config is the whole project).
//
// REC (HWV2: B1 + B3 pressed together, hwv2QuickTick()): a panel over the mode, B1 the AUDIO (the output, mono 16-bit 44.1 kHz, as DJ's
// "mix to the card": started, stopped by B1 again from the panel), B2 the CONFIG, B3 the SCREEN (the next frame without the panel, a
// 24-bit BMP). A key, an F key or encoder A's push closes it. Everything a panel saves goes in one folder, /PROJETS/Pnnn/ (projet.grv,
// ecran.bmp, audio.wav), made at its first save.
// The project file: "GRVPROJ1", then entries [name length u8][name][size u32][bytes], each a variable of the table below (kPj[]): a
// load reads the entries it knows whose size has not changed and skips the others (a later firmware reads an older file, a struct
// that grew is left at its value). After the load, the engines are told (FX chain, mixer, FM instruments and knobs, METAL / MACHINE /
// SIREN pads, the sequencers' live patterns, ALEA / SAMPS / SAMPL's files) and the saved mode is entered.
// Not saved: what lives on the card (MICRO's /REC/MICKEYS.TXT already is), DJ / STONE / GRANU / SLICER's files and windows, EUCLI /
// GROOVE / DR2 / I303's own state, the settings (PARAM: flash).

#define PJ_DIR "/PROJETS"
static int      s_pjNum = -1;                  // the panel's folder (-1: none made yet this time)
static bool     s_pjOpen = false;
static bool     s_pjCfgDone = false, s_pjShotDone = false;
static bool     s_pjRec = false;               // the audio being recorded
static File     s_pjRecF;
static uint32_t s_pjRecN = 0, s_pjRecMs = 0;
static int      s_pjRecNum = -1;
static volatile bool s_pjShotWant = false, s_pjShotReady = false;
static uint8_t* s_pjShot = nullptr;            // 128 x 160 palette indexes, 4 bits each (10 KB, taken for one screenshot, freed after)
static char     s_pjMsg[24] = "";

// ---- MODE_LOAD's list (also the REC panel's 4th choice) ----
#define LD_MAX 64
PSRAM_TABLE(s_ldNum, int16_t[LD_MAX]);
#define s_ldNum PSRAM_TAB(s_ldNum)
PSRAM_TABLE(s_ldMode, char[LD_MAX][12]);
#define s_ldMode PSRAM_TAB(s_ldMode)
PSRAM_TABLE(s_ldHas, uint8_t[LD_MAX]);          // bit 0 the screen, bit 1 the audio
#define s_ldHas PSRAM_TAB(s_ldHas)
static int      s_ldN = 0, s_ldCur = 0;
static int      s_ldPrev = -2;                  // the screen read for (s_ldCur)
static uint16_t* s_ldPrevImg = nullptr;         // its 128 x 160 RGB565 (PSRAM, shared with the capture's buffer)
static bool     s_ldPrevOk = false;

// ---- what a project holds ----
static float   pjFxPar[FX_COUNT][4];
static bool    pjFxAct[FX_COUNT];
static int     pjFeKnob[FM_TRACKS][4];
PSRAM_TABLE(pjSmpPath, char[KBD_NOTE_ROWS][KBD_COLS][96]);   // (3 KB: PSRAM, as the other tables of the UI)
#define pjSmpPath PSRAM_TAB(pjSmpPath)
static uint8_t pjMode = 0;
static char    pjModeName[12];
struct PjVar { const char* name; void* (*ptr)(bool load); uint32_t size; };
#define PJV(x)          {#x, [](bool) -> void* { return (void*)&(x); }, (uint32_t)sizeof(x)}
#define PJM(nm, get, n) {nm, [](bool ld) -> void* { get }, (uint32_t)(n)}
static const PjVar kPj[] = {
    PJV(pjMode), PJV(pjModeName), PJV(bpm), PJV(gVolLocal), PJV(g_seqInitLen),
    // the sequencers' bank (DRUMS2 / 303S / SYNS / SAMPS, FM1 / FM2's patterns), the patterns playing
    PJV(g_drumPats), PJV(g_303sPats), PJV(g_synsPats), PJV(g_sampsPats), PJV(g_patFilled), PJV(gestActPat), PJV(gestSeqVol),
    PJV(fm1Pats), PJV(fm2Pats), PJV(fmT), PJV(fmEd), PJV(pjFeKnob),
    PJV(drum2Pitch), PJV(drum2Decay), PJV(drum2Volume),
    PJV(ss2Path), PJV(ss2PadAlt), PJV(ss2Pitch), PJV(ss2Len), PJV(ss2VolDb), PJV(ss2Rnd),
    PJV(t303Cutoff), PJV(t303Reso), PJV(t303EnvMod), PJV(t303Decay), PJV(t303Wave), PJV(t303Oct), PJV(t303Patch),
    PJV(t303SustainOn), PJV(t303SlideOn), PJV(t303Duration), PJV(t303ToneIdx),
    PJV(pjSmpPath),
    // DRUMS (TRIBE), TRIG, ALEA, SIREN, METAL, MACHINE: their memory (made at the load if the mode was never entered)
    PJM("trMem", if (ld) trEnsure(); return trMem;, sizeof(TrMem)),
    PJV(trCur), PJV(trMute), PJV(trArmAlt), PJV(trPitch), PJV(trDecay), PJV(trLevel), PJV(trRoll), PJV(trDir), PJV(trSpeed), PJV(trOddEven),
    PJM("tgMem", if (ld) tgEnsure(); return tgMem;, sizeof(TgMem)),
    PJV(tgCur), PJV(tgGroove), PJV(tgMute), PJV(tgPitch), PJV(tgDecay), PJV(tgLevel), PJV(tgDrift),
    PJM("al.path", if (ld) alEnsure(); return alMem ? (void*)alMem->path : nullptr;, sizeof(AleaMem::path)),
    PJM("al.seq",  if (ld) alEnsure(); return alMem ? (void*)alMem->seq : nullptr;,  sizeof(AleaMem::seq)),
    PJM("al.lk",   if (ld) alEnsure(); return alMem ? (void*)alMem->lk : nullptr;,   sizeof(AleaMem::lk)),
    PJM("al.plen", if (ld) alEnsure(); return alMem ? (void*)alMem->plen : nullptr;, sizeof(AleaMem::plen)),
    PJV(alPat), PJV(alPitch), PJV(alLen), PJV(alVolDb),
    PJM("srMem", if (ld) srEnsure(); return srMem;, sizeof(SrMem)),
    PJV(srCur), PJV(srDlyMs), PJV(srFb), PJV(srTone), PJV(srRvb),
    PJM("mtMem", if (ld) mtEnsure(); return mtMem;, sizeof(MtMem)),
    PJV(mtCur),
    PJM("mcMem", if (ld) mcEnsure(); return mcMem;, sizeof(McMem)),
    PJM("btMem", if (ld) btEnsure(); return btMem;, sizeof(BtMem)),   // BEAT (2026-12-08)
    PJV(grFile), PJV(grPos), PJV(grSize), PJV(grDens), PJV(grPitch), PJV(grSpray), PJV(grSpread), PJV(grDetune), PJV(grShape), PJV(grRev), PJV(grSpeed),   // GRANU (2026-12-08)
    PJV(mcCur),
    // the FX (their settings and the chain's order), the LFOs on them (FX > LFO, MOD), the mixer, the automation lanes, RACK
    PJV(pjFxAct), PJV(pjFxPar), PJV(fxOrderList), PJV(fxOrderCount), PJV(gModSlots),
    PJV(mixDb), PJM("mixMute", (void)ld; return (void*)const_cast<bool*>(mixMute);, sizeof(mixMute)),
    PJM("auto", if (ld && !s_auto && (s_auto = (AutoLane*)smpBigAlloc(sizeof(AutoLane) * AUTO_LANES))) memset(s_auto, 0, sizeof(AutoLane) * AUTO_LANES);
                return s_auto;, sizeof(AutoLane) * AUTO_LANES),
    PJV(s_autoOrder),
    PJM("rack", if (ld) audioRackEnter(); return audioRack();, sizeof(rack_t)),
    PJM("rackpar", if (ld) audioRackEnter(); return audioRack() ? (void*)audioRackParams() : nullptr;, sizeof(synth_params_t)),
};
#undef PJV
#undef PJM

static void pjGather() {   // the values kept elsewhere into the table's variables
    for (uint8_t si = 0; si < SEQ_NSEQ; si++) seqPatStore(si);
    if (currentMode == MODE_FELUCA) fmT[fmEd].oct = noteMap.getOctave();
    for (int i = 0; i < FX_COUNT; i++) { pjFxAct[i] = fxList[i].active; memcpy(pjFxPar[i], fxList[i].params, sizeof pjFxPar[i]); }
    for (int t = 0; t < FM_TRACKS; t++) for (int k = 0; k < 4; k++) pjFeKnob[t][k] = audioFeKnobValue(k, t);
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) snprintf(pjSmpPath[r][c], sizeof pjSmpPath[r][c], "%s", sampleMap[r][c].c_str());
    pjMode = (uint8_t)currentMode;
    snprintf(pjModeName, sizeof pjModeName, "%s", currentMode == MODE_FELUCA ? (fmEd ? "FM2" : "FM1") : kModes[currentMode].name);
}

static const char* s_pjErr = "";   // why the last save failed (the panel's line)
static bool pjFolder(char* out, size_t n) {   // the panel's folder, made at its first save
    if (!sdReady) { s_pjErr = "PAS DE CARTE SD"; return false; }
    if (!SD.exists(PJ_DIR) && !SD.mkdir(PJ_DIR)) { s_pjErr = "CARTE: ECRITURE REFUSEE"; Serial.printf("[PROJ] mkdir %s failed\n", PJ_DIR); return false; }
    if (s_pjNum < 0) {
        char p[32];
        for (int k = 1; k < 1000; k++) { snprintf(p, sizeof p, PJ_DIR "/P%03d", k); if (!SD.exists(p)) { s_pjNum = k; break; } }
        if (s_pjNum < 0) { s_pjErr = "999 PROJETS: PLEIN"; return false; }
        snprintf(p, sizeof p, PJ_DIR "/P%03d", s_pjNum);
        // (a card whose FAT is damaged reads its files but cannot give a new one room: the owner's, 2026-12-04)
        if (!SD.mkdir(p)) { Serial.printf("[PROJ] mkdir %s failed (the card refuses to write)\n", p); s_pjNum = -1; s_pjErr = "CARTE: ECRITURE REFUSEE"; return false; }
    }
    snprintf(out, n, PJ_DIR "/P%03d", s_pjNum);
    return true;
}

static bool pjSaveConfig() {
    char dir[32], p[48];
    if (!pjFolder(dir, sizeof dir)) return false;
    pjGather();
    snprintf(p, sizeof p, "%s/projet.grv", dir);
    File f = SD.open(p, FILE_WRITE);
    if (!f) return false;
    bool ok = f.write((const uint8_t*)"GRVPROJ1", 8) == 8;
    for (const PjVar& v : kPj) {
        const void* d = v.ptr(false);
        if (!d) continue;   // (a mode never entered: nothing of it to keep)
        const uint8_t l = (uint8_t)strlen(v.name);
        ok = ok && f.write(&l, 1) == 1 && f.write((const uint8_t*)v.name, l) == l && f.write((const uint8_t*)&v.size, 4) == 4
                && f.write((const uint8_t*)d, v.size) == v.size;
    }
    f.close();
    Serial.printf("[PROJ] %s %s\n", p, ok ? "saved" : "WRITE FAILED");
    return ok;
}

// The engines told what the variables now say, then the saved mode entered.
static void pjApply() {
    // the FX: off, then the saved ones on in their order
    for (int i = 0; i < FX_COUNT; i++) { fxList[i].active = pjFxAct[i]; memcpy(fxList[i].params, pjFxPar[i], sizeof pjFxPar[i]); }
    if (fxOrderCount > FX_COUNT) fxOrderCount = 0;
    audioSetFxOrder(fxOrderList, fxOrderCount);
    applyAllFx();
    mixDirty = true;
    // the sequencers' live patterns, FM1 / FM2's instruments (their knobs after: the instrument load resets them)
    for (uint8_t si = 0; si < SEQ_NSEQ; si++) seqPatLoad(si);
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
    if (mtMem) for (uint8_t p = 0; p < METAL_PADS; p++) mtSendPad(p);
    if (mcMem) for (uint8_t p = 0; p < MACHINE_PADS; p++) mcSendPad(p);
    srSendFx();
    trQueued = tgQueued = srQueued = mtQueued = mcQueued = -1;
    if (s_auto) for (int i = 0; i < AUTO_LANES; i++) s_auto[i].rec = false;
    s_autoRecOn = false;
    if (audioRack()) { audioRackApply(); if (pjMode != MODE_RACK) audioRackExit(); }
    // the files: ALEA's pads, SAMPL's keys (SAMPS reloads its own at its entry)
    if (alMem) for (uint8_t p = 0; p < ALEA_PADS; p++) {
        alLoaded[p] = false; alWantPlay[p] = false;
        if (alMem->path[p][0]) audioLoadKey(alMem->path[p], (uint8_t)(ALEA_KEY_BASE + p));
    }
    if (pjMode == MODE_SAMPLE) {
        audioClearAllKeys();
        s_amKeys = 0;
        for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
            sampleMap[r][c] = pjSmpPath[r][c];
            if (pjSmpPath[r][c][0]) audioLoadKey(pjSmpPath[r][c], (uint8_t)(r * KBD_COLS + c));
        }
    }
    const AppMode m = pjMode < MODE_COUNT && pjMode != MODE_LOAD ? (AppMode)pjMode : MODE_FELUCA;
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
    char mg[8];
    if (f.read((uint8_t*)mg, 8) != 8 || memcmp(mg, "GRVPROJ1", 8)) { f.close(); return -2; }
    memset(pjSmpPath, 0, sizeof pjSmpPath);
    pjMode = MODE_FELUCA;
    int known = 0, skipped = 0;
    for (;;) {
        uint8_t l; char nm[40]; uint32_t sz;
        if (f.read(&l, 1) != 1) break;
        if (l >= sizeof nm || f.read((uint8_t*)nm, l) != l || f.read((uint8_t*)&sz, 4) != 4) { f.close(); return -3; }
        nm[l] = 0;
        const PjVar* v = nullptr;
        for (const PjVar& e : kPj) if (!strcmp(e.name, nm)) { v = &e; break; }
        void* d = v && v->size == sz ? v->ptr(true) : nullptr;
        if (d) { if (f.read((uint8_t*)d, sz) != (int)sz) { f.close(); return -4; } known++; }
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
static void pjRecDrain() {
    if (!s_pjRec) return;
    int16_t* const buf = g_ioScratch;   // (512 used)
    for (int k = 0; k < 16; k++) {
        const int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        s_pjRecF.write((const uint8_t*)buf, (size_t)n * 2);
        s_pjRecN += (uint32_t)n;
    }
}
static void pjRecToggle() {
    if (s_pjRec) {
        pjRecDrain();
        audioRecStop();
        s_pjRec = false;
        s_pjRecF.seek(0); micWavHeader(s_pjRecF, s_pjRecN); s_pjRecF.close();
        snprintf(s_pjMsg, sizeof s_pjMsg, "AUDIO %lus", (unsigned long)(s_pjRecN / audioSampleRate()));
        return;
    }
    if (djRecording()) { snprintf(s_pjMsg, sizeof s_pjMsg, "DJ ENREGISTRE DEJA"); return; }
    char dir[32], p[48];
    if (!pjFolder(dir, sizeof dir)) { snprintf(s_pjMsg, sizeof s_pjMsg, "%s", s_pjErr); return; }
    snprintf(p, sizeof p, "%s/audio.wav", dir);
    s_pjRecF = SD.open(p, FILE_WRITE);
    if (!s_pjRecF) { snprintf(s_pjMsg, sizeof s_pjMsg, "CARTE: ECRITURE REFUSEE"); return; }
    micWavHeader(s_pjRecF, 0);
    audioRecSource(1);
    if (!audioRecStart()) { s_pjRecF.close(); snprintf(s_pjMsg, sizeof s_pjMsg, "PLUS DE MEMOIRE"); return; }
    s_pjRec = true; s_pjRecN = 0; s_pjRecMs = millis(); s_pjRecNum = s_pjNum;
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
    else snprintf(lbl, n, "%s", i == 0 ? "AUDIO" : i == 1 ? "CONFIG" : "ECRAN");
}
static void pjOpen() {
    s_pjList = false;
    s_pjOpen = true;
    s_pjCfgDone = s_pjShotDone = false;
    s_pjMsg[0] = 0;
    if (!s_pjRec) s_pjNum = -1;   // (a new folder, except while its audio still records)
}
static void pjClose() { s_pjOpen = false; s_pjList = false; }
static bool pjIsOpen() { return s_pjOpen; }
static void pjButton(int i) {   // B1..B3 while the panel is open
    if (s_pjList) { if (i == 0) pjPushB(); else if (i == 2) s_pjList = false; return; }   // (the list: B1 loads, B3 back)
    if (i == 0) pjRecToggle();
    else if (i == 1) { s_pjErr = "CARTE: ECRITURE REFUSEE"; s_pjCfgDone = pjSaveConfig(); snprintf(s_pjMsg, sizeof s_pjMsg, "%s", s_pjCfgDone ? "CONFIG OK" : s_pjErr); }
    else {   // the next frame, without the panel (its 10 KB taken now, given back once written)
        if (!s_pjShot) s_pjShot = (uint8_t*)smpBigAlloc(128 * 160 / 2);
        if (!s_pjShot) { snprintf(s_pjMsg, sizeof s_pjMsg, "%s", "ECRAN: MEMOIRE PLEINE"); Serial.println("[PROJ] screenshot: no 10 KB free"); return; }
        s_pjOpen = false; s_pjShotWant = true;
    }
}
static void pjTick() {   // loop()
    pjRecDrain();
    static uint32_t s_joyNext = 0;   // the panel open: the joystick's Y = encoder B turned (the projects' list)
    if (s_pjOpen) { if (const int d = joyStepY(s_joyNext)) pjEnc(d); } else s_joyNext = 0;
    static uint32_t s_shotAskMs = 0;
    if (s_pjShotWant && !s_shotAskMs) { s_shotAskMs = millis(); drawScreen(true); }   // (a frame now: the display task captures it)
    if (!s_pjShotWant) s_shotAskMs = 0;
    else if (millis() - s_shotAskMs > 1000) { s_pjShotWant = false; s_shotAskMs = 0; free(s_pjShot); s_pjShot = nullptr; msgShow("ECRAN: ECHEC", "PAS D'IMAGE"); }
    if (s_pjShotReady) {
        s_pjShotReady = false;
        s_pjShotDone = pjWriteShot();
        free(s_pjShot); s_pjShot = nullptr;
        char b[24]; snprintf(b, sizeof b, "P%03d/ECRAN.BMP", s_pjNum);
        msgShow(s_pjShotDone ? "ECRAN ENREGISTRE" : "ECRAN: ECHEC", s_pjShotDone ? b : "ECRITURE REFUSEE");
    }
}
static void pjDraw() {   // drawScreen(), over the mode
    if (s_pjRec && !s_pjOpen) {   // recording: a red tag in the corner
        char b[16]; const uint32_t s = (millis() - s_pjRecMs) / 1000;
        snprintf(b, sizeof b, "REC %lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60));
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
            snprintf(b, sizeof b, "P%03d %s%s", s_ldNum[i], s_ldMode[i], s_ldHas[i] & 2 ? " +AUDIO" : "");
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
    oled.setDrawColor(0); oled.drawStr(x + 4, y + 10, "ENREGISTRER"); oled.setDrawColor(1);
    oled.setFont(u8g2_font_5x7_tf);
    char b[32];
    if (s_pjRec) { const uint32_t s = (millis() - s_pjRecMs) / 1000; snprintf(b, sizeof b, "B1 AUDIO: STOP %lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60)); }
    else snprintf(b, sizeof b, "B1 AUDIO");
    oled.drawStr(x + 4, y + 24, b);
    snprintf(b, sizeof b, "B2 CONFIG%s", s_pjCfgDone ? "  OK" : "");
    oled.drawStr(x + 4, y + 36, b);
    oled.drawStr(x + 4, y + 48, "B3 ECRAN");
    if (s_pjNum >= 0) { snprintf(b, sizeof b, "DOSSIER P%03d", s_pjNum); oled.drawStr(x + 4, y + 60, b); }
    if (s_pjMsg[0]) oled.drawStr(x + 4, y + 70, s_pjMsg);
    oled.drawStr(x + 4, y + 86, "B / F4: CHARGER");
    colRect(x, y, w, h, GC_WHITE);
    colRect(x, y, w, 16, GC_RED);
    colRect(x, y + 16, w, 8, s_pjRec ? GC_RED : GC_WHITE);
    colRect(x, y + 32, w, 8, s_pjCfgDone ? GC_GREEN : GC_WHITE);
}

// ==================== MODE_LOAD ====================
// The projects of /PROJETS (the folders holding a projet.grv, newest first): encoder B / the keys pick one, encoder B's push or F1 /
// B1 loads it (its mode entered), the saved screen shown beside the list when there is one.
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
        snprintf(p, sizeof p, PJ_DIR "/%s/audio.wav", nm); if (SD.exists(p)) s_ldHas[s_ldN] |= 2;
        s_ldN++;
    }
    if (dir) dir.close();
    for (int i = 1; i < s_ldN; i++)   // newest (the highest number) first
        for (int j = i; j > 0 && s_ldNum[j] > s_ldNum[j - 1]; j--) {
            std::swap(s_ldNum[j], s_ldNum[j - 1]); std::swap(s_ldHas[j], s_ldHas[j - 1]);
            char t[12]; memcpy(t, s_ldMode[j], 12); memcpy(s_ldMode[j], s_ldMode[j - 1], 12); memcpy(s_ldMode[j - 1], t, 12);
        }
}
static void ldReadPreview() {   // the picked project's screen, if any
    if (s_ldPrev == s_ldCur) return;
    s_ldPrev = s_ldCur; s_ldPrevOk = false;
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
static void ldLoad() {
    if (s_ldCur >= s_ldN) { msgShow("LOAD", "AUCUN PROJET"); return; }
    char p[48]; snprintf(p, sizeof p, PJ_DIR "/P%03d/projet.grv", s_ldNum[s_ldCur]);
    const int r = pjLoadFile(p);
    if (r < 0) { msgShow("LOAD", r == -1 ? "LECTURE IMPOSSIBLE" : "FICHIER ABIME"); return; }
    pjApply();
    char b[24]; snprintf(b, sizeof b, "P%03d %s", s_ldNum[s_ldCur], s_ldMode[s_ldCur]);
    msgShow("PROJET CHARGE", b);
}
static void ldMove(int d) { if (s_ldN) s_ldCur = (s_ldCur + d % s_ldN + s_ldN) % s_ldN; }
static void ldEnter(uint8_t prev) { (void)prev; ldScan(); }
static void ldButton(uint8_t btn, bool pressed) { if (pressed && btn == 0) ldLoad(); }   // (B1 / F1: load)
static bool ldModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3
    if (i == 0) { if (act) ldLoad(); snprintf(lbl, n, "CHARGER"); return true; }
    if (i == 1) { if (act) ldScan(); snprintf(lbl, n, "RELIRE"); return true; }
    snprintf(lbl, n, "-");
    return true;
}
static void ldKey(uint8_t row, uint8_t col, bool pressed) {   // the 16 keys: the list's first 16 (a key held twice: loaded)
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int i = (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);
    if (i >= s_ldN) return;
    if (i == s_ldCur) ldLoad(); else s_ldCur = i;
}
static void ldPots() {}
static void ldTick() {   // the joystick's Y moves the list too (as encoder B)
    static uint32_t next = 0;
    if (!pjIsOpen() && !menuOpen) if (const int d = joyStepY(next)) ldMove(d);
    ldReadPreview();
}
static CtrlLabels ldLabels() { return {"CHARGER", "-", "-", "-", "-", "-", "-", "-", "-"}; }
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
static void ldDraw(char* buf, size_t bufN) {
    (void)buf; (void)bufN;
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(2, 9, "LOAD");
    oled.setFont(u8g2_font_5x7_tf);
    char b[32];
    if (s_ldN) { snprintf(b, sizeof b, "%d PROJET%s", s_ldN, s_ldN > 1 ? "S" : ""); oled.drawStr(126 - oled.getStrWidth(b), 8, b); }
    oled.drawHLine(0, 11, 128);
    colRect(0, 0, 128, 11, GC_CYAN);
    if (!sdReady) { oled.drawStr(4, 40, "PAS DE CARTE SD"); return; }
    if (!s_ldN) { oled.drawStr(4, 40, "AUCUN PROJET"); oled.drawStr(4, 52, "B1 + B3: ENREGISTRER"); return; }
    // the list on the left: 10 lines around the cursor
    const int rows = 10, top = s_ldCur < rows / 2 ? 0 : s_ldCur - rows / 2 + 1 > s_ldN - rows ? (s_ldN - rows > 0 ? s_ldN - rows : 0) : s_ldCur - rows / 2 + 1;
    for (int k = 0; k < rows && top + k < s_ldN; k++) {
        const int i = top + k, y = 21 + k * 9;
        snprintf(b, sizeof b, "P%03d %s", s_ldNum[i], s_ldMode[i]);
        if (i == s_ldCur) { oled.drawBox(0, y - 7, 78, 9); oled.setDrawColor(0); }
        oled.drawStr(2, y, b);
        oled.setDrawColor(1);
        colRect(0, y - 7, 80, 9, i == s_ldCur ? GC_YELLOW : GC_WHITE);
    }
    // on the right, the picked one: its saved screen (a third of its size) and what it holds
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
    if (s_ldHas[s_ldCur] & 2) { oled.drawStr(px, 79, "+ AUDIO"); colRect(px - 3, 72, 48, 8, GC_RED); }   // (its own tile row: the frame keeps its colour)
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
        default: return -1;
    }
}

// ---- the card pulled out / put back while running (2026-12-05, the owner: "je veux pouvoir retirer et remettre la carte sd en cours
// d'utilisation"): loop()'s hot-swap poll calls these. Lost: every recording closed (what it wrote is kept as far as the card took it),
// the sampler's open files closed, the samples stopped; the synths, sequencers and the mode go on. Back: mounted again, the browser read.
static void sdCardLost() {
    if (s_pjRec) { audioRecStop(); s_pjRec = false; s_pjRecF.close(); }
    micRecStop();
    lpRecEnd(false);
    if (s_djRec) { audioRecStop(); s_djRec = false; s_djRecF.close(); }
    duoTsLive(0); duoTsLive(1);
    s_pjShotWant = false;
    audioDJPlayPause(false);
    audioStopAllSamples();
    audioSSCloseFiles();
    audioDJCloseFiles();
    msgShow("CARTE SD", "RETIREE");
}
static void sdCardBack() {
    msgShow("CARTE SD", "OK");
}

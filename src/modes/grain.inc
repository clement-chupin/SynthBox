// MODE_GRAIN, the menu's GRANU since 2026-12-08 (src/modes/grain.inc): a granular sampler on ONE sample, on one page.
//
// The owner: "je veux repenser le mode GRANU : manipulation d'un seul sample, le tout sur une même page, un vrai sampler granulaire, tu
// peux t'inspirer du EVIL PET". The Evil Pet (Endorphin.es; design only): a buffer filled from a file or the input (once, or LIVE: always
// recording, an effect on what comes in, overdubbed), grains read from POSITION + a moving scan, their SIZE, the DENSITY, PITCH, SPRAY
// (the position's randomness), then SPREAD (stereo), DETUNE, SHAPE (the window: smooth to percussive), a share REVERSED; played
// polyphonically from the keys or as a drone; the screen shows the buffer and the grains moving in it. The old GRANU (4 samples cut in
// slices, MODE_GRANULAR2) stays in the tree, off the menu (structure/CLEANUP.md); the runner's "mode GRANU" still finds it first, the
// new one is "mode GRAIN". The sound is audio_engine.cpp's "GRANU" section.
//
// HWV2: the 16 keys = notes in fourths (the bottom-left the lowest; F4's OCTAVE), 6 voices; F1 DRONE, F2 the files, F3 FX, F4 the options;
// B1 HOLD (the keys released keep sounding), B2 REC the input (F4: ONCE or LIVE), B3 ALT (K1-K4's second row); encoder A POSITION,
// B SPEED (the scan, 0 frozen), B pushed FREEZE; K1-K4 SIZE DENSITY PITCH SPRAY, with ALT SPREAD DETUNE SHAPE REVERSE; the joystick X
// moves the position (+-25 %, back at the centre), Y bends the pitch (+-12).

static float    grPos = 0.25f, grSize = 90.0f, grDens = 24.0f, grPitch = 0.0f, grSpray = 0.05f;
static float    grSpread = 0.3f, grDetune = 0.0f, grShape = 0.0f, grRev = 0.0f, grSpeed = 0.0f, grSpeedKept = 1.0f;
static float    grLevel = 0.8f, grFb = 0.5f, grAtk = 30.0f, grRel = 600.0f;
static int8_t   grOct = 0;
static bool     grAlt = false, grDrone = false, grHold = false, grBrowsing = false, grOpt = false, grLiveMode = false;
static uint8_t  grOptCur = 0;
static char     grName[40] = "", grFile[128] = "";
static uint8_t  grWave[128];
static uint32_t grWaveMs = 0;
static float    grBend = 0.0f, grScrub = 0.0f;
// the voices: which key holds each (-1 none), since when (the oldest stolen), held or kept by HOLD
static int8_t   grVoKey[6] = {-1, -1, -1, -1, -1, -1};
static uint32_t grVoAt[6];
static volatile bool grVoDown[6];
// SAUVER: the buffer to /REC/GRAINnnn.wav, a block a pass (loop())
static File     grSaveF;
static uint32_t grSaveAt = 0, grSaveN = 0;
static bool     grSaving = false;
static int      grSaved = 0;

static void grSend() {
    audioGrainParams(grPos, grSize, grDens, grPitch, grSpray, grSpread, grDetune, grShape, grRev, grSpeed, grLevel, grFb, grAtk, grRel,
                     grBend, grScrub);
}
static int grKeySemis(int key) { return (3 - key / 4) * 5 + key % 4 + 12 * grOct; }   // fourths, as HWV2's note layout
static int grVoiceOf(int key) { for (int v = 0; v < 6; v++) if (grVoKey[v] == key) return v; return -1; }
static void grNoteOn(int key) {
    int v = grVoiceOf(key);
    if (v < 0) for (int i = 0; i < 6; i++) if (grVoKey[i] < 0) { v = i; break; }
    if (v < 0) { v = 0; for (int i = 1; i < 6; i++) if (grVoAt[i] < grVoAt[v]) v = i; }   // the oldest stolen
    grVoKey[v] = (int8_t)key; grVoAt[v] = millis(); grVoDown[v] = true;
    audioGrainNote(v, grKeySemis(key));
}
static void grNoteOff(int key) {
    const int v = grVoiceOf(key);
    if (v < 0) return;
    grVoDown[v] = false;
    if (grHold) return;
    grVoKey[v] = -1;
    audioGrainNote(v, -100);
}
static void grHoldSet(bool on) {
    grHold = on;
    if (!on) for (int v = 0; v < 6; v++) if (grVoKey[v] >= 0 && !grVoDown[v]) { grVoKey[v] = -1; audioGrainNote(v, -100); }
}
static void grLoad(const char* path, const char* name) {
    snprintf(grFile, sizeof grFile, "%s", path);
    snprintf(grName, sizeof grName, "%s", name);
    char* d = strrchr(grName, '.'); if (d) *d = 0;
    audioGrainLoad(path);
    grBrowsing = false;
    msgShow("GRANU", "CHARGEMENT");
}
static void grBrowseOpen() {
    grBrowsing = true; grOpt = false;
    char d[96] = "/";
    const char* sl = strrchr(grFile, '/');
    if (sl && sl > grFile) { const size_t n = (size_t)(sl - grFile) < sizeof d - 1 ? (size_t)(sl - grFile) : sizeof d - 1; memcpy(d, grFile, n); d[n] = 0; }
    static uint32_t seen = 0; char pd[40];
    const bool prj = prjBrowseSeed(seen, pd, sizeof pd);   // (a project opened since: its folder)
    if (prj && (!sl || strncmp(grFile, pd, strlen(pd)))) djBrowseFirst(pd);
    else if (!s_djBrN || !strncmp(s_djPath, "/PROJETS/", 9) || (grFile[0] && strcmp(d, s_djPath))) {
        if (!grFile[0] && s_djBrN) snprintf(d, sizeof d, "%s", s_djPath);
        djBrowse(d);
        if (sl) for (int i = 0; i < s_djBrN; i++) if (!strcmp(s_djBr[i], sl + 1)) { s_djBrCur = i; djBrowseMove(0); break; }
    }
}
static void grBrowsePick() {
    char p[96];
    if (!djEntryPath(p, sizeof p)) return;
    if (!strcmp(s_djBr[s_djBrCur], "..") || s_djBrDir[s_djBrCur]) { djOpen(); return; }
    grLoad(p, s_djBr[s_djBrCur]);
}
static void grRecToggle() {
    if (audioGrainRecMode()) { audioGrainRec(0); msgShow("GRANU", "REC ARRETE"); return; }
    const uint8_t st = audioGrainState();
    if (st == 0 || st == 5) { msgShow("GRANU", st == 5 ? "PAS DE MEMOIRE" : "PATIENTEZ"); return; }
    micApply();                                   // MICRO's input settings (its monitor stays off outside MICRO)
    audioGrainRec(grLiveMode ? 2 : 1);
    snprintf(grName, sizeof grName, "%s", grLiveMode ? "LIVE" : "ENTREE");
    grFile[0] = 0;
    msgShow("GRANU", grLiveMode ? "LIVE: L'ENTREE EN CONTINU" : "REC DE L'ENTREE");
}
static void grSaveStart() {
    if (grSaving) return;
    if (!sdReady || audioGrainLen() < 1000) { msgShow("SAUVER", sdReady ? "BUFFER VIDE" : "PAS DE CARTE SD"); return; }
    char p[48]; recNewPath("GRAIN", p, sizeof p);
    grSaveF = SD.open(p, FILE_WRITE);
    if (!grSaveF) { msgShow("SAUVER", "ECRITURE IMPOSSIBLE"); return; }
    grSaveF.setBufferSize(512);  // (a 512-byte stdio buffer: the default 4 KB of internal RAM left the card's writes none, 2026-12-25)
    grSaveN = audioGrainLen(); grSaveAt = 0; grSaving = true;
    {   // the header at the buffer's rate (micWavHeader() writes the audio's)
        const uint32_t rate = audioGrainRate(), bytes = grSaveN * 2;
        uint8_t h[44] = {'R','I','F','F', 0,0,0,0, 'W','A','V','E', 'f','m','t',' ', 16,0,0,0, 1,0, 1,0, 0,0,0,0, 0,0,0,0, 2,0, 16,0, 'd','a','t','a', 0,0,0,0};
        const uint32_t riff = 36 + bytes, br = rate * 2;
        for (int i = 0; i < 4; i++) { h[4 + i] = (uint8_t)(riff >> (8 * i)); h[24 + i] = (uint8_t)(rate >> (8 * i)); h[28 + i] = (uint8_t)(br >> (8 * i)); h[40 + i] = (uint8_t)(bytes >> (8 * i)); }
        grSaveF.write(h, sizeof h);
    }
    msgShow("SAUVER", recBase(p));
}
static void grSaveTick() {
    if (!grSaving) return;
    for (int b = 0; b < 4; b++) {
        const uint32_t n = audioGrainCopy(grSaveAt, g_ioScratch, grSaveN - grSaveAt < 1024 ? grSaveN - grSaveAt : 1024);
        if (!n) { grSaveF.close(); grSaving = false; grSaved++; msgShow("SAUVER", "FAIT"); return; }
        grSaveF.write((const uint8_t*)g_ioScratch, n * 2);
        grSaveAt += n;
    }
}

// ---- the hooks ----
static CtrlLabels grLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "DRONE", "FICH", "FX", "OPT."};
    if (grAlt) return {"VIT", "SPREAD", "DETUNE", "FORME", "ENVERS", "DRONE", "FICH", "FX", "OPT."};
    return {"VIT", "TAILLE", "DENSITE", "PITCH", "SPRAY", "DRONE", "FICH", "FX", "OPT."};
}
static void grEnter(uint8_t prev) {
    (void)prev;
    audioGrainOpen(true);                         // (its buffer from the shared arena: the loader task)
    for (int v = 0; v < 6; v++) { grVoKey[v] = -1; grVoDown[v] = false; }
    grBend = grScrub = 0.0f; grHold = false; grOpt = false;
    grSend();
    if (grDrone) audioGrainNote(6, 12 * grOct);
    if (grFile[0]) audioGrainLoad(grFile);        // (the buffer was given back at the exit: the file again)
    else if (!grName[0]) grBrowseOpen();
}
static void grExit(uint8_t next) {
    (void)next;
    if (grSaving) { grSaveF.close(); grSaving = false; }
    audioGrainOpen(false);
    grBrowsing = false; grOpt = false;
}
static void grPlay() {                            // F1: the drone (the cloud at the root, no key)
    grDrone = !grDrone;
    audioGrainNote(6, grDrone ? 12 * grOct : -100);
    msgShow("DRONE", grDrone ? "ON" : "OFF");
}
enum { GO_REC, GO_FB, GO_LONG, GO_ATK, GO_REL, GO_OCT, GO_LVL, GO_SAVE, GO_N };
static const char* const kGrOptName[GO_N] = {"REC", "FEEDBACK LIVE", "BUFFER", "ATTAQUE", "RELACHE", "OCTAVE", "NIVEAU", "SAUVER LE BUFFER"};
static void grOptValue(int i, char* o, size_t n) {
    switch (i) {
        case GO_REC: snprintf(o, n, "%s", grLiveMode ? "LIVE" : "UNE FOIS"); break;
        case GO_FB:  snprintf(o, n, "%d%%", (int)lroundf(grFb * 100.0f)); break;
        case GO_LONG: { const float sec = audioGrainCap() / 44100.0f * (audioGrainIsLong() ? 2.0f : 1.0f); snprintf(o, n, audioGrainIsLong() ? "LONG %.0fS 22K" : "%.1fS 44K", sec); break; }
        case GO_ATK: snprintf(o, n, "%d MS", (int)grAtk); break;
        case GO_REL: snprintf(o, n, "%d MS", (int)grRel); break;
        case GO_OCT: snprintf(o, n, "%+d", grOct); break;
        case GO_LVL: snprintf(o, n, "%d%%", (int)lroundf(grLevel * 100.0f)); break;
        default:     snprintf(o, n, grSaving ? "..." : grSaved ? "%d FAIT" : "POUSSER", grSaved); break;
    }
}
static void grOptChange(int d) {
    switch (grOptCur) {
        case GO_REC: grLiveMode = !grLiveMode; break;
        case GO_FB:  grFb = grvClamp(grFb + d * 0.05f, 0.0f, 0.95f); break;
        case GO_LONG: audioGrainLong(!audioGrainIsLong()); if (grFile[0]) audioGrainLoad(grFile); else msgShow("BUFFER", "AU PROCHAIN REC"); break;
        case GO_ATK: grAtk = grvClamp(grAtk * (d > 0 ? 1.25f : 0.8f), 2.0f, 4000.0f); break;
        case GO_REL: grRel = grvClamp(grRel * (d > 0 ? 1.25f : 0.8f), 10.0f, 8000.0f); break;
        case GO_OCT: grOct = (int8_t)grvClamp(grOct + d, -3, 2); if (grDrone) audioGrainNote(6, 12 * grOct); break;
        case GO_LVL: grLevel = grvClamp(grLevel + d * 0.05f, 0.0f, 1.5f); break;
        default:     grSaveStart(); break;
    }
    grSend();
}
static void grButton(uint8_t btn, bool pressed) {   // the logical buttons: 1 the files (F2), 3 the options (F4)
    if (!pressed) return;
    if (btn == 1) { grOpt = false; if (grBrowsing) grBrowsing = false; else grBrowseOpen(); }
    if (btn == 3) { grOpt = !grOpt; if (grOpt) grBrowsing = false; }
}
static void grKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task: notes only)
    const int k = micSlotOf(row, col);
    if (k < 0) return;
    if (pressed && (grBrowsing || grOpt)) { grBrowsing = false; grOpt = false; }
    if (pressed) grNoteOn(k); else grNoteOff(k);
}
// the knobs: [layer][k] -> the value, its text, its norm (the catch)
static void grFmt(int layer, int k, char* o, size_t n, float* norm) {
    if (!layer) switch (k) {
        case 0: snprintf(o, n, "%dMS", (int)lroundf(grSize)); *norm = logf(grSize / 5.0f) / logf(200.0f); return;
        case 1: snprintf(o, n, "%.1f/S", grDens); *norm = logf(grDens) / logf(100.0f); return;
        case 2: snprintf(o, n, "%+d", (int)lroundf(grPitch)); *norm = (grPitch + 24.0f) / 48.0f; return;
        default: snprintf(o, n, "%d%%", (int)lroundf(grSpray * 100.0f)); *norm = grSpray; return;
    }
    switch (k) {
        case 0: snprintf(o, n, "%d%%", (int)lroundf(grSpread * 100.0f)); *norm = grSpread; return;
        case 1: snprintf(o, n, "%dCT", (int)lroundf(grDetune)); *norm = grDetune / 100.0f; return;
        case 2: snprintf(o, n, "%d%%", (int)lroundf(grShape * 100.0f)); *norm = grShape; return;
        default: snprintf(o, n, "%d%%", (int)lroundf(grRev * 100.0f)); *norm = grRev; return;
    }
}
static bool grPotLive(int i, char* out, size_t n, float* norm) { if (i < 0 || i > 3) return false; grFmt(grAlt, i, out, n, norm); return true; }
static void grPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    static const char* const kName[2][4] = {{"TAILLE", "DENSITE", "PITCH", "SPRAY"}, {"SPREAD", "DETUNE", "FORME", "ENVERS"}};
    bool ch = false;
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        if (!grAlt) switch (k) {
            case 0: grSize = grvClamp(grSize * exp2f(d * 7.64f), 5.0f, 1000.0f); break;    // (5 .. 1000 ms over the travel)
            case 1: grDens = grvClamp(grDens * exp2f(d * 6.64f), 1.0f, 100.0f); break;
            case 2: { float& a = potAcc(5, 2000); a += d * 48.0f; const int s = (int)a; a -= s; grPitch = grvClamp(grPitch + s, -24.0f, 24.0f); break; }
            default: grSpray = grvClamp(grSpray + d, 0.0f, 1.0f); break;
        } else switch (k) {
            case 0: grSpread = grvClamp(grSpread + d, 0.0f, 1.0f); break;
            case 1: grDetune = grvClamp(grDetune + d * 100.0f, 0.0f, 100.0f); break;
            case 2: grShape = grvClamp(grShape + d, 0.0f, 1.0f); break;
            default: grRev = grvClamp(grRev + d, 0.0f, 1.0f); break;
        }
        ch = true;
        char vb[16]; float nm; grFmt(grAlt, k, vb, sizeof vb, &nm);
        potPopupShow(kName[grAlt][k], vb);
    }
    if (ch) grSend();
}
static void grEnc(int ea, int eb) {               // A the position, B the scan's speed
    if (grBrowsing) { if (eb) djBrowseMove(eb); return; }
    if (grOpt) {
        if (eb) grOptCur = (uint8_t)grvClamp((int)grOptCur + eb, 0, GO_N - 1);
        if (ea) { if (grOptCur == GO_REC || grOptCur == GO_SAVE || grOptCur == GO_LONG) grOptChange(1); else grOptChange(ea > 0 ? 1 : -1); }
        return;
    }
    static uint32_t lastA = 0;
    const uint32_t now = millis();
    if (ea) {
        const float k = (abs(ea) > 1 || now - lastA < 40) ? 8.0f : 1.0f; lastA = now;
        grPos += ea * k / 512.0f;
        while (grPos < 0.0f) grPos += 1.0f;
        while (grPos >= 1.0f) grPos -= 1.0f;
        char v[16]; snprintf(v, sizeof v, "%.1f%%", grPos * 100.0f); msgShow("POSITION", v);
    }
    if (eb) {
        grSpeed = grvClamp(roundf((grSpeed + eb * 0.05f) * 100.0f) / 100.0f, -2.0f, 2.0f);
        char v[16]; snprintf(v, sizeof v, "%+d%%", (int)lroundf(grSpeed * 100.0f)); msgShow("VITESSE", fabsf(grSpeed) < 0.001f ? "FIGE" : v);
    }
    grSend();
}
static void grPush() {                            // encoder B pushed: FREEZE (the scan stopped / back); the files: open / pick
    if (grBrowsing) { grBrowsePick(); return; }
    if (grOpt) { grOptChange(1); return; }
    if (fabsf(grSpeed) > 0.001f) { grSpeedKept = grSpeed; grSpeed = 0.0f; msgShow("FREEZE", "ON"); }
    else { grSpeed = grSpeedKept; msgShow("FREEZE", "OFF"); }
    grSend();
}
static bool grModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3
    if (i == 0) { if (act) { grHoldSet(!grHold); msgShow("MAINTIEN", grHold ? "ON" : "OFF"); } snprintf(lbl, n, "%s", grHold ? "MAINT+" : "MAINT"); return true; }
    if (i == 1) { if (act) grRecToggle(); snprintf(lbl, n, "%s", audioGrainRecMode() ? "STOP REC" : "REC"); return true; }
    if (i == 2) { if (act) { grAlt = !grAlt; msgShow("ALT", grAlt ? "ON" : "OFF"); } snprintf(lbl, n, "%s", grAlt ? "ALT ON" : "ALT"); return true; }
    return false;
}
static void grTick() {
    grSaveTick();
    const uint32_t now = millis();
    if (now - grWaveMs > 60) { grWaveMs = now; audioGrainWave(grWave, 128); }
    const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
    if (grBrowsing || grOpt) {                    // the lists: the joystick's Y the line (X the value in the options)
        static uint32_t nY = 0, nX = 0;
        const int dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0, dx = jx > 0.6f ? 1 : jx < -0.6f ? -1 : 0;
        if (!dy) nY = 0;
        else if (!nY || (int32_t)(now - nY) >= 0) { if (grBrowsing) djBrowseMove(dy); else grOptCur = (uint8_t)grvClamp((int)grOptCur + dy, 0, GO_N - 1); nY = now + (nY ? 120 : 350); }
        if (grOpt) { if (!dx) nX = 0; else if (!nX || (int32_t)(now - nX) >= 0) { if (!nX || (grOptCur != GO_REC && grOptCur != GO_SAVE && grOptCur != GO_LONG)) grOptChange(dx); nX = now + (nX ? 150 : 350); } }
        return;
    }
    if (s_overlay != OVERLAY_NONE) return;
    // the joystick: X the position (+-25 %), Y the pitch (+-12; up = higher), both back at the centre
    auto dz = [](float v) { return fabsf(v) < 0.1f ? 0.0f : (v - (v > 0 ? 0.1f : -0.1f)) / 0.9f; };
    const float sc = dz(jx) * 0.25f, bd = -dz(jy) * 12.0f;
    if (fabsf(sc - grScrub) > 0.002f || fabsf(bd - grBend) > 0.05f) { grScrub = sc; grBend = bd; grSend(); }
}
static void grDrawBrowser(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 7, "GRANU - FICHIER");
    colRect(0, 0, 128, 8, GC_GREEN);
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "%.31s", s_djPath);
    oled.drawStr(0, 15, buf);
    colRect(0, 8, 128, 8, GC_GREY);
    for (int i = 0; i < 13; i++) {
        const int e = s_djBrTop + i;
        if (e >= s_djBrN) break;
        const int y = 23 + i * 8;
        if (e == s_djBrCur) { oled.drawBox(0, y - 7, 128, 8); oled.setDrawColor(0); }
        snprintf(buf, bufN, s_djBrDir[e] ? "[%.28s]" : " %.29s", s_djBr[e]);
        oled.drawStr(1, y - 1, buf);
        oled.setDrawColor(1);
    }
    if (!s_djBrN) oled.drawStr(0, 30, sdReady ? "(DOSSIER VIDE)" : "(PAS DE CARTE SD)");
    colRect(0, 16, 128, 104, GC_WHITE);
    oled.drawStr(0, 127, "B: LISTE  POUSSOIR: CHARGER  B2: REC");
    colRect(0, 120, 128, 8, GC_GREY);
}
static void grDraw(char* buf, size_t bufN) {
    if (grBrowsing) { grDrawBrowser(buf, bufN); return; }
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 10); oled.setDrawColor(1);
    const bool hw = s_overlay == OVERLAY_NONE && colBgBegin();
    const uint8_t st = audioGrainState(), rec = audioGrainRecMode();
    const uint32_t len = audioGrainLen(), rate = audioGrainRate() ? audioGrainRate() : 44100;
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "%.16s", grName[0] ? grName : "GRANU");
    oled.drawStr(0, 7, buf);
    if (rec == 1) snprintf(buf, bufN, "REC %.1fS", len / (float)rate);
    else if (rec == 2) snprintf(buf, bufN, "LIVE");
    else if (st == 2) snprintf(buf, bufN, "CHARGE %d%%", (int)(audioGrainLoadFrac() * 100.0f));
    else if (st == 4) snprintf(buf, bufN, "ERREUR");
    else if (st == 5) snprintf(buf, bufN, "MEMOIRE");
    else if (fabsf(grSpeed) < 0.001f && len) snprintf(buf, bufN, "FREEZE %.1fS", len / (float)rate);
    else snprintf(buf, bufN, "%.1fS", len / (float)rate);
    oled.drawStr(127 - oled.getStrWidth(buf), 7, buf);
    colRect(0, 0, 128, 8, rec ? GC_RED : st >= 4 ? GC_ORANGE : GC_GREEN);
    // the buffer, the position and its spray, the scan, the grains (Evil Pet's view), the write head
    const int wy = 8, wh = 48;
    if (len >= 256) {
        wavePaint(hw, 0, wy, 128, wh, grWave, -1, GC_GREEN, false);
        const float base = rec == 2 ? 0.0f : grPos + grScrub + audioGrainScan();
        const int xp = (int)((base - floorf(base)) * 128.0f), sp = (int)(grSpray * 64.0f);
        if (rec != 2) {
            for (int x = xp - sp; x <= xp + sp; x += 2) { const int xx = (x % 128 + 128) % 128; oled.drawPixel(xx, wy); oled.drawPixel(xx, wy + wh - 1); }
            waveMark(hw, xp, wy, wh, GC_WHITE, false);
        }
        uint16_t gp[24]; uint8_t ga[24];
        const int ng = audioGrainVis(gp, ga, 24);
        for (int i = 0; i < ng; i++) {            // a grain: a dot, higher the louder
            const int x = gp[i] * 128 / 65535, y = wy + wh - 4 - (ga[i] * (wh - 8) / 255);
            oled.drawBox(grvClamp(x - 1, 0, 126), grvClamp(y, wy, wy + wh - 3), 2, 2);
            if (hw) for (int a = 0; a < 2; a++) for (int b = 0; b < 2; b++) colBgPx(grvClamp(x - 1 + a, 0, 127), grvClamp(y + b, wy, wy + wh - 1), GC_YELLOW);
        }
        if (rec) { const int xw = (int)((uint64_t)audioGrainWrite() * 128 / (audioGrainCap() ? audioGrainCap() : 1)); waveMark(hw, rec == 2 ? xw : grvClamp((int)((uint64_t)len * 128 / (audioGrainCap() ? audioGrainCap() : 1)), 0, 127), wy, wh, GC_RED, false); }
    } else {
        oled.setFont(u8g2_font_5x7_tf);
        const char* m = st == 0 ? "PREPARATION..." : st == 2 ? "CHARGEMENT..." : st == 4 ? "ERREUR DE LECTURE" : st == 5 ? "PAS DE MEMOIRE" : rec ? "J'ECOUTE L'ENTREE..." : "F2: UN SAMPLE  B2: L'ENTREE";
        oled.drawStr(64 - oled.getStrWidth(m) / 2, wy + 26, m);
        colRect(0, wy, 128, wh, st >= 4 ? GC_RED : GC_GREY);
    }
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "A POS %.1f%%  B VIT %+d%%%s", grPos * 100.0f, (int)lroundf(grSpeed * 100.0f), grHold ? "  MAINT" : "");
    oled.drawStr(0, 63, buf);
    colRect(0, 56, 128, 8, GC_WHITE);
    // the 8 parameters: K1-K4 then ALT, the layer in use lit
    static const char* const kN[2][4] = {{"TAILLE", "DENS", "PITCH", "SPRAY"}, {"SPREAD", "DETUNE", "FORME", "ENVERS"}};
    for (int l = 0; l < 2; l++) for (int k = 0; k < 4; k++) {
        char v[12]; float nm; grFmt(l, k, v, sizeof v, &nm);
        const int x = (k & 1) * 64, y = 64 + l * 16 + (k >> 1) * 8;
        snprintf(buf, bufN, "%s%d %s %s", l ? "+" : "K", k + 1, kN[l][k], v);
        oled.drawStr(x, y + 7, buf);
        oled.drawHLine(x + 1, y + 7, (int)(grvClamp(nm, 0.0f, 1.0f) * 62.0f));   // a gauge under it
        colRect(x, y, 64, 8, l == (int)grAlt ? GC_POT(k) : GC_GREY);
    }
    // the voices: the drone and the 6 keys
    for (int v = 0; v < 7; v++) {
        const bool on = v == 6 ? grDrone : grVoKey[v] >= 0;
        const int x = v * 18;
        if (on) oled.drawBox(x + 1, 97, 16, 7); else oled.drawFrame(x + 1, 97, 16, 7);
        oled.setDrawColor(on ? 0 : 1);
        if (v == 6) oled.drawStr(x + 3, 103, "DR");
        else if (on) { snprintf(buf, bufN, "%+d", grKeySemis(grVoKey[v]) + (int)grPitch); oled.drawStr(x + 3, 103, buf); }
        oled.setDrawColor(1);
    }
    colRect(0, 96, 128, 8, GC_CYAN);
    const char* fTxt[4] = {"DRONE", "FICH", "FX", "OPT."};
    const bool fOn[4] = {grDrone, grBrowsing, s_overlay != OVERLAY_NONE, grOpt};
    fKeysDraw(106, fTxt, fOn);
    snprintf(buf, bufN, "%s  JX SCRUB  JY BEND", rec ? (rec == 2 ? "LIVE: B2 STOP" : "REC: B2 STOP") : "B: FREEZE");
    oled.drawStr(0, 125, buf);
    colRect(0, 118, 128, 8, rec ? GC_RED : GC_GREY);
    if (grOpt) {
        oled.setDrawColor(0); oled.drawBox(0, 56, 128, 72); oled.setDrawColor(1);
        colBgRect(0, 56, 128, 72, GC_UNSET);
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(0, 63, "OPTIONS (F4: FERMER)");
        colRect(0, 56, 128, 8, GC_YELLOW);
        for (int i = 0; i < GO_N; i++) {
            const int y = 72 + i * 8;
            char v[16]; grOptValue(i, v, sizeof v);
            if (i == grOptCur) { oled.drawBox(0, y - 7, 128, 8); oled.setDrawColor(0); }
            oled.drawStr(2, y - 1, kGrOptName[i]);
            oled.drawStr(126 - oled.getStrWidth(v), y - 1, v);
            oled.setDrawColor(1);
        }
        colRect(0, 64, 128, 64, GC_WHITE);
    }
}
static void grLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        const int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int key = (KBD_NOTE_ROWS - 1 - r) * 4 + (KBD_COLS - 1 - c);
        const bool on = grVoiceOf(key) >= 0;
        const bool root = grKeySemis(key) % 12 == 0;   // (the C's: where the octaves are)
        leds[li] = CHSV((uint8_t)(140 + (3 - key / 4) * 20), 220, on ? 255 : root ? 70 : 22);
    }
}
// The runner's metrics (simtGrain())
int32_t simtGrain(int k) {
    switch (k) {
        case 0: return audioGrainState();
        case 1: return (int32_t)audioGrainLen();
        case 2: return (int32_t)audioGrainCap();
        case 3: return audioGrainRecMode();
        case 4: return (int32_t)audioGrainSpawned();
        case 5: return (int32_t)audioGrainMaxGrains(true);
        case 6: return grDrone;
        case 7: return grAlt;
        case 8: return (int32_t)lroundf(grPos * 1000.0f);
        case 9: return (int32_t)lroundf(grSize);
        case 10: return (int32_t)lroundf(grDens);
        case 11: return (int32_t)lroundf(grPitch);
        case 12: return (int32_t)lroundf(grSpeed * 100.0f);
        case 13: return grHold;
        case 14: { int n = 0; for (int v = 0; v < 6; v++) n += grVoKey[v] >= 0; return n; }
        case 15: return grBrowsing;
        case 16: return grOpt;
        case 17: return grSaving;
        case 18: return grSaved;
        case 19: return (int32_t)lroundf(audioGrainLoadFrac() * 100.0f);
        case 20: return (int32_t)lroundf(grSpray * 100.0f);
        case 21: return (int32_t)lroundf(grShape * 100.0f);
        case 22: return (int32_t)lroundf(audioGrainScan() * 1000.0f);
    }
    return 0;
}
void simtGrainLoad(const char* path) { const char* nm = strrchr(path, '/'); grLoad(path, nm ? nm + 1 : path); }
void simtGrainPush() { grPush(); }
void simtGrainOpt(int line, int d) { grOptCur = (uint8_t)grvClamp(line, 0, GO_N - 1); grOptChange(d); }

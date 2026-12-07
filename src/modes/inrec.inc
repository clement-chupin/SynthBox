// RECORD INPUT in the sample browsers (2026-12-06, the owner: "je veux que la possibilité RECORD INPUT soit disponible dans tous les
// navigateurs de fichiers permettant de sélectionner un sample, dans BREAK, STONE, GRANU..."). HWV2 only (the first board has no input).
// The shared browser (sdListDir(), main.cpp) gets a line "* ENREGISTRER L'ENTREE" right after ".." in STONE, GRANU, BREAK and SAMPS
// (irBrowserMode()); DJ's own browser has it too (dj.inc). Picked: the input is recorded with MICRO's settings (input, channel, gain, noise
// reduction: micApply(), no monitor) to /REC/INnnn.wav + its live .smp (playable at once), 60 s at most, a box over the mode's screen; a
// key, the joystick's click or an encoder's push stops it (irStopReq(), any task: the card's work is done here, in loop(): irTick()). The
// browser then shows /REC on the new file and picks it as a click would (s_irPulse: the click chain's own code loads it into the mode).
static bool          s_irOn = false, s_irPulse = false;
static volatile bool s_irStopReq = false;
static File          s_irF;
static SmpLiveWriter s_irLive;
static uint32_t      s_irN = 0, s_irMs = 0;
static int32_t       s_irPk = 0;
static int           s_irNext = -1;
static float         s_irLvl = 0.0f;
static AppMode       s_irMode = MODE_COUNT;
static uint8_t       s_irDeck = 0;                               // DJ: the deck the take goes into
#define kIrMax ((uint32_t)audioSampleRate() * 60u)   // (the run-time rate)                 // 60 s

static void irPath(int n, char* o, size_t z) { snprintf(o, z, "/REC/IN%03d.wav", n + 1); }
bool irActive() { return s_irOn; }
void irStopReq() { if (s_irOn) s_irStopReq = true; }
bool irClickPulse() { const bool p = s_irPulse; s_irPulse = false; return p; }
bool irBrowserLineSel() {   // the shared browser's cursor on the line (its mode shows the list)
#ifdef GRVEP_HWV2
    return sdReady && sdCursor < sdFileCount && sdFiles[sdCursor] == kSdRecLine && hwv2SdBrowserLines() > 0;
#else
    return false;
#endif
}
static void irDrain() {
    if (!s_irF) return;
    int16_t* const buf = g_ioScratch;   // (512 used)
    for (int k = 0; k < 16 && s_irN < kIrMax; k++) {
        int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        if (s_irN + (uint32_t)n > kIrMax) n = (int)(kIrMax - s_irN);
        s_irF.write((const uint8_t*)buf, (size_t)n * 2);
        if (s_irLive.active()) s_irLive.write(buf, n);
        s_irN += (uint32_t)n;
        for (int j = 0; j < n; j++) { const int32_t a = buf[j] < 0 ? -(int32_t)buf[j] : buf[j]; if (a > s_irPk) s_irPk = a; }
    }
}
bool irStart(uint8_t deck) {
    if (s_irOn) return false;
    if (!sdReady) { msgShow("ENTREE", "PAS DE CARTE SD"); return false; }
    SD.mkdir("/REC");
    char p[28];
    if (s_irNext < 0) { s_irNext = 0; for (;;) { irPath(s_irNext, p, sizeof p); if (!SD.exists(p)) break; s_irNext++; } }
    irPath(s_irNext, p, sizeof p);
    s_irF = SD.open(p, FILE_WRITE);
    if (!s_irF) { msgShow("ENTREE", "ECRITURE IMPOSSIBLE"); return false; }
    micWavHeader(s_irF, 0);
    if (!s_irLive.begin(p)) Serial.println("[INREC] no live .smp: the take will be converted");
    micApply();                                   // MICRO's input settings (its monitor is off outside MICRO)
    audioRecSource(0);
    if (!audioRecStart()) { s_irF.close(); s_irLive.abort(); SD.remove(p); msgShow("ENTREE", "PLUS DE MEMOIRE"); return false; }
    s_irOn = true; s_irStopReq = false; s_irN = 0; s_irPk = 0; s_irMs = millis(); s_irLvl = 0.0f;
    s_irMode = currentMode; s_irDeck = deck;
    audioInputPeak();
    Serial.printf("[INREC] recording %s\n", p);
    return true;
}
static void irDeliver(const char* path) {   // the take into the mode that asked for it, through its browser
    const char* name = strrchr(path, '/'); name = name ? name + 1 : path;
    if (currentMode != s_irMode) return;      // (the mode was left: the file stays on the card)
    if (currentMode == MODE_DJ) {
        djBrowse("/REC");
        for (int i = 0; i < s_djBrN; i++) if (!strcmp(s_djBr[i], name)) { s_djBrCur = i; djBrowseMove(0); break; }
        djLoad(s_irDeck);
        return;
    }
    sdListDir("/REC/");                       // (with its "/": SAMPS joins the path and the name as they are)
    for (int i = 0; i < sdFileCount; i++) if (sdFiles[i] == name) { sdCursor = i; break; }
    sdScroll = sdCursor > 3 ? sdCursor - 3 : 0;
    if (currentMode == MODE_STONE) stoneRebuildAudioIdx();
    s_irPulse = true;                         // the click chain picks it, as the mode's own click would
}
static void irStop() {
    if (!s_irOn) return;
    audioRecStop();
    irDrain(); irDrain();
    s_irOn = false; s_irStopReq = false;
    audioInputSetGate(0.0f, 1.0f);
    char p[28]; irPath(s_irNext, p, sizeof p);
    s_irF.seek(0); micWavHeader(s_irF, s_irN); s_irF.close();
    if (s_irN < (audioSampleRate() / 10)) { s_irLive.abort(); SD.remove(p); msgShow("ENTREE", "TROP COURT"); return; }   // (under 0.1 s)
    int32_t pk = s_irPk;
    if (s_irLive.active() && !s_irLive.finish(44 + s_irN * 2, &pk)) Serial.println("[INREC] live .smp failed: converted");
    Serial.printf("[INREC] %lu samples recorded, peak %ld\n", (unsigned long)s_irN, (long)pk);
    s_irNext++;
    irDeliver(p);
}
void irTick() {   // loop(), every pass
    if (!s_irOn) return;
    irDrain();
    const float pk = audioInputPeak() / 32767.0f;
    s_irLvl = pk > s_irLvl ? pk : s_irLvl * 0.9f;
    if (s_irStopReq || s_irN >= kIrMax || currentMode != s_irMode) irStop();
}
void irDraw() {   // over the mode's screen while it records
    if (!s_irOn) return;
    const float sec = (millis() - s_irMs) / 1000.0f;
    oled.setDrawColor(0); oled.drawBox(4, 46, 120, 40); oled.setDrawColor(1);
    oled.drawFrame(4, 46, 120, 40);
    oled.setFont(u8g2_font_6x10_tf);
    char b[32]; snprintf(b, sizeof b, "REC  %d:%04.1f", (int)(sec / 60.0f), fmodf(sec, 60.0f));
    oled.drawStr(64 - oled.getStrWidth(b) / 2, 59, b);
    const float db = s_irLvl > 0.0001f ? 20.0f * log10f(s_irLvl) : -60.0f;
    const int w = (int)grvClamp((db + 48.0f) / 48.0f * 108.0f, 0.0f, 108.0f);
    oled.drawFrame(10, 63, 108, 6);
    oled.drawBox(10, 63, w, 6);
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(64 - oled.getStrWidth("TOUCHE / CLIC: STOP") / 2, 80, "TOUCHE / CLIC: STOP");
    oled.setFont(u8g2_font_5x7_tf);
    colRect(4, 46, 120, 40, GC_RED);
}
int simtInRec(int k) { return k == 0 ? (int)s_irOn : k == 1 ? (int)(s_irN / 441u) : s_irNext; }   // runner: on, length (1/100 s), takes
// runner: the current mode's file is a take of RECORD INPUT (/REC/INnnn.wav)
int simtIrLoaded() {
    auto is = [](const char* p) { return p && !strncmp(p, "/REC/IN", 7); };
    switch (currentMode) {
        case MODE_STONE: return is(stoneLoadedPath.c_str());
        case MODE_BREAK: return is(breakLoadedPath.c_str());
        case MODE_GRANULAR2: for (int t = 0; t < GRAN2_MAX_SAMPLES; t++) if (is(gran2[t].path.c_str())) return 1; return 0;
        case MODE_SS2: for (int t = 0; t < SS2_SLOTS; t++) if (is(ss2Path[t])) return 1; return 0;
        case MODE_DJ: return !strncmp(s_djName[0], "IN", 2) || !strncmp(s_djName[1], "IN", 2);
        default: return 0;
    }
}

// MODE_LOOP — a looper for an instrument plugged in (2026-12-02, the owner: "que le mode LOOP soit plus proche de MICRO, avec la
// possibilité d'enregistrer / écouter l'entrée 1 ou 2, la possibilité d'enregistrer la taille qu'on veut, y appliquer des effets [...]
// brancher une guitare, de jouer des notes, de looper ce qu'on vient de jouer, d'ajuster la taille et la vitesse"). The first LOOP (a
// bar of the output cut into 16 slices on a step sequencer, 2026-12-01) is src/modes/loop_slices_old.inc, not built.
//
// The input as MICRO's (the codec's input 1 / 2, its PGA then a digital gain, heard through the master FX: the FX apply to it and to
// the loop), recorded to the card as MICRO's takes (its record ring, /REC/LOOPnnn.wav and its .smp written while it records: playable
// the moment it stops), the take on sample key 0 (the keys 0..3 borrowed in the mode) looped on its window (audioKeyWin(): the
// Sampler's loop with its crossfade). Overdubs are LAYERS (keys 1..3): each records exactly one turn of the loop from a turn's start,
// then plays restarted at each turn (no drift), at the loop's speed relative to the one it was recorded at.
//
//   F1 / PLAY   the loop played / stopped (from its start)
//   F2          REC: empty, the take starts (any length, 60 s at most); again: it stops and loops at once. A loop playing: the next
//               layer is armed, recorded over the next whole turn (again: cancelled)
//   F3          FX (fxTriggerBtn())        F4   the source: input 1, input 2, the output (a resampling: everything heard)
//   encoder A   the loop's start, encoder B its end (a pixel of the view a detent, x8 fast; the view = the window +-25 %); B pushed:
//               the input heard (ÉCOUTE) on / off; A pushed: the menu, as everywhere
//   K1 SPEED (+-12 semitones, a tape's varispeed: pitch and tempo)  K2 the loop's LEVEL  K3 the input heard  K4 the input's GAIN
//   B1 REVERSE  B2 the last layer undone  B3 ERASE everything (again: done; anything else: no)
//   the 4 x 4   row 1: each layer muted / back; row 2: length /2, x2, speed x1, the whole take; row 3: a jump to 0 / 25 / 50 / 75 %
//               of the turn; row 4 (held): the loop cut, the input cut, half speed, reversed

// ==================== LOOP STATE ====================
#define LP_LAYERS 4
struct LpLayer { float recRatio = 1.0f, boost = 1.0f; uint32_t frames = 0; bool mute = false; };
static LpLayer  lpL[LP_LAYERS];
PSRAM_TABLE(lpFile, char[LP_LAYERS][64]);         // each layer's take (the open project's folder, else /REC)
#define lpFile PSRAM_TAB(lpFile)
static int      lpN = 0;                          // layers (0: empty; 1: the take alone)
static bool     lpOn[LP_LAYERS] = {};             // a layer started this turn
static float    lpF0 = 0.0f, lpF1 = 1.0f;         // the take's window (fractions)
static float    lpSemis = 0.0f, lpLevel = 0.9f, lpMonLvl = 0.7f;
static uint8_t  lpGain = 12, lpSrc = 0;           // dB; 0 input 1, 1 input 2, 2 the output
static bool     lpMon = true, lpRev = false, lpPlaying = false, lpStartPending = false, lpEraseAsk = false;
static uint8_t  lpHold = 0;                       // row 4 held: 1 the loop cut, 2 the input cut, 4 half speed, 8 reversed
enum { LPR_IDLE, LPR_TAKE, LPR_ARMED, LPR_DUB };
static uint8_t  lpRecState = LPR_IDLE;
static int      lpRecLayer = 0;
PSRAM_TABLE(lpW, RecWav);   // (PSRAM: ~420 bytes each)
#define lpW PSRAM_TAB(lpW)
//                       // the take's WAV (PARAM's format) and its live .smp (2026-12-25)
static uint32_t lpSamples = 0, lpTarget = 0;
static int32_t  lpTakePk = 0;
static float    lpPos = -1.0f;                    // where the turn is (0..1), -1: not playing
static float    lpPeak = 0.0f;                    // the input's meter
static uint32_t lpRecMs = 0;
#define kLpMaxFrames (60u * (uint32_t)audioSampleRate())   // (the run-time rate)

static float lpRatio() { return exp2f(lpSemis / 12.0f) * ((lpHold & 4) ? 0.5f : 1.0f); }   // the speed (x)
static bool  lpRevNow() { return lpRev != ((lpHold & 8) != 0); }
static uint32_t lpPeriod() {                      // a turn, in output samples
    if (lpN < 1) return 0;
    return (uint32_t)((lpF1 - lpF0) * (float)lpL[0].frames / lpRatio());
}
static float lpLayerSemis(int i) { return i == 0 ? lpSemis + ((lpHold & 4) ? -12.0f : 0.0f) : 12.0f * log2f(lpRatio() / lpL[i].recRatio); }
static float lpLayerGain(int i) { return (lpL[i].mute || (lpHold & 1)) ? 0.0f : lpL[i].boost * lpLevel; }

static void lpApplyInput() {
    if (lpSrc < 2) {
        codec_es8388_input(lpSrc + 1, lpGain > 24 ? 24 : lpGain);
        audioInputSetGain(lpGain > 24 ? powf(10.0f, (lpGain - 24) / 20.0f) : 1.0f);
    }
    audioInputSetChannel(2);
    audioInputSetTone(0.0f);                       // (no low-pass: an instrument, not a mic in the room)
    audioInputSetMonitor(lpMon && !(lpHold & 2) && lpSrc < 2 ? lpMonLvl : 0.0f);
}
// ---- playing ----
static void lpStartLayer(int i, float pos) {      // layer i (1..) from where the turn is
    if (!audioKeyLoaded((uint8_t)i)) return;
    const bool rv = lpRevNow();
    audioKeyWin((uint8_t)i, 0.9f, 0.0f, 1.0f, rv ? 1.0f - pos : pos, false, rv, lpLayerSemis(i), lpLayerGain(i), true);
    lpOn[i] = true;
}
static void lpStart(float pos) {                  // the take from pos (0..1 of its window), its layers with it
    if (lpN < 1 || !audioKeyLoaded(0)) { lpStartPending = lpN >= 1; return; }
    const bool rv = lpRevNow();
    const float w = lpF1 - lpF0, from = rv ? lpF1 - pos * w : lpF0 + pos * w;
    audioKeyWin(0, 0.9f, lpF0, lpF1, pos > 0.0f ? from : -1.0f, true, rv, lpLayerSemis(0), lpLayerGain(0), true);
    lpPlaying = true; lpStartPending = false; lpPos = pos;
    for (int i = 1; i < LP_LAYERS; i++) { lpOn[i] = false; if (i < lpN) lpStartLayer(i, pos); }
}
static void lpStop() {
    for (int i = 0; i < LP_LAYERS; i++) { audioStopKey((uint8_t)i); lpOn[i] = false; }
    lpPlaying = false; lpStartPending = false; lpPos = -1.0f;
    if (lpRecState == LPR_ARMED) lpRecState = LPR_IDLE;
}
static void lpUpdate() {                            // speed, direction, levels, window: live on what sounds
    if (!lpPlaying) return;
    const bool rv = lpRevNow();
    audioKeyWin(0, 0.9f, lpF0, lpF1, -1.0f, true, rv, lpLayerSemis(0), lpLayerGain(0), false);
    for (int i = 1; i < lpN; i++) if (lpOn[i]) audioKeyWin((uint8_t)i, 0.9f, 0.0f, 1.0f, -1.0f, false, rv, lpLayerSemis(i), lpLayerGain(i), false);
}

// ---- recording ----
static void lpRecBegin(uint8_t state, uint32_t target) {
    if (!sdReady) { msgShow("LOOP", "PAS DE CARTE SD"); return; }
    char p[48]; recNewPath("LOOP", p, sizeof p);
    if (!recWavOpen(lpW, p, true)) { lpW.abort(); msgShow("LOOP", "ECRITURE IMPOSSIBLE"); lpRecState = LPR_IDLE; return; }
    audioRecSource(lpSrc == 2 ? 1 : 0);
    if (!audioRecStart(lpW.channels())) { lpW.abort(); msgShow("LOOP", "PLUS DE MEMOIRE"); lpRecState = LPR_IDLE; return; }
    lpRecState = state; lpTarget = target; lpSamples = 0; lpTakePk = 0; lpRecMs = millis();
    lpRecLayer = state == LPR_TAKE ? 0 : lpN;
    Serial.printf("[LOOP] recording %s (layer %d, %lu samples at most)\n", p, lpRecLayer + 1, (unsigned long)target);
}
static void lpRecEnd(bool keep) {
    if (lpRecState != LPR_TAKE && lpRecState != LPR_DUB) return;
    audioRecStop();
    const uint8_t was = lpRecState;
    lpRecState = LPR_IDLE;
    if (!keep || lpSamples < 2205) { lpW.abort(); msgShow("LOOP", "ANNULE"); return; }
    int32_t pk = 0;
    if (!lpW.finish(&pk)) {   // a write lost (the card, the internal RAM): the take thrown away, not played broken
        Serial.printf("[LOOP] %s: %lu writes failed or wrong when read back, take removed\n", lpW.path(), (unsigned long)lpW.errors());
        lpW.remove();
        msgShow("CARTE", "ECRITURE PERDUE: REESSAYER");
        return;
    }
    const int i = lpRecLayer;
    LpLayer& L = lpL[i];
    L = LpLayer{};
    L.frames = lpSamples;
    L.boost = pk > 0 ? constrain(29205.0f / (float)pk, 1.0f, 16.0f) : 1.0f;   // (-1 dBFS at playback, x16 at most: the noise of a quiet take)
    L.recRatio = was == LPR_DUB ? lpRatio() : 1.0f;
    snprintf(lpFile[i], sizeof lpFile[i], "%s", lpW.path());
    audioLoadKey(lpFile[i], (uint8_t)i);
    lpN = i + 1;
    Serial.printf("[LOOP] layer %d: %lu samples, peak %ld\n", i + 1, (unsigned long)lpSamples, (long)pk);
    if (was == LPR_TAKE) { lpF0 = 0.0f; lpF1 = 1.0f; lpStartPending = true; }   // it loops at once (lpTick(): as soon as it is loaded)
    else lpOn[i] = false;                                                        // (it joins at once, where the turn is)
}
static void lpDrain() {
    if (lpRecState != LPR_TAKE && lpRecState != LPR_DUB) return;
    int16_t* const buf = g_ioScratch;   // (512 frames: 1024 samples in stereo)
    for (int k = 0; k < 16 && lpSamples < lpTarget; k++) {
        int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        if (lpSamples + (uint32_t)n > lpTarget) n = (int)(lpTarget - lpSamples);
        lpW.write(buf, n);
        lpSamples += (uint32_t)n;
    }
    if (lpSamples >= lpTarget) lpRecEnd(true);
}
static void lpRecPress() {                         // F2
    lpEraseAsk = false;
    switch (lpRecState) {
        case LPR_TAKE: lpRecEnd(true); return;
        case LPR_DUB:  lpRecEnd(false); return;
        case LPR_ARMED: lpRecState = LPR_IDLE; msgShow("COUCHE", "ANNULEE"); return;
        default: break;
    }
    if (lpN == 0) { lpRecBegin(LPR_TAKE, kLpMaxFrames); if (lpRecState == LPR_TAKE) msgShow("REC", "F2: BOUCLER"); return; }
    if (lpN >= LP_LAYERS) { msgShow("LOOP", "4 COUCHES: B2 ANNULE"); return; }
    if (!lpPlaying) lpStart(0.0f);
    lpRecState = LPR_ARMED;
    char v[20]; snprintf(v, sizeof v, "%d: AU PROCHAIN TOUR", lpN + 1);
    msgShow("COUCHE", v);
}
static void lpTurn() {                             // the turn wrapped: the layers restart, an armed layer starts recording
    for (int i = 1; i < LP_LAYERS; i++) lpOn[i] = false;
    if (lpRecState == LPR_ARMED) lpRecBegin(LPR_DUB, lpPeriod());
}
static void lpUndo() {
    lpEraseAsk = false;
    if (lpRecState == LPR_DUB || lpRecState == LPR_ARMED) { lpRecPress(); return; }
    if (lpN <= 1) { msgShow("LOOP", lpN ? "B3: TOUT EFFACER" : "VIDE"); return; }
    lpN--;
    audioStopKey((uint8_t)lpN); audioUnloadKey((uint8_t)lpN); lpOn[lpN] = false; lpL[lpN] = LpLayer{};
    char v[16]; snprintf(v, sizeof v, "%d RETIREE", lpN + 1);
    msgShow("COUCHE", v);
}
static void lpErase() {
    if (lpRecState != LPR_IDLE) lpRecEnd(false);
    lpRecState = LPR_IDLE;
    lpStop();
    for (int i = 0; i < LP_LAYERS; i++) { audioUnloadKey((uint8_t)i); lpL[i] = LpLayer{}; }
    lpN = 0; lpF0 = 0.0f; lpF1 = 1.0f;
    msgShow("LOOP", "EFFACE");
}

// ==================== LOOP HOOKS ====================
static void lpStepTick() {}                       // (the shared step block's call: the old LOOP's sequencer)
static CtrlLabels lpLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "REC", "FX", "SOURCE"};
    return {"-", "VITESSE", "NIVEAU", "ECOUTE", "GAIN", "PLAY", "REC", "FX", "SOURCE"};
}
static void lpEnter(uint8_t prev) {
    (void)prev;
    audioKeysBorrow();
    audioClearAllKeys();
    for (int i = 0; i < lpN; i++) audioLoadKey(lpFile[i], (uint8_t)i);
    lpPlaying = false; lpStartPending = false; lpPos = -1.0f;
    lpApplyInput();
}
static void lpExit(uint8_t next) {
    (void)next;
    if (lpRecState == LPR_TAKE) lpRecEnd(true); else if (lpRecState != LPR_IDLE) lpRecEnd(false);
    lpRecState = LPR_IDLE;
    lpStop();
    lpHold = 0; lpEraseAsk = false;
    audioInputSetMonitor(0.0f);
    audioStopAllSamples();
    audioKeysReturn();
}
// In projects (2027-01-02): the loop, its layers and their files. A file gone: that layer and those after it left out.
struct LpSaved { LpLayer l[LP_LAYERS]; char file[LP_LAYERS][64]; int32_t n; float f0, f1, semis, level, monLvl; uint8_t gain, src, mon, rev; };
static void lpPjGather(LpSaved& o) {
    memset((void*)&o, 0, sizeof o);
    for (int i = 0; i < LP_LAYERS; i++) { o.l[i] = lpL[i]; if (i < lpN) snprintf(o.file[i], sizeof o.file[i], "%s", lpFile[i]); }
    o.n = lpN; o.f0 = lpF0; o.f1 = lpF1; o.semis = lpSemis; o.level = lpLevel; o.monLvl = lpMonLvl; o.gain = lpGain; o.src = lpSrc; o.mon = lpMon; o.rev = lpRev;
}
static void lpPjApply(const LpSaved& o) {
    if (currentMode == MODE_LOOP) { if (lpRecState != LPR_IDLE) lpRecEnd(false); lpRecState = LPR_IDLE; lpStop(); audioClearAllKeys(); }
    lpN = 0;
    for (int i = 0; i < LP_LAYERS; i++) {
        lpL[i] = o.l[i]; snprintf(lpFile[i], sizeof lpFile[i], "%.63s", o.file[i]);
        if (i == lpN && i < o.n && lpFile[i][0] && lpL[i].frames && SD.exists(lpFile[i])) lpN++;
    }
    lpF0 = grvClamp(o.f0, 0.0f, 0.99f); lpF1 = grvClamp(o.f1, lpF0 + 0.001f, 1.0f); lpSemis = grvClamp(o.semis, -12.0f, 12.0f);
    lpLevel = grvClamp(o.level, 0.0f, 1.0f); lpMonLvl = grvClamp(o.monLvl, 0.0f, 1.0f); lpGain = std::min<uint8_t>(o.gain, 60); lpSrc = o.src % 3; lpMon = o.mon; lpRev = o.rev;
}
static void lpPlay() { lpEraseAsk = false; if (lpPlaying || lpStartPending) lpStop(); else lpStart(0.0f); }
static void lpButton(uint8_t btn, bool pressed) {   // the logical buttons (MICRO's map): 1 REC, 3 the source (2 is the FX)
    if (!pressed) return;
    if (btn == 1) lpRecPress();
    if (btn == 3) {
        lpSrc = (uint8_t)((lpSrc + 1) % 3);
        lpApplyInput();
        msgShow("SOURCE", lpSrc == 2 ? "SORTIE" : lpSrc ? "ENTREE 2" : "ENTREE 1");
    }
}
static void lpKey(uint8_t row, uint8_t col, bool pressed) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int r = KBD_NOTE_ROWS - 1 - row, c = KBD_COLS - 1 - col;   // r 0 the top row
    if (r == 3) {                                  // held: the loop cut, the input cut, half speed, reversed
        const uint8_t b = (uint8_t)(1 << c);
        lpHold = pressed ? (lpHold | b) : (lpHold & ~b);
        lpApplyInput(); lpUpdate();
        return;
    }
    if (!pressed) return;
    lpEraseAsk = false;
    if (r == 0) {                                  // a layer muted / back
        if (c < lpN) { lpL[c].mute = !lpL[c].mute; lpUpdate(); }
        return;
    }
    if (r == 1) {
        if (lpN < 1) return;
        const float w = lpF1 - lpF0, minW = 2205.0f / (float)lpL[0].frames;
        if (c == 0) lpF1 = lpF0 + fmaxf(w * 0.5f, minW);
        else if (c == 1) lpF1 = fminf(1.0f, lpF0 + w * 2.0f);
        else if (c == 2) lpSemis = 0.0f;
        else { lpF0 = 0.0f; lpF1 = 1.0f; }
        char v[24]; snprintf(v, sizeof v, "%.2f s  x%.2f", (lpF1 - lpF0) * lpL[0].frames / (float)audioSampleRate(), lpRatio());
        msgShow("LOOP", v);
        lpUpdate();
        return;
    }
    if (lpN >= 1) lpStart(c * 0.25f);              // row 3: a jump in the turn
}
static void lpFmt(int k, char* o, size_t n, float* norm) {
    switch (k) {
        case 0: snprintf(o, n, "x%.2f", exp2f(lpSemis / 12.0f)); *norm = (lpSemis + 12.0f) / 24.0f; break;
        case 1: snprintf(o, n, "%d%%", (int)lroundf(lpLevel * 100)); *norm = lpLevel; break;
        case 2: snprintf(o, n, "%d%%", (int)lroundf(lpMonLvl * 100)); *norm = lpMonLvl; break;
        default: snprintf(o, n, "%d dB", lpGain); *norm = lpGain / 60.0f; break;
    }
}
static bool lpPotLive(int i, char* out, size_t n, float* norm) { if (i < 0 || i > 3) return false; lpFmt(i, out, n, norm); return true; }
static void lpPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    static const char* const kName[4] = {"VITESSE", "NIVEAU", "ECOUTE", "GAIN"};
    static float acc = 0.0f;
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        switch (k) {
            case 0: lpSemis = constrain(lpSemis + d * 24.0f, -12.0f, 12.0f); if (fabsf(lpSemis) < 0.15f) lpSemis = 0.0f; lpUpdate(); break;
            case 1: lpLevel = constrain(lpLevel + d, 0.0f, 1.0f); lpUpdate(); break;
            case 2: lpMonLvl = constrain(lpMonLvl + d, 0.0f, 1.0f); lpApplyInput(); break;
            default: {
                acc += d * 60.0f; const int m = (int)acc; acc -= (float)m;
                if (m) { lpGain = (uint8_t)constrain((int)lpGain + m, 0, 60); lpApplyInput(); }
                break;
            }
        }
        char vb[16]; float nm; lpFmt(k, vb, sizeof vb, &nm);
        potPopupShow(kName[k], vb);
    }
}
static void lpView(float* v0, float* v1) {         // the view: the window +-25 % (as MICRO's)
    const float w = lpF1 - lpF0, m = w * 0.25f;
    *v0 = fmaxf(0.0f, lpF0 - m); *v1 = fminf(1.0f, lpF1 + m);
}
static void lpEnc(int ea, int eb) {                // HWV2's encoders: the window's start / end
    static uint32_t last = 0;
    if (lpN < 1 || (!ea && !eb)) return;
    const uint32_t now = millis();
    const float k = (abs(ea) > 1 || abs(eb) > 1 || now - last < 40) ? 8.0f : 1.0f; last = now;
    float v0, v1; lpView(&v0, &v1);
    const float px = (v1 - v0) / 128.0f, minW = 2205.0f / (float)lpL[0].frames;
    if (ea) lpF0 = constrain(lpF0 + ea * k * px, 0.0f, lpF1 - minW);
    if (eb) lpF1 = constrain(lpF1 + eb * k * px, lpF0 + minW, 1.0f);
    char v[24]; snprintf(v, sizeof v, "%.3f s", (lpF1 - lpF0) * lpL[0].frames / (float)audioSampleRate());
    msgShow(ea ? "DEBUT" : "FIN", v);
    lpUpdate();
}
static void lpPush() { lpMon = !lpMon; lpApplyInput(); msgShow("ECOUTE", lpMon ? "ON" : "OFF"); }   // encoder B's push
static bool lpModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3
    if (i == 0) { if (act) { lpEraseAsk = false; lpRev = !lpRev; lpUpdate(); } snprintf(lbl, n, "%s", lpRev ? "REV ON" : "REVERSE"); return true; }
    if (i == 1) { if (act) lpUndo(); snprintf(lbl, n, "ANNULER"); return true; }
    if (i == 2) {
        if (act) { if (lpEraseAsk) { lpEraseAsk = false; lpErase(); } else if (lpN) { lpEraseAsk = true; msgShow("EFFACER", "B3 ENCORE"); } }
        snprintf(lbl, n, "%s", lpEraseAsk ? "EFFACER?" : "EFFACER"); return true;
    }
    return false;
}
static void lpTick() {
    lpDrain();
    if (lpStartPending && lpN >= 1 && audioKeyLoaded(0)) lpStart(0.0f);
    if (lpPlaying) {
        const float fr = audioKeyPlayFrac(0), w = lpF1 - lpF0;
        if (fr >= 0.0f && w > 0.0f) {
            const float p = constrain(lpRevNow() ? (lpF1 - fr) / w : (fr - lpF0) / w, 0.0f, 1.0f);
            if (lpPos >= 0.0f && p + 0.5f < lpPos) lpTurn();
            lpPos = p;
            for (int i = 1; i < lpN; i++) if (!lpOn[i] && !(lpRecState == LPR_DUB && lpRecLayer == i)) lpStartLayer(i, p);
        }
    }
    const float pk = audioInputPeak() / 32767.0f;
    lpPeak = pk > lpPeak ? pk : lpPeak * 0.9f;
}
static void lpDraw(char* buf, size_t bufN) {
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 10); oled.setDrawColor(1);   // (the common header's line)
    const bool hw = s_overlay == OVERLAY_NONE && colBgBegin();
    const bool rec = lpRecState == LPR_TAKE || lpRecState == LPR_DUB;
    // the header: the source, the input heard, the state
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "LOOP %s %s", lpSrc == 2 ? "SORTIE" : lpSrc ? "E2" : "E1", lpMon && lpSrc < 2 ? "ECOUTE" : "");
    oled.drawStr(0, 7, buf);
    const char* st = lpRecState == LPR_TAKE ? "REC" : lpRecState == LPR_DUB ? "DUB" : lpRecState == LPR_ARMED ? "ARME" : lpPlaying ? "PLAY" : lpN ? "STOP" : "VIDE";
    oled.drawStr(127 - oled.getStrWidth(st), 7, st);
    colRect(0, 0, 128, 8, rec ? GC_RED : GC_LIME);
    // the take (40 px): recording, its overview growing; else its waveform around the window, the window's edges, the playhead
    const int wy = 8, wh = 40;
    uint8_t wv[128];
    if (lpRecState == LPR_TAKE) {
        const uint32_t n = lpW.live().count();
        const uint8_t* pk = lpW.live().blockPeaks();
        if (pk && n) { for (int x = 0; x < 128; x++) { const int v = pk[(uint32_t)x * n / 128u] * 2; wv[x] = (uint8_t)(v > 255 ? 255 : v); } wavePaint(hw, 0, wy, 128, wh, wv, -1, GC_RED, false); }
        oled.setFont(u8g2_font_6x10_tf);
        snprintf(buf, bufN, "REC %.1f s", lpSamples / (float)audioSampleRate());
        oled.setDrawColor(0); oled.drawBox(30, wy + 14, 68, 12); oled.setDrawColor(1); colBgRect(30, wy + 14, 68, 12, GC_UNSET);
        oled.drawStr(64 - oled.getStrWidth(buf) / 2, wy + 24, buf);
        colRect(24, wy + 8, 80, 24, GC_RED);
    } else if (lpN >= 1) {
        float v0, v1; lpView(&v0, &v1);
        const int xa = (int)((lpF0 - v0) / (v1 - v0) * 128.0f), xb = (int)((lpF1 - v0) / (v1 - v0) * 128.0f);
        if (audioKeyViewWave(0, v0, v1, wv)) wavePaint(hw, 0, wy, 128, wh, wv, -1, GC_LIME, false, xa, xb);
        else { oled.setFont(u8g2_font_5x7_tf); oled.drawStr(30, wy + 22, "PREPARATION..."); }
        waveMark(hw, constrain(xa, 0, 127), wy, wh, GC_CYAN, true);   // the window's edges
        waveMark(hw, constrain(xb, 0, 127), wy, wh, GC_CYAN, true);
        if (lpPlaying && lpPos >= 0.0f) {
            const int px = xa + (int)(lpPos * (float)(xb - xa) * (lpRevNow() ? -1.0f : 1.0f)) + (lpRevNow() ? xb - xa : 0);
            if (hw) { waveMark(true, constrain(px, 0, 127), wy, wh, GC_WHITE); waveMark(true, constrain(px + 1, 0, 127), wy, wh, GC_BLACK); }
            else { oled.setDrawColor(2); oled.drawVLine(constrain(px, 0, 127), wy, wh); oled.setDrawColor(1); }
        }
    } else {
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(64 - oled.getStrWidth("F2: ENREGISTRER") / 2, wy + 18, "F2: ENREGISTRER");
        oled.drawStr(64 - oled.getStrWidth("F2 ENCORE: BOUCLER") / 2, wy + 28, "F2 ENCORE: BOUCLER");
        colRect(0, wy, 128, wh, GC_GREY);
    }
    // the layers, the length, the speed
    oled.setFont(u8g2_font_4x6_tf);
    for (int i = 0; i < LP_LAYERS; i++) {
        const int x = i * 9;
        const bool dub = lpRecState == LPR_DUB && lpRecLayer == i, armed = lpRecState == LPR_ARMED && i == lpN;
        if ((i < lpN && !lpL[i].mute) || dub) oled.drawBox(x, 49, 8, 6); else oled.drawFrame(x, 49, 8, 6);
        if (armed && (millis() / 250) & 1) oled.drawBox(x + 2, 51, 4, 2);
    }
    const float len = lpN ? (lpF1 - lpF0) * lpL[0].frames / (float)audioSampleRate() : 0.0f;
    snprintf(buf, bufN, "%.2fs x%.2f%s", len, lpRatio(), lpRevNow() ? " REV" : "");
    oled.drawStr(127 - oled.getStrWidth(buf), 55, buf);
    colRect(0, 48, 40, 8, lpRecState == LPR_DUB || lpRecState == LPR_ARMED ? GC_RED : GC_LIME);
    colRect(40, 48, 88, 8, GC_WHITE);
    // the knobs, in their colours
    for (int k = 0; k < 4; k++) {
        static const char* const kN[4] = {"VIT", "NIV", "ECOUTE", "GAIN"};
        char v[12]; float nm; lpFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %s %s", GRV_POT_NUM(k), kN[k], v);
        oled.drawStr((k & 1) * 64, 63 + (k >> 1) * 8, buf);
        colRect((k & 1) * 64, 56 + (k >> 1) * 8, 64, 8, GC_POT(k));
    }
    // F1-F4
    const char* fTxt[4] = {lpPlaying ? "STOP" : "PLAY", rec ? "STOP" : lpN ? "DUB" : "REC", "FX", lpSrc == 2 ? "SORT" : lpSrc ? "E2" : "E1"};
    const bool fOn[4] = {lpPlaying, rec || lpRecState == LPR_ARMED, s_overlay != OVERLAY_NONE, false};
    fKeysDraw(80, fTxt, fOn);
    // the turn and the input's level
    oled.drawFrame(0, 89, 82, 6);
    if (lpPlaying && lpPos >= 0.0f) oled.drawBox(1, 90, (int)(lpPos * 80.0f), 4);
    colRect(0, 88, 88, 8, rec ? GC_RED : GC_YELLOW);
    const float db = lpPeak > 0.0001f ? 20.0f * log10f(lpPeak) : -60.0f;
    const int mw = (int)constrain((db + 48.0f) / 48.0f * 38.0f, 0.0f, 38.0f);
    oled.drawFrame(88, 89, 40, 6);
    if (mw > 0) oled.drawBox(89, 90, mw, 4);
    colRect(88, 88, 40, 8, db > -3.0f ? GC_RED : GC_GREEN);
    // the 16 keys
    for (int c = 0; c < 4; c++) {
        char t[8]; snprintf(t, sizeof t, "COUCHE%d", c + 1);
        keyCell(c, 96, 0, c < lpN ? t : "-", c < lpN && !lpL[c].mute, GC_LIME);
    }
    static const char* const kR1[4] = {"LONG /2", "LONG x2", "VIT x1", "TOUT"};
    for (int c = 0; c < 4; c++) keyCell(c, 104, 0, kR1[c], false, GC_CYAN);
    static const char* const kR2[4] = {"0%", "25%", "50%", "75%"};
    for (int c = 0; c < 4; c++) keyCell(c, 112, 1, kR2[c], lpPlaying && lpPos >= c * 0.25f && lpPos < (c + 1) * 0.25f, GC_YELLOW);
    static const char* const kR3[4] = {"CUT", "CUT IN", "1/2 VIT", "REV"};
    for (int c = 0; c < 4; c++) keyCell(c, 120, 0, kR3[c], (lpHold >> c) & 1, GC_RED);
}
static void lpLeds() {
    const uint32_t now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int rr = KBD_NOTE_ROWS - 1 - r, cc = KBD_COLS - 1 - c;
        if (rr == 0) {
            const bool dub = (lpRecState == LPR_DUB && lpRecLayer == cc) || (lpRecState == LPR_ARMED && lpN == cc);
            if (dub) leds[li] = CHSV(0, 255, (now / 150) & 1 ? 200 : 40);
            else leds[li] = cc < lpN ? CHSV(64, 230, lpL[cc].mute ? 30 : 200) : CHSV(64, 200, 6);
        } else if (rr == 1) leds[li] = CHSV(128, 220, keyState[r][c] ? 255 : (lpN ? 60 : 8));
        else if (rr == 2) leds[li] = CHSV(42, 230, lpPlaying && lpPos >= cc * 0.25f && lpPos < (cc + 1) * 0.25f ? 220 : (lpN ? 40 : 8));
        else leds[li] = CHSV(0, 230, (lpHold >> cc) & 1 ? 230 : 30);
    }
}
// The runner's metrics (simtLoop()): 0 the state (0 empty, 1 recording the take, 2 playing, 3 a layer armed, 4 a layer recording,
// 5 stopped), 1 the layers, 2 the samples recorded (this take), 3 the speed (x 100), 4 the source (0 E1 1 E2 2 output), 5 the window's
// length (ms), 6 the input heard, 7 the turn (x 1000, -1 stopped), 8 the layers sounding (bits)
uint32_t simtLoop(int k) {
    switch (k) {
        case 0: return lpRecState == LPR_TAKE ? 1u : lpRecState == LPR_DUB ? 4u : lpRecState == LPR_ARMED ? 3u : lpPlaying ? 2u : lpN ? 5u : 0u;
        case 1: return (uint32_t)lpN;
        case 2: return lpSamples;
        case 3: return (uint32_t)lroundf(lpRatio() * 100.0f);
        case 4: return lpSrc;
        case 5: return lpN ? (uint32_t)lroundf((lpF1 - lpF0) * lpL[0].frames * 1000.0f / (float)audioSampleRate()) : 0u;
        case 6: return lpMon;
        case 7: return lpPos < 0.0f ? (uint32_t)-1 : (uint32_t)lroundf(lpPos * 1000.0f);
        case 8: { uint32_t m = 0; for (int i = 0; i < LP_LAYERS; i++) if (i == 0 ? lpPlaying : lpOn[i]) m |= 1u << i; return m; }
    }
    return 0;
}
void simtLoopEnc(int e, int n) { lpEnc(e == 0 ? n : 0, e == 1 ? n : 0); }   // (the first board's runner: no encoders)

// UNREACHABLE since 2026-12-02 (not #included): MODE_LOOP became a guitar looper (src/modes/loop.inc). Kept for the final clean-up
// (structure/CLEANUP.md): the bar captured on the clock, its 16 slices, the 16-step slice sequencer.
// MODE_LOOP: a bar of the output (or of the input) captured on the clock, cut into 16 slices played by a 16-step sequencer
// (2026-12-01, the owner: "fais LOOP", after Overtone's LOOP machine; design only, its code is AGPL). The PSRAM has no room for an
// always-recording buffer of seconds (39 KB free on the board), so the take goes to the card as MICRO's do (its 32 KB record ring,
// audioRecSource(1) = the output after the FX and the limiter; /REC/LOOPnnn.wav and its .smp written while it records: playable at once, raised to -1 dBFS at playback), then plays from the card
// on the first sample key (borrowed while in the mode, as MICRO; the pattern plays only here), its 16 slices' starts kept in memory
// (audioKeySliceMarks()).
//
//   F2 / B2 REC   armed: the capture starts at the next bar (the clock playing), or at once (stopped), and lasts one bar (16 steps
//                 at the tempo); again: cancelled
//   F4 / B4       the source: SORTIE (everything heard, the loop included: a capture over it is a resampling) / ENTREE (the input)
//   rows 0-1      the 16 slices: a key plays its slice and picks it
//   rows 2-3      the 16 steps: a step key puts the picked slice there (the same one again: off); a new take: slice N on step N
//   K1 PITCH (+-12)  K2 DUREE (each slice's length, 10..100 %)  K3 SENS (forward / reversed)  K4 NIVEAU

// ==================== LOOP STATE ====================
#define LP_STEPS 16
#define LP_SLICES 16
static uint8_t  lpSlice[LP_STEPS] = {};          // the slice each step plays (1..16), 0: none
static uint8_t  lpSel = 0, lpSrc = 0, lpStepPlayed = 0;
static int8_t   lpSemis = 0;
static float    lpGate = 1.0f, lpLevel = 0.9f;
static bool     lpRev = false, lpArm = false, lpRec = false, lpMarked = false;
static int      lpTake = -1, lpNext = -1;        // the current take's number, the next file's
static File     lpFile;
static uint32_t lpSamples = 0, lpTarget = 0;
static int32_t  lpTakePk = 0;
static SmpLiveWriter lpLive;                     // its .smp written while it records: playable at once (as MICRO's)
static float    lpBoost = 1.0f;                  // its level raised at playback (-1 dBFS)
static uint32_t lpFlashMs[LP_SLICES] = {};
static float    lpAcc[4] = {};

static void lpPath(int n, char* out, size_t sz) { snprintf(out, sz, "/REC/LOOP%03d.wav", n + 1); }
static bool lpReady() { return lpTake >= 0 && !lpRec && audioKeyLoaded(0); }
static void lpPlaySlice(uint8_t s) {
    if (!lpReady() || s >= LP_SLICES) return;
    if (!lpMarked) { audioKeySliceMarks(0, LP_SLICES); lpMarked = true; }
    const float f0 = (float)s / LP_SLICES, f1 = f0 + lpGate / LP_SLICES;
    lpFlashMs[s] = millis();
    audioPlayKeyWin(0, lpLevel, f0, f1, false, lpRev, (float)lpSemis, lpBoost);
}

// ---- the capture ----
static void lpTakeLoaded(int take) {
    lpTake = take; lpMarked = false;
    char p[24]; lpPath(take, p, sizeof p);
    audioLoadKey(p, 0);
    for (int i = 0; i < LP_STEPS; i++) lpSlice[i] = (uint8_t)(i + 1);
}
static void lpRecStart() {
    lpArm = false;
    if (!sdReady) { msgShow("LOOP", "PAS DE CARTE SD"); return; }
    SD.mkdir("/REC");
    char p[24];
    if (lpNext < 0) { lpNext = 0; for (;;) { lpPath(lpNext, p, sizeof p); if (!SD.exists(p)) break; lpNext++; } }
    lpPath(lpNext, p, sizeof p);
    lpFile = SD.open(p, FILE_WRITE);
    if (!lpFile) { msgShow("LOOP", "ECRITURE IMPOSSIBLE"); return; }
    micWavHeader(lpFile, 0);
    lpLive.begin(p);
    audioRecSource(lpSrc == 0 ? 1 : 0);
    if (!audioRecStart()) { lpFile.close(); msgShow("LOOP", "PLUS DE MEMOIRE"); return; }
    lpTarget = (uint32_t)(60.0f / bpmF() / 4.0f * (float)LP_STEPS * 44100.0f);
    lpRec = true; lpSamples = 0; lpTakePk = 0;
    Serial.printf("[LOOP] recording %s, %lu samples\n", p, (unsigned long)lpTarget);
}
static void lpRecStop(bool keep) {
    if (!lpRec) return;
    audioRecStop();
    lpRec = false;
    lpFile.seek(0);
    micWavHeader(lpFile, lpSamples);
    lpFile.close();
    if (!keep || lpSamples < 1000) { lpLive.abort(); msgShow("LOOP", "ANNULE"); return; }
    int32_t pk = lpTakePk;
    if (lpLive.active()) lpLive.finish(44 + lpSamples * 2, &pk);
    const int take = lpNext++;
    Serial.printf("[LOOP] %lu samples recorded (%lu lost), peak %ld\n", (unsigned long)lpSamples, (unsigned long)audioRecLost(), (long)pk);
    lpBoost = pk > 0 ? constrain(29205.0f / (float)pk, 1.0f, 64.0f) : 1.0f;
    lpTakeLoaded(take);
}
static void lpDrain() {   // the ring to the card, up to one bar
    if (!lpRec) return;
    static int16_t buf[512];
    for (int k = 0; k < 16 && lpSamples < lpTarget; k++) {
        int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        if (lpSamples + (uint32_t)n > lpTarget) n = (int)(lpTarget - lpSamples);
        lpFile.write((const uint8_t*)buf, (size_t)n * 2);
        if (lpLive.active()) lpLive.write(buf, n);
        lpSamples += (uint32_t)n;
        for (int i = 0; i < n; i++) { const int32_t a = buf[i] < 0 ? -(int32_t)buf[i] : buf[i]; if (a > lpTakePk) lpTakePk = a; }
    }
    if (lpSamples >= lpTarget) lpRecStop(true);
}

// ==================== LOOP SEQUENCER ====================
static void lpStepTick() {   // the shared step block (loop()), at each new drum2Step
    if (currentMode != MODE_LOOP) return;
    if (drum2Step == 0 && lpArm) lpRecStart();
    lpStepPlayed = drum2Step;
    if (drum2Step < LP_STEPS && lpSlice[drum2Step]) lpPlaySlice((uint8_t)(lpSlice[drum2Step] - 1));
}

// ==================== LOOP HOOKS ====================
static CtrlLabels lpLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "REC", "SOURCE"};
    return {"-", "PITCH", "DUREE", "SENS", "NIVEAU", "PLAY", "FX", "REC", "SOURCE"};
}
static void lpEnter(uint8_t prev) {
    (void)prev;
    audioKeysBorrow();
    audioClearAllKeys();
    if (lpTake >= 0) { const int t = lpTake; uint8_t keep[LP_STEPS]; memcpy(keep, lpSlice, sizeof keep); lpTakeLoaded(t); memcpy(lpSlice, keep, sizeof keep); }
}
static void lpExit(uint8_t next) {
    (void)next;
    if (lpRec) lpRecStop(false);
    lpArm = false;
    audioStopAllSamples();
    audioKeysReturn();
}
static void lpButton(uint8_t btn, bool pressed) {   // the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the source
    if (!pressed) return;
    if (btn == 1) {
        OverlayType old = s_overlay; s_overlay = OVERLAY_NONE; s_overlayCloseAt = 0;
        if (old != OVERLAY_FX) s_overlay = OVERLAY_FX;
    }
    if (btn == 2) {
        if (lpRec) { lpRecStop(false); return; }
        if (lpArm) { lpArm = false; msgShow("REC", "ANNULE"); return; }
        if (drum2Playing) { lpArm = true; msgShow("REC ARME", "AU DEBUT DE LA MESURE"); }
        else lpRecStart();
    }
    if (btn == 3) { lpSrc ^= 1; msgShow("SOURCE", lpSrc ? "ENTREE" : "SORTIE"); }
}
static void lpKey(uint8_t row, uint8_t col, bool pressed) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || !pressed) return;
    const uint8_t c7 = (uint8_t)(KBD_COLS - 1 - col);
    if (row <= 1) {
        const uint8_t s = (uint8_t)(row * 8 + c7);
        lpSel = s;
        lpPlaySlice(s);
        return;
    }
    const uint8_t step = (uint8_t)((row == 3 ? 0 : 8) + c7);
    lpSlice[step] = lpSlice[step] == lpSel + 1 ? 0 : (uint8_t)(lpSel + 1);
}
static void lpFmt(int k, char* o, size_t n, float* norm) {
    switch (k) {
        case 0: snprintf(o, n, "%+d DEMI", lpSemis); *norm = (lpSemis + 12) / 24.0f; break;
        case 1: snprintf(o, n, "%d%%", (int)lroundf(lpGate * 100)); *norm = (lpGate - 0.1f) / 0.9f; break;
        case 2: snprintf(o, n, "%s", lpRev ? "ARRIERE" : "AVANT"); *norm = lpRev ? 1.0f : 0.0f; break;
        default: snprintf(o, n, "%d%%", (int)lroundf(lpLevel * 100)); *norm = lpLevel; break;
    }
}
static bool lpPotLive(int i, char* out, size_t n, float* norm) { if (i < 0 || i > 3) return false; lpFmt(i, out, n, norm); return true; }
static void lpPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    static const char* const kName[4] = {"PITCH", "DUREE", "SENS", "NIVEAU"};
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        auto stepped = [&](float per) { lpAcc[k] += d * per; const int m = (int)lpAcc[k]; lpAcc[k] -= (float)m; return m; };
        switch (k) {
            case 0: lpSemis = (int8_t)constrain(lpSemis + stepped(24.0f), -12, 12); break;
            case 1: lpGate = constrain(lpGate + d, 0.1f, 1.0f); break;
            case 2: { const int m = stepped(4.0f); if (m) lpRev = m > 0; break; }
            default: lpLevel = constrain(lpLevel + d, 0.0f, 1.0f); break;
        }
        char vb[16]; float nm; lpFmt(k, vb, sizeof vb, &nm);
        potPopupShow(kName[k], vb);
    }
}
static void lpTick() {
    lpDrain();
}
static void lpDraw(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "LOOP %s %d  %s", drum2Playing ? "[>]" : "[ ]", bpm, lpSrc ? "ENTREE" : "SORTIE");
    oled.drawStr(0, 7, buf);
    oled.drawHLine(0, 9, 128);
    drawBtnRow(MODE_LOOP, 17);
    for (int half = 0; half < 2; half++) {        // the 16 steps: each its slice's number
        const int cy = 18 + half * 15;
        oled.setFont(u8g2_font_4x6_tf);
        for (int sc = 0; sc < 8; sc++) {
            const uint8_t step = (uint8_t)(half * 8 + sc);
            const int cx = sc * 16;
            const bool cur = drum2Playing && step == lpStepPlayed;
            const uint8_t sl = lpSlice[step];
            if (cur) { oled.drawBox(cx, cy, 15, 13); oled.setDrawColor(0); }
            else oled.drawFrame(cx, cy, 15, 13);
            if (sl) { char t[4]; snprintf(t, sizeof t, "%d", sl); oled.drawStr(cx + 8 - oled.getStrWidth(t) / 2, cy + 9, t); }
            if (sl == lpSel + 1 && !cur) oled.drawHLine(cx + 2, cy + 11, 11);
            oled.setDrawColor(1);
        }
    }
    oled.drawHLine(0, 47, 128);
    // the take's waveform, its 16 slices, the picked one framed
    uint8_t wv[128];
    const bool have = lpReady() && audioKeyViewWave(0, 0.0f, 1.0f, wv);
    if (have) for (int x = 0; x < 128; x++) { const int h = (int)fminf(13.0f, wv[x] * 13.0f * lpBoost / 255.0f); oled.drawVLine(x, 63 - h, h * 2 + 1); }
    else {
        oled.setFont(u8g2_font_5x7_tf);
        const char* t = lpRec ? "ENREGISTREMENT..." : lpArm ? "ARME: DEBUT DE MESURE" : (lpTake >= 0 && !audioKeyLoaded(0)) ? "PREPARATION..." : "F2 / B2: CAPTURER";
        oled.drawStr(64 - oled.getStrWidth(t) / 2, 66, t);
    }
    for (int s = 1; s < LP_SLICES; s++) for (int y = 49; y < 78; y += 3) oled.drawPixel(s * 8, y);
    oled.drawFrame(lpSel * 8, 48, 9, 31);
    if (lpRec && lpTarget) oled.drawBox(0, 79, (int)(128.0f * lpSamples / lpTarget), 2);
    oled.setFont(u8g2_font_5x7_tf);
    for (int k = 0; k < 4; k++) {
        static const char* const kName[4] = {"PITCH", "DUREE", "SENS", "NIVEAU"};
        char v[12]; float nm; lpFmt(k, v, sizeof v, &nm);
        snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), kName[k], v);
        oled.drawStr(0, 90 + k * 8, buf);
    }
    oled.setFont(u8g2_font_4x6_tf);
    if (lpRec || lpArm) { oled.drawRBox(0, 116, 22, 8, 2); oled.setDrawColor(0); oled.drawStr(3, 122, "REC"); oled.setDrawColor(1); }
    if (lpTake >= 0) { snprintf(buf, bufN, "LOOP%03d", lpTake + 1); oled.drawStr(96, 122, buf); }
    colRect(0, 18, 128, 29, GC_LIME);
    if (drum2Playing && lpStepPlayed < 16) colRect((lpStepPlayed & 7) * 16, 18 + (lpStepPlayed >> 3) * 15, 15, 14, GC_WHITE);
    colRect(0, 48, 128, 32, GC_GREEN);
    for (int k = 0; k < 4; k++) colRect(0, 80 + k * 8 + 2, 128, 8, GC_POT(k));
    if (lpRec || lpArm) colRect(0, 112, 24, 16, GC_RED);
}
static void lpLeds() {
    const unsigned long now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int gr = KBD_ROWS - 1 - r, gc = KBD_COLS - 1 - c, idx = gr * KBD_COLS + gc;
        if (idx < 0 || idx >= NUM_LEDS + 4) continue;
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        const uint8_t col7 = (uint8_t)(KBD_COLS - 1 - c);
        if (r >= 2) {
            const uint8_t step = (uint8_t)((r == 3 ? 0 : 8) + col7), sl = lpSlice[step];
            const bool cur = drum2Playing && step == lpStepPlayed;
            if (keyState[r][c])        leds[li] = CHSV(96, 200, 255);
            else if (cur && sl)        leds[li] = CHSV(0, 0, 255);
            else if (cur)              leds[li] = CHSV(96, 255, 80);
            else if (sl == lpSel + 1)  leds[li] = CHSV(96, 240, 200);
            else if (sl)               leds[li] = CHSV((uint8_t)((sl - 1) * 16), 240, 90);
            else                       leds[li] = CHSV(96, 220, 10);
        } else {
            const uint8_t s = (uint8_t)(r == 1 ? 8 + col7 : col7), hue = (uint8_t)(s * 16);
            if (lpRec)                                          leds[li] = CHSV(0, 255, (now / 120) & 1 ? 160 : 30);
            else if (keyState[r][c] || now - lpFlashMs[s] < 80) leds[li] = CHSV(hue, 180, 255);
            else if (s == lpSel)                                leds[li] = CHSV(hue, 200, 120);
            else                                                leds[li] = CHSV(hue, 220, lpReady() ? 40 : 8);
        }
    }
}
// The runner's metrics (simtLoop()): 0 the state (0 idle, 1 armed, 2 recording, 3 preparing, 4 ready), 1 the take (1-based, 0 none),
// 2 the steps with a slice, 3 the picked slice (1-based), 4 the source (0 SORTIE 1 ENTREE), 5 the samples recorded.
uint32_t simtLoop(int k) {
    switch (k) {
        case 0: return lpRec ? 2u : lpArm ? 1u : lpReady() ? 4u : lpTake >= 0 ? 3u : 0u;
        case 1: return (uint32_t)(lpTake + 1);
        case 2: { uint32_t n = 0; for (int s = 0; s < LP_STEPS; s++) n += lpSlice[s] != 0; return n; }
        case 3: return lpSel + 1u;
        case 4: return lpSrc;
        case 5: return lpSamples;
    }
    return 0;
}

// MODE_DJ: two decks, A and B, to mix two sounds and make transitions (2026-12-01, the owner: "le but de ce mode DJ est de mixer deux sons
// ensemble, ainsi que de faire des transitions [...] deux pistes, une piste A et B, pilotées par les potentiomètres A et B"). The sound is
// audio_engine.cpp's DJ decks (deck A on pad 57, B on 58: each its track, speed, direction, loop, level and DJ filter: audioDJ*(..., deck)).
// It replaces the one-deck MODE_DJ of main.cpp, whose code stays (kDjOld, structure/CLEANUP.md).
//
// The controls (2026-12-02, the owner: "un simple F dédié [...] F1 : play / pause, F2 : FX, F3 : file select, et F4 : rec [...] ce qui
// laisse de la place sur le clavier principal pour les autres fonctionnalités de DJ"; "un zoom et un défilement dynamique"; "une pseudo
// détection des tempo / bpm affin de plus facilement sync les 2 morceaux"; "les encodeurs A et B servent à défiler les 2 pistes"):
//   encoder A / B   turned: scrolls deck A / B (a beat of its tempo a detent, a bar turned fast); pushed: A / B plays / pauses
//                   (the joystick's click does not work on the board; the menu: PLAY held)
//   joystick        left / right: the crossfader (moves while held); up / down: the waveforms' zoom (2 .. 32 s shown)
//   K1 K2 / K3 K4   the speed of A / B, the DJ filter of A / B (low-pass left of the centre, high-pass right)
//   B1 B2 B3        the picked deck's playing: B1 LOOP (off, a beat, a bar), B2 REVERSE, B3 STUTTER (an eighth looped)
//   F1 / PLAY       the picked deck plays / pauses; F2 FX; F3 the files (again: back); F4 REC (the mix: /REC/MIXnnn.wav)
//   the 4 x 4       row 1 PLAY A, PLAY B, SYNC A (A's tempo and beat onto B's), SYNC B; row 2 the cues (A1 A2 B1 B2: a tap jumps there,
//                   or sets it; held 600 ms: cleared); row 3 deck A picked, deck B picked, A to its start, B to its start; row 4 held:
//                   A cut, B cut, the crossfader at A, at B
//   FICHIERS (F3)   encoder B turned: the cursor (A turned: a page); A / B pushed: a folder opened, a file loaded into deck A / B (back to
//                   the decks); the joystick: up / down the cursor, left the parent folder, right into a folder
// The tempo: detected from the track's block peaks once it is loaded (djDetect(): the onsets' autocorrelation, a comb over 8 beats,
// 86-172 BPM, then the first beat's phase), shown as played (x the speed); SYNC sets the speed and jumps to the same place in the beat.

// ==================== DJ STATE ====================
static float   s_djVol[2] = {0.8f, 0.8f}, s_djSpeed[2] = {1.0f, 1.0f}, s_djFilt[2] = {0.0f, 0.0f}, s_djXf = 0.5f;
static bool    s_djBrowse = false;              // the FICHIERS view (F3)
static bool    s_djRecLine = false;             // its cursor on "ENREGISTRER L'ENTREE", above the first entry (HWV2, src/modes/inrec.inc)
bool irStart(uint8_t deck);
static void djBrMove(int d) {                    // the list's cursor, the input's line above its first entry
    if (!d) return;
#ifdef GRVEP_HWV2
    if (s_djRecLine) { if (d > 0 && s_djBrN) { s_djRecLine = false; s_djBrCur = 0; djBrowseMove(d - 1); } return; }
    if (d < 0 && s_djBrCur + d < 0) { s_djRecLine = true; s_djBrCur = 0; s_djBrTop = 0; return; }
#endif
    djBrowseMove(d);
}
static const float kDjZoomSec[5] = {2.0f, 4.0f, 8.0f, 16.0f, 32.0f};   // the waveforms' width
static float   s_djBpm[2] = {0.0f, 0.0f}, s_djBeat[2] = {0.0f, 0.0f}, s_djPhase[2] = {0.0f, 0.0f};   // detected BPM, a beat and the first
static uint32_t s_djBpmGen[2] = {0xFFFFFFFFu, 0xFFFFFFFFu};                                         // beat in frames; the load analysed
static uint8_t s_djZoom = 2, s_djSel = 0, s_djLoop[2] = {0, 0};   // loop: 0 off, 1 a beat, 2 a bar
static bool    s_djRev[2] = {false, false}, s_djStut[2] = {false, false};
static char    s_djName[2][40] = {"", ""}, s_djDir[2][96] = {"/", "/"};
static int32_t s_djCue[2][2] = {{-1, -1}, {-1, -1}};   // frames, -1 none
static uint8_t s_djCut = 0;                      // row 4 held: bit 0 A cut, 1 B cut, 2 XF at A, 3 XF at B
static uint32_t s_djCueDownMs[4] = {};
// (the browser: src/modes/browser.inc)
// recording the mix (as LOOP's capture: the output after the FX and the limiter)
static bool    s_djHw = false;                  // this frame paints its waveforms on the colour canvas (HWV2)
static bool    s_djRec = false;
PSRAM_TABLE(s_djRecW, RecWav);   // (PSRAM: ~420 bytes each)
#define s_djRecW PSRAM_TAB(s_djRecW)
//   // the mix's WAV (PARAM's format, 2026-12-25)
static uint32_t s_djRecN = 0, s_djRecMs = 0;

static void djApply(int d) {   // the deck's level (its volume x the crossfader, full at the centre) and filter, at once
    const int8_t xfHold = (s_djCut & 4) ? 0 : (s_djCut & 8) ? 1 : -1;
    const float xf = xfHold >= 0 ? (float)xfHold : s_djXf;
    const float xg = d == 0 ? fminf(1.0f, 2.0f * (1.0f - xf)) : fminf(1.0f, 2.0f * xf);
    const bool cut = (s_djCut >> d) & 1;
    audioDJSetGain(cut ? 0.0f : s_djVol[d] * xg, d);
    audioDJSetFilter(s_djFilt[d], d);
}
static void djApplyAll() { djApply(0); djApply(1); }

static void djLoad(int d) {                       // the file under the cursor into deck d (a folder: opened)
    char p[96];
    if (!djEntryPath(p, sizeof p)) return;
    if (!strcmp(s_djBr[s_djBrCur], "..")) { djBrowseUp(); return; }
    if (s_djBrDir[s_djBrCur]) { djBrowse(p); return; }
    audioLoadDJTrack(p, d);
    snprintf(s_djName[d], sizeof s_djName[d], "%s", s_djBr[s_djBrCur]);
    snprintf(s_djDir[d], sizeof s_djDir[d], "%s", s_djPath);
    s_djCue[d][0] = s_djCue[d][1] = -1;
    s_djLoop[d] = 0; s_djStut[d] = false;
    s_djSel = (uint8_t)d;
    s_djBrowse = false;                           // back to the decks
    s_djBpm[d] = 0.0f;
    audioDJSetSpeed(s_djSpeed[d], d);
    audioDJSetReverse(s_djRev[d], d);
    djApply(d);
    char b[24]; snprintf(b, sizeof b, "PLATINE %c", 'A' + d);
    msgShow(b, "CHARGEMENT");
}

// ---- the decks' playing ----
static void djPlayToggle(int d) {
    if (!audioDJIsLoaded(d)) { msgShow(d ? "PLATINE B" : "PLATINE A", "VIDE"); return; }
    audioDJPlayPause(!audioDJIsPlaying(d), d);
    djApply(d);
}
static void djLoopSet(int d) {
    if (s_djStut[d]) s_djStut[d] = false;
    s_djLoop[d] = (uint8_t)((s_djLoop[d] + 1) % 3);
    audioDJLoop(s_djLoop[d] == 1 ? 1.0f : s_djLoop[d] == 2 ? 4.0f : 0.0f, bpmF(), d);
    msgShow("BOUCLE", s_djLoop[d] == 1 ? "1 TEMPS" : s_djLoop[d] == 2 ? "1 MESURE" : "OFF");
}
static void djStutter(int d) {
    s_djStut[d] = !s_djStut[d];
    s_djLoop[d] = 0;
    audioDJLoop(s_djStut[d] ? 0.5f : 0.0f, bpmF(), d);
    msgShow("BEGAIE", s_djStut[d] ? "1/8" : "OFF");
}
static void djCue(int d, int k, bool longPress) {
    if (longPress) { s_djCue[d][k] = -1; msgShow("CUE", "EFFACE"); return; }
    if (!audioDJIsLoaded(d)) return;
    if (s_djCue[d][k] < 0) { s_djCue[d][k] = (int32_t)audioDJPosFrames(d); msgShow("CUE", "POSE"); return; }
    const float len = audioDJGetLengthSeconds(d) * (float)audioDJRate(d);
    if (len > 1.0f) audioDJSeek((float)s_djCue[d][k] / len, d);
    s_djLoop[d] = 0; s_djStut[d] = false;
}
// ---- the mix to the card ----
static void djRecDrain();
static void djRecToggle() {
    if (s_djRec) {
        audioRecStop();
        djRecDrain();
        s_djRec = false;
        if (!s_djRecW.finish()) { s_djRecW.remove(); msgShow("CARTE", "ECRITURE PERDUE"); return; }
        char b[24]; snprintf(b, sizeof b, "%.6s %lus", recBase(s_djRecW.path()), (unsigned long)(s_djRecN / audioSampleRate()));
        msgShow("ENREGISTRE", b);
        return;
    }
    if (!sdReady) { msgShow("REC", "PAS DE CARTE SD"); return; }
    char p[48]; recNewPath("MIX", p, sizeof p);   // (the open project's folder, else /REC)
    if (!recWavOpen(s_djRecW, p, false)) { s_djRecW.abort(); msgShow("REC", "ECRITURE IMPOSSIBLE"); return; }
    audioRecSource(1);
    if (!audioRecStart(s_djRecW.channels())) { s_djRecW.abort(); msgShow("REC", "PLUS DE MEMOIRE"); return; }
    s_djRec = true; s_djRecN = 0; s_djRecMs = millis();
    msgShow("REC", "LE MIX");
}
static bool djRecording() { return s_djRec; }
static void djRecDrain() {
    if (!s_djRec) return;
    int16_t* const buf = g_ioScratch;   // (512 frames: 1024 samples in stereo)
    for (int k = 0; k < 16; k++) {
        const int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        s_djRecW.write(buf, n);
        s_djRecN += (uint32_t)n;
    }
}

// ---- the tempo ----
static void djDetect(int d) {   // from the block peaks (2048 frames each, ~46 ms): the onsets' autocorrelation, the best comb of 8 beats
    s_djBpm[d] = 0.0f;
    uint32_t n = 0, fpp = 0;
    const uint8_t* pk = audioDJPeaks(&n, &fpp, d);
    const float rate = (float)audioDJRate(d);
    if (!pk || n < 64 || rate < 1000.0f) return;
    static float* o = nullptr;                    // the onsets (PSRAM), the first ~3 minutes
    constexpr uint32_t kMaxN = 4096, kMaxLag = 400;
    if (!o && !(o = (float*)smpBigAlloc(kMaxN * sizeof(float)))) return;
    if (n > kMaxN) n = kMaxN;
    float mean = 0.0f;
    o[0] = 0.0f;
    for (uint32_t i = 1; i < n; i++) { const int dlt = (int)pk[i] - (int)pk[i - 1]; o[i] = dlt > 0 ? (float)dlt : 0.0f; mean += o[i]; }
    mean /= (float)n;
    for (uint32_t i = 0; i < n; i++) o[i] -= mean;
    static float* r = nullptr;   // (PSRAM: 1.6 KB, 2026-12-04)
    if (!r && !(r = (float*)smpBigAlloc((kMaxLag + 2) * sizeof(float)))) return;
    const uint32_t maxLag = n / 2 < kMaxLag ? n / 2 : kMaxLag;
    for (uint32_t L = 0; L <= maxLag + 1 && L < kMaxLag + 2; L++) {
        float acc = 0.0f;
        for (uint32_t i = L; i < n; i++) acc += o[i] * o[i - L];
        r[L] = acc;
    }
    auto at = [&](float L) { const uint32_t i = (uint32_t)L; if (i + 1 > maxLag) return 0.0f; const float t = L - (float)i; return r[i] * (1.0f - t) + r[i + 1] * t; };
    const float bps = rate / (float)fpp;          // blocks a second
    float best = -1e30f, bestBpm = 0.0f;
    for (float bpm = 86.0f; bpm < 172.0f; bpm += 0.05f) {
        const float P = 60.0f * bps / bpm;
        float sc = 0.0f; int k = 0;
        for (int m = 1; m <= 8 && m * P < (float)maxLag; m++, k++) sc += at(m * P);
        if (k < 2) continue;
        sc /= (float)k;
        if (sc > best) { best = sc; bestBpm = bpm; }
    }
    if (bestBpm <= 0.0f || best <= 0.0f) return;
    const float P = 60.0f * bps / bestBpm;
    float bestPh = 0.0f, bestS = -1e30f;          // the first beat: the phase whose comb catches the most onsets
    for (float ph = 0.0f; ph < P; ph += 0.25f) {
        float sc = 0.0f;
        for (float x = ph; x < (float)n - 1; x += P) { const uint32_t i = (uint32_t)x; const float t = x - (float)i; sc += o[i] * (1.0f - t) + o[i + 1] * t; }
        if (sc > bestS) { bestS = sc; bestPh = ph; }
    }
    s_djBpm[d] = bestBpm;
    s_djBeat[d] = P * (float)fpp;
    s_djPhase[d] = bestPh * (float)fpp;
}
static float djBpmNow(int d) { return s_djBpm[d] * s_djSpeed[d]; }   // as played
static void djSync(int d) {                       // deck d's tempo and beat onto the other's
    const int o = d ^ 1;
    if (!audioDJIsLoaded(d) || !audioDJIsLoaded(o)) { msgShow("SYNC", "2 MORCEAUX"); return; }
    if (s_djBpm[d] <= 0.0f || s_djBpm[o] <= 0.0f) { msgShow("SYNC", "TEMPO INCONNU"); return; }
    float target = djBpmNow(o);
    float sp = target / s_djBpm[d];
    while (sp > 1.41f) sp *= 0.5f;                // the nearest octave: half / double time
    while (sp < 0.71f) sp *= 2.0f;
    s_djSpeed[d] = constrain(sp, 0.25f, 2.0f);
    audioDJSetSpeed(s_djSpeed[d], d);
    // the same place in the beat: the other's fraction of its beat, at deck d's nearest beat
    const float po = (float)audioDJPosFrames(o), pd = (float)audioDJPosFrames(d);
    float fo = (po - s_djPhase[o]) / s_djBeat[o]; fo -= floorf(fo);
    const float kd = floorf((pd - s_djPhase[d]) / s_djBeat[d] + 0.5f);
    const float nd = s_djPhase[d] + (kd + fo) * s_djBeat[d];
    const float len = audioDJGetLengthSeconds(d) * (float)audioDJRate(d);
    if (len > 1.0f && nd >= 0.0f && nd < len) audioDJSeek(nd / len, d);
    char v[24]; snprintf(v, sizeof v, "%c %.1f BPM", 'A' + d, djBpmNow(d));
    msgShow("SYNC", v);
}
static void djScroll(int d, int det) {            // an encoder: the deck's playhead, a beat a detent (a bar turned fast; 2026-12-02, the
    static uint32_t last[2] = {};                  // owner: "un tic corresponde à un déplacement de 1 BPM, de manière à garder les 2 extraits
    if (!audioDJIsLoaded(d) || !det) return;       // synchro": whole beats keep the two in phase), of its own tempo, else the clock's
    const uint32_t now = millis();
    const float k = (abs(det) > 1 || now - last[d] < 40) ? 4.0f : 1.0f; last[d] = now;
    const float rate = (float)audioDJRate(d), len = audioDJGetLengthSeconds(d) * rate;
    if (len < 1.0f) return;
    const float beat = s_djBpm[d] > 0.0f ? s_djBeat[d] : 60.0f / bpmF() * rate;
    const float pos = constrain((float)audioDJPosFrames(d) + beat * (float)det * k, 0.0f, len - 1.0f);
    audioDJSeek(pos / len, d);
}

// ==================== DJ HOOKS ====================
static CtrlLabels djLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PLAY", "FX", "FICH", "REC"};
    return {"-", "VIT A", "VIT B", "FILT A", "FILT B", "PLAY", "FX", "FICH", "REC"};
}
static void djEnter(uint8_t prev) {
    (void)prev;
    djBrowsing = false;                           // (the old one-deck DJ's browser flag: its code paths stay off)
    if (!s_djBrN) djBrowse(s_djDir[s_djSel]);
    djApplyAll();
}
static void djExit(uint8_t next) { (void)next; s_djCut = 0; djApplyAll(); }   // (the decks keep playing in the background)
static void djPlay() { djPlayToggle(s_djSel); }   // F1 / PLAY
static void djButton(uint8_t btn, bool pressed) { // (F2 is the FX: fxTriggerBtn())
    if (!pressed) return;
    if (btn == 2) { s_djBrowse = !s_djBrowse; if (s_djBrowse) {
        static uint32_t seen = 0; char pd[40];
        if (prjBrowseSeed(seen, pd, sizeof pd)) djBrowseFirst(pd);   // (a project opened since: its folder)
        else if (!s_djBrN) djBrowse(s_djDir[s_djSel]); } }   // F3: the files
    if (btn == 3) djRecToggle();                  // F4
}
static bool djModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3: the picked deck's playing
    const int d = s_djSel;
    if (i == 0) { if (act) djLoopSet(d); snprintf(lbl, n, "%s", s_djLoop[d] == 1 ? "LOOP 1T" : s_djLoop[d] == 2 ? "LOOP 1M" : "LOOP"); return true; }
    if (i == 1) {
        if (act) { s_djRev[d] = !s_djRev[d]; audioDJSetReverse(s_djRev[d], d); }
        snprintf(lbl, n, "%s", s_djRev[d] ? "REV ON" : "REVERSE"); return true;
    }
    if (i == 2) { if (act) djStutter(d); snprintf(lbl, n, "%s", s_djStut[d] ? "STUT ON" : "STUTTER"); return true; }
    return false;
}
static void djKey(uint8_t row, uint8_t col, bool pressed) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int r = KBD_NOTE_ROWS - 1 - row, c = KBD_COLS - 1 - col;   // the 4 x 4 from its top-left key
    if (r == 3) {                                  // held: A cut, B cut, the crossfader at A, at B
        const uint8_t b = (uint8_t)(1 << c);
        s_djCut = pressed ? (s_djCut | b) : (s_djCut & ~b);
        djApplyAll();
        return;
    }
    if (r == 1) {                                  // the cues: a tap jumps / sets, held 600 ms clears
        if (pressed) { s_djCueDownMs[c] = millis(); return; }
        djCue(c >> 1, c & 1, millis() - s_djCueDownMs[c] >= 600);
        return;
    }
    if (!pressed) return;
    if (r == 0) { if (c < 2) { djPlayToggle(c); s_djSel = (uint8_t)c; } else djSync(c - 2); }
    else if (c < 2) { s_djSel = (uint8_t)c; msgShow("PLATINE", c ? "B" : "A"); }
    else if (audioDJIsLoaded(c - 2)) audioDJSeek(0.0f, c - 2);
}
static void djEnc(int ea, int eb) {   // HWV2's encoders (hwv2PotsToAccum()): scroll deck A / B, or the files
    if (s_djBrowse) { if (eb) djBrMove(eb); if (ea) djBrMove(ea * 6); return; }
    djScroll(0, ea); djScroll(1, eb);
}
static void djPush(int d) {                        // encoder A's (0) / B's (1) push
    if (s_djBrowse && s_djRecLine) { s_djRecLine = false; irStart((uint8_t)d); return; }   // the input recorded, then into deck A / B
    if (s_djBrowse) { djLoad(d); return; }         // the files: a folder opened, a file into deck A / B
    djPlayToggle(d);
}
static bool djPotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3) return false;
    const int d = i & 1;
    if (i < 2) { snprintf(out, n, "%+.1f%%", (s_djSpeed[d] - 1.0f) * 100.0f); *norm = (s_djSpeed[d] - 0.25f) / 1.75f; }
    else { snprintf(out, n, "%s", s_djFilt[d] < -0.04f ? "LP" : s_djFilt[d] > 0.04f ? "HP" : "OFF"); *norm = (s_djFilt[d] + 1.0f) * 0.5f; }
    return true;
}
static void djPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    for (int k = 0; k < 4; k++) {
        const float dlt = pots[3 + k].rawDelta;
        if (fabsf(dlt) < 0.0005f) continue;
        const int d = k & 1;
        if (k < 2) { s_djSpeed[d] = constrain(s_djSpeed[d] + dlt * 0.5f, 0.25f, 2.0f); audioDJSetSpeed(s_djSpeed[d], d); }
        else { s_djFilt[d] = constrain(s_djFilt[d] + dlt * 2.0f, -1.0f, 1.0f); djApply(d); }
        char v[24]; float nm; djPotLive(k, v, sizeof v, &nm);
        if (k < 2 && s_djBpm[d] > 0.0f) { const size_t l = strlen(v); snprintf(v + l, sizeof v - l, " %.1f", djBpmNow(d)); }
        static const char* const kN[4] = {"VITESSE A", "VITESSE B", "FILTRE A", "FILTRE B"};
        potPopupShow(kN[k], v);
    }
#ifndef GRVEP_HWV2
    if (fabsf(pots[1].rawDelta) > 0.0005f) {   // (the first board has no encoders: P2 scrolls the picked deck)
        static float acc = 0.0f;
        acc += pots[1].rawDelta * 25.0f;
        const int m = (int)acc; acc -= (float)m;
        if (m) djEnc(s_djSel == 0 ? m : 0, s_djSel == 1 ? m : 0);
    }
#endif
}
static void djTick() {
    static uint32_t nextX = 0, nextY = 0, lastMs = 0;
    const uint32_t now = millis();
    const float dt = lastMs ? (float)(now - lastMs) * 0.001f : 0.0f; lastMs = now;
    const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
    const int dx = jx > 0.6f ? 1 : jx < -0.6f ? -1 : 0, dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0;
    if (s_djBrowse) {                             // the files: Y the cursor, X left the parent folder, right into a folder
        if (!dx) nextX = 0;
        else if (!nextX) { if (dx < 0) djBrowseUp(); else djOpen(); nextX = now; }
        if (!dy) nextY = 0;
        else if (!nextY || (int32_t)(now - nextY) >= 0) { djBrMove(dy); nextY = now + (nextY ? 90 : 350); }
    } else {
        if (fabsf(jx) > 0.2f && dt > 0.0f && dt < 0.2f) {   // the crossfader: moves while held (a second end to end at full tilt)
            s_djXf = constrain(s_djXf + (jx - (jx > 0 ? 0.2f : -0.2f)) / 0.8f * dt, 0.0f, 1.0f);
            djApplyAll();
        }
        if (!dy) nextY = 0;                       // the zoom (Y down: wider)
        else if (!nextY || (int32_t)(now - nextY) >= 0) {
            s_djZoom = (uint8_t)constrain((int)s_djZoom + dy, 0, 4);
            char v[12]; snprintf(v, sizeof v, "%d s", (int)kDjZoomSec[s_djZoom]);
            msgShow("ZOOM", v);
            nextY = now + (nextY ? 300 : 400);
        }
    }
    for (int d = 0; d < 2; d++) {                 // a new track loaded: its tempo
        const uint32_t g = audioDJGetLoadGen(d);
        static bool waiting[2] = {false, false};  // loaded without its peaks yet (an old cache: the loader reads them)
        if (audioDJIsLoaded(d) && g != s_djBpmGen[d]) { s_djBpmGen[d] = g; djDetect(d); waiting[d] = s_djBpm[d] <= 0.0f; }
        else if (waiting[d]) {
            uint32_t n, fpp;
            if (audioDJPeaks(&n, &fpp, d)) { djDetect(d); waiting[d] = false; }
        }
    }
    djRecDrain();
}
static void djDeckDraw(int d, int y, char* buf, size_t bufN) {   // 40 px: the name and tempo, a 24 px scrolling waveform, the settings
    const bool sel = d == s_djSel;
    oled.setFont(u8g2_font_5x7_tf);
    if (sel) { oled.drawBox(0, y, 9, 8); oled.setDrawColor(0); } else oled.drawFrame(0, y, 9, 8);
    oled.drawStr(2, y + 7, d ? "B" : "A"); oled.setDrawColor(1);
    const bool play = audioDJIsPlaying(d);
    if (play) oled.drawTriangle(12, y + 1, 12, y + 7, 16, y + 4); else { oled.drawBox(12, y + 1, 2, 6); oled.drawBox(15, y + 1, 2, 6); }
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "%.16s", s_djName[d][0] ? s_djName[d] : "(VIDE)");
    oled.drawStr(20, y + 6, buf);
    if (s_djBpm[d] > 0.0f) { snprintf(buf, bufN, "%.1f", djBpmNow(d)); oled.drawStr(127 - oled.getStrWidth(buf), y + 6, buf); }
    // the waveform, centred on the playhead, kDjZoomSec[] wide, in colour (wavePaint()); the bars as dotted lines behind it, the beats
    // as ticks under it, the cues (yellow), the playhead (white)
    const int wy = y + 8, wh = 24, mid = wy + wh / 2;
    uint8_t wv[128];
    const float rate = (float)audioDJRate(d);
    if (audioDJIsLoaded(d) && rate > 0.0f) {
        const float pos = (float)audioDJPosFrames(d), half = kDjZoomSec[s_djZoom] * rate * 0.5f;
        const int32_t a = (int32_t)(pos - half), b = (int32_t)(pos + half);
        const float fpx = (float)(b - a) / 128.0f;
        const bool beats = s_djBpm[d] > 0.0f && s_djBeat[d] / fpx >= 3.0f;
        float k0 = beats ? ceilf(((float)a - s_djPhase[d]) / s_djBeat[d]) : 0.0f;
        if (beats && s_djHw) for (float k = k0; ; k += 1.0f) {   // the bars behind
            const float fx = s_djPhase[d] + k * s_djBeat[d];
            if (fx >= (float)b) break;
            const int x = (int)((fx - (float)a) / fpx);
            if ((long)k % 4 == 0 && x >= 0 && x < 128) waveMark(true, x, wy, wh, GC_DARK, true);
        }
        if (audioDJViewWave(a, b, wv, 128, d)) wavePaint(s_djHw, 0, wy, 128, wh, wv, 64, d ? GC_CYAN : GC_ORANGE, false);
        if (beats) for (float k = k0; ; k += 1.0f) {             // the beats (every 4th longer: the bars, from the first beat)
            const float fx = s_djPhase[d] + k * s_djBeat[d];
            if (fx >= (float)b) break;
            const int x = (int)((fx - (float)a) / fpx);
            const bool bar = (long)k % 4 == 0;
            if (x >= 0 && x < 128) waveMark(s_djHw, x, wy + wh - (bar ? 4 : 2), bar ? 4 : 2, bar ? GC_WHITE : GC_GREY);
        }
        for (int k = 0; k < 2; k++) if (s_djCue[d][k] >= 0) {
            const int x = (int)(((float)s_djCue[d][k] - (float)a) / fpx);
            if (x < 2 || x >= 126) continue;
            if (s_djHw) { waveMark(true, x, wy, wh, GC_YELLOW, true); for (int j = 0; j < 3; j++) for (int i = -2 + j; i <= 2 - j; i++) colBgPx(x + i, wy + j, GC_YELLOW); }
            else oled.drawTriangle(x - 2, wy, x + 2, wy, x, wy + 3);
        }
        if (s_djHw) {                                          // the playhead: a white line, a notch above and below
            waveMark(true, 64, wy, wh, GC_WHITE);
            colBgPx(63, wy, GC_WHITE); colBgPx(65, wy, GC_WHITE); colBgPx(63, wy + wh - 1, GC_WHITE); colBgPx(65, wy + wh - 1, GC_WHITE);
        } else { oled.setDrawColor(2); oled.drawVLine(64, wy, wh); oled.setDrawColor(1); }
    } else if (s_djName[d][0]) {
        snprintf(buf, bufN, audioDJLoadError(d) ? "ERREUR DE LECTURE" : "CHARGEMENT... %.1fs", audioDJGetDecodedFrames(d) / 20000.0f);
        oled.drawStr(4, mid + 3, buf);
    } else { snprintf(buf, bufN, "F3 : CHARGER %c", 'A' + d); oled.drawStr(4, mid + 3, buf); }
    // the settings: the time, the speed, the filter, the loop
    const float lenS = audioDJGetLengthSeconds(d), posS = audioDJGetPosFrac(d) * lenS;
    snprintf(buf, bufN, "%d:%02d/%d:%02d %+.1f%% %s%s%s", (int)posS / 60, (int)posS % 60, (int)lenS / 60, (int)lenS % 60,
             (s_djSpeed[d] - 1.0f) * 100.0f, s_djFilt[d] < -0.04f ? "LP " : s_djFilt[d] > 0.04f ? "HP " : "",
             s_djLoop[d] ? (s_djLoop[d] == 1 ? "L1T " : "L1M ") : s_djStut[d] ? "STU " : "", s_djRev[d] ? "REV" : "");
    oled.drawStr(0, y + 38, buf);
    colRect(0, y, 128, 8, d ? GC_CYAN : GC_ORANGE);
    colRect(0, wy, 128, 24, d ? GC_CYAN : GC_ORANGE);
    colRect(0, y + 32, 128, 8, GC_WHITE);
}
static void djDrawBrowser(char* buf, size_t bufN) {   // FICHIERS: the folder, 12 entries
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 7, "FICHIERS");
    colRect(0, 0, 128, 8, GC_GREEN);
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "%.31s", s_djPath);
    oled.drawStr(0, 15, buf);
    colRect(0, 8, 128, 8, GC_GREY);
#ifdef GRVEP_HWV2
    {   // the input's line, then 11 entries
        if (s_djRecLine) { oled.drawBox(0, 16, 128, 8); oled.setDrawColor(0); }
        oled.drawStr(1, 22, "* ENREGISTRER L'ENTREE");
        oled.setDrawColor(1);
        colRect(0, 16, 128, 8, GC_RED);
    }
    const int rows = 11, y0 = 31;
#else
    const int rows = 12, y0 = 23;
#endif
    int top = s_djBrTop;
    if (s_djBrCur >= top + rows) top = s_djBrCur - rows + 1;
    for (int i = 0; i < rows; i++) {
        const int e = top + i;
        if (e >= s_djBrN) break;
        const int y = y0 + i * 8;
        if (e == s_djBrCur && !s_djRecLine) { oled.drawBox(0, y - 7, 128, 8); oled.setDrawColor(0); }
        snprintf(buf, bufN, s_djBrDir[e] ? "[%.28s]" : " %.29s", s_djBr[e]);
        oled.drawStr(1, y - 1, buf);
        oled.setDrawColor(1);
    }
    if (!s_djBrN) oled.drawStr(0, 38, sdReady ? "(DOSSIER VIDE)" : "(PAS DE CARTE SD)");
    colRect(0, y0 - 7, 128, rows * 8, GC_WHITE);
    oled.drawStr(0, 119, "ENC B: LISTE  POUSSOIR: A / B");
    oled.drawStr(0, 127, "JOY < PARENT > OUVRIR  F3 RETOUR");
    colRect(0, 112, 128, 16, GC_GREY);
}
static void djDraw(char* buf, size_t bufN) {
    if (s_djBrowse) { djDrawBrowser(buf, bufN); return; }
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 10); oled.setDrawColor(1);   // (the common header's line: the decks take the whole screen)
    s_djHw = s_overlay == OVERLAY_NONE && colBgBegin();   // (the waveforms in colour on the canvas; the FX overlay draws over the screen)
    djDeckDraw(0, 0, buf, bufN);
    djDeckDraw(1, 40, buf, bufN);
    // F1-F4 first, as on the board (their row is above the 16 keys; 2026-12-02, the owner: "sépare les F1-4 des 16 touches"), the
    // crossfader's line between them and the grid
    snprintf(buf, bufN, "%s%c", audioDJIsPlaying(s_djSel) ? "||" : ">", 'A' + s_djSel);
    const char* fTxt[4] = {buf, "FX", "FICH", "REC"};
    const bool fOn[4] = {false, s_overlay != OVERLAY_NONE, false, s_djRec};
    fKeysDraw(80, fTxt, fOn);
    // the crossfader (the joystick X) and the zoom (the joystick Y)
    const int8_t xfHold = (s_djCut & 4) ? 0 : (s_djCut & 8) ? 1 : -1;
    const float xf = xfHold >= 0 ? (float)xfHold : s_djXf;
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(0, 95, "A"); oled.drawStr(84, 95, "B");
    oled.drawFrame(6, 90, 76, 4);
    oled.drawBox(6 + (int)(xf * 68), 89, 8, 6);
    oled.drawVLine(44, 88, 2);
    colRect(0, 88, 96, 8, xfHold >= 0 || (s_djCut & 3) ? GC_RED : GC_YELLOW);
    snprintf(buf, bufN, "ZOOM %ds", (int)kDjZoomSec[s_djZoom]);
    oled.drawStr(127 - oled.getStrWidth(buf), 95, buf);
    colRect(96, 88, 32, 8, GC_GREY);
    // the 16 keys, as on the board (2026-12-02, the owner: "dessine une grille correspondant aux 16 touches, avec à l'intérieur texte
    // et/ou logo"), lit when on: a deck playing, a cue set, the picked deck, a key held
    const uint8_t cA = GC_ORANGE, cB = GC_CYAN;
    keyCell(0, 96, audioDJIsPlaying(0) ? 2 : 1, "A", audioDJIsPlaying(0), cA);
    keyCell(1, 96, audioDJIsPlaying(1) ? 2 : 1, "B", audioDJIsPlaying(1), cB);
    keyCell(2, 96, 0, "SYNC A", false, cA);
    keyCell(3, 96, 0, "SYNC B", false, cB);
    static const char* const kCue[4] = {"CUE A1", "CUE A2", "CUE B1", "CUE B2"};
    for (int c = 0; c < 4; c++) keyCell(c, 104, 0, kCue[c], s_djCue[c >> 1][c & 1] >= 0, c < 2 ? cA : cB);
    keyCell(0, 112, 0, "DECK A", s_djSel == 0, cA);
    keyCell(1, 112, 0, "DECK B", s_djSel == 1, cB);
    keyCell(2, 112, 3, "A", false, cA);
    keyCell(3, 112, 3, "B", false, cB);
    static const char* const kCut[4] = {"CUT A", "CUT B", "XF<A", "XF>B"};
    for (int c = 0; c < 4; c++) keyCell(c, 120, 0, kCut[c], (s_djCut >> c) & 1, c == 0 ? cA : c == 1 ? cB : GC_RED);
}
static void djLeds() {
    const uint32_t now = millis();
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int rr = KBD_NOTE_ROWS - 1 - r, cc = KBD_COLS - 1 - c;
        if (keyState[r][c]) { leds[li] = CHSV(0, 0, 255); continue; }
        const uint8_t hue = (cc & 1) ? 130 : 20;   // A orange, B cyan
        if (rr == 0) leds[li] = cc < 2 ? CHSV(hue, 230, audioDJIsPlaying(cc) ? 220 : 70)              // PLAY A B
                                       : CHSV(96, 200, s_djBpm[cc - 2] > 0.0f ? 160 : 30);               // SYNC A B (lit: a tempo known)
        else if (rr == 1) leds[li] = CHSV(cc < 2 ? 20 : 130, 230, s_djCue[cc >> 1][cc & 1] >= 0 ? 200 : 25);   // the cues
        else if (rr == 2) leds[li] = cc < 2 ? CHSV(hue, 200, s_djSel == cc ? 220 : 40) : CHSV(hue, 120, 60);   // the picked deck, to start
        else leds[li] = CHSV(cc < 2 ? 0 : 50, 230, 40);
    }
    (void)now;
}
// The runner's metrics (simtDj()): 0 A playing, 1 B playing, 2 A loaded, 3 B loaded, 4 the zoom, 5 the crossfader (%), 6 the picked deck,
// 7 the browser's entries, 8 REC, 9 A's speed (%), 10 B's loop, 11 the FICHIERS view, 12 the browser's cursor, 13 / 14 A's / B's BPM
// as played (x 10), 15 / 16 A's / B's position (ms)
int simtDj(int k) {
    switch (k) {
        case 0: return audioDJIsPlaying(0); case 1: return audioDJIsPlaying(1); case 2: return audioDJIsLoaded(0); case 3: return audioDJIsLoaded(1);
        case 4: return s_djZoom; case 5: return (int)lroundf(s_djXf * 100); case 6: return s_djSel; case 7: return s_djBrN; case 8: return s_djRec;
        case 9: return (int)lroundf(s_djSpeed[0] * 100); case 10: return s_djLoop[1]; case 11: return s_djBrowse; case 12: return s_djBrCur;
        case 13: case 14: return (int)lroundf(djBpmNow(k - 13) * 10.0f);
        default: { const int d = k - 15; const float r = (float)audioDJRate(d); return r > 0.0f ? (int)((float)audioDJPosFrames(d) * 1000.0f / r) : 0; }
    }
}
void simtDjDir(const char* p) { djBrowse(p); }   // the runner's djdir PATH: the browser in that folder
// The runner's / the board bridge's "dj ACTION D [ARG]" (the board has no injection for HWV2's encoders and F keys): load D N (entry N of
// the browser into deck D), play D, sync D, scroll D DETENTS, start D. Returns false on an unknown action.
bool simtDjAct(const char* act, int d, int arg) {
    d &= 1;
    if (!strcmp(act, "load")) { s_djBrCur = constrain(arg, 0, s_djBrN > 0 ? s_djBrN - 1 : 0); djLoad(d); return true; }
    if (!strcmp(act, "play")) { djPlayToggle(d); return true; }
    if (!strcmp(act, "sync")) { djSync(d); return true; }
    if (!strcmp(act, "scroll")) { djScroll(d, arg); return true; }
    if (!strcmp(act, "start")) { if (audioDJIsLoaded(d)) audioDJSeek(0.0f, d); return true; }
    return false;
}

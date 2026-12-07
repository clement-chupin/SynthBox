// MODE_DUO: the synth as a two-channel DJ mixer of two devices plugged into its inputs (2026-12-01, the owner: "un mode s'inspirant du
// teenage engineering ep 136 affin d'utiliser le synthé comme un mixeur audio de 2 pistes différentes"; the EP-136 K.O. Sidekick: two
// channels, a crossfader, kill EQ, FX; its design, none of its code). The sound is audio_engine.cpp's "DUO" section: channel A = input 1
// (the codec's left ADC), B = input 2 (its right one), each mono, through its kill EQ, DJ filter and volume, then the crossfader.
//
// Drawn and played as DJ since 2026-12-02 (the owner: "la même interface que DJ, sauf qu'au lieu de sample stocké sur la carte sd, ce
// serait 2 lignes en entrée"): the two channels as DJ's decks, each its level scrolling in colour (the audio's history, the newest at
// the right), then F1-F4, the crossfader, the 16 keys' grid.
//   K1 / K2       the volume of A / B            K3 / K4   the DJ filter of A / B (low-pass left, off at the centre, high-pass right)
//   encoder A / B turned: A's / B's input gain (3 dB a detent, 0..24), or, the channel paused / delayed, its position (10 ms a
//                 detent, 100 ms fast); pushed: A / B paused / played (the time shift, below)
//   the 4 x 4     row 1: PAUSE / PLAY A, PAUSE / PLAY B, DIRECT A, DIRECT B (tapped: live <-> delayed, the recording going on;
//                 held: the recording stopped); row 2: A -1 s, A +1 s, B -1 s, B +1 s (DIRECT recording: -1 s goes back 1 s behind);
//                 row 3: the crossfader at A / the centre / B, both filters off; row 4 (held, as DJ's): A cut, B cut, the crossfader at
//                 A, at B. F2 held: the FX punch grid (as everywhere)
// The TIME SHIFT (2026-12-02, the owner: "quand on met pause [...] ça enregistre la ligne en amont. Ce qui permet après de jouer ce qui
// a été entré en pause [...] synchroniser deux instruments a posteriori"; the kills' keys went, K3 / K4 do the job): a channel paused
// is silent and its input recorded to the card (/REC/DUO_A.wav, /REC/DUO_B.wav); played again it plays that recording from where it
// paused, still recording behind: delayed by its pauses, nudged by its encoder to sit on the other; DIRECT brings it back live.
//   joystick      X: the crossfader moves while held (as DJ); Y: the view's zoom
//   F1 / PLAY     the mixer on / off; F2 the FX (on the mix, as everywhere); F3 the inputs swapped (A = input 2); F4 the mix to the card
// The first board has no input: the mode says so.

// ==================== DUO STATE ====================
static bool    s_duoOn = true, s_duoSwap = false;
static float   s_duoVol[2] = {0.8f, 0.8f}, s_duoFilt[2] = {0.5f, 0.5f}, s_duoXf = 0.5f;
static uint8_t s_duoKill[2] = {0, 0}, s_duoGain[2] = {12, 12}, s_duoZoom = 2;   // (the zoom: kDjZoomSec[])
static int8_t  s_duoMom = 0, s_duoKeyMom = 0;     // the crossfader held (row 4), -1 A +1 B (s_duoMom: unused since 2026-12-02)
static uint8_t s_duoKeyCut = 0;                   // row 4's held cuts (bit 0 A, 1 B)
static float   s_duoPk[2] = {0, 0};

#if defined(GRVEP_HWV2) && !defined(SIMULATOR)
void codec_es8388_dual(int gainADb, int gainBDb);
#else
static void codec_es8388_dual(int, int) {}
#endif

static void duoApply() {
    const int a = s_duoSwap ? 1 : 0;              // (swapped: channel A plays input 2)
    codec_es8388_dual(s_duoGain[s_duoSwap ? 1 : 0], s_duoGain[s_duoSwap ? 0 : 1]);
    for (int c = 0; c < 2; c++) {
        const int src = c ^ a;                     // the engine's channel 0 = input 1
        const uint8_t k = (uint8_t)(s_duoKill[c] | ((s_duoKeyCut >> c) & 1 ? 8 : 0));
        audioDuoChannel(src, s_duoVol[c], s_duoFilt[c], k);
    }
    const int8_t m = s_duoKeyMom ? s_duoKeyMom : s_duoMom;
    audioDuoXfade(s_duoSwap ? 1.0f - s_duoXf : s_duoXf, (int8_t)(s_duoSwap ? -m : m));
    audioDuoSet(s_duoOn);
}
static void duoFiltStr(float f, char* o, size_t n) {
    if (f < 0.47f) snprintf(o, n, "LP %d%%", (int)lroundf((0.47f - f) / 0.47f * 100));
    else if (f > 0.53f) snprintf(o, n, "HP %d%%", (int)lroundf((f - 0.53f) / 0.47f * 100));
    else snprintf(o, n, "OFF");
}

// ==================== DUO TIME SHIFT ====================
// per channel (A / B as shown): 0 DIRECT, 1 PAUSE (silent, recording), 2 DELAYED (the card's recording playing, recording), 3 DIRECT
// still recording (2026-12-02, the owner: "un mode activable ou non, de manière à pouvoir se synchro en temps réel, puis refaire A -1s":
// DIRECT tapped switches between the delayed playback, at its delay, and the input live; held 0.6 s: the recording stopped, 0)
// The card side (2026-12-02, after the board's runs): each channel's buffer is a FILE OF FIXED SIZE used as a ring (kDuoTsCap samples,
// 30 s, ~2.6 MB, made once: /REC/DUO_A.BUF, /REC/DUO_B.BUF), a write handle and a read handle. A growing file failed there: a write that
// failed at random (the card's FatFs, as the SD conversions' flushBlock()) left its FILE refusing every later call, and a handle opened
// again saw the size of the last sync: the playback starved. A fixed size has no stale size and allocates nothing while it records; a
// handle that fails is opened again alone (duoTsReopen()). The delay is at most kDuoTsCap (minus a margin).
#define kDuoTsCap (30u * (uint32_t)audioSampleRate())   // (the run-time rate)
// The ring files are made by writing them whole (a seek past the end does not grow a file on the board's card: size 0), in the
// background, 16 KB a loop() pass from DUO's entry (~2.6 MB each, a second or two the first time; kept on the card after)
static uint8_t  s_duoPrep[2] = {0, 0};   // 0 not checked, 1 being written, 2 ready, 3 failed, 4 a failure: retried after a pause
static uint32_t s_duoPrepAt[2] = {0, 0};
static File     s_duoPrepF;
struct DuoTs { File fw, fr; uint32_t written = 0, flushed = 0, readPos = 0, frSize = 0, flushMs = 0, saved = 0; uint8_t state = 0; bool ok = false; };
static DuoTs   s_duoTs[2];
static bool    s_duoTsMem = false;
static int duoEng(int c) { return c ^ (s_duoSwap ? 1 : 0); }   // the engine's channel of channel c
static void duoTsPath(int c, char* o, size_t n) { snprintf(o, n, "/REC/DUO_%c.BUF", 'A' + c); }
static void duoTsPrepTick() {         // the ring files, checked / written in the background (loop())
    // (2026-12-03, two cards: a write failed with EIO at the same byte, 624640, ~0.6 s into a burst of 16 KB a pass, then the card
    // refused the other file too. A failure resumes
    // from the file's synced size after a pause instead of giving up, kDuoPrepTries times. The same byte again on a copy of the card: its FAT, not the card.)
    uint8_t* const zero = (uint8_t*)g_ioScratch; constexpr uint32_t kZeroN = sizeof g_ioScratch;   // (zeroed before each write)
    static uint32_t retryAt = 0;
    static uint8_t tries = 0;
    static constexpr uint8_t kDuoPrepTries = 10;
    for (int c = 0; c < 2; c++) {
        if (s_duoPrep[c] == 2 || s_duoPrep[c] == 3) continue;
        char p[24]; duoTsPath(c, p, sizeof p);
        if (s_duoPrep[c] == 0) {
            if (!sdReady) return;
            if (SD.exists(p)) { File f = SD.open(p, FILE_READ); const bool ok = f && f.size() == kDuoTsCap * 2; if (f) f.close(); if (ok) { s_duoPrep[c] = 2; continue; } }
            SD.mkdir("/REC");
            s_duoPrepF = SD.open(p, FILE_WRITE);
            if (!s_duoPrepF) { s_duoPrep[c] = 3; Serial.printf("[DUO] %c: its ring file cannot be written\n", 'A' + c); continue; }
            s_duoPrep[c] = 1; s_duoPrepAt[c] = 0;
        }
        if (s_duoPrep[c] == 4) {                    // a failure: the file opened again after a pause, from its synced size
            if ((int32_t)(millis() - retryAt) < 0) return;
            s_duoPrepF = SD.open(p, "r+");
            const uint32_t sz = s_duoPrepF ? (uint32_t)s_duoPrepF.size() & ~2047u : 0;
            if (!s_duoPrepF || !s_duoPrepF.seek(sz)) {
                if (s_duoPrepF) s_duoPrepF.close();
                if (++tries >= kDuoPrepTries) { s_duoPrep[c] = 3; Serial.printf("[DUO] %c: its ring file cannot be opened again\n", 'A' + c); return; }
                retryAt = millis() + 500; return;
            }
            s_duoPrepAt[c] = sz; s_duoPrep[c] = 1;
        }
        for (int k = 0; k < 8 && s_duoPrepAt[c] < kDuoTsCap * 2; k++) {
            const uint32_t n = min(kZeroN, kDuoTsCap * 2 - s_duoPrepAt[c]);
            memset(zero, 0, n);
            const size_t wr = s_duoPrepF.write(zero, n);
            if (wr != n) {
                const int en = errno; s_duoPrepF.close();
                Serial.printf("[DUO] %c: its ring file failed at %lu (errno %d), try %u\n", 'A' + c, (unsigned long)s_duoPrepAt[c], en, (unsigned)tries + 1);
                if (++tries >= kDuoPrepTries) { s_duoPrep[c] = 3; return; }
                s_duoPrep[c] = 4; retryAt = millis() + 500; return;
            }
            s_duoPrepAt[c] += n;
        }
        if (s_duoPrepAt[c] >= kDuoTsCap * 2) {
            s_duoPrepF.close(); s_duoPrep[c] = 2;
            Serial.printf("[DUO] %c: its ring file ready (%u KB, %u retries)\n", 'A' + c, (unsigned)(kDuoTsCap * 2 / 1024), (unsigned)tries);
        }
        return;                                    // (one file at a time)
    }
}
static uint32_t duoTsDelay(int c) {   // how far behind the input it plays (samples)
    const DuoTs& t = s_duoTs[c];
    if (t.state == 0 || t.state == 3) return 0;
    const uint32_t played = t.readPos - (uint32_t)audioDuoShiftFill(duoEng(c));
    return t.written > played ? t.written - played : 0;
}
static void duoTsLive(int c) {        // back to DIRECT: the recording closed (a WAV of what was recorded)
    DuoTs& t = s_duoTs[c];
    if (!t.state) return;
    audioDuoShiftMode(duoEng(c), 0);
    t.state = 0;
    if (t.fw) t.fw.close();
    if (t.fr) t.fr.close();
}
static void duoTsPause(int c) {       // PAUSE: from DIRECT, a new recording; delayed, the playback frozen (the recording goes on)
    DuoTs& t = s_duoTs[c];
    if (!s_duoTsMem) { msgShow("PAUSE", "PLUS DE MEMOIRE"); return; }
    if (t.state == 3) { t.readPos = t.written; audioDuoShiftSeek(duoEng(c)); }   // (DIRECT recording: paused at the live point)
    if (t.state == 0) {
        if (!sdReady) { msgShow("PAUSE", "PAS DE CARTE SD"); return; }
        SD.mkdir("/REC");
        if (s_duoPrep[c] != 2) {
            char v[24];
            if (s_duoPrep[c] == 3) snprintf(v, sizeof v, "ECRITURE IMPOSSIBLE");
            else snprintf(v, sizeof v, "PREPARATION %d%%", (int)((uint64_t)s_duoPrepAt[c] * 100 / (kDuoTsCap * 2)));
            msgShow("PAUSE", v);
            return;
        }
        char p[24]; duoTsPath(c, p, sizeof p);
        t.fw = SD.open(p, "r+"); t.fr = SD.open(p, FILE_READ);
        if (t.fr) t.fr.setBufferSize(512);
        if (!t.fw || !t.fr) { if (t.fw) t.fw.close(); if (t.fr) t.fr.close(); msgShow("PAUSE", "ECRITURE IMPOSSIBLE"); return; }
        t.written = t.flushed = t.readPos = t.frSize = 0; t.flushMs = millis();
        audioDuoShiftSeek(duoEng(c));
    }
    t.state = 1;
    audioDuoShiftMode(duoEng(c), 1);
}
static void duoTsPlay(int c) {        // PLAY after a pause: delayed (the recording from where it paused)
    DuoTs& t = s_duoTs[c];
    if (t.state != 1) return;
    t.state = 2;
    audioDuoShiftMode(duoEng(c), 2);
}
static void duoTsToggle(int c) {
    const uint8_t st = s_duoTs[c].state;
    if (st == 1) duoTsPlay(c); else duoTsPause(c);
    char v[24]; snprintf(v, sizeof v, s_duoTs[c].state == 1 ? "PAUSE" : "-%.1f s", duoTsDelay(c) / (float)audioSampleRate());
    msgShow(c ? "B" : "A", v);
}
static void duoTsJump(int c, int32_t samples) {   // the playback moved (nudged to sit on the other channel)
    DuoTs& t = s_duoTs[c];
    if (!t.state) return;
    if (t.state == 3) {                            // DIRECT recording: back into the buffer (A -1 s: 1 s behind the input)
        if (samples >= 0) return;
        t.readPos = t.written; t.state = 2; audioDuoShiftMode(duoEng(c), 2);
    }
    const int64_t played = (int64_t)t.readPos - audioDuoShiftFill(duoEng(c));
    const int64_t maxPos = (int64_t)t.flushed - (audioSampleRate() / 10);        // (100 ms behind the card's last flush at least)
    int64_t np = played + samples;
    if (np > maxPos) np = maxPos;
    if (np < 0) np = 0;
    t.readPos = (uint32_t)np;
    audioDuoShiftSeek(duoEng(c));
}
static void duoTsDirect(int c, bool hold) {   // the DIRECT key: tapped, live <-> delayed (its delay kept); held, the recording stopped
    DuoTs& t = s_duoTs[c];
    if (hold) { duoTsLive(c); msgShow(c ? "B" : "A", "DIRECT, REC ARRETE"); return; }
    if (t.state == 1 || t.state == 2) {            // to the input live, still recording
        t.saved = duoTsDelay(c);
        t.state = 3; audioDuoShiftMode(duoEng(c), 3);
        msgShow(c ? "B" : "A", "DIRECT (REC)");
    } else if (t.state == 3) {                     // back to the delayed playback, at the delay it had
        const int64_t np = (int64_t)t.written - (int64_t)t.saved;
        t.readPos = (uint32_t)(np < 0 ? 0 : np);
        t.state = 2; audioDuoShiftMode(duoEng(c), 2); audioDuoShiftSeek(duoEng(c));
        char v[16]; snprintf(v, sizeof v, "-%.2f s", t.saved / (float)audioSampleRate());
        msgShow(c ? "B" : "A", v);
    } else msgShow(c ? "B" : "A", "DIRECT");
}
// The FX punch's looper kinds (LOOP, STUTTER, REVERSE, TAPESTOP, HALFSPD) replay what was heard: while one is held the channels pause
// (recording), at its release they play on from there (2026-12-02, the owner: "si on fait un LOOP 1/8, je veux reprendre la lecture
// là où on en était")
static bool    s_duoPunchPaused[2] = {false, false};
static void duoTsPunch() {
    static bool was = false;
    bool now = false;
    for (int o = 0; o < 16; o++) if (s_fxPunchHeld[o] && punchKindIsLooper(kPunchFx[o].kind)) now = true;
    if (now == was) return;
    was = now;
    for (int c = 0; c < 2; c++) {
        if (now) { s_duoPunchPaused[c] = s_duoTs[c].state != 1; if (s_duoPunchPaused[c]) duoTsPause(c); }
        else if (s_duoPunchPaused[c]) { s_duoPunchPaused[c] = false; duoTsPlay(c); }
    }
}
static void duoTsReopen(int c, bool writer) {   // a handle the card failed: opened again alone
    DuoTs& t = s_duoTs[c];
    char p[24]; duoTsPath(c, p, sizeof p);
    File& f = writer ? t.fw : t.fr;
    if (f) f.close();
    f = SD.open(p, writer ? "r+" : FILE_READ);
    if (f && !writer) f.setBufferSize(512);
    static uint32_t lastMs = 0, n = 0;            // (a line a second at most)
    n++;
    if (millis() - lastMs >= 1000 || !f) { lastMs = millis(); Serial.printf("[DUO] %c: its %s opened again (%s; %lu times)\n", 'A' + c, writer ? "writer" : "reader", f ? "ok" : "FAILED", (unsigned long)n); }
}
static uint32_t s_duoSvcWorstUs = 0;  // (the longest card pass: the runner's duoworst)
static void duoTsService() {          // loop(): the rings to / from the card (the file is a ring of kDuoTsCap samples)
    int16_t* const buf = g_ioScratch;
    const uint32_t t0 = micros();
    struct Worst { uint32_t t0; ~Worst() { const uint32_t d = micros() - t0; if (d > s_duoSvcWorstUs) s_duoSvcWorstUs = d; } } worst{t0};
    for (int c = 0; c < 2; c++) {
        DuoTs& t = s_duoTs[c];
        if (!t.state || !t.fw) continue;
        const int e = duoEng(c);
        for (int k = 0; k < 8; k++) {                        // the recorded input
            const int n = audioDuoShiftTake(e, buf, 1024);
            if (n <= 0) break;
            for (int done = 0; done < n;) {                  // (split where the ring wraps)
                const uint32_t at = (t.written + (uint32_t)done) % kDuoTsCap;
                const int part = (int)min((uint32_t)(n - done), kDuoTsCap - at);
                bool ok = false;
                for (int tr = 0; tr < 3 && !ok; tr++) {
                    if (tr) duoTsReopen(c, true);
                    if (!t.fw) break;
                    ok = t.fw.seek((size_t)at * 2) && t.fw.write((const uint8_t*)(buf + done), (size_t)part * 2) == (size_t)part * 2;
                }
                done += part;
            }
            t.written += (uint32_t)n;
        }
        if (millis() - t.flushMs >= 250) { if (t.fw) t.fw.flush(); t.flushed = t.written; t.flushMs = millis(); }
        if (t.state != 2) continue;
        if (t.written > t.readPos + kDuoTsCap - audioSampleRate()) t.readPos = t.written - (kDuoTsCap - audioSampleRate());   // (the ring overrun: the oldest gone)
        const uint32_t limit = t.flushed & ~1023u;           // (whole blocks of 1024 samples, synced: never a sector half written)
        for (int k = 0; k < 4; k++) {                        // the playback, read back, block by block
            const int room = audioDuoShiftRoom(e);
            if (room < 1024 || t.readPos >= limit) break;
            const uint32_t at = t.readPos % kDuoTsCap;
            const int want = (int)min(min(1024u - (t.readPos & 1023u), kDuoTsCap - at), limit - t.readPos);
            int got = 0;
            for (int tr = 0; tr < 3 && got <= 0; tr++) {
                if (tr) duoTsReopen(c, false);
                if (!t.fr) break;
                if (t.fr.seek((size_t)at * 2)) got = (int)t.fr.read((uint8_t*)buf, (size_t)want * 2) / 2;
            }
            if (got <= 0) break;
            audioDuoShiftPut(e, buf, got);
            t.readPos += (uint32_t)got;
        }
    }
}

// ==================== DUO HOOKS ====================
static CtrlLabels duoLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"-", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "MIX", "FX", "SWAP", "REC"};
    return {"-", "VOL A", "VOL B", "FILT A", "FILT B", "MIX", "FX", "SWAP", "REC"};
}
static void duoEnter(uint8_t prev) { (void)prev; audioInputSetMonitor(0.0f); s_duoTsMem = audioDuoShiftBegin(); duoApply(); }
static void duoExit(uint8_t next) {
    (void)next;
    if (djRecording()) djRecToggle();             // (the mix's take closed)
    duoTsLive(0); duoTsLive(1);                   // (the time shift back to DIRECT, its recordings closed)
    audioDuoShiftEnd(); s_duoTsMem = false;
    audioDuoSet(false);
    s_duoMom = s_duoKeyMom = 0; s_duoKeyCut = 0;
    codec_es8388_input(1, 12);                    // (MICRO sets its own again at its entry)
}
static void duoPlay() { s_duoOn = !s_duoOn; duoApply(); }
static void duoButton(uint8_t btn, bool pressed) {   // (F2 is the FX: fxTriggerBtn())
    if (!pressed) return;
    if (btn == 2 && (s_duoTs[0].state || s_duoTs[1].state)) { msgShow("ENTREES", "D'ABORD DIRECT"); return; }
    if (btn == 2) { s_duoSwap = !s_duoSwap; duoApply(); msgShow("ENTREES", s_duoSwap ? "A = 2, B = 1" : "A = 1, B = 2"); }
    if (btn == 3) djRecToggle();                  // F4: the mix to the card (DJ's: /REC/MIXnnn.wav)
}
// the 4 x 4 from its top-left key (as MICRO's: the first board's columns 7..4)
static void duoKey(uint8_t row, uint8_t col, bool pressed) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int r = KBD_NOTE_ROWS - 1 - row, c = KBD_COLS - 1 - col;   // r 0 the top row
    if (r == 3) {                                  // held, as DJ's: A cut, B cut, the crossfader at A, at B
        if (c < 2) { const uint8_t b = (uint8_t)(1 << c); s_duoKeyCut = pressed ? (s_duoKeyCut | b) : (s_duoKeyCut & ~b); }
        else if (c == 2) s_duoKeyMom = pressed ? -1 : (s_duoKeyMom == -1 ? 0 : s_duoKeyMom);
        else s_duoKeyMom = pressed ? 1 : (s_duoKeyMom == 1 ? 0 : s_duoKeyMom);
        duoApply();
        return;
    }
    static uint32_t directMs[2] = {};
    if (r == 0 && c >= 2) {                        // DIRECT: tapped (at its release) live <-> delayed, held 0.6 s the recording stopped
        if (pressed) directMs[c - 2] = millis(); else duoTsDirect(c - 2, millis() - directMs[c - 2] >= 600);
        return;
    }
    if (!pressed) return;
    if (r == 0) duoTsToggle(c);                    // the time shift: PAUSE / PLAY
    else if (r == 1) duoTsJump(c >> 1, (c & 1) ? audioSampleRate() : -audioSampleRate());                                                    // +-1 s
    else if (c < 3) s_duoXf = c * 0.5f;                               // the crossfader at A / the centre / B
    else { s_duoFilt[0] = s_duoFilt[1] = 0.5f; msgShow("FILTRES", "OFF"); }
    duoApply();
}
static bool duoPotLive(int i, char* out, size_t n, float* norm) {
    if (i < 0 || i > 3) return false;
    if (i < 2) { snprintf(out, n, "%d%%", (int)lroundf(s_duoVol[i] * 100)); *norm = s_duoVol[i]; }
    else { duoFiltStr(s_duoFilt[i - 2], out, n); *norm = s_duoFilt[i - 2]; }
    return true;
}
static void duoPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }
    bool ch = false;
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        if (k < 2) s_duoVol[k] = constrain(s_duoVol[k] + d, 0.0f, 1.0f);
        else s_duoFilt[k - 2] = constrain(s_duoFilt[k - 2] + d, 0.0f, 1.0f);
        char v[16]; float nm; duoPotLive(k, v, sizeof v, &nm);
        static const char* const kN[4] = {"VOLUME A", "VOLUME B", "FILTRE A", "FILTRE B"};
        potPopupShow(kN[k], v);
        ch = true;
    }
    if (ch) duoApply();
}
static void duoEnc(int ea, int eb) {   // HWV2's encoders (hwv2PotsToAccum()): A's / B's input gain, or its position while shifted
    const int e[2] = {ea, eb};
    static uint32_t last[2] = {};
    for (int c = 0; c < 2; c++) if (e[c] && (s_duoTs[c].state == 1 || s_duoTs[c].state == 2)) {
        const uint32_t now = millis();
        const int32_t k = (abs(e[c]) > 1 || now - last[c] < 40) ? (audioSampleRate() / 10) : (audioSampleRate() / 100); last[c] = now;   // 10 ms a detent, 100 ms fast
        duoTsJump(c, e[c] * k);
        char v[16]; snprintf(v, sizeof v, "-%.2f s", duoTsDelay(c) / (float)audioSampleRate());
        msgShow(c ? "B" : "A", v);
    }
    for (int c = 0; c < 2; c++) if (e[c] && (s_duoTs[c].state == 0 || s_duoTs[c].state == 3)) {
        s_duoGain[c] = (uint8_t)constrain((int)s_duoGain[c] + e[c] * 3, 0, 24);
        char v[12]; snprintf(v, sizeof v, "+%d dB", s_duoGain[c]);
        msgShow(c ? "GAIN B" : "GAIN A", v);
    }
    duoApply();
}
// HWV2's B1..B3 (2026-12-02, the owner: "B1-3 sont inutilisés dans DUO, on pourrait améliorer l'ergonomie en les utilisant"): B1 both
// channels paused / played together, B2 both DIRECT (live <-> delayed), B3 the crossfader to the other side (a cut transition)
static bool duoModeBtn(int i, char* lbl, size_t n, bool act) {
    if (i == 0) {
        const bool anyPlaying = s_duoTs[0].state != 1 || s_duoTs[1].state != 1;
        if (act) { for (int c = 0; c < 2; c++) { if (anyPlaying) { if (s_duoTs[c].state != 1) duoTsPause(c); } else duoTsPlay(c); }
                   msgShow("A + B", anyPlaying ? "PAUSE" : "PLAY"); }
        snprintf(lbl, n, "%s", anyPlaying ? "PAUSE" : "PLAY"); return true;
    }
    if (i == 1) {
        if (act) {
            const bool toLive = s_duoTs[0].state == 1 || s_duoTs[0].state == 2 || s_duoTs[1].state == 1 || s_duoTs[1].state == 2;
            for (int c = 0; c < 2; c++) { const uint8_t st = s_duoTs[c].state; if (toLive ? (st == 1 || st == 2) : st == 3) duoTsDirect(c, false); }
        }
        snprintf(lbl, n, "DIRECT"); return true;
    }
    if (i == 2) {
        if (act) { s_duoXf = s_duoXf < 0.5f ? 1.0f : 0.0f; duoApply(); msgShow("CROSSFADER", s_duoXf > 0.5f ? "B" : "A"); }
        snprintf(lbl, n, "%s", s_duoXf < 0.5f ? "XF>B" : "XF>A"); return true;
    }
    return false;
}
static void duoPush(int c) { duoTsToggle(c & 1); }   // encoder A's / B's push: the channel paused / played (the time shift)
static void duoTick() {
    static uint32_t nextY = 0, lastMs = 0;
    const uint32_t now = millis();
    const float dt = lastMs ? (float)(now - lastMs) * 0.001f : 0.0f; lastMs = now;
    const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
    if (s_overlay == OVERLAY_NONE) {
        if (fabsf(jx) > 0.2f && dt > 0.0f && dt < 0.2f) {   // the crossfader: moves while held (a second end to end at full tilt)
            s_duoXf = constrain(s_duoXf + (jx - (jx > 0 ? 0.2f : -0.2f)) / 0.8f * dt, 0.0f, 1.0f);
            duoApply();
        }
        const int dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0;
        if (!dy) nextY = 0;                           // the zoom (Y down: wider)
        else if (!nextY || (int32_t)(now - nextY) >= 0) {
            s_duoZoom = (uint8_t)constrain((int)s_duoZoom + dy, 0, 4);
            char v[12]; snprintf(v, sizeof v, "%d s", (int)kDjZoomSec[s_duoZoom]);
            msgShow("ZOOM", v);
            nextY = now + (nextY ? 300 : 400);
        }
    }
    for (int c = 0; c < 2; c++) {
        const float p = audioDuoPeak(s_duoSwap ? c ^ 1 : c) / 32767.0f;
        s_duoPk[c] = p > s_duoPk[c] ? p : s_duoPk[c] * 0.9f;
    }
    duoTsPrepTick();
    duoTsPunch();
    duoTsService();
    djRecDrain();
}
static void duoDeckDraw(int c, int y, bool hw, char* buf, size_t bufN) {   // 40 px, as DJ's deck: the name, the level scrolling, the settings
    const bool on = !(s_duoKill[c] & 8) && s_duoOn;
    oled.setFont(u8g2_font_5x7_tf);
    if (on) { oled.drawBox(0, y, 9, 8); oled.setDrawColor(0); } else oled.drawFrame(0, y, 9, 8);
    oled.drawStr(2, y + 7, c ? "B" : "A"); oled.setDrawColor(1);
    oled.setFont(u8g2_font_4x6_tf);
    const DuoTs& t = s_duoTs[c];
    if (t.state == 1) snprintf(buf, bufN, "E%d  PAUSE  REC %.1fs", (c ^ (s_duoSwap ? 1 : 0)) + 1, t.written / (float)audioSampleRate());
    else if (t.state == 2) snprintf(buf, bufN, "E%d  DIFFERE -%.2fs", (c ^ (s_duoSwap ? 1 : 0)) + 1, duoTsDelay(c) / (float)audioSampleRate());
    else if (t.state == 3) snprintf(buf, bufN, "E%d  DIRECT  REC %.1fs", (c ^ (s_duoSwap ? 1 : 0)) + 1, t.written / (float)audioSampleRate());
    else snprintf(buf, bufN, "ENTREE %d%s", (c ^ (s_duoSwap ? 1 : 0)) + 1, on ? "" : "  COUPEE");
    oled.drawStr(12, y + 6, buf);
    snprintf(buf, bufN, "+%ddB", s_duoGain[c]);
    oled.drawStr(127 - oled.getStrWidth(buf), y + 6, buf);
    // the input as it arrives, kDjZoomSec[] seconds back, the newest at the right edge; a tick a second (4 s past 8 s). Paused or
    // delayed (2026-12-02, the owner: "visualiser la pause [...] que le curseur se décale en laissant apparaître l'audio en buffer"):
    // the cursor where it plays, what it has played dimmed on its left, the buffer (recorded, not played yet) on its right on a dark
    // band; the view widens when the delay passes the zoom
    const int wy = y + 8, wh = 24;
    uint8_t wv[128];
    const float dsec = duoTsDelay(c) / (float)audioSampleRate();
    float sec = kDjZoomSec[s_duoZoom];
    const float gsec = t.state == 3 ? t.saved / (float)audioSampleRate() : 0.0f;   // (DIRECT recording: where the delayed playback would be)
    if (t.state && fmaxf(dsec, gsec) * 1.25f > sec) sec = fminf(fmaxf(dsec, gsec) * 1.25f, 46.0f);
    const int cx = (t.state == 1 || t.state == 2) ? constrain(126 - (int)lroundf(dsec / sec * 126.0f), 0, 126) : -1;   // the cursor's column
    if (cx >= 0 && hw) colBgRect(cx, wy, 126 - cx, wh, GC_DARK);   // the buffer's band
    if (audioDuoHist(s_duoSwap ? c ^ 1 : c, sec, wv, 126)) {
        wavePaint(hw, 0, wy, 126, wh, wv, cx, c ? GC_CYAN : GC_ORANGE, true);
        const float step = sec > 16.0f ? 8.0f : sec > 8.0f ? 4.0f : 1.0f;
        for (float tt = step; tt < sec; tt += step) waveMark(hw, 125 - (int)(tt / sec * 126.0f), wy + wh - 2, 2, GC_GREY);
    }
    waveMark(hw, 127, wy, wh, GC_WHITE);          // now (the input)
    if (t.state == 3 && gsec > 0.0f) waveMark(hw, constrain(126 - (int)lroundf(gsec / sec * 126.0f), 0, 126), wy, wh, GC_GREY, true);
    if (cx >= 0) {                                // the cursor: what plays (paused: frozen there, red)
        const uint8_t cc = t.state == 1 ? GC_RED : GC_WHITE;
        if (hw) { waveMark(true, cx, wy, wh, cc); for (int j = 0; j < 3; j++) for (int i = -2 + j; i <= 2 - j; i++) { colBgPx(cx + i, wy + j, cc); colBgPx(cx + i, wy + wh - 1 - j, cc); } }
        else { oled.setDrawColor(2); oled.drawVLine(cx, wy, wh); oled.setDrawColor(1); }
    }
    // the settings: the volume, the filter, the kills
    duoFiltStr(s_duoFilt[c], buf, bufN);
    char fb[12]; snprintf(fb, sizeof fb, "%s", buf);
    const uint8_t k = s_duoKill[c];
    snprintf(buf, bufN, "VOL %d%%  %s  %s%s%s", (int)lroundf(s_duoVol[c] * 100), fb, (k & 1) ? "-LOW " : "", (k & 2) ? "-MID " : "", (k & 4) ? "-HIGH" : "");
    oled.drawStr(0, y + 38, buf);
    colRect(0, y, 128, 8, c ? GC_CYAN : GC_ORANGE);
    colRect(0, y + 32, 128, 8, GC_GREY);
}
static void duoDraw(char* buf, size_t bufN) {
#ifndef GRVEP_HWV2
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 40, "Pas d'entree audio");
    oled.drawStr(0, 50, "sur ce synthe.");
    (void)buf; (void)bufN;
    return;
#endif
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 10); oled.setDrawColor(1);   // (the common header's line: the decks take the whole screen)
    const bool hw = s_overlay == OVERLAY_NONE && colBgBegin();
    duoDeckDraw(0, 0, hw, buf, bufN);
    duoDeckDraw(1, 40, hw, buf, bufN);
    const char* fTxt[4] = {s_duoOn ? "MIX" : "OFF", "FX", "SWAP", "REC"};
    const bool fOn[4] = {s_duoOn, s_overlay != OVERLAY_NONE, s_duoSwap, djRecording()};
    fKeysDraw(80, fTxt, fOn);
    // the crossfader (the joystick X) and the zoom (the joystick Y)
    const int8_t m = s_duoKeyMom;
    const float xf = m < 0 ? 0.0f : m > 0 ? 1.0f : s_duoXf;
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(0, 95, "A"); oled.drawStr(84, 95, "B");
    oled.drawFrame(6, 90, 76, 4);
    oled.drawBox(6 + (int)(xf * 68), 89, 8, 6);
    oled.drawVLine(44, 88, 2);
    colRect(0, 88, 96, 8, m || (s_duoKeyCut & 3) ? GC_RED : GC_YELLOW);
    snprintf(buf, bufN, "ZOOM %ds", (int)kDjZoomSec[s_duoZoom]);
    oled.drawStr(127 - oled.getStrWidth(buf), 95, buf);
    colRect(96, 88, 32, 8, GC_GREY);
    // the 16 keys, as DJ's grid: lit when on (a band killed, a channel cut, the crossfader there, a key held)
    const uint8_t cA = GC_ORANGE, cB = GC_CYAN;
    for (int c = 0; c < 2; c++) {                  // the time shift: PAUSE / PLAY, DIRECT
        const uint8_t st = s_duoTs[c].state;
        keyCell(c, 96, st == 1 ? 1 : 2, c ? "B" : "A", st == 1, c ? cB : cA);
        keyCell(c + 2, 96, 0, st == 3 ? "DIR REC" : "DIRECT", st == 0 || st == 3, c ? cB : cA);   // (its colour says which)
    }
    static const char* const kJump[4] = {"A -1s", "A +1s", "B -1s", "B +1s"};
    for (int c = 0; c < 4; c++) keyCell(c, 104, 0, kJump[c], false, c < 2 ? cA : cB);
    static const char* const kXf[3] = {"XF A", "XF |", "XF B"};
    for (int c = 0; c < 3; c++) keyCell(c, 112, 0, kXf[c], !m && fabsf(s_duoXf - c * 0.5f) < 0.01f, GC_YELLOW);
    keyCell(3, 112, 0, "FILT 0", false, GC_WHITE);
    static const char* const kCut[4] = {"CUT A", "CUT B", "XF<A", "XF>B"};
    for (int c = 0; c < 4; c++) {
        const bool held = c < 2 ? (s_duoKeyCut >> c) & 1 : (c == 2 ? m < 0 : m > 0);
        keyCell(c, 120, 0, kCut[c], held, c == 0 ? cA : c == 1 ? cB : GC_RED);
    }
}
static void duoLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        int idx = (KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c);
        int li = crdToIdx(idx, 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = CRGB(0, 0, 0);
        if (c < KBD_COLS - 4) continue;
        const int rr = KBD_NOTE_ROWS - 1 - r, cc = KBD_COLS - 1 - c;
        const uint8_t hue = rr == 0 ? 20 : rr == 1 ? 130 : rr == 2 ? 50 : 0;
        bool on;
        if (rr == 0) on = cc < 2 ? s_duoTs[cc].state == 1 : (s_duoTs[cc - 2].state == 0 || s_duoTs[cc - 2].state == 3);
        else if (rr == 1) on = s_duoTs[cc >> 1].state != 0;
        else if (rr == 2) on = cc < 3 ? fabsf(s_duoXf - cc * 0.5f) < 0.01f : false;
        else on = keyState[r][c];
        leds[li] = CHSV(hue, 230, on ? 200 : 25);
    }
}
// The runner's metrics (simtDuo()): 0 on, 1 the crossfader (%), 2 A's kills, 3 B's kills, 4 the momentary, 5 the zoom, 6 A's gain,
// 7 B's gain, 8 A's filter (%), 9 the swap, 10 / 11 A's / B's time shift (0 direct 1 pause 2 delayed), 12 / 13 their delay (ms),
// 14 the samples the card could not keep up with
int simtDuo(int k) {
    switch (k) {
        case 0: return s_duoOn; case 1: return (int)lroundf(s_duoXf * 100); case 2: return s_duoKill[0]; case 3: return s_duoKill[1];
        case 4: return s_duoKeyMom; case 5: return s_duoZoom; case 6: return s_duoGain[0]; case 7: return s_duoGain[1];
        case 8: return (int)lroundf(s_duoFilt[0] * 100); case 9: return s_duoSwap;
        case 10: return s_duoTs[0].state; case 11: return s_duoTs[1].state;
        case 12: return (int)(duoTsDelay(0) * 1000ull / (uint32_t)audioSampleRate()); case 13: return (int)(duoTsDelay(1) * 1000ull / (uint32_t)audioSampleRate());
        case 14: return (int)(audioDuoShiftGaps(0) + audioDuoShiftGaps(1));
        case 15: return (int)(audioDuoShiftLost(0) + audioDuoShiftLost(1));
        case 17: return s_duoPrep[0] == 2 && s_duoPrep[1] == 2;
        default: { const int w = (int)(s_duoSvcWorstUs / 1000); s_duoSvcWorstUs = 0; return w; }   // (ms; read: reset)
    }
}

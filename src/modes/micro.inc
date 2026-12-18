// MODE_MICRO — the device's audio input: listen, record, play (2026-11-30, the owner: "un mode micro permettant de lire, d'enregistrer
// et de jouer les entrées de l'appareil"; then "enregistrer et lire plusieurs samples via les touches [...] les raccourcir, les allonger,
// un peu comme le mode stone"). HWV2's ES8388 ADC (I2S full duplex, src/audio_out_esp32.cpp; codec_es8388_input()):
//   the 16 keys   16 samples, one per key (the first board's sample keys 0..15, borrowed while in the mode: audioKeysBorrow()), held = it
//                 plays on its window (audioPlayKeyWin()); the last key touched is the one the knobs edit
//   F1 / PLAY     ÉCOUTE: the input heard (through the master FX)
//   F2            REC armed: the next key pressed records into it, while held (a tap: until the key or F2 again). An EMPTY key records
//                 at once, unarmed (2026-12-05, the owner: "pouvoir directement record sans devoir faire B2 à chaque fois"): F2 / B2
//                 arm only to record over a key that has a take
//   F3            FX (fxTriggerBtn(): the FX menu / punch, on the monitor and the samples)
//   F4            the codec's input, 1 or 2 (which one is the mic and which the line in is not in the friend's repo)
//   encoders      (2026-12-01, the owner: "un zoom interactif [...] les encodeurs A et B qui ont l'avantage de pouvoir tourner à l'infini")
//                 A the selected key's start, B its end, a pixel of the view a detent (fast: 8); the view follows the window (+-25 %): a
//                 shorter window is a deeper zoom. B pushed: the page SAMPLE (K1 start, K2 length, K3 pitch, K4 the mode) or ENTREE (K1
//                 the gain 0..60 dB: the PGA to 24, then digital, K2 the monitor's level, K3 the channel L / R / L+R, K4 the monitor's
//                 low-pass against feedback; the input's oscilloscope)
//   B1 B2 B3      the selected key's mode (once, reversed, loop, reversed loop), REC (as F2), delete it (again: done; anything else: no);
//                 on the page ENTREE, B1 = the noise gate (2026-12-05, "réduire un peu le bruit d'entrée": OFF / FAIBLE / MOYEN / FORT,
//                 audioInputSetGate(), after a 60 Hz high-pass always on)
// A take is playable the moment it stops (2026-12-01, "comme n'importe quel sampler"): the WAV and the engine's .smp of it are written
// while it records (SmpLiveWriter), and its level is raised at playback (MicSlot::boost, PadBlob::boost), not in the file.
// Takes: /REC/MICnnn.wav (mono 16 bits 44.1 kHz, numbered after the last one on the card), the keys' map in /REC/MICKEYS.TXT (a line a
// key: take start length semitones mode). The meter shows the input's peak. The first board has no input: the mode says so.

// SAMPL and MICRO in one mode (2026-12-06, the owner: "regrouper le mode micro et le mode samples, ils ont basiquement le même but,
// c'est juste la source qui est différente"; picked: the menu's SAMPL opens this mode on HWV2, an empty key opens the file browser, SOLO
// and the old SAMPL's SQL queue kept): a key holds a take (MicSlot::take >= 0) or a card's file (take MIC_FILE, its path in s_micPath[]),
// edited the same way (window, pitch, shifter, mode). The browser (src/modes/browser.inc) opens on an empty key or with F4 (the selected
// key's file replaced): its first line records the input on that key, the second puts the folder's files on the keys from that one on.
// B2 on the page SAMPLE = the play: NORMAL (a key held plays), SOLO (a key stops the others), FILE (the old SQL: each key pressed joins
// a loop of 16 at most, each played once in turn, to the end of its window). The input's 1 / 2 moved from F4 to B1 on the page ENTREE.
#define MIC_SLOTS 16
#define MIC_FILE  (-2)                              // MicSlot::take: a card's file (s_micPath[k])
struct MicSlot { int16_t take = -1; float f0 = 0.0f, len = 1.0f; int8_t semis = 0; uint8_t mode = 0; float boost = 1.0f; int8_t shift = 0; };   // mode: 0 > 1 < 2 >> 3 <<; shift: the pitch shifter (semitones, the duration kept)
static MicSlot  s_micSlot[MIC_SLOTS];
static bool     s_micMon = false, s_micRec = false, s_micArm = false, s_micLatch = false, s_micMapLoaded = false, s_micDirty = false;
static uint8_t  s_micIn = 1, s_micChan = 2, s_micGain = 12;   // input 1..2, channel 0 L 1 R 2 both, gain dB
static uint8_t  s_micSel = 0, s_micPage = 0, s_micRecSlot = 0;
static float    s_micMonLvl = 1.0f;                            // 100 %: the take plays as it was heard (2026-12-07)
static bool     s_micLivePending = false;        // a knob moved: the sounding key to follow (micLiveSend())
// the noise reduction (K3 on the page ENTREE, 2026-12-05, the owner: "pouvoir régler le gain et la réduction de bruit d'entrée"): 0 off,
// then the gate's threshold 20 .. 400 samples (-64 .. -38 dBFS, after the gain) and its lowest gain -10 .. -34 dB, both on one knob
static float    s_micNr = 0.5f;
static void micNrStr(char* o, size_t n) { if (s_micNr < 0.01f) snprintf(o, n, "OFF"); else snprintf(o, n, "%d%%", (int)lroundf(s_micNr * 100.0f)); }
// K4 (ENTREE): the monitor's low-pass against the feedback (larsen), on what is heard only; the last step = off
static const uint16_t kMicToneHz[] = {800, 1200, 1600, 2000, 2500, 3200, 4000, 5000, 6500, 8000, 11000, 0};
static constexpr uint8_t kMicToneN = sizeof kMicToneHz / sizeof kMicToneHz[0];
static uint8_t  s_micTone = 6;                                 // 4 kHz
static int      s_micTakes = 0, s_micNext = 0;                // takes recorded since boot, the next file's number
static File     s_micFile;
static uint32_t s_micSamples = 0, s_micRecMs = 0, s_micKeyMs = 0;
static float    s_micPeak = 0.0f;                              // the meter (with a fall)
static bool     s_micHeld[MIC_SLOTS];
// each take plays at -1 dBFS (2026-11-30, the owner: "j'enregistre un micro actif [...] je l'entends très peu"): its peak, known when it
// stops, gives its boost (x1..x64)
static int32_t  s_micTakePk = 0;                               // the take's peak while recorded
static SmpLiveWriter s_micLive;                                // its .smp, written while it records
static uint8_t  s_micDelAsk = 0;                               // B3 pressed once: "SUPPRIMER" asked (1); B3 held: "RETIRER TOUT" (2)
static char   (*s_micPath)[96] = nullptr;                      // the keys' files (PSRAM, 16 x 96)
static bool     s_micBrowse = false;                           // the file browser open, for key s_micBrKey
static uint8_t  s_micBrKey = 0;
static int      s_micBrCur = 0, s_micBrTop = 0;                // 0 = ENREGISTRER L'ENTREE, 1 = DOSSIER ENTIER, 2.. = the folder's entries
static char     s_micDir[96] = "/";                            // the folder last picked from
static uint8_t  s_micPlay = 0;                                 // F4's JEU: 0 TENU, 1 SOLO, 2 SUITE (the queue; "FILE" until 2026-12-06)
// The keys run on the keys' task (audioHdlr, priority 22, 5 KB of stack): they only ask, micTick() (loop()) records and opens files. A take
// ended by another key closed its WAV, finished its .smp and saved the map there, beside loop()'s writes: the crash of 2026-12-06 (the
// owner: "parfois des crash quand je switch d'un enregistrement à un autre").
static volatile int8_t s_micReqStart = -1, s_micReqBrowse = -1;   // a take to start on that key, the files to open for it
static volatile bool   s_micReqStop = false;                       // the take to end
static bool     s_micOpt = false;                              // F4: the options
static uint8_t  s_micOptCur = 0;
static uint8_t  s_micQ[16], s_micQn = 0, s_micQw = 0, s_micQh = 0;   // FILE: the keys queued (a ring), its count, write, head
static uint32_t s_micQEnd = 0;                                 // FILE: when the head's window ends (ms)
static bool micHas(int k) { return s_micSlot[k].take != -1; }
static const char* micFilePath(int k) { return s_micPath ? s_micPath[k] : ""; }

#if defined(GRVEP_HWV2) && !defined(SIMULATOR)
void codec_es8388_input(int sel, int gainDb);
#else
int g_simPgaDb = 24;   // the simulator's input: the PGA's gain, 3 dB steps (its spkloop is scaled by it, 2026-12-15)
static void codec_es8388_input(int, int gainDb) { g_simPgaDb = (gainDb < 0 ? 0 : gainDb > 24 ? 24 : gainDb) / 3 * 3; }
#endif

// RACK's IN (2026-12-15, the audio input as a rack source, src/grv_input_in.h): while RACK holds one, the codec's input and PGA from its In /
// Gain (audio_engine.cpp's g_rackInSel / g_rackInGain), MICRO's path with no digital gain, no gate, no monitor (the rack plays it); set
// again at each change and each entry into RACK (another mode may have set the input its way)
#include <atomic>
extern std::atomic<bool> g_rackInput;
extern std::atomic<int> g_rackInSel, g_rackInGain;
static void rackInputPoll() {
    static int last = -1;
    if (currentMode != MODE_RACK || !g_rackInput.load(std::memory_order_acquire)) { last = -1; return; }
    const int sel = g_rackInSel.load(std::memory_order_relaxed), g = g_rackInGain.load(std::memory_order_relaxed);
    if (sel * 100 + g == last) return;
    last = sel * 100 + g;
    codec_es8388_input(sel, g);
    audioInputSetGain(1.0f);
    audioInputSetChannel(2);
    audioInputSetMonitor(0.0f);
    audioInputSetGate(0.0f, 1.0f); audioInputSetGateAuto(0.0f);
}

static const char* const kMicMode[4] = {"UNE FOIS", "ARRIERE", "BOUCLE", "BOUCLE ARR"};
static void micTakePath(int n, char* out, size_t sz) { snprintf(out, sz, "/REC/MIC%03d.wav", n + 1); }
static void micApply() {
    // the gain: the codec's PGA to +24 dB, then a digital gain to +60 dB (a passive / dynamic mic gives ~1/100 of an active one's level:
    // the owner, 2026-11-30, "les micro-passifs ne fonctionnent pas"); past +24 dB the ADC's noise rises with it
    codec_es8388_input(s_micIn, s_micGain > 24 ? 24 : s_micGain);
    audioInputSetGain(s_micGain > 24 ? powf(10.0f, (s_micGain - 24) / 20.0f) : 1.0f);
    audioInputSetChannel(s_micChan);
    audioInputSetTone((float)kMicToneHz[s_micTone]);
    // the monitor at the level its take will play at (2026-12-07, the owner: "une harmonie entre l'écoute et la lecture de sample, que ce
    // soit le même volume"): the keys' gain (audioSampleLevel(), the master volume applied to both after), x0.7 (the monitor's unity)
    audioInputSetMonitor(s_micMon ? s_micMonLvl * 0.7f * audioSampleLevel() : 0.0f);
    {   // the gain changed: the noise's estimate with it (the gate's threshold follows the noise, audio_engine.cpp's g_nf)
        static int lastDb = -1;
        if (lastDb >= 0 && lastDb != s_micGain) audioInputNoiseScale(powf(10.0f, (s_micGain - lastDb) / 20.0f));
        lastDb = s_micGain;
    }
    if (s_micNr < 0.01f) { audioInputSetGate(0.0f, 1.0f); audioInputSetGateAuto(0.0f); }
    else {   // the threshold: 10 samples at least, else the noise's peak x 1.2 .. x 3 (+1.6 .. +9.5 dB); the floor -10 .. -34 dB
        audioInputSetGate(10.0f, 0.3f * powf(0.02f / 0.3f, s_micNr));
        audioInputSetGateAuto(1.2f + 1.8f * s_micNr);
    }
}
// the key (row, col) -> its slot: the 4 x 4 from its top-left key (HWV2's COLS layout: the first board's columns 7..4); -1 = none
static int micSlotOf(uint8_t row, uint8_t col) {
    if (row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return -1;
    return (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);
}
static void micWavHeader(File& f, uint32_t samples) {
    const uint32_t rate = audioSampleRate(), bytes = samples * 2;
    uint8_t h[44] = {'R','I','F','F', 0,0,0,0, 'W','A','V','E', 'f','m','t',' ', 16,0,0,0, 1,0, 1,0,
                     (uint8_t)rate, (uint8_t)(rate >> 8), 0, 0, (uint8_t)(rate * 2), (uint8_t)((rate * 2) >> 8), (uint8_t)((rate * 2) >> 16), 0,
                     2,0, 16,0, 'd','a','t','a', 0,0,0,0};
    const uint32_t riff = 36 + bytes;
    for (int i = 0; i < 4; i++) { h[4 + i] = (uint8_t)(riff >> (8 * i)); h[40 + i] = (uint8_t)(bytes >> (8 * i)); }
    f.write(h, sizeof h);
}

// ---- the keys' map on the card ----
static void micMapSave() {
    if (!sdReady) return;
    SD.mkdir("/REC");
    File f = SD.open("/REC/MICKEYS.TXT", FILE_WRITE);
    if (!f) return;
    char l[160];
    for (int k = 0; k < MIC_SLOTS; k++) {
        const MicSlot& m = s_micSlot[k];   // (a file: its path, the 8th field, to the line's end)
        snprintf(l, sizeof l, "%d %.4f %.4f %d %d %.3f %d%s%s\n", m.take, m.f0, m.len, m.semis, m.mode, m.boost, m.shift,
                 m.take == MIC_FILE ? " " : "", m.take == MIC_FILE ? micFilePath(k) : "");
        f.write((const uint8_t*)l, strlen(l));
    }
    f.close();
    s_micDirty = false;
}
static void micMapLoad() {   // once: the keys' map, the next take's number
    if (s_micMapLoaded || !sdReady) return;
    if (!s_micPath && !(s_micPath = (char (*)[96])smpBigAlloc(MIC_SLOTS * 96))) return;
    memset(s_micPath, 0, MIC_SLOTS * 96);
    s_micMapLoaded = true;
    char p[24];
    s_micNext = recHighest("MIC");   // (the number after the highest: a gap is never reused)
    File f = SD.open("/REC/MICKEYS.TXT", FILE_READ);
    if (!f) return;
    char l[160];
    for (int k = 0; k < MIC_SLOTS && f.available(); k++) {
        int n = 0;
        while (f.available() && n < (int)sizeof l - 1) { const int c = f.read(); if (c == '\n') break; l[n++] = (char)c; }
        l[n] = 0;
        int take = -1, semis = 0, mode = 0, shift = 0, used = 0; float f0 = 0.0f, len = 1.0f, boost = 1.0f;
        if (sscanf(l, "%d %f %f %d %d %f %d%n", &take, &f0, &len, &semis, &mode, &boost, &shift, &used) < 1) continue;
        MicSlot& m = s_micSlot[k];
        if (take == MIC_FILE) {
            const char* fp = used > 0 && l[used] == ' ' ? l + used + 1 : "";
            snprintf(s_micPath[k], 96, "%s", fp);
            m.take = fp[0] && SD.exists(fp) ? (int16_t)MIC_FILE : (int16_t)-1;
        } else {
            micTakePath(take, p, sizeof p);
            m.take = take >= 0 && SD.exists(p) ? (int16_t)take : (int16_t)-1;
        }
        m.f0 = constrain(f0, 0.0f, 0.99f); m.len = constrain(len, 0.01f, 1.0f);
        m.semis = (int8_t)constrain(semis, -24, 24); m.mode = (uint8_t)constrain(mode, 0, 3); m.boost = constrain(boost, 1.0f, 64.0f);
        m.shift = (int8_t)constrain(shift, -12, 12);
    }
    f.close();
}
static void micLoadSlot(int k) {
    if (s_micSlot[k].take == MIC_FILE) { audioLoadKey(micFilePath(k), (uint8_t)k); return; }
    if (s_micSlot[k].take < 0) return;
    char p[24]; micTakePath(s_micSlot[k].take, p, sizeof p);
    audioLoadKey(p, (uint8_t)k);
}
// the key's name on screen: the take (MIC012) or the file, without its extension
static void micSlotName(int k, char* o, size_t n) {
    const MicSlot& m = s_micSlot[k];
    char p[24];
    const char* full = m.take == MIC_FILE ? micFilePath(k) : (m.take >= 0 ? (micTakePath(m.take, p, sizeof p), p) : nullptr);
    if (!full) { snprintf(o, n, "VIDE"); return; }
    const char* b = strrchr(full, '/');
    snprintf(o, n, "%s", b ? b + 1 : full);
    char* d = strrchr(o, '.'); if (d) *d = 0;
}

// ---- recording ----
static void micRecStart(int slot) {
    if (!sdReady) { msgShow("MICRO", "PAS DE CARTE SD"); return; }
    micMapLoad();
    SD.mkdir("/REC");
    char p[24]; micTakePath(s_micNext, p, sizeof p);
    s_micFile = SD.open(p, FILE_WRITE);
    if (!s_micFile) { msgShow("MICRO", "ECRITURE IMPOSSIBLE"); return; }
    micWavHeader(s_micFile, 0);
    if (!s_micLive.begin(p)) Serial.println("[MICRO] no live .smp: the take will be converted");
    audioRecSource(0);
    if (!audioRecStart()) { s_micFile.close(); msgShow("MICRO", "PLUS DE MEMOIRE"); return; }
    audioStopKey((uint8_t)slot);
    s_micRec = true; s_micLatch = false; s_micRecSlot = (uint8_t)slot; s_micSel = (uint8_t)slot;   // (REC stays on: F2's, 2026-12-06)
    s_micSamples = 0; s_micRecMs = millis(); s_micTakePk = 0;
    Serial.printf("[MICRO] recording %s on key %d\n", p, slot + 1);
}
static void micDrain() {   // what the audio task recorded since the last pass, to the card
    if (!s_micRec) return;
    int16_t* const buf = g_ioScratch;   // (512 used)
    for (int k = 0; k < 16; k++) {
        const int n = audioRecTake(buf, 512);
        if (n <= 0) break;
        s_micFile.write((const uint8_t*)buf, (size_t)n * 2);
        if (s_micLive.active()) s_micLive.write(buf, n);
        s_micSamples += (uint32_t)n;
        for (int i = 0; i < n; i++) { const int32_t a = buf[i] < 0 ? -(int32_t)buf[i] : buf[i]; if (a > s_micTakePk) s_micTakePk = a; }
    }
}
// A key whose load failed is asked again (2026-12-11, the owner: "suite à l'enregistrement successif de plusieurs cases, les premiers
// samples enregistrés ne se chargent pas"): a take's load runs while the next one records, the card's writes and the internal RAM then
// short (a file the loader cannot open: KEY_ERR_ALLOC / IO), and a failed key stayed empty until SAMPL was entered again. Every 700 ms,
// 8 tries per key outside a recording (unlimited during one), and at once when a take ends. Seen on the board (2026-12-11): a chained
// take's .smp and WAV, closed whole and right on the card, read back with a wrong first block while the next take records (the cache
// "refused", the conversion "unreadable (err 2)"); they load once the recording stops.
static uint8_t  s_micRetry[MIC_SLOTS] = {};
static uint32_t s_micRetryAt = 0, s_micRetries = 0;
static void micRetryTick() {
    if (millis() - s_micRetryAt < 700) return;
    s_micRetryAt = millis();
    for (int k = 0; k < MIC_SLOTS; k++) {
        if (!micHas(k) || audioKeyLoaded((uint8_t)k)) { s_micRetry[k] = 0; continue; }
        const uint8_t err = audioKeyError((uint8_t)k);
        if (!err && audioKeySourced((uint8_t)k)) continue;   // (loading)
        if (s_micRetry[k] >= 8) continue;
        if (!s_micRec) s_micRetry[k]++;
        s_micRetries++;
        Serial.printf("[MICRO] key %d: load failed (err %u), asked again\n", k + 1, (unsigned)err);
        micLoadSlot(k);
    }
}
static void micTakeReady(uint8_t slot, int16_t take, float boost) {
    MicSlot& m = s_micSlot[slot];
    m = MicSlot{};
    m.take = take;
    m.boost = boost;
    micLoadSlot(slot);
    micMapSave();
}
static void micRecStop() {
    if (!s_micRec) return;
    audioRecStop();
    micDrain(); micDrain();
    s_micRec = false; s_micLatch = false;
    s_micFile.seek(0);
    micWavHeader(s_micFile, s_micSamples);
    s_micFile.close();
    // its .smp: valid for the WAV just closed, so the key loads it at once (no conversion)
    int32_t pk = s_micTakePk;
    if (s_micLive.active() && !s_micLive.finish(44 + s_micSamples * 2, &pk)) Serial.println("[MICRO] live .smp failed: converted");
    Serial.printf("[MICRO] %lu samples recorded (%lu lost), peak %ld\n", (unsigned long)s_micSamples, (unsigned long)audioRecLost(), (long)pk);
    s_micTakes++;
    const int16_t take = (int16_t)s_micNext++;
    // played as heard (2026-12-07, the owner: "que ce soit le même volume" as the monitor): no boost any more (it raised each take to
    // -1 dBFS, 2026-11-30); K1 (the gain) sets both. A take recorded before keeps the boost saved in MICKEYS.TXT.
    const float boost = 1.0f;
    micTakeReady(s_micRecSlot, take, boost);
    s_micRetryAt = 0;   // (the keys that failed during the take: asked again at once)
}

// ---- the files: the browser (an empty key, F4) ----
static int micBrRows() { return 2 + s_djBrN; }
static void micBrMove(int d) {
    if (!d) return;
    s_micBrCur = constrain(s_micBrCur + d, 0, micBrRows() - 1);
    if (s_micBrCur < s_micBrTop) s_micBrTop = s_micBrCur;
    if (s_micBrCur >= s_micBrTop + 11) s_micBrTop = s_micBrCur - 10;
}
static void micBrSync() {                         // after a folder change: on its first entry
    s_micBrCur = s_djBrN ? 2 + s_djBrCur : 0; s_micBrTop = 0; micBrMove(0);
}
static void micBrowseOpen(int k) {
    if (!sdReady) { msgShow("SAMPLE", "PAS DE CARTE SD"); return; }
    micMapLoad();
    s_micBrKey = (uint8_t)k; s_micSel = (uint8_t)k;
    s_micBrowse = true; s_micDelAsk = false;
    djBrowse(s_micDir);
    // on the key's own file if it has one, else the first file
    const char* own = s_micSlot[k].take == MIC_FILE ? strrchr(micFilePath(k), '/') : nullptr;
    s_micBrCur = 0; s_micBrTop = 0;
    for (int i = 0; i < s_djBrN; i++)
        if (own ? !strcmp(s_djBr[i], own + 1) : !s_djBrDir[i]) { s_micBrCur = 2 + i; break; }
    if (!s_micBrCur) s_micBrCur = s_djBrN ? 2 : 0;
    micBrMove(0);
}
static void micSetFile(int k, const char* path) {   // a card's file on key k (its settings back to the defaults)
    audioStopKey((uint8_t)k);
    MicSlot& m = s_micSlot[k];
    m = MicSlot{};
    m.take = MIC_FILE;
    snprintf(s_micPath[k], 96, "%s", path);
    micLoadSlot(k);
    s_micDirty = true;
}
static void micBrowsePick() {
    const int k = s_micBrKey;
    if (s_micBrCur == 0) {                         // ENREGISTRER L'ENTREE: on the key, until the key or F2
        s_micBrowse = false;
        micRecStart(k);
        s_micLatch = s_micRec;
        return;
    }
    if (s_micBrCur == 1) {                         // DOSSIER ENTIER: the folder's files on the keys from k on
        int n = 0;
        for (int i = 0; i < s_djBrN && k + n < MIC_SLOTS; i++) {
            if (s_djBrDir[i]) continue;
            char p[96]; snprintf(p, sizeof p, "%s%s%s", s_djPath, s_djPath[strlen(s_djPath) - 1] == '/' ? "" : "/", s_djBr[i]);
            micSetFile(k + n, p); n++;
        }
        if (!n) { msgShow("SAMPLE", "PAS DE FICHIER ICI"); return; }
        snprintf(s_micDir, sizeof s_micDir, "%s", s_djPath);
        char v[24]; snprintf(v, sizeof v, "%d FICHIERS: %d-%d", n, k + 1, k + n);
        msgShow("DOSSIER", v);
        s_micBrowse = false;
        micMapSave();
        return;
    }
    s_djBrCur = s_micBrCur - 2;
    char p[96];
    if (!djEntryPath(p, sizeof p)) return;
    if (!strcmp(s_djBr[s_djBrCur], "..")) { djBrowseUp(); micBrSync(); return; }
    if (s_djBrDir[s_djBrCur]) { djBrowse(p); micBrSync(); return; }
    snprintf(s_micDir, sizeof s_micDir, "%s", s_djPath);
    micSetFile(k, p);
    micMapSave();
    s_micBrowse = false;
}
static void micBrowseBack() {                     // the joystick left: the parent folder
    djBrowseUp(); micBrSync();
}
// ---- the play: SOLO, FILE (the queue) ----
static void micPlaySlot(int k);
static uint32_t micWinMs(int k) {                 // the window's duration as played (its pitch changes the speed)
    const MicSlot& m = s_micSlot[k];
    const float ms = (float)audioKeyLengthMs((uint8_t)k) * fminf(m.len, 1.0f - m.f0) / exp2f(m.semis / 12.0f);
    return (uint32_t)fmaxf(ms, 20.0f);
}
static void micQStart() {                         // the head plays, once (in its direction), to its window's end
    if (!s_micQn) return;
    const int k = s_micQ[s_micQh];
    MicSlot& m = s_micSlot[k];
    if (!micHas(k) || !audioKeyLoaded((uint8_t)k)) { s_micQEnd = millis() + 50; return; }
    const uint8_t mode = m.mode; m.mode &= 1;      // (a loop key plays once in the queue)
    micPlaySlot(k);
    m.mode = mode;
    s_micQEnd = millis() + micWinMs(k);
}
static void micQClear() {
    if (s_micQn) for (int i = 0; i < s_micQn; i++) audioStopKey(s_micQ[i]);
    s_micQn = s_micQw = s_micQh = 0;
}
static void micQAdd(int k) {                      // a key joins the loop (the oldest overwritten when 16 are queued)
    const bool was = s_micQn == 0;
    if (s_micQn < 16) s_micQ[s_micQn++] = (uint8_t)k;
    else s_micQ[s_micQw++ % 16] = (uint8_t)k;
    if (was) { s_micQh = 0; s_micQw = 0; micQStart(); }
}
static void micQTick() {
    if (s_micPlay != 2 || !s_micQn || (int32_t)(millis() - s_micQEnd) < 0) return;
    s_micQh = (uint8_t)((s_micQh + 1) % s_micQn);
    micQStart();
}

static CtrlLabels micLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"PAGE", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "ECOUTE", "REC", "FX", "OPTIONS"};
    if (s_micPage == 1) return {"PAGE", "GAIN", "NIVEAU", "ANTI-BRUIT", "ANTI-LARSEN", "ECOUTE", "REC", "FX", "OPTIONS"};
    return {"PAGE", "DEBUT", "FIN", "VITESSE", "PITCH", "ECOUTE", "REC", "FX", "OPTIONS"};
}
static void micEnter(uint8_t prev) {
    (void)prev;
    audioKeysBorrow();
    audioKeysSetBus(0, MIC_SLOTS, 3);             // the keys through the pitch shifter (K4)
    audioClearAllKeys();
    micMapLoad();
    for (int k = 0; k < MIC_SLOTS; k++) micLoadSlot(k);
    memset(s_micHeld, 0, sizeof s_micHeld);
    s_micArm = false;
    micApply();
}
static void micExit(uint8_t next) {
    (void)next;
    micRecStop();
    s_micDelAsk = false; s_micBrowse = false; s_micOpt = false;
    s_micReqStart = -1; s_micReqBrowse = -1; s_micReqStop = false;
    micQClear();
    if (s_micDirty) micMapSave();
    s_micMon = false; s_micArm = false;
    audioInputSetMonitor(0.0f);
    audioInputSetGate(0.0f, 1.0f);   // (LOOP / DUO take the input as it comes)
    audioStopAllSamples();
    audioKeysSetBus(0, MIC_SLOTS, 0);
    audioKeyPitchShift(0.0f);
    audioKeysReturn();
}
static void micPlay() { s_micMon = !s_micMon; s_micPage = 1; micApply(); }   // F1 / PLAY: the monitor, K1-K4 on the input (2026-12-07)
static void micButton(uint8_t btn, bool pressed) {
    if (!pressed) return;
    if (s_micDelAsk) { s_micDelAsk = false; return; }   // the delete asked: any other button cancels
    if (btn == 1) {   // F2: the REC mode (2026-12-06: an empty key then records; off: it opens the files); a take running: ended, REC off
        s_micBrowse = false;
        if (s_micRec || s_micReqStart >= 0) { s_micReqStop = true; s_micArm = false; }
        else s_micArm = !s_micArm;
    }
    else if (btn == 3) { if (s_micBrowse) s_micBrowse = false; else s_micOpt = !s_micOpt; }   // F4: the options (the files open: closed)
}
static void micPlaySlot(int k) {
    const MicSlot& m = s_micSlot[k];
    if (s_micPlay == 1) for (int i = 0; i < MIC_SLOTS; i++) if (i != k) audioStopKey((uint8_t)i);   // SOLO: the others stop
    audioKeyPitchShift((float)m.shift);           // (one shifter: the key played last sets it)
    const float f1 = fminf(1.0f, m.f0 + m.len);
    audioPlayKeyWin((uint8_t)k, 0.9f, m.f0, f1, m.mode >= 2, m.mode & 1, (float)m.semis, m.boost);
}
// ---- the encoders, B1-B3 (HWV2) ----
// The view on the selected key: its window +-25 % (a shorter window, a deeper zoom), at least 20 ms wide, within the sample. The
// joystick's Y zooms further (2026-12-02, the owner: "le zoom défilant dans STONE et MICRO aussi": x2 .. x16, s_micZoom): the view then
// follows the playhead while the key sounds, else sits on the edge last moved (s_micEdge: the start / the end).
// ---- F4: the options (2026-12-06, the owner: "F4 qui sert à sélectionner les options : [...] l'entrée 1 ou 2, le gain des micros, le mode
// de lecture (à la file, ou en solo [...]) [...] on pourra changer la globalité des modes de lecture via le menu de F4") ----
// B turned / the joystick's Y: the line; A turned / the joystick's X: its value; B pushed: the next value (the last line: the files)
enum { MO_IN, MO_CHAN, MO_GAIN, MO_NR, MO_PLAY, MO_LOOPALL, MO_REVALL, MO_FILE, MO_CLEAR, MO_N };
static bool micOptPush(int i) { return i == MO_FILE || i == MO_CLEAR; }   // (an action: B pushed only, not a turn)
static int micAllBits(uint8_t bit) {               // the full keys: 1 all have the bit, 0 none, -1 mixed (or none full)
    int on = 0, n = 0;
    for (int k = 0; k < MIC_SLOTS; k++) if (micHas(k)) { n++; on += (s_micSlot[k].mode & bit) ? 1 : 0; }
    return !n ? 0 : on == n ? 1 : on == 0 ? 0 : -1;
}
static void micOptChange(int d) {
    switch (s_micOptCur) {
        case MO_IN: s_micIn = s_micIn == 1 ? 2 : 1; micApply(); break;
        case MO_CHAN: s_micChan = (uint8_t)((s_micChan + (d > 0 ? 1 : 2)) % 3); micApply(); break;
        case MO_GAIN: s_micGain = (uint8_t)grvClamp((int)s_micGain + 3 * d, 0, 60); micApply(); break;
        case MO_NR: s_micNr = grvClamp(roundf(s_micNr * 10.0f + d) / 10.0f, 0.0f, 1.0f); micApply(); break;
        case MO_PLAY: s_micPlay = (uint8_t)((s_micPlay + (d > 0 ? 1 : 2)) % 3); micQClear(); break;
        case MO_LOOPALL: case MO_REVALL: {   // every full key, at once
            const uint8_t bit = s_micOptCur == MO_LOOPALL ? 2 : 1;
            const bool on = micAllBits(bit) != 1;
            for (int k = 0; k < MIC_SLOTS; k++) if (micHas(k)) { if (on) s_micSlot[k].mode |= bit; else s_micSlot[k].mode &= (uint8_t)~bit; }
            s_micDirty = true;
            break;
        }
        case MO_FILE: s_micOpt = false; micBrowseOpen(s_micSel); break;   // the selected key's file replaced
        case MO_CLEAR: {   // VIDER LA GRILLE (2026-12-11, the owner: "ajoute-le aussi dans le menu F4"): B3 held's "RETIRER TOUT ?", B3 confirms
            if (s_micRec) break;
            bool any = false; for (int k = 0; k < MIC_SLOTS; k++) any |= micHas(k);
            if (any) { s_micDelAsk = 2; s_micBrowse = false; s_micOpt = false; } else msgShow("SAMPLE", "AUCUN SAMPLE");
            break;
        }
    }
}
static void micOptValue(int i, char* o, size_t n) {
    static const char* const kCh[3] = {"GAUCHE", "DROITE", "G + D"};
    static const char* const kPl[3] = {"TENU", "SOLO", "A LA SUITE"};
    switch (i) {
        case MO_IN: snprintf(o, n, "%d", s_micIn); break;
        case MO_CHAN: snprintf(o, n, "%s", kCh[s_micChan % 3]); break;
        case MO_GAIN: snprintf(o, n, "+%d dB", s_micGain); break;
        case MO_NR: micNrStr(o, n); break;
        case MO_PLAY: snprintf(o, n, "%s", kPl[s_micPlay % 3]); break;
        case MO_LOOPALL: { const int a = micAllBits(2); snprintf(o, n, "%s", a == 1 ? "LOOP" : a == 0 ? "1 FOIS" : "MIXTE"); break; }
        case MO_REVALL: { const int a = micAllBits(1); snprintf(o, n, "%s", a == 1 ? "REVERSE" : a == 0 ? "NORMAL" : "MIXTE"); break; }
        case MO_CLEAR: { int c = 0; for (int k = 0; k < MIC_SLOTS; k++) c += micHas(k); snprintf(o, n, "(%d)", c); break; }   // (the keys holding a sound)
        default: snprintf(o, n, "> %d", s_micSel + 1); break;
    }
}
static const char* const kMicOptName[MO_N] = {"ENTREE", "CANAL", "GAIN", "ANTI-BRUIT", "JEU", "TOUTES:", "TOUTES:", "FICHIER TOUCHE", "VIDER LA GRILLE"};

static uint8_t s_micZoom = 0, s_micEdge = 0;
static void micView(const MicSlot& m, float* v0, float* v1) {
    const float f1 = fminf(1.0f, m.f0 + m.len);
    const float ms = (float)audioKeyLengthMs(s_micSel);
    const float minW = ms > 0.0f ? fminf(1.0f, 20.0f / ms) : 0.01f;
    float w = fmaxf((f1 - m.f0) * 1.5f, minW);
    float a = (m.f0 + f1) * 0.5f - w * 0.5f;
    if (s_micZoom) {
        w = fmaxf(w / (float)(1 << s_micZoom), minW);
        const float p = audioKeyPlayFrac(s_micSel);
        a = (p >= 0.0f ? p : s_micEdge ? f1 : m.f0) - w * 0.5f;
    }
    if (w > 1.0f) w = 1.0f;
    a = constrain(a, 0.0f, 1.0f - w);
    *v0 = a; *v1 = a + w;
}
static void micEnc(int ea, int eb) {   // A: the start, B: the end, a pixel of the view a detent (8 turned fast)
    if (s_micDelAsk) { s_micDelAsk = false; return; }
    if (s_micBrowse) { micBrMove(eb + ea * 6); return; }   // the files: B a line, A six
    if (s_micOpt) {                                         // the options: B the line, A the value
        if (eb) s_micOptCur = (uint8_t)grvClamp((int)s_micOptCur + eb, 0, MO_N - 1);
        if (ea && !micOptPush(s_micOptCur)) for (int i = 0; i < (ea > 0 ? ea : -ea) && i < 12; i++) micOptChange(ea > 0 ? 1 : -1);   // (a fast turn: several steps)
        return;
    }
    MicSlot& m = s_micSlot[s_micSel];
    if (!micHas(s_micSel) || s_micRec) return;
    float v0, v1; micView(m, &v0, &v1);
    const float px = (v1 - v0) / 128.0f;
    const float ms = (float)audioKeyLengthMs(s_micSel);
    const float minLen = ms > 0.0f ? fminf(0.5f, 10.0f / ms) : 0.01f;   // 10 ms
    static uint32_t lastA = 0, lastB = 0;
    const uint32_t now = millis();
    float end = fminf(1.0f, m.f0 + m.len);
    if (ea) {
        const float k = (abs(ea) > 1 || now - lastA < 40) ? 8.0f : 1.0f; lastA = now; s_micEdge = 0;
        m.f0 = constrain(m.f0 + ea * px * k, 0.0f, end - minLen);
    }
    if (eb) {
        const float k = (abs(eb) > 1 || now - lastB < 40) ? 8.0f : 1.0f; lastB = now; s_micEdge = 1;
        end = constrain(end + eb * px * k, m.f0 + minLen, 1.0f);
    }
    m.len = end - m.f0;
    s_micDirty = true;
    if (s_micHeld[s_micSel]) micPlaySlot(s_micSel);   // a held key: heard at once
}
static void micPageToggle() {   // encoder B's push (the files: the line picked)
    if (s_micDelAsk) { s_micDelAsk = false; return; }
    if (s_micBrowse) { micBrowsePick(); return; }
    if (s_micOpt) { micOptChange(1); return; }
    s_micPage ^= 1;
}
static void micDelete() {
    s_micDelAsk = false;
    MicSlot& m = s_micSlot[s_micSel];
    if (!micHas(s_micSel)) return;
    audioUnloadKey(s_micSel);
    const bool file = m.take == MIC_FILE;        // a card's file: only taken off the key (never removed from the card)
    if (!file) { char p[24]; micTakePath(m.take, p, sizeof p); if (sdReady) SD.remove(p); }   // (its .smp in the cache: unused)
    m = MicSlot{};
    micMapSave();
    msgShow("SAMPLE", file ? "RETIRE" : "SUPPRIME");
}
static void micClearAll() {   // B3 held, then B3 (2026-12-07, the owner: "retirer tous les samples assignés"): every key emptied, no file removed
    s_micDelAsk = 0;
    micQClear();
    audioStopAllSamples();
    int n = 0;
    for (int k = 0; k < MIC_SLOTS; k++) if (micHas(k)) { audioUnloadKey((uint8_t)k); s_micSlot[k] = MicSlot{}; n++; }
    if (n) micMapSave();
    msgShow("SAMPLE", n ? "TOUT RETIRE" : "AUCUN SAMPLE");
}
static bool micModeBtn(int i, char* lbl, size_t n, bool act) {   // B1 loop, B2 reverse (the selected key), B3 delete (hwv2ModeBtn())
    MicSlot& m = s_micSlot[s_micSel];
    if (i == 0 || i == 1) {   // (2026-12-06, the owner: "B1 et B2 qui serviront à sélectionner NORMAL/LOOP et NORMAL/REVERSE")
        if (act) {
            if (s_micDelAsk) s_micDelAsk = false;
            else { m.mode ^= (uint8_t)(i == 0 ? 2 : 1); s_micDirty = true; s_micLivePending = true; }
        }
        if (i == 0) snprintf(lbl, n, "%s", (m.mode & 2) ? "LOOP" : "1 FOIS");
        else snprintf(lbl, n, "%s", (m.mode & 1) ? "REVERSE" : "NORMAL");
        return true;
    }
    if (i == 2) {
        if (act) { if (s_micDelAsk == 2) micClearAll(); else if (s_micDelAsk) micDelete(); else if (micHas(s_micSel) && !s_micRec) { s_micDelAsk = 1; s_micBrowse = false; } }
        snprintf(lbl, n, "%s", s_micDelAsk ? "CONFIRMER" : m.take == MIC_FILE ? "RETIRER" : "SUPPR");
        return true;
    }
    return false;
}
static void micBtnHold(int i, bool on) {   // B1..B3 held 0.5 s (main.cpp's hwv2QuickTick()): B3 asks to empty every key; B1 / B2 as pressed
    if (!on) return;
    if (i == 2) {
        if (s_micRec) return;
        bool any = false; for (int k = 0; k < MIC_SLOTS; k++) any |= micHas(k);
        if (any) { s_micDelAsk = 2; s_micBrowse = false; s_micOpt = false; } else msgShow("SAMPLE", "AUCUN SAMPLE");
        return;
    }
    char l[12]; micModeBtn(i, l, sizeof l, true);
}
static void micKey(uint8_t row, uint8_t col, bool pressed) {   // (the keys' task: no card work here, see s_micReqStart)
    const int k = micSlotOf(row, col);
    if (k < 0) return;
    if (pressed && s_micDelAsk) { s_micDelAsk = false; return; }   // the delete asked: a key cancels it (and plays nothing)
    if (pressed && s_micBrowse) {                  // the files open: the same key closes them, another is handled as below
        s_micBrowse = false;
        if (k == s_micBrKey) { s_micSel = (uint8_t)k; return; }
    }
    const int recK = s_micReqStart >= 0 ? s_micReqStart : s_micRec ? s_micRecSlot : -1;   // the key recording (or about to)
    if (pressed) {
        s_micSel = (uint8_t)k;
        s_micPage = 0;                             // K1-K4 on the key (2026-12-07, the owner: "quand je clique sur n'importe quel sample")
        s_micHeld[k] = true;
        s_micKeyMs = millis();
        if (recK >= 0) {
            if (k == recK) { if (s_micLatch) s_micReqStop = true; return; }   // a latched take: its key again stops it
            // another key (2026-12-05, the owner: "si j'appuie sur un autre bouton, ça fini d'enregister l'ancien et que ça commence
            // l'enregistrement du nouveau"): the take ends; an empty key records next, a full one plays
            s_micReqStop = true;
            if (!micHas(k)) { s_micReqStart = (int8_t)k; return; }
        } else if (!micHas(k)) {                   // an empty key: REC on (F2) records on it, else the files (their first line: the input)
            if (s_micArm) s_micReqStart = (int8_t)k; else s_micReqBrowse = (int8_t)k;
            return;
        }
        if (s_micPlay == 2) { micQAdd(k); return; }    // SUITE: queued
        micPlaySlot(k);
    } else {
        s_micHeld[k] = false;
        if (k == recK && !s_micLatch) {
            if (s_micReqStart == k) return;       // (not started yet: released, it starts latched, micTick())
            if (millis() - s_micKeyMs < 400) s_micLatch = true;   // a tap: it records on, until the key or F2
            else s_micReqStop = true;
            return;
        }
        if (s_micPlay != 2) audioStopKey((uint8_t)k);   // (SUITE: the queue plays on)
    }
}
static void micPots() {
    if (s_overlay == OVERLAY_FX) { if (fxList[fxSelected].active) applyFxPots(fxSelected); return; }   // the FX menu: K1-K4 are the FX's
    if (fabsf(pots[1].rawDelta) > 0.0001f) {   // encoder A / P2: the page
        float& a = potAcc(1, MODE_MICRO * 4096); a += pots[1].rawDelta * 12.5f;
        if (a >= 1.0f || a <= -1.0f) { a = 0; s_micPage ^= 1; }
    }
    if (s_micPage == 1) {
        if (fabsf(pots[3].rawDelta) > 0.0001f) {   // K1: the gain, 3 dB a step
            float& a = potAcc(3, MODE_MICRO * 4096); a += pots[3].rawDelta * 20.0f;
            while (a >= 1.0f) { a -= 1.0f; if (s_micGain <= 57) s_micGain += 3; }
            while (a <= -1.0f) { a += 1.0f; if (s_micGain >= 3) s_micGain -= 3; }
            micApply();
        }
        if (fabsf(pots[4].rawDelta) > 0.0001f) { s_micMonLvl = constrain(s_micMonLvl + pots[4].rawDelta, 0.0f, 1.0f); micApply(); }
        if (fabsf(pots[5].rawDelta) > 0.0001f) { s_micNr = grvClamp(s_micNr + pots[5].rawDelta, 0.0f, 1.0f); micApply(); }   // K3: the noise
        if (fabsf(pots[6].rawDelta) > 0.0001f) {   // K4: the monitor's low-pass
            float& a = potAcc(6, MODE_MICRO * 4096); a += pots[6].rawDelta * (float)(kMicToneN + 2);   // a margin: the whole travel reaches both ends after the catch
            while (a >= 1.0f) { a -= 1.0f; if (s_micTone < kMicToneN - 1) s_micTone++; }
            while (a <= -1.0f) { a += 1.0f; if (s_micTone > 0) s_micTone--; }
            micApply();
        }
        return;
    }
    MicSlot& m = s_micSlot[s_micSel];
    bool ch = false;
    if (fabsf(pots[3].rawDelta) > 0.0001f) {   // K1: the start; the end stays where it was while it can
        const float end = fminf(1.0f, m.f0 + m.len);
        m.f0 = constrain(m.f0 + pots[3].rawDelta, 0.0f, 0.99f);
        m.len = constrain(end - m.f0, 0.01f, 1.0f - m.f0);
        ch = true;
    }
    if (fabsf(pots[4].rawDelta) > 0.0001f) { m.len = constrain(m.len + pots[4].rawDelta, 0.01f, 1.0f - m.f0); ch = true; }   // K2: the end (the start stays)
    if (fabsf(pots[5].rawDelta) > 0.0001f) {   // K3: the speed (pitch and duration together), -12..+12 semitones
        float& a = potAcc(5, MODE_MICRO * 4096 + 1 + s_micSel); a += pots[5].rawDelta * 24.0f;
        while (a >= 1.0f) { a -= 1.0f; if (m.semis < 12) m.semis++; }
        while (a <= -1.0f) { a += 1.0f; if (m.semis > -12) m.semis--; }
        ch = true;
    }
    if (fabsf(pots[6].rawDelta) > 0.0001f) {   // K4: the pitch shifter, -12..+12 semitones, the duration kept (2026-12-05, the owner:
        // "remplacé cette option déja assuré par B1 pour une option de pitch shiffter"; the mode is B1's)
        float& a = potAcc(6, MODE_MICRO * 4096 + 1 + s_micSel); a += pots[6].rawDelta * 24.0f;
        while (a >= 1.0f) { a -= 1.0f; if (m.shift < 12) m.shift++; }
        while (a <= -1.0f) { a += 1.0f; if (m.shift > -12) m.shift--; }
        ch = true;
    }
    if (!ch) return;
    s_micDirty = true;
    s_micLivePending = true;   // a sounding key follows (micLiveSend(): live, not started again: K1-K3 moved while it played glitched, 2026-12-05)
}
// The selected key's settings to it while it sounds, at most every 30 ms and only once a change waits: its window, pitch and direction
// live (audioKeyWin(), trig false, liveWindow: the Pads voice keeps its playhead; the window moves through STONE's crossfade), the shift.
// Before, each knob pass started the key again (an attack each 10 ms, and a burst of commands into the engine's 32-deep queue).
static void micLiveSend() {
    static uint32_t last = 0;
    if (!s_micLivePending || millis() - last < 30) return;
    s_micLivePending = false; last = millis();
    const int k = s_micSel;
    const MicSlot& m = s_micSlot[k];
    if (!micHas(k) || s_micRec) return;
    audioKeyPitchShift((float)m.shift);
    if (audioKeyPlayFrac((uint8_t)k) < 0.0f) return;   // (silent: its next play takes them)
    const float f1 = fminf(1.0f, m.f0 + m.len);
    audioKeyWin((uint8_t)k, 0.9f, m.f0, f1, -1.0f, m.mode >= 2, m.mode & 1, (float)m.semis, m.boost, false, true);
}
// The volume while keys sound (2026-12-07, the owner: "manque de synchronicité entre la lecture du sample et le volume master [...] changer
// le volume en même temps qu'on joue un sample"): a key's gain is in its blob, taken at its start; a change of the master volume (or the
// samples' level) is sent to the sounding keys live, every 30 ms at most, 6 keys a pass (the engine's queue is 32 deep); the monitor too.
static void micVolFollow() {
    static float last = -1.0f; static uint32_t lastMs = 0; static uint8_t next = 0; static bool pend = false;
    const float lv = audioMasterVolume() * audioSampleLevel();
    if (fabsf(lv - last) > 0.0005f) { last = lv; pend = true; if (s_micMon) micApply(); }
    if (!pend || millis() - lastMs < 30) return;
    lastMs = millis();
    int sent = 0, k = next;
    for (int i = 0; i < MIC_SLOTS && sent < 6; i++, k = (k + 1) % MIC_SLOTS) {
        if (!micHas(k) || (s_micRec && k == s_micRecSlot) || audioKeyPlayFrac((uint8_t)k) < 0.0f) continue;
        const MicSlot& m = s_micSlot[k];
        audioKeyWin((uint8_t)k, 0.9f, m.f0, fminf(1.0f, m.f0 + m.len), -1.0f, m.mode >= 2, m.mode & 1, (float)m.semis, m.boost, false, true);
        sent++;
    }
    next = (uint8_t)k;
    if (sent < 6) pend = false;                    // (all sent; else the rest at the next pass)
}
static void micToneStr(char* out, size_t n) {
    const uint16_t hz = kMicToneHz[s_micTone];
    if (!hz) snprintf(out, n, "OFF"); else if (hz >= 1000) snprintf(out, n, "%.1fk", hz / 1000.0f); else snprintf(out, n, "%u", hz);
}
// K1..K4's values for the catch (potLive())
static bool micPotLive(int i, char* out, size_t n, float* norm) {
    if (s_micPage == 1) {
        switch (i) {
            case 0: snprintf(out, n, "+%ddB", s_micGain); *norm = s_micGain / 60.0f; return true;
            case 1: snprintf(out, n, "%d%%", (int)lroundf(s_micMonLvl * 100.0f)); *norm = s_micMonLvl; return true;
            case 2: micNrStr(out, n); *norm = s_micNr; return true;
            case 3: micToneStr(out, n); *norm = s_micTone / (float)(kMicToneN - 1); return true;
            default: return false;
        }
    }
    const MicSlot& m = s_micSlot[s_micSel];
    switch (i) {
        case 0: snprintf(out, n, "%d%%", (int)lroundf(m.f0 * 100.0f)); *norm = m.f0; return true;
        case 1: { const float e = fminf(1.0f, m.f0 + m.len); snprintf(out, n, "%d%%", (int)lroundf(e * 100.0f)); *norm = e; return true; }   // the end
        case 2: snprintf(out, n, "%+d", m.semis); *norm = (m.semis + 12) / 24.0f; return true;
        default: snprintf(out, n, "%+d", m.shift); *norm = (m.shift + 12) / 24.0f; return true;
    }
}
static void micTick() {
    if (s_micReqStop) { s_micReqStop = false; micRecStop(); }   // (asked by the keys: their task does no card work)
    if (s_micReqStart >= 0) {
        const int k = s_micReqStart;
        micRecStart(k);
        s_micLatch = s_micRec && !s_micHeld[k];    // released before it started: a tap, latched
        s_micReqStart = -1;
    }
    if (s_micReqBrowse >= 0) { const int k = s_micReqBrowse; s_micReqBrowse = -1; s_micOpt = false; micBrowseOpen(k); }
    micDrain();
    micRetryTick();
    micLiveSend();
    micVolFollow();
    micQTick();
    if (s_micOpt) {   // the options: the joystick's Y the line, X the value
        static uint32_t nY = 0, nX = 0;
        const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
        const int dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0, dx = jx > 0.6f ? 1 : jx < -0.6f ? -1 : 0;
        const uint32_t now = millis();
        if (!dy) nY = 0; else if (!nY || (int32_t)(now - nY) >= 0) { s_micOptCur = (uint8_t)grvClamp((int)s_micOptCur + dy, 0, MO_N - 1); nY = now + (nY ? 150 : 350); }
        if (!dx) nX = 0; else if (!nX || (int32_t)(now - nX) >= 0) { if (!micOptPush(s_micOptCur)) micOptChange(dx); nX = now + (nX ? 150 : 350); }
        const float pk = audioInputPeak() / 32767.0f;
        s_micPeak = pk > s_micPeak ? pk : s_micPeak * 0.9f;
        return;
    }
    if (s_micBrowse) {   // the files: the joystick's Y the line, X left the parent folder, right into a folder
        static uint32_t nextY = 0, nextX = 0;
        const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
        const int dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0, dx = jx > 0.6f ? 1 : jx < -0.6f ? -1 : 0;
        const uint32_t now = millis();
        if (!dx) nextX = 0;
        else if (!nextX) {
            nextX = now;
            if (dx < 0) micBrowseBack();
            else if (s_micBrCur >= 2 && s_djBrDir[s_micBrCur - 2]) micBrowsePick();
        }
        if (!dy) nextY = 0;
        else if (!nextY || (int32_t)(now - nextY) >= 0) { micBrMove(dy); nextY = now + (nextY ? 90 : 350); }
        const float pk = audioInputPeak() / 32767.0f;
        s_micPeak = pk > s_micPeak ? pk : s_micPeak * 0.9f;
        return;
    }
    {   // the joystick's Y: the zoom (up: closer), repeated while held
        static uint32_t next = 0;
        const float jy = cachedJoyY / 64.0f;
        const int dy = jy > 0.6f ? 1 : jy < -0.6f ? -1 : 0;
        const uint32_t now = millis();
        if (!dy) next = 0;
        else if (!next || (int32_t)(now - next) >= 0) {
            s_micZoom = (uint8_t)constrain((int)s_micZoom - dy, 0, 4);
            char v[12]; if (s_micZoom) snprintf(v, sizeof v, "x%d", 1 << s_micZoom); else snprintf(v, sizeof v, "AUTO");
            msgShow("ZOOM", v);
            next = now + (next ? 300 : 400);
        }
    }
    const float pk = audioInputPeak() / 32767.0f;
    s_micPeak = pk > s_micPeak ? pk : s_micPeak * 0.9f;
}

// The screen, no popup (the owner: "pas de pop up si l'information est déjà présente sur l'écran"): the input's meter, the selected
// key's waveform with its window, the 4 knobs in their colours, the 16 keys.
// The input as an oscilloscope (2026-12-01, the owner: "une visualisation de type oscilloscope du son actuellement en entrée"), in
// y0..y0+h: 512 samples (11.6 ms) from a rising zero crossing (a still trace for a steady sound), 4 a column (their min / max), the
// height scaled to the peak (at least 1/32 of full scale: the noise stays small). Its peak (the runner's micscope).
static int s_micScopePk = 0;
static void micScope(int y0, int h) {
    static int16_t* sb = nullptr;                // (PSRAM: 3 KB)
    if (!sb && !(sb = (int16_t*)smpBigAlloc(1536 * sizeof(int16_t)))) return;
    audioInputScope(sb, 1536);
    int start = 1024 - 512, pk = 0;
    for (int i = 1; i < 1024; i++) if (sb[i - 1] < -48 && sb[i] >= 0) { start = i; break; }
    for (int i = start; i < start + 512; i++) { const int a = sb[i] < 0 ? -sb[i] : sb[i]; if (a > pk) pk = a; }
    s_micScopePk = pk;
    const int half = h / 2, mid = y0 + half;
    const float k = (float)(half - 1) / (float)(pk > 1024 ? pk : 1024);
    for (int x = 0; x < 128; x += 4) oled.drawPixel(x, mid);
    int py = -1;
    for (int x = 0; x < 128; x++) {
        int lo = 32767, hi = -32768;
        for (int j = 0; j < 4; j++) { const int v = sb[start + x * 4 + j]; if (v < lo) lo = v; if (v > hi) hi = v; }
        int y1 = mid - (int)lroundf(hi * k), y2 = mid - (int)lroundf(lo * k);
        if (py >= 0) { if (py < y1) y1 = py; if (py > y2) y2 = py; }   // joined to the previous column
        oled.drawVLine(x, y1, y2 - y1 + 1);
        py = mid - (int)lroundf((lo + hi) * 0.5f * k);
    }
}
static void micDraw(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_5x7_tf);
    {   // the header: the page, then the selected key's take (the one played last: 2026-12-05, the owner: "affiché aussi le nom du sample
        // enregistré qui est joué"), ">" while it sounds; recording: the take being written
        char nm[24] = "VIDE";
        const int k = s_micRec ? s_micRecSlot : s_micSel;
        if (s_micRec) { char p[24]; micTakePath(s_micNext, p, sizeof p); snprintf(nm, sizeof nm, "%s", p + 5); char* d = strrchr(nm, '.'); if (d) *d = 0; }
        else micSlotName(k, nm, sizeof nm);
        const bool playing = !s_micRec && audioKeyPlayFrac((uint8_t)k) >= 0.0f;
        if (s_micBrowse) snprintf(buf, bufN, "FICHIERS > TOUCHE %d", s_micBrKey + 1);
        else if (s_micOpt) snprintf(buf, bufN, "OPTIONS  (TOUCHE %d)", s_micSel + 1);
        else snprintf(buf, bufN, "%s  %d %s%s", s_micRec ? "REC" : s_micPage ? "ENTREE" : "SAMPLE", k + 1, nm, playing ? " >" : "");
        oled.drawStr(0, 7, buf);
    }
#ifndef GRVEP_HWV2
    oled.drawHLine(0, 9, 128);
    oled.drawStr(0, 40, "Pas d'entree audio");
    oled.drawStr(0, 50, "sur ce synthe.");
    return;
#endif
    if (s_micBrowse) {   // the files (an empty key, F4): the folder, then 11 lines (ENREGISTRER, DOSSIER ENTIER, the entries)
        oled.setFont(u8g2_font_4x6_tf);
        snprintf(buf, bufN, "%.31s", s_djPath);
        oled.drawStr(0, 15, buf);
        colRect(0, 8, 128, 8, GC_GREY);
        oled.setFont(u8g2_font_5x7_tf);
        int nf = 0; for (int i = 0; i < s_djBrN; i++) nf += !s_djBrDir[i];
        for (int i = 0; i < 11; i++) {
            const int e = s_micBrTop + i, y = 16 + i * 8;
            if (e >= micBrRows()) break;
            if (e == 0) snprintf(buf, bufN, "* ENREGISTRER L'ENTREE");
            else if (e == 1) snprintf(buf, bufN, "+ DOSSIER: %d FICH. > %d-%d", nf, s_micBrKey + 1, nf ? (s_micBrKey + nf < MIC_SLOTS ? s_micBrKey + nf : MIC_SLOTS) : s_micBrKey + 1);
            else snprintf(buf, bufN, s_djBrDir[e - 2] ? "[%.23s]" : " %.24s", s_djBr[e - 2]);
            if (e == s_micBrCur) { oled.drawBox(0, y, 128, 8); oled.setDrawColor(0); }
            oled.drawStr(1, y + 7, buf);
            oled.setDrawColor(1);
            colRect(0, y, 128, 8, e == 0 ? GC_RED : e == 1 ? GC_YELLOW : s_djBrDir[e - 2] ? GC_SAND : GC_CYAN);
        }
        if (!s_djBrN) oled.drawStr(4, 39, "(PAS DE FICHIER AUDIO)");
        const char* fTxt[4] = {"ECOU", "REC", "FX", "FERM"};
        const bool fOn[4] = {s_micMon, false, s_overlay == OVERLAY_FX, true};
        fKeysDraw(112, fTxt, fOn);
        oled.setFont(u8g2_font_4x6_tf);
        oled.drawStr(0, 126, "B: CHOISIR  JOY<: DOSSIER PARENT");
        colRect(0, 120, 128, 8, GC_GREY);
        return;
    }
    if (s_micOpt) {   // F4: the options, a line each
        oled.setFont(u8g2_font_5x7_tf);
        char v[20];
        for (int i = 0; i < MO_N; i++) {
            const int y = 16 + i * 10;   // (9 lines above the F row)
            micOptValue(i, v, sizeof v);
            if (i == MO_LOOPALL) snprintf(buf, bufN, "%s BOUCLE", kMicOptName[i]);
            else if (i == MO_REVALL) snprintf(buf, bufN, "%s SENS", kMicOptName[i]);
            else snprintf(buf, bufN, "%s", kMicOptName[i]);
            if (i == s_micOptCur) { oled.drawBox(0, y - 1, 128, 10); oled.setDrawColor(0); }
            oled.drawStr(2, y + 7, buf);
            oled.drawStr(126 - oled.getStrWidth(v), y + 7, v);
            oled.setDrawColor(1);
            colRect(0, y - 1, 128, 10, i <= MO_NR ? GC_LIME : i == MO_FILE ? GC_CYAN : i == MO_CLEAR ? GC_RED : GC_YELLOW);
        }
        const char* fTxt[4] = {"ECOU", "REC", "FX", "FERM"};
        const bool fOn[4] = {s_micMon, s_micArm, s_overlay == OVERLAY_FX, true};
        fKeysDraw(112, fTxt, fOn);
        if (s_micArm) colRect(32, 112, 32, 8, GC_RED);
        oled.setFont(u8g2_font_4x6_tf);
        oled.drawStr(0, 126, "B: LIGNE  A: VALEUR  CLIC B: +");
        colRect(0, 120, 128, 8, GC_GREY);
        return;
    }
    // the meter (8..15): the input's peak, -48..0 dB
    const float db = s_micPeak > 0.0001f ? 20.0f * log10f(s_micPeak) : -60.0f;
    const int w = (int)constrain((db + 48.0f) / 48.0f * 126.0f, 0.0f, 126.0f);
    oled.drawFrame(0, 9, 128, 6);
    oled.drawBox(1, 10, w, 4);
    colRect(0, 8, 80, 8, GC_GREEN); colRect(80, 8, 32, 8, GC_YELLOW); colRect(112, 8, 16, 8, GC_RED);
    // the selected key's sample (16..47): the whole take, its window solid, the rest dotted
    // the selected key's sample (16..47), zoomed on its window (micView(): the encoders' view): the window solid, the rest dotted;
    // a line above (16) shows where the view is in the whole sample, its window too
    const MicSlot& m = s_micSlot[s_micSel];
    float v0, v1; micView(m, &v0, &v1);
    const float f1w = fminf(1.0f, m.f0 + m.len), vw = v1 - v0;
    const int x0 = (int)((m.f0 - v0) / vw * 128.0f), x1 = (int)((f1w - v0) / vw * 128.0f);
    uint8_t wv[128];
    if (micHas(s_micSel) && audioKeyViewWave(s_micSel, v0, v1, wv)) {
        int vmax = 6;   // drawn stretched to the view's loudest (takes are no longer normalised, 2026-12-07: a quiet one looked flat)
        for (int x = 0; x < 128; x++) if (wv[x] > vmax) vmax = wv[x];
        for (int x = 0; x < 128; x++) {
            const int h = (int)fminf(13.0f, wv[x] * 13.0f / (float)vmax + 0.5f);
            if (x >= x0 && x < x1) oled.drawVLine(x, 33 - h, 2 * h + 1);
            else if (x % 2 == 0) { oled.drawPixel(x, 33 - h); oled.drawPixel(x, 33 + h); }
        }
        if (x0 >= 0 && x0 < 128) oled.drawVLine(x0, 18, 30);
        if (x1 > 0 && x1 <= 128) oled.drawVLine(x1 - 1, 18, 30);
        const float ph = audioKeyPlayFrac(s_micSel);                                      // the playhead (inverted)
        if (ph >= v0 && ph < v1) { oled.setDrawColor(2); oled.drawVLine((int)((ph - v0) / vw * 128.0f), 18, 31); oled.setDrawColor(1); }
        oled.drawHLine((int)(v0 * 128.0f), 16, (int)fmaxf(1.0f, vw * 128.0f));              // the view in the whole sample
        oled.drawHLine((int)(m.f0 * 128.0f), 17, (int)fmaxf(1.0f, (f1w - m.f0) * 128.0f));  // the window
        if (vw < 0.999f) {
            char zb[12]; snprintf(zb, sizeof zb, "x%.1f", 1.0f / vw);
            oled.setFont(u8g2_font_4x6_tf);
            oled.setDrawColor(0); oled.drawBox(127 - oled.getStrWidth(zb) - 1, 41, oled.getStrWidth(zb) + 2, 7); oled.setDrawColor(1);
            oled.drawStr(127 - oled.getStrWidth(zb), 47, zb);
            oled.setFont(u8g2_font_5x7_tf);
        }
    } else {
        oled.drawStr(4, 35, micHas(s_micSel) ? "CHARGEMENT..." : s_micArm ? "VIDE: TOUCHE = REC" : "VIDE: TOUCHE = FICHIERS");
    }
    if (s_micRec && s_micRecSlot == s_micSel) {   // recording: the input's oscilloscope, the time over it
        const float sec = (millis() - s_micRecMs) / 1000.0f;
        oled.setDrawColor(0); oled.drawBox(0, 16, 128, 32); oled.setDrawColor(1);
        // the take so far (its .smp's block peaks, 2048 frames each), squeezed into 128 columns as it grows; the input's scope under it
        const uint32_t nb = s_micLive.count();
        if (nb) {
            const uint8_t* bp = s_micLive.blockPeaks();
            const uint32_t span = nb < 128 ? 128 : nb;
            for (int x = 0; x < 128; x++) {
                const uint32_t a = (uint32_t)x * span / 128, e = (uint32_t)(x + 1) * span / 128;
                if (a >= nb) break;
                uint8_t pk = 0;
                for (uint32_t j = a; j < e && j < nb; j++) if (bp[j] > pk) pk = bp[j];
                const int h = pk * 6 / 255;
                oled.drawVLine(x, 29 - h, 2 * h + 1);
            }
        }
        micScope(36, 12);
        snprintf(buf, bufN, "REC %d  %02d:%04.1f%s", s_micRecSlot + 1, (int)(sec / 60.0f), fmodf(sec, 60.0f), s_micLatch ? "" : " TENU");
        oled.setFont(u8g2_font_4x6_tf);
        oled.drawStr(1, 22, buf);
        oled.setFont(u8g2_font_5x7_tf);
        colRect(0, 16, 128, 32, GC_RED);
    } else if (s_micPage == 1) {                  // page ENTREE: the input's oscilloscope
        oled.setDrawColor(0); oled.drawBox(0, 16, 128, 32); oled.setDrawColor(1);
        micScope(16, 32);
        colRect(0, 16, 128, 32, GC_LIME);
    } else colRect(0, 16, 128, 32, GC_CYAN);
    // the 4 knobs (48..79), each in its colour
    char v[16];
    for (int k = 0; k < 4; k++) {
        const int y = 48 + k * 8;
        const char* name = "-";
        v[0] = 0;
        if (s_micPage == 1) {
            static const char* const kN[4] = {"GAIN", "ECOUTE", "BRUIT", "LARSEN"};
            name = kN[k];
            if (k == 0) snprintf(v, sizeof v, "+%d dB%s", s_micGain, s_micGain > 24 ? " NUM" : "");
            else if (k == 1) snprintf(v, sizeof v, "%d%% %s", (int)lroundf(s_micMonLvl * 100.0f), s_micMon ? "ON" : "OFF");
            else if (k == 2) micNrStr(v, sizeof v);
            else if (k == 3) micToneStr(v, sizeof v);
        } else {
            static const char* const kN[4] = {"DEBUT", "FIN", "VITESSE", "PITCH"};
            name = kN[k];
            const float sec = audioKeyLengthMs(s_micSel) / 1000.0f;
            if (k == 0) snprintf(v, sizeof v, "%.2fs", m.f0 * sec);
            else if (k == 1) snprintf(v, sizeof v, "%.2fs", fminf(1.0f, m.f0 + m.len) * sec);
            else if (k == 2) snprintf(v, sizeof v, "%+d", m.semis);
            else snprintf(v, sizeof v, "%+d", m.shift);
        }
        snprintf(buf, bufN, GRV_POT_FMT " %-8s %s", GRV_POT_NUM(k), name, v);
        oled.drawStr(0, y + 7, buf);
        colRect(0, y, 128, 8, GC_POT(k));
    }
    // the 16 keys (80..111), as on the board: number and length; the selected one inverted, the recording one red
    for (int k = 0; k < MIC_SLOTS; k++) {
        const int cx = (k % 4) * 32, cy = 80 + (k / 4) * 8;
        const MicSlot& s = s_micSlot[k];
        const bool rec = s_micRec && k == s_micRecSlot;
        if (rec) snprintf(buf, bufN, "%d REC", k + 1);
        else if (micHas(k)) {
            const uint32_t ms = audioKeyLengthMs((uint8_t)k);
            if (ms) snprintf(buf, bufN, "%d %.1fs", k + 1, ms / 1000.0f);
            else snprintf(buf, bufN, "%d ...", k + 1);
        } else snprintf(buf, bufN, "%d -", k + 1);
        if (k == s_micSel || s_micHeld[k]) { oled.drawBox(cx, cy, 31, 8); oled.setDrawColor(0); }
        oled.drawStr(cx + 2, cy + 7, buf);
        oled.setDrawColor(1);
        colRect(cx, cy, 32, 8, rec ? GC_RED : s.take == MIC_FILE ? GC_CYAN : s.take >= 0 ? GC_GREEN : GC_GREY);
    }
    // F1-F4 (112..119; the owner, 2026-12-05: "ainsi que les fonction F1-4"), then what to do now (120..127)
    {
        const char* fTxt[4] = {"ECOU", s_micRec ? "STOP" : "REC", "FX", "OPT."};
        const bool fOn[4] = {s_micMon, s_micRec || s_micArm, s_overlay == OVERLAY_FX, false};
        fKeysDraw(112, fTxt, fOn);
        if (fOn[1]) colRect(32, 112, 32, 8, GC_RED);
    }
    oled.setFont(u8g2_font_4x6_tf);
    const char* hint = !sdReady ? "PAS DE CARTE"
                     : s_micRec ? (s_micLatch ? "F2 / LA TOUCHE: ARRETER" : "LACHER LA TOUCHE: ARRETER")
                     : s_micArm ? "REC: TOUCHE VIDE = ENREGISTRER"
                     : s_micPlay == 2 ? "A LA SUITE: TOUCHES EN BOUCLE" : "TOUCHE VIDE: FICHIERS  F4: OPTIONS";
    oled.drawStr(0, 126, hint);
    if (s_micDelAsk) {   // B3 pressed: the delete asked
        oled.setFont(u8g2_font_6x10_tf);
        oled.setDrawColor(0); oled.drawBox(8, 44, 112, 40); oled.setDrawColor(1);
        oled.drawFrame(8, 44, 112, 40);
        if (s_micDelAsk == 2) snprintf(buf, bufN, "RETIRER TOUT ?"); else snprintf(buf, bufN, "SUPPRIMER %d ?", s_micSel + 1);
        oled.drawStr(64 - oled.getStrWidth(buf) / 2, 58, buf);
        oled.setFont(u8g2_font_5x7_tf);
        oled.drawStr(64 - oled.getStrWidth("B3: OUI") / 2, 70, "B3: OUI");
        oled.drawStr(64 - oled.getStrWidth("AUTRE TOUCHE: NON") / 2, 79, "AUTRE TOUCHE: NON");
        colRect(8, 44, 112, 40, GC_RED);
    }
    colRect(0, 120, 128, 8, s_micArm || s_micRec || !sdReady ? GC_RED : GC_GREY);
}
static void micLeds() {
    for (int i = 0; i < NUM_LEDS; i++) leds[i] = CRGB(0, 0, 0);
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int li = crdToIdx((4 - r) * 8 + (7 - c), 0);
        const int k = micSlotOf((uint8_t)r, (uint8_t)c);
        if (li >= NUM_LEDS || k < 0) continue;
        const bool rec = s_micRec && k == s_micRecSlot;
        leds[li] = rec ? CRGB(0, 120, 0) : keyState[r][c] ? CRGB(80, 80, 80)
                 : (s_micPlay == 2 && s_micQn && s_micQ[s_micQh] == k) ? CRGB(80, 80, 0)        // FILE: the one playing, then queued
                 : (s_micPlay == 2 && memchr(s_micQ, k, s_micQn)) ? CRGB(20, 20, 0)
                 : s_micSlot[k].take == MIC_FILE ? CRGB(k == s_micSel ? 40 : 10, 0, k == s_micSel ? 60 : 14)   // (the strip: code R G swapped)
                 : micHas(k) ? CRGB(0, 0, k == s_micSel ? 60 : 14) : CRGB(0, 0, 0);
    }
}

// the test runner
int simtMicro(int k) {
    switch (k) {
        case 0: return s_micMon; case 1: return s_micRec; case 2: return s_micTakes; case 3: return s_micIn;
        case 4: return (int)s_micSamples; case 5: return (int)lroundf(s_micPeak * 1000.0f);
        case 6: return audioKeyLoaded(s_micSel);
        case 7: return s_micSel + 1;
        case 8: return s_micPage;
        case 9: return (int)lroundf(s_micSlot[s_micSel].f0 * 1000.0f);
        case 10: return (int)lroundf(s_micSlot[s_micSel].len * 1000.0f);
        case 11: return s_micSlot[s_micSel].semis;
        case 12: return s_micSlot[s_micSel].mode;
        case 15: return s_micGain;
        case 16: return kMicToneHz[s_micTone];
        case 17: return s_micScopePk;
        case 18: return s_micDelAsk;
        case 19: return (int)lroundf(s_micSlot[s_micSel].boost * 100.0f);
        case 20: return (int)lroundf(s_micNr * 100.0f);   // the noise reduction, %
        case 23: return s_micSlot[s_micSel].shift;
        case 24: return s_micBrowse;                     // the files open
        case 25: return s_micBrCur;                      // their line (0 ENREGISTRER, 1 DOSSIER, 2.. the entries)
        case 26: return s_micPlay;                       // 0 NORMAL 1 SOLO 2 FILE
        case 27: return s_micQn;                         // FILE: the keys queued
        case 28: return s_micQn ? s_micQ[s_micQh] + 1 : 0;   // FILE: the key playing (1..16)
        case 29: return s_micSlot[s_micSel].take == MIC_FILE;
        case 30: return s_micOpt;
        case 31: return s_micOptCur;
        case 33: return s_micNext + 1;                   // the next take's number (MICnnn: after the highest on the card)
        case 34: return (int)s_micRetries;                 // loads asked again (a key whose load failed)
        case 36: { int m = 0; for (int i = 0; i < MIC_SLOTS; i++) if (micHas(i)) m |= 1 << i; return m; }   // the keys holding a sound (bit k)
        case 35: { int n = 0; for (int i = 0; i < MIC_SLOTS; i++) n += micHas(i) && audioKeyLoaded((uint8_t)i); return n; }   // keys playable
        case 21: return (int)lroundf(audioInputNoise(false) * 10.0f);   // the input's noise RMS x 10 (samples), before / after the gate
        case 22: return (int)lroundf(audioInputNoise(true) * 10.0f);
        case 32: return (int)lroundf(audioInputNoiseFloor() * 10.0f);   // the gate's noise estimate (g_nf) x 10
        case 13: { int n = 0; for (const MicSlot& s : s_micSlot) n += s.take != -1; return n; }
        default: return s_micArm;
    }
}

void simtMicDir(const char* p) { snprintf(s_micDir, sizeof s_micDir, "%s", p); }   // the runner's micdir PATH
void simtMicNr(int pct) { s_micNr = grvClamp(pct / 100.0f, 0.0f, 1.0f); micApply(); }   // the runner's micnr PCT (the anti-noise)
int simtMicZoom() { return s_micZoom; }
int simtMicPlay() { const float p = audioKeyPlayFrac(s_micSel); return p < 0.0f ? -1 : (int)(p * 1000.0f); }

// ==================== GEST: SONG mode (2026-12-17, proposition 09) ====================
// The owner picked GEST as the song editor ("Dans GEST"; the common sequencer model of proposition 09 abandoned). LOOP (F2 on HWV2) cycles
// LOOP -> LIVE -> SONG. A song = an ordered list of scenes; a scene = one pattern per GEST row (DRUMS, SAMPS, FM1, DX7) and its
// length in bars (1..16). Playing, each scene plays its bars then the next (the last loops to the first), changed at a bar's start
// (as LIVE). In SONG: B1 AJOUT (a new scene after the cursor: a copy of it, or the patterns playing when the song is empty),
// B2 SUPPR (the cursor's scene), B3 MESURES (1 2 4 8 16); encoder B the cursor (stopped: its scene picked at once, so the grid and
// the sound show it); a grid key = the cursor's scene's pattern on that row (and picked, as in LOOP). The play starts at the cursor.
// Saved in projects (kPj[]'s "gestSong").

#define GEST_SONG_MAX 32
struct GestSongStep { uint8_t pat[GEST_NSEQ]; uint8_t bars; };
struct GestSong { uint8_t n; GestSongStep st[GEST_SONG_MAX]; };
static GestSong gestSong = {};
static uint8_t  gestSongCur = 0;      // the cursor (the scene edited)
static uint8_t  gestSongPos = 0;      // the scene playing
static uint8_t  gestSongBarN = 0;     // its bars played
static bool     gestSongRun = false;  // the song started with the transport
static const uint8_t kGestSongBars[] = {1, 2, 4, 8, 16};

static bool gestSongOn() { return gestPlayMode == GEST_SONG; }

// a row's pattern, set now (stopped, or the transport's start) or at this bar's start (atBar: called from the shared tick at step 0,
// before dxStepTick(), which applies DRUMS's queue at once)
static void gestSetPat(uint8_t si, uint8_t p, bool atBar) {
    if (si == 0) { if (atBar) { if (p != dxCurPat()) dxGestQueueNow(p); } else dxGestSetNow(p); return; }
    if (si == 2 || si == SEQ_FM2) {
        const uint8_t t = si == 2 ? 0 : 1;
        if (p != gestActPat[si]) seqPatSelect(si, p);
        if (drum2Playing) { fmT[t].org = seqAbsStep(); fmT[t].queued = -1; }   // (from its step 1)
        return;
    }
    seqPatSelect(si, p);
}
static void gestSongApply(uint8_t idx, bool atBar) {
    if (idx >= gestSong.n) return;
    for (uint8_t gr = 0; gr < GEST_NSEQ; gr++) gestSetPat(kGestSi[gr], gestSong.st[idx].pat[gr], atBar);
}
static void gestSongSnap(GestSongStep& s) {   // the patterns playing now
    for (uint8_t gr = 0; gr < GEST_NSEQ; gr++) s.pat[gr] = gestActive(kGestSi[gr]);
    s.bars = 1;
}

// the shared tick, at each bar's start (drum2Step == 0, after g_seqBars++), in SONG and not drilled into a mode
static void gestSongBar() {
    if (!gestSongOn() || gestSong.n == 0 || !gestSongRun) return;
    if (gestSongPos >= gestSong.n) gestSongPos = 0;
    if (++gestSongBarN < gestSong.st[gestSongPos].bars) return;
    gestSongBarN = 0;
    gestSongPos = (uint8_t)((gestSongPos + 1) % gestSong.n);
    gestSongApply(gestSongPos, true);
}
// loop(), every mode: the song starts with the transport (step 0 is not ticked at the start), stops with it
static void gestSongLoopTick() {
    static bool wasPlaying = false;
    const bool pl = drum2Playing;
    if (pl && !wasPlaying && gestSongOn() && gestSong.n) {
        gestSongPos = gestSongCur < gestSong.n ? gestSongCur : 0;
        gestSongBarN = 0; gestSongRun = true;
        gestSongApply(gestSongPos, false);
    }
    if (!pl) gestSongRun = false;
    wasPlaying = pl;
}
// a grid key (already picked by GEST's own code): the cursor's scene takes it
static void gestSongKey(uint8_t gr, uint8_t pat) {
    if (!gestSongOn() || gestSong.n == 0 || gr >= GEST_NSEQ) return;
    if (gestSongCur >= gestSong.n) gestSongCur = (uint8_t)(gestSong.n - 1);
    gestSong.st[gestSongCur].pat[gr] = pat;
}
static void gestSongCursor(int d) {
    if (gestSong.n == 0) return;
    gestSongCur = (uint8_t)grvClamp((int)gestSongCur + d, 0, gestSong.n - 1);
    if (!drum2Playing) gestSongApply(gestSongCur, false);
}
static bool gestSongEnc(int eb) {   // encoder B in SONG: the cursor
    if (!gestSongOn() || !eb) return false;
    gestSongCursor(eb);
    return true;
}
static bool gestSongModeBtn(int i, char* lbl, size_t n, bool act) {
    if (!gestSongOn()) { snprintf(lbl, n, "-"); return true; }
    if (i == 0) {
        snprintf(lbl, n, "AJOUT");
        if (act) {
            if (gestSong.n >= GEST_SONG_MAX) { msgShow("SONG", "PLEINE"); return true; }
            GestSongStep s;
            if (gestSong.n == 0) gestSongSnap(s); else s = gestSong.st[gestSongCur];
            const uint8_t at = gestSong.n == 0 ? 0 : (uint8_t)(gestSongCur + 1);
            for (int k = gestSong.n; k > at; k--) gestSong.st[k] = gestSong.st[k - 1];
            gestSong.st[at] = s; gestSong.n++;
            if (gestSongRun && gestSongPos >= at && gestSong.n > 1 && at <= gestSongPos) gestSongPos++;
            gestSongCur = at;
        }
        return true;
    }
    if (i == 1) {
        snprintf(lbl, n, "SUPPR");
        if (act && gestSong.n) {
            const uint8_t at = gestSongCur;
            for (int k = at; k + 1 < gestSong.n; k++) gestSong.st[k] = gestSong.st[k + 1];
            gestSong.n--;
            if (gestSongRun && gestSongPos > at) gestSongPos--;
            if (gestSongPos >= gestSong.n) { gestSongPos = 0; gestSongBarN = 0; }
            if (gestSongCur >= gestSong.n && gestSongCur) gestSongCur--;
            if (gestSong.n && !drum2Playing) gestSongApply(gestSongCur, false);
        }
        return true;
    }
    snprintf(lbl, n, "MESURES");
    if (act && gestSong.n) {
        uint8_t& b = gestSong.st[gestSongCur].bars;
        int k = 0; while (k < 5 && kGestSongBars[k] != b) k++;
        b = kGestSongBars[(k + 1) % 5];
    }
    return true;
}
// the list under GEST's grid (y0: its top; lines of 7 px), the cursor framed, the scene playing marked ">"
static void gestSongDraw(int y0, int lines) {
    char b[40];
    oled.setFont(u8g2_font_4x6_tf);
    if (gestSong.n == 0) { oled.drawStr(0, y0 + 6, "SONG VIDE  B1: AJOUT"); return; }
    int first = gestSongCur - lines / 2;
    if (first > gestSong.n - lines) first = gestSong.n - lines;
    if (first < 0) first = 0;
    for (int l = 0; l < lines && first + l < gestSong.n; l++) {
        const int k = first + l, y = y0 + l * 7;
        const GestSongStep& s = gestSong.st[k];
        const bool playing = gestSongRun && k == gestSongPos;
        snprintf(b, sizeof b, "%c%02d D%d S%d F%d X%d  x%d", playing ? '>' : ' ', k + 1, s.pat[0] + 1, s.pat[1] + 1, s.pat[2] + 1, s.pat[3] + 1, s.bars);
        oled.drawStr(0, y + 6, b);
        if (k == gestSongCur) { oled.setDrawColor(2); oled.drawBox(0, y, 128, 7); oled.setDrawColor(1); }
        if (playing) colRect(0, y, 128, 7, GC_GREEN, GC_UNSET);
    }
}
// the runner: 0 scenes, 1 the cursor + 1, 2 the scene playing + 1 (0: not running), 3 the cursor's bars, 4 the play mode (0 LOOP 1 LIVE 2 SONG)
uint32_t simtGestSong(int k) {
    switch (k) {
        case 0: return gestSong.n;
        case 1: return gestSong.n ? gestSongCur + 1u : 0u;
        case 2: return gestSongRun ? gestSongPos + 1u : 0u;
        case 3: return gestSong.n ? gestSong.st[gestSongCur].bars : 0u;
        case 4: return (uint32_t)gestPlayMode;
    }
    return 0;
}

// ==================== THE TRACKS' CACHE: WHEN (2026-12-27) ====================
// The policy of src/freeze.inc (included at the end of main.cpp). For each unit (FM1, DX7, RACK, SERUM, SIREN, the drums) while the shared
// clock plays:
//  - its loop's length in steps and a signature of all that makes its sound (pattern, instrument, knobs, octave, BPM, groove...): frzInfo().
//    Anything that moves changes the signature, so a loop can never be stale: no edit has to be reported here.
//  - the same signature and no key played for a bar: the loop is recorded (one turn), in the mode itself too, so it is ready on the way out;
//  - out of its mode and the load high (AUTO), or always (TOUJOURS): the loop is heard, its sequencer stops asking for notes (frzMuted());
//  - its mode entered again: its notes start at the next step, the ones already held caught up (chase), unheard until the bar's end (WARM):
//    then the engine takes over. A key, a knob, another pattern, a BPM: at once.
// PARAM's CACHE PISTES: AUTO / TOUJOURS / NON (g_set.cache).
struct FrzUi { uint32_t sig; uint32_t since; uint32_t capSig; float phase0; float spb; uint8_t bars; uint8_t phase; bool stereo, used; uint32_t retryMs; float err; uint8_t errN; uint8_t warmBar; };
enum { FRP_LIVE, FRP_CAP, FRP_READY, FRP_ON, FRP_WARM, FRP_DROP };            // (ON: heard; DROP: given back, waiting for the audio task)
static FrzUi  s_fz[FRZ_UNITS];
static float  s_fzBarMs = 0.0f;                    // the last whole bar's length on the grid (0: none yet)
static unsigned long s_fzBarAt = 0;                // the current bar's start on the grid
static uint32_t s_fzBar = 0, s_fzTouch = 0, s_fzKillAt = 0, s_fzNextOn = 0, s_fzHotMs = 0, s_fzSwaps = 0;
static uint8_t  s_fzKill = 0, s_fzUnmute = 0;
static uint32_t frzHash(uint32_t h, const void* p, size_t n) {
    const uint8_t* b = (const uint8_t*)p;
    for (; n >= 4; n -= 4, b += 4) { uint32_t w; memcpy(&w, b, 4); h = (h ^ w) * 16777619u; h ^= h >> 15; }
    for (; n; n--, b++) h = (h ^ *b) * 16777619u;
    return h;
}
template <class T> static uint32_t frzMix(uint32_t h, const T& v) { return frzHash(h, &v, sizeof v); }
static int frzGcd(int a, int b) { while (b) { const int t = a % b; a = b; b = t; } return a; }
static int frzLcm(int a, int b) { return a / frzGcd(a, b) * b; }

// PISTES (src/modes/tracks.inc): the unit's mode is not one of the project's
static bool frzGated(int u) { static const uint8_t kM[FRZ_UNITS] = {MODE_FELUCA, MODE_FELUCA, MODE_RACK, MODE_SERUM, MODE_SIREN, MODE_COUNT, MODE_ONDE}; return kM[u] != MODE_COUNT && psGated(kM[u], u == FRZ_U_DX7); }
// The unit's loop: steps (0: silent, or not a loop: left alone), its signature.
static int frzInfo(int u, uint32_t* sig) {
    uint32_t h = 2166136261u ^ (uint32_t)u;
    h = frzMix(h, bpm); h = frzMix(h, g_set.groove); h = frzMix(h, g_set.swing); h = frzMix(h, g_set.human); h = frzMix(h, audioSampleRate());
    const bool arp = arTgtOk();                     // the arpeggiator turns its target's pattern into something else
    rack_t* rk = audioRack();
    if (rk) for (int i = 0; i < rk->count; i++) {   // a mode placed in the rack, the input in it: heard through RACK, not a loop of its own
        const int t = rk->slot[i].type;
        if (rk->slot[i].cut) continue;
        if (u == FRZ_U_RACK && (rack_is_mode_module(t) || t == MOD_INPUT)) return 0;
        if ((t == MOD_MFM1 && u == FRZ_U_FM1) || (t == MOD_MDX7 && u == FRZ_U_DX7) || (t == MOD_MSIREN && u == FRZ_U_SIREN) || ((t == MOD_MDRUMS || t == MOD_MMPC) && u == FRZ_U_DRUMS)) return 0;
    }
    if (frzGated(u)) return 0;                       // (PISTES: a mode left out plays nothing; the drums: each in its own *Frz())
    int steps = 0;
    switch (u) {
        case FRZ_U_FM1: case FRZ_U_DX7: {
            const uint8_t t = u == FRZ_U_DX7;
            if (fm1IsKit(fmT[t].inst) || (arp && s_arTgtMode == MODE_FELUCA && s_arTgtEd == t)) return 0;
            const int n = fmLen(t); const Fm1Step* P = fmPatOf(t);
            bool any = false;
            for (int s = 0; s < n && !any; s++) any = fm1StepHasNote(P[s]);
            if (!any) return 0;
            h = frzHash(h, P, sizeof(Fm1Step) * n); h = frzMix(h, fmT[t].inst); h = frzMix(h, fmT[t].org); h = frzMix(h, gestSeqVol[fmSi(t)]);
            const int o = fmOct(t); h = frzMix(h, o);
            for (int k = 0; k < 4; k++) { const int v = audioFeKnobValue(k, t); h = frzMix(h, v); }
            steps = n; break;
        }
        case FRZ_U_ONDE:
            if ((arp && s_arTgtMode == MODE_ONDE) || !(steps = ondeseq::rkFrz(h))) return 0;
            { const int o = noteMap.getOctave(); h = frzMix(h, o); }
            h = frzHash(h, odPatch, sizeof odPatch);
            break;
        case FRZ_U_RACK: case FRZ_U_SERUM: {
            const bool se = u == FRZ_U_SERUM;
            if (arp && s_arTgtMode == (se ? MODE_SERUM : MODE_RACK)) return 0;
            steps = se ? serseq::rkFrz(h) : rkFrz(h);
            if (!steps) return 0;
            const int o = noteMap.getOctave(); h = frzMix(h, o);
            if (se) h = frzHash(h, sePatch, sizeof sePatch);
            else { if (!rk) return 0; h = frzHash(h, rk, sizeof *rk); h = frzHash(h, audioRackParams(), sizeof(synth_params_t)); }
            break;
        }
        case FRZ_U_SIREN: {
            if (!srMem) return 0;
            const int n = srLen(); bool any = false;
            for (int p = 0; p < SR_PADS; p++) for (int s = 0; s < n; s++) any |= srMem->on[srCur][p][s] != 0;
            if (!any) return 0;
            h = frzHash(h, srMem->on[srCur], sizeof srMem->on[srCur]); h = frzHash(h, srMem->pad, sizeof srMem->pad); h = frzMix(h, srOrg);
            h = frzMix(h, srDlyMs); h = frzMix(h, srFb); h = frzMix(h, srTone); h = frzMix(h, srRvb);
            steps = n; break;
        }
        default: {                                   // DRUMS, DRUMS2, MPC, MPC2: all on one bus, one loop for those that play
            for (int p = 0; p < DRUM2_PADS; p++) for (int s = 0; s < DR2_STEPS; s++) if (drum2SeqVel[p][s]) return 0;   // (the old DRUM2: not followed)
            const int a[4] = {dxFrz(h), dx2::dxFrz(h), mpFrz(h), dx2::mpFrz(h)};
            for (int n : a) { if (n < 0) return 0; if (n > 0) steps = steps ? frzLcm(steps, n) : n; }
        }
    }
    if (!steps) return 0;
    if (steps % 16) steps = frzLcm(steps, 16);       // whole bars: the groove's cycle
    *sig = h ? h : 1;
    return steps <= 128 ? steps : 0;
}
static uint8_t frzShown() {                          // the units the current mode plays (they stay live)
    switch (currentMode) {
        case MODE_FELUCA: return (uint8_t)(1 << (fmEd ? FRZ_U_DX7 : FRZ_U_FM1));
        case MODE_RACK:   return 1 << FRZ_U_RACK;
        case MODE_SERUM:  return 1 << FRZ_U_SERUM;
        case MODE_ONDE:   return 1 << FRZ_U_ONDE;
        case MODE_SIREN:  return 1 << FRZ_U_SIREN;
        case MODE_DRUMS2: case MODE_ACOU: case MODE_MPC: case MODE_MPC2: case MODE_POLYR: case MODE_DRUM2: return 1 << FRZ_U_DRUMS;
        case MODE_GENE:   return fabsf(cachedJoyX) > 6.0f ? (1 << FRZ_U_FM1) | (1 << FRZ_U_DX7) : 0;   // (its joystick bends them)
        default: return 0;
    }
}
static void frzKeyTouch() { s_fzTouch = millis() | 1; }   // a note key, any mode (the keys' task)
static void frzSilence(int u) {                      // the notes its sequencer holds end, its engine cut (faded out already)
    switch (u) {
        case FRZ_U_FM1: case FRZ_U_DX7: fmPatternRelease((uint8_t)(u == FRZ_U_DX7)); audioFeAllOff(u == FRZ_U_DX7 ? 1 : 0); break;
        case FRZ_U_RACK: rkAllOff(); audioRackAllNotesOff(); break;
        case FRZ_U_SERUM: serseq::rkAllOff(); audioSerumAllOff(); break;
        case FRZ_U_ONDE: ondeseq::rkAllOff(); audioOndeAllOff(); break;
        case FRZ_U_SIREN: for (int p = 0; p < SR_PADS; p++) if (srSeqLeft[p]) { srSeqLeft[p] = 0; if (!srKeyHeld[p]) srPadOff((uint8_t)p); } break;
        default: break;                              // (the drums: one-shots, they die out unheard)
    }
}
static void frzUnmute(int u) {                        // its sequencer plays again from this step, the notes under way caught up
    g_frzMute &= (uint8_t)~(1 << u);
    if (frzGated(u)) return;               // (PISTES has just left it out)
    if (u == FRZ_U_FM1 || u == FRZ_U_DX7) fmChase((uint8_t)(u == FRZ_U_DX7));
    else if (u == FRZ_U_RACK) rkChase();
    else if (u == FRZ_U_SERUM) serseq::rkChase();
    else if (u == FRZ_U_ONDE) ondeseq::rkChase();
}
static void frzLeave(int u, bool drop) {              // heard -> the engine, at once
    FrzUi& f = s_fz[u];
    if (f.phase == FRP_ON) { s_fzKill &= (uint8_t)~(1 << u); frzUnmute(u); }
    if (f.phase == FRP_ON || f.phase == FRP_WARM) audioFrzLive(u);
    f.phase = drop ? FRP_DROP : FRP_READY;
}
// The shared clock's step (loop(), before the tracks play it). A bar's start on the grid: the bar's length, the loops' place checked.
static void frzStep(bool fresh) {
    if (fresh) { s_fzBarMs = 0.0f; s_fzBar = 0; s_fzBarAt = drum2LastStepMs; }
    else if (drum2Step == 0) {
        const float ms = (float)(drum2LastStepMs - s_fzBarAt);
        // (measured to the millisecond: the tempo's own length when it agrees, the clock keeps the fraction since 2027-01-02)
        const float nom = 240000.0f / bpmF();
        s_fzBarMs = fabsf(ms - nom) < 2.0f ? nom : ms; s_fzBarAt = drum2LastStepMs; s_fzBar++;
        for (int u = 0; u < FRZ_UNITS; u++) {
            FrzUi& f = s_fz[u];
            if (f.phase != FRP_READY && f.phase != FRP_ON) continue;
            uint32_t pos, us, len;
            if (!audioFrzPos(u, &pos, &us, &len) || !len) continue;
            // where the loop should be at the bar's start (its music's place then, minus where the recording began), where it is
            float want = fmodf((float)(s_fzBar % f.bars) * f.spb - f.phase0 + 2.0f * len, (float)len);
            want += ((float)(int32_t)(us - micros()) * 0.001f + (float)(millis() - s_fzBarAt)) * audioSampleRate() * 0.001f;
            float e = fmodf((float)pos - want + 2.5f * len, (float)len) - 0.5f * len;
            f.err += (e - f.err) / (f.errN < 4 ? ++f.errN : 4);
            if (fabsf(f.err) > audioSampleRate() * 0.003f && f.errN >= 2) {   // 3 ms off (the clocks' drift, a stall): moved, faded
                if (f.phase == FRP_ON) audioFrzSeek(u, (uint32_t)fmodf((float)pos - f.err + 2.0f * len, (float)len));
                else f.phase = FRP_DROP;
                f.err = 0; f.errN = 0;
            }
        }
    }
    for (int u = 0; u < FRZ_UNITS; u++) {             // WARM ends at a bar's start: every note of the bar has sounded in the engine
        FrzUi& f = s_fz[u];
        if (f.phase == FRP_WARM && drum2Step == 0 && s_fzBar != f.warmBar) frzLeave(u, false);
    }
}
static void frzTick() {                              // every loop() pass
#ifndef GRVEP_HWV2
    return;                                          // (the first board: not tried)
#endif
    audioFrzService();
    const uint32_t now = millis();
    const bool on = drum2Playing && g_set.cache != 1 && !extClockActive();
    if (s_fzKill && (int32_t)(now - s_fzKillAt) >= 0) { for (int u = 0; u < FRZ_UNITS; u++) if (s_fzKill & (1 << u)) frzSilence(u); s_fzKill = 0; }
    const int load = audioLoadFast();
    if (load < 620) s_fzHotMs = 0; else if (!s_fzHotMs) s_fzHotMs = now | 1;
    const bool hot = s_fzHotMs && now - s_fzHotMs > 60;
    const uint8_t shown = frzShown();
    const bool mem = audioFrzMemAsked();
    static uint32_t seen = 0; static uint8_t turn = 0;
    const bool step = seen != g_seqStepsTaken; seen = g_seqStepsTaken;
    for (int u = 0; u < FRZ_UNITS; u++) {
        FrzUi& f = s_fz[u];
        const uint8_t bit = (uint8_t)(1 << u);
        const int st = audioFrzState(u);
        if (f.phase == FRP_DROP) {                    // the engine's fade over, then the loop's memory
            if (st == FRZ_NONE) f.phase = FRP_LIVE;
            else if (st != FRZ_BUSY && st != FRZ_PLAYING) audioFrzDrop(u);
            else if (st == FRZ_PLAYING && audioFrzHeard(u)) audioFrzLive(u);
            continue;
        }
        if (!on || mem) {
            if (f.phase != FRP_LIVE) frzLeave(u, true);
            f.since = now; f.sig = 0;
            continue;
        }
        if ((shown & bit) && s_fzTouch && now - s_fzTouch < 1500) { f.since = now; if (f.phase == FRP_ON || f.phase == FRP_WARM) { frzLeave(u, false); continue; } if (f.phase == FRP_CAP) { f.phase = FRP_DROP; continue; } }
        uint32_t sig = f.sig; int steps = f.bars * 16;
        if (step || turn == u) {                      // looked at each step, and in turn at each pass (a knob turned)
            steps = frzInfo(u, &sig);
            if (!steps) { if (f.phase != FRP_LIVE) frzLeave(u, true); f.since = now; f.sig = 0; continue; }
            if (sig != f.sig) { f.sig = sig; f.since = now; f.stereo = f.stereo && f.phase != FRP_LIVE; if (f.phase != FRP_LIVE) { frzLeave(u, true); continue; } }
            f.bars = (uint8_t)(steps / 16);
        }
        switch (f.phase) {
            case FRP_LIVE: {
                const float guard = fmaxf(s_fzBarMs, 1200.0f);   // the notes of before have died out
                if (!f.sig || s_fzBarMs < 100.0f || now - f.since < (uint32_t)guard || (int32_t)(now - f.retryMs) < 0) break;
                f.spb = s_fzBarMs * audioSampleRate() * 0.001f;
                const uint32_t len = (uint32_t)lroundf(f.spb * f.bars);
                if (!audioFrzCapture(u, len, f.stereo)) { f.retryMs = now + 4000; break; }
                f.phase0 = (float)(s_fzBar % f.bars) * f.spb + (float)(now - s_fzBarAt) * audioSampleRate() * 0.001f;
                f.err = 0; f.errN = 0; f.phase = FRP_CAP;
                break;
            }
            case FRP_CAP:
                if (st == FRZ_READY) f.phase = FRP_READY;
                else if (st == FRZ_FAILED) { if (audioFrzFail(u) == FRZF_STEREO) f.stereo = true; else f.since = now; f.phase = FRP_DROP; }
                break;
            case FRP_READY:
                if (st != FRZ_READY) { if (st == FRZ_NONE) f.phase = FRP_LIVE; break; }   // (given back)
                if ((shown & bit) || (g_set.cache == 0 && !hot) || (int32_t)(now - s_fzNextOn) < 0 || s_fzKill) break;
                if (audioFrzPlay(u)) {
                    g_frzMute |= bit; s_fzKill |= bit; s_fzKillAt = now + 30; s_fzNextOn = now + 120;   // one at a time, while the load asks
                    f.phase = FRP_ON; s_fzSwaps++;
                }
                break;
            case FRP_ON:
                if (shown & bit) {                   // its mode again: the engine warms up unheard (the drums: at once)
                    if (u == FRZ_U_DRUMS) { frzLeave(u, false); break; }
                    s_fzKill &= (uint8_t)~bit; frzUnmute(u); f.phase = FRP_WARM; f.warmBar = (uint8_t)s_fzBar;
                }
                break;
            case FRP_WARM:
                if (!(shown & bit)) { g_frzMute |= bit; s_fzKill |= bit; s_fzKillAt = now; f.phase = FRP_ON; }
                break;
            default: break;
        }
    }
    turn = (uint8_t)((turn + 1) % FRZ_UNITS);
}
static bool frzHeard(int u) { return s_fz[u].phase == FRP_ON; }
// The runner's / the bridge's: 0..5 a unit's phase (FRP_*), 10 ONDE's, 6 the units heard from the cache (bits), 7 the cache's KB, 8 loops taken so far
uint32_t simtFrz(int what) {
    if (what == 10) what = FRZ_U_ONDE; else if (what == FRZ_U_ONDE) what = 6 + 100;
    if (what >= 0 && what < FRZ_UNITS) return s_fz[what].phase;
    if (what == 106) what = 6;
    if (what == 6) { uint32_t m = 0; for (int u = 0; u < FRZ_UNITS; u++) if (frzHeard(u)) m |= 1u << u; return m; }
    if (what == 7) return (uint32_t)audioFrzKB();
    if (what == 9) return g_set.cache;
    return s_fzSwaps;
}
void simtFrzMode(int m) { g_set.cache = (uint8_t)grvClamp(m, 0, 2); }

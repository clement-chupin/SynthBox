// MODE_HPCAL ("HP") — the speaker's calibration (2026-12-14, the owner: "dans le mode DRUMS, certains éléments sonnent mal, agressent
// l'oreille [...] le haut parleur ne restitue pas de manière égale les différentes fréquences. [...] un mode de réglage, où on pourra
// jouer des sons, et à l'aide d'un micro branché sur l'entrée du synthé, vérifier le hp, et régler si nécessaire un eq global pour le hp").
//
// A microphone on the device's input (MICRO's input 1 / 2, its gain) listens to the speaker. F1 MESURE: a sine stepped over 29 points
// (100 Hz .. 12.8 kHz, a quarter octave apart) played alone through the output (the rest muted, the EQ bypassed), each measured at the
// input by correlation (audioCalMeasure*(): the tone's own level, the noise rejected); the curve relative to its 300 Hz - 4 kHz median,
// then the EQ (SPK_EQ_BANDS peaking bands, 125 Hz .. 11 kHz, half an octave apart) fitted to bring it to the target: cuts to -12 dB,
// boosts to +3 dB (a small speaker cannot be made to play what it cannot: no boost under 200 Hz, where the curve has fallen 10 dB, nor
// where the microphone heard nothing above its noise). F4 VERIF: the same sweep through the EQ (the corrected curve). The EQ is GrvEP's own DSP
// at the very end of the render (audio_engine.cpp's "SPEAKER EQ"), on every output (they share the codec's DAC) except with PARAM's
// SORTIES = JACK SEUL (the speaker off); kept in the flash ("grvep"/"spkeq").
// The keys play DRUMS's 16 drums (its kit as it is), F2 a pink noise, B1 the selected band's sine: to listen with the EQ on / off (F3).
// K1 the band, K2 its gain, K3 the test level, K4 the microphone's gain; B2 the input 1 / 2, B3 the target (PLATE / DOUCE: -2 dB an
// octave above 1 kHz); F3 held 1 s: the EQ back to 0 dB.
// With the EQ, the protection (2026-12-15, from the owner's report): a 4th-order high-pass at 480 Hz, cuts at 6.4 / 1.6 kHz; since
// 2026-12-16 PARAM's EQ HP (audio_engine.cpp's outEqMake()), always on: F3 switches only the bands fitted here. hcFit() counts it and never
// undoes it. PARAM's CALIBRATION line = F3 (hcSetEqOn()).

#include <algorithm>

static constexpr int kHcPts = 29;                    // the sweep's points: 100 Hz x 2^(i/4)
static float  s_hcMeas[kHcPts], s_hcVer[kHcPts];     // dB, relative to the reference (the median 300 Hz - 4 kHz); NAN: not measured / too quiet
static bool   s_hcHasMeas = false, s_hcHasVer = false;
static float  s_hcFloorDb = -120.0f;                 // the input's level at 1 kHz, tone off (the reliability threshold: + 10 dB)
static float  s_hcEq[SPK_EQ_BANDS];                  // the bands' gains, dB
static bool   s_hcEqOn = true;
static uint8_t s_hcTarget = 0;                       // 0 PLATE, 1 DOUCE
static uint8_t s_hcBand = 6;                         // the band K1 / K2 edit (1 kHz)
static float  s_hcLevelDb = -18.0f;                  // the test signals' level, dBFS (x the master volume)
static uint8_t s_hcIn = 1;                           // the input 1 / 2
static int8_t s_hcGain = 24;                         // the microphone's gain, dB (PGA to +24, then digital)
static bool   s_hcPink = false, s_hcTone = false;
// the sweep: 0 idle, 4 the microphone's level set (first), 1 the floor, 2 the points
static uint8_t s_hcState = 0, s_hcIdx = 0;
static bool   s_hcVerify = false;
static uint32_t s_hcAt = 0;
static float  s_hcRaw[kHcPts];                       // the sweep's absolute levels, dBFS
static float  s_hcH2[kHcPts], s_hcH3[kHcPts], s_hcRest[kHcPts];   // ... its 2nd / 3rd harmonics and the rest (all but the tone), dBFS
static float  s_hcFloorRest = -120.0f;               // the input's whole level, nothing played (the rest's floor), dBFS
static float  s_hcMicDb = -120.0f;                   // the input's level now (the meter)
static bool   s_hcF3Held = false;
static uint32_t s_hcSavedAt = 0;                     // 0: nothing to save; else the change's time (saved 0.8 s after)

static float hcPtHz(int i) { return 100.0f * powf(2.0f, i / 4.0f); }
// The microphone's gain set by the sweep itself (2026-12-15, the owner: "l'entrée est trop boostée"; +24 dB by default, a microphone near
// the speaker clipped): before the floor, 1 kHz at the test level, the PGA moved so that tone sits at kHcAimDb (headroom for the speaker's
// resonances), 3 tries at most; a point that clips during the sweep lowers it 9 dB and is measured again. Every level is kept as measured
// minus the PGA's gain (s_hcRaw, s_hcFloorDb), so a gain changed mid-sweep does not bend the curve.
static constexpr float kHcAimDb = -20.0f;
static uint8_t s_hcLvlTries = 0;
static int hcPga() { return s_hcGain > 24 ? 24 : (s_hcGain < 0 ? 0 : s_hcGain); }

struct HcSaved { uint8_t ver, on, target, in; int8_t gain; int8_t eq[SPK_EQ_BANDS]; };   // eq: x 0.5 dB
static void hcSave() {
    HcSaved v{}; v.ver = 2; v.on = s_hcEqOn; v.target = s_hcTarget; v.in = s_hcIn; v.gain = s_hcGain;
    for (int b = 0; b < SPK_EQ_BANDS; b++) v.eq[b] = (int8_t)lroundf(s_hcEq[b] * 2.0f);
    Preferences prefs;
    if (prefs.begin("grvep", false)) { prefs.putBytes("spkeq", &v, sizeof v); prefs.end(); }
}
static void hcApply() { audioSpkEqSet(s_hcEq, s_hcEqOn); s_hcSavedAt = millis() | 1u; }
static void hcSetEqOn(bool on) { s_hcEqOn = on; audioSpkEqSet(s_hcEq, on); }   // (PARAM's CALIBRATION line; saved by hcSave() from grvSettingsSave())
static bool hcEqOn() { return s_hcEqOn; }
static bool hcHasEq() { for (int b = 0; b < SPK_EQ_BANDS; b++) if (fabsf(s_hcEq[b]) > 0.05f) return true; return false; }
static const float* hcEqBands() { return s_hcEq; }
static bool hcMeasFromReport();
static void hcFit();
// at boot (setup()): the EQ the flash holds
static void hcLoad() {
    HcSaved v{}; size_t n = 0;
    Preferences prefs;
    if (prefs.begin("grvep", true)) { n = prefs.getBytes("spkeq", &v, sizeof v); prefs.end(); }
    if (n == sizeof v && (v.ver == 1 || v.ver == 2)) {
        s_hcEqOn = v.on != 0; s_hcTarget = v.target % 2; s_hcIn = v.in == 2 ? 2 : 1; s_hcGain = (int8_t)constrain((int)v.gain, 0, 48);
        for (int b = 0; b < SPK_EQ_BANDS; b++) s_hcEq[b] = constrain(v.eq[b] * 0.5f, -12.0f, 6.0f);
        // version 1: fitted before the protection (2026-12-15), which would cut 1.6 kHz twice: fitted again from the report's MESURE
        if (v.ver == 1 && hcMeasFromReport()) { hcFit(); hcSave(); Serial.println("[HP] EQ fitted again with the protection"); }
    }
    audioSpkEqSet(s_hcEq, s_hcEqOn);
}
static void hcInputApply() {   // the microphone: MICRO's input path, no monitor (the speaker would feed it back), no gate
    codec_es8388_input(s_hcIn, s_hcGain > 24 ? 24 : s_hcGain);
    audioInputSetGain(s_hcGain > 24 ? powf(10.0f, (s_hcGain - 24) / 20.0f) : 1.0f);
    audioInputSetChannel(2);
    audioInputSetMonitor(0.0f);
    audioInputSetGate(0.0f, 1.0f); audioInputSetGateAuto(0.0f);
}
static float hcTargetDb(float hz) { return s_hcTarget == 1 && hz > 1000.0f ? -2.0f * log2f(hz / 1000.0f) : 0.0f; }

// The EQ fitted to the measurement: the wanted correction at each point (the target minus the curve; no boost where the speaker or the
// microphone gives nothing), then the bands moved by the error around their centre until the EQ's real response (overlaps included)
// follows it.
static void hcFit() {
    if (!s_hcHasMeas) return;
    float want[kHcPts]; bool ok[kHcPts];
    for (int i = 0; i < kHcPts; i++) {
        ok[i] = !isnan(s_hcMeas[i]);
        if (!ok[i]) { want[i] = 0.0f; continue; }
        float c = hcTargetDb(hcPtHz(i)) - s_hcMeas[i];
        if (s_hcMeas[i] < -10.0f || hcPtHz(i) < 1.25f * audioSpkProtHpHz()) c = fminf(c, 0.0f);   // (and none at the protection's high-pass)   // fallen 10 dB or under 200 Hz: the speaker's roll-off, not boosted
        c = constrain(c, -12.0f, 3.0f);
        // the protection (fixed cuts, a high-pass) already gives P <= 0 there: the bands give the rest, and never undo it (a speaker
        // without that peak keeps the cut: the protection is meant for it)
        const float P = audioSpkProtResponseDb(hcPtHz(i));
        want[i] = constrain(fminf(c - P, fmaxf(c, 0.0f)), -12.0f, 3.0f);
    }
    for (int b = 0; b < SPK_EQ_BANDS; b++) s_hcEq[b] = 0.0f;
    for (int it = 0; it < 40; it++) {
        float err[SPK_EQ_BANDS] = {}; int cnt[SPK_EQ_BANDS] = {};
        for (int i = 0; i < kHcPts; i++) {
            if (!ok[i]) continue;
            const float hz = hcPtHz(i);
            const float e = want[i] - (audioSpkEqResponseDb(s_hcEq, hz) - audioSpkProtResponseDb(hz));   // (the bands alone)
            for (int b = 0; b < SPK_EQ_BANDS; b++)
                if (fabsf(log2f(hz / audioSpkEqBandHz(b))) <= 0.3f) { err[b] += e; cnt[b]++; }
        }
        for (int b = 0; b < SPK_EQ_BANDS; b++)
            if (cnt[b]) s_hcEq[b] = constrain(s_hcEq[b] + 0.5f * err[b] / cnt[b], -12.0f, audioSpkEqBandHz(b) < 1.25f * audioSpkProtHpHz() ? 0.0f : 3.0f);
    }
    for (int b = 0; b < SPK_EQ_BANDS; b++) s_hcEq[b] = roundf(s_hcEq[b] * 2.0f) * 0.5f;   // (the flash keeps half dBs)
}

static void hcSignals() {   // what the output plays: the sweep's tone, the pink noise or the band's tone, else the instrument
    if (s_hcState >= 2) return;   // (the sweep sets its own)
    if (s_hcPink) audioCalTone(2, 0.0f, s_hcLevelDb);
    else if (s_hcTone) audioCalTone(1, audioSpkEqBandHz(s_hcBand), s_hcLevelDb);
    else audioCalTone(0, 0.0f, 0.0f);
}
static void hcSweepStart(bool verify) {
    s_hcPink = s_hcTone = false;
    s_hcVerify = verify;
    audioSpkEqSet(s_hcEq, verify && s_hcEqOn);
    audioSpkCalBypass(!verify);   // (MESURE: the bare speaker, its own EQ too; VERIF hears everything)
    audioCalTone(1, 1000.0f, s_hcLevelDb);
    audioCalMeasureStart(1000.0f, 150);
    s_hcLvlTries = 0;
    s_hcState = 4; s_hcAt = millis();
}
static void hcSweepStop() {
    s_hcState = 0;
    audioCalTone(0, 0.0f, 0.0f);
    audioSpkCalBypass(false);
    audioSpkEqSet(s_hcEq, s_hcEqOn);
}
// THE REPORT (2026-12-15, the owner: "que tu puisses en lire le rapport afin de comprendre quels sont les défauts de mon haut-parleur"):
// each sweep's figures kept in the flash ("grvep"/"spkrep", the last MESURE and the last VERIF; written only at a sweep's end, so only
// when the owner runs one) and printed on the serial port as "[HPREP] ..." lines; the bridge's "hcreport" prints them again from the
// flash (a reboot does not lose them). Per point: the level relative to the reference (the median 300 Hz - 4 kHz), H2 / H3 and the rest
// (noise + every harmonic + rattle) relative to the tone, dB x 10; -999: not measured / under the noise.
struct HcRepHalf { int8_t pga; uint8_t volPct; int16_t level10, floor10, floorRest10, ref10; int16_t rel[kHcPts], h2[kHcPts], h3[kHcPts], rest[kHcPts]; };
struct HcRep { uint8_t ver, has; uint16_t seq; uint8_t target, eqOn, in, pad; int8_t eq[SPK_EQ_BANDS]; HcRepHalf h[2]; };   // h[0] MESURE, h[1] VERIF
static bool hcReportPrint(void (*line)(const char*));
static int16_t hcQ10(float db) { return isnan(db) || db < -99.0f ? (int16_t)-999 : (int16_t)lroundf(db * 10.0f); }
static bool hcReportLoad(HcRep& r) {
    size_t n = 0; Preferences prefs;
    if (prefs.begin("grvep", true)) { n = prefs.getBytes("spkrep", &r, sizeof r); prefs.end(); }
    return n == sizeof r && r.ver == 1;
}
static bool hcMeasFromReport() {   // the last MESURE's curve back from the report (s_hcMeas), false: none kept
    HcRep r{};
    if (!hcReportLoad(r) || !(r.has & 1)) return false;
    for (int i = 0; i < kHcPts; i++) s_hcMeas[i] = r.h[0].rel[i] == -999 ? NAN : r.h[0].rel[i] * 0.1f;
    s_hcTarget = r.target % 2;
    s_hcHasMeas = true;
    return true;
}
// PARAM's protection changed (main.cpp's grvSettingsSave(), 0.8 s after the last turn): the EQ fitted again for it from the last MESURE
// (the one in memory, else the report's), saved; none kept: the EQ left as it is
static void hcProtRefit() {
    if (s_hcState) return;
    if (!s_hcHasMeas && !hcMeasFromReport()) return;
    hcFit(); audioSpkEqSet(s_hcEq, s_hcEqOn); hcSave(); s_hcSavedAt = 0;
}
static void hcReportSave(bool verify, float ref) {
    HcRep r{};
    if (!hcReportLoad(r)) { r = HcRep{}; r.ver = 1; }
    HcRepHalf& h = r.h[verify ? 1 : 0];
    h.pga = (int8_t)hcPga(); h.volPct = (uint8_t)constrain((int)lroundf(audioMasterVolume() / 0.7f * 100.0f), 0, 255);
    h.level10 = hcQ10(s_hcLevelDb); h.floor10 = hcQ10(s_hcFloorDb); h.floorRest10 = hcQ10(s_hcFloorRest); h.ref10 = hcQ10(ref);
    for (int i = 0; i < kHcPts; i++) {
        const bool ok = s_hcRaw[i] > s_hcFloorDb + 10.0f;
        h.rel[i]  = ok ? hcQ10(s_hcRaw[i] - ref) : (int16_t)-999;
        h.h2[i]   = ok && s_hcH2[i] > -110.0f ? hcQ10(s_hcH2[i] - s_hcRaw[i]) : (int16_t)-999;
        h.h3[i]   = ok && s_hcH3[i] > -110.0f ? hcQ10(s_hcH3[i] - s_hcRaw[i]) : (int16_t)-999;
        h.rest[i] = ok && s_hcRest[i] > -110.0f ? hcQ10(s_hcRest[i] - s_hcRaw[i]) : (int16_t)-999;
    }
    r.has |= verify ? 2 : 1;
    if (!verify) { r.has &= (uint8_t)~2u; r.seq++; }   // a new measurement: the old check no longer applies
    r.target = s_hcTarget; r.eqOn = verify ? (s_hcEqOn ? 1 : 0) : 0; r.in = s_hcIn;
    for (int b = 0; b < SPK_EQ_BANDS; b++) r.eq[b] = (int8_t)lroundf(s_hcEq[b] * 2.0f);
    Preferences prefs;
    size_t wrote = 0;
    if (prefs.begin("grvep", false)) { wrote = prefs.putBytes("spkrep", &r, sizeof r); prefs.end(); }
    Serial.printf("[HPREP] report %s (%u bytes)\n", wrote == sizeof r ? "saved" : "NOT SAVED", (unsigned)sizeof r);
    hcReportPrint([](const char* l) { Serial.print("[HPREP] "); Serial.println(l); });
}
// the report as text, a line a call (the serial log, the bridge's "hcreport", the runner's); false: none kept
static bool hcReportPrint(void (*line)(const char*)) {
    HcRep r{};
    if (!hcReportLoad(r) || !r.has) { line("aucun rapport (lancer F1 MESURER en mode HP)"); return false; }
    char b[160];
    snprintf(b, sizeof b, "mesure #%u  cible %s  entree %d", r.seq, r.target ? "DOUCE" : "PLATE", r.in); line(b);
    int k = snprintf(b, sizeof b, "EQ (dB, bandes 125 Hz .. 11.3 kHz):");
    for (int i = 0; i < SPK_EQ_BANDS; i++) k += snprintf(b + k, sizeof b - k, " %+.1f", r.eq[i] * 0.5f);
    line(b);
    for (int v = 0; v < 2; v++) {
        if (!(r.has & (1 << v))) continue;
        const HcRepHalf& h = r.h[v];
        snprintf(b, sizeof b, "%s: niveau %.1f dBFS x vol %d%%, PGA +%d dB, ref %.1f dBFS, plancher 1k %.1f / total %.1f dBFS%s",
                 v ? "VERIF (EQ)" : "MESURE (sans EQ)", h.level10 * 0.1f, h.volPct, h.pga, h.ref10 * 0.1f, h.floor10 * 0.1f,
                 h.floorRest10 * 0.1f, v && !r.eqOn ? " (EQ OFF)" : "");
        line(b);
        line("   Hz    rel   H2c   H3c  restc   (dB; c = sous le fondamental; -99.9 = rien / non mesure)");
        for (int i = 0; i < kHcPts; i++) {
            auto f = [](int16_t q) { return q == -999 ? -99.9f : q * 0.1f; };
            snprintf(b, sizeof b, "%6.0f %6.1f %5.1f %5.1f %6.1f", hcPtHz(i), f(h.rel[i]), f(h.h2[i]), f(h.h3[i]), f(h.rest[i]));
            line(b);
        }
    }
    return true;
}
static void hcSweepDone() {
    // the reference: the median of 300 Hz - 4 kHz
    float m[kHcPts]; int n = 0;
    for (int i = 0; i < kHcPts; i++) { const float hz = hcPtHz(i); if (hz >= 300.0f && hz <= 4000.0f && s_hcRaw[i] > -200.0f) m[n++] = s_hcRaw[i]; }
    if (n == 0) { hcSweepStop(); msgShow("MESURE HP", "MICRO MUET ?"); return; }
    std::sort(m, m + n);
    const float ref = m[n / 2];
    float* out = s_hcVerify ? s_hcVer : s_hcMeas;
    for (int i = 0; i < kHcPts; i++)
        out[i] = s_hcRaw[i] > s_hcFloorDb + 10.0f ? s_hcRaw[i] - ref : NAN;
    if (ref < s_hcFloorDb + 20.0f) msgShow("MESURE HP", "MICRO TROP FAIBLE");
    if (s_hcVerify) s_hcHasVer = true;
    else { s_hcHasMeas = true; s_hcHasVer = false; hcFit(); s_hcEqOn = true; msgShow("EQ", "CALCULE"); }
    hcReportSave(s_hcVerify, ref);   // (after the fit: the report holds the EQ it gave)
    hcSweepStop();
    hcApply();
}
static void hcSweepTick() {
    const uint32_t now = millis();
    float tone, rms;
    switch (s_hcState) {
        case 4: {   // the microphone's level: 1 kHz played
            if (!audioCalMeasureGet(&tone, &rms)) return;
            const float pk = audioCalMeasurePeakDb();
            int want = hcPga();
            if (pk > -1.0f) want -= 12;                                            // clipped: the tone's estimate is wrong, step down
            else if (tone > -100.0f) want += (int)lroundf((kHcAimDb - tone) / 3.0f) * 3;   // (the PGA's steps: 3 dB)
            want = want < 0 ? 0 : (want > 24 ? 24 : want);
            if (want != hcPga() && ++s_hcLvlTries <= 3) {
                s_hcGain = (int8_t)want; hcInputApply(); s_hcSavedAt = millis() | 1u;
                audioCalMeasureStart(1000.0f, 150);
                return;
            }
            if (pk > -1.0f) msgShow("MICRO SATURE", "BAISSER LE VOLUME");
            audioCalTone(0, 0.0f, 0.0f);
            audioCalMeasureStart(1000.0f, 150);
            s_hcState = 1; s_hcAt = now;
            return;
        }
        case 1:   // the floor: 1 kHz, nothing played
            if (!audioCalMeasureGet(&tone, &rms)) return;
            s_hcFloorDb = tone - hcPga();
            { float h2, h3, re; audioCalMeasureHarm(&h2, &h3, &re); s_hcFloorRest = re - hcPga(); }
            s_hcIdx = 0;
            audioCalTone(1, hcPtHz(0), s_hcLevelDb);
            audioCalMeasureStart(hcPtHz(0), 150);
            s_hcState = 2; s_hcAt = now;
            return;
        case 2:
            if (!audioCalMeasureGet(&tone, &rms)) return;
            if (audioCalMeasurePeakDb() > -1.0f && hcPga() > 0) {             // clipped: 9 dB less, the same point again
                s_hcGain = (int8_t)(hcPga() > 9 ? hcPga() - 9 : 0); hcInputApply(); s_hcSavedAt = millis() | 1u;
                audioCalMeasureStart(hcPtHz(s_hcIdx), 150);
                return;
            }
            s_hcRaw[s_hcIdx] = tone - hcPga();
            { float h2, h3, re; audioCalMeasureHarm(&h2, &h3, &re);
              s_hcH2[s_hcIdx] = h2 - hcPga(); s_hcH3[s_hcIdx] = h3 - hcPga(); s_hcRest[s_hcIdx] = re - hcPga(); }
            if (++s_hcIdx >= kHcPts) { hcSweepDone(); return; }
            audioCalTone(1, hcPtHz(s_hcIdx), s_hcLevelDb);
            audioCalMeasureStart(hcPtHz(s_hcIdx), 150);
            s_hcAt = now;
            return;
    }
}

static CtrlLabels hcLabels() { return {"-", "BANDE", "GAIN", "NIVEAU", "MICRO", "MESURER", "BRUIT", "EQ", "VERIF"}; }
static void hcEnter(uint8_t prev) {
    (void)prev;
    dxEnsure();   // (DRUMS's kit on the keys)
    hcInputApply();
    s_hcPink = s_hcTone = false; s_hcState = 0;
    audioSpkEqSet(s_hcEq, s_hcEqOn);
}
static void hcExit(uint8_t next) {
    (void)next;
    hcSweepStop();
    s_hcPink = s_hcTone = false;
    audioCalTone(0, 0.0f, 0.0f);
    if (s_hcSavedAt) { hcSave(); s_hcSavedAt = 0; }
}
static void hcPlay() {   // F1: MESURE (again: stopped)
    if (s_hcState) { hcSweepStop(); msgShow("MESURE HP", "ARRETEE"); return; }
    hcSweepStart(false);
}
static void hcButton(uint8_t btn, bool pressed) {
    if (!pressed) return;
    if (s_hcState && btn != 0) { hcSweepStop(); msgShow("MESURE HP", "ARRETEE"); return; }
    if (btn == 1) { s_hcPink = !s_hcPink; s_hcTone = false; hcSignals(); }   // F2: the pink noise
    if (btn == 2) {                                                          // F3: the EQ on / off (held 1 s: to 0 dB, hcTick())
        if (s_hcF3Held) { s_hcF3Held = false; return; }
        s_hcEqOn = !s_hcEqOn; hcApply(); msgShow("EQ HP", s_hcEqOn ? "ON" : "OFF");
    }
    if (btn == 3) {                                                          // F4: the check through the EQ
        if (!s_hcHasMeas) { msgShow("VERIF", "MESURER D'ABORD"); return; }
        hcSweepStart(true);
    }
}
static bool hcModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3 (hwv2ModeBtn())
    if (i == 0) { if (act && !s_hcState) { s_hcTone = !s_hcTone; s_hcPink = false; hcSignals(); } snprintf(lbl, n, "%s", s_hcTone ? "TON*" : "TON"); return true; }
    if (i == 1) { if (act) { s_hcIn = s_hcIn == 1 ? 2 : 1; hcInputApply(); s_hcSavedAt = millis() | 1u; } snprintf(lbl, n, "ENT %d", s_hcIn); return true; }
    if (act) { s_hcTarget ^= 1; if (s_hcHasMeas) { hcFit(); hcApply(); } else s_hcSavedAt = millis() | 1u; }
    snprintf(lbl, n, "%s", s_hcTarget ? "DOUCE" : "PLATE");
    return true;
}
static void hcKey(uint8_t row, uint8_t col, bool pressed) {   // DRUMS's 16 drums (its bank of 8: rows 1-2, the other: rows 3-4)
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4 || s_hcState) return;
    const int i = (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);
    if (i < DX_PADS) dxHit((uint8_t)i, 0.85f);
}
static void hcPots() {
    for (int k = 0; k < 4; k++) {
        const float d = pots[3 + k].rawDelta;
        if (fabsf(d) < 0.0005f) continue;
        float& acc = potAcc(3 + k, MODE_HPCAL * 4096);
        auto stepped = [&](float per) { acc += d * per; const int s = (int)acc; acc -= (float)s; return s; };
        int s;
        switch (k) {
            case 0: if ((s = stepped((float)SPK_EQ_BANDS))) { s_hcBand = (uint8_t)constrain((int)s_hcBand + s, 0, SPK_EQ_BANDS - 1); if (s_hcTone) hcSignals(); } break;
            case 1: if ((s = stepped(32.0f))) { s_hcEq[s_hcBand] = constrain(s_hcEq[s_hcBand] + 0.5f * s, -12.0f, 6.0f); hcApply(); } break;
            case 2: if ((s = stepped(30.0f))) { s_hcLevelDb = constrain(s_hcLevelDb + s, -40.0f, -6.0f); hcSignals(); } break;
            default: if ((s = stepped(48.0f))) { s_hcGain = (int8_t)constrain((int)s_hcGain + s, 0, 48); hcInputApply(); s_hcSavedAt = millis() | 1u; } break;
        }
    }
}
static bool hcPotLive(int i, char* out, size_t n, float* norm) {
    switch (i) {
        case 0: { const float hz = audioSpkEqBandHz(s_hcBand); if (hz >= 1000.0f) snprintf(out, n, "%.1fK", hz / 1000.0f); else snprintf(out, n, "%.0f", hz);
                  *norm = s_hcBand / (float)(SPK_EQ_BANDS - 1); potEnum(SPK_EQ_BANDS); return true; }
        case 1: snprintf(out, n, "%+.1fdB", s_hcEq[s_hcBand]); *norm = (s_hcEq[s_hcBand] + 12.0f) / 18.0f; return true;
        case 2: snprintf(out, n, "%.0fdB", s_hcLevelDb); *norm = (s_hcLevelDb + 40.0f) / 34.0f; return true;
        case 3: snprintf(out, n, "+%ddB", s_hcGain); *norm = s_hcGain / 48.0f; return true;
    }
    return false;
}
static void hcTick() {
    const uint32_t now = millis();
    if (s_hcState) hcSweepTick();
    {   // the meter: the input's RMS, smoothed
        const int pk = audioInputPeak();   // (since the last call: this tick's)
        const float db = pk > 0 ? 20.0f * log10f(pk / 32768.0f) : -120.0f;
        s_hcMicDb = db > s_hcMicDb ? db : s_hcMicDb - 0.6f;
        if (s_hcMicDb < -90.0f) s_hcMicDb = -90.0f;
    }
    if (g_physHeld[2] && g_physPressMs[2] && !s_hcF3Held && now - g_physPressMs[2] > 1000) {   // F3 held 1 s: the EQ to 0 dB
        s_hcF3Held = true;
        for (int b = 0; b < SPK_EQ_BANDS; b++) s_hcEq[b] = 0.0f;
        hcApply(); msgShow("EQ HP", "A ZERO");
    }
    if (s_hcSavedAt && now - s_hcSavedAt > 800) { hcSave(); s_hcSavedAt = 0; }
}

// The screen: the curves over 100 Hz .. 12.8 kHz (x, 18 px an octave), +-15 dB (y): the measurement yellow, the EQ cyan, the check
// green, the band picked a dotted line; then the band, the meter, the state.
static int hcX(float hz) { return 1 + (int)lroundf(log2f(hz / 100.0f) * 18.0f); }
static void hcDraw(char* buf, size_t bufN) {
    const int gy0 = 22, gh = 72, gmid = gy0 + gh / 2;
    auto yOf = [&](float db) { return gmid - (int)lroundf(constrain(db, -15.0f, 15.0f) * (gh / 2 - 1) / 15.0f); };
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "EQ %s  %s", s_hcEqOn ? "ON" : "OFF", s_hcTarget ? "DOUCE" : "PLATE");
    oled.drawStr(0, 19, buf);
    const bool canvas = colBgBegin();
    // the frame, 0 dB and +-6 / 12 dB
    oled.drawFrame(0, gy0, 128, gh);
    for (int db : {-12, -6, 6, 12}) for (int x = 2; x < 126; x += 4) oled.drawPixel(x, yOf((float)db));
    for (int x = 1; x < 127; x += 2) oled.drawPixel(x, gmid);
    {   // the band picked
        const int bx = hcX(audioSpkEqBandHz(s_hcBand));
        for (int y = gy0 + 1; y < gy0 + gh - 1; y += 3) oled.drawPixel(bx, y);
    }
    auto curve = [&](const float* v, uint8_t col) {
        int px = -1, py = 0;
        for (int i = 0; i < kHcPts; i++) {
            if (isnan(v[i])) { px = -1; continue; }
            const int x = hcX(hcPtHz(i)), y = yOf(v[i]);
            if (canvas) {
                if (px >= 0) { const int n = abs(x - px) > abs(y - py) ? abs(x - px) : abs(y - py);
                               for (int k = 0; k <= n; k++) colBgRect(px + (x - px) * k / (n ? n : 1), py + (y - py) * k / (n ? n : 1), 1, 2, col); }
                else colBgRect(x, y, 2, 2, col);
            } else { if (px >= 0) oled.drawLine(px, py, x, y); else oled.drawPixel(x, y); }
            px = x; py = y;
        }
    };
    if (s_hcHasMeas) curve(s_hcMeas, GC_YELLOW);
    {   // the EQ's response
        float eq[kHcPts]; bool any = false;
        for (int i = 0; i < kHcPts; i++) { eq[i] = audioSpkEqResponseDb(s_hcEq, hcPtHz(i)); any |= fabsf(eq[i]) > 0.05f; }
        if (any) curve(eq, s_hcEqOn ? GC_CYAN : GC_GREY);
    }
    if (s_hcHasVer) curve(s_hcVer, GC_GREEN);
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(2, gy0 + 7, "+15"); oled.drawStr(2, gy0 + gh - 2, "-15");
    oled.drawStr(hcX(1000.0f) - 4, gy0 + gh + 7, "1K"); oled.drawStr(hcX(100.0f), gy0 + gh + 7, "100"); oled.drawStr(hcX(10000.0f) - 6, gy0 + gh + 7, "10K");
    oled.setFont(u8g2_font_5x7_tf);
    {   // the band
        const float hz = audioSpkEqBandHz(s_hcBand);
        if (hz >= 1000.0f) snprintf(buf, bufN, "BANDE %.1fK %+.1fdB", hz / 1000.0f, s_hcEq[s_hcBand]);
        else snprintf(buf, bufN, "BANDE %.0f %+.1fdB", hz, s_hcEq[s_hcBand]);
        oled.drawStr(0, gy0 + gh + 16, buf);
    }
    {   // the microphone's meter
        snprintf(buf, bufN, "MIC%d", s_hcIn);
        oled.drawStr(0, gy0 + gh + 25, buf);
        const int w = (int)lroundf((s_hcMicDb + 90.0f) / 90.0f * 96.0f);
        oled.drawFrame(28, gy0 + gh + 19, 98, 6);
        if (w > 0) oled.drawBox(29, gy0 + gh + 20, w > 96 ? 96 : w, 4);
        if (canvas) colRect(28, gy0 + gh + 19, 98, 6, s_hcMicDb > -6.0f ? GC_RED : GC_GREEN);
    }
    if (s_hcState) snprintf(buf, bufN, "%s %d/%d", s_hcVerify ? "VERIF" : "MESURE HP", s_hcState == 1 || s_hcState == 4 ? 0 : s_hcIdx + 1, kHcPts);
    else if (s_hcPink) snprintf(buf, bufN, "BRUIT ROSE %.0fdB", s_hcLevelDb);
    else if (s_hcTone) snprintf(buf, bufN, "TON %.0fdB", s_hcLevelDb);
    else snprintf(buf, bufN, "%s", s_hcHasMeas ? "TOUCHES: DRUMS" : "F1 MESURE (MICRO BRANCHE)");
    oled.drawStr(0, gy0 + gh + 34, buf);
}
static void hcLeds() {
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = KBD_COLS - 4; c < KBD_COLS; c++) {
        const int i = (KBD_NOTE_ROWS - 1 - r) * 4 + (KBD_COLS - 1 - c);
        const int li = crdToIdx((KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c), 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = i < 8 ? CHSV(20, 220, 70) : CHSV(150, 220, 70);
    }
}

// The test runner's view (simulator/sim_test.cpp: hcmeas, hceqmin, hceqminhz, hceqon, hcvermax, hcstate, hcver, hcmeasmax, hcgain)
int32_t simtHpcal(int k) {
    switch (k) {
        case 0: return s_hcHasMeas;
        case 1: case 2: { int lo = 0; for (int b = 1; b < SPK_EQ_BANDS; b++) if (s_hcEq[b] < s_hcEq[lo]) lo = b;
                          return k == 1 ? (int32_t)lroundf(s_hcEq[lo] * 10.0f) : (int32_t)lroundf(audioSpkEqBandHz(lo)); }
        case 3: return s_hcEqOn;
        case 4: case 7: {   // the largest deviation 400 Hz - 6 kHz from the target (VERIF: + the protection, around their median: the
                            // protection lowers the reference, every point rises alike)
                          const float* v = k == 4 ? s_hcVer : s_hcMeas; float d[kHcPts]; int n = 0;
                          for (int i = 0; i < kHcPts; i++) { const float hz = hcPtHz(i);
                              if (hz >= 400.0f && hz <= 6000.0f && !isnan(v[i])) d[n++] = v[i] - hcTargetDb(hz) - (k == 4 ? audioSpkProtResponseDb(hz) : 0.0f); }
                          if (!n) return 0;
                          float srt[kHcPts]; memcpy(srt, d, n * sizeof(float)); std::sort(srt, srt + n);
                          const float med = k == 4 ? srt[n / 2] : 0.0f; float m = 0.0f;
                          for (int i = 0; i < n; i++) m = fmaxf(m, fabsf(d[i] - med));
                          return (int32_t)lroundf(m * 10.0f); }
        case 5: return s_hcState;
        case 6: return s_hcHasVer;
        case 8: return s_hcGain;
    }
    return 0;
}
// The runner's / bridge's "hcset BAND DB" (-1: every band): the EQ on, live, NEVER saved to the flash (a board test must not change
// the owner's EQ; what it set is lost at the next boot or the mode's next save)
void simtHpcalSet(int band, float db) {
    for (int b = 0; b < SPK_EQ_BANDS; b++) if (band < 0 || band == b) s_hcEq[b] = constrain(db, -12.0f, 6.0f);
    s_hcEqOn = true;
    audioSpkEqSet(s_hcEq, true);
}
// The bridge's / runner's "hcreport": the report kept in the flash, a line a call (READ ONLY: nothing played, nothing written)
bool simtHpcalReport(void (*line)(const char*)) { return hcReportPrint(line); }

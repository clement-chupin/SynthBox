// PARAM's EQ SPK / EQ JACK pages (2026-12-16, the owner: "pour le réglage EQ du haut parleur, j'ai l'impression que le paramètre n'est pas
// actif. dans les param tu va faire 2 menu : EQ SPK et EQ JACK qui ouvriront de quoi correctement et constament régler ces sorties là").
// Each output its own EQ (audio_engine.cpp's "THE OUTPUTS' EQ": audioOutEqSet()), always on, whatever MODE_HPCAL's F3 says: one DAC feeds
// both, so the speaker's plays while the speaker is on (the headphones hear it then) and the jack's with SORTIES = JACK SEUL; the page says
// which plays now. Its curve (the whole EQ of that output), its lines; the keys play DRUMS's 16 drums to listen.
// JY / encoder B turned: the line; JX / K1: the value; B1 or encoder B pushed: back to the cards; B2: A/B (heard without any EQ, until
// pressed again or the page is left); B3: the page's factory values; F4: the line's. Included after hpcal.inc (DRUMS's kit, the fit).

// (s_peWhich, s_peLine: param.inc)
enum { PE_ON, PE_HP, PE_MID, PE_MIDHZ, PE_HI, PE_HIHZ, PE_SH, PE_CAL, PE_LO, PE_JMID, PE_JMIDHZ, PE_JHI };
static const uint8_t kPeSpk[]  = {PE_ON, PE_HP, PE_MID, PE_MIDHZ, PE_HI, PE_HIHZ, PE_SH, PE_CAL};
static const uint8_t kPeJack[] = {PE_ON, PE_HP, PE_LO, PE_JMID, PE_JMIDHZ, PE_JHI};
static int peN() { return s_peWhich == 0 ? (int)sizeof kPeSpk : (int)sizeof kPeJack; }
static uint8_t peId(int line) { return s_peWhich == 0 ? kPeSpk[line] : kPeJack[line]; }
static const char* peName(uint8_t id) {
    switch (id) {
        case PE_ON: return "ACTIF";           case PE_HP: return "COUPE-BAS";
        case PE_MID: return "MEDIUM";         case PE_MIDHZ: return "MEDIUM FREQ";
        case PE_HI: return "AIGUS";           case PE_HIHZ: return "AIGUS FREQ";
        case PE_SH: return "BRILLANCE 10k";   case PE_CAL: return "CALIBRATION";
        case PE_LO: return "GRAVES 120";      case PE_JMID: return "MEDIUM";
        case PE_JMIDHZ: return "MEDIUM FREQ"; default: return "AIGUS 6k";
    }
}
static void peHz(char* o, size_t n, int hz) { if (hz >= 1000) snprintf(o, n, "%d.%dk", hz / 1000, (hz % 1000) / 100); else snprintf(o, n, "%d Hz", hz); }
static void peFmt(uint8_t id, char* o, size_t n) {
    auto db = [&](int v) { if (v) snprintf(o, n, "%+d dB", v); else snprintf(o, n, "0 dB"); };
    switch (id) {
        case PE_ON: snprintf(o, n, "%s", (s_peWhich == 0 ? g_set.spkOn : g_set.jkOn) ? "ON" : "OFF"); break;
        case PE_HP: { const int hz = (s_peWhich == 0 ? g_set.spkHp : g_set.jkHp) * 10; if (hz) peHz(o, n, hz); else snprintf(o, n, "OFF"); break; }
        case PE_MID: db(g_set.spkMid); break;
        case PE_MIDHZ: peHz(o, n, g_set.spkMidHz * 20); break;
        case PE_HI: db(g_set.spkHi); break;
        case PE_HIHZ: peHz(o, n, g_set.spkHiHz * 50); break;
        case PE_SH: db(g_set.spkSh); break;
        case PE_CAL: snprintf(o, n, "%s", !hcHasEq() ? "AUCUNE" : hcEqOn() ? "ON" : "OFF"); break;
        case PE_LO: db(g_set.jkLo); break;
        case PE_JMID: db(g_set.jkMid); break;
        case PE_JMIDHZ: peHz(o, n, g_set.jkMidHz * 20); break;
        default: db(g_set.jkHi); break;
    }
}
static int peFreqStep(int v, int d, int lo, int hi) { const int st = v / 16 > 1 ? v / 16 : 1; return grvClamp(v + d * st, lo, hi); }   // ~6 % a step
static void peChanged(bool refit) {
    grvSettingsApplyOutputs();
    if (refit && s_peWhich == 0) g_spkRefit = true;   // (MODE_HPCAL's bands fitted again for it, 0.8 s after)
    grvSettingsChanged();
}
static void peStep(int d) {
    const uint8_t id = peId(s_peLine);
    switch (id) {
        case PE_ON: if (s_peWhich == 0) g_set.spkOn = d > 0; else g_set.jkOn = d > 0; break;
        case PE_HP:
            if (s_peWhich == 0) { int v = g_set.spkHp ? g_set.spkHp + d * 2 : (d > 0 ? 6 : 0); if (v < 6) v = 0; g_set.spkHp = (uint8_t)grvClamp(v, 0, 80); }   // OFF, 60..800 Hz by 20
            else { int v = g_set.jkHp ? g_set.jkHp + d : (d > 0 ? 2 : 0); if (v < 2) v = 0; g_set.jkHp = (uint8_t)grvClamp(v, 0, 20); }                  // OFF, 20..200 Hz by 10
            break;
        case PE_MID: g_set.spkMid = (int8_t)grvClamp((int)g_set.spkMid + d, -12, 6); break;
        case PE_MIDHZ: g_set.spkMidHz = (uint8_t)peFreqStep(g_set.spkMidHz, d, 40, 160); break;
        case PE_HI: g_set.spkHi = (int8_t)grvClamp((int)g_set.spkHi + d, -12, 6); break;
        case PE_HIHZ: g_set.spkHiHz = (uint8_t)peFreqStep(g_set.spkHiHz, d, 64, 240); break;
        case PE_SH: g_set.spkSh = (int8_t)grvClamp((int)g_set.spkSh + d, -12, 6); break;
        case PE_CAL:
            if (!hcHasEq()) { msgShow("CALIBRATION", "MODE HP: MESURER"); return; }
            hcSetEqOn(d > 0); g_spkCalSave = true; grvSettingsChanged(); return;
        case PE_LO: g_set.jkLo = (int8_t)grvClamp((int)g_set.jkLo + d, -12, 12); break;
        case PE_JMID: g_set.jkMid = (int8_t)grvClamp((int)g_set.jkMid + d, -12, 12); break;
        case PE_JMIDHZ: g_set.jkMidHz = (uint8_t)peFreqStep(g_set.jkMidHz, d, 10, 250); break;
        default: g_set.jkHi = (int8_t)grvClamp((int)g_set.jkHi + d, -12, 12); break;
    }
    peChanged(true);
}
// the factory value of a line (-1: the whole page)
static void peFactory(int which, int line) {
    const int8_t keep = s_peWhich; s_peWhich = (int8_t)which;
    for (int l = 0; l < peN(); l++) {
        if (line >= 0 && l != line) continue;
        switch (peId(l)) {
            case PE_ON: if (which == 0) g_set.spkOn = kSetFactory.spkOn; else g_set.jkOn = kSetFactory.jkOn; break;
            case PE_HP: if (which == 0) g_set.spkHp = kSetFactory.spkHp; else g_set.jkHp = kSetFactory.jkHp; break;
            case PE_MID: g_set.spkMid = kSetFactory.spkMid; break;
            case PE_MIDHZ: g_set.spkMidHz = kSetFactory.spkMidHz; break;
            case PE_HI: g_set.spkHi = kSetFactory.spkHi; break;
            case PE_HIHZ: g_set.spkHiHz = kSetFactory.spkHiHz; break;
            case PE_SH: g_set.spkSh = kSetFactory.spkSh; break;
            case PE_CAL: break;   // (the measured EQ: MODE_HPCAL's)
            case PE_LO: g_set.jkLo = kSetFactory.jkLo; break;
            case PE_JMID: g_set.jkMid = kSetFactory.jkMid; break;
            case PE_JMIDHZ: g_set.jkMidHz = kSetFactory.jkMidHz; break;
            default: g_set.jkHi = kSetFactory.jkHi; break;
        }
    }
    peChanged(true);
    s_peWhich = keep;
}
static bool peIsOpen() { return s_peWhich >= 0; }
static void peOpen(int which) { s_peWhich = (int8_t)which; s_peLine = 0; dxEnsure(); }
static void peClose() { s_peWhich = -1; audioOutEqAB(false); }
static void peLineStep(int d) { s_peLine = (uint8_t)grvClamp((int)s_peLine + d, 0, peN() - 1); }
static bool peModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3 in PARAM (hwv2ModeBtn())
    if (!peIsOpen()) { if (i == 0 && (parSel == 10 || parSel == 11)) { if (act) peOpen(parSel - 10); snprintf(lbl, n, "OUVRIR"); return true; } return false; }
    if (i == 0) { if (act) peClose(); snprintf(lbl, n, "RETOUR"); return true; }
    if (i == 1) { if (act) audioOutEqAB(!audioOutEqABOn()); snprintf(lbl, n, "%s", audioOutEqABOn() ? "SANS EQ" : "A/B"); return true; }
    if (act) { peFactory(s_peWhich, -1); msgShow(s_peWhich == 0 ? "EQ SPK" : "EQ JACK", "USINE"); }
    snprintf(lbl, n, "USINE");
    return true;
}
static void peKey(uint8_t row, uint8_t col, bool pressed) {   // DRUMS's 16 drums, to listen (MODE_HPCAL's keys)
    if (!pressed || row >= KBD_NOTE_ROWS || col >= KBD_COLS || col < KBD_COLS - 4) return;
    const int i = (KBD_NOTE_ROWS - 1 - row) * 4 + (KBD_COLS - 1 - col);
    if (i < DX_PADS) dxHit((uint8_t)i, 0.85f);
}
static float peRespDb(float hz) {
    if (s_peWhich == 1) return audioOutEqResponseDb(1, hz);
    return hcEqOn() ? audioSpkEqResponseDb(hcEqBands(), hz) : audioOutEqResponseDb(0, hz);
}
static void peDraw(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 7, s_peWhich == 0 ? "EQ SPK" : "EQ JACK");
    const bool live = audioOutEqLive() == s_peWhich, ab = audioOutEqABOn();
    oled.setFont(u8g2_font_4x6_tf);
    const char* st = ab ? "A/B: SANS EQ" : live ? "ACTIVE MAINTENANT" : s_peWhich == 0 ? "INACTIVE: JACK SEUL" : "INACTIVE: HP ALLUME";
    oled.drawStr(127 - oled.getStrWidth(st), 7, st);
    colRect(64, 0, 64, 9, ab ? GC_RED : live ? GC_GREEN : GC_YELLOW, GC_UNSET);
    oled.drawHLine(0, 9, 128);
    // the curve: 30 Hz .. 16 kHz (log), +-15 dB, recomputed every 150 ms (the fit moves the speaker's bands 0.8 s after a change)
    static int8_t ys[128]; static uint32_t at = 0; static int8_t which = -1;
    const int gy0 = 12, gh = 42, gmid = gy0 + gh / 2;
    if (which != s_peWhich || millis() - at > 150) {
        which = s_peWhich; at = millis();
        for (int x = 0; x < 128; x++) {
            const float hz = 30.0f * powf(16000.0f / 30.0f, x / 127.0f);
            const float db = grvClamp(peRespDb(hz), -15.0f, 15.0f);
            ys[x] = (int8_t)lroundf(gmid - db * (gh / 2 - 1) / 15.0f);
        }
    }
    for (int x = 0; x < 128; x += 3) oled.drawPixel(x, gmid);   // 0 dB
    for (float f : {100.0f, 1000.0f, 10000.0f}) {
        const int x = (int)lroundf(127.0f * logf(f / 30.0f) / logf(16000.0f / 30.0f));
        for (int y = gy0; y < gy0 + gh; y += 3) oled.drawPixel(x, y);
        oled.drawStr(x + 2, gy0 + gh - 1, f < 500 ? "100" : f < 5000 ? "1k" : "10k");
    }
    oled.drawStr(0, gy0 + 5, "+15"); oled.drawStr(0, gy0 + gh - 7, "-15");
    for (int x = 1; x < 128; x++) oled.drawLine(x - 1, ys[x - 1], x, ys[x]);
    colRect(0, gy0, 128, gh, ab ? GC_GREY : GC_CYAN, GC_UNSET);
    // the lines
    const int ly0 = 58, lh = 7, shown = 8;
    const int first = grvClamp((int)s_peLine - shown + 1, 0, peN() > shown ? peN() - shown : 0);
    for (int l = first; l < peN() && l < first + shown; l++) {
        const int y = ly0 + (l - first) * lh;
        const bool sel = l == s_peLine;
        if (sel) { oled.drawBox(0, y, 128, lh); oled.setDrawColor(0); }
        oled.drawStr(2, y + 6, peName(peId(l)));
        peFmt(peId(l), buf, bufN);
        oled.drawStr(124 - oled.getStrWidth(buf), y + 6, buf);
        oled.setDrawColor(1);
        if (sel) colRect(0, y, 128, lh, GC_BLACK, GC_YELLOW);
    }
    const char* hint = s_peWhich == 0 ? (live ? "LE CASQUE L'ENTEND AUSSI" : "JACK SEUL: C'EST EQ JACK")
                                      : (live ? "TOUCHES: DRUMS POUR ECOUTER" : "JOUE EN SORTIES = JACK SEUL");
    oled.drawStr(0, 122, hint);
    oled.drawStr(128 - oled.getStrWidth("F4 LIGNE"), 122, "F4 LIGNE");
}
// The runner's metrics (simtParam() 21..): the page (0 none, 1 SPK, 2 JACK), its line, the A/B, which EQ plays (0 / 1)
static uint32_t peMetric(int k) {
    switch (k) {
        case 21: return (uint32_t)(s_peWhich + 1);
        case 22: return s_peLine;
        case 23: return audioOutEqABOn() ? 1u : 0u;
        case 24: return (uint32_t)audioOutEqLive();
        case 25: return g_set.spkOn;
        case 26: return g_set.jkOn;
        case 27: return (uint32_t)(int32_t)g_set.jkLo;
        case 28: return (uint32_t)(int32_t)g_set.jkMid;
        case 29: return (uint32_t)(int32_t)g_set.jkHi;
        case 30: return g_set.jkHp * 10u;
        case 31: return g_set.spkMidHz * 20u;
        case 32: return hcEqOn() ? 1u : 0u;
    }
    return 0;
}

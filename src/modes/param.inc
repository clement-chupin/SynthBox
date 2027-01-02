// MODE_PARAM: the general settings (2026-11-27, the owner: "un mode paramètre permettant de régler des paramètres
// généraux comme le BPM par défaut, le volume par défaut, la qualité audio par défaut, l'interface graphique par
// défaut"). A mode of src/modes/ (proposition 05). The values themselves (GrvSettings g_set, their load / save in the
// flash, what the quality profile changes) are main.cpp's "GENERAL SETTINGS" block.
//
// Eight cards, 5 shown (the list scrolls): BPM, VOLUME (at boot), QUALITE (ECO / NORMAL / HAUTE, at once), THEME (at once), then
// (2026-12-01, the owner: "diviser en 3 paramètres le paramètre de luminosité") LUM ECRAN, LED TOUCHES, LED POTARDS (10..100 %, at
// once), and LANGUE (FR / EN, at once: grvTr()).
// THEME (2026-12-01, the owner: "quand je parle de thème, je parle aussi bien des couleurs, des sprites, et du graphisme que de
// l'organisation des menus"): MINIMALISTE (the menu's pages of cells, as at first: g_set.ui UI_CLASSIC), STANDARD (the game's world map,
// UI_GAME), INDUSTRIEL (the machine panel, UI_INDUS, src/skin_indus.inc), then the card's themes (/THEMES/NAME: their colours / background
// on the theme their theme.txt names as BASE, MINIMALISTE by default).
// JY or P2 picks a card, JX or P4 changes its value (held: repeated, faster after a second), B2 applies the BPM / the
// volume now, B4 puts the card's factory value back. Saved 0.8 s after the last change, and when the mode is left.

// ==================== PARAM STATE ====================
// the EQ SPK / EQ JACK pages (src/modes/param_eq.inc, included after hpcal.inc)
static bool peIsOpen();
static void peOpen(int which);
static void peClose();
static void peFactory(int which, int line);
static void peStep(int d);
static void peLineStep(int d);
static void peKey(uint8_t row, uint8_t col, bool pressed);
static void peDraw(char* buf, size_t bufN);
static uint32_t peMetric(int k);
static int8_t  s_peWhich = -1;                         // -1: the cards; 0 EQ SPK, 1 EQ JACK
static uint8_t s_peLine = 0;
static uint8_t parSel = 0;                       // the card picked: 0 BPM 1 VOLUME 2 QUALITE 3 THEME 4 SCREEN 5 KEYS' LEDS 6 KNOBS' LEDS 7 LANGUE
                                                 // 8 SORTIES 9 BOOST JACK (HWV2, 2026-12-02)
                                                 // 10 EQ SPK 11 EQ JACK (HWV2, 2026-12-16: each opens its page, below)
                                                 // 12 REC CANAUX 13 REC FREQUENCE (HWV2, 2026-12-25: the WAVs recorded, RecWav)
                                                 // 14 CANAUX AUDIO (HWV2, 2026-12-27: the output STEREO / MONO, audioSetMonoOut())
#ifdef GRVEP_HWV2
                                                 // 15 CACHE PISTES (HWV2, 2026-12-27: the background tracks played from memory, src/freeze_ui.inc)
#define PAR_N 16
#else
#define PAR_N 8
#endif
static const char* const kParName[16]  = {"BPM PAR DEFAUT", "VOLUME PAR DEFAUT", "QUALITE AUDIO", "THEME", "LUM ECRAN", "LED TOUCHES",
                                          "LED POTARDS", "LANGUE", "SORTIES", "BOOST JACK", "EQ SPK", "EQ JACK", "REC CANAUX", "REC FREQUENCE",
                                          "CANAUX AUDIO", "CACHE PISTES"};
static void parRateStr(uint32_t hz, char* o, size_t n) {   // 44100 -> "44.1 kHz", 32000 -> "32 kHz"
    if (hz % 1000) snprintf(o, n, "%u.%u kHz", (unsigned)(hz / 1000), (unsigned)(hz % 1000 / 100)); else snprintf(o, n, "%u kHz", (unsigned)(hz / 1000));
}
static const char* const kParOut[3]   = {"HP + JACK", "JACK SEUL", "HP SEUL"};
static const char* const kParLang[2]  = {"FR", "EN"};
static const char* const kParQual[3]  = {"ECO", "NORMAL", "HAUTE"};
#ifdef GRVEP_HWV2
static constexpr int kParUiN = UI_COUNT;               // the built-in themes = the navigations (kNavNames, g_set.ui; 2026-12-05: 9)
#else
static constexpr int kParUiN = 3;                      // (the first board: no colour canvas for the games, the list, the carousel)
#endif

static void parFmt(int k, char* o, size_t n) {
    switch (k) {
        case 0: snprintf(o, n, "%d", g_set.bpm); break;
        case 1: snprintf(o, n, "%d%%", g_set.volPct); break;
        case 2: snprintf(o, n, "%s", kParQual[g_set.quality % 3]); break;
        case 3: snprintf(o, n, "%s", g_set.theme[0] ? g_set.theme : kNavNames[g_set.ui % UI_COUNT]); break;
        case 4: snprintf(o, n, "%d%%", grvBrightPct()); break;
        case 5: snprintf(o, n, "%d%%", grvBrightKeysPct()); break;
        case 6: snprintf(o, n, "%d%%", grvBrightPotsPct()); break;
        case 8: snprintf(o, n, "%s", kParOut[grvOutMode()]); break;
        case 9: snprintf(o, n, "+%d dB", grvJackBoost()); break;
        case 10: case 11: snprintf(o, n, "%s >", (k == 10 ? g_set.spkOn : g_set.jkOn) ? "ON" : "OFF"); break;
        case 12: snprintf(o, n, "%s", g_set.recCh ? "STEREO" : "MONO"); break;
        case 13: parRateStr(kRecRates[g_set.recRate % kRecRateN], o, n); break;
        case 14: snprintf(o, n, "%s", g_set.mono ? "MONO" : "STEREO"); break;
        case 15: snprintf(o, n, "%s", g_set.cache == 1 ? "NON" : g_set.cache == 2 ? "TOUJOURS" : "AUTO"); break;
        default: snprintf(o, n, "%s", kParLang[g_set.lang & 1]); break;
    }
}
static int parThemeN() { return kParUiN + g_themeCount; }   // the built-in themes, then the card's
static int parThemeIdx() {                             // the current one in that list
    if (g_set.theme[0]) for (int i = 0; i < g_themeCount; i++) if (!strcasecmp(g_themeNames[i], g_set.theme)) return kParUiN + i;
    return g_set.ui % kParUiN;
}
static void parThemeSet(int i) {
    i = constrain(i, 0, parThemeN() - 1);
    if (i < kParUiN) { g_set.ui = (uint8_t)i; g_set.theme[0] = 0; }
    else { snprintf(g_set.theme, sizeof g_set.theme, "%s", g_themeNames[i - kParUiN]); g_set.ui = (uint8_t)grvThemeBase(g_set.theme); }
    grvThemeApply(g_set.theme);
}
// One step of the picked card's value (big: the joystick held a while, x5 on BPM / volume).
static void parStep(int d, bool big) {
    switch (parSel) {
        case 0: g_set.bpm = (uint16_t)constrain((int)g_set.bpm + d * (big ? 5 : 1), 40, 300); break;
        case 1: g_set.volPct = (uint8_t)constrain((int)g_set.volPct + d * 5, 0, 200); break;
        case 2: g_set.quality = (uint8_t)constrain((int)g_set.quality + d, 0, 2); grvSettingsApplyQuality(); break;
        case 3: parThemeSet(parThemeIdx() + d); break;
        case 4: g_set.bright = (uint8_t)constrain(grvBrightPct() + d * 10, 10, 100); grvSettingsApplyBright(); break;
        case 5: g_set.brightKeys = (uint8_t)constrain(grvBrightKeysPct() + d * 10, 10, 100); grvSettingsApplyBright(); break;
        case 6: g_set.brightPots = (uint8_t)constrain(grvBrightPotsPct() + d * 10, 10, 100); grvSettingsApplyBright(); break;
        case 8: g_set.pad[0] = (uint8_t)constrain((int)grvOutMode() + d, 0, 2); grvSettingsApplyOutputs(); break;
        case 9: g_set.pad[1] = (uint8_t)constrain((int)grvJackBoost() + d * 3, 0, 12); grvSettingsApplyOutputs(); break;
        case 10: case 11: if (d > 0) peOpen(parSel - 10); return;   // (JX right: the page)
        case 12: g_set.recCh = (uint8_t)constrain((int)g_set.recCh + d, 0, 1); break;
        case 13: g_set.recRate = (uint8_t)constrain((int)g_set.recRate - d, 0, kRecRateN - 1); break;   // (right: a higher rate)
        case 14: g_set.mono = (uint8_t)constrain((int)g_set.mono + d, 0, 1); audioSetMonoOut(g_set.mono != 0); break;   // (right: MONO, at once)
        case 15: g_set.cache = (uint8_t)((g_set.cache + (d > 0 ? 1 : 2)) % 3); break;
        default: g_set.lang = (uint8_t)constrain((int)g_set.lang + d, 0, 1); grvSettingsApplyBright(); break;
    }
    (void)big;
    grvSettingsChanged();
    char v[16]; parFmt(parSel, v, sizeof v);
    potPopupShow(kParName[parSel], v);
}

// ==================== PARAM HOOKS ====================
static CtrlLabels parLabels() {
    return {"CHOIX", "VALEUR", "-", "-", "-", "-", parSel < 2 ? "APPLIQ" : "-", "-", "USINE"};
}
static void parEnter(uint8_t prev) { (void)prev; grvThemeScan(); }
static void parExit(uint8_t next) { (void)next; peClose(); if (g_setSaveAt) grvSettingsSave(); }
static void parButton(uint8_t btn, bool pressed) {
    if (!pressed) return;
    if (btn == 1) {                                // B2: the BPM / the volume now
        if (parSel == 0) { bpm = g_set.bpm; pots[2].value = bpmToPot(bpm); msgShow("BPM", "APPLIQUE"); }
        else if (parSel == 1) { gVolGlobal = kVolUnity * (float)g_set.volPct / 100.0f; msgShow("VOLUME", "APPLIQUE"); }
    }
    if (btn == 3 && peIsOpen()) { peFactory(s_peWhich, s_peLine); msgShow(s_peWhich == 0 ? "EQ SPK" : "EQ JACK", "LIGNE: USINE"); return; }
    if (btn == 3) {                                // B4: the card's factory value
        switch (parSel) {
            case 0: g_set.bpm = kSetFactory.bpm; break;
            case 1: g_set.volPct = kSetFactory.volPct; break;
            case 2: g_set.quality = kSetFactory.quality; grvSettingsApplyQuality(); break;
            case 3: parThemeSet(kSetFactory.ui); break;
            case 4: g_set.bright = kSetFactory.bright; grvSettingsApplyBright(); break;
            case 5: g_set.brightKeys = kSetFactory.brightKeys; grvSettingsApplyBright(); break;
            case 6: g_set.brightPots = kSetFactory.brightPots; grvSettingsApplyBright(); break;
            case 8: g_set.pad[0] = 0; grvSettingsApplyOutputs(); break;
            case 9: g_set.pad[1] = 0; grvSettingsApplyOutputs(); break;
            case 10: case 11: peFactory(parSel - 10, -1); break;
            case 12: g_set.recCh = kSetFactory.recCh; break;
            case 13: g_set.recRate = kSetFactory.recRate; break;
            case 14: g_set.mono = kSetFactory.mono; audioSetMonoOut(g_set.mono != 0); break;
            case 15: g_set.cache = kSetFactory.cache; break;
            default: g_set.lang = kSetFactory.lang; grvSettingsApplyBright(); break;
        }
        grvSettingsChanged();
        msgShow(kParName[parSel], "USINE");
    }
}
static void parKey(uint8_t row, uint8_t col, bool pressed) { if (peIsOpen()) peKey(row, col, pressed); }   // (no sound here, but in the EQ pages)
static void parPots() {
    static float acc[2] = {0.0f, 0.0f};
    acc[0] += pots[1].rawDelta * 8.0f;             // P2: the card, 1/8 of a turn each
    if (peIsOpen()) {                              // the EQ pages: P2 the line, P4 the value
        if (fabsf(acc[0]) >= 1.0f) { const int m = (int)acc[0]; acc[0] -= (float)m; peLineStep(m); }
        acc[1] += pots[3].rawDelta * 12.0f;
        while (fabsf(acc[1]) >= 1.0f) { const int d = acc[1] > 0 ? 1 : -1; acc[1] -= (float)d; peStep(d); }
        return;
    }
    if (fabsf(acc[0]) >= 1.0f) { const int m = (int)acc[0]; acc[0] -= (float)m; parSel = (uint8_t)constrain((int)parSel + m, 0, PAR_N - 1); }
    static const float kPerTurn[15] = {120.0f, 40.0f, 8.0f, 8.0f, 9.0f, 9.0f, 9.0f, 4.0f, 6.0f, 8.0f, 4.0f, 4.0f, 4.0f, 6.0f, 4.0f};   // P4: a turn = 120 BPM / 200 % / 8 choices / 10..100 %
    acc[1] += pots[3].rawDelta * kPerTurn[parSel];
    while (fabsf(acc[1]) >= 1.0f) { const int d = acc[1] > 0 ? 1 : -1; acc[1] -= (float)d; parStep(d, false); }
}
static void parTick() {
    // the joystick: JY the card, JX the value; held, repeated (400 ms, then every 120 ms; x5 after a second)
    static unsigned long nextY = 0, nextX = 0, sinceX = 0;
    const unsigned long now = millis();
    const float jx = cachedJoyX / 64.0f, jy = cachedJoyY / 64.0f;
    const int dy = jy > 0.5f ? 1 : (jy < -0.5f ? -1 : 0), dx = jx > 0.5f ? 1 : (jx < -0.5f ? -1 : 0);
#ifdef GRVEP_HWV2
    {   // encoder B pushed: an EQ card's page opened / the page closed (the click chain leaves B's push to the mode)
        static bool bWas = false;
        const bool b = hwv2EncPushHeld(1) && !hwv2JoyPushHeld() && !menuOpen;
        if (b && !bWas) { if (peIsOpen()) peClose(); else if (parSel == 10 || parSel == 11) peOpen(parSel - 10); }
        bWas = b;
    }
#endif
    const bool pe = peIsOpen();
    if (!dy) nextY = 0;
    else if (!nextY || (long)(now - nextY) >= 0) { if (pe) peLineStep(dy); else parSel = (uint8_t)constrain((int)parSel + dy, 0, PAR_N - 1); nextY = now + (nextY ? 180 : 400); }
    if (!dx) { nextX = 0; sinceX = 0; }
    else if (!nextX || (long)(now - nextX) >= 0) {
        if (!sinceX) sinceX = now;
        if (pe) peStep(dx); else parStep(dx, now - sinceX > 1000);
        nextX = now + (nextX ? 120 : 400);
    }
    grvSettingsTick();
}
// The cards' icons (16 x 16 at x, y), animated: the metronome swings at the default tempo, the speaker's waves follow
// the volume, the quality's bars, the interface's screen (a menu's lines or a little island).
static void parIcon(int k, int x, int y) {
    switch (k) {
        case 0: {   // metronome
            oled.drawLine(x + 3, y + 15, x + 6, y + 1); oled.drawLine(x + 13, y + 15, x + 10, y + 1);
            oled.drawHLine(x + 6, y + 1, 5); oled.drawHLine(x + 2, y + 15, 13);
            const float ph = (float)(millis() % (unsigned long)(120000UL / g_set.bpm)) / (60000.0f / g_set.bpm);
            const float a = sinf(ph * 3.14159f) * 0.6f;   // one swing a beat
            oled.drawLine(x + 8, y + 13, x + 8 + (int)lroundf(sinf(a) * 9.0f), y + 13 - (int)lroundf(cosf(a) * 9.0f));
            break;
        }
        case 1: {   // speaker + its waves
            oled.drawBox(x + 1, y + 5, 4, 6);
            oled.drawTriangle(x + 4, y + 8, x + 9, y + 2, x + 9, y + 14);
            const int w = g_set.volPct == 0 ? 0 : g_set.volPct < 70 ? 1 : g_set.volPct < 140 ? 2 : 3;
            for (int i = 0; i < w; i++) oled.drawCircle(x + 9, y + 8, 3 + i * 2, U8G2_DRAW_UPPER_RIGHT | U8G2_DRAW_LOWER_RIGHT);
            if (!w) { oled.drawLine(x + 11, y + 5, x + 15, y + 11); oled.drawLine(x + 15, y + 5, x + 11, y + 11); }
            break;
        }
        case 2: {   // the chip and its bars
            oled.drawFrame(x + 2, y + 2, 12, 12);
            for (int i = 0; i < 4; i++) { oled.drawHLine(x, y + 4 + i * 3, 2); oled.drawHLine(x + 14, y + 4 + i * 3, 2); }
            for (int i = 0; i <= g_set.quality; i++) oled.drawBox(x + 4 + i * 3, y + 10 - i * 2, 2, 2 + i * 2);
            break;
        }
        case 5: {   // the keys: a 3 x 3 of squares, as many lit as the brightness
            const int lit = 1 + grvBrightKeysPct() * 8 / 100;
            for (int i = 0; i < 9; i++) { const int bx = x + 1 + (i % 3) * 5, by = y + 1 + (i / 3) * 5; if (i < lit) oled.drawBox(bx, by, 4, 4); else oled.drawFrame(bx, by, 4, 4); }
            break;
        }
        case 6: {   // a knob, its pointer as far as the brightness
            oled.drawCircle(x + 8, y + 8, 6);
            const float a = (-135.0f + grvBrightPotsPct() * 2.7f) * 0.0174533f;
            oled.drawLine(x + 8, y + 8, x + 8 + (int)lroundf(sinf(a) * 5), y + 8 - (int)lroundf(cosf(a) * 5));
            break;
        }
        case 10: case 11: {   // a speaker / a jack's plug, and an EQ's curve
            if (k == 10) { oled.drawBox(x, y + 6, 2, 4); oled.drawTriangle(x + 2, y + 8, x + 5, y + 4, x + 5, y + 12); }
            else { oled.drawBox(x + 1, y + 3, 3, 6); oled.drawBox(x + 2, y + 9, 1, 5); }
            oled.drawLine(x + 7, y + 13, x + 9, y + 7); oled.drawLine(x + 9, y + 7, x + 12, y + 9); oled.drawLine(x + 12, y + 9, x + 15, y + 5);
            break;
        }
        case 8: case 9: {   // a speaker and a jack's plug, the one off crossed (SORTIES) / the plug's waves (BOOST)
            oled.drawBox(x + 1, y + 5, 3, 6); oled.drawTriangle(x + 4, y + 8, x + 8, y + 3, x + 8, y + 13);
            oled.drawBox(x + 11, y + 2, 3, 6); oled.drawBox(x + 12, y + 8, 1, 6);
            if (k == 8 && grvOutMode() == 1) oled.drawLine(x, y + 2, x + 9, y + 14);
            if (k == 8 && grvOutMode() == 2) oled.drawLine(x + 9, y + 2, x + 15, y + 14);
            if (k == 9) for (int i = 0; i < grvJackBoost() / 3; i++) oled.drawPixel(x + 15, y + 12 - i * 3);
            break;
        }
        case 12: {   // one speaker or two
            oled.drawBox(x + 1, y + 5, 2, 6); oled.drawTriangle(x + 3, y + 8, x + 6, y + 4, x + 6, y + 12);
            if (g_set.recCh) { oled.drawBox(x + 13, y + 5, 2, 6); oled.drawTriangle(x + 13, y + 8, x + 10, y + 4, x + 10, y + 12); }
            break;
        }
        case 14: {   // the output: a speaker each side (STEREO), or one in the middle and its waves (MONO)
            if (g_set.mono) {
                oled.drawBox(x + 4, y + 5, 2, 6); oled.drawTriangle(x + 6, y + 8, x + 9, y + 4, x + 9, y + 12);
                oled.drawCircle(x + 9, y + 8, 4, U8G2_DRAW_UPPER_RIGHT | U8G2_DRAW_LOWER_RIGHT);
            } else {
                oled.drawBox(x + 1, y + 5, 2, 6); oled.drawTriangle(x + 3, y + 8, x + 6, y + 4, x + 6, y + 12);
                oled.drawBox(x + 13, y + 5, 2, 6); oled.drawTriangle(x + 13, y + 8, x + 10, y + 4, x + 10, y + 12);
                oled.drawPixel(x + 7, y + 15); oled.drawPixel(x + 9, y + 15);
            }
            break;
        }
        case 15: {   // a loop, and what holds it
            oled.drawCircle(x + 8, y + 7, 5); oled.drawTriangle(x + 12, y + 1, x + 12, y + 6, x + 15, y + 3);
            if (g_set.cache != 1) oled.drawBox(x + 6, y + 5, 5, 5);
            break;
        }
        case 13: {   // a wave sampled: as many dots as the rate is high
            const int step = 1 + g_set.recRate % kRecRateN;
            for (int i = 0; i <= 15; i += step) oled.drawBox(x + i, y + 8 - (int)lroundf(sinf(i * 0.42f) * 5.0f), 1 + (step > 3), 1 + (step > 3));
            oled.drawHLine(x, y + 15, 16);
            break;
        }
        case 7: {   // the language
            oled.drawRFrame(x, y + 2, 16, 12, 2);
            oled.setFont(u8g2_font_4x6_tf);
            oled.drawStr(x + 4, y + 10, kParLang[g_set.lang & 1]);
            break;
        }
        case 4: {   // a sun: its rays as long as the brightness
            oled.drawCircle(x + 8, y + 8, 3);
            const int len = 1 + grvBrightPct() * 3 / 100;
            for (int i = 0; i < 8; i++) {
                const float a = i * 0.785398f;
                const float c = cosf(a), sn = sinf(a);
                oled.drawLine(x + 8 + (int)lroundf(c * 5), y + 8 + (int)lroundf(sn * 5), x + 8 + (int)lroundf(c * (5 + len)), y + 8 + (int)lroundf(sn * (5 + len)));
            }
            break;
        }
        default: {  // the screen
            oled.drawRFrame(x, y + 1, 16, 12, 2); oled.drawHLine(x + 5, y + 15, 6);
            if (g_set.ui == UI_INDUS) {   // a knob and an LED
                oled.drawCircle(x + 6, y + 7, 3); oled.drawLine(x + 6, y + 7, x + 6, y + 4); oled.drawBox(x + 11, y + 6, 2, 2);
            } else if (g_set.ui == UI_GAME) {
                oled.drawDisc(x + 8, y + 7, 3);
                if ((millis() / 300) & 1) oled.drawPixel(x + 3, y + 10); else oled.drawPixel(x + 12, y + 4);
            } else for (int i = 0; i < 3; i++) oled.drawHLine(x + 3, y + 4 + i * 3, 10);
            break;
        }
    }
}
static void parDraw(char* buf, size_t bufN) {
    if (peIsOpen()) { peDraw(buf, bufN); return; }
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(0, 7, "PARAMETRES");
    oled.drawHLine(0, 9, 128);
    drawBtnRow(MODE_PARAM, 17);
    const int first = constrain((int)parSel - 2, 0, PAR_N - 5);   // 5 cards of 18 px shown, the list scrolls (8 since 2026-12-01)
    if (first > 0) oled.drawTriangle(124, 18, 121, 21, 127, 21);
    if (first + 5 < PAR_N) oled.drawTriangle(124, 113, 121, 110, 127, 110);
    for (int k = first; k < first + 5; k++) {
        const int y = 20 + (k - first) * 18;
        const bool sel = k == parSel;
        if (sel) { oled.drawRBox(0, y, 128, 17, 3); oled.setDrawColor(0); }
        else oled.drawRFrame(0, y, 128, 17, 3);
        parIcon(k, 3, y);
        oled.setFont(u8g2_font_4x6_tf);
        oled.drawStr(24, y + 7, kParName[k]);
        oled.setFont(u8g2_font_6x10_tf);
        parFmt(k, buf, bufN);
        const int w = oled.getStrWidth(buf);
        const int ay = y + 11;
        oled.drawStr(124 - w - (sel ? 8 : 0), y + 15, buf);
        if (sel) {                                 // the arrows: where JX can still go
            const bool lo = (k == 0 && g_set.bpm <= 40) || (k == 1 && g_set.volPct == 0) || (k == 2 && g_set.quality == 0) || (k == 3 && parThemeIdx() == 0)
                            || (k == 4 && grvBrightPct() <= 10) || (k == 5 && grvBrightKeysPct() <= 10) || (k == 6 && grvBrightPotsPct() <= 10)
                            || (k == 7 && g_set.lang == 0) || (k == 8 && grvOutMode() == 0) || (k == 9 && grvJackBoost() == 0)
                            || k == 10 || k == 11 || (k == 12 && !g_set.recCh) || (k == 13 && g_set.recRate == kRecRateN - 1) || (k == 14 && !g_set.mono);
            const bool hi = (k == 0 && g_set.bpm >= 300) || (k == 1 && g_set.volPct >= 200) || (k == 2 && g_set.quality == 2) || (k == 3 && parThemeIdx() >= parThemeN() - 1)
                            || (k == 4 && grvBrightPct() >= 100) || (k == 5 && grvBrightKeysPct() >= 100) || (k == 6 && grvBrightPotsPct() >= 100)
                            || (k == 7 && g_set.lang == 1) || (k == 8 && grvOutMode() == 2) || (k == 9 && grvJackBoost() >= 12)
                            || (k == 12 && g_set.recCh) || (k == 13 && g_set.recRate == 0) || (k == 14 && g_set.mono);
            if (!lo) oled.drawTriangle(124 - w - 16, ay, 124 - w - 12, ay - 3, 124 - w - 12, ay + 3);
            if (!hi && (k < 10 || k > 11)) oled.drawTriangle(124, ay, 120, ay - 3, 120, ay + 3);
        }
        oled.setDrawColor(1);
    }
    // what the picked card does
    static const char* const kDesc[15][2] = {
        {"LE TEMPO AU DEMARRAGE", "B2: TOUT DE SUITE  B4: USINE"},
        {"LE VOLUME AU DEMARRAGE", "B2: TOUT DE SUITE  B4: USINE"},
        {nullptr, nullptr}, {nullptr, nullptr},
        {"L'ECRAN, DE SUITE", "B4: USINE (100%)"},
        {"LES LED DES TOUCHES, DE SUITE", "B4: USINE (100%)"},
        {"LES LED DES POTARDS, DE SUITE", "B4: USINE (100%)"},
        {"FRANCAIS / ENGLISH, DE SUITE", "B4: USINE (FR)"},
        {nullptr, nullptr},
        {"PLUS FORT, PLUS COMPRESSE A FOND;", "LE HP AUSSI S'IL EST ALLUME"},
        {"L'EQ DU HAUT-PARLEUR, TOUJOURS", "ACTIF: DROITE OU B POUSSE: OUVRIR"},
        {"L'EQ DU CASQUE (SORTIES:", "JACK SEUL): DROITE: OUVRIR"},
        {"LES .WAV ENREGISTRES: ENTREE,", "SORTIE, REC (SES PISTES: MONO)"},
        {"LES .WAV ENREGISTRES: MOINS,", "PLUS PETIT ET PLUS LO-FI"},
        {"MONO: UN CANAL APRES LE MIX,", "MOINS DE CALCUL (FX, EQ DU HP)"},
    };
    static const char* const kOutDesc[3][2] = {
        {"LE HAUT-PARLEUR ET LE JACK", "B4: USINE"},
        {"LE HAUT-PARLEUR ETEINT", "(SON AMPLI COUPE)"},
        {"LE JACK COUPE, SAUF SA GAUCHE:", "LE HP JOUE CE CANAL (CARTE)"},
    };
    static const char* const kQualDesc[3][2] = {
        {"TOUT LE SON A 16 kHz:", "MOINS DE CALCUL, LO-FI"},
        {"FX JUSQU'A 85% CPU, RACK FM 6", "CORDES 24: LES VALEURS MESUREES"},
        {"FX JUSQU'A 90% CPU: PLUS D'FX,", "DES BLOCS EN RETARD POSSIBLES"},
    };
    static const char* const kUiDesc[UI_COUNT + 1][2] = {
        {"LES MENUS EN PAGES DE CASES,", "SOBRE, COMME A L'ORIGINE"},
        {"LA CARTE DU MONDE: JOYSTICK", "POUR MARCHER, CLIC: ENTRER"},
        {"UN PANNEAU DE MACHINE: ECRAN LCD,", "TOUCHES A LED, ACIER, PLAQUES"},
        {"UNE LISTE: HAUT / BAS, DROITE:", "ENTRER, GAUCHE: RETOUR"},
        {"UN CARROUSEL: GAUCHE / DROITE", "TOURNE, BAS: ENTRER"},
        {"DES SALLES ET DES COULOIRS,", "LES MODES DANS DES COFFRES"},
        {"DES NIVEAUX SUR UNE ROUTE, LES", "MODES: TUYAUX ET BLOCS"},
        {"DES PLANETES, UN VAISSEAU, LES", "MODES: LUNES EN ORBITE"},
        {"UN JEU DE L'OIE, PUIS UNE", "LIGNE DE METRO PAR ONGLET"},
        {"UN THEME DE LA CARTE SD (/THEMES)", "SES MENUS, SES SPRITES, SA NAV"},
    };
    static char s_ecoD[36];
    static const char* s_ecoDesc[2] = {"EN ECO, LE SON EST A 16 kHz:", s_ecoD};
    if (parSel == 13 && kRecRates[g_set.recRate % kRecRateN] > audioSampleRate()) { char r[12]; parRateStr(audioSampleRate(), r, sizeof r); snprintf(s_ecoD, sizeof s_ecoD, "ENREGISTRE EN %s", r); }
    const char* const* d = parSel == 13 && kRecRates[g_set.recRate % kRecRateN] > audioSampleRate() ? s_ecoDesc : parSel == 2 ? kQualDesc[g_set.quality % 3] : parSel == 3 ? kUiDesc[g_set.theme[0] ? UI_COUNT : g_set.ui % UI_COUNT]
                         : parSel == 8 ? kOutDesc[grvOutMode()] : kDesc[parSel];
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(0, 117, d[0]);
    oled.drawStr(0, 124, d[1]);
}
static void parLeds() { for (int i = 0; i < NUM_LEDS; i++) leds[i] = CRGB(0, 0, 0); }
// The runner's metrics (simtParam()): 0 the card (1-based), 1 BPM, 2 volume %, 3 quality, 4 interface,
// 5 the menu's tab / land, 6 the menu's item (1-based, 0 on the tab bar / the map), 7 a save waiting, 8 the global volume (%),
// 9 the brightness (%).
uint32_t simtParam(int k) {
    switch (k) {
        case 0: return parSel + 1u;
        case 1: return g_set.bpm;
        case 2: return g_set.volPct;
        case 3: return g_set.quality;
        case 4: return g_set.ui;
        case 5: return menuCategory;
        case 6: return menuOnTabBar ? 0u : (uint32_t)(menuRow * menuCols() + menuCol + 1);
        case 7: return g_setSaveAt ? 1u : 0u;
        case 8: return (uint32_t)lroundf(gVolGlobal / kVolUnity * 100.0f);
        case 9: return (uint32_t)grvBrightPct();
        case 10: return (uint32_t)grvBrightKeysPct();
        case 11: return (uint32_t)grvBrightPotsPct();
        case 12: return g_set.lang;
        case 13: return (uint32_t)parThemeIdx();
        case 16: return (uint32_t)MENU_TAB_COUNT;
        case 17: return (uint32_t)menuCols();
        case 14: return grvOutMode();
        case 15: return grvJackBoost();
        case 18: return g_set.spkHp * 10u;
        case 19: return (uint32_t)(int32_t)g_set.spkHi;
        case 20: return (uint32_t)(int32_t)g_set.spkMid;
        case 60: return recFmtCh();                                  // the WAVs' channels (1 / 2) and rate (Hz: what is written)
        case 61: return recFmtRate();
        case 62: return g_set.mono;                                  // the output: 0 stereo, 1 mono (PARAM's CANAUX AUDIO)
    }
    return peMetric(k);
}
void simtRecFmt(int ch, int hz) {   // the runner's "recfmt CH HZ" (the nearest rate of kRecRates[])
    g_set.recCh = ch == 2 ? 1 : 0;
    int best = 0;
    for (int i = 1; i < kRecRateN; i++) if (abs((int)kRecRates[i] - hz) < abs((int)kRecRates[best] - hz)) best = i;
    g_set.recRate = (uint8_t)best;
}
// The runner's / the bridge's "monoout 0|1" (PARAM's CANAUX AUDIO): save false = the output only, the owner's setting untouched (the
// bridge; "end" gives it back: simtMonoOut(-1))
void simtMonoOut(int on, bool save) {
    if (on < 0) { audioSetMonoOut(g_set.mono != 0); return; }
    if (save) g_set.mono = on ? 1 : 0;
    audioSetMonoOut(on != 0);
}
void simtSettingsReload() { grvSettingsLoad(true); }
void simtSetUi(int ui) { g_set.ui = (uint8_t)(ui >= 0 && ui < UI_COUNT ? ui : UI_CLASSIC); g_set.theme[0] = 0; grvThemeApply(g_set.theme); }
// The board bridge: the owner's navigation / theme kept at a test's first "ui" (restore false), put back at its "end" (restore true).
static bool s_uiKept = false; static uint8_t s_uiKeptUi = 0; static char s_uiKeptTheme[sizeof g_set.theme];
void simtUiKeep(bool restore) {
    if (!restore) { if (!s_uiKept) { s_uiKept = true; s_uiKeptUi = g_set.ui; memcpy(s_uiKeptTheme, g_set.theme, sizeof s_uiKeptTheme); } return; }
    if (!s_uiKept) return;
    s_uiKept = false; g_set.ui = s_uiKeptUi; memcpy(g_set.theme, s_uiKeptTheme, sizeof g_set.theme); grvThemeApply(g_set.theme);
}
void simtSetTheme(const char* name) { snprintf(g_set.theme, sizeof g_set.theme, "%s", name); g_set.ui = (uint8_t)grvThemeBase(g_set.theme); grvThemeApply(g_set.theme); }

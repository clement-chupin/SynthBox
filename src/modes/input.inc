// MODE_INPUT — every control's name and state, live (2026-11-30, the owner: "un mode qui me permette de debug les input, savoir le nom de
// tous les contrôles"). HWV2: the 4 x 4, F1-F4, PLAY / B1-B3, the encoders and their pushes, the joystick and its push, the 8 knobs, and
// the mux's raw readings of the buttons; the last control that changed is named in the header and on the serial port ("[IN] ...").
// Nothing here makes a sound: the keys do nothing, R1-R3 are only shown (hwv2PotsToAccum()), the click is only shown. PLAY held = the menu,
// as everywhere. F1-F4 still act as B1-B4 (play...). On the first board: its grid and pots only.

static char s_inLast[24] = "-";
static void inEvent(const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vsnprintf(s_inLast, sizeof s_inLast, fmt, ap);
    va_end(ap);
    Serial.printf("[IN] %s\n", s_inLast);
}

static CtrlLabels inLabels() { return {"-", "-", "-", "-", "-", "-", "-", "-", "-"}; }
static void inEnter(uint8_t prev) { (void)prev; snprintf(s_inLast, sizeof s_inLast, "-"); }
static void inButton(uint8_t btn, bool pressed) { (void)btn; (void)pressed; }
static void inKey(uint8_t row, uint8_t col, bool pressed) { (void)row; (void)col; (void)pressed; }
static void inPots() {}
static void inLeds() { for (int i = 0; i < NUM_LEDS; i++) leds[i] = CRGB(0, 0, 0); }

#ifdef GRVEP_HWV2
static const char* const kInKnob[HWV2_KNOBS] = {"VOL", "K1", "K2", "K3", "K4", "R1", "R2", "R3"};
static const char* const kInBtn[4] = {"PLAY", "B1", "B2", "B3"};
static const uint8_t kInBtnCh[4] = {1, 2, 3, 4};   // their mux channels (include/board_hwv2.h's HWV2_MUX_SW23 / 22 / 19 / 21)

static void inTick() {   // what changed since the last pass: named in the header and on the serial port
    static bool init = false;
    static bool pad[4][4], fn[4], btn[4], encP[2], joyP;
    static int enc[2];
    static float knob[HWV2_KNOBS];
    static int jx, jy;
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) {
        const bool h = hwv2PadHeld(r, c);
        if (init && h != pad[r][c]) inEvent("TOUCHE L%d C%d %s", r + 1, c + 1, h ? "ON" : "off");
        pad[r][c] = h;
    }
    for (int i = 0; i < 4; i++) {
        const bool f = hwv2FnHeld(i), b = hwv2ButtonHeld(i);
        if (init && f != fn[i]) inEvent("F%d (=B%d) %s", i + 1, i + 1, f ? "ON" : "off");
        if (init && b != btn[i]) inEvent("%s %s (raw %u)", kInBtn[i], b ? "ON" : "off", (unsigned)hwv2MuxRaw(kInBtnCh[i]));
        fn[i] = f; btn[i] = b;
    }
    for (int e = 0; e < 2; e++) {
        const int t = hwv2EncTotal(e);
        const bool p = hwv2EncPushHeld(e);
        if (init && t != enc[e]) inEvent("ENC %c %+d (total %d)", 'A' + e, t - enc[e], t);
        if (init && p != encP[e]) inEvent("ENC %c PUSH %s", 'A' + e, p ? "ON" : "off");
        enc[e] = t; encP[e] = p;
    }
    const bool jp = hwv2JoyPushHeld();
    if (init && jp != joyP) inEvent("JOY PUSH %s (raw %u)", jp ? "ON" : "off", (unsigned)hwv2MuxRaw(5));
    joyP = jp;
    const int x = hwv2JoyRaw(0), y = hwv2JoyRaw(1);
    if (init && (abs(x - jx) > 300 || abs(y - jy) > 300)) { inEvent("JOY X %d Y %d", x, y); jx = x; jy = y; }
    if (!init) { jx = x; jy = y; }
    for (int k = 0; k < HWV2_KNOBS; k++) {
        const float v = hwv2KnobPos(k);
        if (init && fabsf(v - knob[k]) > 0.02f) { inEvent("%s %.2f", kInKnob[k], v); knob[k] = v; }
        if (!init) knob[k] = v;
    }
    init = true;
}

static void inDraw(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "INPUT  %s", s_inLast);
    oled.drawStr(0, 6, buf);
    oled.drawHLine(0, 8, 128);
    // the function row and the buttons: a box each, filled while held
    for (int i = 0; i < 4; i++) {
        const int x = i * 16;
        snprintf(buf, bufN, "F%d", i + 1);
        if (hwv2FnHeld(i)) { oled.drawBox(x, 10, 15, 8); oled.setDrawColor(0); } else oled.drawFrame(x, 10, 15, 8);
        oled.drawStr(x + 4, 16, buf); oled.setDrawColor(1);
        const int bx = 64 + i * 16;
        if (hwv2ButtonHeld(i)) { oled.drawBox(bx, 10, 15, 8); oled.setDrawColor(0); } else oled.drawFrame(bx, 10, 15, 8);
        oled.drawStr(bx + 1, 16, i ? kInBtn[i] : "PL"); oled.setDrawColor(1);
    }
    colRect(0, 8, 64, 8, GC_YELLOW);
    colRect(64, 8, 64, 8, GC_GREEN);
    // the 4 x 4
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) {
        const int x = c * 16, y = 20 + r * 8;
        if (hwv2PadHeld(r, c)) oled.drawBox(x, y, 15, 7); else oled.drawFrame(x, y, 15, 7);
    }
    colRect(0, 16, 64, 40, GC_CYAN);
    // the joystick: its position in a box, its push
    const int jx = hwv2JoyRaw(0), jy = hwv2JoyRaw(1);
    oled.drawFrame(66, 20, 31, 31);
    oled.drawDisc(66 + 15 + (jx - 2048) * 13 / 2048, 20 + 15 + (jy - 2048) * 13 / 2048, 2);
    if (hwv2JoyPushHeld()) oled.drawBox(79, 33, 5, 5);
    snprintf(buf, bufN, "%4d", jx); oled.drawStr(98, 26, buf);
    snprintf(buf, bufN, "%4d", jy); oled.drawStr(98, 33, buf);
    oled.drawStr(98, 40, hwv2JoyPushHeld() ? "PUSH" : "push");
    // the encoders: their total, their push
    for (int e = 0; e < 2; e++) {
        snprintf(buf, bufN, "ENC%c %+d %s", 'A' + e, hwv2EncTotal(e), hwv2EncPushHeld(e) ? "PUSH" : "");
        oled.drawStr(0, 60 + e * 7, buf);
    }
    colRect(64, 16, 64, 40, GC_PINK);
    colRect(0, 56, 128, 16, GC_VIOLET);
    // the 8 knobs: name, position, a bar
    for (int k = 0; k < HWV2_KNOBS; k++) {
        const int col = k / 4, row = k % 4, x = col * 64, y = 74 + row * 8;
        const float v = hwv2KnobPos(k);
        snprintf(buf, bufN, "%s %3d", kInKnob[k], (int)lroundf(v * 100.0f));
        oled.drawStr(x, y + 6, buf);
        oled.drawFrame(x + 30, y + 1, 32, 5);
        oled.drawBox(x + 30, y + 1, (int)(v * 32.0f), 5);
    }
    for (int k = 0; k < HWV2_KNOBS; k++) colRect((k / 4) * 64, 72 + (k % 4) * 8, 64, 8, kGrvKnobCol[k]);
    // the mux's raw readings of the buttons and the push (a button reads high pushed: > 2048)
    snprintf(buf, bufN, "RAW PL%u 1:%u 2:%u 3:%u J:%u", (unsigned)hwv2MuxRaw(1), (unsigned)hwv2MuxRaw(2), (unsigned)hwv2MuxRaw(3),
             (unsigned)hwv2MuxRaw(4), (unsigned)hwv2MuxRaw(5));
    oled.drawStr(0, 113, buf);
    oled.drawStr(0, 121, "POUSSOIR A = MENU");
    colRect(0, 104, 128, 24, GC_GREY);
}
#else
static void inTick() {
    static bool st[KBD_ROWS][KBD_COLS];
    for (int r = 0; r < KBD_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        if (keyState[r][c] != st[r][c]) inEvent("TOUCHE %d,%d %s", r, c, keyState[r][c] ? "ON" : "off");
        st[r][c] = keyState[r][c];
    }
}
static void inDraw(char* buf, size_t bufN) {
    oled.setFont(u8g2_font_4x6_tf);
    snprintf(buf, bufN, "INPUT  %s", s_inLast);
    oled.drawStr(0, 6, buf);
    oled.drawHLine(0, 8, 128);
    for (int r = 0; r < KBD_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int x = c * 16, y = 12 + (KBD_ROWS - 1 - r) * 9;
        if (keyState[r][c]) oled.drawBox(x, y, 15, 8); else oled.drawFrame(x, y, 15, 8);
    }
    for (int i = 0; i < 7; i++) { snprintf(buf, bufN, "P%d %.2f", i + 1, pots[i].value); oled.drawStr((i % 4) * 32, 70 + (i / 4) * 8, buf); }
}
#endif

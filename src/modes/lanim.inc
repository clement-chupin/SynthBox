// MODE_LANIM: LED animations (flash, rainbow, chase, noise, organic), pot-controlled. A mode of src/modes/ (proposition 05),
// included at the end of main.cpp (mode_table.inc has its hooks).

// ==================== LANIM STATE (MODE_LANIM) ====================
static uint8_t lanimIdx = 0;  // 0=FLASH 1=RBOW 2=CHSE 3=NOIS 4=ORGA

static CtrlLabels lanimLabels() {
    // P1/P3 are globally reserved (Volume/BPM, applied unconditionally before
    // this switch even runs — see this file's own CtrlLabels comment) — LANIM
    // used to read pots[0]/pots[2] directly for Spd/Hue, silently double-mapped
    // onto Volume/BPM instead of its own free P2/P4-P7 slots (reported: only the
    // Volume-doubling pot seemed to do anything, and even that was mislabeled).
    return {"SPD", "DENS", "HUE", "BRI", "-", "-", "NEXT", "-", "PREV"};
}

static void lanimButton(uint8_t btn, bool pressed) {
    (void)pressed;
    if (btn==1) lanimIdx = (uint8_t)((lanimIdx + 1) % 5);
    if (btn==3) lanimIdx = (uint8_t)((lanimIdx + 4) % 5);
}

static void lanimDraw(char* buf, size_t bufN) {
    (void)buf; (void)bufN;
    static const char* kLAnimNames[] = {"FLASH","RBOW","CHSE","NOIS","ORGA"};
    oled.setFont(u8g2_font_5x7_tf);
    char lhdr[24];
    snprintf(lhdr, sizeof(lhdr), "LANIM  %s", kLAnimNames[lanimIdx % 5]);
    oled.drawStr(0, 7, lhdr);
    oled.drawHLine(0, 9, 128);
    drawBtnRow(MODE_LANIM, 17);
    oled.setFont(u8g2_font_4x6_tf);
    // Pot indicators — 2x2 grid instead of 4 stacked rows, same layout
    // convention as the FX menu / EUCLI's own bottom-half grids. P2/P4/P5/P6
    // (pots[1]/[3]/[4]/[5]) — NOT pots[0]/pots[2] (P1/P3), which are globally
    // Volume/BPM for every mode without exception (see ctrlLabelsFor's own
    // comment) and were silently double-mapped onto Spd/Hue here before.
    static const char* lPotNames[] = {"Spd","Dens","Hue","Bri"};
    static const uint8_t lPotIdx[]  = {1, 3, 4, 5};
    {
        const int gridY = 21, cellW = 64, cellH = 30;
        for (int i = 0; i < 4; i++) {
            int col, row; potGridPos(lPotIdx[i], col, row);
            int x0 = col * cellW, y0 = gridY + row * cellH;
            oled.drawStr(x0 + 2, y0 + 8, lPotNames[i]);
            int bw = (int)(pots[lPotIdx[i]].value * (cellW - 8));
            oled.drawFrame(x0 + 2, y0 + 11, cellW - 6, 10);
            if (bw > 0) oled.drawBox(x0 + 3, y0 + 12, bw, 8);
        }
    }
    oled.drawStr(0, 119, "key=nxt");
}

static void lanimLeds() {
    static const char* kLanimNames[] = {"FLASH","RBOW","CHSE","NOIS","ORGA"};
    uint8_t ai = lanimIdx % 5;
    uint32_t nowL = millis();
    // P2/P4/P5/P6 (pots[1]/[3]/[4]/[5]) — see drawScreen's own MODE_LANIM
    // case for why NOT pots[0]/pots[2] (P1/P3 are globally Volume/BPM).
    float spd = pots[1].value * 2.0f + 0.1f;
    float p2  = pots[3].value;
    uint8_t hue = (uint8_t)(pots[4].value * 255.0f);
    uint8_t bri = (uint8_t)(50 + pots[5].value * 205.0f);
    if (ai == 0) {  // FLASH — random flashes
        static uint32_t lFlashMs[NUM_LEDS]  = {};
        static uint8_t  lFlashHue[NUM_LEDS] = {};
        static uint32_t lFlashLast = 0;
        uint32_t rate = max((uint32_t)5, (uint32_t)(150.0f / (spd * (p2 * 0.9f + 0.1f) + 0.01f)));
        if (nowL - lFlashLast >= rate) {
            lFlashLast = nowL;
            for (int li = 0; li < NUM_LEDS; li++) {
                if ((uint32_t)random(100) < (uint32_t)(p2 * 40 + 5)) {
                    lFlashMs[li]  = nowL;
                    lFlashHue[li] = hue + (uint8_t)(random(60) - 30);
                }
            }
        }
        for (int li = 0; li < NUM_LEDS; li++) {
            uint32_t age = nowL - lFlashMs[li];
            if (age < 120) {
                uint8_t fb = (uint8_t)((1.0f - age / 120.0f) * bri);
                leds[li] = CHSV(lFlashHue[li], 200, fb);
            } else {
                leds[li] = CRGB::Black;
            }
        }
    } else if (ai == 1) {  // RBOW — rainbow sweep
        uint8_t hoff = (uint8_t)(nowL * spd * 0.04f);
        uint8_t spread = (uint8_t)(p2 * 200 + 30);
        for (int li = 0; li < NUM_LEDS; li++)
            leds[li] = CHSV((uint8_t)(hoff + hue + li * spread / NUM_LEDS), 220, bri);
    } else if (ai == 2) {  // CHSE — chase
        static float chasePos = 0.0f;
        chasePos = fmodf(chasePos + spd * 0.25f, (float)NUM_LEDS);
        uint8_t tail = (uint8_t)(p2 * 14 + 2);
        for (int li = 0; li < NUM_LEDS; li++) leds[li] = CRGB::Black;
        for (uint8_t t = 0; t < tail; t++) {
            int idx = ((int)chasePos - t + NUM_LEDS) % NUM_LEDS;
            leds[idx] = CHSV(hue + t * 6, 255, (uint8_t)(bri * (tail - t) / tail));
        }
    } else if (ai == 3) {  // NOIS — evolving noise
        static float lNoise[NUM_LEDS] = {};
        static uint32_t lNoiseLast = 0;
        if (nowL - lNoiseLast >= max((uint32_t)5, (uint32_t)(30.0f / (spd + 0.01f)))) {
            lNoiseLast = nowL;
            float rate = spd * 0.2f;
            for (int li = 0; li < NUM_LEDS; li++) {
                float tgt = (float)random(256) / 255.0f;
                lNoise[li] += (tgt - lNoise[li]) * rate;
            }
        }
        uint8_t sat = (uint8_t)(p2 * 220 + 30);
        for (int li = 0; li < NUM_LEDS; li++) {
            uint8_t b = (uint8_t)(lNoise[li] * bri);
            leds[li] = CHSV(hue + (uint8_t)(lNoise[li] * 50), sat, b);
        }
    } else {  // ORGA — organic breathing (golden-ratio phase offsets)
        float t = nowL * 0.001f * spd;
        float spread = p2 * 4.0f + 1.0f;
        for (int li = 0; li < NUM_LEDS; li++) {
            float phase = t + li * (6.2832f / NUM_LEDS) * spread;
            float val = (sinf(phase) * 0.5f + sinf(phase * 1.618f) * 0.3f + sinf(phase * 2.618f) * 0.2f + 1.0f) * 0.5f;
            val = constrain(val, 0.0f, 1.0f);
            leds[li] = CHSV(hue + (uint8_t)(val * 40), 210, (uint8_t)(val * bri));
        }
    }
}

static void lanimKey(uint8_t row, uint8_t col, bool pressed) {
    (void)row; (void)col;
    if (pressed) lanimIdx = (uint8_t)((lanimIdx + 1) % 5);
}

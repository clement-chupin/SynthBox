// MODE_LIFE: Conway's Game of Life on the key grid (column = pitch, birth = note-on). A mode of src/modes/ (proposition 05):
// its state and every hook main.cpp calls through kModes[] (mode_table.inc). Included at the end of main.cpp: it sees all of
// main.cpp's statics, and nothing outside this file touches its own.

// ==================== LIFE STATE (MODE_LIFE) ====================
// Conway's Game of Life on the full 4x8 playable key grid (KBD_NOTE_ROWS x KBD_COLS,
// same addressable space EXP/EXP2/EXP3 already use). Column = pitch (scale-quantized via
// kExp2Scales[], reused verbatim), row = octave. Torus topology (wraps both axes) so a
// small 4x8 grid doesn't have a permanently-dead border. Key press manually seeds/kills a
// cell. Only birth/death EDGES trigger note-on/off (not every alive cell every tick), and
// only one voice sounds per column at a time — this caps polyphony at KBD_COLS=8, safely
// inside NUM_SYNTH_VOICES(8), so no dedicated oscillator range is needed.
static bool     lifeGrid[KBD_NOTE_ROWS][KBD_COLS];
static uint8_t  lifeColNote[KBD_COLS];       // currently-sounding MIDI note per column, 0xFF=none
static uint32_t lifeLastStepMs = 0;
static uint8_t  lifeRule       = 0;          // 0=classic B3/S23, 1=HighLife B36/S23
static uint8_t  lifeTickDivIdx = 3;          // index into kDelaySubdiv[] — simulation tick rate
static uint8_t  lifeScale      = 0;          // index into kExp2Scales[]
static EnvPreset lifeEnv       = ENV_PLUCK;
static bool     lifePaused     = false;      // B1 toggles — freezes the simulation tick
static SynthShape lifeShape    = SHAPE_PLUCK; // P2-selected instrument/algorithm (display only, audioSetShape does the work)

// ==================== LIFE HELPERS ====================
// col=keyboard column (0-7) → scale degree, row=keyboard row (0-3) → octave.
static uint8_t lifeComputeNote(uint8_t row, uint8_t col) {
    const uint8_t* sc = kExp2Scales[lifeScale % 4];
    int note = 36 + (int)row * 12 + (int)sc[col % 8];
    return (uint8_t)constrain(note, 12, 108);
}

static void lifeReseed(float density) {
    for (int r = 0; r < KBD_NOTE_ROWS; r++)
        for (int c = 0; c < KBD_COLS; c++)
            lifeGrid[r][c] = ((float)random(0, 1000) / 1000.0f) < density;
}

// One Conway's-Game-of-Life simulation step, torus topology (wraps both axes so a small
// 4x8 grid has no permanently-dead border). Only birth/death EDGES per column trigger
// note-on/off — not every alive cell every tick — capping polyphony at KBD_COLS(8) voices.
static void lifeStep() {
    if (!audioReady) return;
    bool next[KBD_NOTE_ROWS][KBD_COLS];
    for (int r = 0; r < KBD_NOTE_ROWS; r++) {
        for (int c = 0; c < KBD_COLS; c++) {
            int n = 0;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    int rr = (r + dr + KBD_NOTE_ROWS) % KBD_NOTE_ROWS;
                    int cc = (c + dc + KBD_COLS) % KBD_COLS;
                    if (lifeGrid[rr][cc]) n++;
                }
            }
            bool alive = lifeGrid[r][c];
            if (alive) next[r][c] = (n == 2 || n == 3);
            else       next[r][c] = (n == 3) || (lifeRule == 1 && n == 6);
        }
    }
    for (int c = 0; c < KBD_COLS; c++) {
        bool wasAlive = false, willBeAlive = false;
        uint8_t firstAliveRow = 0;
        for (int r = 0; r < KBD_NOTE_ROWS; r++) {
            if (lifeGrid[r][c]) wasAlive = true;
            if (next[r][c]) { if (!willBeAlive) firstAliveRow = (uint8_t)r; willBeAlive = true; }
        }
        if (willBeAlive && !wasAlive) {
            uint8_t note = lifeComputeNote(firstAliveRow, (uint8_t)c);
            lifeColNote[c] = note;
            audioPostNote(note, 0.75f * volume);
        } else if (!willBeAlive && wasAlive && lifeColNote[c] != 0xFF) {
            audioPostNote(lifeColNote[c], 0.f);
            lifeColNote[c] = 0xFF;
        }
    }
    memcpy(lifeGrid, next, sizeof(lifeGrid));
}

static CtrlLabels lifeLabels() {
    if (s_overlay == OVERLAY_FX && fxList[fxSelected].active)
        return {"INSTR", fxParamName(0), fxParamName(1), fxParamName(2), fxParamName(3), "PAUSE", "FX", "-", "-"};
    return {"INSTR", "RULE", "TICKRATE", "RESEED", "ENV", "PAUSE", "FX", "-", "-"};
}

static void lifeExit(uint8_t next) {
    (void)next;
    if (audioReady) {
        for (int c=0;c<KBD_COLS;c++) {
            if (lifeColNote[c]!=0xFF) { audioNoteOff(lifeColNote[c]); lifeColNote[c]=0xFF; }
        }
        audioSetReverb(0,0.78f,0.45f,2000.0f); audioSetFilter(0.0f,1.5f);
    }
}

static void lifeEnter(uint8_t prev) {
    (void)prev;
    if (!audioReady) return;
    lifeRule = 0; lifeTickDivIdx = 3; lifeScale = 0; lifeEnv = ENV_PLUCK;
    lifePaused = false; lifeShape = SHAPE_PLUCK;
    lifeLastStepMs = millis();
    for (int c=0;c<KBD_COLS;c++) lifeColNote[c] = 0xFF;
    lifeReseed(0.3f);
    audioSetShape(lifeShape);
    audioSetEnvelope(envTable[lifeEnv]);
    audioSetReverb(0.3f, 0.78f, 0.45f, 2000.0f);
    audioSetFilter(0.0f, 1.5f);
}

static void lifePlay() {
    // Pause/resume the automaton tick — held notes and the current grid
    // state are left exactly as they are (lifeStep() itself decides
    // note-on/off on birth/death edges, so simply not calling it freezes
    // both the pattern and whatever's currently sounding).
    lifePaused = !lifePaused;
}

static void lifeDraw(char* buf, size_t bufN) {
    (void)buf; (void)bufN;
    oled.setFont(u8g2_font_4x6_tf);
    static const char* kRuleNm[] = {"B3/S23","B36/S23"};
    char hdr[32];
    snprintf(hdr, sizeof(hdr), "%sBPM:%d %s", lifePaused?"[||] ":"", bpm, kRuleNm[lifeRule%2]);
    oled.drawStr(0, 6, hdr);
    char hdr2[32];
    snprintf(hdr2, sizeof(hdr2), "Instr:%s", shapeNames[lifeShape]);
    oled.drawStr(0, 13, hdr2);
    drawBtnRow(MODE_LIFE, 21);
    // Grid: 8 cols x 4 rows, each cell a filled/outline box, big enough to be
    // clearly legible (12px cells, centered-ish in the 128x128 screen). Shifted
    // down from the header to clear the B1-B4 row above.
    const int cellW = 15, cellH = 15, ox = 2, oy = 29;
    for (int r=0;r<KBD_NOTE_ROWS;r++) {
        for (int c=0;c<KBD_COLS;c++) {
            // Column flipped (KBD_COLS-1-c) to match the physical key layout —
            // same convention every other grid renderer in this file uses (LED
            // render, DRUM2's OLED grid, etc.); this one was the odd one out,
            // drawing column c straight through and mirroring the grid left-right
            // relative to which physical key actually toggled a cell.
            int x = ox + (KBD_COLS-1-c)*cellW, y = oy + (KBD_NOTE_ROWS-1-r)*cellH; // row0=bottom
            if (lifeGrid[r][c]) oled.drawBox(x, y, cellW-2, cellH-2);
            else                oled.drawFrame(x, y, cellW-2, cellH-2);
        }
    }
    oled.drawStr(0, 119, "Keys=seed P2=instr");
}

static void lifeLeds() {
    // 1:1 cell->key LED mapping: alive=bright hue-by-column, dead=dim.
    static const uint8_t kLifeColHue[] = {0,32,64,96,128,160,192,224};
    for (int r=0;r<KBD_NOTE_ROWS;r++) for (int c=0;c<KBD_COLS;c++) {
        int gr=KBD_ROWS-1-r, gc=KBD_COLS-1-c, idx=gr*KBD_COLS+gc;
        int li=(idx>=0&&idx<NUM_LEDS+4)?crdToIdx(idx,0):-1;
        if (li<0||li>=NUM_LEDS) continue;
        leds[li] = lifeGrid[r][c] ? CHSV(kLifeColHue[c], 220, 220) : CHSV(kLifeColHue[c], 150, 8);
    }
}

static void lifeKey(uint8_t row, uint8_t col, bool pressed) {
    // Manual seeding: toggle a cell alive/dead. Doesn't directly trigger a note —
    // the next simulation tick's birth/death edge detection handles that, keeping
    // note-triggering logic in one place (lifeStep()) regardless of whether a cell
    // became alive by hand or by the automaton's own rules.
    if (pressed) lifeGrid[row][col] = !lifeGrid[row][col];
}

static void lifeTick() {
    if (lifePaused) return;
    uint32_t stepMs = (uint32_t)(60000.0f / bpmF() * kDelaySubdiv[lifeTickDivIdx]);
    stepMs = constrain(stepMs, 40UL, 2000UL);
    uint32_t nowL = millis();
    if (nowL - lifeLastStepMs >= stepMs) {
        lifeLastStepMs = nowL;
        lifeStep();
    }
}

static void lifePots() {
    static float lp1L=-1, lp4L=-1, lp5L=-1, lp6L=-1, lp7L=-1;
    // FX overlay open: P4-P7 adjust the selected FX (same guard as MODE_I303),
    // re-arming the pickups so closing it doesn't jump RULE/RESEED/... to the pots.
    if (s_overlay == OVERLAY_FX) {
        if (fxList[fxSelected].active) applyFxPots(fxSelected);
        lp4L=pots[3].value; lp5L=pots[4].value; lp6L=pots[5].value; lp7L=pots[6].value;
        return;
    }
    bool coldStartLf = (lp4L < 0.0f);  // see MODE_EXP's own comment on this guard
    // Pot 2 (P2): instrument/algorithm — cycles through the same shape set
    // SYNTH's OVERLAY_INSTR offers, shown by name in the OLED header.
    if (fabsf(pots[1].value-lp1L)>0.01f) {
        lp1L=pots[1].value;
        uint8_t si=(uint8_t)(pots[1].value*((uint8_t)SHAPE_COUNT-0.01f));
        lifeShape = (SynthShape)si;
        if (audioReady) audioSetShape(lifeShape);
    }
    // Pot 4: rule variant (classic B3/S23 vs HighLife B36/S23)
    if (fabsf(pots[3].value-lp4L)>0.05f) {
        lp4L=pots[3].value;
        lifeRule = (pots[3].value > 0.5f) ? 1 : 0;
        if (!coldStartLf) { static const char* kRuleNmP[] = {"B3/S23","B36/S23"}; potPopupShow("RULE",kRuleNmP[lifeRule]); }
    }
    // Pot 5: tick rate (BPM subdivision)
    if (fabsf(pots[4].value-lp5L)>0.02f) {
        lp5L=pots[4].value;
        lifeTickDivIdx = (uint8_t)(pots[4].value * (DELAY_SUBDIV_COUNT-0.01f));
        if (!coldStartLf) { char potBufLife[20]; snprintf(potBufLife,sizeof(potBufLife),"%d",lifeTickDivIdx); potPopupShow("TICKRATE",potBufLife); }
    }
    // Pot 6: density reseed — re-randomizes the grid at this density on a
    // meaningful pot move, not continuously (a live reseed every tick would
    // just be noise, not a usable "seed the automaton" gesture).
    if (fabsf(pots[5].value-lp6L)>0.08f) {
        lp6L=pots[5].value;
        float dens = 0.15f + pots[5].value*0.5f;
        lifeReseed(dens);
        if (!coldStartLf) { char potBufLife[20]; snprintf(potBufLife,sizeof(potBufLife),"%.0f%%",dens*100.0f); potPopupShow("RESEED",potBufLife); }
    }
    // Pot 7: envelope/decay style
    if (fabsf(pots[6].value-lp7L)>0.01f) {
        lp7L=pots[6].value;
        static const EnvPreset kLifeEnvs[] = {ENV_FAST, ENV_PLUCK, ENV_NORMAL, ENV_PAD};
        static const char* kLifeEnvNames[] = {"FAST","PLUCK","NORMAL","PAD"};
        uint8_t ei=(uint8_t)(pots[6].value*3.99f);
        lifeEnv = kLifeEnvs[ei];
        if (audioReady) audioSetEnvelope(envTable[(uint8_t)lifeEnv]);
        if (!coldStartLf) potPopupShow("ENV",kLifeEnvNames[ei]);
    }
}

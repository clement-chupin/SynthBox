// The drum voices DRUMS (src/modes/drums2.inc) and POLY (src/modes/polyr.inc) play, kept from the METAL and MACHINE modes when the
// drum modes merged (2026-12-09, the owner: "rationnaliser les modes de drums"; the modes themselves are gone, git 507a577 has them).
// METAL: SOPHIE's metallic FM percussion (src/metal_sophie.inc, Matt Estela's Sophie for Schwung, MIT); MACHINE: drums synthesized
// from scratch, analog / FM / physical models (src/machine_dsp.inc).

// ==================== METAL's patches ====================
#define MT_PAGES 5
static const char* const kMtPageName[MT_PAGES] = {"SON", "FM", "GRAIN", "FILTRE", "RING"};
// The pages (2026-12-01, the owner: "pouvoir régler le volume de chaque drums individuellement": NIVEAU on the first page, K3). The
// knob k of a page is the parameter kMtSlot[page * 4 + k] (the ids of mtFmt() / mtPots()).
static const char* const kMtParamName[MT_PAGES][4] = {
    {"TUNE", "DECAY", "NIVEAU", "MODELE"}, {"COULEUR", "METAL", "FEEDBACK", "SWEEP"}, {"CRUSH", "DRIVE", "M.DECAY", "FB MODE"},
    {"CUTOFF", "RESO", "TYPE", "QUEUE"}, {"TEMPS", "FEEDBACK", "MIX", "TON"},
};
static const uint8_t kMtSlot[MT_PAGES * 4] = {0, 1, 10, 2,  3, 4, 5, 6,  8, 9, 7, 11,  12, 13, 14, 15,  16, 17, 18, 19};
static const char* const kMtModelName[METAL_MODELS] = {"FUSE", "STACK", "SPLIT", "SHARD", "PIPE", "BOOM", "KICK"};
static const char* const kMtFiltName[5] = {"LPF", "HPF", "NOTCH", "DJ", "BPF"};
static const char* const kMtPadName[METAL_PADS] = {"KICK", "RIM", "SNARE", "CLAP", "SNARE2", "LOWTOM", "CL.HH", "FL.TOM",
                                                    "PED.HH", "MIDTOM", "OP.HH", "LMTOM", "HMTOM", "CRASH", "HITOM", "RIDE"};

// The original's factory kit (set_factory_kit(), GM order, its patch() defaults); pad 1 = its kick topology (KICK here).
// mtFactoryPatch(): pad i's patch (DRUMS2 takes the first 8).
static void mtFactoryPatch(int i, MetalPatch& p) {
    static const struct { uint8_t m; float tune, color, metal, fb, sweep, decay, crush, drive; } F[METAL_PADS] = {
        {METAL_KICK, -5, 24,  8,  6,  55, 0.28f,  0, 58},   // Kick
        {3,  0, 76, 72, 34,  16, 0.09f, 48, 58},             // Rim
        {3,  0, 52, 76, 18,  28, 0.24f, 30, 52},             // Snare
        {2,  0, 84, 88, 42,  -8, 0.19f, 56, 68},             // Clap
        {1,  0, 63, 82, 28,  24, 0.18f, 38, 58},             // Snare 2
        {0,  0, 24, 44, 16,  58, 0.42f,  8, 48},             // Low Tom
        {3,  0, 94, 98, 58,   0, 0.055f, 52, 62},            // Closed HH
        {0,  0, 31, 48, 20,  54, 0.47f, 10, 50},             // Floor Tom
        {3,  0, 88, 94, 50,   2, 0.10f, 46, 58},             // Pedal HH
        {0,  0, 38, 52, 22,  48, 0.36f, 12, 52},             // Mid Tom
        {3,  0, 91, 96, 62,  -4, 0.48f, 42, 60},             // Open HH
        {0,  0, 45, 56, 25,  44, 0.31f, 14, 54},             // Low-mid Tom
        {0,  0, 51, 60, 28,  40, 0.27f, 16, 56},             // High-mid Tom
        {1,  0, 78, 92, 72, -12, 1.65f, 28, 54},             // Crash
        {0,  0, 58, 64, 30,  36, 0.23f, 18, 58},             // High Tom
        {2,  0, 69, 86, 66,  -6, 1.15f, 22, 52},             // Ride
    };
    memset(&p, 0, sizeof p);
    if (i < 0 || i >= METAL_PADS) return;
    p.model = F[i].m; p.tune = F[i].tune; p.color = F[i].color; p.metal = F[i].metal; p.feedback = F[i].fb;
    p.sweep = F[i].sweep; p.decay = F[i].decay; p.crush = F[i].crush; p.drive = F[i].drive;
    p.level = 100; p.cutoff = 100; p.resonance = 0; p.filter_type = 0;
    p.ring_time = 6; p.ring_feedback = 0; p.ring_mix = 0; p.ring_tone = 70;
    // GrvEP: softened (2026-12-12, the owner: "à part le kick, la plupart des drums sont un peu désagréables, trop piquantes, trop aiguës,
    // peux-tu les adoucir un petit peu"): less drive, a little less colour / metal, and a low-pass by kind (the cutoff's 40 Hz x 400^c:
    // 74 ~ 3.4 kHz the toms, 78 ~ 4.3 kHz the snares / rim / clap, 82 ~ 5.5 kHz the hats, 88 ~ 7.8 kHz the cymbals). The crush is kept:
    // here it holds samples (a lower rate), less of it made the hats brighter.
    if (i > 0) {
        static const uint8_t kCut[METAL_PADS] = {100, 78, 78, 78, 78, 74, 82, 74, 82, 74, 82, 74, 74, 88, 74, 88};
        p.drive = p.drive > 10 ? p.drive - 10 : 0;
        p.color *= 0.88f; p.metal *= 0.9f;
        p.cutoff = kCut[i];
    }
}
// A patch's parameter (kMtSlot[]'s ids), as shown, and its place in its range (the pot popup's gauge). Shared with DRUMS2's METAL
// pads (src/modes/drums2.inc).
static void mtFmtP(const MetalPatch& p, int slot, char* o, size_t n, float* norm) {
    switch (slot) {
        case 0:  snprintf(o, n, "%+d DEMI", (int)lroundf(p.tune)); *norm = (p.tune + 24) / 48.0f; break;
        case 1:  snprintf(o, n, p.decay < 1.0f ? "%.0fMS" : "%.2fS", p.decay < 1.0f ? p.decay * 1000 : p.decay); *norm = logf(p.decay / 0.03f) / logf(4.0f / 0.03f); break;
        case 2:  snprintf(o, n, "%s", kMtModelName[p.model % METAL_MODELS]); *norm = p.model / (float)(METAL_MODELS - 1); potEnum(METAL_MODELS); break;
        case 3:  snprintf(o, n, "%d%%", (int)lroundf(p.color)); *norm = p.color / 100; break;
        case 4:  snprintf(o, n, "%d%%", (int)lroundf(p.metal)); *norm = p.metal / 100; break;
        case 5:  snprintf(o, n, "%d%%", (int)lroundf(p.feedback)); *norm = p.feedback / 100; break;
        case 6:  snprintf(o, n, "%+d%%", (int)lroundf(p.sweep)); *norm = (p.sweep + 100) / 200; break;
        case 7:  if (p.metal_decay <= 0) snprintf(o, n, "AUTO"); else snprintf(o, n, "%dMS", (int)p.metal_decay); *norm = p.metal_decay / 2000; break;
        case 8:  snprintf(o, n, "%d%%", (int)lroundf(p.crush)); *norm = p.crush / 100; break;
        case 9:  snprintf(o, n, "%d%%", (int)lroundf(p.drive)); *norm = p.drive / 100; break;
        case 10: snprintf(o, n, "%d%%", (int)lroundf(p.level)); *norm = p.level / 100; break;
        case 11: snprintf(o, n, "%s", p.feedback_mode ? "SMOOTH" : "RAW"); *norm = (float)p.feedback_mode; potEnum(2); break;
        case 12: snprintf(o, n, "%d%%", (int)lroundf(p.cutoff)); *norm = p.cutoff / 100; break;
        case 13: snprintf(o, n, "%d%%", (int)lroundf(p.resonance)); *norm = p.resonance / 100; break;
        case 14: snprintf(o, n, "%s", kMtFiltName[p.filter_type % 5]); *norm = p.filter_type / 4.0f; potEnum(5); break;
        case 15: snprintf(o, n, "%s", p.tail_mode ? "LIVE" : "HIT"); *norm = (float)p.tail_mode; potEnum(2); break;
        case 16: snprintf(o, n, "%.1fMS", p.ring_time); *norm = (p.ring_time - 0.5f) / 29.5f; break;
        case 17: snprintf(o, n, "%d%%", (int)lroundf(p.ring_feedback)); *norm = p.ring_feedback / 95; break;
        case 18: snprintf(o, n, "%d%%", (int)lroundf(p.ring_mix)); *norm = p.ring_mix / 100; break;
        default: snprintf(o, n, "%d%%", (int)lroundf(p.ring_tone)); *norm = p.ring_tone / 100; break;
    }
}
// A patch's parameter moved by a knob's turn d (acc: the enumerations' leftover steps).
static void mtEditP(MetalPatch& p, int slot, float d, float& acc) {
    auto stepped = [&](float per) { acc += d * per; const int m = (int)acc; acc -= (float)m; return m; };
    switch (slot) {
        case 0:  p.tune = grvClamp(p.tune + (float)stepped(48.0f), -24.0f, 24.0f); break;
        case 1:  p.decay = constrain(p.decay * exp2f(d * 7.0f), 0.03f, 4.0f); break;
        case 2:  p.model = grvClamp(p.model + stepped(12.0f), 0, METAL_MODELS - 1); break;
        case 3:  p.color = constrain(p.color + d * 100, 0.0f, 100.0f); break;
        case 4:  p.metal = constrain(p.metal + d * 100, 0.0f, 100.0f); break;
        case 5:  p.feedback = constrain(p.feedback + d * 100, 0.0f, 100.0f); break;
        case 6:  p.sweep = constrain(p.sweep + d * 200, -100.0f, 100.0f); break;
        case 7:  p.metal_decay = constrain(p.metal_decay + d * 2000, 0.0f, 2000.0f); break;
        case 8:  p.crush = constrain(p.crush + d * 100, 0.0f, 100.0f); break;
        case 9:  p.drive = constrain(p.drive + d * 100, 0.0f, 100.0f); break;
        case 10: p.level = constrain(p.level + d * 100, 0.0f, 100.0f); break;
        case 11: p.feedback_mode = grvClamp(p.feedback_mode + stepped(4.0f), 0, 1); break;
        case 12: p.cutoff = constrain(p.cutoff + d * 100, 0.0f, 100.0f); break;
        case 13: p.resonance = constrain(p.resonance + d * 100, 0.0f, 100.0f); break;
        case 14: p.filter_type = grvClamp(p.filter_type + stepped(10.0f), 0, 4); break;
        case 15: p.tail_mode = grvClamp(p.tail_mode + stepped(4.0f), 0, 1); break;
        case 16: p.ring_time = constrain(p.ring_time + d * 29.5f, 0.5f, 30.0f); break;
        case 17: p.ring_feedback = constrain(p.ring_feedback + d * 95, 0.0f, 95.0f); break;
        case 18: p.ring_mix = constrain(p.ring_mix + d * 100, 0.0f, 100.0f); break;
        default: p.ring_tone = constrain(p.ring_tone + d * 100, 0.0f, 100.0f); break;
    }
}
// ==================== MACHINE's patches ====================
#define MC_PAGES 2
static const char* const kMcPageName[MC_PAGES] = {"SON", "TIMBRE"};
static const char* const kMcParamName[MC_PAGES][4] = {{"TUNE", "DECAY", "NIVEAU", "MODELE"}, {"TON", "BRUIT", "PUNCH", "DRIVE"}};
static const char* const kMcModelName[MACHINE_MODELS] = {"KICK", "SNARE", "CL.HAT", "OP.HAT", "CLAP", "TOM", "COWBELL", "RIM",
                                                         "FM KICK", "FM SNARE", "FM METAL", "FM PERC", "PEAU", "BARRE", "CLOCHE", "TUBE"};
// The factory sound of model i (MACHINE's kit was pad N = model N)
static void mcFactoryPatch(int i, MachinePatch& p) {
    static const struct { float tune, decay, tone, noise, punch; } F[MACHINE_MODELS] = {
        {0, 0.50f, 0.3f, 0.2f, 0.6f},  {0, 0.22f, 0.5f, 0.5f, 0.4f},  {0, 0.06f, 0.6f, 0.4f, 0.0f},  {0, 0.45f, 0.6f, 0.4f, 0.0f},
        {0, 0.30f, 0.5f, 0.5f, 0.0f},  {-5, 0.45f, 0.3f, 0.1f, 0.5f}, {0, 0.30f, 0.4f, 0.0f, 0.0f},  {0, 0.08f, 0.5f, 0.3f, 0.6f},
        {0, 0.50f, 0.3f, 0.3f, 0.6f},  {0, 0.25f, 0.5f, 0.5f, 0.3f},  {0, 0.60f, 0.6f, 0.4f, 0.0f},  {0, 0.35f, 0.4f, 0.3f, 0.3f},
        {-7, 0.80f, 0.4f, 0.4f, 0.5f}, {0, 1.20f, 0.6f, 0.2f, 0.6f},  {0, 2.00f, 0.7f, 0.2f, 0.6f},  {-5, 0.90f, 0.5f, 0.3f, 0.5f},
    };
    p = MachinePatch{};
    i = grvClamp(i, 0, MACHINE_MODELS - 1);
    p.model = i; p.tune = F[i].tune; p.decay = F[i].decay; p.level = 80;
    p.tone = F[i].tone; p.noise = F[i].noise; p.punch = F[i].punch; p.drive = 0.0f;
}
// A patch's parameter k (page * 4 + knob), as shown, and its place in its range
static void mcFmtP(const MachinePatch& p, int k, char* o, size_t n, float* norm) {
    switch (k) {
        case 0: snprintf(o, n, "%+d DEMI", (int)lroundf(p.tune)); *norm = (p.tune + 24) / 48.0f; break;
        case 1: snprintf(o, n, p.decay < 1.0f ? "%.0fMS" : "%.2fS", p.decay < 1.0f ? p.decay * 1000 : p.decay); *norm = logf(p.decay / 0.02f) / logf(4.0f / 0.02f); break;
        case 2: snprintf(o, n, "%d%%", (int)lroundf(p.level)); *norm = p.level / 100; break;
        case 3: snprintf(o, n, "%s", kMcModelName[p.model % MACHINE_MODELS]); *norm = p.model / (float)(MACHINE_MODELS - 1); potEnum(MACHINE_MODELS); break;
        case 4: snprintf(o, n, "%d%%", (int)lroundf(p.tone * 100)); *norm = p.tone; break;
        case 5: snprintf(o, n, "%d%%", (int)lroundf(p.noise * 100)); *norm = p.noise; break;
        case 6: snprintf(o, n, "%d%%", (int)lroundf(p.punch * 100)); *norm = p.punch; break;
        default: snprintf(o, n, "%d%%", (int)lroundf(p.drive * 100)); *norm = p.drive; break;
    }
}
// A patch's parameter k moved by a knob's turn d (acc: the enumerations' leftover steps)
static void mcEditP(MachinePatch& p, int k, float d, float& acc) {
    auto stepped = [&](float per) { acc += d * per; const int m = (int)acc; acc -= (float)m; return m; };
    switch (k) {
        case 0: p.tune = grvClamp(p.tune + (float)stepped(48.0f), -24.0f, 24.0f); break;
        case 1: p.decay = constrain(p.decay * exp2f(d * 7.0f), 0.02f, 4.0f); break;
        case 2: p.level = constrain(p.level + d * 100, 0.0f, 100.0f); break;
        case 3: p.model = grvClamp(p.model + stepped(24.0f), 0, MACHINE_MODELS - 1); break;
        case 4: p.tone = constrain(p.tone + d, 0.0f, 1.0f); break;
        case 5: p.noise = constrain(p.noise + d, 0.0f, 1.0f); break;
        case 6: p.punch = constrain(p.punch + d, 0.0f, 1.0f); break;
        default: p.drive = constrain(p.drive + d, 0.0f, 1.0f); break;
    }
}
// ==================== ACOUSTIC's patches (2026-12-22, DRUMS2: src/acoustic_dsp.inc) ====================
// A MachinePatch: TUNE DECAY NIVEAU MODELE, then TON (the strike's / the metal's brightness), TIMBRE (a snare's wires, a cymbal's wash, a
// kick's air), ATTAQUE (the stick's hardness, the head's tension glide), PIECE (the room's share)
static const char* const kAcParamName[MC_PAGES][4] = {{"TUNE", "DECAY", "NIVEAU", "MODELE"}, {"TON", "TIMBRE", "ATTAQUE", "PIECE"}};
static const char* const kAcModelName[ACOU_MODELS] = {"KICK", "SNARE", "RIM", "TOM", "CL.HAT", "OP.HAT", "PED.HAT", "RIDE", "CRASH",
                                                      "TAMB", "SHAKER", "COWBELL"};
// The factory sound of model i
static void acModelPatch(int i, MachinePatch& p) {
    static const struct { float decay, tone, noise, punch, room; } F[ACOU_MODELS] = {
        {0.45f, 0.5f, 0.3f, 0.55f, 0.15f}, {0.35f, 0.6f, 0.6f, 0.55f, 0.3f},  {0.12f, 0.6f, 0.0f, 0.6f, 0.25f}, {0.70f, 0.5f, 0.2f, 0.5f, 0.3f},
        {0.08f, 0.6f, 0.4f, 0.4f, 0.15f},  {0.70f, 0.6f, 0.45f, 0.4f, 0.2f},  {0.06f, 0.5f, 0.3f, 0.3f, 0.15f}, {2.50f, 0.55f, 0.45f, 0.4f, 0.25f},
        {2.20f, 0.65f, 0.7f, 0.5f, 0.3f},  {0.25f, 0.6f, 0.0f, 0.5f, 0.2f},   {0.12f, 0.5f, 0.0f, 0.4f, 0.15f}, {0.35f, 0.5f, 0.0f, 0.6f, 0.2f},
    };
    p = MachinePatch{};
    i = grvClamp(i, 0, ACOU_MODELS - 1);
    p.model = i; p.tune = 0; p.decay = F[i].decay; p.level = 80;
    p.tone = F[i].tone; p.noise = F[i].noise; p.punch = F[i].punch; p.drive = F[i].room;
}
// DRUMS2's factory kit: bank 1 KICK SNARE CL.HAT OP.HAT TOM 1-3 CRASH, bank 2 RIM SNARE2 PED.HAT RIDE COWBELL KICK2 TAMB SHAKER
static void acKitPatch(int pad, MachinePatch& p) {
    static const struct { uint8_t model; int8_t tune; float decay; } K[16] = {
        {0, 0, 0}, {1, 0, 0}, {4, 0, 0}, {5, 0, 0}, {3, 3, 0.55f}, {3, -1, 0.7f}, {3, -6, 0.95f}, {8, 0, 0},
        {2, 0, 0}, {1, 3, 0.26f}, {6, 0, 0}, {7, 0, 0}, {11, 0, 0}, {0, 3, 0.28f}, {9, 0, 0}, {10, 0, 0},
    };
    pad &= 15;
    acModelPatch(K[pad].model, p);
    p.tune = K[pad].tune;
    if (K[pad].decay > 0.0f) p.decay = K[pad].decay;
    if (pad == 9) p.noise = 0.85f;    // SNARE2: tighter, more wires
    if (pad == 13) p.punch = 0.75f;   // KICK2: a harder beater
}
static void acFmtP(const MachinePatch& p, int k, char* o, size_t n, float* norm) {
    if (k == 3) { snprintf(o, n, "%s", kAcModelName[p.model % ACOU_MODELS]); *norm = p.model / (float)(ACOU_MODELS - 1); potEnum(ACOU_MODELS); return; }
    mcFmtP(p, k, o, n, norm);
}
static void acEditP(MachinePatch& p, int k, float d, float& acc) {
    if (k == 3) { acc += d * 24.0f; const int m = (int)acc; acc -= (float)m; p.model = grvClamp(p.model + m, 0, ACOU_MODELS - 1); return; }
    mcEditP(p, k, d, acc);
}

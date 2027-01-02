// The modes' table (proposition 05: main.cpp cut into modes, one step at a time).
//
// One entry per AppMode, IN AppMode'S ORDER, each carrying its own id: kModesInOrder() checks it at compile time, so a
// missing or misplaced entry no longer compiles (the positional kVizMode[] / kIsSeq[] it replaces could silently shift:
// CLAUDE.md's "two positional arrays indexed by AppMode"). Every mode has its name and flags here; a mode moved into
// its own file under src/modes/ also has its hooks, and main.cpp's central switches call them before their own cases:
//   enter / exit    switchMode(), where the mode's own if-blocks used to be (exit: before currentMode changes)
//   play            B1's short press (handleButtonLogical()'s B1 switch)
//   button          the logical buttons, after the shared handling (the overlays, the punch, B1 to the menu...)
//   key             a note key (handleNoteKeyAudio(): the audioHdlr task, as before)
//   pots            the pot pass (loop(), menu closed, audio ready)
//   tick            every loop() pass, menu closed (the 10 ms ticks' place)
//   draw            the screen under the title bar (drawScreen(); buf is its scratch line)
//   leds            the key LEDs (updateLedsAndShow(), no punch overlay)
//   labels          ctrlLabelsForLogical()'s P2 / P4-P7 / B1-B4 names
// A null hook keeps main.cpp's own case for that mode. A mode's file is included at the end of main.cpp: it sees every
// static of main.cpp, and its own state stays in its file. Adding a mode: its AppMode value, its line here, its file.
// Still positional in main.cpp: btnMap() and fxTriggerBtn() (switches on the mode, safe: a missing case is the default).

enum : uint8_t {
    MF_SEQ = 1 << 0,   // a sequencer: leaving it keeps the filter / wavefold as they are (was kIsSeq[])
};

struct ModeDesc {
    uint8_t     id;      // its AppMode
    const char* name;    // the title bar and the serial "M:" line (was kVizMode[])
    uint8_t     flags;
    void (*enter)(uint8_t prev);
    void (*exit)(uint8_t next);
    void (*play)();
    void (*button)(uint8_t btn, bool pressed);
    void (*key)(uint8_t row, uint8_t col, bool pressed);
    void (*pots)();
    void (*tick)();
    void (*draw)(char* buf, size_t bufN);
    void (*leds)();
    CtrlLabels (*labels)();
};

// ---- the hooks of the modes in src/modes/ ----
static void phTick();                                                              // photo.inc (MEDIA)
static void phExit(uint8_t next);
static bool phShowing();   // MEDIA's photos (src/modes/photo.inc, 2026-12-17)
static bool phEnc(int ea, int eb);
static bool phModeBtn(int i, char* lbl, size_t n, bool act);
static bool phDraw();
static void phClose();
static void phOpen(const String& path);

static void battDraw(char* buf, size_t bufN);                                       // diag.inc
static void diagDraw(char* buf, size_t bufN);
static CtrlLabels lanimLabels();                                                   // lanim.inc
static void lanimButton(uint8_t btn, bool pressed);
static void lanimDraw(char* buf, size_t bufN);
static void lanimLeds();
static void lanimKey(uint8_t row, uint8_t col, bool pressed);
static CtrlLabels srLabels();                                                      // siren.inc
static void srEnter(uint8_t prev);
static void srExit(uint8_t next);
static void srButton(uint8_t btn, bool pressed);
static void srKey(uint8_t row, uint8_t col, bool pressed);
static void srPots();
static void srTick();
static void srDraw(char* buf, size_t bufN);
static void srLeds();
static CtrlLabels parLabels();                                                     // param.inc
static void parEnter(uint8_t prev);
static void parExit(uint8_t next);
static void parButton(uint8_t btn, bool pressed);
static void parKey(uint8_t row, uint8_t col, bool pressed);
static void parPots();
static void parTick();
static void parDraw(char* buf, size_t bufN);
static void parLeds();
static CtrlLabels grLabels();                                                      // grain.inc
static void grEnter(uint8_t prev);
static void grExit(uint8_t next);
static void grPlay();
static void grButton(uint8_t btn, bool pressed);
static void grKey(uint8_t row, uint8_t col, bool pressed);
static void grPots();
static void grTick();
static void grDraw(char* buf, size_t bufN);
static void grLeds();
static CtrlLabels dxLabels();                                                      // drums2.inc
static void dxEnter(uint8_t prev);
static void dxExit(uint8_t next);
static void dxButton(uint8_t btn, bool pressed);
static void dxKey(uint8_t row, uint8_t col, bool pressed);
static void dxPots();
static void dxTick();
static void dxDraw(char* buf, size_t bufN);
static void dxLeds();
static CtrlLabels seLabels();                                                      // serum.inc (2026-12-22)
static void seEnter(uint8_t prev);
static void seExit(uint8_t next);
static void sePlay();
static void seButton(uint8_t btn, bool pressed);
static void seKey(uint8_t row, uint8_t col, bool pressed);
static void sePots();
static void seTick();
static void seDraw(char* buf, size_t bufN);
namespace dx2 {   // DRUMS2: drums2.inc compiled again (main.cpp)
static CtrlLabels dxLabels();
static void dxEnter(uint8_t prev);
static void dxExit(uint8_t next);
static void dxButton(uint8_t btn, bool pressed);
static void dxKey(uint8_t row, uint8_t col, bool pressed);
static void dxPots();
static void dxTick();
static void dxDraw(char* buf, size_t bufN);
static void dxLeds();
}
static CtrlLabels odLabels(); static CtrlLabels jmLabels();                       // onde.inc, jam.inc (2026-12-31)
static void odEnter(uint8_t); static void odExit(uint8_t); static void odPlay(); static void odButton(uint8_t, bool); static void odKey(uint8_t, uint8_t, bool);
static void odPots(); static void odTick(); static void odDraw(char*, size_t);
static void jmEnter(uint8_t); static void jmExit(uint8_t); static void jmButton(uint8_t, bool); static void jmKey(uint8_t, uint8_t, bool);
static void jmPots(); static void jmTick(); static void jmDraw(char*, size_t); static void jmLeds();
static CtrlLabels psLabels(); static void psEnter(uint8_t); static void psExit(uint8_t); static void psButton(uint8_t, bool); static void psKey(uint8_t, uint8_t, bool);   // tracks.inc
static void psPots(); static void psTick(); static void psDraw(char*, size_t); static void psLeds();
static CtrlLabels pyLabels();                                                      // polyr.inc
static void pyEnter(uint8_t prev);
static void pyExit(uint8_t next);
static void pyButton(uint8_t btn, bool pressed);
static void pyKey(uint8_t row, uint8_t col, bool pressed);
static void pyPots();
static void pyTick();
static void pyDraw(char* buf, size_t bufN);
static void pyLeds();
static CtrlLabels ldLabels();                                                      // project.inc
static void ldEnter(uint8_t prev);
static void ldButton(uint8_t btn, bool pressed);
static void ldKey(uint8_t row, uint8_t col, bool pressed);
static void ldPots();
static void ldTick();
static void ldDraw(char* buf, size_t bufN);
static void ldLeds();
static CtrlLabels flLabels();                                                      // fxlib.inc
static void xfEnter(uint8_t); static void xfExit(uint8_t); static void xfButton(uint8_t, bool); static void xfKey(uint8_t, uint8_t, bool);
static void xfPots(); static void xfTick(); static void xfDraw(char*, size_t); static void xfLeds(); static CtrlLabels xfLabels();   // transfer.inc
static void flEnter(uint8_t prev);
static void flButton(uint8_t btn, bool pressed);
static void flKey(uint8_t row, uint8_t col, bool pressed);
static void flPots();
static void flTick();
static void flDraw(char* buf, size_t bufN);
static void flLeds();
static CtrlLabels hcLabels();                                                      // hpcal.inc
static void hcEnter(uint8_t prev);
static void hcExit(uint8_t next);
static void hcPlay();
static void hcButton(uint8_t btn, bool pressed);
static void hcKey(uint8_t row, uint8_t col, bool pressed);
static void hcPots();
static void hcTick();
static void hcDraw(char* buf, size_t bufN);
static void hcLeds();
static CtrlLabels mpLabels();                                                      // mpc.inc
static void mpEnter(uint8_t prev);
static void mpExit(uint8_t next);
static void mpButton(uint8_t btn, bool pressed);
static void mpKey(uint8_t row, uint8_t col, bool pressed);
static void mpPots();
static void mpTick();
static void mpDraw(char* buf, size_t bufN);
static void mpLeds();
namespace dx2 {   // MPC2 (2026-12-23): mpc.inc compiled again inside DRUMS2's namespace (main.cpp)
static CtrlLabels mpLabels(); static void mpEnter(uint8_t prev); static void mpExit(uint8_t next); static void mpButton(uint8_t btn, bool pressed);
static void mpKey(uint8_t row, uint8_t col, bool pressed); static void mpPots(); static void mpTick(); static void mpDraw(char* buf, size_t bufN); static void mpLeds();
}
static CtrlLabels noLabels();                                                      // noise.inc
static void noEnter(uint8_t prev);
static void noButton(uint8_t btn, bool pressed);
static void noKey(uint8_t row, uint8_t col, bool pressed);
static void noPots();
static void noTick();
static void noDraw(char* buf, size_t bufN);
static void noLeds();
static CtrlLabels inLabels();                                                      // input.inc
static void inEnter(uint8_t prev);
static void inButton(uint8_t btn, bool pressed);
static void inKey(uint8_t row, uint8_t col, bool pressed);
static void inPots();
static void inTick();
static void inDraw(char* buf, size_t bufN);
static void inLeds();
static CtrlLabels micLabels();                                                     // micro.inc
static void micEnter(uint8_t prev);
static void micExit(uint8_t next);
static void micPlay();
static void micButton(uint8_t btn, bool pressed);
static void micKey(uint8_t row, uint8_t col, bool pressed);
static void micPots();
static void micTick();
static void micDraw(char* buf, size_t bufN);
static void micLeds();
static CtrlLabels lpLabels();                                                      // loop.inc
static void lpEnter(uint8_t prev);
static void lpExit(uint8_t next);
static void lpPlay();
static void lpButton(uint8_t btn, bool pressed);
static void lpKey(uint8_t row, uint8_t col, bool pressed);
static void lpPots();
static void lpTick();
static void lpDraw(char* buf, size_t bufN);
static void lpLeds();
static CtrlLabels slLabels();                                                      // slicer.inc
static void slEnter(uint8_t prev);
static void slExit(uint8_t next);
static void slPlayBtn();
static void slButton(uint8_t btn, bool pressed);
static void slKey(uint8_t row, uint8_t col, bool pressed);
static void slPots();
static void slTick();
static void slDraw(char* buf, size_t bufN);
static void slLeds();
static void slPush();                                                               // (the joystick's click / encoder B's push)
static CtrlLabels duoLabels();                                                     // duo.inc
static void duoEnter(uint8_t prev);
static void duoExit(uint8_t next);
static void duoPlay();
static void duoButton(uint8_t btn, bool pressed);
static void duoKey(uint8_t row, uint8_t col, bool pressed);
static void duoPots();
static void duoTick();
static void duoDraw(char* buf, size_t bufN);
static void duoLeds();
static CtrlLabels lnLabels();                                                      // lignes.inc
static void lnEnter(uint8_t prev);
static void lnExit(uint8_t next);
static void lnPlay();
static void lnButton(uint8_t btn, bool pressed);
static void lnKey(uint8_t row, uint8_t col, bool pressed);
static void lnPots();
static void lnTick();
static void lnDraw(char* buf, size_t bufN);
static void lnLeds();
static CtrlLabels djLabels();                                                      // dj.inc
static void djEnter(uint8_t prev);
static void djExit(uint8_t next);
static void djPlay();
static void djButton(uint8_t btn, bool pressed);
static void djKey(uint8_t row, uint8_t col, bool pressed);
static void djPots();
static void djTick();
static void djDraw(char* buf, size_t bufN);
static void djLeds();
static CtrlLabels geLabels();                                                      // gene.inc
static void geEnter(uint8_t prev);
static void geExit(uint8_t next);
static void geButton(uint8_t btn, bool pressed);
static void geKey(uint8_t row, uint8_t col, bool pressed);
static void gePots();
static void geTick();
static void geDraw(char* buf, size_t bufN);
static void geLeds();

#define MODE_ONLY(id, name, flags) {id, name, flags, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr}
static constexpr ModeDesc kModes[] = {
    MODE_ONLY(MODE_SAMPLE,    "SAMPL",   0),
    MODE_ONLY(MODE_LIGHT,     "LIGHT",   0),
    MODE_ONLY(MODE_LIGHTPLAY, "LPLY",    0),
    {MODE_BATTERY, "BATT", 0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, battDraw, nullptr, nullptr},
    {MODE_SYSINFO, "DIAG", 0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, diagDraw, nullptr, nullptr},
    MODE_ONLY(MODE_GRANULAR2, "GRANU",   0),
    MODE_ONLY(MODE_MIDI,      "MIDI",    0),
    MODE_ONLY(MODE_DRUM2,     "DRUM2",   MF_SEQ),   // off the menu since 2026-11-25 (TRIBE is DRUMS)
    MODE_ONLY(MODE_SYSEQ,     "SYNS",    MF_SEQ),
    MODE_ONLY(MODE_303S,      "303S",    MF_SEQ),
    MODE_ONLY(MODE_SS2,       "SAMPS",   MF_SEQ),
    MODE_ONLY(MODE_ANIM,      "ANIM",    0),
    {MODE_VID, "MEDIA", 0, nullptr, phExit, nullptr, nullptr, nullptr, nullptr, phTick, nullptr, nullptr, nullptr},   // (its photos: photo.inc)
    {MODE_LANIM, "LANIM", 0, nullptr, nullptr, nullptr, lanimButton, lanimKey, nullptr, nullptr, lanimDraw, lanimLeds, lanimLabels},
    MODE_ONLY(MODE_EXP,       "EXP",     0),
    MODE_ONLY(MODE_303S2,     "303S",    MF_SEQ),   // shown as 303S too (simtModeName() tells them apart)
    MODE_ONLY(MODE_GEST,      "GEST",    MF_SEQ),
    MODE_ONLY(MODE_PCMCLEAN,  "PURGPCM", 0),
    MODE_ONLY(MODE_USB,       "USB",     0),
    MODE_ONLY(MODE_STONE,     "STONE",   0),
    MODE_ONLY(MODE_DR2,       "GEST2",   MF_SEQ),
    MODE_ONLY(MODE_IMPORT,    "IMPORT",  0),
    MODE_ONLY(MODE_GEN,       "GEN",     0),
    {MODE_DJ, "DJ", 0, djEnter, djExit, djPlay, djButton, djKey, djPots, djTick, djDraw, djLeds, djLabels},
    MODE_ONLY(MODE_NOOB,      "NOOB",    0),
    MODE_ONLY(MODE_NOOB2,     "NOOB2",   0),         // played instruments, not sequencers
    MODE_ONLY(MODE_BREAK,     "BREAK",   MF_SEQ),    // its own transport / clock (breakPlaying)
    MODE_ONLY(MODE_RACK,      "RACK",    0),
    MODE_ONLY(MODE_FELUCA,    "FM1",     0),         // its pattern stops when it is left
    MODE_ONLY(MODE_MASTER,    "MASTER",  MF_SEQ),    // the mixer: leaves the filters as they are
    {MODE_SIREN, "SIREN", MF_SEQ, srEnter, srExit, nullptr, srButton, srKey, srPots, srTick, srDraw, srLeds, srLabels},
    {MODE_PARAM, "PARAM", 0, parEnter, parExit, nullptr, parButton, parKey, parPots, parTick, parDraw, parLeds, parLabels},
    {MODE_INPUT, "INPUT", 0, inEnter, nullptr, nullptr, inButton, inKey, inPots, inTick, inDraw, inLeds, inLabels},
    {MODE_MICRO, "MICRO", 0, micEnter, micExit, micPlay, micButton, micKey, micPots, micTick, micDraw, micLeds, micLabels},
    {MODE_LOOP, "LOOP", 0, lpEnter, lpExit, lpPlay, lpButton, lpKey, lpPots, lpTick, lpDraw, lpLeds, lpLabels},
    {MODE_DUO, "DUO", 0, duoEnter, duoExit, duoPlay, duoButton, duoKey, duoPots, duoTick, duoDraw, duoLeds, duoLabels},
    {MODE_GENE, "GENE", MF_SEQ, geEnter, geExit, nullptr, geButton, geKey, gePots, geTick, geDraw, geLeds, geLabels},   // (MOD's place, 2026-12-18)
    {MODE_NOISE, "NOISE", 0, noEnter, nullptr, nullptr, noButton, noKey, noPots, noTick, noDraw, noLeds, noLabels},
    {MODE_SLICER, "SLICER", 0, slEnter, slExit, slPlayBtn, slButton, slKey, slPots, slTick, slDraw, slLeds, slLabels},
    {MODE_LOAD, "LOAD", 0, ldEnter, nullptr, nullptr, ldButton, ldKey, ldPots, ldTick, ldDraw, ldLeds, ldLabels},
    {MODE_GRAIN, "GRANU", 0, grEnter, grExit, grPlay, grButton, grKey, grPots, grTick, grDraw, grLeds, grLabels},
    {MODE_DRUMS2, "DRUMS", MF_SEQ, dxEnter, dxExit, nullptr, dxButton, dxKey, dxPots, dxTick, dxDraw, dxLeds, dxLabels},
    {MODE_POLYR, "POLY", MF_SEQ, pyEnter, pyExit, nullptr, pyButton, pyKey, pyPots, pyTick, pyDraw, pyLeds, pyLabels},
    {MODE_HPCAL, "HP", 0, hcEnter, hcExit, hcPlay, hcButton, hcKey, hcPots, hcTick, hcDraw, hcLeds, hcLabels},
    {MODE_MPC, "MPC", MF_SEQ, mpEnter, mpExit, nullptr, mpButton, mpKey, mpPots, mpTick, mpDraw, mpLeds, mpLabels},
    {MODE_FXLIB, "FX", 0, flEnter, nullptr, nullptr, flButton, flKey, flPots, flTick, flDraw, flLeds, flLabels},   // (2026-12-19)
    {MODE_ACOU, "DRUMS2", MF_SEQ, dx2::dxEnter, dx2::dxExit, nullptr, dx2::dxButton, dx2::dxKey, dx2::dxPots, dx2::dxTick, dx2::dxDraw, dx2::dxLeds, dx2::dxLabels},   // (2026-12-22)
    {MODE_SERUM, "SERUM", MF_SEQ, seEnter, seExit, sePlay, seButton, seKey, sePots, seTick, seDraw, nullptr, seLabels},   // (2026-12-22; its key LEDs: noteKeyLeds())
    {MODE_MPC2, "MPC2", MF_SEQ, dx2::mpEnter, dx2::mpExit, nullptr, dx2::mpButton, dx2::mpKey, dx2::mpPots, dx2::mpTick, dx2::mpDraw, dx2::mpLeds, dx2::mpLabels},   // (2026-12-23)
    {MODE_XFER, "WIFI", 0, xfEnter, xfExit, nullptr, xfButton, xfKey, xfPots, xfTick, xfDraw, xfLeds, xfLabels},   // (2026-12-23)
    {MODE_LIGNES, "LIGNES", 0, lnEnter, lnExit, lnPlay, lnButton, lnKey, lnPots, lnTick, lnDraw, lnLeds, lnLabels},   // (2026-12-27)
    {MODE_ONDE, "ONDE", MF_SEQ, odEnter, odExit, odPlay, odButton, odKey, odPots, odTick, odDraw, nullptr, odLabels},   // (its key LEDs: noteKeyLeds())
    {MODE_JAM, "JAM", MF_SEQ, jmEnter, jmExit, nullptr, jmButton, jmKey, jmPots, jmTick, jmDraw, jmLeds, jmLabels},
    {MODE_TRACKS, "PISTES", 0, psEnter, psExit, nullptr, psButton, psKey, psPots, psTick, psDraw, psLeds, psLabels},   // (2026-12-31)
};
#undef MODE_ONLY
static constexpr bool kModesInOrder() {
    for (unsigned i = 0; i < sizeof(kModes) / sizeof(kModes[0]); i++)
        if (kModes[i].id != i || !kModes[i].name) return false;
    return true;
}
static_assert(sizeof(kModes) / sizeof(kModes[0]) == MODE_COUNT, "kModes[]: one entry per AppMode");
static_assert(kModesInOrder(), "kModes[]: each entry at its AppMode's position, with a name");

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
static void battDraw(char* buf, size_t bufN);                                       // diag.inc
static void diagDraw(char* buf, size_t bufN);
static CtrlLabels lanimLabels();                                                   // lanim.inc
static void lanimButton(uint8_t btn, bool pressed);
static void lanimDraw(char* buf, size_t bufN);
static void lanimLeds();
static void lanimKey(uint8_t row, uint8_t col, bool pressed);
static CtrlLabels lifeLabels();                                                    // life.inc
static void lifeEnter(uint8_t prev);
static void lifeExit(uint8_t next);
static void lifePlay();
static void lifeKey(uint8_t row, uint8_t col, bool pressed);
static void lifePots();
static void lifeTick();
static void lifeDraw(char* buf, size_t bufN);
static void lifeLeds();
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
static CtrlLabels btLabels();                                                      // beat.inc
static void btEnter(uint8_t prev);
static void btExit(uint8_t next);
static void btPlayBtn();
static void btButton(uint8_t btn, bool pressed);
static void btKey(uint8_t row, uint8_t col, bool pressed);
static void btPots();
static void btTick();
static void btDraw(char* buf, size_t bufN);
static void btLeds();
static CtrlLabels dxLabels();                                                      // drums2.inc
static void dxEnter(uint8_t prev);
static void dxExit(uint8_t next);
static void dxButton(uint8_t btn, bool pressed);
static void dxKey(uint8_t row, uint8_t col, bool pressed);
static void dxPots();
static void dxTick();
static void dxDraw(char* buf, size_t bufN);
static void dxLeds();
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
static CtrlLabels mcLabels();                                                      // machine.inc
static void mcEnter(uint8_t prev);
static void mcExit(uint8_t next);
static void mcButton(uint8_t btn, bool pressed);
static void mcKey(uint8_t row, uint8_t col, bool pressed);
static void mcPots();
static void mcTick();
static void mcDraw(char* buf, size_t bufN);
static void mcLeds();
static CtrlLabels moLabels();                                                      // mod.inc
static void moEnter(uint8_t prev);
static void moButton(uint8_t btn, bool pressed);
static void moKey(uint8_t row, uint8_t col, bool pressed);
static void moPots();
static void moTick();
static void moDraw(char* buf, size_t bufN);
static void moLeds();
static CtrlLabels mtLabels();                                                      // metal.inc
static void mtEnter(uint8_t prev);
static void mtExit(uint8_t next);
static void mtButton(uint8_t btn, bool pressed);
static void mtKey(uint8_t row, uint8_t col, bool pressed);
static void mtPots();
static void mtTick();
static void mtDraw(char* buf, size_t bufN);
static void mtLeds();

#define MODE_ONLY(id, name, flags) {id, name, flags, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr}
static constexpr ModeDesc kModes[] = {
    MODE_ONLY(MODE_OMNI,      "OMNI",    0),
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
    MODE_ONLY(MODE_I303,      "I303",    0),
    MODE_ONLY(MODE_VID,       "MEDIA",   0),
    {MODE_LANIM, "LANIM", 0, nullptr, nullptr, nullptr, lanimButton, lanimKey, nullptr, nullptr, lanimDraw, lanimLeds, lanimLabels},
    MODE_ONLY(MODE_EXP,       "EXP",     0),
    MODE_ONLY(MODE_EXP2,      "EXP2",    0),
    MODE_ONLY(MODE_EXP3,      "EXP3",    0),
    MODE_ONLY(MODE_303S2,     "303S",    MF_SEQ),   // shown as 303S too (simtModeName() tells them apart)
    MODE_ONLY(MODE_GEST,      "GEST",    MF_SEQ),
    MODE_ONLY(MODE_PCMCLEAN,  "PURGPCM", 0),
    MODE_ONLY(MODE_USB,       "USB",     0),
    MODE_ONLY(MODE_STONE,     "STONE",   0),
    MODE_ONLY(MODE_DR2,       "GEST2",   MF_SEQ),
    MODE_ONLY(MODE_IMPORT,    "IMPORT",  0),
    {MODE_LIFE, "LIFE", 0, lifeEnter, lifeExit, lifePlay, nullptr, lifeKey, lifePots, lifeTick, lifeDraw, lifeLeds, lifeLabels},
    MODE_ONLY(MODE_SWARM,     "SWARM",   0),
    MODE_ONLY(MODE_GEN,       "GEN",     0),
    {MODE_DJ, "DJ", 0, djEnter, djExit, djPlay, djButton, djKey, djPots, djTick, djDraw, djLeds, djLabels},
    MODE_ONLY(MODE_GROOVE,    "GRV",     MF_SEQ),
    MODE_ONLY(MODE_NOOB,      "NOOB",    0),
    MODE_ONLY(MODE_EUCLI,     "EUCLI",   MF_SEQ),
    MODE_ONLY(MODE_NOOB2,     "NOOB2",   0),         // played instruments, not sequencers
    MODE_ONLY(MODE_OMNI2,     "OMNI2",   0),
    MODE_ONLY(MODE_BREAK,     "BREAK",   MF_SEQ),    // its own transport / clock (breakPlaying)
    MODE_ONLY(MODE_RACK,      "RACK",    0),
    MODE_ONLY(MODE_FELUCA,    "FM1",     0),         // its pattern stops when it is left
    MODE_ONLY(MODE_ALEA,      "ALEA",    MF_SEQ),
    MODE_ONLY(MODE_TRIBE,     "DRUMS",   MF_SEQ),   // named DRUMS since 2026-11-25 (the runner also takes TRIBE)
    MODE_ONLY(MODE_TRIG,      "TRIG",    MF_SEQ),
    MODE_ONLY(MODE_MASTER,    "MASTER",  MF_SEQ),    // the mixer: leaves the filters as they are
    {MODE_SIREN, "SIREN", MF_SEQ, srEnter, srExit, nullptr, srButton, srKey, srPots, srTick, srDraw, srLeds, srLabels},
    {MODE_PARAM, "PARAM", 0, parEnter, parExit, nullptr, parButton, parKey, parPots, parTick, parDraw, parLeds, parLabels},
    {MODE_INPUT, "INPUT", 0, inEnter, nullptr, nullptr, inButton, inKey, inPots, inTick, inDraw, inLeds, inLabels},
    {MODE_MICRO, "MICRO", 0, micEnter, micExit, micPlay, micButton, micKey, micPots, micTick, micDraw, micLeds, micLabels},
    {MODE_LOOP, "LOOP", 0, lpEnter, lpExit, lpPlay, lpButton, lpKey, lpPots, lpTick, lpDraw, lpLeds, lpLabels},
    {MODE_DUO, "DUO", 0, duoEnter, duoExit, duoPlay, duoButton, duoKey, duoPots, duoTick, duoDraw, duoLeds, duoLabels},
    {MODE_MACHINE, "MACHN", MF_SEQ, mcEnter, mcExit, nullptr, mcButton, mcKey, mcPots, mcTick, mcDraw, mcLeds, mcLabels},
    {MODE_MOD, "MOD", 0, moEnter, nullptr, nullptr, moButton, moKey, moPots, moTick, moDraw, moLeds, moLabels},
    {MODE_METAL, "METAL", MF_SEQ, mtEnter, mtExit, nullptr, mtButton, mtKey, mtPots, mtTick, mtDraw, mtLeds, mtLabels},
    {MODE_NOISE, "NOISE", 0, noEnter, nullptr, nullptr, noButton, noKey, noPots, noTick, noDraw, noLeds, noLabels},
    {MODE_SLICER, "SLICER", 0, slEnter, slExit, slPlayBtn, slButton, slKey, slPots, slTick, slDraw, slLeds, slLabels},
    {MODE_LOAD, "LOAD", 0, ldEnter, nullptr, nullptr, ldButton, ldKey, ldPots, ldTick, ldDraw, ldLeds, ldLabels},
    {MODE_GRAIN, "GRANU", 0, grEnter, grExit, grPlay, grButton, grKey, grPots, grTick, grDraw, grLeds, grLabels},
    {MODE_BEAT, "BEAT", 0, btEnter, btExit, btPlayBtn, btButton, btKey, btPots, btTick, btDraw, btLeds, btLabels},
    {MODE_DRUMS2, "DRUMS2", MF_SEQ, dxEnter, dxExit, nullptr, dxButton, dxKey, dxPots, dxTick, dxDraw, dxLeds, dxLabels},
    {MODE_POLYR, "POLY", MF_SEQ, pyEnter, pyExit, nullptr, pyButton, pyKey, pyPots, pyTick, pyDraw, pyLeds, pyLabels},
};
#undef MODE_ONLY
static constexpr bool kModesInOrder() {
    for (unsigned i = 0; i < sizeof(kModes) / sizeof(kModes[0]); i++)
        if (kModes[i].id != i || !kModes[i].name) return false;
    return true;
}
static_assert(sizeof(kModes) / sizeof(kModes[0]) == MODE_COUNT, "kModes[]: one entry per AppMode");
static_assert(kModesInOrder(), "kModes[]: each entry at its AppMode's position, with a name");

// The USB test bridge (GRVEP_HW_TEST, the owner 2026-11-22: "fais en sorte de pouvoir tester par toi-même via l'usb le
// clavier ... un peu comme tester avec le simulateur, mais directement sur la plateforme hardware").
//
// tools/hw_test.py plays a tests/sim script on the board: it sends one command a line on the serial port, "T> VERB ARGS",
// and reads one answer, "T< ok [VALUE]" or "T< err WHY" ("T> #N ..." is answered "T< #N ...": an answer is matched to
// its command; the rest of the port's output, the [AUDIO] lines..., is left alone). The verbs call the simulator runner's own entry points (main.cpp's simt*: the real code paths; a key goes
// through the keyboard task, kbdInject()), on loop()'s task where the physical inputs are handled. Timing (wait, tap,
// a slow turn) stays on the computer's side.
//
// The output is MUTED from the first command (the owner: "en n'oubliant pas de mute le clavier"): the measure is taken
// before the mute (audioTestStatsGet()), the speaker hears nothing. "end" (sent by hw_test.py when the script ends,
// even on an error) or 60 s without a command releases the keys held by the test, centres the joystick, stops the
// transport and unmutes.
#if defined(GRVEP_HW_TEST) && !defined(SIMULATOR)
#include <nvs.h>
#include <Arduino.h>
#include <esp_heap_caps.h>
#include "audio_engine.h"
#include "midi_usb.h"
#include "keyboard.h"
#include "grv_sd.h"
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#ifdef GRVEP_HWV2
#include "board_hwv2.h"
#endif
#include "config.h"
#include "engine/dsp/config.h"   // kSampleRate

bool        simtSetMode(const char* name);
void        simtSetUi(int ui);
int         simtSetRate(int sr);
void        simtMonoOut(int on, bool save);   // src/modes/param.inc (PARAM's CANAUX AUDIO; save false: the output only)
int         simtRackInfo(int k);
int         simtBeatMenu(int what);
uint32_t    simtFxRandHits();
int         simtFxSel();
int         simtFxPage();
int         simtFxLib(int k);
int         simtFxVal(const char* name, int p);
float       simtRackValGet(const char* code, int idx);
void        simtUiKeep(bool restore);
int         simtMicro(int k);
const char* simtModeName();
void        simtKey(uint8_t row, uint8_t col, bool down);
void        simtPot(uint8_t pot, float value);
void        simtTurn(uint8_t pot, float turns);
void        simtButton(uint8_t btn, bool down);
bool        simtFx(const char* name, bool on);
bool        simtFxParam(const char* name, int p, float v);
void        simtFxOrder(char* out, size_t cap);
bool        simtShape(const char* name);
void        simtSetBpm(int b);
float       simtGVol();
void        simtSetGVol(float v);
int         simtKeyNote(uint8_t row, uint8_t col);
bool        simtT303Wave(const char* name);
int         simtOverlay();
int         simtMenuOpen();
uint32_t    simtParam(int k);
void        simtSdCd(const char* path);
void        simtSampleWin(float* startSec, float* lenSec);
int32_t     simtGrain(int k);
int         simtKeysLoaded();
int         simtKeysEmpty();
long        simtProj(int what);          // src/project.inc: REC / LOAD
void        simtDrumStep(uint8_t pad, uint8_t step);
bool        simtRackPreset(int i);
bool        simtRackType(int t);
bool        simtRackVoices(int n);
bool        simtRackWave(int w);
bool        simtRackAdd(int row, const char *code);
bool        simtRackVal(const char *code, int idx, float val);
bool        simtRackLink(const char *from, const char *to, int param);
bool        simtRackSource(const char *code);
bool        simtRackClear();
bool        simtRackCursor(int row, int col);
void        simtMixInfo(char* out, size_t n);
void        simtStacks(char* out, size_t n);
int         simtFiltType();
double      simtDrumJoy(int k);
bool        simtFm1Inst(int i);
void        simtMenu(bool open);
void        simtMenuTab(int tab);
void        simtRedraw();
void        simtMidi(uint8_t status, uint8_t d1, uint8_t d2);
float       simtBpm();
int         simtPlaying();
void        simtStopTransport();
uint32_t    simtSeqSteps();
uint32_t    simtDrumPat();
int32_t     simtDrumStep0(int f);
double      simtDrumPad(int f);
uint32_t    simtDjvuRepeat();
int         simtDj(int k);
int         simtZoom(int k);
void        simtStoneLoad(const char* path);
int32_t     simtSlicer(int k);
void        simtSlicerLoad(const char* path);
void        simtStoneEnc(int e, int n);
void        simtDjDir(const char* p);
void        simtMicDir(const char* p);
bool        simtDjAct(const char* act, int d, int arg);
uint32_t    simtSeqLong(int k);
int         simtGene(int k);
uint32_t    simtMpc(int k);
int metalCap();
extern volatile uint32_t g_loopWorstUs, g_seqLateMs;   // main.cpp: loop()'s longest gap since the bridge read it
uint32_t    simtPoly(int k);
int32_t     simtHpcal(int k);              // MODE_HPCAL (src/modes/hpcal.inc)
void        simtHpcalSet(int band, float db);   // an EQ band live, never saved to the flash
bool        simtHpcalReport(void (*line)(const char*));   // HP's last report, from the flash (read only)
void        audioFeSplitTake(char* o, int n);
int         audioSideVoices();
void        audioProfTake(char* o, int n);   // src/audio_engine.cpp   // src/audio_engine.cpp
void        cpuProbeTake(char* out, size_t n, int* idlePct, bool reset);   // src/cpu_probe.cpp
#ifdef GRVEP_HWV2
int         simtHwTarget(int k);   // main.cpp
int         simtHwCaught(int k);
void        hwv2ScanCost(uint32_t* keys, uint32_t* analog, uint32_t* sens);   // src/hwv2/board_hwv2.cpp
#endif
int         simtScale(int what);   // src/scale_menu.inc
int         simtArp(int what);     // src/arp_menu.inc: the arpeggiator
int         simtPadNote(int r, int c);
uint32_t    simtClearAsk();
uint32_t    simtNoise(int k);
uint32_t    simtPhoto(int k);
void        simtMediaDir(const char* p);
bool        simtFxLfo(const char* name);
uint32_t    simtAuto(int what);
void        simtSeq16();
int         simtSeqLen();
uint32_t    simtFxLfoParam();
uint32_t    simtDelayType();
uint32_t    simtSiren(int k);
uint32_t    simtDrums2(int k);
namespace dx2 { uint32_t simtDrums2(int k); }   // DRUMS2
void        simtDrums2Model(int m, int drum);
bool        simtDrums2Sample(const char* path);
uint32_t    simtLoop(int k);
int         simtDuo(int k);
int         simtLines(int k);
float       simtAudioSeconds(const char* path);
int         simtRackNodes();
int         simtRackEdges();
int         simtRackTgt();
int         simtRackSel();
int         simtRackPage();
uint32_t    simtRackSeq(int what);
namespace serseq { uint32_t simtRackSeq(int what); }
int         simtSerum(int what);
void        simtSerumPreset(int i);
int         simtOctave();
uint32_t    simtKeyLed(uint8_t r, uint8_t c);
void        simtPadLeds(char* out, int n);
uint32_t    audioSmpUnderruns();
uint32_t    audioSmpReads();
static uint32_t g_rdBase = 0;
void        audioSmpReadCost(uint32_t *n, uint32_t *us, uint32_t *maxUs, bool resetMax);
static uint32_t g_rcN = 0, g_rcUs = 0;
void        audioSSCloseFiles();
#ifdef GRVEP_HWV2
long grvSdStatus(); long grvSdRewrite(uint32_t sector); void grvSdFatDiag(char* out, size_t n); void grvSdFatScan(char* out, size_t n); void grvSdStable(uint32_t fatOff, int reps, char* out, size_t n); void grvSdPullups(); uint32_t grvSdCardSectors();
#endif
#ifdef GRVEP_HWV2
extern bool g_sdFdReads;
#endif
int         audioKeysWithHeads(uint8_t from, uint8_t n);
int         audioKeysWhole(uint8_t from, uint8_t n);
uint32_t    audioPadsHeapFree();
extern bool  g_testJoyOn, g_testJoySW;
extern float g_testJoyX, g_testJoyY;
#include <U8g2lib.h>
void crashTestAbort();   // src/crash_log.inc
extern U8G2_SH1107_128X128_F_HW_I2C oled;

uint32_t audioSmpRetries();   // audio_engine.cpp: the sample loader's automatic retries
int simtOnde(int what); void simtOndePreset(int i); int simtJam(int what); int simtTracks(int what);   // ONDE, JAM (2026-12-31)
uint32_t simtFrz(int what); void simtFrzMode(int m);   // src/freeze_ui.inc: the tracks' cache
namespace {
constexpr uint32_t kIdleEndMs = 60000;
char     g_line[600];   // (sdput's chunks: 256 bytes as hex)
uint8_t  g_len = 0;
bool     g_session = false;
uint32_t g_lastCmdMs = 0, g_urBase = 0;
bool     g_held[KBD_ROWS][KBD_COLS] = {};   // the keys this test holds down (released at the end)
char     g_id[12] = "";
uint32_t g_loopLastMs = 0, g_loopGapMs = 0;   // the longest time between two loop() passes since "measure": UI lag                     // the command's "#N" (echoed: an answer is matched to its command)

void reply(const char* fmt, ...) {
    char b[480];
    va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
    Serial.print("T< "); Serial.print(g_id); Serial.println(b);
}
static bool s_rateTouched = false;   // "rate" used: the quality's rate back at the end
static bool s_cacheTouched = false; static uint32_t s_cacheWas = 0;
static bool s_monoTouched = false;   // "monoout" used: the owner's CANAUX AUDIO back at the end
void endSession() {
    for (uint8_t r = 0; r < KBD_ROWS; r++)
        for (uint8_t c = 0; c < KBD_COLS; c++)
            if (g_held[r][c]) { simtKey(r, c, false); g_held[r][c] = false; }
    g_testJoyOn = false; g_testJoySW = false; g_testJoyX = g_testJoyY = 0.0f;
#ifdef GRVEP_HWV2
    for (int k = 0; k < HWV2_KNOBS; k++) hwv2TestKnob(k, -1.0f);
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) hwv2InPad(r, c, false);
    for (int f = 0; f < 4; f++) hwv2InFn(f, false);
    hwv2InEncPush(0, false); hwv2InEncPush(1, false);
#endif
    simtUiKeep(true);   // a navigation the test picked: the owner's back
    if (s_rateTouched) { simtSetRate(0); s_rateTouched = false; }   // the rate of the owner's quality
    if (s_cacheTouched) { simtFrzMode((int)s_cacheWas); s_cacheTouched = false; }
    if (s_monoTouched) { simtMonoOut(-1, false); s_monoTouched = false; }   // the owner's STEREO / MONO
    simtStopTransport();
    audioTestMute(false);
    g_session = false;
}
// A metric by the runner's name; false when unknown. The audio window's raw sums go out with "get audio".
bool metric(const char* w, double& v) {
    struct { const char* n; double (*f)(); } static const k[] = {
        {"overlay",    [] { return (double)simtOverlay(); }},
        {"menu",       [] { return (double)simtMenuOpen(); }},
        {"menutab",    [] { return (double)simtParam(5); }},
        {"menuitem",   [] { return (double)simtParam(6); }},
        {"keysloaded", [] { return (double)simtKeysLoaded(); }},
        {"keysempty", [] { return (double)simtKeysEmpty(); }},
        {"bpm",        [] { return (double)simtBpm(); }},
        {"gvol",       [] { return (double)simtGVol(); }},
        {"pjopen",     [] { return (double)simtProj(0); }},   // REC / LOAD (src/project.inc)
        {"pjcount",    [] { return (double)simtProj(1); }},
        {"pjnum",      [] { return (double)simtProj(2); }},
        {"pjcfg",      [] { return (double)simtProj(3); }},
        {"pjshot",     [] { return (double)simtProj(4); }},
        {"pjrec",      [] { return (double)simtProj(5); }},
        {"pjaudio",    [] { return (double)simtProj(6); }},
        {"pjloop",     [] { return (double)simtProj(16); }},
        {"pjrecn",     [] { return (double)simtProj(18); }},
        {"pjloopn",    [] { return (double)simtProj(19); }},
        {"pjstems",    [] { return (double)simtProj(20); }},
        {"pjstemskept", [] { return (double)simtProj(21); }},
        {"pjcopy",     [] { return (double)simtProj(22); }},
        {"pjsounds",   [] { return (double)simtProj(23); }},
        {"pjoutside",  [] { return (double)simtProj(24); }},
        {"pjknob1",    [] { return (double)simtProj(7); }},
#ifdef GRVEP_HWV2
        {"battmv",     [] { return (double)hwv2BattMv() * (11.065 / 3.3); }},   // the battery, mV (as main.cpp's battery gauge: the divider's 11.065 V at 3.3 V)
        {"knobvol",    [] { return (double)hwv2KnobPos(0); }},
        {"micgate",    [] { return (double)simtMicro(20); }},   // MICRO's noise gate, the input's noise RMS x 10 before / after it
        {"micnoise",   [] { return (double)simtMicro(21); }},
        {"micgated",   [] { return (double)simtMicro(22); }},
        {"micnf",      [] { return (double)simtMicro(32); }},
        {"micpeak",    [] { return (double)simtMicro(5); }},
        {"micbrowse",  [] { return (double)simtMicro(24); }},
        {"micplaymode",[] { return (double)simtMicro(26); }},
        {"micisfile",  [] { return (double)simtMicro(29); }},
        {"micnext",    [] { return (double)simtMicro(33); }},
        {"micretries", [] { return (double)simtMicro(34); }},
        {"micbad", [] { return (double)simtMicro(47); }},   // SAMPL: takes thrown away (a write lost, 2026-12-25)
        {"micplayable", [] { return (double)simtMicro(35); }},
        {"micstage", [] { return (double)simtMicro(38); }},
        {"micretry", [] { return (double)simtMicro(39); }},
        {"micmask",    [] { return (double)simtMicro(36); }},
#endif
        {"playing",    [] { return (double)simtPlaying(); }},
        {"steps",      [] { return (double)simtSeqSteps(); }},
        {"drumpat",    [] { return (double)simtDrumPat(); }},
        {"aleaheads",  [] { return (double)audioKeysWithHeads(32, 8); }},
        {"aleawhole",  [] { return (double)audioKeysWhole(32, 8); }},
        {"drumpadpitch", [] { return simtDrumPad(0); }},
        {"drumpaddecay", [] { return simtDrumPad(1); }},
        {"drumpadvol",   [] { return simtDrumPad(2); }},
        {"drumpad",      [] { return simtDrumPad(3); }},
        {"drumvel1",   [] { return (double)simtDrumStep0(0); }},
        {"drummod1",   [] { return (double)simtDrumStep0(1); }},
        {"drumdec1",   [] { return (double)simtDrumStep0(2); }},
        {"drumpit1",   [] { return (double)simtDrumStep0(3); }},
        {"padsfree",   [] { return (double)audioPadsHeapFree(); }},

        {"djvurepeat", [] { return (double)simtDjvuRepeat(); }},
        {"stonestate", [] { float d = 0; uint8_t e = 0; return (double)audioStoneLoadInfo(&d, &e) * 1000.0 + e; }},   // STONE's load: 0 none 1 loading 2 ready 3 failed (x1000) + err
        {"stonedec", [] { float d = 0; uint8_t e = 0; audioStoneLoadInfo(&d, &e); return (double)d; }},                // ... the seconds converted so far
        {"stonezoom", [] { return (double)simtZoom(0); }},
        {"stoneplay", [] { return (double)simtZoom(1); }},
        {"stonestart", [] { return (double)simtZoom(4); }},
        {"stonelen", [] { return (double)simtZoom(5); }},
        {"stonelist", [] { return (double)simtZoom(6); }},
        {"lnon",     [] { return (double)simtLines(0); }},    // LIGNES
        {"lngaina",  [] { return (double)simtLines(1); }},
        {"lngainb",  [] { return (double)simtLines(2); }},
        {"lnmutea",  [] { return (double)simtLines(5); }},
        {"lnmuteb",  [] { return (double)simtLines(6); }},
        {"lnsel",    [] { return (double)simtLines(7); }},
        {"lnfx",     [] { return (double)simtLines(11); }},
        {"lnstereo", [] { return (double)simtLines(18); }},
        {"duoon",    [] { return (double)simtDuo(0); }},
        {"duoxf",    [] { return (double)simtDuo(1); }},
        {"duokilla", [] { return (double)simtDuo(2); }},
        {"duokillb", [] { return (double)simtDuo(3); }},
        {"duomom",   [] { return (double)simtDuo(4); }},
        {"duozoom",  [] { return (double)simtDuo(5); }},
        {"duogaina", [] { return (double)simtDuo(6); }},
        {"duogainb", [] { return (double)simtDuo(7); }},
        {"duofilta", [] { return (double)simtDuo(8); }},
        {"duoswap",  [] { return (double)simtDuo(9); }},
        {"duotsa",   [] { return (double)simtDuo(10); }},
        {"duotsb",   [] { return (double)simtDuo(11); }},
        {"duodelaya",[] { return (double)simtDuo(12); }},
        {"duodelayb",[] { return (double)simtDuo(13); }},
        {"duogaps",  [] { return (double)simtDuo(14); }},
        {"duolost",  [] { return (double)simtDuo(15); }},
        {"duoworst", [] { return (double)simtDuo(16); }},
        {"duoready", [] { return (double)simtDuo(17); }},
        {"djplaya", [] { return (double)simtDj(0); }},
        {"djplayb", [] { return (double)simtDj(1); }},
        {"djloada", [] { return (double)simtDj(2); }},
        {"djloadb", [] { return (double)simtDj(3); }},
        {"djzoom", [] { return (double)simtDj(4); }},
        {"djxf", [] { return (double)simtDj(5); }},
        {"djsel", [] { return (double)simtDj(6); }},
        {"djentries", [] { return (double)simtDj(7); }},
        {"slstate", [] { return (double)simtSlicer(0); }},
        {"dinmsgs", [] { uint32_t m, d; midiDinStats(&m, &d); return (double)m; }},     // the MIDI jack's messages received
        {"dindrop", [] { uint32_t m, d; midiDinStats(&m, &d); return (double)d; }},     // its 0x00 dropped (the line's breaks)
        {"slcut1", [] { return (double)simtSlicer(1); }}, {"slcut2", [] { return (double)simtSlicer(2); }},
        {"slcut8", [] { return (double)simtSlicer(8); }}, {"slcut9", [] { return (double)simtSlicer(9); }},
        {"sllen", [] { return (double)simtSlicer(15); }},
        {"slsel", [] { return (double)simtSlicer(12); }}, {"slchoke", [] { return (double)simtSlicer(11); }},
        {"slrun", [] { return (double)simtSlicer(20); }}, {"slrunon", [] { return (double)simtSlicer(21); }},
        {"slsteps", [] { return (double)simtSlicer(22); }}, {"slopt", [] { return (double)simtSlicer(23); }},
        {"slhelp", [] { return (double)simtSlicer(25); }}, {"slspd", [] { return (double)simtSlicer(26); }},
        {"slpit", [] { return (double)simtSlicer(27); }}, {"slend", [] { return (double)simtSlicer(28); }},
        {"sldiv", [] { return (double)simtSlicer(29); }},
        {"sln", [] { return (double)simtSlicer(30); }}, {"slbend", [] { return (double)simtSlicer(31); }}, {"slroll", [] { return (double)simtSlicer(32); }},
        {"slbrk", [] { return (double)simtSlicer(33); }}, {"slbrkretrig", [] { return (double)simtSlicer(37); }}, {"slstepms", [] { return (double)simtSlicer(40); }},
        {"slalgo", [] { return (double)simtSlicer(41); }}, {"slpitch", [] { return (double)simtSlicer(42); }}, {"slw0", [] { return (double)simtSlicer(43); }}, {"slw1", [] { return (double)simtSlicer(44); }},
        {"slforced",   [] { return (double)simtSlicer(49); }},
        {"slforcedlast", [] { return (double)simtSlicer(50); }},
        {"slkeys", [] { return (double)simtSlicer(45); }}, {"sltransp", [] { return (double)simtSlicer(46); }}, {"slgstate", [] { return (double)simtSlicer(47); }},
        {"micdelask", [] { return (double)simtMicro(18); }}, {"micfilled", [] { return (double)simtMicro(13); }},
        {"djrec", [] { return (double)simtDj(8); }},
        {"djspeeda", [] { return (double)simtDj(9); }},
        {"djview", [] { return (double)simtDj(11); }},
        {"djbpma", [] { return (double)simtDj(13); }},
        {"djbpmb", [] { return (double)simtDj(14); }},
        {"djposa", [] { return (double)simtDj(15); }},
        {"djposb", [] { return (double)simtDj(16); }},
        {"punchmode",  [] { return (double)audioPunchMode(); }},
        {"punchrate",  [] { return (double)audioPunchRate(); }},
        {"punchloopms",[] { return audioPunchLoopFrames() * 1000.0 / (double)audioSampleRate(); }},
        {"filttype",   [] { return (double)simtFiltType(); }},
        {"drumjoyhits",  [] { return simtDrumJoy(0); }},
        {"drumjoysemi",  [] { return simtDrumJoy(1); }},
        {"drumjoydiv"  , [] { return simtDrumJoy(2); }},
        {"fm1len", [] { return (double)simtSeqLong(0); }},
        // DRUMS (drums2.inc): as the simulator's runner
        {"dxpat", [] { return (double)simtDrums2(0); }},
        {"d2hits", [] { return (double)dx2::simtDrums2(8); }},   // DRUMS2 (2026-12-22): its hits, the ACOUSTIC engine's voices
        {"d2pat", [] { return (double)dx2::simtDrums2(0); }},
        {"acvoices", [] { return (double)audioAcouSounding(); }},
        {"dxsel", [] { return (double)simtDrums2(1); }},
        {"dxsteps", [] { return (double)simtDrums2(2); }},
        {"dxlen", [] { return (double)simtDrums2(3); }},
        {"dxpoly", [] { return (double)simtDrums2(30); }},
        {"dxpyrate", [] { return (double)simtDrums2(31); }},
        {"dxpyhits", [] { return (double)simtDrums2(32); }},
        {"dxpystep", [] { return (double)simtDrums2(33); }},
        {"dxpage", [] { return (double)simtDrums2(4); }},
        {"dxsnd", [] { return (double)simtDrums2(5); }},
        {"dxarm", [] { return (double)simtDrums2(6); }},
        {"dxalt1", [] { return (double)simtDrums2(7); }},
        {"dxhits", [] { return (double)simtDrums2(8); }},
        {"dxbank", [] { return (double)simtDrums2(9); }},
        {"dxmute", [] { return (double)simtDrums2(10); }},
        {"dxrec", [] { return (double)simtDrums2(11); }},
        {"dxpitch1", [] { return (double)simtDrums2(12); }},
        {"dxlocks", [] { return (double)simtDrums2(13); }},
        {"dxmodel", [] { return (double)simtDrums2(14); }},
        {"dxmod", [] { return (double)simtDrums2(15); }},
        {"dxcond1", [] { return (double)simtDrums2(16); }},
        {"dxgroove", [] { return (double)simtDrums2(17); }},
        {"dxdrift", [] { return (double)simtDrums2(18); }},
        {"dxsmpready", [] { return (double)simtDrums2(19); }},
        {"dxcondskip", [] { return (double)simtDrums2(20); }},
        {"dxoff", [] { return (double)simtDrums2(21) - 1000.0; }},
        {"dxsmps", [] { return (double)simtDrums2(22); }},
        {"dxdrawing", [] { return (double)simtDrums2(23); }},
        {"dxhist", [] { return (double)simtDrums2(24); }},
        {"dxdpitch", [] { return (double)simtDrums2(25) - 100.0; }},
        {"dxheld", [] { return (double)simtDrums2(26); }},
        {"dxjoyhits", [] { return (double)simtDrums2(27); }},
        {"dxjoydiv", [] { return (double)simtDrums2(28); }},
        {"sirenvoices", [] { return (double)simtSiren(0); }},
        {"sirenpat", [] { return (double)simtSiren(1); }},
        {"sirensteps", [] { return (double)simtSiren(2); }},
        {"sirenpage", [] { return (double)simtSiren(3); }},
        {"sirenpad", [] { return (double)simtSiren(4); }},
        {"sirenrec", [] { return (double)simtSiren(5); }},
        {"loopstate", [] { return (double)simtLoop(0); }},
        {"looplayers", [] { return (double)simtLoop(1); }},
        {"loopsamples", [] { return (double)simtLoop(2); }},
        {"loopspeed", [] { return (double)simtLoop(3); }},
        {"loopsrc", [] { return (double)simtLoop(4); }},
        {"looplen", [] { return (double)simtLoop(5); }},
        {"loopmon", [] { return (double)simtLoop(6); }},
        {"looppos", [] { return (double)(int32_t)simtLoop(7); }},
        {"loopsounding", [] { return (double)simtLoop(8); }},
        {"fm1pos", [] { return (double)simtSeqLong(1); }},
        {"fm1page", [] { return (double)simtSeqLong(2); }},
        {"fm1pat", [] { return (double)simtSeqLong(3); }},
        {"fm1notes", [] { return (double)simtSeqLong(4); }},
        {"fm1view", [] { return (double)simtSeqLong(5); }},
        {"fm1rec", [] { return (double)simtSeqLong(10); }},
        {"fm1cursor", [] { return (double)simtSeqLong(11); }},
        {"fm1instno", [] { return (double)simtSeqLong(16); }},
        {"pypat", [] { return (double)simtPoly(0); }},
        {"pysel", [] { return (double)simtPoly(1); }},
        {"pyhitsn", [] { return (double)simtPoly(2); }},
        {"pylen", [] { return (double)simtPoly(3); }},
        {"pyrate", [] { return (double)simtPoly(4); }},
        {"pyalt", [] { return (double)simtPoly(5); }},
        {"pysnd", [] { return (double)simtPoly(6); }},
        {"pyhits", [] { return (double)simtPoly(7); }},
        {"pypage", [] { return (double)simtPoly(8); }},
        {"pyrec", [] { return (double)simtPoly(9); }},
        {"pypadhits", [] { return (double)simtPoly(10); }},
        {"pystep", [] { return (double)simtPoly(11); }},
        {"genegen", [] { return (double)simtGene(0); }},
        {"genecur", [] { return (double)simtGene(1); }},
        {"genefit", [] { return (double)simtGene(2); }},
        {"genenotes", [] { return (double)simtGene(3); }},
        {"genedrums", [] { return (double)simtGene(4); }},
        {"genegel", [] { return (double)simtGene(5); }},
        {"genepage", [] { return (double)simtGene(6); }},
        {"genevotes", [] { return (double)simtGene(7); }},
        {"genefm", [] { return (double)simtGene(8); }},
        {"genedx", [] { return (double)simtGene(9); }},
        {"genebars", [] { return (double)simtGene(10); }},
        {"genefollow", [] { return (double)simtGene(11); }},
        {"genebest", [] { return (double)simtGene(12); }},
        {"genemean", [] { return (double)simtGene(13); }},
        {"genechild", [] { return (double)simtGene(14); }},
        {"genewant", [] { return (double)simtGene(15); }},
        {"genecol", [] { return (double)simtGene(16); }},
        {"genekept", [] { return (double)simtGene(17); }},
        {"genesel", [] { return (double)simtGene(18); }},
        {"genedxpat", [] { return (double)simtGene(19); }},
        {"genefmpat", [] { return (double)simtGene(20); }},
        {"genedx7pat", [] { return (double)simtGene(21); }},
        {"genefmnotes", [] { return (double)simtGene(22); }},
        {"mppage", [] { return (double)simtMpc(4); }},
        {"mpbank", [] { return (double)simtMpc(13); }},
        {"mpsnd", [] { return (double)simtMpc(16); }},
        {"mpdrum", [] { return (double)((int)simtMpc(17) - 1); }},
        {"mpdamp", [] { return (double)simtMpc(18); }},
        {"mplastdrum", [] { return (double)simtMpc(23) - 1; }},
        {"mpev", [] { return (double)simtMpc(1); }},
        {"mprec", [] { return (double)simtMpc(5); }},
        {"mphits", [] { return (double)simtMpc(2); }},
        {"metvoices", [] { return (double)audioMetalSounding(); }},
        {"metcap", [] { return (double)metalCap(); }},
        {"accap", [] { return (double)audioAcouCap(); }},
        {"sepreset", [] { return (double)simtSerum(0); }},
        {"secell",   [] { return (double)simtSerum(4); }},
        {"sepage",   [] { return (double)simtSerum(1); }},
        {"sevoices", [] { return (double)simtSerum(2); }},
        {"secap", [] { return (double)audioSerumCap(); }},
        {"secost", [] { return (double)audioSerumCostUs(); }},
        {"accost", [] { return (double)audioAcouCostUs(); }},
        {"sqnotes", [] { return (double)serseq::simtRackSeq(2); }},
        {"cyamp1", [] { return (double)simtMpc(19); }},
        {"cyamp2", [] { return (double)simtMpc(20); }},
        {"cyamp3", [] { return (double)simtMpc(21); }},
        {"cyamp4", [] { return (double)simtMpc(22); }},
        {"genemute", [] { return (double)simtGene(23); }},
        {"genemuts", [] { return (double)simtGene(24); }},
        {"geneundo", [] { return (double)simtGene(25); }},
        {"fm1cat", [] { return (double)simtSeqLong(17); }},
        {"gestdx7pat", [] { return (double)simtSeqLong(20); }},   // GEST, MIDI, HP (2026-12-14)
        {"gestsel", [] { return (double)simtSeqLong(21); }},
        {"gestcol", [] { return (double)simtSeqLong(22); }},
        {"fmed", [] { return (double)simtSeqLong(23); }},
        {"gestfm1pat", [] { return (double)simtSeqLong(24); }},
        {"midisel", [] { return (double)simtSeqLong(25); }},
        {"midioct", [] { return (double)simtSeqLong(26); }},
        {"midiheld", [] { return (double)simtSeqLong(27); }},   // MIDI notes held from outside (USB / the jack)
#ifdef GRVEP_HWV2
        {"ktgt1", [] { return (double)simtHwTarget(1); }},   // K1..K4: the value they edit x 1000 (the ends, 2026-12-15)
        {"ktgt2", [] { return (double)simtHwTarget(2); }},
        {"ktgt3", [] { return (double)simtHwTarget(3); }},
        {"ktgt4", [] { return (double)simtHwTarget(4); }},
        {"caught1", [] { return (double)simtHwCaught(1); }},
        {"caught2", [] { return (double)simtHwCaught(2); }},
#endif
        {"hcmeas", [] { return (double)simtHpcal(0); }},
        {"hceqmin", [] { return (double)simtHpcal(1); }},
        {"hceqon", [] { return (double)simtHpcal(3); }},
        {"hcstate", [] { return (double)simtHpcal(5); }},
        {"hcgain", [] { return (double)simtHpcal(8); }},
        {"clearask", [] { return (double)simtClearAsk(); }},
        {"seqlen", [] { return (double)simtSeqLen(); }},
        {"autolanes", [] { return (double)simtAuto(0); }}, {"autorec", [] { return (double)simtAuto(1); }},
        {"autobeats", [] { return (double)simtAuto(2); }}, {"autokind", [] { return (double)simtAuto(3); }},
        {"autojoytune", [] { return (double)simtAuto(8); }}, {"autojoydecay", [] { return (double)simtAuto(9); }},
        {"autonorm1", [] { return (double)simtAuto(4); }}, {"autonorm2", [] { return (double)simtAuto(5); }},
        {"autonorm3", [] { return (double)simtAuto(6); }}, {"autonorm4", [] { return (double)simtAuto(7); }},
        {"fxlfoparam", [] { return (double)simtFxLfoParam(); }},
        {"dlytyp", [] { return (double)simtDelayType(); }},
        {"noisesize", [] { return (double)simtNoise(0); }},
        {"noisepal", [] { return (double)simtNoise(1); }},
        {"noiseshape", [] { return (double)simtNoise(2); }},
        {"noisespeed", [] { return (double)simtNoise(3); }},
        {"noisefrozen", [] { return (double)simtNoise(4); }},
        {"noisehash", [] { return (double)simtNoise(6); }},
        {"photoon", [] { return (double)simtPhoto(0); }},
        {"photook", [] { return (double)simtPhoto(1); }},
        {"photow", [] { return (double)simtPhoto(2); }},
        {"photoh", [] { return (double)simtPhoto(3); }},
        {"photorot", [] { return (double)simtPhoto(4); }},
        {"photoslide", [] { return (double)simtPhoto(5); }},
        {"photohash", [] { return (double)simtPhoto(6); }},
        {"photoidx", [] { return (double)simtPhoto(7); }},
        {"photopx", [] { return (double)simtPhoto(8); }},
        {"photojob", [] { return (double)simtPhoto(9); }},
        {"photozoom", [] { return (double)simtPhoto(10); }},
        {"photocx", [] { return (double)simtPhoto(11); }},
        {"photocy", [] { return (double)simtPhoto(12); }},
        {"racknodes",  [] { return (double)simtRackNodes(); }},
        {"rackedges",  [] { return (double)simtRackEdges(); }},
        {"racktgt",    [] { return (double)simtRackTgt(); }},
        {"rkpat",      [] { return (double)simtRackSeq(0); }},
        {"rklen",      [] { return (double)simtRackSeq(1); }},
        {"rknotes",    [] { return (double)simtRackSeq(2); }},
        {"rkrec",      [] { return (double)simtRackSeq(3); }},
        {"rkcursor",   [] { return (double)simtRackSeq(4); }},
        {"rksounding", [] { return (double)simtRackSeq(6); }},
        {"racksel",    [] { return (double)simtRackSel(); }},
        {"rackpage",   [] { return (double)simtRackPage(); }},
        {"octave",     [] { return (double)simtOctave(); }},
        {"underruns",  [] { return (double)(audioSmpUnderruns() - g_urBase); }},
        {"frzfm1", [] { return (double)simtFrz(0); }}, {"frzdx7", [] { return (double)simtFrz(1); }}, {"frzrack", [] { return (double)simtFrz(2); }},
        {"frzserum", [] { return (double)simtFrz(3); }}, {"frzsiren", [] { return (double)simtFrz(4); }}, {"frzdrums", [] { return (double)simtFrz(5); }},
        {"frzon", [] { return (double)simtFrz(6); }}, {"frzkb", [] { return (double)simtFrz(7); }}, {"frzswaps", [] { return (double)simtFrz(8); }}, {"frzmode", [] { return (double)simtFrz(9); }},
        {"odvoices", [] { return (double)simtOnde(2); }}, {"odfold", [] { return (double)simtOnde(4); }}, {"odcompass", [] { return (double)simtOnde(6); }}, {"odpresets", [] { return (double)simtOnde(3); }}, {"frzonde", [] { return (double)simtFrz(10); }},
        {"pston", [] { return (double)simtTracks(0); }}, {"pstproj", [] { return (double)simtTracks(1); }}, {"psttrk", [] { return (double)simtTracks(2); }}, {"pstgate", [] { return (double)simtTracks(4); }}, {"pstlive", [] { return (double)simtTracks(5); }},
        {"jamhits", [] { return (double)simtJam(5); }}, {"jamlevel", [] { return (double)simtJam(6); }}, {"jampat", [] { return (double)simtJam(4); }},
        {"loadfast", [] { return (double)audioLoadFast(); }},
        {"smpretries", [] { return (double)audioSmpRetries(); }},   // the loader's automatic retries
        {"smprdus",    [] { uint32_t n, us, mx; audioSmpReadCost(&n, &us, &mx, false); return n > g_rcN ? (double)(us - g_rcUs) / (n - g_rcN) : 0.0; }},   // a card read's average us since measure
        {"smprdmax",   [] { uint32_t n, us, mx; audioSmpReadCost(&n, &us, &mx, false); return (double)mx; }},
        {"smpreads",   [] { return (double)(audioSmpReads() - g_rdBase); }},   // the streams' card reads since measure
        {"loopgap",    [] { return (double)g_loopGapMs; }},
        {"rate",       [] { return (double)audioSampleRate(); }},
        {"load",       [] { return (double)audioLoad(); }},
        {"rackprice",  [] { return (double)simtRackInfo(4); }},
        {"bmopen",     [] { return (double)simtBeatMenu(0); }},       // BEAT's panel (src/beat_menu.inc): open, groove, swing, the length
        {"bmgroove",   [] { return (double)simtBeatMenu(2); }},
        {"bmswing",    [] { return (double)simtBeatMenu(3); }},
        {"arenafree",  [] { return (double)audioArenaLargestFree() / 1024.0; }},
        {"randhits",   [] { return (double)simtFxRandHits(); }},
        {"bmmetro",    [] { return (double)simtBeatMenu(13); }},
        {"bmclicks",   [] { return (double)simtBeatMenu(14); }},
        {"bmtaps",     [] { return (double)simtBeatMenu(15); }},
        {"bmtapshift", [] { return (double)simtBeatMenu(16); }},
        {"bmtapline",  [] { return (double)simtBeatMenu(17); }},
        {"bmlen",      [] { return (double)simtBeatMenu(5); }},      // RACK: the rack's price in $ (100 = the CPU)
        {"loadb",      [] { return (double)audioSideLoad(); }},       // the 2nd core's render (FM1 / SIREN / METAL / MACHINE), 0..1 of a block
        {"dualcore",   [] { return (double)audioDualCore() + (audioSideActive() ? 2 : 0); }},   // 1 allowed, +2 in use now
        {"sidek",      [] { return (double)audioSideVoices(); }},   // the FM voices of a part the second core takes (balanced as it plays)
        {"dxvoices",   [] { return (double)audioDxVoicesActive(); }},   // the DX7 engine's voices sounding
        {"dxcap",      [] { return (double)audioDxVoiceCap(); }},       // the DX7's voices allowed now (GENE's, lowered under load)
        {"fecap1",     [] { return (double)audioFeVoiceCap(0); }},    // FM1's voices allowed now (lowered under load)
        {"fecap2",     [] { return (double)audioFeVoiceCap(1); }},
        {"arpopen", [] { return (double)simtArp(0); }},
        {"arpseq", [] { return (double)simtArp(11); }},
        {"arpmode", [] { return (double)simtArp(1); }},
        {"arpnotes", [] { return (double)simtArp(2); }},
        {"arphits", [] { return (double)simtArp(3); }},
        {"arpline", [] { return (double)simtArp(4); }},
        {"arplast", [] { return (double)simtArp(5); }},
        {"arpsnd", [] { return (double)simtArp(6); }},
        {"arprate", [] { return (double)simtArp(7); }},
        {"arpoct", [] { return (double)simtArp(8); }},
        {"arpgate", [] { return (double)simtArp(9); }},
        {"arplatch", [] { return (double)simtArp(10); }},
        {"scale",      [] { return (double)simtScale(0); }},
        {"scaleroot",  [] { return (double)simtScale(1); }},
        {"scaleopen",  [] { return (double)simtScale(2); }},
        {"heap",       [] { return (double)heap_caps_get_free_size(MALLOC_CAP_INTERNAL); }},
        {"psram",      [] { return (double)heap_caps_get_free_size(MALLOC_CAP_SPIRAM); }},
        {"heapblk",    [] { return (double)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL); }},
        {"psramblk",   [] { return (double)heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM); }},
        {"psrammin",   [] { return (double)heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM); }},
        {"cmddrops",   [] { return (double)audioCmdDrops(); }},   // engine commands a full queue dropped (proposition 13)
        {"steplate",   [] { const double v = g_seqLateMs; g_seqLateMs = 0; return v; }},   // a sequencer step's worst lateness (ms) since the last read
        {"loopworst",  [] { const double v = g_loopWorstUs / 1000.0; g_loopWorstUs = 0; return v; }},   // loop()'s longest gap (ms) since the last read
        {"heapmin",    [] { return (double)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL); }},
        {"graincap",   [] { return (double)simtGrain(2); }},   // GRANU's buffer (frames) once taken
        {"grainstate", [] { return (double)simtGrain(0); }},
        {"winstart",   [] { float s, l; simtSampleWin(&s, &l); return (double)s; }},
        {"winlen",     [] { float s, l; simtSampleWin(&s, &l); return (double)l; }},
        {"fxsel",      [] { return (double)simtFxSel(); }},       // F3 (2026-12-23): the cell picked, its page, the library's size
        {"fxpage",     [] { return (double)simtFxPage(); }},
        {"fxcount",    [] { return (double)simtFxLib(2); }},
    };
    for (auto& e : k) if (!strcasecmp(e.n, w)) { v = e.f(); return true; }
    if (!strncasecmp(w, "fxv", 3) && strlen(w) > 4) {   // fxvNAMEp: the cell's module's value p (rack.c's index) x 1000
        char nm[16]; const size_t n = strlen(w) - 4 < sizeof nm - 1 ? strlen(w) - 4 : sizeof nm - 1;
        memcpy(nm, w + 3, n); nm[n] = 0;
        const int r = simtFxVal(nm, w[strlen(w) - 1] - '0');
        if (r == -1) return false;
        v = r; return true;
    }
    if (!strncasecmp(w, "rackv", 5) && strlen(w) > 6 && isdigit((unsigned char)w[strlen(w) - 1])) {   // rackvCODEp: the last such module's value p x 1000
        char nm[8]; const size_t n = strlen(w) - 6 < sizeof nm - 1 ? strlen(w) - 6 : sizeof nm - 1;
        memcpy(nm, w + 5, n); nm[n] = 0;
        v = simtRackValGet(nm, w[strlen(w) - 1] - '0');
        return true;
    }
    return false;
}
int split(char* s, char** a, int max) {
    int n = 0;
    for (char* t = strtok(s, " \t"); t && n < max; t = strtok(nullptr, " \t")) a[n++] = t;
    return n;
}
void run(char* line) {
    char* a[8]; const int n = split(line, a, 8);
    if (!n) { reply("err empty"); return; }
    const char* c = a[0];
    auto need = [&](int k) { if (n < k) { reply("err %s needs %d argument(s)", c, k - 1); return false; } return true; };
    if (!g_session) { g_session = true; audioTestMute(true); }   // muted from the first command, whatever it is
    g_lastCmdMs = millis();
    if (!strcmp(c, "hello")) { reply("ok grvep-hwtest 1 rate %d", (int)sc::kSampleRate); return; }
    if (!strcmp(c, "end"))   { endSession(); reply("ok"); return; }
    if (!strcmp(c, "mute"))  { if (!need(2)) return; audioTestMute(!strcmp(a[1], "on")); reply("ok"); return; }
    if (!strcmp(c, "mode"))  { if (!need(2)) return; reply(simtSetMode(a[1]) ? "ok" : "err unknown mode %s", a[1]); return; }
    if (!strcmp(c, "shape")) { if (!need(2)) return; reply(simtShape(a[1]) ? "ok" : "err unknown shape %s", a[1]); return; }
    if (!strcmp(c, "bpm"))   { if (!need(2)) return; simtSetBpm(atoi(a[1])); reply("ok"); return; }
    if (!strcmp(c, "vol"))   { if (!need(2)) return; simtSetGVol((float)atof(a[1])); reply("ok"); return; }   // the master volume (1 = unity)
    if (!strcmp(c, "monoout")) { if (!need(2)) return; simtMonoOut(atoi(a[1]) ? 1 : 0, false); s_monoTouched = true; reply("ok"); return; }   // the output mono / stereo, not saved; back at "end"
    if (!strcmp(c, "rate")) { if (!need(2)) return; const int r = simtSetRate(atoi(a[1])); s_rateTouched = true; reply(r > 0 ? "ok %d" : "err", r); return; }   // ECO 16000 / 44100 live, not saved; back at "end"
    if (!strcmp(c, "ui")) {   // ui classic | game | indus | list | carousel | dungeon | platform | space | board: not saved, the owner's back at "end"
        if (!need(2)) return;
        static const char* const kUi[] = {"classic", "game", "indus", "list", "carousel", "dungeon", "platform", "space", "board"};
        int u = -1; for (int i = 0; i < 9; i++) if (!strcmp(a[1], kUi[i])) u = i;
        if (u < 0) { reply("err unknown ui %s", a[1]); return; }
        simtUiKeep(false); simtSetUi(u); reply("ok"); return;
    }
    if (!strcmp(c, "menu")) {
        if (!need(2)) return;
        if (!strcmp(a[1], "tab")) { if (!need(3)) return; simtMenuTab(atoi(a[2])); }
        else simtMenu(!strcmp(a[1], "open"));
        reply("ok"); return;
    }
    if (!strcmp(c, "key")) {
        if (!need(4)) return;
        const int r = atoi(a[1]), col = atoi(a[2]); const bool d = !strcmp(a[3], "down");
        if (r < 0 || r >= KBD_ROWS || col < 0 || col >= KBD_COLS) { reply("err no such key"); return; }
        simtKey((uint8_t)r, (uint8_t)col, d); g_held[r][col] = d;
        reply("ok"); return;
    }
    if (!strcmp(c, "pot"))   { if (!need(3)) return; simtPot((uint8_t)atoi(a[1]), (float)atof(a[2])); reply("ok"); return; }
    if (!strcmp(c, "turn"))  { if (!need(3)) return; simtTurn((uint8_t)atoi(a[1]), (float)atof(a[2])); reply("ok"); return; }
    if (!strcmp(c, "btn")) {
        if (!need(3)) return;
        const int b = atoi(a[1]);
        if (!strcmp(a[2], "down") || !strcmp(a[2], "press")) simtButton((uint8_t)b, true);
        if (!strcmp(a[2], "up") || !strcmp(a[2], "press")) simtButton((uint8_t)b, false);
        reply("ok"); return;
    }
    if (!strcmp(c, "joy"))   { if (!need(3)) return; g_testJoyOn = true; g_testJoyX = (float)atof(a[1]); g_testJoyY = (float)atof(a[2]); reply("ok"); return; }
    if (!strcmp(c, "joysw")) { if (!need(2)) return; g_testJoyOn = true; g_testJoySW = atoi(a[1]) != 0; reply("ok"); return; }
    if (!strcmp(c, "seq16"))   { simtSeq16(); reply("ok"); return; }
    if (!strcmp(c, "fxlfo")) { if (!need(2)) return; reply(simtFxLfo(a[1]) ? "ok" : "err unknown FX %s", a[1]); return; }
    if (!strcmp(c, "fx"))    { if (!need(3)) return; reply(simtFx(a[1], !strcmp(a[2], "on")) ? "ok" : "err unknown FX %s", a[1]); return; }
    if (!strcmp(c, "fxparam")) { if (!need(4)) return; reply(simtFxParam(a[1], atoi(a[2]), (float)atof(a[3])) ? "ok" : "err bad fxparam"); return; }
    if (!strcmp(c, "fm1inst"))    { if (!need(2)) return; reply(simtFm1Inst(atoi(a[1]) - 1) ? "ok" : "err fm1inst refused"); return; }
#ifdef GRVEP_HWV2
    // HWV2's own controls (2026-12-02), as the simulator's runner: hwpad R C down|up, hwfn N down|up, hwbtn PLAY|B1|B2|B3 down|up,
    // knob VOL|K1..K4|R1..R3 POS (held there until "end"), enc A|B N, encpush A|B 1|0 (hw_test.py turns "press" into down / up)
    if (!strcmp(c, "hwpad")) { if (!need(4)) return; hwv2InPad(atoi(a[1]), atoi(a[2]), !strcmp(a[3], "down")); reply("ok"); return; }
    if (!strcmp(c, "hwfn"))  { if (!need(3)) return; hwv2InFn(atoi(a[1]) - 1, !strcmp(a[2], "down")); reply("ok"); return; }
    if (!strcmp(c, "hwbtn")) {
        if (!need(3)) return;
        static const char* names[4] = {"PLAY", "B1", "B2", "B3"};
        int b = -1; for (int i = 0; i < 4; i++) if (!strcmp(a[1], names[i])) b = i;
        if (b < 0) { reply("err hwbtn PLAY|B1|B2|B3"); return; }
        hwv2InButton(b, !strcmp(a[2], "down")); reply("ok"); return;
    }
    if (!strcmp(c, "knob")) {
        if (!need(3)) return;
        static const char* names[HWV2_KNOBS] = {"VOL", "K1", "K2", "K3", "K4", "R1", "R2", "R3"};
        int k = -1; for (int i = 0; i < HWV2_KNOBS; i++) if (!strcmp(a[1], names[i])) k = i;
        if (k < 0) { reply("err knob VOL|K1..K4|R1..R3"); return; }
        hwv2TestKnob(k, (float)atof(a[2])); reply("ok"); return;
    }
    if (!strcmp(c, "enc"))     { if (!need(3)) return; hwv2InEncDetents(!strcmp(a[1], "B") ? 1 : 0, atoi(a[2])); reply("ok"); return; }
    if (!strcmp(c, "encpush")) { if (!need(3)) return; hwv2InEncPush(!strcmp(a[1], "B") ? 1 : 0, atoi(a[2]) != 0); reply("ok"); return; }
    if (!strcmp(c, "rawall")) {   // every input source, raw: the 16 mux channels, the scanner's bits, the free GPIOs' levels (the click's hunt)
        static const int kFree[] = {0, 3, 11, 12, 21, 38, 45, 46, 47, 48};
        static bool pulled = false;
        if (!pulled) { for (int g : kFree) pinMode(g, INPUT_PULLUP); pulled = true; }
        char o[200]; int n = snprintf(o, sizeof o, "mux");
        for (int ch = 0; ch < 16; ch++) n += snprintf(o + n, sizeof o - n, " %u", (unsigned)hwv2MuxRaw(ch));
        n += snprintf(o + n, sizeof o - n, " scan %06lX gpio", (unsigned long)hwv2ScannerRaw());
        for (int g : kFree) n += snprintf(o + n, sizeof o - n, " %d", digitalRead(g));
        reply("ok %s", o); return;
    }
#endif
    if (!strcmp(c, "cpu"))        { char o[400]; int idle[2]; cpuProbeTake(o, sizeof o, idle, true);
#ifdef GRVEP_HWV2
                                    uint32_t k, an, se; hwv2ScanCost(&k, &an, &se);
                                    const size_t l = strlen(o); snprintf(o + l, sizeof o - l, " | scan us/5ms: keys %u mux %u sens %u", (unsigned)k, (unsigned)an, (unsigned)se);
#endif
                                    reply("ok %s", o); return; }   // each core's tasks (%) since the last "cpu"
    if (!strcmp(c, "ondepreset")) { if (!need(2)) return; simtOndePreset(atoi(a[1])); reply("ok"); return; }   // ONDE: a preset (UI state only)
    if (!strcmp(c, "cachemode"))  { if (!need(2)) return; if (!s_cacheTouched) s_cacheWas = simtFrz(9); s_cacheTouched = true; simtFrzMode(atoi(a[1])); reply("ok"); return; }   // the tracks' cache: 0 AUTO 1 NON 2 TOUJOURS, not saved; AUTO again at "end"
    if (!strcmp(c, "crashtest"))  { reply("ok"); delay(100); crashTestAbort(); return; }   // aborts on purpose: its report at the next boot, serial only (src/crash_log.inc)
    if (!strcmp(c, "prof"))       { char o[200]; audioProfTake(o, sizeof o); reply("ok %s", o); return; }   // the render's stages, us per 64 frames
    if (!strcmp(c, "fesplit"))    { char o[48]; audioFeSplitTake(o, sizeof o); reply("ok %s", o); return; }   // FM blocks: not asked / audio2 busy / split
    if (!strcmp(c, "dualcore"))   { if (!need(2)) return; audioDualCoreSet(atoi(a[1]) != 0); reply("ok"); return; }   // the 2nd core's render on / off (to compare)
    if (!strcmp(c, "stacks"))     { char o[96]; simtStacks(o, sizeof o); reply("ok %s", o); return; }   // bytes never used since boot
    if (!strcmp(c, "mixinfo"))    { char o[96]; simtMixInfo(o, sizeof o); reply("ok %s", o); return; }   // SYNTH DRUMS SAMPLES 303 FM1 RACK: dB, M = muted
    if (!strcmp(c, "rackval"))    { if (!need(4)) return; reply(simtRackVal(a[1], atoi(a[2]), (float)atof(a[3])) ? "ok" : "err rackval refused"); return; }
    if (!strcmp(c, "hcreport"))   {   // HP's report (src/modes/hpcal.inc), one "T~" line each, then "ok": read only
        simtHpcalReport([](const char* l) { Serial.print("T~ "); Serial.println(l); });
        reply("ok"); return; }
    if (!strcmp(c, "nvsstat"))    {   // the NVS partition's entries (read only): a full NVS refuses every write silently
        nvs_stats_t st{};
        if (nvs_get_stats(NULL, &st) == ESP_OK) {
            char b[128]; snprintf(b, sizeof b, "T~ nvs: used %u free %u total %u namespaces %u",
                                  (unsigned)st.used_entries, (unsigned)st.free_entries, (unsigned)st.total_entries, (unsigned)st.namespace_count);
            Serial.println(b);
        }
        nvs_handle_t h;
        if (nvs_open("grvep", NVS_READONLY, &h) == ESP_OK) {
            size_t used = 0; nvs_get_used_entry_count(h, &used); size_t len = 0;
            const esp_err_t e = nvs_get_blob(h, "spkrep", NULL, &len);
            char b[128]; snprintf(b, sizeof b, "T~ grvep: %u entries, spkrep %s (%u bytes)", (unsigned)used, esp_err_to_name(e), (unsigned)len);
            Serial.println(b); nvs_close(h);
        }
        reply("ok"); return; }
    if (!strcmp(c, "hcset"))      { if (!need(3)) return; simtHpcalSet(atoi(a[1]), (float)atof(a[2])); reply("ok"); return; }   // HP: hcset BAND DB (-1: all), live, not saved
    if (!strcmp(c, "rackcur"))    { if (!need(3)) return; reply(simtRackCursor(atoi(a[1]), atoi(a[2])) ? "ok" : "err rackcur refused"); return; }
    if (!strcmp(c, "rackclear"))  { reply(simtRackClear() ? "ok" : "err rackclear refused"); return; }
    if (!strcmp(c, "racksrc"))    { if (!need(2)) return; reply(simtRackSource(a[1]) ? "ok" : "err racksrc refused"); return; }
    if (!strcmp(c, "racklink"))   { if (!need(4)) return; reply(simtRackLink(a[1], a[2], atoi(a[3])) ? "ok" : "err racklink refused"); return; }
    if (!strcmp(c, "rackadd"))    { if (!need(3)) return; reply(simtRackAdd(atoi(a[1]), a[2]) ? "ok" : "err rackadd refused"); return; }
    if (!strcmp(c, "rackwave"))   { if (!need(2)) return; reply(simtRackWave(atoi(a[1])) ? "ok" : "err rackwave refused"); return; }
    if (!strcmp(c, "racktype"))   { if (!need(2)) return; const int t = !strcmp(a[1], "modular") ? 0 : !strcmp(a[1], "fm") ? 1 : !strcmp(a[1], "strings") ? 2 : -1;
                                    reply(simtRackType(t) ? "ok" : "err racktype refused"); return; }
    if (!strcmp(c, "rackvoices")) { if (!need(2)) return; reply(simtRackVoices(atoi(a[1])) ? "ok" : "err rackvoices refused"); return; }
    if (!strcmp(c, "rackpreset")) { if (!need(2)) return; reply(simtRackPreset(atoi(a[1]) - 1) ? "ok" : "err rackpreset refused"); return; }
    if (!strcmp(c, "t303wave"))   { if (!need(2)) return; reply(simtT303Wave(a[1]) ? "ok" : "err unknown 303 wave"); return; }
    if (!strcmp(c, "drumstep"))   { if (!need(3)) return; simtDrumStep((uint8_t)atoi(a[1]), (uint8_t)atoi(a[2])); reply("ok"); return; }
    if (!strcmp(c, "slicer"))     { if (!need(2)) return; char p[128]; snprintf(p, sizeof p, "%s", a[1]); for (char* q = p; *q; q++) if (*q == '|') *q = ' '; simtSlicerLoad(p); reply("ok"); return; }
    if (!strcmp(c, "stonefile"))  { if (!need(2)) return; char p[128]; snprintf(p, sizeof p, "%s", a[1]); for (char* q = p; *q; q++) if (*q == '|') *q = ' '; simtStoneLoad(p); reply("ok"); return; }
    if (!strcmp(c, "stoneenc"))   { if (!need(3)) return; simtStoneEnc(a[1][0] == 'B', atoi(a[2])); reply("ok"); return; }
    if (!strcmp(c, "mediadir"))   { if (!need(2)) return; char p[128]; snprintf(p, sizeof p, "%s", a[1]); for (char* q = p; *q; q++) if (*q == '|') *q = ' '; simtMediaDir(p); reply("ok"); return; }
    if (!strcmp(c, "djdir"))      { if (!need(2)) return; char p[128]; snprintf(p, sizeof p, "%s", a[1]); for (char* q = p; *q; q++) if (*q == '|') *q = ' '; simtDjDir(p); reply("ok"); return; }
    if (!strcmp(c, "micdir"))     { if (!need(2)) return; char p[128]; snprintf(p, sizeof p, "%s", a[1]); for (char* q = p; *q; q++) if (*q == '|') *q = ' '; simtMicDir(p); reply("ok"); return; }   // SAMPL: the folder its files open in
    if (!strcmp(c, "dj"))         { if (!need(3)) return; if (simtDjAct(a[1], atoi(a[2]), n > 3 ? atoi(a[3]) : 0)) reply("ok"); else reply("err dj ACTION"); return; }
    if (!strcmp(c, "sdcd"))       { if (!need(2)) return; simtSdCd(a[1]); reply("ok"); return; }
    if (!strcmp(c, "midi"))       { if (!need(4)) return; simtMidi((uint8_t)strtol(a[1], nullptr, 0), (uint8_t)strtol(a[2], nullptr, 0), (uint8_t)strtol(a[3], nullptr, 0)); reply("ok"); return; }
    if (!strcmp(c, "keynote"))    { if (!need(3)) return; reply("ok %d", simtKeyNote((uint8_t)atoi(a[1]), (uint8_t)atoi(a[2]))); return; }
#ifdef GRVEP_HWV2
    if (!strcmp(c, "padleds"))    { char b[160]; simtPadLeds(b, sizeof b); reply("ok %s", b); return; }
#endif
    if (!strcmp(c, "keyled"))     { if (!need(3)) return; reply("ok %lu", (unsigned long)(simtKeyLed((uint8_t)atoi(a[1]), (uint8_t)atoi(a[2])) & 0xFFFFFF)); return; }
    if (!strcmp(c, "serumpreset")) { if (!need(2)) return; simtSerumPreset(atoi(a[1])); reply("ok"); return; }   // SERUM: a preset (UI state only)
    if (!strcmp(c, "drumsmodel")) { if (!need(2)) return; simtDrums2Model(atoi(a[1]), n > 2 ? atoi(a[2]) : -1); reply("ok"); return; }   // DRUMS: the picked drum's model
    if (!strcmp(c, "drumsfile"))  { if (!need(2)) return; char p[128]; snprintf(p, sizeof p, "%s", a[1]); for (char* q = p; *q; q++) if (*q == '|') *q = ' ';
                                    reply(simtDrums2Sample(p) ? "ok" : "err drumsfile refused"); return; }   // a fixed file on it (SAMPLE), read only
    if (!strcmp(c, "sdprobe"))    { if (!need(2)) return; char p[160]; snprintf(p, sizeof p, "/%s", a[1]); reply("ok %.4f", simtAudioSeconds(p)); return; }
    if (!strcmp(c, "fsize")) {   // fsize PATH (spaces as '|'): a file's size in bytes, -1: none (read only)
        if (!need(2)) return;
        for (char* q = a[1]; *q; q++) if (*q == '|') *q = ' ';
        File f = SD.open(a[1]);
        if (!f) { reply("ok -1"); return; }
        reply("ok %lu", (unsigned long)f.size()); f.close(); return;
    }
    if (!strcmp(c, "sdcat")) {   // sdcat PATH (spaces as '|'): a text file's lines (8 KB at most), one answer line each, then "ok N" (read only)
        if (!need(2)) return;
        for (char* q = a[1]; *q; q++) if (*q == '|') *q = ' ';
        File f = SD.open(a[1]);
        if (!f || f.isDirectory()) { reply("err cannot open %s", a[1]); return; }
        int n = 0; size_t got = 0; char line[200]; int k = 0;
        while (f.available() && got < 8192) {
            const int ch = f.read(); got++;
            if (ch == '\n' || k == (int)sizeof line - 1) { line[k] = 0; Serial.print("T~ "); Serial.println(line); k = 0; n++; if ((n & 15) == 15) delay(1); }
            else if (ch != '\r') line[k++] = (char)ch;
        }
        if (k) { line[k] = 0; Serial.print("T~ "); Serial.println(line); n++; }
        f.close();
        reply("ok %d", n); return;
    }
    if (!strcmp(c, "sdfree")) {   // the card's size and use (MB), read only
        reply("ok %llu/%llu", (unsigned long long)(SD.usedBytes() >> 20), (unsigned long long)(SD.totalBytes() >> 20)); return;
    }
    if (!strcmp(c, "ls")) {   // ls PATH (spaces as '|'): the folder's entries, one answer line each, then "ok N"
        if (!need(2)) return;
        for (char* q = a[1]; *q; q++) if (*q == '|') *q = ' ';
        File d = SD.open(a[1]);
        if (!d || !d.isDirectory()) { reply("err cannot open %s", a[1]); return; }
        int k = 0; bool isDir = false;
        for (String f = d.getNextFileName(&isDir); f.length(); f = d.getNextFileName(&isDir), k++) {
            if (k < 200) { Serial.print("T~ "); Serial.print(isDir ? "D " : "F "); Serial.println(f.substring(f.lastIndexOf('/') + 1)); }
            if ((k & 31) == 31) delay(1);
        }
        d.close();
        reply("ok %d", k); return;
    }
    // Writing the card (2026-12-01, the owner: "c'est à toi de te débrouiller pour accéder à la carte SD et bien configurer les fichiers"):
    // tools/sd_push.py sends a folder. Only these verbs write; no test script uses them (a test never writes the owner's card).
    if (!strcmp(c, "sdmkdir")) { if (!need(2)) return; SD.mkdir(a[1]); reply(SD.exists(a[1]) ? "ok" : "err mkdir %s", a[1]); return; }
    if (!strcmp(c, "sdrm")) {   // sdrm PATH: one file removed (never a folder)
        if (!need(2)) return;
        File f = SD.open(a[1], FILE_READ);
        if (!f) { reply("err no %s", a[1]); return; }
        const bool dir = f.isDirectory(); f.close();
        if (dir) { reply("err %s is a folder", a[1]); return; }
        reply(SD.remove(a[1]) && !SD.exists(a[1]) ? "ok" : "err remove %s", a[1]); return;
    }
    if (!strcmp(c, "sdsize"))  { if (!need(2)) return; File f = SD.open(a[1], FILE_READ); if (!f) { reply("ok -1"); return; } const long z = (long)f.size(); f.close(); reply("ok %ld", z); return; }
    if (!strcmp(c, "sdput")) {   // sdput PATH OFFSET HEX: OFFSET 0 (re)creates the file, else appends where it ends (OFFSET = its size)
        if (!need(4)) return;
        const long off = atol(a[2]);
        File f = SD.open(a[1], off == 0 ? FILE_WRITE : FILE_APPEND);
        if (!f) { reply("err cannot open %s", a[1]); return; }
        if (off != (long)f.size()) { const long z = (long)f.size(); f.close(); reply("err %s is %ld bytes, not %ld", a[1], z, off); return; }
        uint8_t b[300]; int n = 0;
        for (const char* h = a[3]; h[0] && h[1] && n < (int)sizeof b; h += 2) { char t[3] = {h[0], h[1], 0}; b[n++] = (uint8_t)strtoul(t, nullptr, 16); }
        const int w = (int)f.write(b, (size_t)n);
        const long z = (long)f.size();
        f.close();
        reply(w == n ? "ok %ld" : "err wrote %d of %d", w == n ? z : (long)w, n); return;
    }
    if (!strcmp(c, "pulses")) {   // pulses PIN: the first 40 intervals between its edges (us), the level after each: a signal's timing
        if (!need(2)) return;
        const int pin = atoi(a[1]);
        static volatile uint32_t ts[41]; static volatile uint8_t lv[41]; static volatile int nts; static int sp;
        nts = 0; sp = pin;
        pinMode(pin, INPUT_PULLUP);
        attachInterrupt(digitalPinToInterrupt(pin), [] { if (nts < 41) { ts[nts] = micros(); lv[nts] = digitalRead(sp); nts++; } }, CHANGE);
        const uint32_t t0 = millis();
        while (nts < 41 && millis() - t0 < 5000) delay(5);
        detachInterrupt(digitalPinToInterrupt(pin)); pinMode(pin, INPUT);
        char out[400]; int o = snprintf(out, sizeof out, "%d edges:", nts);
        for (int i = 1; i < nts && o < (int)sizeof out - 12; i++) o += snprintf(out + o, sizeof out - o, " %lu%c", (unsigned long)(ts[i] - ts[i - 1]), lv[i] ? 'H' : 'L');
        reply("ok %s", out);
        return;
    }
    if (!strcmp(c, "midisniff")) {   // midisniff PIN MS INV: PIN read as a UART at 31250 baud (INV 1: inverted) for MS ms; the reply: the bytes
        if (!need(4)) return;       // received (their count, then the first 48 in hex)
        const int pin = atoi(a[1]); const uint32_t ms = (uint32_t)atoi(a[2]); const bool inv = atoi(a[3]) != 0;
        Serial1.begin(31250, SERIAL_8N1, pin, -1, inv);
        uint8_t got[48]; uint32_t n = 0; uint32_t hist[256]; memset(hist, 0, sizeof hist);
        const uint32_t t0 = millis();
        while (millis() - t0 < ms) {
            while (Serial1.available()) { const int b = Serial1.read(); if (n < sizeof got) got[n] = (uint8_t)b; n++; hist[b & 255]++; }
            delay(2);
        }
        Serial1.end();
        pinMode(pin, INPUT);
        midiDinBegin();   // (the jack's UART back)
        char out[480]; int o = snprintf(out, sizeof out, "%lu:", (unsigned long)n);
        (void)got;
        o += snprintf(out + o, sizeof out - o, " counts:");
        for (int v = 0; v < 256 && o < (int)sizeof out - 12; v++) if (hist[v]) o += snprintf(out + o, sizeof out - o, " %02X=%lu", v, (unsigned long)hist[v]);
        reply("ok %s", out);
        return;
    }
    if (!strcmp(c, "midiprobe")) {   // midiprobe MS: which free GPIO HWV2's MIDI IN jack reaches (2026-12-03: the pin is in neither our code nor
        // the friend's): the free pins as inputs (pulled up), their edges counted for MS ms while an instrument plays notes into the jack;
        // the reply: each pin's level at rest and its edges ("pin:level/edges"). A MIDI line rests high and toggles at 31250 baud.
        if (!need(2)) return;
        static const int kPins[] = {0, 3, 11, 12, 21, 38, 45, 46, 47, 48};
        static volatile uint32_t edges[sizeof kPins / sizeof kPins[0]];
        const int n = (int)(sizeof kPins / sizeof kPins[0]);
        int lvl[sizeof kPins / sizeof kPins[0]];
        for (int i = 0; i < n; i++) { edges[i] = 0; pinMode(kPins[i], INPUT_PULLUP); }
        delay(5);
        for (int i = 0; i < n; i++) lvl[i] = digitalRead(kPins[i]);
        for (int i = 0; i < n; i++)
            attachInterruptArg(digitalPinToInterrupt(kPins[i]), [](void* arg) { edges[(int)(intptr_t)arg]++; }, (void*)(intptr_t)i, CHANGE);
        const uint32_t ms = (uint32_t)atoi(a[1]);
        const uint32_t t0 = millis();
        while (millis() - t0 < ms) delay(10);
        for (int i = 0; i < n; i++) { detachInterrupt(digitalPinToInterrupt(kPins[i])); pinMode(kPins[i], INPUT); }
        char out[200]; int o = 0;
        for (int i = 0; i < n && o < (int)sizeof out - 20; i++) o += snprintf(out + o, sizeof out - o, "%d:%d/%lu ", kPins[i], lvl[i], (unsigned long)edges[i]);
        midiDinBegin();   // (the jack's UART back)
        reply("ok %s", out);
        return;
    }
    if (!strcmp(c, "sdremount")) {   // sdremount KHZ [1]: the card mounted again at KHZ (1: one data line), the streams' files closed first
        if (!need(2)) return;
#if defined(GRVEP_HWV2)
        audioSSCloseFiles();
        SD_MMC.end();
        const bool ok = SD_MMC.begin("/sd", n > 2 && atoi(a[2]) == 1, false, atoi(a[1]), 14);
        reply(ok ? "ok 1" : "ok 0");
#else
        reply("err HWV2 only");
#endif
        return;
    }
#if defined(GRVEP_HWV2)
    if (!strcmp(c, "sdstatus"))  { reply("ok %ld", grvSdStatus()); return; }   // the card's R1 status (CMD13), negative: the command failed
    if (!strcmp(c, "sdfatscan")) { char o[220]; grvSdFatScan(o, sizeof o); reply("ok %s", o); return; }
    if (!strcmp(c, "sdstable"))  { if (!need(3)) return; char o[160]; grvSdStable((uint32_t)atol(a[1]), atoi(a[2]), o, sizeof o); reply("ok %s", o); return; }
    if (!strcmp(c, "sdfat"))     { char o[200]; grvSdFatDiag(o, sizeof o); reply("ok %s", o); return; }
    if (!strcmp(c, "sdpullup"))  { grvSdPullups(); reply("ok"); return; }
    if (!strcmp(c, "sdrewrite")) {   // sdrewrite N: sector N (or, negative, N from the card's end) read and written back unchanged: the driver's error
        if (!need(2)) return;
        long k = atol(a[1]); uint32_t sec = k >= 0 ? (uint32_t)k : grvSdCardSectors() + k;
        reply("ok %ld", grvSdRewrite(sec)); return;
    }
#endif
    if (!strcmp(c, "sdwbench")) {   // sdwbench: 256 KB written in 4 KB chunks to /grvsmp/wtest.bin (removed after): POSIX from internal RAM,
        // POSIX from PSRAM, Arduino File from PSRAM; us per 4 KB and the first failure (block, errno). The card's cache folder only.
        uint8_t* bi = (uint8_t*)heap_caps_aligned_alloc(64, 4096, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
        uint8_t* bp = (uint8_t*)heap_caps_aligned_alloc(64, 4096, MALLOC_CAP_SPIRAM);
        if (!bi || !bp) { heap_caps_free(bi); heap_caps_free(bp); reply("err no memory"); return; }
        memset(bi, 0x55, 4096); memset(bp, 0x55, 4096);
        uint32_t us[3] = {}; int failBlk[3] = {-1, -1, -1}, failErr[3] = {};
        for (int m = 0; m < 3; m++) {
            SD.remove("/grvsmp/wtest.bin");
            const uint32_t t0 = micros();
            if (m < 2) {
                int fd = open("/sd/grvsmp/wtest.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0) { failBlk[m] = -2; failErr[m] = errno; continue; }
                for (int k = 0; k < 64; k++) { errno = 0; if (write(fd, m ? bp : bi, 4096) != 4096) { failBlk[m] = k; failErr[m] = errno; break; } }
                fsync(fd); close(fd);
            } else {
                File f = SD.open("/grvsmp/wtest.bin", "w+b");
                if (!f) { failBlk[m] = -2; failErr[m] = errno; continue; }
                for (int k = 0; k < 64; k++) { errno = 0; if (f.write(bp, 4096) != 4096) { failBlk[m] = k; failErr[m] = errno; break; } }
                f.close();
            }
            us[m] = (micros() - t0) / 64;
        }
        SD.remove("/grvsmp/wtest.bin");
        heap_caps_free(bi); heap_caps_free(bp);
        reply("ok int=%lu psram=%lu file=%lu fail=%d/%d,%d/%d,%d/%d", (unsigned long)us[0], (unsigned long)us[1], (unsigned long)us[2],
              failBlk[0], failErr[0], failBlk[1], failErr[1], failBlk[2], failErr[2]);
        return;
    }
    if (!strcmp(c, "sdfd")) {   // sdfd 0|1: the streams' card reads by POSIX read() through an internal buffer (1) or Arduino File (0)
        if (!need(2)) return;
#ifdef GRVEP_HWV2
        g_sdFdReads = atoi(a[1]) != 0;
#endif
        reply("ok"); return;
    }
    if (!strcmp(c, "sdbench2")) {   // sdbench2 PATH: POSIX read() (no stdio buffer) of 4 / 16 / 32 KB into internal DMA RAM and into PSRAM,
        if (!need(2)) return;        // us per 4 KB; then stdio unbuffered 16 KB into PSRAM (proposition 21)
        for (char* q = a[1]; *q; q++) if (*q == '|') *q = ' ';
        char full[160]; snprintf(full, sizeof full, "/sd%s", a[1]);
        uint8_t* bi = (uint8_t*)heap_caps_aligned_alloc(64, 16384, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
        uint8_t* bp = (uint8_t*)heap_caps_aligned_alloc(64, 16384, MALLOC_CAP_SPIRAM);
        if (!bi || !bp) { heap_caps_free(bi); heap_caps_free(bp); reply("err no memory %d %d", bi != nullptr, bp != nullptr); return; }
        static const int sz[3] = {4096, 8192, 16384};
        uint32_t r[2][3] = {};
        for (int m = 0; m < 2; m++) for (int z = 0; z < 3; z++) {
            int fd = open(full, O_RDONLY);
            if (fd < 0) { heap_caps_free(bi); heap_caps_free(bp); reply("err cannot open %s", full); return; }
            const uint32_t t0 = micros();
            const int n = 131072 / sz[z];   // 128 KB a case
            for (int k = 0; k < n; k++) { lseek(fd, 65536 + (off_t)k * sz[z] + (off_t)z * 262144 + (off_t)m * 1048576, SEEK_SET); read(fd, m ? bp : bi, sz[z]); }
            r[m][z] = (micros() - t0) / 32;   // us per 4 KB
            close(fd);
        }
        uint32_t st = 0;
        if (FILE* f = fopen(full, "rb")) {
            setvbuf(f, nullptr, _IONBF, 0);
            const uint32_t t0 = micros();
            for (int k = 0; k < 8; k++) { fseek(f, 2097152 + k * 16384, SEEK_SET); fread(bp, 1, 16384, f); }
            st = (micros() - t0) / 32;
            fclose(f);
        }
        heap_caps_free(bi); heap_caps_free(bp);
        reply("ok int4=%lu int8=%lu int16=%lu ps4=%lu ps8=%lu ps16=%lu stdio16ps=%lu", (unsigned long)r[0][0], (unsigned long)r[0][1],
              (unsigned long)r[0][2], (unsigned long)r[1][0], (unsigned long)r[1][1], (unsigned long)r[1][2], (unsigned long)st);
        return;
    }
    if (!strcmp(c, "sdbench")) {   // sdbench PATH: a card read's cost, 16 x 4 KB sequential (us a read): into internal RAM,
        if (!need(2)) return;       // into PSRAM, with a 512-byte stdio buffer; then 16 random reads (a seek each)
        for (char* q = a[1]; *q; q++) if (*q == '|') *q = ' ';
        uint8_t* bi = (uint8_t*)heap_caps_malloc(4096, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
        uint8_t* bp = (uint8_t*)heap_caps_malloc(4096, MALLOC_CAP_SPIRAM);
        if (!bi || !bp) { free(bi); free(bp); reply("err no memory"); return; }
        uint32_t r[4] = {};
        for (int pass = 0; pass < 4; pass++) {
            File f = SD.open(a[1], FILE_READ);
            if (!f) { free(bi); free(bp); reply("err cannot open %s", a[1]); return; }
            const uint32_t nb = (uint32_t)f.size() / 4096;
            if (nb < 20) { f.close(); free(bi); free(bp); reply("err file too short"); return; }
            if (pass == 2) f.setBufferSize(512);
            const uint32_t t0 = micros();
            for (uint32_t k = 0; k < 16; k++) {
                const uint32_t blk = pass == 3 ? 1 + (esp_random() % (nb - 1)) : 1 + k;
                f.seek(blk * 4096);
                f.read(pass == 0 ? bi : bp, 4096);
            }
            r[pass] = (micros() - t0) / 16;
            f.close();
        }
        uint32_t big = 0;   // 16 KB a read (buffer 512): what a bigger read gains, us per 4 KB
        if (uint8_t* b16 = (uint8_t*)heap_caps_malloc(16384, MALLOC_CAP_SPIRAM)) {
            File f = SD.open(a[1], FILE_READ);
            if (f) {
                f.setBufferSize(512);
                const uint32_t t0 = micros();
                for (uint32_t k = 0; k < 4; k++) { f.seek((1 + 4 * k) * 4096); f.read(b16, 16384); }
                big = (micros() - t0) / 16;
                f.close();
            }
            free(b16);
        }
        uint32_t raw = 0;   // the driver's floor: 8 raw sectors (single-sector reads, no FatFs), a 4 KB read's worth
        {
            const uint32_t t0 = micros();
            for (int k = 0; k < 16 * 8; k++) SD.readRAW(bi, 65536u + (uint32_t)k);
            raw = (micros() - t0) / 16;
        }
        free(bi); free(bp);
        reply("ok int=%lu psram=%lu buf512=%lu random=%lu big16=%lu raw8=%lu", (unsigned long)r[0], (unsigned long)r[1],
              (unsigned long)r[2], (unsigned long)r[3], (unsigned long)big, (unsigned long)raw);
        return;
    }
    if (!strcmp(c, "measure"))    { audioTestMeasure(); g_urBase = audioSmpUnderruns(); g_rdBase = audioSmpReads(); g_loopGapMs = 0; uint32_t mx; audioSmpReadCost(&g_rcN, &g_rcUs, &mx, true); reply("ok"); return; }
    if (!strcmp(c, "get")) {
        if (!need(2)) return;
        if (!strcmp(a[1], "mode")) { reply("ok %s", simtModeName()); return; }
        if (!strcmp(a[1], "fxorder")) { char o[128]; simtFxOrder(o, sizeof o); reply("ok %s", o[0] ? o : "-"); return; }
        if (!strcmp(a[1], "audio")) {   // the window's sums: hw_test.py computes rms, bright, hz as the runner does
            AudioTestStats s; audioTestStatsGet(&s);
            reply("ok %lld %lld %ld %ld %lu %lu %lu %lu", (long long)s.sumSq, (long long)s.diffSq, (long)s.peak, (long)s.jump,
                  (unsigned long)s.clips, (unsigned long)s.upCross, (unsigned long)s.count, (unsigned long)s.fine);
            return;
        }
        double v;
        if (metric(a[1], v)) reply("ok %.6g", v); else reply("err unknown metric %s", a[1]);
        return;
    }
    if (!strcmp(c, "oled")) {   // the screen redrawn, its buffer in hex (u8g2's tiles: 8 rows a byte, as oledPbm())
        simtRedraw();
        const uint8_t* b = oled.getBufferPtr();
        const int bytes = oled.getBufferTileWidth() * 8 * oled.getBufferTileHeight();
        Serial.printf("T< %sok %d ", g_id, oled.getBufferTileWidth());
        static const char hx[] = "0123456789abcdef";
        char chunk[129]; int k = 0;
        for (int i = 0; i < bytes; i++) {
            chunk[k++] = hx[b[i] >> 4]; chunk[k++] = hx[b[i] & 15];
            if (k == 128) { chunk[k] = 0; Serial.print(chunk); k = 0; }
        }
        chunk[k] = 0; Serial.println(chunk);
        return;
    }
    reply("err unknown command %s", c);
}
}  // namespace
bool hwTestSession() { return g_session; }   // (tracks.inc: nothing of the owner's written during a test)

// Each loop() pass: the port's pending characters, one command a line (only the lines starting with "T> ").
void hwTestPoll() {
    const uint32_t now = millis();
    if (g_loopLastMs && now - g_loopLastMs > g_loopGapMs) g_loopGapMs = now - g_loopLastMs;
    g_loopLastMs = now;
    while (Serial.available() > 0) {
        const int ch = Serial.read();
        if (ch < 0) break;
        if (ch == '\r') continue;
        if (ch != '\n') { if (g_len < sizeof g_line - 1) g_line[g_len++] = (char)ch; continue; }
        g_line[g_len] = 0;
        const bool cmd = g_len >= 3 && g_line[0] == 'T' && g_line[1] == '>' && g_line[2] == ' ';
        g_len = 0;
        if (!cmd) continue;
        char* t = g_line + 3;
        g_id[0] = 0;
        if (*t == '#') {   // "#N verb ...": the answer starts with "#N "
            char* sp = strchr(t, ' ');
            if (sp && sp - t < (int)sizeof g_id - 1) { memcpy(g_id, t, sp - t + 1); g_id[sp - t + 1] = 0; t = sp + 1; }
        }
        run(t);
    }
    if (g_session && millis() - g_lastCmdMs > kIdleEndMs) endSession();   // the computer went away: the board sounds again
}
#endif

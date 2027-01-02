// Headless test runner: grvep_sim --test script.txt
//
// Runs the real firmware code (setup()/loop()) with no window and no sound card, on a
// virtual clock, and renders the audio itself through audioEngineRenderBlock() — the
// exact function the audio output (audio_out_miniaudio.c / audio_out_esp32.cpp) calls
// for every block it plays. Each script line is one command; see tests/sim/README.md.
//
// Exit code: 0 = every expect passed, 1 = at least one failed, 2 = script error.

#include "../src/midi_usb.h"
#include "Arduino.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include <chrono>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
static int simMkdir(const char* p, int) { return _mkdir(p); }   // (Windows: no mode)
#else
static int simMkdir(const char* p, int m) { return mkdir(p, (mode_t)m); }
#endif
#include "hal/U8g2lib.h"
#include "keyboard.h"
#include "Leds.h"
#ifdef GRVEP_HWV2
#include "board_hwv2.h"
#include "grv_color.h"
#endif

#include "engine/dsp/config.h"   // kSampleRate
using sc::kSampleRate;
extern "C" void audioEngineRenderBlock(int16_t *stereo, int frames);
void audioHeapReport();
uint32_t audioSmpUnderruns();
uint32_t audioSmpConversions();
uint32_t audioSmpRetries();
int simtOnde(int what); void simtOndePreset(int i); void simtOndeSet(int p, float v); int simtJam(int what); int simtTracks(int what); namespace ondeseq { uint32_t simtRackSeq(int what); }   // ONDE, JAM (2026-12-31)
uint32_t simtFrz(int what); void simtFrzMode(int m);   // src/freeze_ui.inc
int audioFeVoiceCap(int part);
int audioDxVoicesActive(); int audioDxVoiceCap();   // the DX7 engine (audio_engine.cpp)
int audioMetalSounding(); int metalCap();
void audioFeGovernTestLoad(int pm);
bool audioSideActive();
void audioDualCoreSet(bool on);
uint32_t audioSmpReads();
static uint32_t g_rdBase = 0;
int audioKeysWithHeads(uint8_t from, uint8_t n);
#include "hal/SD.h"
void audioArenaTestHold(size_t bytes);
size_t audioArenaLargestFree();

void setup();
void loop();
extern bool g_simOfflineAudio;
extern float g_simJoyX, g_simJoyY;
extern bool g_simJoySW;
extern CRGB g_simLeds[NUM_LEDS];   // (the chain as the firmware coded it: film)
#ifdef GRVEP_HWV2
extern int g_simTestPeak;          // (the VU meter: sim_hwv2.cpp's audio_out_peak(), fed by step())
#endif
extern U8G2_SH1107_128X128_F_HW_I2C oled;

bool        simtSetMode(const char* name);
const char* simtModeName();
void        simtKey(uint8_t row, uint8_t col, bool down);
void        simtPot(uint8_t pot, float value);
void        simtButton(uint8_t btn, bool down);
bool        simtFx(const char* name, bool on);
bool        simtFxParam(const char* name, int p, float v);
int         simtFxVal(const char* name, int p);
int         simtFxSel();
int simtFxPage();
void        simtFxOrder(char* out, size_t cap);
bool        simtShape(const char* name);
int         simtShapeCount();
const char* simtShapeName(int s);
void        simtSetBpm(int b);
int         simtKeyNote(uint8_t row, uint8_t col);
bool        simtT303Wave(const char* name);
int         simtOverlay();
int         simtMenuOpen();
void        simtRelistSd();
void        simtSdCd(const char* path);
void        simtTurn(uint8_t pot, float turns);
void        simtSampleWin(float* startSec, float* lenSec);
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
float simtRackValGet(const char *code, int idx);
int  simtXfList(const char* dir); bool simtXfPut(const char* path, int bytes); int simtXfGet(const char* path);
void simtXfDemo(); bool simtXfRm(const char* path); bool simtXfMk(const char* path); bool simtXfPathOk(const char* p); int simtXf(int k);
static int g_xfGot = 0;
int         simtRackInfo(int k);
int         simtBeatMenu(int what);   // src/beat_menu.inc
bool        simtRackSource(const char *code);
bool        simtRackClear();
bool        simtRackCursor(int row, int col);
int         simtExpSel(int g);
bool        simtRackLink(const char *from, const char *to, int param);
int         simtFiltType();
uint32_t    simtSeqLong(int k);
int32_t     simtHpcal(int k);   // MODE_HPCAL (src/modes/hpcal.inc)
void        simtHpcalSet(int band, float db);
bool        simtHpcalReport(void (*line)(const char*));
int         simtScale(int what);   // src/scale_menu.inc
int         simtPotPopup();      // src/main.cpp: the K1-K4 popup shown
extern int g_resetCount; extern bool g_resetNoExec;   // src/main.cpp: MENU_RESET
void        simtMicArm();        // src/modes/micro.inc: F2's old job (the input's REC mode)
void        simtMicMon();        // F1's old job (the monitor)
int         simtArp(int what);   // src/arp_menu.inc: the arpeggiator
int         simtChord(int what, int r, int c);   // src/scale_menu.inc: GAMME's chords
int         simtPadNote(int r, int c);
uint32_t    simtSiren(int k);
uint32_t    simtDrums2(int k);
namespace dx2 { uint32_t simtDrums2(int k); }   // DRUMS2 (2026-12-22)
int         audioAcouSounding();
int         audioAcouCap();
int         audioSerumCap();
uint32_t    simtGestSong(int k);
void        simtDrums2Model(int m, int drum);
bool        simtDrums2Sample(const char* path);
uint32_t    simtPoly(int k);
uint32_t    simtMpc(int k);
uint32_t    simtResetAsk();
int         audioFeKnobValue(int k, int part);
int         simtGene(int k);
uint32_t    simtLoop(int k);
int         simtDuo(int k);
int         simtLines(int k);
int         simtDj(int k);
int32_t     simtSlicer(int k);
void        simtSlicerLoad(const char* path);
void        simtSlicerEnc(int n);
void        simtSlicerPush();
int32_t     simtGrain(int k);
void        simtGrainLoad(const char* path);
void        simtGrainPush();
void        simtGrainOpt(int line, int d);
int         simtZoom(int k);
void        simtStoneLoad(const char* path);
void        simtStoneEnc(int e, int n);
void        simtDjDir(const char* p);
void        simtMicDir(const char* p);
void        simtMicNr(int pct);
int         simtInRec(int k);
int         simtIrLoaded();
void        simtRecLine(bool on);
bool        simtDjAct(const char* act, int d, int arg);
int         simtSdPathLen();
uint32_t    simtParam(int k);
void        simtRecFmt(int ch, int hz);
void        simtMonoOut(int on, bool save);
void        audioProfTake(char* o, int n);   // src/audio_engine.cpp
void        simtSettingsReload();
void        simtSetUi(int ui);
int         simtSetRate(int sr);
int         audioSampleRate();
void        simtSetTheme(const char* name);
long        simtThemeSprites();
uint32_t    simtClearAsk();
double      simtDrumJoy(int k);
int         audioPunchMode();
float       audioPunchRate();
uint32_t    audioPunchLoopFrames();
bool        simtFm1Inst(int i);
void        simtMenu(bool open);
void        simtMenuTab(int tab);
void        simtRedraw();
void        simtMidi(uint8_t status, uint8_t d1, uint8_t d2);
float       simtBpm();
float       simtPotValue(uint8_t pot);
int         simtMicro(int k);
#ifdef GRVEP_HWV2
int         simtHwCaught(int k);
int         simtHwTarget(int k);
float       simtHwFx(int fx, int p);
float       simtGVol();
void        simtSetGVol(float v);
int         simtOctave();
#endif
uint32_t    simtFxRandHits();
int         simtFxGrid(int cell);
int         simtFxLib(int k);
int         simtPlaying();
uint32_t    simtSeqSteps();
uint32_t    simtDrumPat();
uint32_t    simtDjvuRepeat();
int32_t     simtDrumStep0(int f);
double      simtDrumPad(int f);
int         audioKeysWhole(uint8_t from, uint8_t n);
float       simtAudioSeconds(const char* path);
int         simtRackNodes();
uint32_t    simtKeyLed(uint8_t r, uint8_t c);
int         simtRackEdges();
int         simtRackTgt();
int         simtRackSel();
int         simtRackPage();
uint32_t    simtRackSeq(int what);
namespace serseq { uint32_t simtRackSeq(int what); }   // SERUM's sequencer (rack_seq.inc again)
int         simtSerum(int what);
void        simtSerumPreset(int i);
extern uint32_t g_simMidiClockOut;
extern int      g_simMidiMMC;
extern uint32_t g_simMidiNotesOut;
static uint32_t g_notesOutBase = 0;
static uint32_t g_clkOutBase = 0;

void audioSetOutBoostDb(float db);
void audioOutEqTestOff(bool off);   // audio_engine.cpp: the outputs' EQ out of the way (the runner, "outeq")   // audio_engine.cpp: the digital gain before the limiter (HWV2 board: +10 dB)
uint32_t simtAuto(int what);
void simtSeq16();
int simtSeqLen();
bool simtFxLfo(const char* name);
uint32_t simtFxLfoParam();
uint32_t simtDelayType();
uint32_t simtNoise(int k);
uint32_t simtPhoto(int k);
void simtMediaDir(const char* path);
extern float g_testBattV;   // main.cpp: the tests' battery (V; 0 the real reading)
extern "C" const char* fe_inst_name(int i);   // felucca_host.c (an FM1 bank instrument's name; "" past the bank)
void audioTestReadFail(int n, int skip);
void audioTestLoadFail(int n);   // (audio_engine.cpp: the next N sample loads fail)
#ifdef GRVEP_HWV2
extern int g_simPgaDb;   // (src/hwv2/codec_es8388.cpp: the simulated PGA)
#else
static const int g_simPgaDb = 24;
#endif
namespace {

constexpr int kFrames = 128;      // per rendered block (the period the output asks for)
constexpr int kChans  = 2;

// Measurement window (reset by "measure"), over the left channel.
struct Stats {
    double   sumSq = 0, diffSq = 0;
    double   sumSqR = 0, sideSq = 0;  // the right channel, and L - R (2026-12-27, PARAM's CANAUX AUDIO: rmsr, side)
    double   prevD = 0, jump = 0;    // the largest |second difference|: a sudden break in the wave (a click)
    int32_t  peak = 0;
    long     clips = 0, count = 0, upCross = 0;
    long     fine = 0;                // samples whose low 8 bits are not zero (the punch crusher's 8 bits: 0)
    int16_t  prev = 0;
    bool     armed = false;          // zero-crossing counter with hysteresis (ignores tiny noise around 0)
} g_win;

uint32_t g_urBase = 0;       // the sampler's underruns at "measure"
static double g_probeSec = -1.0;   // sdprobe's last length (s), the metric probesec
// wavread PATH (2026-12-25): a WAV of the card read back: wavch, wavrate, wavframes, wavbits, wavhzl / wavhzr (each side's pitch from its
// zero crossings over the middle half), wavrmsl / wavrmsr, wavok (its header right for its size)
static double g_wrCh = 0, g_wrRate = 0, g_wrFrames = 0, g_wrBits = 0, g_wrHz[2] = {}, g_wrRms[2] = {}, g_wrOk = 0;
static double g_wrSeam = 0, g_wrStep = 0, g_wrEdge = 0;
double   g_simLoad = 0.0;     // the render's cost on this PC, a share of the block (the `load` metric)
double   g_renderNs = 0;      // real time spent rendering + running loop()
bool     g_realtime = false;  // "realtime on": pace rendering to the wall clock (SD streaming tests)
std::chrono::steady_clock::time_point g_rtStart;
double   g_rtAudioSec = 0;
double   g_audioSec = 0;      // audio rendered
FILE    *g_wav = nullptr;
uint32_t g_wavFrames = 0;
int      g_pass = 0, g_fail = 0;

void wavHeader(FILE* f, uint32_t frames) {
    uint32_t dataBytes = frames * kChans * 2, rate = kSampleRate, byteRate = rate * kChans * 2;
    uint16_t blockAlign = kChans * 2, bits = 16, fmt = 1, ch = kChans;
    uint32_t riffSize = 36 + dataBytes, fmtSize = 16;
    fseek(f, 0, SEEK_SET);
    fwrite("RIFF", 1, 4, f); fwrite(&riffSize, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f);
    fwrite(&fmtSize, 4, 1, f); fwrite(&fmt, 2, 1, f); fwrite(&ch, 2, 1, f);
    fwrite(&rate, 4, 1, f); fwrite(&byteRate, 4, 1, f); fwrite(&blockAlign, 2, 1, f);
    fwrite(&bits, 2, 1, f); fwrite("data", 1, 4, f); fwrite(&dataBytes, 4, 1, f);
}
void wavStop() {
    if (!g_wav) return;
    wavHeader(g_wav, g_wavFrames);
    fclose(g_wav); g_wav = nullptr;
}

// A slow turn in progress (turn N D MS): its share is added before every block.
int    g_turnPot = 0;
double g_turnPerBlock = 0.0;
long   g_turnBlocks = 0;

extern "C" void audioInputBlock(const int16_t *stereo, int frames);
double g_micHz = 440.0, g_micAmp = 0.0;
static double g_micSpike = 0.0, g_micSpikeHz = 50.0;   // "micspike AMP HZ": a 2-sample spike HZ times a second (the board's input noise: spikes over a low floor)
// "spkloop DB HZ": the output heard back at the input through a simulated speaker (MODE_HPCAL's tests, 2026-12-14): a high-pass at
// 250 Hz (a small speaker's roll-off), a peak of DB at HZ (its resonance), -12 dB, one block late. DB 0 and HZ 0: off.
static double g_spkLoopDb = 0.0, g_spkLoopHz = 0.0, g_spkLoopGain = 1.0;   // (spkloop DB HZ [GAIN_DB]: the speaker heard that much louder, x the PGA's gain over +24)
static double g_micWhite = 0.0; static int g_micDrop = 0;   // "micwhite AMP": white noise added; "micdrop N": one block in N zeroed (the board's short DMA reads)
static double g_micRHz = 0.0, g_micRAmp = -1.0;   // "micinr FREQ AMP": the right channel its own sine (2026-12-25; -1: the left's copy)
static bool g_micUsed = false;   // micin given once: its silence is fed too (the board's input never stops; without it the monitor
                                 // replayed the last block every block: a 128-frame buzz under LOOP's playback, 2026-12-02)
// Render one block, advance the virtual clock by its duration, run one loop() pass.
#ifdef GRVEP_HWV2
// "film DIR FPS" (2026-12-05, the presentation videos, tools/anim/): every 1/FPS s of virtual time, the screen in its colours
// (DIR/sNNNNN.ppm) and a line of DIR/frames.txt: the time (ms), the chain's 35 LEDs as coded (r g b each), the 8 knobs' places
// (x1000), the 4 x 4 keys held (16 bits), F1-F4 (4 bits), PLAY / B1-B3 (4 bits), the encoders' detents A B, their pushes,
// the joystick x y (x1000) and its click. "film stop" ends it.
std::string g_filmDir;
double   g_filmEveryUs = 0, g_filmNextUs = 0;
int      g_filmN = 0;
FILE*    g_filmIdx = nullptr;
void filmFrame() {
    simtRedraw();
    char p[600];
    snprintf(p, sizeof p, "%s/s%05d.ppm", g_filmDir.c_str(), g_filmN);
    if (FILE* f = fopen(p, "wb")) {
        fprintf(f, "P6\n128 160\n255\n");
        const uint8_t* b = oled.getBufferPtr();
        for (int y = 0; y < 160; y++) for (int x = 0; x < 128; x++) {
            const uint32_t rgb = colPixelRgb(x, y, (b[(y / 8) * 128 + x] >> (y & 7)) & 1);
            const uint8_t px[3] = {(uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb};
            fwrite(px, 1, 3, f);
        }
        fclose(f);
    }
    if (!g_filmIdx) return;
    fprintf(g_filmIdx, "%d %.1f L", g_filmN, g_simVirtualUs / 1000.0);
    for (int i = 0; i < NUM_LEDS; i++) fprintf(g_filmIdx, " %d %d %d", g_simLeds[i].r, g_simLeds[i].g, g_simLeds[i].b);
    fprintf(g_filmIdx, " K");
    for (int k = 0; k < HWV2_KNOBS; k++) fprintf(g_filmIdx, " %d", (int)lroundf(hwv2KnobPos(k) * 1000.0f));
    unsigned pads = 0, fn = 0, btn = 0;
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (hwv2PadHeld(r, c)) pads |= 1u << (r * 4 + c);
    for (int f = 0; f < 4; f++) if (hwv2FnHeld(f)) fn |= 1u << f;
    for (int b = 0; b < 4; b++) if (hwv2ButtonHeld(b)) btn |= 1u << b;
    fprintf(g_filmIdx, " P %u %u %u E %d %d %d %d J %d %d %d\n", pads, fn, btn, hwv2EncTotal(0), hwv2EncTotal(1),
            hwv2EncPushHeld(0) ? 1 : 0, hwv2EncPushHeld(1) ? 1 : 0, (int)lroundf(g_simJoyX * 1000), (int)lroundf(g_simJoyY * 1000), g_simJoySW ? 1 : 0);
    g_filmN++;
}
#endif
int16_t g_simLastOut[4096];   // the last block rendered, stereo (spkloop)
static long g_stallBlocks = 0;   // stall MS: loop() not run for MS (a frame, a card write that blocks it on the board)
void step() {
    if (g_turnBlocks > 0) { simtTurn((uint8_t)g_turnPot, (float)g_turnPerBlock); g_turnBlocks--; }
    auto t0 = std::chrono::steady_clock::now();
    static int16_t buf[kFrames * kChans];
#ifdef GRVEP_HWV2
    if (true) {   // HWV2: the input always fed (the board's never stops; its noise estimate needs a history, 2026-12-07)
#else
    if (g_micAmp > 0.0 || g_micUsed) {
#endif   // "micin FREQ AMP": a sine at the device's input (MODE_MICRO), as the board's audio task hands it
        static int16_t in[kFrames * 2];
        static double ph = 0.0;
        for (int i = 0; i < kFrames; i++) {
            double v = g_micAmp > 0.0 ? g_micAmp * 32767.0 * sin(ph) : 0.0;
            if (g_micWhite > 0.0) {   // gaussian (a sum of 4 uniforms), RMS = AMP x 32767
                static uint32_t r = 12345u; double u = 0.0;
                for (int k = 0; k < 4; k++) { r = r * 1664525u + 1013904223u; u += (double)(r >> 8) / 16777216.0 - 0.5; }
                v += u * 1.7320508 * g_micWhite * 32767.0;
            }
            if (g_micSpike > 0.0) {
                static double sp = 0.0; sp += g_micSpikeHz / kSampleRate;
                if (sp >= 1.0) sp -= 1.0;
                if (sp < 2.0 * g_micSpikeHz / kSampleRate) v += g_micSpike * 32767.0;
            }
            {   // +-1 LSB of dither: a real converter never gives exact zeros (the engine takes zeros for a short DMA read, 2026-12-07)
                static uint32_t d = 777u; d = d * 1664525u + 1013904223u;
                v += (d & 0x80000000u) ? 1.0 : -1.0;
            }
            const int16_t s = (int16_t)(v > 32767.0 ? 32767.0 : v < -32768.0 ? -32768.0 : v);
            in[2 * i] = in[2 * i + 1] = s;
            if (g_micRAmp >= 0.0) { static double pr = 0.0; in[2 * i + 1] = (int16_t)lrint(g_micRAmp * 32767.0 * sin(pr)); pr += 2.0 * M_PI * g_micRHz / kSampleRate; }
            ph += 2.0 * M_PI * g_micHz / kSampleRate;
        }
        if (g_spkLoopHz > 0.0) {   // the speaker heard back (spkloop)
            static double z[2][2] = {};
            struct Bq { double b0, b1, b2, a1, a2; };
            auto peak = [](double db, double hz, double q) { const double A = pow(10.0, db / 40.0), w = 2 * M_PI * hz / kSampleRate, al = sin(w) / (2 * q), a0 = 1 + al / A;
                return Bq{(1 + al * A) / a0, -2 * cos(w) / a0, (1 - al * A) / a0, -2 * cos(w) / a0, (1 - al / A) / a0}; };
            auto hp = [](double hz) { const double w = 2 * M_PI * hz / kSampleRate, al = sin(w) / (2 * 0.707), a0 = 1 + al, c = cos(w);
                return Bq{(1 + c) / 2 / a0, -(1 + c) / a0, (1 + c) / 2 / a0, -2 * c / a0, (1 - al) / a0}; };
            const Bq f[2] = {hp(250.0), peak(g_spkLoopDb, g_spkLoopHz, 2.0)};
            extern int16_t g_simLastOut[];
            const double lg = 0.25 * g_spkLoopGain * pow(10.0, (g_simPgaDb - 24) / 20.0);   // (the PGA: the default +24 = 1)
            for (int i = 0; i < kFrames; i++) {
                double x = lg * g_simLastOut[2 * i];
                for (int k = 0; k < 2; k++) { const double y = f[k].b0 * x + z[k][0]; z[k][0] = f[k].b1 * x - f[k].a1 * y + z[k][1]; z[k][1] = f[k].b2 * x - f[k].a2 * y; x = y; }
                x += in[2 * i];
                const int16_t v = (int16_t)(x > 32767.0 ? 32767.0 : x < -32768.0 ? -32768.0 : x);
                in[2 * i] = in[2 * i + 1] = v;
            }
        }
        static long blk = 0;
        if (g_micDrop > 0 && ++blk % g_micDrop == 0) memset(in, 0, sizeof in);
        audioInputBlock(in, kFrames);
    }
    {   // the render's cost on this PC, a share of the block's duration (smoothed over ~1 s): the runner's `load` (the board's is its
        // audio task's): a relative figure for RACK's prices (2026-12-12)
        const auto r0 = std::chrono::steady_clock::now();
        audioEngineRenderBlock(buf, kFrames);
        memcpy(g_simLastOut, buf, sizeof(int16_t) * kFrames * 2);   // (spkloop: heard at the next block's input)
        const double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - r0).count();
        g_simLoad += (dt * kSampleRate / kFrames - g_simLoad) * 0.015;
    }
    g_simVirtualUs += (uint64_t)kFrames * 1000000ULL / kSampleRate;
    if (g_stallBlocks > 0) g_stallBlocks--; else loop();   // (stall MS: loop() held back, the audio and the clock go on)
#ifdef GRVEP_HWV2
    if (g_filmEveryUs > 0 && (double)g_simVirtualUs >= g_filmNextUs) { g_filmNextUs += g_filmEveryUs; filmFrame(); }
#endif
    g_renderNs += std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count();
    g_audioSec += (double)kFrames / kSampleRate;
    if (g_realtime) {
        // The sampler streams from the card on a real-time loader task: rendering faster than
        // real time would run past its RAM head before the next blocks arrive (underrun = silence).
        g_rtAudioSec += (double)kFrames / kSampleRate;
        double ahead = g_rtAudioSec - std::chrono::duration<double>(std::chrono::steady_clock::now() - g_rtStart).count();
        if (ahead > 0) usleep((useconds_t)(ahead * 1e6));
    }
    for (int i = 0; i < kFrames; i++) {
        int16_t v = buf[i * kChans];
        { const double vr = (double)buf[i * kChans + 1], sd = (double)v - vr; g_win.sumSqR += vr * vr; g_win.sideSq += sd * sd; }
        double d = (double)v - g_win.prev;
        g_win.sumSq += (double)v * v; g_win.diffSq += d * d; g_win.prev = v;
        if (g_win.count >= 2 && fabs(d - g_win.prevD) > g_win.jump) g_win.jump = fabs(d - g_win.prevD);
        g_win.prevD = d;
        int32_t a = v < 0 ? -(int32_t)v : v;
        if (a > g_win.peak) g_win.peak = a;
        if (a >= 32767) g_win.clips++;
        if (v & 0xFF) g_win.fine++;
        if (v < -64) g_win.armed = true;
        else if (v > 64 && g_win.armed) { g_win.upCross++; g_win.armed = false; }
        g_win.count++;
    }
    if (g_wav) { fwrite(buf, sizeof(int16_t), kFrames * kChans, g_wav); g_wavFrames += kFrames; }
#ifdef GRVEP_HWV2
    for (int i = 0; i < kFrames * kChans; i++) { const int a = buf[i] < 0 ? -buf[i] : buf[i]; if (a > g_simTestPeak) g_simTestPeak = a; }
#endif
}
void waitMs(double ms) {
    long blocks = lround(ms * kSampleRate / 1000.0 / kFrames);
    for (long b = 0; b < blocks; b++) step();
}

double winRms()    { return g_win.count ? sqrt(g_win.sumSq / g_win.count) : 0; }
double zcHz();
double winBright() { return (g_win.count && g_win.sumSq > 0) ? sqrt(g_win.diffSq / g_win.sumSq) : 0; }

// For a pure sine, RMS(derivative)/RMS = 2*sin(pi*f/sr): the window's frequency.
double sineHz() { double b = winBright() / 2.0; if (b >= 1.0) b = 1.0; return asin(b) * kSampleRate / M_PI; }
// Fundamental from upward zero crossings (hysteresis +-64): robust to the HF residue of a
// resampler, unlike sineHz(); right for one dominant periodic tone.
double zcHz() { return g_win.count ? (double)g_win.upCross * kSampleRate / (double)g_win.count : 0; }

bool compare(double v, const std::string& op, double ref) {
    if (op == ">")  return v > ref;
    if (op == ">=") return v >= ref;
    if (op == "<")  return v < ref;
    if (op == "<=") return v <= ref;
    if (op == "==") return fabs(v - ref) < 1e-9;
    if (op == "!=") return fabs(v - ref) >= 1e-9;
    return false;
}

void report(bool ok, int line, const std::string& what) {
    if (ok) g_pass++; else g_fail++;
    printf("  %s  l.%-3d %s\n", ok ? "ok  " : "FAIL", line, what.c_str());
}

std::string g_scriptDir = ".";
std::string g_scriptName = "s";   // (the script's file name without its folder: GRV_COLDUMP's files)

// The OLED framebuffer as a plain-text PBM (P1): diffable, viewable, one char per pixel.
// rows = 128: the modes' screen (the first board's whole OLED, the top of HWV2's); "screen" asks for all of it (HWV2: 160, the status strip).
std::string oledPbm(int rows = 128) {
    uint8_t* b = oled.getBufferPtr();
    int tw = oled.getBufferTileWidth();
    std::string s = "P1\n" + std::to_string(tw * 8) + " " + std::to_string(rows) + "\n";
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < tw * 8; x++) s += ((b[(y / 8) * tw * 8 + x] >> (y & 7)) & 1) ? '1' : '0';
        s += '\n';
    }
    return s;
}
void dumpOled(const char* path, int rows = 128) {
    FILE* f = fopen(path, "wb");
    if (!f) { printf("  !!   cannot write %s\n", path); return; }
    std::string s = oledPbm(rows);
    fwrite(s.data(), 1, s.size(), f);
    fclose(f);
}

std::vector<std::string> split(const std::string& s) {
    std::vector<std::string> out; std::string cur;
    for (char c : s) {
        if (c == ' ' || c == '\t') { if (!cur.empty()) { out.push_back(cur); cur.clear(); } }
        else cur += c;
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}

struct Line { int no; std::string text; };

// "forshape ... endfor" blocks are expanded once per SynthShape, $shape replaced.
std::vector<Line> expand(const std::vector<Line>& in) {
    std::vector<Line> out;
    for (size_t i = 0; i < in.size(); i++) {
        if (in[i].text != "forshape") { out.push_back(in[i]); continue; }
        size_t end = i + 1;
        while (end < in.size() && in[end].text != "endfor") end++;
        for (int s = 0; s < simtShapeCount(); s++)
            for (size_t j = i + 1; j < end; j++) {
                std::string t = in[j].text; size_t p;
                while ((p = t.find("$shape")) != std::string::npos) t.replace(p, 6, simtShapeName(s));
                out.push_back({in[j].no, t});
            }
        i = end;
    }
    return out;
}

// Returns false on a script error (bad command/arguments).
bool run(const Line& L) {
    auto a = split(L.text);
    // "hwv1only CMD ...": the line runs on the 32-key board's build only (HWV2's master volume is its knob's: a setting cannot change it)
    if (!a.empty() && a[0] == "hwv1only") {
#ifdef GRVEP_HWV2
        return true;
#else
        a.erase(a.begin());
        if (a.empty()) return true;
#endif
    }
    // "hwv2only CMD ...": the line runs on HWV2's build only (its own way to do what a hwv1only line does)
    if (!a.empty() && a[0] == "hwv2only") {
#ifdef GRVEP_HWV2
        a.erase(a.begin());
        if (a.empty()) return true;
#else
        return true;
#endif
    }
    const std::string& c = a[0];
    auto need = [&](size_t n) { if (a.size() < n) { printf("  !!   l.%d: '%s' needs %zu argument(s)\n", L.no, c.c_str(), n - 1); return false; } return true; };

    if (c == "print") { printf("  ..   %s\n", L.text.substr(6).c_str()); return true; }
    if (c == "mode")  { if (!need(2)) return false; if (!simtSetMode(a[1].c_str())) { printf("  !!   l.%d: unknown mode %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "shape") { if (!need(2)) return false; if (!simtShape(a[1].c_str())) { printf("  !!   l.%d: unknown shape %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "bpm")   { if (!need(2)) return false; simtSetBpm(atoi(a[1].c_str())); return true; }
    if (c == "outeq") { if (!need(2)) return false; audioOutEqTestOff(a[1] != "on"); return true; }   // outeq on|off: the outputs' EQ (off by default here)
    if (c == "outboost") { if (!need(2)) return false; audioSetOutBoostDb((float)atof(a[1].c_str())); return true; }   // the board's digital gain (HWV2: +10 dB)
#ifdef GRVEP_HWV2
    if (c == "vol")   { if (!need(2)) return false; simtSetGVol((float)atof(a[1].c_str())); return true; }   // the master volume, 1 = unity (as the board's bridge)
#endif
    if (c == "settings") {   // settings reload: the general settings read again from the flash and applied, as at boot
        simtSettingsReload(); return true;
    }
    if (c == "rate") {       // rate 16000 | 44100 | 0: the audio's rate (ECO = 16 kHz) changed live, as PARAM's QUALITE does (0: the quality's)
        if (!need(2)) return false; return simtSetRate(atoi(a[1].c_str())) > 0;
    }
    if (c == "ui") {         // ui classic | game | indus | list | carousel | dungeon | platform | space | board: the navigation, not saved
        if (!need(2)) return false;
        static const char* const kUi[] = {"classic", "game", "indus", "list", "carousel", "dungeon", "platform", "space", "board"};
        int u = 0; for (int i = 0; i < 9; i++) if (a[1] == kUi[i]) u = i;
        simtSetUi(u); return true;
    }
    if (c == "theme") {      // theme NAME: a card theme (/THEMES/NAME on the test card: its colours, menus, navigation, sprites), not saved
        if (!need(2)) return false; simtSetTheme(a[1].c_str()); return true;
    }
    if (c == "mediadir") { if (!need(2)) return false; simtMediaDir(a[1].c_str()); return true; }   // mediadir PATH: MEDIA's list on that folder
    if (c == "sdcopy") {     // sdcopy SRC DST: a folder of the tree (SRC, relative to the script) copied onto the test card at DST
        if (!need(3)) return false;
        const char* root = getenv("GRVEP_SD_ROOT");
        if (!root) { printf("  !!   l.%d: sdcopy needs the test SD card\n", L.no); return false; }
        const std::string dst = std::string(root) + a[2];
        const std::string src = a[1][0] == '/' ? a[1] : g_scriptDir + "/" + a[1];   // (relative to the script, as the goldens)
        const std::string cmd = "mkdir -p '" + dst + "' && cp -r '" + src + "'/. '" + dst + "'";
        if (system(cmd.c_str()) != 0) { printf("  !!   l.%d: sdcopy %s failed\n", L.no, a[1].c_str()); return false; }
        return true;
    }
    if (c == "micarmtog") { simtMicArm(); return true; }   // SAMPL: the input's REC mode toggled (F2 until 2026-12-22; F4 REC ENTREE now)
    if (c == "micmontog") { simtMicMon(); return true; }   // SAMPL: the monitor toggled (F1 until 2026-12-22; F4 ECOUTE now)
    if (c == "menu") {   // menu open | close | tab N (opens it on tab N, cursor on the tab bar)
        if (!need(2)) return false;
        if (a[1] == "tab") { if (!need(3)) return false; simtMenuTab(atoi(a[2].c_str())); return true; }
        simtMenu(a[1] == "open"); return true;
    }
    if (c == "key")   { if (!need(4)) return false; simtKey(atoi(a[1].c_str()), atoi(a[2].c_str()), a[3] == "down"); return true; }
    if (c == "tap") {
        if (!need(3)) return false;
        double ms = a.size() > 3 ? atof(a[3].c_str()) : 200;
        simtKey(atoi(a[1].c_str()), atoi(a[2].c_str()), true); waitMs(ms);
        simtKey(atoi(a[1].c_str()), atoi(a[2].c_str()), false); return true;
    }
    if (c == "arenahold") {    // holds N KB of the engines' shared memory (0 = gives them back)
        if (!need(2)) return false;
        audioArenaTestHold((size_t)atoi(a[1].c_str()) * 1024);
        return true;
    }
    if (c == "sdcd") {         // sdcd /PATH/: the shared SD browser (SAMPL, SAMPS...) opened on that folder
        if (!need(2)) return false;
        simtSdCd(a[1].c_str());
        return true;
    }
    if (c == "fxlfo") { if (!need(2)) return false; if (!simtFxLfo(a[1].c_str())) { printf("  !!   l.%d: unknown FX %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "seq16")   { simtSeq16(); return true; }     // the 16-step sequencers at 16 steps (the old default)   // DRUMS's patterns at 16 steps (the old default)
    if (c == "ondepreset") { if (!need(2)) return false; simtOndePreset(atoi(a[1].c_str())); return true; }
    if (c == "ondeset") { if (!need(3)) return false; simtOndeSet(atoi(a[1].c_str()), (float)atof(a[2].c_str())); return true; }   // ondeset P V: value P (src/onde_params.h) 0..1
    if (c == "cachemode") { if (!need(2)) return false; simtFrzMode(atoi(a[1].c_str())); return true; }   // cachemode 0 AUTO | 1 NON | 2 TOUJOURS (PARAM's CACHE PISTES)
    if (c == "govload") { if (!need(2)) return false; audioFeGovernTestLoad(atoi(a[1].c_str())); return true; }   // the FM voice governor sees this load (per mille; -1: measured)
    if (c == "dualcore") { if (!need(2)) return false; audioDualCoreSet(atoi(a[1].c_str()) != 0); return true; }   // the second core's jobs allowed (the simulator runs them at once)
    if (c == "fm1inst") {      // FM1: instrument N (1-based, as the screen numbers them)
        if (!need(2)) return false;
        if (!simtFm1Inst(atoi(a[1].c_str()) - 1)) { printf("  !!   l.%d: fm1inst %s refused (not in FM1, or no such instrument)\n", L.no, a[1].c_str()); return false; }
        printf("  ..   l.%-3d fm1inst %s = %s\n", L.no, a[1].c_str(), fe_inst_name(atoi(a[1].c_str()) - 1));   // (web/grvmini/make_sd.py names its files so)
        return true;
    }
    if (c == "rackpreset") {   // RACK: factory rack N (1-based, as the menu numbers them)
        if (!need(2)) return false;
        if (!simtRackPreset(atoi(a[1].c_str()) - 1)) { printf("  !!   l.%d: rackpreset %s refused (not in RACK, or no such preset)\n", L.no, a[1].c_str()); return false; }
        return true;
    }
    if (c == "racktype") {   // RACK: the synth type, modular / fm / strings (the PRESET family's first items)
        if (!need(2)) return false;
        const std::string t = a[1];
        const int ti = t == "modular" ? 0 : t == "fm" ? 1 : t == "strings" ? 2 : -1;
        if (!simtRackType(ti)) { printf("  !!   l.%d: racktype %s refused (not in RACK, unknown, or no room)\n", L.no, t.c_str()); return false; }
        return true;
    }
    if (c == "rackwave") {   // RACK: every OSC on wave N (15.. = the MI models, Braids then Plaits)
        if (!need(2)) return false;
        if (!simtRackWave(atoi(a[1].c_str()))) { printf("  !!   l.%d: rackwave %s refused\n", L.no, a[1].c_str()); return false; }
        return true;
    }
    if (c == "rackadd") {   // RACK: rackadd ROW CODE: a module (HD, GL, GN, FL...) at the end of row 0, 1 or 2 (M)
        if (!need(3)) return false;
        if (!simtRackAdd(atoi(a[1].c_str()), a[2].c_str())) { printf("  !!   l.%d: rackadd %s %s refused\n", L.no, a[1].c_str(), a[2].c_str()); return false; }
        return true;
    }
    if (c == "rackval") {   // RACK: rackval CODE IDX VALUE: the last module of that type's value IDX (rack.c's MP_ order)
        if (!need(4)) return false;
        if (!simtRackVal(a[1].c_str(), atoi(a[2].c_str()), (float)atof(a[3].c_str()))) { printf("  !!   l.%d: rackval refused\n", L.no); return false; }
        return true;
    }
    if (c == "rackcur") {     // RACK: rackcur ROW COL: the cursor there (row 2 = M)
        if (!need(3) || !simtRackCursor(atoi(a[1].c_str()), atoi(a[2].c_str()))) { printf("  !!   l.%d: rackcur refused\n", L.no); return false; }
        return true;
    }
    // WIFI (2026-12-23): the card's side of the transfer page, as its server calls it ('|' in a path = a space)
    if (c == "xfdemo") { simtXfDemo(); return true; }
    if (c == "xfls" || c == "xfput" || c == "xfget" || c == "xfrm" || c == "xfmk" || c == "xfok") {
        if (!need(c == "xfput" ? 3 : 2)) return false;
        std::string p = a[1]; for (char &ch : p) if (ch == '|') ch = ' ';
        if (c == "xfls")  { if (simtXfList(p.c_str()) < 0) { printf("  !!   l.%d: xfls %s refused\n", L.no, p.c_str()); return false; } }
        if (c == "xfput") simtXfPut(p.c_str(), atoi(a[2].c_str()));
        if (c == "xfget") g_xfGot = simtXfGet(p.c_str());
        if (c == "xfrm")  simtXfRm(p.c_str());
        if (c == "xfmk")  simtXfMk(p.c_str());
        if (c == "xfok")  simtXfPathOk(p.c_str());
        return true;
    }
    if (c == "rackclear") {   // RACK: an empty rack
        if (!simtRackClear()) { printf("  !!   l.%d: rackclear refused\n", L.no); return false; }
        return true;
    }
    if (c == "racksrc") {   // RACK: racksrc DX|ST: PRESET's FM / STRINGS (a modular rack, that source alone on row 1)
        if (!need(2) || !simtRackSource(a[1].c_str())) { printf("  !!   l.%d: racksrc refused\n", L.no); return false; }
        return true;
    }
    if (c == "racklink") {   // RACK: racklink FROM TO P: the last FROM (a modulator: LF, RD...) aimed at target P of the last TO
        if (!need(4)) return false;
        if (!simtRackLink(a[1].c_str(), a[2].c_str(), atoi(a[3].c_str()))) { printf("  !!   l.%d: racklink refused\n", L.no); return false; }
        return true;
    }
    if (c == "rackvoices") {   // RACK: the current type's voice count (Strings: str_voices)
        if (!need(2)) return false;
        if (!simtRackVoices(atoi(a[1].c_str()))) { printf("  !!   l.%d: rackvoices %s refused\n", L.no, a[1].c_str()); return false; }
        return true;
    }
    if (c == "drumstep") { if (!need(3)) return false; simtDrumStep((uint8_t)atoi(a[1].c_str()), (uint8_t)atoi(a[2].c_str())); return true; }   // a hit in DRUMS' pattern
    if (c == "turn")  {   // relative: D turns, at once or spread over MS (a slow turn: the pots' speed matters, e.g. STONE's P6)
        if (!need(3)) return false;
        if (a.size() >= 4) {
            g_turnPot = atoi(a[1].c_str());
            g_turnBlocks = std::max(1L, lround(atof(a[3].c_str()) * kSampleRate / 1000.0 / kFrames));
            g_turnPerBlock = atof(a[2].c_str()) / g_turnBlocks;
            waitMs(atof(a[3].c_str()));
            return true;
        }
        simtTurn(atoi(a[1].c_str()), atof(a[2].c_str())); step(); return true;
    }
    if (c == "pot")   { if (!need(3)) return false; simtPot(atoi(a[1].c_str()), atof(a[2].c_str())); step(); return true; }
    if (c == "btn") {
        if (!need(3)) return false;
        int b = atoi(a[1].c_str());
        if (a[2] == "down" || a[2] == "press") simtButton(b, true);
        if (a[2] == "press") step();
        if (a[2] == "up" || a[2] == "press") simtButton(b, false);
        return true;
    }
#ifdef GRVEP_HWV2
    // ---- HWV2's own controls, through the board's mapping (src/hwv2/hwv2_map.cpp) as its scan task feeds it ----
    // hwpad R C down|up|press [MS]: a key of the 4 x 4 (R 0 = the top row); hwfn N ...: the function row (1-4); hwbtn PLAY|B1|B2|B3 ...;
    // knob VOL|K1..K4|R1..R3 POS: a pot moved to POS (0..1); enc A|B N: N detents (+ = clockwise); encpush A|B: a push.
    {
        auto act = [&](const std::string& how, double ms, auto fn) {
            if (how == "down" || how == "press") fn(true);
            if (how == "press") waitMs(ms);
            if (how == "up" || how == "press") fn(false);
            waitMs(20);                         // a scan period or two: loop() sees it
        };
        const double ms = a.size() > 4 ? atof(a[4].c_str()) : 100;
        if (c == "hwpad") { if (!need(4)) return false; int r = atoi(a[1].c_str()), k = atoi(a[2].c_str()); act(a[3], ms, [&](bool d) { hwv2InPad(r, k, d); }); return true; }
        if (c == "hwfn")  { if (!need(3)) return false; int f = atoi(a[1].c_str()) - 1; act(a[2], a.size() > 3 ? atof(a[3].c_str()) : 100, [&](bool d) { hwv2InFn(f, d); }); return true; }
        if (c == "hwbtn") {
            if (!need(3)) return false;
            static const char* names[4] = {"PLAY", "B1", "B2", "B3"};
            int b = -1; for (int i = 0; i < 4; i++) if (a[1] == names[i]) b = i;
            if (b < 0) { printf("  !!   l.%d: hwbtn PLAY|B1|B2|B3\n", L.no); return false; }
            act(a[2], a.size() > 3 ? atof(a[3].c_str()) : 100, [&](bool d) { hwv2InButton(b, d); });
            return true;
        }
        if (c == "knob") {
            if (!need(3)) return false;
            static const char* names[HWV2_KNOBS] = {"VOL", "K1", "K2", "K3", "K4", "R1", "R2", "R3"};
            int k = -1; for (int i = 0; i < HWV2_KNOBS; i++) if (a[1] == names[i]) k = i;
            if (k < 0) { printf("  !!   l.%d: knob VOL|K1..K4|R1..R3 POS\n", L.no); return false; }
            hwv2InKnob(k, (float)atof(a[2].c_str()));
            waitMs(20);
            return true;
        }
        if (c == "gridkey") {   // gridkey R C on|off: that key of the virtual 5 x 8 grid is held (what the mapping gave main.cpp)
            if (!need(4)) return false;
            const int r = atoi(a[1].c_str()), k = atoi(a[2].c_str());
            const bool on = r >= 0 && r < KBD_ROWS && k >= 0 && k < KBD_COLS && keyState[r][k];
            report(on == (a[3] == "on"), L.no, "gridkey " + a[1] + " " + a[2] + " " + a[3] + (on ? "  (held)" : "  (not held)"));
            return true;
        }
        if (c == "chainled") {   // chainled N on|off: LED N of HWV2's chain (include/HWConfig.h: 0-3 K4..K1, 4 VOLUME, 5-10 VU, 12-15 F1-F4)
            if (!need(3)) return false;
            usleep(50000);
            const int n = atoi(a[1].c_str());
            const bool lit = n >= 0 && n < NUM_LEDS && (leds[n].r | leds[n].g | leds[n].b);
            char m[96]; snprintf(m, sizeof m, "chainled %d %s  (is #%02X%02X%02X)", n, a[2].c_str(), n >= 0 && n < NUM_LEDS ? leds[n].r : 0,
                                 n >= 0 && n < NUM_LEDS ? leds[n].g : 0, n >= 0 && n < NUM_LEDS ? leds[n].b : 0);
            report(lit == (a[2] == "on"), L.no, m);
            return true;
        }
        if (c == "enc")     { if (!need(3)) return false; hwv2InEncDetents(a[1] == "B" ? 1 : 0, atoi(a[2].c_str())); waitMs(20); return true; }
        if (c == "encpushturn") { if (!need(3)) return false; const int e = a[1] == "B" ? 1 : 0; hwv2InEncPush(e, true); waitMs(80); hwv2InEncDetents(e, atoi(a[2].c_str())); waitMs(80); hwv2InEncPush(e, false); waitMs(80); return true; }   // turned while pushed
        if (c == "encpush") { if (!need(2)) return false; const int e = a[1] == "B" ? 1 : 0; hwv2InEncPush(e, true); waitMs(80); hwv2InEncPush(e, false); waitMs(80); return true; }
    }
#endif
    if (c == "fx")      { if (!need(3)) return false; if (!simtFx(a[1].c_str(), a[2] == "on")) { printf("  !!   l.%d: unknown FX %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "fxparam") { if (!need(4)) return false; if (!simtFxParam(a[1].c_str(), atoi(a[2].c_str()), atof(a[3].c_str()))) { printf("  !!   l.%d: bad fxparam\n", L.no); return false; } return true; }
    if (c == "click")   { g_simJoySW = true; waitMs(80); g_simJoySW = false; waitMs(80); return true; }   // joystick button
#ifdef GRVEP_HWV2
    if (c == "padleds") {   // the 16 keys' LEDs as the chain holds them (raw, rows from the top): a key lit where it should not be
        usleep(50000);
        static const int kL[4][4] = {{22, 21, 20, 19}, {23, 24, 25, 26}, {30, 29, 28, 27}, {31, 32, 33, 34}};
        for (int r = 0; r < 4; r++) {
            printf("  ..   l.%-3d padleds", L.no);
            for (int k = 0; k < 4; k++) { const CRGB& x = leds[kL[r][k]]; printf(" %02X%02X%02X", x.r, x.g, x.b); }
            printf("\n");
        }
        return true;
    }
#endif
    if (c == "keyled") {   // keyled ROW COL on|off: the LED under that key (the LED task runs on its own thread: give it 50 ms)
        if (!need(4)) return false;
#ifdef GRVEP_HWV2
        hwv2SetPage(hwv2PageOf(atoi(a[1].c_str()), atoi(a[2].c_str())));   // HWV2 shows half of the grid: the page with that key on it
        waitMs(20);
#endif
        usleep(50000);
        uint32_t rgb = simtKeyLed((uint8_t)atoi(a[1].c_str()), (uint8_t)atoi(a[2].c_str()));
        bool lit = (rgb & 0xFFFFFF) != 0;
        // "white": lit, the three channels within 12 of each other; "color": lit and not white
        const int cr = (rgb >> 16) & 255, cg = (rgb >> 8) & 255, cb = rgb & 255;
        const bool white = lit && abs(cr - cg) <= 12 && abs(cg - cb) <= 12 && abs(cr - cb) <= 12;
        char b2[96]; snprintf(b2, sizeof(b2), "keyled %s %s %s  (is #%06X)", a[1].c_str(), a[2].c_str(), a[3].c_str(), (unsigned)rgb);
        const bool ok = a[3] == "white" ? white : a[3] == "color" ? lit && !white : lit == (a[3] == "on");
        report(ok, L.no, b2);
        return true;
    }
    if (c == "midiclock") {   // the computer's clock: midiclock BPM QUARTERS (24 ticks per quarter, in virtual time)
        if (!need(3)) return false;
        const double per = 60e6 / (atof(a[1].c_str()) * 24.0);
        const long ticks = lround(atof(a[2].c_str()) * 24.0);
        double t = (double)g_simVirtualUs;
        for (long k = 0; k < ticks; k++) {
            while ((double)g_simVirtualUs < t) step();
            simtMidi(0xF8, 0, 0);
            t += per;
        }
        return true;
    }
    if (c == "midi")    {   // one MIDI message from the computer: midi STATUS D1 D2 (decimal or 0x..)
        if (!need(4)) return false;
        simtMidi((uint8_t)strtol(a[1].c_str(), nullptr, 0), (uint8_t)strtol(a[2].c_str(), nullptr, 0), (uint8_t)strtol(a[3].c_str(), nullptr, 0));
        step(); return true;
    }
    if (c == "joy")     { if (!need(3)) return false; g_simJoyX = (float)atof(a[1].c_str()); g_simJoyY = (float)atof(a[2].c_str()); return true; }
    if (c == "keynote") {   // the MIDI note a key plays right now (scale/octave dependent), with its frequency
        if (!need(3)) return false;
        int n = simtKeyNote(atoi(a[1].c_str()), atoi(a[2].c_str()));
        printf("  ..   l.%-3d key %s %s = MIDI %d (%.1f Hz)\n", L.no, a[1].c_str(), a[2].c_str(), n, 440.0 * pow(2.0, (n - 69) / 12.0));
        return true;
    }
    if (c == "realtime") { if (!need(2)) return false; g_realtime = a[1] == "on"; g_rtStart = std::chrono::steady_clock::now(); g_rtAudioSec = 0; return true; }
    if (c == "t303wave") { if (!need(2)) return false; if (!simtT303Wave(a[1].c_str())) { printf("  !!   l.%d: unknown 303 wave %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "serumpreset") { if (!need(2)) return false; simtSerumPreset(atoi(a[1].c_str())); return true; }   // SERUM: a preset (0..)
    if (c == "drumsmodel") { if (!need(2)) return false; simtDrums2Model(atoi(a[1].c_str()), a.size() > 2 ? atoi(a[2].c_str()) : -1); return true; }   // DRUMS: the picked drum's model (one list); drumsmodel M D: drum D's
    if (c == "drumsfile") {   // drumsfile PATH (spaces as '|'): that file on DRUMS's picked drum (SAMPLE), instead of a draw
        if (!need(2)) return false;
        std::string pth = a[1]; for (char &ch : pth) if (ch == '|') ch = ' ';
        if (!simtDrums2Sample(pth.c_str())) { printf("  !!   l.%d: drumsfile refused\n", L.no); return false; }
        return true;
    }
    if (c == "wavread") {
        if (!need(2)) return false;
        g_wrCh = g_wrRate = g_wrFrames = g_wrBits = g_wrOk = 0; g_wrHz[0] = g_wrHz[1] = g_wrRms[0] = g_wrRms[1] = 0;
        File f = SD.open(a[1].c_str(), FILE_READ);
        if (!f) { printf("  !!   l.%d: wavread: %s missing\n", L.no, a[1].c_str()); return true; }
        std::vector<uint8_t> b(f.size());
        if (!b.empty()) f.read(b.data(), b.size());
        f.close();
        auto g16 = [&](size_t o) { return (uint32_t)b[o] | (uint32_t)b[o + 1] << 8; };
        auto g32 = [&](size_t o) { return g16(o) | g16(o + 2) << 16; };
        if (b.size() < 44 || memcmp(b.data(), "RIFF", 4) || memcmp(b.data() + 36, "data", 4)) { printf("  !!   l.%d: wavread: %s not a WAV\n", L.no, a[1].c_str()); return true; }
        g_wrCh = g16(22); g_wrRate = g32(24); g_wrBits = g16(34);
        const uint32_t bytes = g32(40), ch = (uint32_t)g_wrCh ? (uint32_t)g_wrCh : 1;
        g_wrFrames = bytes / (2 * ch);
        g_wrOk = bytes + 44 == b.size() && g32(4) == bytes + 36 && g32(28) == g32(24) * ch * 2;
        const uint32_t n = (uint32_t)g_wrFrames, s0 = n / 4, s1 = n * 3 / 4;
        for (uint32_t c = 0; c < ch && c < 2; c++) {
            double sq = 0; int zc = 0; int16_t prev = 0;
            for (uint32_t i = s0; i < s1; i++) {
                const int16_t v = (int16_t)g16(44 + ((size_t)i * ch + c) * 2);
                sq += (double)v * v;
                if (i > s0 && prev < 0 && v >= 0) zc++;
                prev = v;
            }
            g_wrRms[c] = s1 > s0 ? sqrt(sq / (s1 - s0)) : 0;
            g_wrHz[c] = s1 > s0 ? zc * g_wrRate / (double)(s1 - s0) : 0;
        }
        if (ch == 1) { g_wrHz[1] = g_wrHz[0]; g_wrRms[1] = g_wrRms[0]; }
        // looped whole: the step at the wrap, the file's largest step elsewhere, the level over the 2 ms around the wrap (a hole there)
        g_wrSeam = g_wrStep = g_wrEdge = 0;
        if (n > 1000) {
            auto at = [&](uint32_t i) { return (double)(int16_t)g16(44 + (size_t)(i % n) * ch * 2); };
            g_wrSeam = fabs(at(0) - at(n - 1));
            for (uint32_t i = 1; i < n; i++) g_wrStep = fmax(g_wrStep, fabs(at(i) - at(i - 1)));
            double e = 0; const uint32_t w = (uint32_t)g_wrRate / 1000;
            for (uint32_t i = n - w; i < n + w; i++) e += at(i) * at(i);
            g_wrEdge = sqrt(e / (2 * w));
        }
        printf("  ..   l.%d: %s: %d ch %d Hz %d bits, %d frames, L %.1f Hz rms %.0f, R %.1f Hz rms %.0f%s\n", L.no, a[1].c_str(), (int)g_wrCh,
               (int)g_wrRate, (int)g_wrBits, (int)g_wrFrames, g_wrHz[0], g_wrRms[0], g_wrHz[1], g_wrRms[1], g_wrOk ? "" : " (header wrong)");
        return true;
    }
    if (c == "sdprobe") {   // sdprobe NAME: a card file's length as ALEA reads it from its header (the metric probesec)
        if (!need(2)) return false;
        g_probeSec = simtAudioSeconds(("/" + a[1]).c_str());
        printf("  ..   l.%d: %s = %.3f s\n", L.no, a[1].c_str(), g_probeSec);
        return true;
    }
    if (c == "sdmp3") {   // sdmp3 NAME SECONDS [xing]: a silent MPEG-1 layer III file behind an ID3v2 tag: 128 kb/s
                          // constant frames, or (xing) 32 kb/s frames whose length only the Xing frame count gives
        if (!need(3)) return false;
        const char* root = getenv("GRVEP_SD_ROOT");
        if (!root) { printf("  !!   l.%d: sdmp3 needs the test SD card\n", L.no); return false; }
        std::string fn = std::string(root) + "/" + a[1];
        for (size_t k = fn.find('/', strlen(root) + 1); k != std::string::npos; k = fn.find('/', k + 1))
            simMkdir(fn.substr(0, k).c_str(), 0755);
        FILE* w = fopen(fn.c_str(), "wb");
        if (!w) { printf("  !!   l.%d: cannot write %s\n", L.no, fn.c_str()); return false; }
        const bool xing = a.size() > 3 && a[3] == "xing";
        const uint32_t frames = (uint32_t)(atof(a[2].c_str()) * 44100.0 / 1152.0 + 0.5);
        const uint8_t id3[10] = {'I', 'D', '3', 3, 0, 0, 0, 0, 0, 100};   // a 100-byte tag
        fwrite(id3, 1, 10, w); for (int i = 0; i < 100; i++) fputc(0, w);
        const uint8_t bri = xing ? 1 : 9;                                  // 32 / 128 kb/s
        const int flen = 144 * (xing ? 32000 : 128000) / 44100;
        std::vector<uint8_t> fr(flen, 0);
        fr[0] = 0xFF; fr[1] = 0xFB; fr[2] = (uint8_t)(bri << 4); fr[3] = 0x00;   // MPEG-1 L3, 44.1 kHz, stereo
        if (xing) {   // the first frame says how many frames follow
            memcpy(&fr[36], "Xing", 4); fr[43] = 1;
            fr[44] = frames >> 24; fr[45] = frames >> 16; fr[46] = frames >> 8; fr[47] = frames;
        }
        fwrite(fr.data(), 1, fr.size(), w);
        if (xing) { memset(&fr[36], 0, 12); }
        for (uint32_t i = 1; i < (xing ? frames / 4 : frames); i++) fwrite(fr.data(), 1, fr.size(), w);   // (xing: fewer)
        fclose(w);
        return true;
    }
    if (c == "stonefile") { if (!need(2)) return false; std::string p = a[1]; for (char &ch : p) if (ch == '|') ch = ' '; simtStoneLoad(p.c_str()); return true; }
    if (c == "stoneenc")  { if (!need(3)) return false; simtStoneEnc(a[1] == "B", atoi(a[2].c_str())); waitMs(20); return true; }
    if (c == "dj")      { if (!need(3)) return false; if (!simtDjAct(a[1].c_str(), atoi(a[2].c_str()), a.size() > 3 ? atoi(a[3].c_str()) : 0)) { printf("  !!   l.%d: dj load|play|sync|scroll|start D [N]\n", L.no); return false; } return true; }
    if (c == "slicer")  { if (!need(2)) return false; std::string p = a[1]; for (char &ch : p) if (ch == '|') ch = ' '; simtSlicerLoad(p.c_str()); return true; }   // MODE_SLICER: that file
    if (c == "slicerenc") { if (!need(2)) return false; simtSlicerEnc(atoi(a[1].c_str())); waitMs(20); return true; }   // encoder B turned
    if (c == "grainfile") { if (!need(2)) return false; std::string p = a[1]; for (char &ch : p) if (ch == '|') ch = ' '; simtGrainLoad(p.c_str()); return true; }   // GRANU: that file into its buffer
    if (c == "grainpush") { simtGrainPush(); waitMs(20); return true; }                                                          // GRANU: encoder B pushed (FREEZE)
    if (c == "grainopt")  { if (!need(3)) return false; simtGrainOpt(atoi(a[1].c_str()), atoi(a[2].c_str())); waitMs(20); return true; }   // GRANU: F4's line N changed by D
    if (c == "slicerpush") { simtSlicerPush(); waitMs(20); return true; }                                                  // encoder B pushed
    if (c == "djdir")   { if (!need(2)) return false; simtDjDir(a[1].c_str()); return true; }   // MODE_DJ's browser in that folder
    if (c == "recline") { if (!need(2)) return false; simtRecLine(atoi(a[1].c_str()) != 0); return true; }   // HWV2's RECORD INPUT line in the sample browsers (0: off)
    if (c == "micnr")   { if (!need(2)) return false; simtMicNr(atoi(a[1].c_str())); return true; }   // MICRO: the anti-noise, %
    if (c == "micdir")  { if (!need(2)) return false; simtMicDir(a[1].c_str()); return true; }   // SAMPL / MICRO: the folder its files open in
    if (c == "sdbeat") {   // sdbeat NAME SECONDS BPM [OFFSET_MS]: a mono WAV of kicks at BPM (a 60 Hz thump and a click, every beat), for MODE_DJ's tempo
        if (!need(4)) return false;
        const char* root = getenv("GRVEP_SD_ROOT");
        if (!root) { printf("  !!   l.%d: sdbeat needs the test SD card\n", L.no); return false; }
        std::string fn = std::string(root) + "/" + a[1];
        for (size_t k = fn.find('/', strlen(root) + 1); k != std::string::npos; k = fn.find('/', k + 1)) simMkdir(fn.substr(0, k).c_str(), 0755);
        FILE* w = fopen(fn.c_str(), "wb");
        if (!w) { printf("  !!   l.%d: cannot write %s\n", L.no, fn.c_str()); return false; }
        const uint32_t rate = 44100, n = (uint32_t)(atof(a[2].c_str()) * rate), bytes = n * 2;
        const double per = 60.0 / atof(a[3].c_str()) * rate, off = a.size() > 4 ? atof(a[4].c_str()) * 0.001 * rate : 0.0;
        auto u32 = [&](uint32_t v) { fwrite(&v, 4, 1, w); };
        auto u16 = [&](uint16_t v) { fwrite(&v, 2, 1, w); };
        fwrite("RIFF", 1, 4, w); u32(36 + bytes); fwrite("WAVEfmt ", 1, 8, w); u32(16); u16(1); u16(1);
        u32(rate); u32(rate * 2); u16(2); u16(16); fwrite("data", 1, 4, w); u32(bytes);
        for (uint32_t i = 0; i < n; i++) {
            double t = (double)i - off; t = t - per * floor(t / per);   // since the last beat, in frames
            const double ts = t / rate, env = exp(-ts * 18.0);
            const double v = 0.8 * env * sin(2.0 * M_PI * 60.0 * ts * (1.0 + 2.0 * exp(-ts * 40.0))) + 0.05 * sin(2.0 * M_PI * 330.0 * i / rate);
            const int16_t x = (int16_t)(20000.0 * v);
            fwrite(&x, 2, 1, w);
        }
        fclose(w);
        simtRelistSd();
        return true;
    }
    if (c == "sdjunk") {   // sdjunk NAME [BYTES]: a file of garbage under an audio name (a load that fails)
        if (!need(2)) return false;
        const char* root = getenv("GRVEP_SD_ROOT");
        if (!root) { printf("  !!   l.%d: sdjunk needs the test SD card\n", L.no); return false; }
        std::string fn = std::string(root) + "/" + a[1];
        for (size_t k = fn.find('/', strlen(root) + 1); k != std::string::npos; k = fn.find('/', k + 1)) simMkdir(fn.substr(0, k).c_str(), 0755);
        FILE* w = fopen(fn.c_str(), "wb");
        if (!w) return false;
        const int nb = a.size() > 2 ? atoi(a[2].c_str()) : 3000;   // [BYTES]: 0 = an empty file
        for (int i = 0; i < nb; i++) fputc((i * 37 + 11) & 0xFF, w);
        fclose(w);
        return true;
    }
    if (c == "sdgen") {   // sdgen NAME SECONDS [SILENCE [RATE]] (RATE: 44100 by default): a long mono WAV on the test card, 200 Hz + 50 Hz every 5 s (where a window sits), each 5 s rising; then SILENCE s of silence
        if (!need(3)) return false;
        const char* root = getenv("GRVEP_SD_ROOT");
        if (!root) { printf("  !!   l.%d: sdgen needs the test SD card\n", L.no); return false; }
        std::string fn = std::string(root) + "/" + a[1];
        for (size_t k = fn.find('/', strlen(root) + 1); k != std::string::npos; k = fn.find('/', k + 1))
            simMkdir(fn.substr(0, k).c_str(), 0755);   // NAME may be in folders (sample/KIT/a.wav)
        FILE* w = fopen(fn.c_str(), "wb");
        if (!w) { printf("  !!   l.%d: cannot write %s\n", L.no, fn.c_str()); return false; }
        const uint32_t rate = a.size() > 4 ? (uint32_t)atoi(a[4].c_str()) : 44100, n = (uint32_t)(atof(a[2].c_str()) * rate);
        const uint32_t nsil = a.size() > 3 ? (uint32_t)(atof(a[3].c_str()) * rate) : 0, bytes = (n + nsil) * 2;
        auto u32 = [&](uint32_t v) { fwrite(&v, 4, 1, w); };
        auto u16 = [&](uint16_t v) { fwrite(&v, 2, 1, w); };
        fwrite("RIFF", 1, 4, w); u32(36 + bytes); fwrite("WAVEfmt ", 1, 8, w); u32(16); u16(1); u16(1);
        u32(rate); u32(rate * 2); u16(2); u16(16); fwrite("data", 1, 4, w); u32(bytes);
        double ph = 0.0;
        for (uint32_t i = 0; i < n; i++) {
            const double f = 200.0 + 50.0 * (i / (5 * rate));
            ph += 2.0 * M_PI * f / rate;
            const double env = 0.25 + 0.75 * (double)(i % (5 * rate)) / (5 * rate);   // a ramp per 5 s: something to see zoomed
            const int16_t v = (int16_t)(12000.0 * env * sin(ph));
            fwrite(&v, 2, 1, w);
        }
        for (uint32_t i = 0; i < nsil; i++) { const int16_t z = 0; fwrite(&z, 2, 1, w); }
        fclose(w);
        simtRelistSd();
        return true;
    }
    if (c == "sleep") {   // real time, no audio (background loading)
        if (!need(2)) return false;
        usleep((useconds_t)(atof(a[1].c_str()) * 1000));
        // Under "realtime on", the pause must not leave the rendering behind the wall clock: it would then catch up as
        // fast as it can, past what the loader task streams in time (a far start of a long sample stayed silent).
        if (g_realtime) g_rtAudioSec += atof(a[1].c_str()) / 1000.0;
        return true;
    }
    if (c == "micwhite") { if (!need(2)) return false; g_micWhite = atof(a[1].c_str()); g_micUsed = true; return true; }   // micwhite AMP (RMS, 0: off)
    if (c == "micspike") { if (!need(3)) return false; g_micSpike = atof(a[1].c_str()); g_micSpikeHz = atof(a[2].c_str()); g_micUsed = true; return true; }
    if (c == "micdrop")  { if (!need(2)) return false; g_micDrop = atoi(a[1].c_str()); return true; }                        // micdrop N (0: off)
    if (c == "batt")    { if (!need(2)) return false; g_testBattV = (float)atof(a[1].c_str()); return true; }   // batt V: the battery's voltage (0: the real reading)
    if (c == "hcreport") { simtHpcalReport([](const char* l) { printf("  ..   HPREP %s\n", l); }); return true; }   // HP's report (as the bridge's)
    if (c == "hcset")   { if (!need(3)) return false; simtHpcalSet(atoi(a[1].c_str()), (float)atof(a[2].c_str())); return true; }   // hcset BAND DB (-1: all): HP's EQ live, not saved
    if (c == "spkloop") { if (!need(3)) return false; g_spkLoopDb = atof(a[1].c_str()); g_spkLoopHz = atof(a[2].c_str()); g_spkLoopGain = a.size() > 3 ? pow(10.0, atof(a[3].c_str()) / 20.0) : 1.0; return true; }   // spkloop DB HZ [GAIN_DB] (0 0: off)
    if (c == "micinr")  { if (!need(3)) return false; g_micRHz = atof(a[1].c_str()); g_micRAmp = atof(a[2].c_str()); g_micUsed = true; return true; }   // micinr FREQ AMP: the right channel (AMP -1: the left's)
    if (c == "micin")   { if (!need(3)) return false; g_micHz = atof(a[1].c_str()); g_micAmp = atof(a[2].c_str()); g_micUsed = true; return true; }   // micin FREQ AMP (0: off)
    if (c == "stall")   { if (!need(2)) return false; g_stallBlocks = lround(atof(a[1].c_str()) * kSampleRate / 1000.0 / kFrames); return true; }
    if (c == "wait")    { if (!need(2)) return false; waitMs(atof(a[1].c_str())); return true; }
    if (c == "readfail") { if (!need(2)) return false; audioTestReadFail(atoi(a[1].c_str()), a.size() > 2 ? atoi(a[2].c_str()) : 0); return true; }   // readfail N [SKIP]: N of the sampler's card reads fail, after SKIP good ones
    if (c == "loadfail") { if (!need(2)) return false; audioTestLoadFail(atoi(a[1].c_str())); return true; }   // loadfail N: the next N sample loads fail
    if (c == "monoout") { if (!need(2)) return false; simtMonoOut(atoi(a[1].c_str()) ? 1 : 0, true); return true; }   // monoout 0|1: PARAM's CANAUX AUDIO
    if (c == "recfmt") { if (!need(3)) return false; simtRecFmt(atoi(a[1].c_str()), atoi(a[2].c_str())); return true; }   // recfmt 1|2 HZ: PARAM's REC CANAUX / FREQUENCE
    if (c == "writefail") { if (!need(2)) return false; g_simSdWriteFail = atoi(a[1].c_str()); return true; }   // writefail N: the next N card writes fail
    if (c == "sdlatency") { if (!need(2)) return false; g_simSdReadUs = (uint32_t)atoi(a[1].c_str()); return true; }
    if (c == "measure") { g_win = Stats{}; g_urBase = audioSmpUnderruns(); g_rdBase = audioSmpReads(); g_clkOutBase = g_simMidiClockOut; g_notesOutBase = g_simMidiNotesOut; return true; }
#ifdef GRVEP_HWV2
    if (c == "film") {   // film DIR FPS | film stop: the frames of a presentation video (filmFrame())
        if (!need(2)) return false;
        if (a[1] == "stop") { g_filmEveryUs = 0; if (g_filmIdx) { fclose(g_filmIdx); g_filmIdx = nullptr; } wavStop(); return true; }
        if (a[1] == "note") {   // film note TEXT: a caption from the next frame on (frames.txt: "N frame text")
            std::string t; for (size_t i = 2; i < a.size(); i++) t += (i > 2 ? " " : "") + a[i];
            if (g_filmIdx) fprintf(g_filmIdx, "N %d %s\n", g_filmN, t.c_str());
            return true;
        }
        if (!need(3)) return false;
        g_filmDir = a[1][0] == '/' ? a[1] : g_scriptDir + "/" + a[1];
        simMkdir(g_filmDir.c_str(), 0755);
        g_filmIdx = fopen((g_filmDir + "/frames.txt").c_str(), "w");
        if (!g_filmIdx) { printf("  !!   l.%d: cannot write %s\n", L.no, g_filmDir.c_str()); return false; }
        g_filmN = 0; g_filmEveryUs = 1e6 / atof(a[2].c_str()); g_filmNextUs = (double)g_simVirtualUs;
        wavStop();   // the sound from the same moment (DIR/audio.wav)
        g_wav = fopen((g_filmDir + "/audio.wav").c_str(), "wb"); g_wavFrames = 0;
        if (g_wav) wavHeader(g_wav, 0);
        return true;
    }
    if (c == "screen" && a.size() >= 3 && a[1] == "ppm") {   // screen ppm FILE: the screen in its colours (include/grv_color.h), a P6 PPM
        std::string path = a[2][0] == '/' ? a[2] : g_scriptDir + "/" + a[2];
        simtRedraw();
        const uint8_t* b = oled.getBufferPtr();
        FILE* f = fopen(path.c_str(), "wb");
        if (!f) { printf("  !!   cannot write %s\n", path.c_str()); return false; }
        fprintf(f, "P6\n128 160\n255\n");
        for (int y = 0; y < 160; y++)
            for (int x = 0; x < 128; x++) {
                const uint32_t rgb = colPixelRgb(x, y, (b[(y / 8) * 128 + x] >> (y & 7)) & 1);
                const uint8_t px[3] = {(uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb};
                fwrite(px, 1, 3, f);
            }
        fclose(f);
        return true;
    }
#endif
    if (c == "oled" || c == "screen") {
        // oled save f.pbm | oled check f.pbm (golden image: created on first run, compared after): the modes' 128 x 128;
        // screen save|check: the whole screen (HWV2: 128 x 160, with its status strip)
        if (!need(3)) return false;
        const int rows = c == "screen" ? (int)oled.getBufferTileHeight() * 8 : 128;
        std::string path = a[2][0] == '/' ? a[2] : g_scriptDir + "/" + a[2];
#ifdef GRVEP_HWV2
        if (const char* dd = getenv("GRV_COLDUMP")) {   // the screen in its colours at each golden, for comparing two builds' colours
            static int n = 0;
            const uint8_t* b = oled.getBufferPtr();
            std::string nm = a[2]; for (char& ch : nm) if (ch == '/') ch = '_';
            char fn[512]; snprintf(fn, sizeof fn, "%s/%s_%03d_%s.ppm", dd, g_scriptName.c_str(), n++, nm.c_str());
            if (FILE* f = fopen(fn, "wb")) {
                fprintf(f, "P6\n128 160\n255\n");
                for (int y = 0; y < 160; y++) for (int x = 0; x < 128; x++) {
                    const uint32_t rgb = colPixelRgb(x, y, (b[(y / 8) * 128 + x] >> (y & 7)) & 1);
                    const uint8_t px[3] = {(uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb};
                    fwrite(px, 1, 3, f);
                }
                fclose(f);
            }
        }
        {   // a screen that differs on HWV2 by design (its battery, its board's lines) has its own golden: golden/hwv2/NAME next to NAME
            const size_t sl = path.rfind('/');
            const std::string alt = path.substr(0, sl + 1) + "hwv2/" + path.substr(sl + 1);
            struct stat st;
            if (stat(alt.c_str(), &st) == 0) path = alt;
        }
#endif
        simtRedraw();
        if (a[1] == "save") { dumpOled(path.c_str(), rows); return true; }
        if (a[1] != "check") { printf("  !!   l.%d: %s save|check <file>\n", L.no, c.c_str()); return false; }
        std::string cur = oledPbm(rows);
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) {
            FILE* w = fopen(path.c_str(), "wb");
            if (w) { fwrite(cur.data(), 1, cur.size(), w); fclose(w); }
            report(w != nullptr, L.no, c + " check " + a[2] + "  (golden created)");
            return true;
        }
        std::string ref; char b[4096]; size_t n;
        while ((n = fread(b, 1, sizeof(b), f)) > 0) ref.append(b, n);
        fclose(f);
        int diff = 0;
        for (size_t i = 0; i < cur.size() && i < ref.size(); i++) if (cur[i] != ref[i]) diff++;
        if (cur.size() != ref.size()) diff += 1 + (int)(cur.size() > ref.size() ? cur.size() - ref.size() : ref.size() - cur.size());
        if (diff) dumpOled((path + ".actual.pbm").c_str(), rows);
        char m[256]; snprintf(m, sizeof(m), "%s check %s  (%d pixel(s) differ%s)", c.c_str(), a[2].c_str(), diff, diff ? ", see .actual.pbm" : "");
        report(diff == 0, L.no, m);
        return true;
    }
    if (c == "wav") {
        if (!need(2)) return false;
        if (a[1] == "stop") { wavStop(); return true; }
        if (!need(3)) return false;
        wavStop();
        g_wav = fopen(a[2].c_str(), "wb"); g_wavFrames = 0;
        if (!g_wav) { printf("  !!   l.%d: cannot write %s\n", L.no, a[2].c_str()); return false; }
        wavHeader(g_wav, 0);
        return true;
    }
    if (c == "expect") {
        if (!need(4)) return false;
        const std::string& what = a[1]; const std::string& op = a[2];
        char buf[256];
        if (what == "mode") {
            bool ok = (op == "==") == (strcasecmp(simtModeName(), a[3].c_str()) == 0);
            snprintf(buf, sizeof(buf), "mode %s %s  (is %s)", op.c_str(), a[3].c_str(), simtModeName());
            report(ok, L.no, buf); return true;
        }
        if (what == "fxorder") {
            char ord[128]; simtFxOrder(ord, sizeof(ord));
            std::string want = a[3] == "-" ? "" : a[3];
            bool ok = (op == "==") == (strcasecmp(ord, want.c_str()) == 0);
            snprintf(buf, sizeof(buf), "fxorder %s %s  (is %s)", op.c_str(), a[3].c_str(), ord[0] ? ord : "-");
            report(ok, L.no, buf); return true;
        }
        double ref = atof(a[3].c_str()), v;
        if      (what == "rms")    v = winRms();
        else if (what == "peak")   v = g_win.peak;
        else if (what == "rmsr")   v = g_win.count ? sqrt(g_win.sumSqR / g_win.count) : 0;   // the right channel's RMS
        else if (what == "side")   v = g_win.count ? sqrt(g_win.sideSq / g_win.count) : 0;   // L - R's RMS (0: mono)
        else if (what == "clip")   v = (double)g_win.clips;
        else if (what == "bright") v = winBright();
        else if (what == "hz")     v = zcHz();
        else if (what == "jump")   v = g_win.jump;
        else if (what == "fine")   v = g_win.count ? 100.0 * g_win.fine / g_win.count : 0.0;   // % of samples below 8 bits
        else if (what == "underruns") v = (double)(audioSmpUnderruns() - g_urBase);
        else if (what == "smpconvs") v = (double)audioSmpConversions();   // the conversions started since the boot
        else if (what.compare(0, 3, "pst") == 0) {   // PISTES: pston pstproj psttrk pstkind pstgate pstlive pstedit pstheard pstmute pstpat
            static const char* const kP[10] = {"on", "proj", "trk", "kind", "gate", "live", "edit", "heard", "mute", "pat"};
            for (int i = 0; i < 10; i++) if (what.substr(3) == kP[i]) v = simtTracks(i);
        }
        else if (what.compare(0, 3, "jam") == 0) {   // JAM: jamstyle jamx jamy jamkit jampat jamhits jamlevel jamlast
            static const char* const kJ[11] = {"style", "x", "y", "kit", "pat", "hits", "level", "last", "state", "save", "filled"};
            for (int i = 0; i < 11; i++) if (what.substr(3) == kJ[i]) v = simtJam(i);
        }
        else if (what == "odpreset") v = simtOnde(0);        // ONDE: the preset, the module, its voices, the presets, the fold now, odparN (x 1000)
        else if (what == "odmod")    v = simtOnde(1);
        else if (what == "odlist")   v = simtOnde(5);
        else if (what == "odcompass") v = simtOnde(6);       // B3 held: 1 + the mutations made (0: closed)
        else if (what == "odpat")    v = ondeseq::simtRackSeq(0);
        else if (what == "odvoices") v = simtOnde(2);
        else if (what == "odpresets") v = simtOnde(3);
        else if (what == "odfold")   v = simtOnde(4);
        else if (what.compare(0, 5, "odpar") == 0) v = simtOnde(100 + atoi(what.c_str() + 5));
        else if (what == "odseqlen") v = ondeseq::simtRackSeq(1);
        else if (what == "odseqnotes") v = ondeseq::simtRackSeq(2);
        else if (what == "frzonde") v = simtFrz(10);
        else if (what.compare(0, 3, "frz") == 0) {   // the tracks' cache: frzfm1.. (FRP_*: 0 live 1 recording 2 ready 3 heard 4 warming 5 given back), frzon, frzkb, frzswaps, frzmode
            static const char* const kF[10] = {"fm1", "dx7", "rack", "serum", "siren", "drums", "on", "kb", "swaps", "mode"};
            for (int i = 0; i < 10; i++) if (what.substr(3) == kF[i]) v = simtFrz(i);
        }
        else if (what == "smpretries") v = (double)audioSmpRetries();      // the loader's automatic retries since the boot
        else if (what == "smpreads")  v = (double)(audioSmpReads() - g_rdBase);   // the streams' card reads since measure
        else if (what == "overlay") v = simtOverlay();
        else if (what == "menu")    v = simtMenuOpen();
        else if (what == "winstart") { float st, ln; simtSampleWin(&st, &ln); v = st; }
        else if (what == "winlen")   { float st, ln; simtSampleWin(&st, &ln); v = ln; }
        else if (what == "keysloaded") v = simtKeysLoaded();
        else if (what == "keysempty") v = simtKeysEmpty();
        else if (what == "bpm")     v = simtBpm();
        else if (what == "playing") v = simtPlaying();
        else if (what == "steps")   v = simtSeqSteps();
        else if (what == "drumpat") v = simtDrumPat();
        else if (what == "djvurepeat") v = simtDjvuRepeat();
        else if (what == "aleaheads")  v = audioKeysWithHeads(32, 8);   // ALEA_KEY_BASE, ALEA_PADS
        else if (what == "drumpadpitch") v = simtDrumPad(0);
        else if (what == "drumpaddecay") v = simtDrumPad(1);
        else if (what == "drumpadvol")   v = simtDrumPad(2);
        else if (what == "drumpad")      v = simtDrumPad(3);
        else if (what == "drumvel1")   v = simtDrumStep0(0);
        else if (what == "drummod1")   v = simtDrumStep0(1);
        else if (what == "drumdec1")   v = simtDrumStep0(2);
        else if (what == "drumpit1")   v = simtDrumStep0(3);
        else if (what == "aleawhole")  v = audioKeysWhole(32, 8);
        else if (what == "punchmode")  v = audioPunchMode();
        else if (what == "filttype")   v = simtFiltType();
        else if (what == "punchrate")  v = audioPunchRate();
        else if (what == "punchloopms") v = audioPunchLoopFrames() * 1000.0 / (double)ENGINE_SR;
        else if (what == "clearask")   v = simtClearAsk();
        else if (what == "rsask")      v = simtResetAsk();   // F4 held: the factory sounds asked (1)
        else if (what == "sirennote")  v = simtSiren(6);
        else if (what == "mplevel")    v = simtMpc(24);
        else if (what.rfind("feknob", 0) == 0 && what.size() == 7) v = audioFeKnobValue(what[6] - '0', (int)simtSeqLong(23));   // feknobK: the shown track's knob K
        else if (what == "drumjoyhits")  v = simtDrumJoy(0);
        else if (what == "drumjoysemi")  v = simtDrumJoy(1);
        else if (what == "drumjoydiv") v = simtDrumJoy(2);
        else if (what == "fm1len") v = simtSeqLong(0);
        else if (what == "sirenvoices") v = simtSiren(0);
        else if (what == "sirenpat")    v = simtSiren(1);
        else if (what == "sirensteps")  v = simtSiren(2);
        else if (what == "sirenpage")   v = simtSiren(3);
        else if (what == "sirenpad")    v = simtSiren(4);
        else if (what == "sirenrec")    v = simtSiren(5);
        else if (what == "sirenspg")    v = simtSiren(7);   // B1's steps' page (1-based)
        else if (what == "sirenlen")    v = simtSiren(8);
        else if (what == "sirenstep")   v = simtSiren(9);   // the step played last
        else if (what == "sirendepth")  v = simtSiren(10);  // the picked siren's PROF (LFO depth, semitones) x 100
        else if (what == "d2pat") v = dx2::simtDrums2(0);     // DRUMS2 (2026-12-22): its pattern, picked drum, its steps, length, hits, model
        else if (what == "d2sel") v = dx2::simtDrums2(1);
        else if (what == "d2steps") v = dx2::simtDrums2(2);
        else if (what == "d2len") v = dx2::simtDrums2(3);
        else if (what == "d2hits") v = dx2::simtDrums2(8);
        else if (what == "d2model") v = dx2::simtDrums2(15);
        else if (what == "acvoices") v = audioAcouSounding();   // the ACOUSTIC engine's voices sounding
        else if (what == "dxpat") v = simtDrums2(0);
        else if (what == "dxsel") v = simtDrums2(1);
        else if (what == "dxsteps") v = simtDrums2(2);
        else if (what == "dxlen") v = simtDrums2(3);
        else if (what == "dxpage") v = simtDrums2(4);
        else if (what == "dxsnd") v = simtDrums2(5);
        else if (what == "dxarm") v = simtDrums2(6);
        else if (what == "dxalt1") v = simtDrums2(7);
        else if (what == "dxhits") v = simtDrums2(8);
        else if (what == "dxbank") v = simtDrums2(9);
        else if (what == "dxmute") v = simtDrums2(10);
        else if (what == "dxrec") v = simtDrums2(11);
        else if (what == "dxpitch1") v = simtDrums2(12);
        else if (what == "dxlocks") v = simtDrums2(13);
        else if (what == "dxmodel") v = simtDrums2(14);
        else if (what == "dxmod") v = simtDrums2(15);       // the picked drum's model, one list (0-7 DRUMS, 8-14 METAL, 15-30 MACHINE, 31 SAMPLE)
        else if (what == "dxcond1") v = simtDrums2(16);
        else if (what == "dxgroove") v = simtDrums2(17);
        else if (what == "dxdrift") v = simtDrums2(18);
        else if (what == "dxsmpready") v = simtDrums2(19);
        else if (what == "dxcondskip") v = simtDrums2(20);
        else if (what == "dxoff") v = (int)simtDrums2(21) - 1000;
        else if (what == "dxsmps") v = simtDrums2(22);
        else if (what == "dxdrawing") v = simtDrums2(23);
        else if (what == "dxhist") v = simtDrums2(24);
        else if (what == "dxheld") v = simtDrums2(26);
        else if (what == "dxjoyhits") v = simtDrums2(27);   // the joystick's burst: its hits since boot, its rate (hits a beat)
        else if (what == "dxjoydiv") v = simtDrums2(28);
        else if (what == "dxfilled") v = simtDrums2(29);    // the pattern playing holds a step
        else if (what == "dxpoly") v = simtDrums2(30);      // DRUMS's POLY (2026-12-18): on, the picked drum's base, its hits, its step (1-based)
        else if (what == "dxpyrate") v = simtDrums2(31);
        else if (what == "dxpyhits") v = simtDrums2(32);
        else if (what == "dxpystep") v = simtDrums2(33);
        else if (what == "songn") v = simtGestSong(0);      // GEST's SONG: scenes, cursor (1-based), scene playing (1-based, 0 off), cursor's bars, play mode
        else if (what == "songcur") v = simtGestSong(1);
        else if (what == "songpos") v = simtGestSong(2);
        else if (what == "songbars") v = simtGestSong(3);
        else if (what == "gestmode") v = simtGestSong(4);
        else if (what == "dxdpitch") v = (int)simtDrums2(25) - 100;
        else if (what == "pypat") v = simtPoly(0);
        else if (what == "pysel") v = simtPoly(1);
        else if (what == "pyhitsn") v = simtPoly(2);
        else if (what == "pylen") v = simtPoly(3);
        else if (what == "pyrate") v = simtPoly(4);
        else if (what == "pyalt") v = simtPoly(5);
        else if (what == "pysnd") v = simtPoly(6);
        else if (what == "pyhits") v = simtPoly(7);
        else if (what == "pypage") v = simtPoly(8);
        else if (what == "pyrec") v = simtPoly(9);
        else if (what == "pypadhits") v = simtPoly(10);
        else if (what == "pystep") v = simtPoly(11);
        else if (what == "mploop") v = simtMpc(0);
        else if (what == "mpev") v = simtMpc(1);
        else if (what == "mphits") v = simtMpc(2);
        else if (what == "mpsel") v = simtMpc(3);
        else if (what == "mppage") v = simtMpc(4);
        else if (what == "mprec") v = simtMpc(5);
        else if (what == "mpquant") v = simtMpc(6);
        else if (what == "mpbars") v = simtMpc(7);
        else if (what == "mprollhits") v = simtMpc(8);
        else if (what == "mprelhits") v = simtMpc(9);
        else if (what == "mpfx") v = simtMpc(10);
        else if (what == "mptake") v = simtMpc(11);
        else if (what == "mprel") v = simtMpc(12);
        else if (what == "mpbank" || what == "mpmetro") v = simtMpc(13);
        else if (what == "arenafree") v = (double)audioArenaLargestFree() / 1024.0;   // the shared arena's largest free block, KB
        else if (what == "randhits") v = simtFxRandHits();   // RAND (the FX library): the draws since boot
        else if (what == "flcell")  v = simtFxLib(0);        // MODE_FXLIB: the cell picked, its FX, the library's size, USINE asked
        else if (what == "flfx")    v = simtFxLib(1);
        else if (what == "fxcount") v = simtFxLib(2);
        else if (what == "flask")   v = simtFxLib(3);
        else if (what.rfind("fxgrid", 0) == 0 && what.size() > 6) v = simtFxGrid(atoi(what.c_str() + 6) - 1);   // fxgridN: cell N's FX
        else if (what == "fxsel") v = simtFxSel();
        else if (what == "fxpage") v = simtFxPage();   // F3: the picked cell's page (0..), 2026-12-23
        else if (what == "xfup")    v = simtXf(0);
        else if (what == "xfdl")    v = simtXf(1);
        else if (what == "xferr")   v = simtXf(2);
        else if (what == "xfdirs")  v = simtXf(3);
        else if (what == "xffiles") v = simtXf(4);
        else if (what == "xfon")    v = simtXf(5);
        else if (what == "xfpathok") v = simtXf(6);
        else if (what == "xfjson")  v = simtXf(7);
        else if (what == "xfgot")   v = g_xfGot;
        else if (what.rfind("rackv", 0) == 0 && what.size() > 6 && isdigit((unsigned char)what.back())) v = simtRackValGet(what.substr(5, what.size() - 6).c_str(), what.back() - '0');   // rackvCODEp: the last such module's value p x 1000
        else if (what.rfind("fxv", 0) == 0 && what.size() > 4) v = simtFxVal(what.substr(3, what.size() - 4).c_str(), what.back() - '0');   // fxvNAMEp: the FX's param p x 1000
        else if (what == "mplastt") v = (int)simtMpc(14) - 1;
        else if (what == "mprunhits") v = simtMpc(15);
        else if (what == "mpsnd") v = simtMpc(16);          // B3's sound page
        else if (what == "mpdrum") v = (int)simtMpc(17) - 1; // B3's drum (DRUMS's 0..15, -1 none)
        else if (what == "mpdamp") v = simtMpc(18);    // the open cymbals' dampings played at a charley's release
        else if (what == "mplastdrum") v = (int)simtMpc(23) - 1;   // the last DRUMS / DRUMS2 drum a hit played (-1 none)
        else if (what == "metvoices") v = audioMetalSounding();   // METAL engine voices sounding
        else if (what == "metcap") v = metalCap();                // the METAL voices the load governor allows now
        else if (what == "sepreset") v = simtSerum(0);             // SERUM (2026-12-22): the preset, the page, its voices, the presets' count
        else if (what == "sepage") v = simtSerum(1);
        else if (what == "secell") v = simtSerum(4);   // (2026-12-25: the module cursor; sepage its page)
        else if (what == "sevoices") v = simtSerum(2);
        else if (what == "secap") v = audioSerumCap();             // the voices the load governor allows SERUM now
        else if (what == "sepresets") v = simtSerum(3);
        else if (what.rfind("separ", 0) == 0 && what.size() > 5) v = simtSerum(100 + atoi(what.c_str() + 5));   // separN: param N x 1000
        else if (what == "sqpat") v = serseq::simtRackSeq(0);     // SERUM's sequencer: as rk*
        else if (what == "sqlen") v = serseq::simtRackSeq(1);
        else if (what == "sqnotes") v = serseq::simtRackSeq(2);
        else if (what == "sqrec") v = serseq::simtRackSeq(3);
        else if (what == "sqcursor") v = serseq::simtRackSeq(4);
        else if (what == "sqsounding") v = serseq::simtRackSeq(6);
        else if (what == "sqqueued") v = serseq::simtRackSeq(7);
        else if (what == "accap") v = audioAcouCap();             // the ACOUSTIC voices (DRUMS2) the load governor allows now
        else if (what == "cyamp1") v = simtMpc(19);      // charley 1..4's open voice, its envelope x 1000 (0: silent)
        else if (what == "cyamp2") v = simtMpc(20);
        else if (what == "cyamp3") v = simtMpc(21);
        else if (what == "cyamp4") v = simtMpc(22);
        else if (what == "genegen") v = simtGene(0);   // GENE (src/modes/gene.inc): generation, current, its fitness, notes, drum hits, GEL, page, votes, FM1 / DX7 loaded, bars, mutes, best, mean, children, asked
        else if (what == "genecur") v = simtGene(1);
        else if (what == "genefit") v = simtGene(2);
        else if (what == "genenotes") v = simtGene(3);
        else if (what == "genedrums") v = simtGene(4);
        else if (what == "genegel") v = simtGene(5);
        else if (what == "genepage") v = simtGene(6);
        else if (what == "genevotes") v = simtGene(7);
        else if (what == "genefm") v = simtGene(8);
        else if (what == "genedx") v = simtGene(9);
        else if (what == "genebars") v = simtGene(10);
        else if (what == "genefollow") v = simtGene(11);   // the rows following GENE (bits: DRUMS FM1 DX7)
        else if (what == "genebest") v = simtGene(12);
        else if (what == "genemean") v = simtGene(13);
        else if (what == "genechild") v = simtGene(14);
        else if (what == "genewant") v = simtGene(15);
        else if (what == "genecol") v = simtGene(16);      // the write column (1-based; patterns 5..8)
        else if (what == "genekept") v = simtGene(17);     // the kept columns (bits)
        else if (what == "genesel") v = simtGene(18);
        else if (what == "genedxpat") v = simtGene(19);    // DRUMS / FM1 / DX7's pattern (1-based)
        else if (what == "genefmpat") v = simtGene(20);
        else if (what == "genedx7pat") v = simtGene(21);
        else if (what == "genefmnotes") v = simtGene(22);  // the bass notes written in the write column (genenotes: DX7's)
        else if (what == "genemute") v = simtGene(23);     // the lanes muted (bits: DRUMS BASSE MELODIE ACCORDS)
        else if (what == "genemuts") v = simtGene(24);     // the keys' mutations
        else if (what == "geneundo") v = simtGene(25);     // the mutations ANNULER can undo
        else if (what == "loopstate") v = simtLoop(0);
        else if (what == "looplayers") v = simtLoop(1);
        else if (what == "loopsamples") v = simtLoop(2);
        else if (what == "loopspeed") v = simtLoop(3);
        else if (what == "loopsrc") v = simtLoop(4);
        else if (what == "looplen") v = simtLoop(5);
        else if (what == "loopmon") v = simtLoop(6);
        else if (what == "looppos") v = (int32_t)simtLoop(7);
        else if (what == "loopsounding") v = simtLoop(8);
        else if (what == "parsel")      v = simtParam(0);
        else if (what == "parbpm")      v = simtParam(1);
        else if (what == "parhp")       v = simtParam(18);
        else if (what == "parhi")       v = (int32_t)simtParam(19);
        else if (what == "parmid")      v = (int32_t)simtParam(20);
        else if (what == "pareq")       v = simtParam(21);   // PARAM's EQ page (0 none, 1 SPK, 2 JACK), its line, the A/B, the EQ playing (0 SPK 1 JACK)
        else if (what == "pareqline")   v = simtParam(22);
        else if (what == "pareqab")     v = simtParam(23);
        else if (what == "pareqlive")   v = simtParam(24);
        else if (what == "parspkon")    v = simtParam(25);
        else if (what == "parjkon")     v = simtParam(26);
        else if (what == "parjklo")     v = (int32_t)simtParam(27);
        else if (what == "parjkmid")    v = (int32_t)simtParam(28);
        else if (what == "parjkhi")     v = (int32_t)simtParam(29);
        else if (what == "parjkhp")     v = simtParam(30);
        else if (what == "parspkmidhz") v = simtParam(31);
        else if (what == "parcal")      v = simtParam(32);
        else if (what == "parvol")      v = simtParam(2);
        else if (what == "parqual")     v = simtParam(3);
        else if (what == "rate")        v = audioSampleRate();
        else if (what == "parui")       v = simtParam(4);
        else if (what == "menutab")     v = simtParam(5);
        else if (what == "menutabs")    v = simtParam(16);
        else if (what == "menucols")    v = simtParam(17);
        else if (what == "themesprites") v = simtThemeSprites();
        else if (what == "menuitem")    v = simtParam(6);
        else if (what == "parsave")     v = simtParam(7);
        else if (what == "pargvol")     v = simtParam(8);   // the global volume now, % of unity
        else if (what == "parbright")   v = simtParam(9);   // the brightness, %
        else if (what == "parkeys")     v = simtParam(10);
        else if (what == "parpots")     v = simtParam(11);
        else if (what == "parlang")     v = simtParam(12);
        else if (what == "partheme")    v = simtParam(13);
        else if (what == "parout") v = simtParam(14);
        else if (what == "parboost") v = simtParam(15);
        else if (what == "recch")    v = simtParam(60);   // the WAVs recorded: channels, rate in Hz (PARAM, 2026-12-25)
        else if (what == "recrate")  v = simtParam(61);
        else if (what == "parmono")  v = simtParam(62);   // the output: 0 stereo 1 mono (PARAM's CANAUX AUDIO, 2026-12-27)
        else if (what == "fm1pos") v = simtSeqLong(1);
        else if (what == "fm1page") v = simtSeqLong(2);
        else if (what == "fm1pat") v = simtSeqLong(3);
        else if (what == "hcmeas")     v = simtHpcal(0);   // HP: a measurement done (1), the EQ's lowest band (dB x 10), its frequency, the EQ on,
        else if (what == "hceqmin")    v = simtHpcal(1);   //     the check's largest |deviation| 400 Hz - 6 kHz (dB x 10), the sweep running, a check done
        else if (what == "hceqminhz")  v = simtHpcal(2);
        else if (what == "hceqon")     v = simtHpcal(3);
        else if (what == "hcvermax")   v = simtHpcal(4);
        else if (what == "hcstate")    v = simtHpcal(5);
        else if (what == "hcgain")     v = simtHpcal(8);
        else if (what == "hcver")      v = simtHpcal(6);
        else if (what == "hcmeasmax")  v = simtHpcal(7);
        else if (what == "gestdx7pat") v = simtSeqLong(20);   // GEST: DX7's pattern (1..8), the cell picked (sequencer 0 DRUMS 1 303 2 FM1 4 DX7, pattern 1..8), FM1 / DX7 shown
        else if (what == "gestsel")    v = simtSeqLong(21);
        else if (what == "gestcol")    v = simtSeqLong(22);
        else if (what == "fmed")       v = simtSeqLong(23);
        else if (what == "gestfm1pat") v = simtSeqLong(24);
        else if (what == "midisel")    v = simtSeqLong(25);   // MIDI: its CC page's line + 1 (0: closed)
        else if (what == "midioct")    v = simtSeqLong(26);
        else if (what == "midiheld")   v = simtSeqLong(27);
        else if (what == "fm1notes") v = simtSeqLong(4);
        else if (what == "fm1allnotes") v = simtSeqLong(6);
        else if (what == "fm1order") v = simtSeqLong(8);
        else if (what == "fm1view") v = simtSeqLong(5);
        else if (what == "seqlen")    v = simtSeqLen();
        else if (what == "autolanes") v = simtAuto(0);   // the automation (PLAY held + a knob): its lanes, recording, the newest's bars / kind
        else if (what == "autorec")   v = simtAuto(1);
        else if (what == "autobeats") v = simtAuto(2);
        else if (what == "autokind")  v = simtAuto(3);
        else if (what == "autojoytune")  v = simtAuto(8);   // METAL's joystick: 1000 + tenths of a semitone
        else if (what == "autojoydecay") v = simtAuto(9);   // ... the length factor x 1000
        else if (what.compare(0, 8, "autonorm") == 0) v = simtAuto(3 + atoi(what.c_str() + 8));   // autonorm1..4: K1..K4's place x 1000     // the 16-step sequencers' pattern length (8 / 16)   // the screen's rows of 8
        else if (what == "dlytyp") v = simtDelayType();         // DELAY's type, 0 CLEAN 1 TAPE 2 RESO 3 PING PONG
        else if (what == "fxlfoparam") v = simtFxLfoParam();   // FX > LFO: the parameter modulated (1-based, 0 closed)
        else if (what == "noisesize")  v = simtNoise(0);     // MODE_NOISE: the grain (px), palette / shape (1-based), speed (%), frozen, info, the canvas's hash
        else if (what == "noisepal")   v = simtNoise(1);
        else if (what == "noiseshape") v = simtNoise(2);
        else if (what == "noisespeed") v = simtNoise(3);
        else if (what == "noisefrozen") v = simtNoise(4);
        else if (what == "noiseinfo")  v = simtNoise(5);
        else if (what == "noisehash")  v = simtNoise(6);
        else if (what == "photoon")   v = simtPhoto(0);    // MEDIA's photo (HWV2): shown, decoded, its size, turned, slideshow, its hash, its place, the centre pixel
        else if (what == "photook")   v = simtPhoto(1);
        else if (what == "photow")    v = simtPhoto(2);
        else if (what == "photoh")    v = simtPhoto(3);
        else if (what == "photorot")  v = simtPhoto(4);
        else if (what == "photoslide") v = simtPhoto(5);
        else if (what == "photohash") v = simtPhoto(6);
        else if (what == "photoidx")  v = simtPhoto(7);
        else if (what == "photopx")   v = simtPhoto(8);
        else if (what == "photozoom") v = simtPhoto(10);   // (16ths)
        else if (what == "photocx")   v = simtPhoto(11);
        else if (what == "photocy")   v = simtPhoto(12);
        else if (what == "photojob")  v = simtPhoto(9);
        else if (what == "fm1rec") v = simtSeqLong(10);
        else if (what == "fm1maxlen") v = simtSeqLong(7);
        else if (what == "fm1cursor") v = simtSeqLong(11);
        else if (what == "fm1instno") v = simtSeqLong(16);   // FM1's instrument (1-based)
        else if (what == "dxvoices") v = audioDxVoicesActive();   // the DX7 engine's voices sounding
        else if (what == "dxcap") v = audioDxVoiceCap();          // the DX7's voices allowed now (lowered under load)
        else if (what == "fecap1") v = audioFeVoiceCap(0);    // FM1's voices allowed now (the load governor, up to 8)
        else if (what == "sideon") v = audioSideActive() ? 1 : 0;   // the second core's jobs in use (the load asked for them)
        else if (what == "fecap2") v = audioFeVoiceCap(1);
        else if (what == "scale") v = simtScale(0);           // GAMME: NoteMap's scale, its tonic, the panel open, its line
        else if (what == "scaleroot") v = simtScale(1);
        else if (what == "scaleopen") v = simtScale(2);
        else if (what == "scaleline") v = simtScale(3);
        else if (what == "potpopup") v = simtPotPopup();
        else if (what == "resets") v = g_resetCount;
        else if (what == "arpopen") v = simtArp(0);
        else if (what == "arpseq") v = simtArp(11);
        else if (what == "arpmode") v = simtArp(1);
        else if (what == "arpnotes") v = simtArp(2);
        else if (what == "arphits") v = simtArp(3);
        else if (what == "arpline") v = simtArp(4);
        else if (what == "arplast") v = simtArp(5);
        else if (what == "arpsnd") v = simtArp(6);
        else if (what == "arprate") v = simtArp(7);
        else if (what == "arpoct") v = simtArp(8);
        else if (what == "arpgate") v = simtArp(9);
        else if (what == "arplatch") v = simtArp(10);
        else if (what == "chord") v = simtChord(0, 0, 0);     // GAMME's chord type, the strum, key RC's notes sounding (chordsndRC), its chord's size (chordnRC)
        else if (what == "strum") v = simtChord(1, 0, 0);
        else if (what.compare(0, 8, "chordsnd") == 0 && what.size() == 10) v = simtChord(2, what[8] - '0', what[9] - '0');
        else if (what.compare(0, 6, "chordn") == 0 && what.size() == 8) v = simtChord(3, what[6] - '0', what[7] - '0');
        else if (what.compare(0, 7, "padnote") == 0 && what.size() == 9) v = simtPadNote(what[7] - '0', what[8] - '0');   // padnoteRC
        else if (what == "pjopen") v = simtProj(0);     // REC (src/project.inc): the panel open
        else if (what == "pjcount") v = simtProj(1);    // the projects on the card (LOAD's list, read again)
        else if (what == "pjnum") v = simtProj(2);      // the panel's folder (Pnnn)
        else if (what == "pjcfg") v = simtProj(3);      // its config saved
        else if (what == "pjshot") v = simtProj(4);     // its screen saved
        else if (what == "pjrec") v = simtProj(5);      // the audio recording
        else if (what == "pjaudio") v = simtProj(6);    // ... its length, 1/100 s
        else if (what == "pjloop") v = simtProj(16);    // REC's one loop: 1 waiting for 0/L, 2 recording
        else if (what == "pjlooplen") v = simtProj(17);
        else if (what == "pjrecn") v = simtProj(18);    // the samples written
        else if (what == "pjloopn") v = simtProj(19);
        else if (what == "pjstems") v = simtProj(20);   // the loop's tracks recording
        else if (what == "pjstemskept") v = simtProj(21);   // ... kept at its end
        else if (what == "pjcopy") v = simtProj(22);    // a config's sounds still to copy into its folder
        else if (what == "pjsounds") v = simtProj(23);  // the open project's sounds (-1: none open)
        else if (what == "pjoutside") v = simtProj(24); // the recordings the modes hold outside it
        else if (what == "pjknob1") v = simtProj(7);    // FM1's K1 (the instrument's own value)
        else if (what == "ldview") v = simtProj(8);     // LOAD (the presets): 1 naming
        else if (what == "lddelask") v = simtProj(9);   // ... SUPPRIMER asked
        else if (what == "ldnum") v = simtProj(10);     // ... the picked folder's number (Pnnn)
        else if (what == "ldnamed") v = simtProj(11);   // ... it has a name
        else if (what == "ldw1") v = simtProj(12);      // ... the naming wheels: the noun's place
        else if (what == "ldw2") v = simtProj(13);      // ... the adjective's
        else if (what == "ldname") v = simtProj(14);    // ... the picked one's name: noun x 1000 + adjective (-1: none)
        else if (what == "ldreq") v = simtProj(15);     // ... the last action done (1 load, 2 delete, 3 name)
        else if (what == "fm1cat") v = simtSeqLong(17);      // its category (1-based)
        else if (what == "probesec")   v = g_probeSec;
        else if (what == "wavch")      v = g_wrCh;
        else if (what == "wavrate")    v = g_wrRate;
        else if (what == "wavseam") v = g_wrSeam; else if (what == "wavstep") v = g_wrStep; else if (what == "wavedge") v = g_wrEdge;
        else if (what == "wavframes")  v = g_wrFrames;
        else if (what == "wavbits")    v = g_wrBits;
        else if (what == "wavok")      v = g_wrOk;
        else if (what == "wavhzl")     v = g_wrHz[0];
        else if (what == "wavhzr")     v = g_wrHz[1];
        else if (what == "wavrmsl")    v = g_wrRms[0];
        else if (what == "wavrmsr")    v = g_wrRms[1];
        else if (what == "clkout")  v = g_simMidiClockOut - g_clkOutBase;
        else if (what == "notesout") v = g_simMidiNotesOut - g_notesOutBase;
        else if (what == "mmc")      v = g_simMidiMMC;
        else if (what == "racknodes") v = simtRackNodes();
        else if (what == "rackkind") v = simtRackInfo(0);    // 0 modular, 1 FM, 2 STRINGS
        else if (what == "rackbr") v = simtRackInfo(1);      // the modules in rows 1-2
        else if (what == "rackrowm") v = simtRackInfo(2);    // the modules in row M
        else if (what == "load")     v = g_simLoad;          // the render's cost on this PC, a share of the block (the board: its audio task's)
        else if (what == "bmtaps")    v = simtBeatMenu(15);   // TAP BPM: the taps counted, the last phase shift (ms), the TAP line selected
        else if (what == "bmtapshift") v = simtBeatMenu(16);
        else if (what == "bmtapline") v = simtBeatMenu(17);
        else if (what == "bmopen")    v = simtBeatMenu(0);   // BEAT (src/beat_menu.inc): the panel open, its line, groove, swing %, human %,
        else if (what == "bmline")    v = simtBeatMenu(1);   // the mode's pattern length, F2's tap waiting
        else if (what == "bmgroove")   v = simtBeatMenu(2);
        else if (what == "bmswing")   v = simtBeatMenu(3);
        else if (what == "bmhuman")   v = simtBeatMenu(4);
        else if (what == "bmlen")     v = simtBeatMenu(5);
        else if (what == "f2wait")    v = simtBeatMenu(6);
        else if (what == "bmmetro")   v = simtBeatMenu(13);   // the metronome's level (%), its clicks since boot
        else if (what == "bmclicks")  v = simtBeatMenu(14);
        else if (what == "bmfactor")  v = simtBeatMenu(7);   // x 1000: the bar's 1st 16th's length (BEAT's groove)
        else if (what == "ledcol")    v = simtBeatMenu(8);    // the note keys' lighting (BEAT's lines 5-7): 0 green 1 blue 2 red 3 rainbow,
        else if (what == "ledact")    v = simtBeatMenu(9);    //  the two levels (%), the keys lit last frame (sounding / to come; -1: not a note mode)
        else if (what == "lednext")   v = simtBeatMenu(10);
        else if (what == "ledactn")   v = simtBeatMenu(11);
        else if (what == "lednextn")  v = simtBeatMenu(12);
        else if (what == "rackprice") v = simtRackInfo(4);   // the rack's price in $ (100 = the CPU; RACK's prices)
        else if (what == "rackselprice") v = simtRackInfo(5);   // the selected module's
        else if (what == "racknv")   v = simtRackInfo(3);    // the rack's voices (cfg.voices; capped with DX sources)
        else if (what == "rackedges") v = simtRackEdges();
        else if (what == "racktgt") v = simtRackTgt();
        else if (what == "racksel") v = simtRackSel();
        else if (what == "rackpage") v = simtRackPage();
        else if (what == "rkpat") v = simtRackSeq(0);
        else if (what == "rklen") v = simtRackSeq(1);
        else if (what == "rknotes") v = simtRackSeq(2);
        else if (what == "rkrec") v = simtRackSeq(3);
        else if (what == "rkcursor") v = simtRackSeq(4);
        else if (what == "rkstep") v = simtRackSeq(5);
        else if (what == "rksounding") v = simtRackSeq(6);
        else if (what == "rkqueued") v = simtRackSeq(7);
        else if (what == "rkmaxlen") v = simtRackSeq(8);
        else if (what.size() == 4 && what.compare(0, 3, "pot") == 0 && what[3] >= '1' && what[3] <= '7') v = simtPotValue((uint8_t)(what[3] - '0'));
        else if (what == "micmon") v = simtMicro(0);
        else if (what == "smqpat") v = simtMicro(40);
        else if (what == "smqn") v = simtMicro(41);
        else if (what == "smqlen") v = simtMicro(42);
        else if (what == "smqrec") v = simtMicro(43);
        else if (what == "smqcur") v = simtMicro(44);
        else if (what == "smqhits") v = simtMicro(45);
        else if (what == "smqmaxlen") v = simtMicro(46);
        else if (what == "micrec") v = simtMicro(1);
        else if (what == "mictakes") v = simtMicro(2);
        else if (what == "micin") v = simtMicro(3);
        else if (what == "micsamples") v = simtMicro(4);
        else if (what == "micpeak") v = simtMicro(5);
        else if (what == "micnf")   v = simtMicro(32);
        else if (what == "micgate")  v = simtMicro(20);   // the noise gate 0 OFF .. 3 FORT
        else if (what == "micnoise") v = simtMicro(21);   // the input's RMS x 10 (samples) before the gate / after it
        else if (what == "micgated") v = simtMicro(22);
        else if (what == "micready") v = simtMicro(6);
        else if (what == "micslot") v = simtMicro(7);
        else if (what == "micpage") v = simtMicro(8);
        else if (what == "micstart") v = simtMicro(9);
        else if (what == "miclen") v = simtMicro(10);
        else if (what == "micsemis") v = simtMicro(11);
        else if (what == "micmode") v = simtMicro(12);
        else if (what == "micshift") v = simtMicro(23);   // the selected key's pitch shift (semitones, the duration kept)
        else if (what == "micbrowse") v = simtMicro(24);  // SAMPL / MICRO: the files open, their line, the play, the queue
        else if (what == "micbrcur") v = simtMicro(25);
        else if (what == "micplaymode") v = simtMicro(26);
        else if (what == "micqueue") v = simtMicro(27);
        else if (what == "micqhead") v = simtMicro(28);
        else if (what == "micisfile") v = simtMicro(29);
        else if (what == "mictakedone") v = simtMicro(60);      // the selected key holds the REC panel's last take (as it ended)
        else if (what == "micbusy") v = simtMicro(61);          // the selected key's file is being recorded
        else if (what == "micnext") v = simtMicro(33);   // the next take's number (MICnnn)
        else if (what == "micretries") v = simtMicro(34);
        else if (what == "micbad") v = simtMicro(47);   // SAMPL: takes thrown away (a write lost, 2026-12-25)   // SAMPL: loads asked again after a failure
        else if (what == "micplayable") v = simtMicro(35);  // SAMPL: keys with a sound, loaded
        else if (what == "micstage") v = simtMicro(38);     // SAMPL: the selected key's load, KLS_* x 1000 + % / KEY_ERR_*
        else if (what == "micretry") v = simtMicro(39);
        else if (what == "micopt") v = simtMicro(30);      // F4's options open, their line
        else if (what == "micoptcur") v = simtMicro(31);
        else if (what == "inrec") v = simtInRec(0);         // RECORD INPUT from a browser: on, its length (1/100 s), the takes made
        else if (what == "inreclen") v = simtInRec(1);
        else if (what == "inrecn") v = simtInRec(2);
        else if (what == "inrecloaded") v = simtIrLoaded();   // the mode's file is a RECORD INPUT take
        else if (what == "micfilled") v = simtMicro(13);
        else if (what == "micarm") v = simtMicro(14);
        else if (what == "micgain") v = simtMicro(15);
        else if (what == "mictone") v = simtMicro(16);
        else if (what == "micscope") v = simtMicro(17);
        else if (what == "micdelask") v = simtMicro(18);
        else if (what == "micboost") v = simtMicro(19);
        else if (what == "sdpathlen") v = simtSdPathLen();
        else if (what == "djview") v = simtDj(11);
        else if (what == "stonezoom") v = simtZoom(0);
        else if (what == "stoneplay") v = simtZoom(1);
        else if (what == "miczoom") v = simtZoom(2);
        else if (what == "micplay") v = simtZoom(3);
        else if (what == "stonestart") v = simtZoom(4);
        else if (what == "stonelen") v = simtZoom(5);
        else if (what == "stonelist") v = simtZoom(6);
        else if (what == "djbpma") v = simtDj(13);
        else if (what == "djbpmb") v = simtDj(14);
        else if (what == "djposa") v = simtDj(15);
        else if (what == "djposb") v = simtDj(16);
        else if (what == "djcursor") v = simtDj(12);
        else if (what == "djplaya") v = simtDj(0);
        else if (what == "djplayb") v = simtDj(1);
        else if (what == "djloada") v = simtDj(2);
        else if (what == "djloadb") v = simtDj(3);
        else if (what == "djzoom") v = simtDj(4);
        else if (what == "djxf") v = simtDj(5);
        else if (what == "djsel") v = simtDj(6);
        else if (what == "djentries") v = simtDj(7);
        else if (what == "midiout") { uint32_t n, l; midiOutStats(&n, &l); v = n; }       // MIDI messages sent
        else if (what == "midilast") { uint32_t n, l; midiOutStats(&n, &l); v = l; }      // the last: status x 65536 + d1 x 256 + d2
        else if (what == "slstate") v = simtSlicer(0);       // 0 nothing 1 loading 2 analysing 3 ready 4 failed
        else if (what.rfind("slcut", 0) == 0 && what.size() == 6) v = simtSlicer(what[5] - '0');   // slcut1..9: slice N's start (ms; 9 the end)
        else if (what == "slmode") v = simtSlicer(10);
        else if (what == "slchoke") v = simtSlicer(11);
        else if (what == "slsel") v = simtSlicer(12);
        else if (what == "slbrowse") v = simtSlicer(13);
        else if (what == "slauto") v = simtSlicer(14);
        else if (what == "sllen") v = simtSlicer(15);
        else if (what == "slcursor") v = simtSlicer(16);
        else if (what == "slrun") v = simtSlicer(20);
        else if (what == "slrunon") v = simtSlicer(21);
        else if (what == "slsteps") v = simtSlicer(22);
        else if (what == "slopt") v = simtSlicer(23);
        else if (what == "sloptcur") v = simtSlicer(24);
        else if (what == "slhelp") v = simtSlicer(25);
        else if (what == "slspd") v = simtSlicer(26);
        else if (what == "slpit") v = simtSlicer(27);
        else if (what == "slend") v = simtSlicer(28);
        else if (what == "sldiv") v = simtSlicer(29);
        else if (what == "grainstate") v = simtGrain(0);
        else if (what == "grainlen") v = simtGrain(1);
        else if (what == "graincap") v = simtGrain(2);
        else if (what == "grainrec") v = simtGrain(3);
        else if (what == "grainspawned") v = simtGrain(4);
        else if (what == "grainmax") v = simtGrain(5);
        else if (what == "graindrone") v = simtGrain(6);
        else if (what == "grainalt") v = simtGrain(7);
        else if (what == "grainpos") v = simtGrain(8);
        else if (what == "grainsize") v = simtGrain(9);
        else if (what == "graindens") v = simtGrain(10);
        else if (what == "grainpitch") v = simtGrain(11);
        else if (what == "grainspeed") v = simtGrain(12);
        else if (what == "grainhold") v = simtGrain(13);
        else if (what == "grainvoices") v = simtGrain(14);
        else if (what == "grainbrowse") v = simtGrain(15);
        else if (what == "grainoptopen") v = simtGrain(16);
        else if (what == "grainsaving") v = simtGrain(17);
        else if (what == "grainsaved") v = simtGrain(18);
        else if (what == "grainload") v = simtGrain(19);
        else if (what == "grainspray") v = simtGrain(20);
        else if (what == "grainshape") v = simtGrain(21);
        else if (what == "grainscan") v = simtGrain(22);
        else if (what == "sln") v = simtSlicer(30);              // SLICER: 8 or 16 slices
        else if (what == "slbend") v = simtSlicer(31);           // the joystick X's semitones
        else if (what == "slroll") v = simtSlicer(32);           // the joystick Y's roll hits
        else if (what == "slbrk") v = simtSlicer(33);            // SLICER's BREAK (B3) on
        else if (what == "slbrksync") v = simtSlicer(34);
        else if (what == "slbrkseed") v = simtSlicer(35);
        else if (what == "slbrkloop") v = simtSlicer(36);
        else if (what == "slbrkretrig") v = simtSlicer(37);      // the RETRIG's extra hits
        else if (what == "slbrkcx") v = simtSlicer(38);          // COMPLEXITE (%)
        else if (what == "slbrkcur") v = simtSlicer(39);         // the slice the generator holds
        else if (what == "slstepms") v = simtSlicer(40);         // the run's step (ms)
        else if (what == "slalgo") v = simtSlicer(41);           // B3: 0 PORTIONS 1 BREAK 2 GRANU
        else if (what == "slpitch") v = simtSlicer(42);          // PITCH PLAY (F4 twice)
        else if (what == "slw0") v = simtSlicer(43);             // the window's start / end (ms)
        else if (what == "slw1") v = simtSlicer(44);
        else if (what == "slkeys") v = simtSlicer(45);           // F4 CLAVIER: 0 AU PAS 1 IMMEDIAT
        else if (what == "sltransp") v = simtSlicer(46);         // PITCH PLAY over a run: the transposition
        else if (what == "slgstate") v = simtSlicer(47);         // GRANU's buffer: -1 closed, else audioGrainState()
        else if (what == "sloptid") v = simtSlicer(48);          // F4: the line's option (SO_*)
        else if (what == "slforced") v = simtSlicer(49);         // DEROULE / BREAK: the steps the keyboard took
        else if (what == "slforcedlast") v = simtSlicer(50);     // the last one's slice
        else if (what == "slgfocus") v = simtSlicer(51);         // GRANU (2026-12-26): B1's focus 0 NUAGE 1 BOUCLE 2 FIGE 3 SAUT
        else if (what == "slgpage") v = simtSlicer(63);          // B2's page 0 GRAIN 1 LECTURE 2 FOCUS 3 ENVELOPPE
        else if (what == "slgbars") v = simtSlicer(64);          // F4 SYNC's bars (0 OFF)
        else if (what == "slghead") v = simtSlicer(65);          // the playhead (x 1000 of the buffer; -1 closed)
        else if (what == "slgmorph") v = simtSlicer(66);         // FONDU's share of the focus (x 1000)
        else if (what == "slgspeed") v = simtSlicer(67);         // the playhead's speed (x 100; SYNC's computed)
        else if (what == "slgheld") v = simtSlicer(52);          // the slices held
        else if (what == "slgplo") v = simtSlicer(53);           // the sounding grains' lowest place in the buffer (x 1000; -1 none)
        else if (what == "slgphi") v = simtSlicer(54);           // their highest
        else if (what == "slqpat") v = simtSlicer(55);           // SLICER's sequencer (2026-12-22): the pattern
        else if (what == "slqn") v = simtSlicer(56);             // its events
        else if (what == "slqlen") v = simtSlicer(57);           // its length (steps)
        else if (what == "slqrec") v = simtSlicer(58);           // REC
        else if (what == "slqcur") v = simtSlicer(59);           // the step entry's cursor
        else if (what == "slqhits") v = simtSlicer(60);          // the slices the pattern played
        else if (what == "slqev") v = simtSlicer(61);            // slice + 1 at the cursor (0 none)
        else if (what == "slqmaxlen") v = simtSlicer(62);        // the longest event (steps)
        else if (what == "slgrid")   v = simtSlicer(68);         // a REC loop's steps (its boucle.txt; 0 none)
        else if (what == "sltakeline") v = simtSlicer(69);       // the browser's cursor on the REC take's line
        else if (what == "sltakedone") v = simtSlicer(70);       // SLICER holds the REC panel's last take (as it ended)
        else if (what.rfind("slstart", 0) == 0) v = simtSlicer(100 + atoi(what.c_str() + 7) - 1);   // slstartN: slice N's start (ms)
        else if (what == "slrec")    v = simtSlicer(17);   // recording the input / the browser on "ENREGISTRER" / the take's boost x 100
        else if (what == "slrecline") v = simtSlicer(18);
        else if (what == "slboost")  v = simtSlicer(19);
        else if (what == "djrec") v = simtDj(8);
        else if (what == "djspeeda") v = simtDj(9);
        else if (what == "djloopb") v = simtDj(10);
        else if (what == "lnon") v = simtLines(0);           // LIGNES (src/modes/lignes.inc): ECOUTE
        else if (what == "lngaina") v = simtLines(1);        // A's / B's gain (dB)
        else if (what == "lngainb") v = simtLines(2);
        else if (what == "lnpgaa") v = simtLines(3);         // their PGA's part (dB)
        else if (what == "lnpgab") v = simtLines(4);
        else if (what == "lnmutea") v = simtLines(5);
        else if (what == "lnmuteb") v = simtLines(6);
        else if (what == "lnsel") v = simtLines(7);          // the cell picked (0..15: A's 0..7, B's 8..15)
        else if (what == "lnmix") v = simtLines(8);          // the MIX page
        else if (what == "lnlist") v = simtLines(9);         // B2's list open
        else if (what == "lnlistat") v = simtLines(10);      // its cursor (kFxLib[])
        else if (what == "lnfx") v = simtLines(11);          // the cells on (bit per cell)
        else if (what == "lnvola") v = simtLines(12);        // the levels (%)
        else if (what == "lnvolb") v = simtLines(13);
        else if (what == "lnpana") v = simtLines(14);        // the balances (-100..100)
        else if (what == "lnpanb") v = simtLines(15);
        else if (what == "lnlib") v = simtLines(16);         // the cell picked's module (kFxLib[])
        else if (what == "lnpage") v = simtLines(17);        // its page
        else if (what == "lnstereo") v = simtLines(18);      // the lines stereo (bit per line)
        else if (what == "lnpages") v = simtLines(19);       // the cell picked's pages
        else if (what.rfind("lncell", 0) == 0 && what.size() > 6) v = simtLines(100 + atoi(what.c_str() + 6) - 1);   // lncellN: cell N's module (1..16)
        else if (what.rfind("lnk", 0) == 0 && what.size() == 4) v = simtLines(200 + what[3] - '1');                   // lnk1..4: the cell picked's K value (x 1000, 0..1)
        else if (what.rfind("lnv", 0) == 0 && what.size() > 3 && isdigit((unsigned char)what[3])) v = simtLines(300 + atoi(what.c_str() + 3));   // lnvN: its v[N] (x 1000)
        else if (what == "duoon") v = simtDuo(0);
        else if (what == "duoxf") v = simtDuo(1);
        else if (what == "duokilla") v = simtDuo(2);
        else if (what == "duokillb") v = simtDuo(3);
        else if (what == "duomom") v = simtDuo(4);
        else if (what == "duozoom") v = simtDuo(5);
        else if (what == "duogaina") v = simtDuo(6);
        else if (what == "duogainb") v = simtDuo(7);
        else if (what == "duofilta") v = simtDuo(8);
        else if (what == "duoswap") v = simtDuo(9);
        else if (what == "duotsa") v = simtDuo(10);
        else if (what == "duotsb") v = simtDuo(11);
        else if (what == "duodelaya") v = simtDuo(12);
        else if (what == "duodelayb") v = simtDuo(13);
        else if (what == "duogaps") v = simtDuo(14);
        else if (what == "duolost") v = simtDuo(15);
        else if (what == "duoworst") v = simtDuo(16);
        else if (what == "duoready") v = simtDuo(17);
        else if (what == "held") { v = 0; for (auto& r : keyState) for (bool k : r) v += k; }   // keys of the virtual grid held
#ifdef GRVEP_HWV2
        else if (what == "page") v = hwv2Page() + 1;   // 1 = A (grid columns 0-3), 2 = B (4-7)
        else if (what.size() == 7 && what.compare(0, 6, "caught") == 0) v = simtHwCaught(what[6] - '0');   // caught1..7: K1..K4, R1..R3
        else if (what.size() == 5 && what.compare(0, 4, "ktgt") == 0) v = simtHwTarget(what[4] - '0');   // ktgt1..4: K1..K4's value x 1000
        else if (what == "filtcut") v = simtHwFx(0, 0);       // -1: FILT off
        else if (what == "filttyp") v = simtHwFx(0, 3);
        else if (what == "revlvl")  v = simtHwFx(2, 0);
        else if (what == "dlylvl")  v = simtHwFx(5, 0);
        else if (what == "gvol")    v = simtGVol();
        else if (what.compare(0, 6, "expsel") == 0) v = what == "expselfx" ? simtExpSel(8) : simtExpSel(atoi(what.c_str() + 6));   // EXP: a group's value
        else if (what == "octave")  v = simtOctave();
#endif
        else { printf("  !!   l.%d: unknown expect '%s'\n", L.no, what.c_str()); return false; }
        if (what != "overlay" && what.compare(0, 3, "frz") != 0 && what.compare(0, 3, "jam") != 0 && what.compare(0, 2, "od") != 0 && what != "menu" && what != "clearask" && what != "sdpathlen" && what.compare(0, 5, "stone") != 0 && what.compare(0, 2, "dj") != 0 && what != "winstart" && what != "winlen" && what != "keysloaded" && what != "keysempty" && what != "bpm" && what != "playing" && what != "steps" && what != "drumpat" && what != "alealoaded" && what != "aleamaxms" && what != "aleahist" && what != "aleadirs" && what != "aleadup" && what != "aleastreams" && what != "aleawhole" && what != "aleasteps" && what.compare(0, 8, "alealock") != 0 && what.compare(0, 4, "drum") != 0 && what != "tribepat" && what.compare(0, 5, "tribe") != 0 && what.compare(0, 3, "fm1") != 0 && what.compare(0, 5, "fecap") != 0 && what.compare(0, 5, "scale") != 0 && what.compare(0, 5, "chord") != 0 && what.compare(0, 3, "arp") != 0 && what != "strum" && what.compare(0, 7, "padnote") != 0 && what.compare(0, 5, "siren") != 0 && what.compare(0, 5, "metal") != 0 && what.compare(0, 3, "mac") != 0 && what.compare(0, 3, "mod") != 0 && what.compare(0, 4, "gene") != 0 && what.compare(0, 4, "loop") != 0 && what.compare(0, 3, "duo") != 0 && what.compare(0, 2, "ln") != 0 && what.compare(0, 5, "noise") != 0 && what != "fxlfoparam" && what != "fxsel" && what != "fxpage" && what.compare(0, 3, "fxv") != 0 && what != "dlytyp" && what != "seqlen" && what.compare(0, 4, "auto") != 0 && what.compare(0, 3, "par") != 0 && what.compare(0, 4, "menu") != 0 && what.compare(0, 5, "theme") != 0 && what.compare(0, 2, "pj") != 0 && what.compare(0, 5, "punch") != 0 && what != "filttype" && what != "tribelast" && what != "tribesteps" && what != "tribemot" && what != "probesec" && what.compare(0, 3, "wav") != 0 && what != "recch" && what != "recrate" && what.compare(0, 4, "rack") != 0 && what.compare(0, 2, "rk") != 0 && what != "mmc" && what.compare(0, 3, "pot") != 0 && what != "held" && what != "resets" && what.compare(0, 3, "smq") != 0 && what != "page" && what.compare(0, 3, "mic") != 0 && what.compare(0, 6, "caught") != 0 && what.compare(0, 4, "ktgt") != 0 && what != "filtcut" && what != "filttyp" && what != "revlvl" && what != "dlylvl" && what != "gvol" && what != "octave" && what.compare(0, 6, "expsel") != 0 && what.compare(0, 2, "xf") != 0 && g_win.count == 0) { report(false, L.no, what + ": empty measure window (wait after measure)"); return true; }
        snprintf(buf, sizeof(buf), "%s %s %s  (is %.9g)", what.c_str(), op.c_str(), a[3].c_str(), v);
        report(compare(v, op, ref), L.no, buf);
        return true;
    }
    if (c == "prof") {   // prof [TAG]: the render's stages since the last prof (audioProfTake(): "in main pads ... tail", "us" a block of
                         // the runner's frames, from this PC's clock: compare two settings, never with the board's figures)
        char o[256]; audioProfTake(o, sizeof o);
        printf("  ..   l.%-3d prof %s  %s\n", L.no, a.size() > 1 ? a[1].c_str() : "", o);
        return true;
    }
    if (c == "show") {   // print the current window's numbers, no pass/fail
        printf("  ..   l.%-3d %s  rms=%.0f peak=%d clip=%ld bright=%.3f hz=%.1f jump=%.0f\n", L.no,
               a.size() > 1 ? L.text.substr(5).c_str() : "", winRms(), g_win.peak, g_win.clips, winBright(), zcHz(), g_win.jump);
        return true;
    }
    printf("  !!   l.%d: unknown command '%s'\n", L.no, c.c_str());
    return false;
}

}  // namespace

int simTestMain(const char* path) {
    g_resetNoExec = true;
    FILE* f = fopen(path, "r");
    if (!f) { fprintf(stderr, "cannot open %s\n", path); return 2; }
    std::vector<Line> lines;
    char raw[512]; int no = 0;
    while (fgets(raw, sizeof(raw), f)) {
        no++;
        std::string t(raw);
        size_t h = t.find('#'); if (h != std::string::npos) t.erase(h);
        while (!t.empty() && (t.back() == '\n' || t.back() == '\r' || t.back() == ' ' || t.back() == '\t')) t.pop_back();
        size_t s = t.find_first_not_of(" \t"); if (s == std::string::npos) continue;
        lines.push_back({no, t.substr(s)});
    }
    fclose(f);

    // Never touch the user's real SD folder/preferences: a fresh scratch root per run.
    std::string scratchRoot;
    { std::string p(path); size_t sl = p.find_last_of('/'); g_scriptDir = sl == std::string::npos ? "." : p.substr(0, sl); g_scriptName = sl == std::string::npos ? p : p.substr(sl + 1); }
#ifndef _WIN32
    if (!getenv("GRVEP_SD_ROOT")) {
        char tmpl[] = "/tmp/grvep_test_XXXXXX";
        if (mkdtemp(tmpl)) {
            setenv("GRVEP_SD_ROOT", tmpl, 1); scratchRoot = tmpl;
            // The test card's content: every file of the scripts' assets/ folder, at its root.
            std::string assets = g_scriptDir + "/assets";
            struct stat st;
            if (stat(assets.c_str(), &st) == 0 && S_ISDIR(st.st_mode)
                && system(("cp -r '" + assets + "/.' '" + scratchRoot + "/'").c_str()) != 0)
                printf("  !!   could not copy %s to the test SD card\n", assets.c_str());
        }
    }
#endif
    g_simVirtualTime = true;
    g_simOfflineAudio = true;

    printf("== %s\n", path);
    setup();
    audioOutEqTestOff(true);   // the outputs' EQ (PARAM's EQ SPK / JACK) off: the tests measure the synth; "outeq on" for the speaker's tests
    waitMs(300);   // let boot-time init settle before the script starts

    std::vector<Line> prog = expand(lines);
    bool scriptOk = true;
    for (const Line& L : prog) if (!run(L)) { scriptOk = false; break; }
    wavStop();

    double rtf = g_audioSec > 0 ? (g_renderNs / 1e9) / g_audioSec : 0;
    printf("  --   %d ok, %d failed  |  %.1f s of audio, render+loop cost %.1f%% of real time\n",
           g_pass, g_fail, g_audioSec, rtf * 100.0);
    fflush(stdout);
    if (!scratchRoot.empty() && system(("rm -rf '" + scratchRoot + "'").c_str()) != 0) { /* best effort */ }
    if (!scriptOk) return 2;
    if (getenv("GRVEP_HEAP_REPORT")) audioHeapReport();
    return g_fail ? 1 : 0;
}

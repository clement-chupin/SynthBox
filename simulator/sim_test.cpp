// Headless test runner: grvep_sim --test script.txt
//
// Runs the real firmware code (setup()/loop()) with no window and no sound card, on a
// virtual clock, and renders the audio itself through audioEngineRenderBlock() — the
// exact function the audio output (audio_out_miniaudio.c / audio_out_esp32.cpp) calls
// for every block it plays. Each script line is one command; see tests/sim/README.md.
//
// Exit code: 0 = every expect passed, 1 = at least one failed, 2 = script error.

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
#include "hal/U8g2lib.h"

#include "engine/dsp/config.h"   // kSampleRate
using sc::kSampleRate;
extern "C" void audioEngineRenderBlock(int16_t *stereo, int frames);

void setup();
void loop();
extern bool g_simOfflineAudio;
extern float g_simJoyX, g_simJoyY;
extern bool g_simJoySW;
extern U8G2_SH1107_128X128_F_HW_I2C oled;

bool        simtSetMode(const char* name);
const char* simtModeName();
void        simtKey(uint8_t row, uint8_t col, bool down);
void        simtPot(uint8_t pot, float value);
void        simtButton(uint8_t btn, bool down);
bool        simtFx(const char* name, bool on);
bool        simtFxParam(const char* name, int p, float v);
void        simtFxOrder(char* out, size_t cap);
bool        simtShape(const char* name);
int         simtShapeCount();
const char* simtShapeName(int s);
void        simtSetBpm(int b);
int         simtKeyNote(uint8_t row, uint8_t col);
bool        simtT303Wave(const char* name);
int         simtOverlay();
int         simtMenuOpen();
void        simtMenu(bool open);
void        simtMenuTab(int tab);
void        simtRedraw();
void        simtMidi(uint8_t status, uint8_t d1, uint8_t d2);
float       simtBpm();
int         simtPlaying();
uint32_t    simtSeqSteps();
int         simtRackNodes();
uint32_t    simtKeyLed(uint8_t r, uint8_t c);
int         simtRackEdges();
extern uint32_t g_simMidiClockOut;
extern int      g_simMidiMMC;
extern uint32_t g_simMidiNotesOut;
static uint32_t g_notesOutBase = 0;
static uint32_t g_clkOutBase = 0;

namespace {

constexpr int kFrames = 128;      // per rendered block (the period the output asks for)
constexpr int kChans  = 2;

// Measurement window (reset by "measure"), over the left channel.
struct Stats {
    double   sumSq = 0, diffSq = 0;
    int32_t  peak = 0;
    long     clips = 0, count = 0, upCross = 0;
    int16_t  prev = 0;
    bool     armed = false;          // zero-crossing counter with hysteresis (ignores tiny noise around 0)
} g_win;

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

// Render one block, advance the virtual clock by its duration, run one loop() pass.
void step() {
    auto t0 = std::chrono::steady_clock::now();
    static int16_t buf[kFrames * kChans];
    audioEngineRenderBlock(buf, kFrames);
    g_simVirtualUs += (uint64_t)kFrames * 1000000ULL / kSampleRate;
    loop();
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
        double d = (double)v - g_win.prev;
        g_win.sumSq += (double)v * v; g_win.diffSq += d * d; g_win.prev = v;
        int32_t a = v < 0 ? -(int32_t)v : v;
        if (a > g_win.peak) g_win.peak = a;
        if (a >= 32767) g_win.clips++;
        if (v < -64) g_win.armed = true;
        else if (v > 64 && g_win.armed) { g_win.upCross++; g_win.armed = false; }
        g_win.count++;
    }
    if (g_wav) { fwrite(buf, sizeof(int16_t), kFrames * kChans, g_wav); g_wavFrames += kFrames; }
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

// The OLED framebuffer as a plain-text PBM (P1): diffable, viewable, one char per pixel.
std::string oledPbm() {
    uint8_t* b = oled.getBufferPtr();
    int tw = oled.getBufferTileWidth();
    std::string s = "P1\n" + std::to_string(tw * 8) + " 128\n";
    for (int y = 0; y < 128; y++) {
        for (int x = 0; x < tw * 8; x++) s += ((b[(y / 8) * tw * 8 + x] >> (y & 7)) & 1) ? '1' : '0';
        s += '\n';
    }
    return s;
}
void dumpOled(const char* path) {
    FILE* f = fopen(path, "wb");
    if (!f) { printf("  !!   cannot write %s\n", path); return; }
    std::string s = oledPbm();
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
    const std::string& c = a[0];
    auto need = [&](size_t n) { if (a.size() < n) { printf("  !!   l.%d: '%s' needs %zu argument(s)\n", L.no, c.c_str(), n - 1); return false; } return true; };

    if (c == "print") { printf("  ..   %s\n", L.text.substr(6).c_str()); return true; }
    if (c == "mode")  { if (!need(2)) return false; if (!simtSetMode(a[1].c_str())) { printf("  !!   l.%d: unknown mode %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "shape") { if (!need(2)) return false; if (!simtShape(a[1].c_str())) { printf("  !!   l.%d: unknown shape %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "bpm")   { if (!need(2)) return false; simtSetBpm(atoi(a[1].c_str())); return true; }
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
    if (c == "pot")   { if (!need(3)) return false; simtPot(atoi(a[1].c_str()), atof(a[2].c_str())); step(); return true; }
    if (c == "btn") {
        if (!need(3)) return false;
        int b = atoi(a[1].c_str());
        if (a[2] == "down" || a[2] == "press") simtButton(b, true);
        if (a[2] == "press") step();
        if (a[2] == "up" || a[2] == "press") simtButton(b, false);
        return true;
    }
    if (c == "fx")      { if (!need(3)) return false; if (!simtFx(a[1].c_str(), a[2] == "on")) { printf("  !!   l.%d: unknown FX %s\n", L.no, a[1].c_str()); return false; } return true; }
    if (c == "fxparam") { if (!need(4)) return false; if (!simtFxParam(a[1].c_str(), atoi(a[2].c_str()), atof(a[3].c_str()))) { printf("  !!   l.%d: bad fxparam\n", L.no); return false; } return true; }
    if (c == "click")   { g_simJoySW = true; waitMs(80); g_simJoySW = false; waitMs(80); return true; }   // joystick button
    if (c == "keyled") {   // keyled ROW COL on|off: the LED under that key (the LED task runs on its own thread: give it 50 ms)
        if (!need(4)) return false;
        usleep(50000);
        uint32_t rgb = simtKeyLed((uint8_t)atoi(a[1].c_str()), (uint8_t)atoi(a[2].c_str()));
        bool lit = (rgb & 0xFFFFFF) != 0;
        char b2[96]; snprintf(b2, sizeof(b2), "keyled %s %s %s  (is #%06X)", a[1].c_str(), a[2].c_str(), a[3].c_str(), (unsigned)rgb);
        report(lit == (a[3] == "on"), L.no, b2);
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
    if (c == "sleep")   { if (!need(2)) return false; usleep((useconds_t)(atof(a[1].c_str()) * 1000)); return true; }   // real time, no audio (background loading)
    if (c == "wait")    { if (!need(2)) return false; waitMs(atof(a[1].c_str())); return true; }
    if (c == "measure") { g_win = Stats{}; g_clkOutBase = g_simMidiClockOut; g_notesOutBase = g_simMidiNotesOut; return true; }
    if (c == "oled") {
        // oled save f.pbm | oled check f.pbm (golden image: created on first run, compared after)
        if (!need(3)) return false;
        std::string path = a[2][0] == '/' ? a[2] : g_scriptDir + "/" + a[2];
        simtRedraw();
        if (a[1] == "save") { dumpOled(path.c_str()); return true; }
        if (a[1] != "check") { printf("  !!   l.%d: oled save|check <file>\n", L.no); return false; }
        std::string cur = oledPbm();
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) {
            FILE* w = fopen(path.c_str(), "wb");
            if (w) { fwrite(cur.data(), 1, cur.size(), w); fclose(w); }
            report(w != nullptr, L.no, "oled check " + a[2] + "  (golden created)");
            return true;
        }
        std::string ref; char b[4096]; size_t n;
        while ((n = fread(b, 1, sizeof(b), f)) > 0) ref.append(b, n);
        fclose(f);
        int diff = 0;
        for (size_t i = 0; i < cur.size() && i < ref.size(); i++) if (cur[i] != ref[i]) diff++;
        if (cur.size() != ref.size()) diff += 1 + (int)(cur.size() > ref.size() ? cur.size() - ref.size() : ref.size() - cur.size());
        if (diff) dumpOled((path + ".actual.pbm").c_str());
        char m[256]; snprintf(m, sizeof(m), "oled check %s  (%d pixel(s) differ%s)", a[2].c_str(), diff, diff ? ", see .actual.pbm" : "");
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
        else if (what == "clip")   v = (double)g_win.clips;
        else if (what == "bright") v = winBright();
        else if (what == "hz")     v = zcHz();
        else if (what == "overlay") v = simtOverlay();
        else if (what == "menu")    v = simtMenuOpen();
        else if (what == "bpm")     v = simtBpm();
        else if (what == "playing") v = simtPlaying();
        else if (what == "steps")   v = simtSeqSteps();
        else if (what == "clkout")  v = g_simMidiClockOut - g_clkOutBase;
        else if (what == "notesout") v = g_simMidiNotesOut - g_notesOutBase;
        else if (what == "mmc")      v = g_simMidiMMC;
        else if (what == "racknodes") v = simtRackNodes();
        else if (what == "rackedges") v = simtRackEdges();
        else { printf("  !!   l.%d: unknown expect '%s'\n", L.no, what.c_str()); return false; }
        if (what != "overlay" && what != "menu" && what != "bpm" && what != "playing" && what != "steps" && what != "racknodes" && what != "rackedges" && what != "mmc" && g_win.count == 0) { report(false, L.no, what + ": empty measure window (wait after measure)"); return true; }
        snprintf(buf, sizeof(buf), "%s %s %s  (is %.4g)", what.c_str(), op.c_str(), a[3].c_str(), v);
        report(compare(v, op, ref), L.no, buf);
        return true;
    }
    if (c == "show") {   // print the current window's numbers, no pass/fail
        printf("  ..   l.%-3d %s  rms=%.0f peak=%d clip=%ld bright=%.3f hz=%.1f\n", L.no,
               a.size() > 1 ? L.text.substr(5).c_str() : "", winRms(), g_win.peak, g_win.clips, winBright(), zcHz());
        return true;
    }
    printf("  !!   l.%d: unknown command '%s'\n", L.no, c.c_str());
    return false;
}

}  // namespace

int simTestMain(const char* path) {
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
    { std::string p(path); size_t sl = p.find_last_of('/'); g_scriptDir = sl == std::string::npos ? "." : p.substr(0, sl); }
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
    return g_fail ? 1 : 0;
}

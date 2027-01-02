// audio_engine.cpp — GrvEP-fusion facade over SevenistSynth_RitualMachine's graph-based
// engine (engine/core/engine.h), replacing the old AMY-backed implementation.
//
// Engine roles today: the main graph (SYNTH and friends), T303, "mod" (wavetable modes),
// one shared Pads instance (drums + SD sample streaming). Functions still empty are listed
// by tools/amy_report.py and scheduled in structure/MIGRATION_PLAN.md (goal: remove AMY).
// Do not add new engine slots/instances ad hoc outside that plan — each one has a real
// RAM/CPU cost.
#include "audio_engine.h"
#include "config.h"
#include "amy_ids.h"
#include "sd_reserve.h"

// The audio output belongs to the project now (structure/MIGRATION_PLAN.md, phase C): the
// engine's HAL, src/audio_out_esp32.cpp on the board (I2S), simulator/audio_out_miniaudio.c
// elsewhere. audioInit() starts it with audioOutRender() as its render function.
#include "engine/hal/hal_audio_out.h"
#include "engine/core/engine.h"
#include "engine/modules/synth_modules.h"
#include "engine/modules/fx_modules.h"
#include "engine/modules/fx2_modules.h"
#include "engine/dsp/svf.h"
#include "engine/modules/osc_engines.h"
#include "engine/modules/sampler_modules.h"
#include "engine/sampler/sample_bank.h"
#include "engine/sampler/smp_format.h"
#include "engine/sampler/storage.h"
#include "engine/modules/strings_modules.h"
#include "engine/modules/para_modules.h"
#include "engine/modules/dx7_voice.h"
#include "engine/modules/motion_seq.h"
#include "engine/modules/mi_osc.h"
#include "core/rack.h"
#include "grv_ext_in.h"        // GrvEP's ExtIn: FM1 into RACK's graph (2026-12-11)
#include "grv_input_in.h"      // GrvEP's Input: the audio input into RACK's graph (2026-12-15)
#include "grv_exciter.h"       // GrvEP's exciter: the source of a RACK row without one (2026-12-12)
#include "grv_master_fx.h"     // the master's TAPE / SLICER / DUCK / CRUSH as RACK modules (2026-12-19)
#include "grv_drive.h"         // the master's DRIVE as a module, RACK's and F3's (2026-12-23)
#include "grv_mode_in.h"        // a GrvEP mode's output into RACK's graph (2026-12-19)
#include "grv_pitch_shift.h"   // GrvEP's pitch shifter: the Pads' bus C (MICRO's keys, 2026-12-05)
#include "core/synth_params.h"
#include "platform/engine/rack_graph.h"
#include "platform/engine/dx7_convert.h"
#include "platform/engine/fm_patch_gain.h"
#include "core/dx7.h"
#include "smp_import.h"
#include "felucca_host.h"
// FM1 / FM2 at the rate set at run time (ECO = GRV_ECO_SR, 16 kHz): src/felucca_host_eco.c is the same host built with Felucca's 16 kHz
// tables (feeco_*); the calls that act on a part go to the host of the rate (g_feEco, set by audioSampleRateApply()). The names,
// counts and the bank's own values are the same in both: read from the 44.1 kHz one.
extern "C" {
void feeco_init(void);
void feeco_part(int p);
void feeco_load_inst_hold(int i, int hold);
void feeco_knob_set(int k, int v);
void feeco_note_on(uint8_t note, uint8_t vel);
void feeco_note_off(uint8_t note);
void feeco_all_off(void);
void feeco_set_joy(int bend16, int cut);
uint32_t feeco_active_mask(void);
void feeco_render_begin(void);
int feeco_render_voices(int32_t *out, uint32_t mask, uint32_t *stopped);
void feeco_render_stopped(uint32_t stopped);
int feeco_render_end(int32_t *out);
int feeco_voices_active(void);
int feeco_voice_cap(void);
void feeco_set_voice_cap(int n);
int feeco_voice_cap_of(int part);
}
bool g_feEco = false;   // the ECO host plays (the rate is GRV_ECO_SR)
#define fe_part(p) (g_feEco ? feeco_part(p) : fe_part(p))
#define fe_load_inst_hold(i, hold) (g_feEco ? feeco_load_inst_hold(i, hold) : fe_load_inst_hold(i, hold))
#define fe_knob_set(k, v) (g_feEco ? feeco_knob_set(k, v) : fe_knob_set(k, v))
#define fe_note_on(note, vel) (g_feEco ? feeco_note_on(note, vel) : fe_note_on(note, vel))
#define fe_note_off(note) (g_feEco ? feeco_note_off(note) : fe_note_off(note))
#define fe_all_off() (g_feEco ? feeco_all_off() : fe_all_off())
#define fe_set_joy(bend16, cut) (g_feEco ? feeco_set_joy(bend16, cut) : fe_set_joy(bend16, cut))
#define fe_active_mask() (g_feEco ? feeco_active_mask() : fe_active_mask())
#define fe_render_begin() (g_feEco ? feeco_render_begin() : fe_render_begin())
#define fe_render_voices(out, mask, stopped) (g_feEco ? feeco_render_voices(out, mask, stopped) : fe_render_voices(out, mask, stopped))
#define fe_render_stopped(stopped) (g_feEco ? feeco_render_stopped(stopped) : fe_render_stopped(stopped))
#define fe_render_end(out) (g_feEco ? feeco_render_end(out) : fe_render_end(out))
#define fe_voices_active() (g_feEco ? feeco_voices_active() : fe_voices_active())
#define fe_voice_cap() (g_feEco ? feeco_voice_cap() : fe_voice_cap())
#define fe_set_voice_cap(n) (g_feEco ? feeco_set_voice_cap(n) : fe_set_voice_cap(n))
#define fe_voice_cap_of(part) (g_feEco ? feeco_voice_cap_of(part) : fe_voice_cap_of(part))

#include "grv_sd.h"

#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <new>
#include <cstdarg>
#include <mutex>
#include <atomic>

// This board's internal DRAM is shared by main.cpp's own UI code, AMY's own state, and
// every FreeRTOS task stack (audioHandlerTask/ledUpdateTask/displayTask/kbdPollTask...).
// A live test caught free heap at the task-creation point swinging from ~50KB to ~16KB
// across two otherwise-identical boots (almost certainly SD FAT-mount overhead differing
// by whether a card was physically inserted) — any fixed-size allocation here that's
// comfortable in one case silently starves a task's xTaskCreatePinnedToCore() in the
// other (unchecked return value, no crash — just a task that never exists; this exact
// bug previously caused "no key press ever reaches audio" and a frozen OLED). Both the
// Engine object itself (~41KB, dominated by ENGINE_CMD_RING) and its placeholder heap
// move to PSRAM on real hardware instead, which this board has and nothing else is
// fighting over, to stop competing with internal-RAM-only task stacks entirely rather
// than re-tuning a static size against a moving target.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <esp_heap_caps.h>
#include <esp_partition.h>   // the cooked drums in the pcmcache partition
#define GRVEP_FUSION_USE_PSRAM 1
#endif

using namespace sc;

bool audioReady = false;

bool g_sdFdReads = true;   // HWV2: the streams' card reads through an internal buffer (SdFileStorage::fdOf()); the board bridge's sdfd 0: the old File reads
namespace {

// Was 8 (matching AMY-era NUM_SYNTH_VOICES) until measured on real ESP32-S3 hardware:
// 8 held notes through N_FILTER's default FLTA_SVF algo (2 sections, full per-sample
// state-variable filter) cost 1517us/block against a 725.6us budget at 44.1kHz — over
// 2x over, well before adding drums/UI/AMY's own idle cost on top. Confirmed as (part
// of) the root cause of "lag sur le bouton de FX... bug un peu pour le switch de menu":
// the audio render task overrunning its budget starves everything else on the same
// core, most noticeable exactly when the user is interacting (pressing buttons) while
// notes ring. Switching N_FILTER to FLTA_LADDER below (process_lite path, still real
// self-resonant feedback, not a cheap/no-resonance compromise) plus this voice-count cut
// brought 6 held notes to 563.28us — comfortable headroom. 8-note chords are rare in
// practice; this is a real, deliberate trade-off (not silently dropped), worth raising
// if 6 ever feels tight.
constexpr int kMainVoices = 6;

enum MainNode : int { N_NOTE = 1, N_OSC, N_OSCX, N_FILTER, N_ENV, N_VCA, N_VOICE_OUT, N_BUS, N_MASTER };

// ---- The shared memory: one PSRAM heap for the master FX and the four parts (structure/ENGINE_PLAN.md) ----
// The four graph engines (main, T303, mod, RACK) and the master FX modules all allocate from this one heap, carved
// once at boot from what the Pads heap and the punch history leave (minus kArenaKeep for what initializes after
// audioInit()). It replaced one fixed heap per engine: on the board (2026-11-13, 2 MB of PSRAM) they reserved
// 240 + 512 KB for 37 + 32 + 31 + 314 KB used, and RACK, created last, found no block left ("moteur absent").
// Nothing is allocated from the PSRAM after boot any more: a graph that does not fit fails its load() with the
// heap's figures on the serial port, the others keep sounding.
// The Heap is not thread-safe: every init() / load() / gc() of a part holds g_arenaMtx; the audio thread only
// tries it (its gc() then waits for the next block), on a bare flag: a FreeRTOS mutex taken every block cost ~15 us.
#ifdef GRVEP_FUSION_USE_PSRAM
// (+208 KB since 2026-12-10: what the cooked drums left in the Pads heap stays free PSRAM, not the arena's)
constexpr size_t kArenaKeep = (96 + 208) * 1024;   // the sample streaming workers (33 KB measured), the automap's paths, RACK's preset backup...
#else
constexpr size_t kArenaSim = 880 * 1024;   // the simulator has no PSRAM to measure: the board's arena (879 KB, 2026-11-13), so what doesn't fit there doesn't fit in the tests
#endif
Heap g_arena;
struct ArenaLock {
    std::mutex ctl;                           // between the control threads
    std::atomic<bool> busy{false};            // the arena itself: the audio thread holds it only for a gc(), microseconds
    void lock() {
        ctl.lock();
        bool f = false;
        while (!busy.compare_exchange_weak(f, true, std::memory_order_acquire)) f = false;
    }
    void unlock() { busy.store(false, std::memory_order_release); ctl.unlock(); }
    bool tryAudio() { bool f = false; return busy.compare_exchange_strong(f, true, std::memory_order_acquire); }
    void unlockAudio() { busy.store(false, std::memory_order_release); }
};
ArenaLock g_arenaMtx;
Engine *g_mainEnginePtr = nullptr;
#define g_mainEngine (*g_mainEnginePtr)

// The first part that failed at boot, for the screen (main.cpp's DIAG and its boot popup): the serial line alone left
// a silent board with no other sign (proposition 06).
static char g_bootErr[40] = "";
static void bootErr(const char *what) {
    Serial.printf("[BOOT] FAILED: %s\n", what);
    if (!g_bootErr[0]) snprintf(g_bootErr, sizeof g_bootErr, "%s", what);
}

}  // namespace (audioModeMem() is the facade's)
// ---- The sequencers' memory (2026-12-09): one PSRAM block taken at boot before the arena, cut for each mode's patterns at its first use
// (TRIBE, TRIG, ALEA, SIREN, METAL, MACHINE, BEAT, DRUMS2, POLY, the automation lanes: ~127 KB). They used to take what the arena left
// (~54 KB on the board): after TRIBE and ALEA nothing was left, the next modes fell back to internal RAM or got none and drew an empty
// screen (the owner: "des fois, quand j'essaie d'accéder à DRUMS2, l'écran est vide"). A mode's memory now never falls back to the
// internal RAM (the files need it); the reserve's size is set once the drum modes are merged (the owner, 2026-12-09: METAL, TRIBE, ALEA,
// TRIG, MACHINE into DRUMS, ~64 KB freed): each KB here is taken from the arena, i.e. from GRANU's buffer. Never freed.
constexpr size_t kModePool = 0;   // (0 for now: the drum modes are being merged, 2026-12-09, which frees ~64 KB; sized after)
static uint8_t *g_modePool = nullptr;
static size_t g_modePoolUsed = 0;
static void modePoolInit() {
    if (!kModePool) return;
#ifdef GRVEP_FUSION_USE_PSRAM
    g_modePool = static_cast<uint8_t *>(heap_caps_malloc(kModePool, MALLOC_CAP_SPIRAM));
#else
    g_modePool = static_cast<uint8_t *>(malloc(kModePool));
#endif
    if (!g_modePool) bootErr("sequencers: no PSRAM");
}
void *audioModeMem(size_t n) {
    n = (n + 7) & ~static_cast<size_t>(7);
    if (g_modePool && g_modePoolUsed + n <= kModePool) { void *p = g_modePool + g_modePoolUsed; g_modePoolUsed += n; return p; }
#ifdef GRVEP_FUSION_USE_PSRAM
    void *p = heap_caps_malloc(n, MALLOC_CAP_SPIRAM);   // past the reserve: the PSRAM left, never the internal RAM (files need it)
    if (!p && audioFrzGiveBack()) p = heap_caps_malloc(n, MALLOC_CAP_SPIRAM);   // (the tracks' cache gives its place)
#else
    void *p = malloc(n);
#endif
    if (kModePool || !p) Serial.printf("[PSRAM] sequencers' reserve full (%u of %u used): %u bytes %s\n", (unsigned)g_modePoolUsed,
                                       (unsigned)kModePool, (unsigned)n, p ? "from the PSRAM left" : "REFUSED");
    return p;
}
size_t audioModeMemUsed() { return g_modePoolUsed; }
namespace {

bool arenaInit() {
#ifdef GRVEP_FUSION_USE_PSRAM
    const size_t block = heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM);
    const size_t bytes = block > kArenaKeep ? block - kArenaKeep : 0;
    void *mem = bytes ? heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM) : nullptr;
#else
    // The board's arena is what the PSRAM has left, after main.cpp's PSRAM_TABLEs (smpStaticAlloc()): the same here.
    const size_t bytes = kArenaSim - smpStaticBytes() - kModePool;   // (the board's arena is smaller by the sequencers' reserve too)
    void *mem = malloc(bytes);
#endif
    if (!mem) { Serial.printf("arena: no PSRAM (%u bytes)\n", (unsigned)bytes); return false; }
    g_arena.init(mem, bytes);
    Serial.printf("arena: %u KB for the master FX and the four parts (the UI's PSRAM tables: %u KB)\n",
                  (unsigned)(bytes / 1024), (unsigned)(smpStaticBytes() / 1024));
    return true;
}

// A part's Engine object, in the arena too (lock held).
Engine *arenaEngine() {
    void *m = g_arena.alloc(sizeof(Engine));
    return m ? new (m) Engine() : nullptr;
}
bool g_mainReady = false;

// Drum hits (DRUM2/DRUMS2/DRUMS3's audioDrum2Hit/audioDrumSynthHit/audioPlayDrumPad) used
// to share ONE OSC/FILTER/ENV node set across all 8 pads, reconfigured live on every hit
// (wave type, filter cutoff/resonance, decay time via set_param). Since those params are
// per-NODE, not per-voice, triggering pad B while pad A was still ringing retroactively
// rewrote pad A's own still-playing voice too — confirmed directly: a kick's 400ms tail,
// isolated, still had signal at 200ms; the same kick interrupted by a snare partway
// through measured dead silent at that same point, because the snare's own hit had
// overwritten the shared envelope's decay time out from under the kick's own voice.
// Reported as "le son devient saturé et je ne peux plus revenir en arrière" — not a
// volume bug, a cross-voice corruption bug, same class CLAUDE.md already flags ("a full
// reconfigure silently resets or kills an already-sounding voice").
//
// Fix: one small, independent Engine instance per drum ROLE (not per pad — DRUM2's
// KK1/BNG and DRUMS2/3's BD/LT/HT all map onto just kKick/kTom, etc., see
// audioPlayDrumPad/audioDrumSynthHit's own role-mapping comments) rather than one shared
// pool. Each role's graph is a real small 808/909-style voice (pitch-enveloped sine for
// kick/tom, tone+filtered-noise mix for snare, filtered noise bursts for clap/hihats),
// fixed at build time — no more per-hit set_param reconfiguration, so nothing a NEW hit
// does can reach back into an already-ringing voice of a DIFFERENT role. Within one role
// (e.g. two toms, LT and HT), pitch still varies per hit safely via NOTE_IN's own
// per-voice pitch cable — that path was never the problem.
struct RoleEngine {
    Engine *ptr = nullptr;
    void *rawMem = nullptr;   // the heap buffer backing `heap` — only cookDrumSample()'s temporary engines have one; the parts (T303, mod) live in g_arena
    Heap heap;
    bool ready = false;
    int nvoices = 0;
    // Measured on real ESP32-S3 hardware: rendering all 6 role engines every block, even
    // completely silent, cost 347.79us out of the 725.6us block budget at 44.1kHz — 48%
    // of the ENTIRE real-time audio budget spent doing nothing (reported as "le mode
    // drums lag quand je touche aux boutons": button handling competes for CPU with an
    // audio path already half-consumed by idle PSRAM-resident engines). render() can't
    // simply be skipped whenever idle — it's also what drains a role's note_on command
    // queue, so skipping it forever would mean a hit on a long-silent role never plays.
    // Fix: whoever triggers a hit/note stamps this with a window covering attack+decay+
    // release+tail every time it fires; audioEngineRenderBlock() only renders while "now"
    // is still inside that window. Worst case adds under one block (~0.7ms) of latency to
    // a hit on something that's been silent — inaudible — while skipping the other ~99%
    // of the time between hits. The 6 live drum-role engines this was written for are
    // gone (see the "Drums, take 3" comment below) — only T303 still uses this field.
    uint32_t activeUntilMs = 0;
};

// g_masterVolume mirrors the VOL pot (0..1) — main.cpp's setup() sets pots[0].value=0.7f
// as AMY's own long-standing default and immediately calls audioSetVolume(0.7), so this
// initializer is NOT the actual default in practice (lowering it alone did nothing —
// confirmed by it making no audible difference). kVolumeHeadroom is the real lever: an
// attenuation applied on top of the pot's own 0..1 range, in both buildMainGraph() below
// and audioSetVolume(), so the full pot range stays usable but 0.7 (AMY's own "loud but
// not clipping" assumption) doesn't translate to 70% of this graph's own full scale.
// Was 0.3 (one plain saw voice at that level measured peak~22000/32767, already reported
// once as "too loud") — halved again: still too loud at the default 70% pot position.
constexpr float kVolumeHeadroom = 0.15f;
// The drum roles need a much higher base level than kVolumeHeadroom (their own filters
// eat most of a noise burst's energy before the level stage) — this is that base,
// per-role-scaled by kDrumVoLevel[] below and then by the SAME vol (VOL pot) as the main
// voice in audioSetVolume(), so turning the pot moves both together (reported as "can't
// adjust it at all" when this was once a flat, pot-independent 0.6).
// Was 0.8 — measured directly against SYNTH's own newly-halved level (kVolumeHeadroom):
// a single drum hit peaked 44-56% of full scale (a 6-role sweep, isolated per role)
// against a sustained 4-note SYNTH chord's 26-28% — over 2x louder, the kind of
// cross-mode imbalance "contrôle que les différents modes ont des volumes modérés"
// asked to check for. 0.55 brings drums to roughly 1.2-1.4x SYNTH's chord level — still
// punchier (reasonable for percussive hits vs. a sustained pad) without dominating it.
constexpr float kDrumBaseLevel = 0.55f;
// The master volume (2026-12-26, the owner: "Le synthé grésille parfois quand je tourne le potard de volume en même temps que je joue
// qqch"): every engine, pad blob, sample key, bus scaling... read g_masterVolume, which now stays at the reference kVolRef (main.cpp's
// kVolUnity, 100 %); the real volume is g_volReal, applied ONCE, ramped a sample at a time (~5 ms), where the sources are summed before the
// master FX (audioEngineRenderBlock()'s mix loop: the same place in the chain as before, so the same sound at a steady volume). Before, each
// turn stepped every engine's level at its block (a zipper), re-sent the drums' blobs and the sample keys' (bursts in the Pads' 32-deep
// queue). After the mix (the metronome, HP's tone, the recordings' gain) the real volume is read.
constexpr float kVolRef = 0.7f;
float g_masterVolume = kVolRef;
static std::atomic<float> g_volReal{kVolRef};
static float g_volGainCur = -1.0f;   // the audio task's ramped gain (g_volReal / kVolRef); < 0: not started (jumps to the target)
static void smpRefreshGains();   // "SD streaming" section, near the end of this file
// MODE_MASTER's mixer (audio_engine.h): the float gains for the pads' blobs (UI side), Q12 copies for the audio thread
// (4096 = 0 dB), and each source's peak since the UI last read it.
float g_busGain[MIX_COUNT] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
std::atomic<int32_t> g_busGainQ12[MIX_COUNT] = {4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096};
static_assert(MIX_COUNT == 8, "the gains' initializers above");
std::atomic<uint16_t> g_busPeak[MIX_COUNT] = {};
std::atomic<uint16_t> g_drumSynPeak{0};   // METAL / MACHINE's peak (the DRUMS bus without a pad sounding: audioBusPeak())
EnvParams g_mainEnv = {50, 200, 500, 0.5f};   // matches config.h's envTable[ENV_NORMAL]
// Tracked so audioNoteOn() can apply config.h's shapeGain[] compensation — carried over
// from the AMY-era headless RMS sweep but never actually wired into this engine's note-on
// path, which left every shape at the same raw velocity-to-level mapping regardless of how
// much louder its own oscillator/filter combo naturally is (reported: "certain instrument
// sont trop fort par rapport à d'autres").
SynthShape g_currentMainShape = SHAPE_SAW;

bool buildMainGraph(GraphDesc &g) {
    const Registry &reg = g_mainEngine.registry();
    NodeDesc *n;
    if (!g.add_node(reg, N_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, N_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_SAW_;
    // Second, silent-by-default oscillator: the plain T_OSC above only ever has 6 raw
    // waves (sine/saw/pulse/tri/noise/saw-down), so SAW_FM and SUPERSAW previously had no
    // way to actually differ from plain SAW beyond a filter-cutoff nudge — reported
    // directly: "SSAW, SAWFM sonne pareille que SAW". T_OSCX's OSCX_FM2 (real 2-op FM) and
    // OSCX_SSAW (real detuned-unison supersaw) engines cover both; audioSetShape() mutes
    // whichever of N_OSC/N_OSCX a given shape doesn't use via OSC(X)_LEVEL, live, so the
    // graph topology itself never changes between shapes.
    if (!(n = g.add_node(reg, N_OSCX, T_OSCX))) return false;
    n->param[OSCX_LEVEL] = 0;
    if (!(n = g.add_node(reg, N_FILTER, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_LP;
    n->param[FLT_CUTOFF] = 96 * 256;     // pitch units: semitones x 256
    n->param[FLT_RES] = 8000;            // q15
    // FLTA_LADDER, not the default FLTA_SVF: real self-resonant feedback (Moog-like, and
    // arguably more fitting for ACID/ACID_WOBBLE than a generic SVF), but through the
    // cheaper process_lite() path — see kMainVoices's own comment for the CPU budget
    // this was chosen for.
    n->param[FLT_ALGO] = FLTA_LADDER;
    if (!(n = g.add_node(reg, N_ENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = g_mainEnv.atk;
    n->param[ENV_DECAY] = g_mainEnv.dec;
    n->param[ENV_SUSTAIN] = (int32_t)(g_mainEnv.sus * 32767.0f);
    n->param[ENV_RELEASE] = g_mainEnv.rel;
    if (!(n = g.add_node(reg, N_VCA, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 0;             // closed: the envelope opens it
    if (!(n = g.add_node(reg, N_VOICE_OUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = (int32_t)(g_masterVolume * kVolumeHeadroom * 32767.0f);
    n->param[VO_TAIL_MS] = 400;
    if (!g.add_node(reg, N_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, N_MASTER, T_MASTER_OUT)) return false;

    bool ok = true;
    ok &= g.connect(N_NOTE, 0, N_OSC, Dst::In, 0);                          // pitch
    ok &= g.connect(N_NOTE, 0, N_OSCX, Dst::In, 0);                         // pitch
    ok &= g.connect(N_NOTE, 1, N_OSCX, Dst::In, 1);                         // gate (KARP/MODAL retrigger)
    ok &= g.connect(N_NOTE, 1, N_ENV, Dst::In, 0);                          // gate
    ok &= g.connect(N_OSC, 0, N_FILTER, Dst::In, 0);
    ok &= g.connect(N_OSCX, 0, N_FILTER, Dst::In, 0);                       // summed with N_OSC, see N_OSCX's own comment
    ok &= g.connect(N_ENV, 0, N_FILTER, Dst::Param, FLT_CUTOFF, 8192);
    ok &= g.connect(N_FILTER, 0, N_VCA, Dst::In, 0);
    ok &= g.connect(N_ENV, 0, N_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(N_VCA, 0, N_VOICE_OUT, Dst::In, 0);
    ok &= g.connect(N_BUS, 0, N_MASTER, Dst::In, 0);
    ok &= g.connect(N_BUS, 1, N_MASTER, Dst::In, 1);
    return ok;
}

// Hz -> this engine's pitch units (semitone*256, MIDI note * 256, A4=69*256 at 440Hz) —
// used wherever a facade function takes a plain Hz float (T303's cutoff) but the engine's
// own FLT_CUTOFF/OSC_PITCH params expect pitch units.
int32_t hzToPitchUnits(float hz) {
    if (hz < 1.0f) hz = 1.0f;
    return (int32_t)lroundf(69.0f * 256.0f + 12.0f * 256.0f * log2f(hz / 440.0f));
}

// ---- T303 (TB-303-style voice) ----
// audioT303*/audioI303* were pure no-op stubs since Phase 1 (Phase 5 of the fusion plan,
// never done) — confirmed directly: "la 303S ne fait pas de sons". These facade calls are
// shared by every mode that drives a 303 lane (303S/303S2/SS2/GEST and DRUM2's own
// T303 track all call the same audioT303NoteOn/Off/Params/PitchBend), so fixing them here
// fixes all of them at once, not just MODE_303S specifically.
// Design: T_OSC (wave mapped from AMY's own wave ids, see audioT303Wave)->T_FILTER_V
// (FLTA_LADDER — the resonant squelch is the whole point of a 303)->T_ENV (one envelope,
// decay-only like the real instrument's EG, drives BOTH the filter sweep via envMod depth
// and the amplitude)->T_VCA->T_VOICE_OUT. Accent: NOTE_IN's own velocity cable adds a
// little extra brightness and level on top, live, like a real 303's accent knob.
// Slide: NOT the engine's native VoiceMode::Mono+legato+glide — main.cpp's own extensive
// slide/bend call sites (audioT303PitchBend) already assume a live pitch-bend primitive,
// the exact mechanism audioSetPitchBend() uses for SYNTH's own joystick bend, so this
// reuses that rather than redesigning every call site around a native glide.
enum T303Node : int { T3_NOTE = 1, T3_OSC, T3_SHAPE, T3_FILTER, T3_ENV, T3_VCA, T3_VOUT, T3_BUS, T3_MASTER,
                      T3_SUB1, T3_SUB2,     // SW2 sub-octaves (-12 / -24), see audioSW2SetBlend()
                      T3_ACC, T3_LFO };   // T3_LFO: SQ2's pulse-width modulation (audioT303Pwm(), P2)             // the accent: velocity scales the enveloped signal
// 1, not 2: the real TB-303 is monophonic by design (no two notes ever truly overlap —
// a voice-steal on a new note-on while the old one's gate is still high is itself
// authentic 303 behavior, not a compromise). Also halves this engine's own per-block
// cost — found to matter: "303S + DRUMS = bug et lag" traced to 4+ simultaneously-active
// engines (T303 + 3 drum roles) measuring 1754us/block on real hardware against a
// 725.6us budget, a severe super-linear blowup well beyond either side's own additive
// cost (T303 alone ~177us, 3 drums alone ~548us, idle ~61us — additive estimate ~670us,
// not 1754us). The exact mechanism (likely engine-count/context-switch overhead, not
// per-voice DSP) wasn't fully root-caused — this cuts T303's own contribution as the
// most direct lever available without a deeper investigation.
constexpr int kT303Voices = 1;
constexpr float kT303BaseLevel = 0.5f;
float g_t303Volume = -1.0f;   // audioSetT303Volume(); < 0: follows g_masterVolume
float t303Volume() {   // the 303's own level against the master volume (applied at the mix): kVolRef when they are the same
    const float r = g_volReal.load(std::memory_order_relaxed);
    return g_t303Volume < 0.0f || r < 0.005f ? kVolRef : fminf(4.0f * kVolRef, g_t303Volume / r * kVolRef);
}
RoleEngine g_t303Role;
std::atomic<int> g_t303Held{0};       // T303 notes on and not yet off (keeps the engine rendering while held)
float g_t303ReleaseMs = 10.0f;         // its envelope's release (T3_ENV ENV_RELEASE, built at 10)    // reuses the same {ptr, heap, ready, nvoices, activeUntilMs} shape initRoleEngine() already handles
#define g_t303Engine (*g_t303Role.ptr)
int g_t303FilterEdge = -1;    // edge index of ENV->FLT_CUTOFF — audioT303Params' envMod, live, via set_edge_depth
constexpr int32_t kT303CenterPitch = 60 * 256;

bool buildT303Graph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, T3_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, T3_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_SAW_DOWN_;
    // Wavefold (P2's "texture" knob, audioT303Wavefold/WavefoldAsym — was a no-op stub:
    // "le potard 2 n'affecte pas la texture du son"). SHP_MIX starts at 0 (clean
    // passthrough — SHPM_FOLD's sine-based transform always colors the signal some even
    // at low drive, so MIX, not DRIVE alone, is what gives a true "off" position).
    if (!(n = g.add_node(reg, T3_SHAPE, T_SHAPER_V))) return false;
    n->param[SHP_MODE] = SHPM_FOLD; n->param[SHP_DRIVE] = 0; n->param[SHP_MIX] = 0;
    // SW2 sub-octaves (the SWF/SQF/SNF waves): the same wave one and two octaves down, silent
    // (level 0) until audioSW2SetBlend(). They skip the wavefolder like GrvEP's AMY sub
    // channels did (those sat on the dry bus), but go through the 303's own filter.
    if (!(n = g.add_node(reg, T3_SUB1, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_SAW_DOWN_; n->param[OSC_PITCH] = kT303CenterPitch - 12 * 256; n->param[OSC_LEVEL] = 0;
    if (!(n = g.add_node(reg, T3_SUB2, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_SAW_DOWN_; n->param[OSC_PITCH] = kT303CenterPitch - 24 * 256; n->param[OSC_LEVEL] = 0;
    if (!(n = g.add_node(reg, T3_FILTER, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_LP; n->param[FLT_ALGO] = FLTA_LADDER;
    n->param[FLT_CUTOFF] = hzToPitchUnits(500.0f); n->param[FLT_RES] = 20000;
    if (!(n = g.add_node(reg, T3_ENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 2; n->param[ENV_DECAY] = 500; n->param[ENV_SUSTAIN] = 0; n->param[ENV_RELEASE] = 10;
    if (!(n = g.add_node(reg, T3_VCA, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 0;
    // SQ2's PWM (P2, audioT303Pwm()): a sine at ~1.5 Hz on the oscillator's pulse width, silent (level 0) otherwise.
    // A static shaper cannot change a square's timbre (two levels stay two levels): SQ2's P2 used to fold it, which
    // only turned it down (-14 dB at full) — "aucun changement audible" (the owner, 2026-11-16).
    if (!(n = g.add_node(reg, T3_LFO, T_LFO_V))) return false;
    n->param[LFO_RATE] = 1797;   // log2(1.5 Hz) octaves above 1 Hz, x 12 x 256
    n->param[LFO_LEVEL] = 0;
    if (!(n = g.add_node(reg, T3_ACC, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 24576;   // 0.75; the velocity cable adds up to ~0.3 (clamped at unity)
    if (!(n = g.add_node(reg, T3_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = (int32_t)(t303Volume() * kT303BaseLevel * 32767.0f);
    n->param[VO_TAIL_MS] = 550;
    if (!g.add_node(reg, T3_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, T3_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(T3_NOTE, 0, T3_OSC, Dst::In, 0);
    ok &= g.connect(T3_NOTE, 1, T3_ENV, Dst::In, 0);
    ok &= g.connect(T3_OSC, 0, T3_SHAPE, Dst::In, 0);
    ok &= g.connect(T3_LFO, 0, T3_OSC, Dst::Param, OSC_PW);
    ok &= g.connect(T3_SHAPE, 0, T3_FILTER, Dst::In, 0);
    ok &= g.connect(T3_NOTE, 0, T3_SUB1, Dst::In, 0);
    ok &= g.connect(T3_NOTE, 0, T3_SUB2, Dst::In, 0);
    ok &= g.connect(T3_SUB1, 0, T3_FILTER, Dst::In, 0);     // summed with the main oscillator
    ok &= g.connect(T3_SUB2, 0, T3_FILTER, Dst::In, 0);
    g_t303FilterEdge = g.n_edges;
    ok &= g.connect(T3_ENV, 0, T3_FILTER, Dst::Param, FLT_CUTOFF, 16384);
    ok &= g.connect(T3_NOTE, 2, T3_FILTER, Dst::Param, FLT_CUTOFF, 6000);     // accent: velocity brightens the filter
    ok &= g.connect(T3_FILTER, 0, T3_VCA, Dst::In, 0);
    ok &= g.connect(T3_ENV, 0, T3_VCA, Dst::Param, VCA_LEVEL);
    // Accent: velocity scales the enveloped signal (0.75 .. ~1.0). It used to be added to the envelope on T3_VCA,
    // a floor no envelope could close: I303's notes never died away while held, nor stopped at release until the
    // voice was freed (2026-11-02, the SUSTAIN pot's short / held settings).
    ok &= g.connect(T3_VCA, 0, T3_ACC, Dst::In, 0);
    ok &= g.connect(T3_NOTE, 2, T3_ACC, Dst::Param, VCA_LEVEL, 10000);
    ok &= g.connect(T3_ACC, 0, T3_VOUT, Dst::In, 0);
    ok &= g.connect(T3_BUS, 0, T3_MASTER, Dst::In, 0);
    ok &= g.connect(T3_BUS, 1, T3_MASTER, Dst::In, 1);
    return ok;
}

// ---- Modular/wavetable-morph engine (MODE_MODULAR a.k.a. "SERUM" on screen, MODE_AMBIENT,
// MODE_NOOB2, MODE_OMNI2 — mutually exclusive, see config.h's MOD3_OSCA_CH/MOD3_OSCB_CH own
// comment) ----
// Was a complete set of no-op stubs since Phase 1 (Phase 7 of the fusion plan, never done)
// — confirmed directly: every audioModular*() facade function did nothing, so SERUM/
// AMBIENT (and NOOB2/OMNI2, which drive the same two channels) were silent regardless of
// what main.cpp's extensive existing call sites (oscillator table/position, filter,
// envelope, pitch bend, note on/off) sent them.
// Design: ONE T_OSCX macro-oscillator per voice (not two, despite config.h's own "dual-
// wavetable"/osc A+B framing) into a shared filter->env->vca->out, matching the plan doc's
// own Phase 7 design ("T_OSCX's continuous morph parameter replaces the AMY wavetable
// crossfade directly: tableIdx picks one of 9 OSCX_ENGINE values, pos01 drives continuous
// OSCX_MORPH"). tableIdx is passed straight through to OSCX_ENGINE (clamped 0..
// OSCX_ENGINES-1) — the existing kAmbientPresets[] table only ever uses 0-4 (a legacy
// range from the 5 baked-in AMY PCM wavetables this new engine has no equivalent of), so
// this exposes all 9 characters rather than inventing an arbitrary remap with no clearer
// claim to correctness.
// Single-oscillator trade-off (deliberate, not silently dropped): measured directly on real
// ESP32-S3 hardware that a dual-T_OSCX-per-voice design (osc A/B, detuned) cost ~150-180us
// per held note REGARDLESS of which of the 9 OSCX_ENGINE algorithms was selected — OMNI2's
// own normal 3-note chord alone (no drums/T303 involved) measured 1092us/block against the
// 725.6us budget, a ~50% overrun from completely ordinary use, not a rare worst case the
// way MAIN's 8-voice/6-voice trade-off was. Confirmed this isn't fixable by picking a
// cheaper algorithm (Karplus-strong, additive, and supersaw+modal all measured in the same
// ~500-725us range for one held note) — T_OSCX itself is simply an expensive module type
// per instance. Cutting to one oscillator per voice halves the per-note cost, the most
// direct lever that doesn't also cut polyphony (OMNI2's 3-note chord and NOOB2's 4-voice
// pool both need their full voice count to avoid audible voice-stealing). Cost: no more
// osc A/B detune/chorus thickening — ch==MOD3_OSCB_CH's calls
// (audioModularOscInit/SetTable/SetWtPos) are harmless no-ops now, and audioModularNoteOn's
// detuneSemisB argument is unused. Every kAmbientPresets[] entry's oscBTable/oscBPos/
// detuneSemisB fields are consequently dead data, not wrong data — left as-is rather than
// scrubbed, since main.cpp's own preset-apply code can keep reading them without error.
enum ModNode : int { MODN_NOTE = 1, MODN_OSC, MODN_FILTER, MODN_ENV, MODN_VCA, MODN_VOUT, MODN_BUS, MODN_MASTER };
constexpr int kModVoices = 4;    // OMNI2's 3-note chord-grid + NOOB2's 4-voice pool
constexpr float kModBaseLevel = 0.5f;
RoleEngine g_modRole;
#define g_modEngine (*g_modRole.ptr)
// The shared pitch-bend ratio (audioModularSetPitchBend) writes OSCX_PITCH — tracked so a
// bend can be recomputed without needing any other state (no more osc B detune to sum with
// it, now that there's only one oscillator).
float g_modBendSemis = 0.0f;
// Notes held right now (gate open) — unlike T303/drums (always a bounded decay-only
// envelope, see T3_ENV's ENV_SUSTAIN=0 above), this engine's own envelope has a real
// sustain stage (pads/drones are meant to be held indefinitely), so the fixed "note-on +
// longest possible decay" render window every other RoleEngine uses would silently cut off
// a long-held note. Rendering continues unconditionally while this is nonzero; only once
// the last note releases does the usual fixed-margin window (audioModularNoteOff) apply,
// covering just the release tail.
int g_modHeldNotes = 0;
float g_modEnvReleaseMs = 400.0f;   // last value sent via audioModularSetEnvelope — sizes the post-release render window

bool buildModularGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, MODN_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, MODN_OSC, T_OSCX))) return false;
    n->param[OSCX_ENGINE] = OSCX_ADD;
    n->param[OSCX_LEVEL] = kUnity;
    if (!(n = g.add_node(reg, MODN_FILTER, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_LP;
    n->param[FLT_CUTOFF] = hzToPitchUnits(4000.0f);
    n->param[FLT_RES] = 4000;
    n->param[FLT_ALGO] = FLTA_LADDER;
    if (!(n = g.add_node(reg, MODN_ENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 50; n->param[ENV_DECAY] = 300; n->param[ENV_SUSTAIN] = (int32_t)(0.7f * 32767.0f); n->param[ENV_RELEASE] = 400;
    if (!(n = g.add_node(reg, MODN_VCA, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, MODN_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = (int32_t)(g_masterVolume * kModBaseLevel * 32767.0f);
    n->param[VO_TAIL_MS] = 600;
    if (!g.add_node(reg, MODN_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, MODN_MASTER, T_MASTER_OUT)) return false;

    bool ok = true;
    ok &= g.connect(MODN_NOTE, 0, MODN_OSC, Dst::In, 0);                     // pitch
    ok &= g.connect(MODN_NOTE, 1, MODN_OSC, Dst::In, 1);                     // gate
    ok &= g.connect(MODN_NOTE, 1, MODN_ENV, Dst::In, 0);                     // gate
    ok &= g.connect(MODN_OSC, 0, MODN_FILTER, Dst::In, 0);
    ok &= g.connect(MODN_ENV, 0, MODN_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(MODN_FILTER, 0, MODN_VCA, Dst::In, 0);
    ok &= g.connect(MODN_VCA, 0, MODN_VOUT, Dst::In, 0);
    ok &= g.connect(MODN_BUS, 0, MODN_MASTER, Dst::In, 0);
    ok &= g.connect(MODN_BUS, 1, MODN_MASTER, Dst::In, 1);
    return ok;
}

// ---- Per-role drum graphs ----
// Only used now as one-shot "cook to sample" sources (see cookDrumSample(), below) — not
// as live playback voices any more (see that section's own comment for why). Kept exactly
// as tuned when they still were live voices; the cooked level just needs to be reasonable
// (not clipped, not silent) since PadBlob.gain controls the real playback level.
enum class DrumRole { Kick, Tom, Snare, Clap, HihatClosed, HihatOpen, Zap, Sweep, Blip, Rise, Count };
constexpr int kDrumRoleCount = (int)DrumRole::Count;
constexpr int32_t kDrumVoLevel[kDrumRoleCount] = {
    // Kick, Tom, Snare, Clap, HihatClosed, HihatOpen — relative balance, tuned by ear
    // against each other (not against the main synth voice, see kDrumBaseLevel).
    (int32_t)(kDrumBaseLevel * 1.4f * 32767),    // Kick: +3 dB with its saturation (2026-11-30, "le kick s'entend peu")
    (int32_t)(kDrumBaseLevel * 0.8f * 32767),
    (int32_t)(kDrumBaseLevel * 0.9f * 32767),
    (int32_t)(kDrumBaseLevel * 0.8f * 32767),
    (int32_t)(kDrumBaseLevel * 0.55f * 32767),
    (int32_t)(kDrumBaseLevel * 0.6f * 32767),
    (int32_t)(kDrumBaseLevel * 1.3f * 32767),    // Zap   (2026-11-25: the FX drums on DRUM2 pads 2 / 7; about the kick's level)
    (int32_t)(kDrumBaseLevel * 1.5f * 32767),    // Sweep
    (int32_t)(kDrumBaseLevel * 0.8f * 32767),    // Blip
    (int32_t)(kDrumBaseLevel * 1.8f * 32767),    // Rise (its 200 ms swell: the loudest it can be, q15)
};

// Kick: a sine with a fast downward pitch sweep (classic 808/909 "thump") — its own pitch
// envelope (PENV) modulates OSC_PITCH live, decaying from +18 semitones to 0 over ~60ms,
// well before the amplitude envelope (AENV) has finished its own ~380ms decay.
#ifndef KICK_SAT_DRIVE
#define KICK_SAT_DRIVE 384   // octaves of gain, Q8: x2.8
#endif
enum KickNode : int { KK_NOTE = 1, KK_OSC, KK_PENV, KK_AENV, KK_VCA, KK_VOUT, KK_BUS, KK_MASTER, KK_SAT };
bool buildKickGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, KK_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, KK_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_SINE_;
    n->param[OSC_PITCH_MOD] = 18 * 256;
    if (!(n = g.add_node(reg, KK_PENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 60; n->param[ENV_SUSTAIN] = 0; n->param[ENV_RELEASE] = 10;
    if (!(n = g.add_node(reg, KK_AENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 380; n->param[ENV_SUSTAIN] = kUnity; n->param[ENV_RELEASE] = 30;   // sustained: see kDrumSamples
    if (!(n = g.add_node(reg, KK_VCA, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 0;
    // a soft saturation (2026-11-30, the owner: "le kick de drum s'entend peu par rapport aux autres drums"): its sine sits near 65 Hz,
    // below what HWV2's small speaker gives back; the odd harmonics tanh adds are heard there, the pitch unchanged
    if (!(n = g.add_node(reg, KK_SAT, T_SHAPER_V))) return false;
    n->param[SHP_MODE] = SHPM_TANH; n->param[SHP_DRIVE] = KICK_SAT_DRIVE; n->param[SHP_MIX] = kUnity;
    if (!(n = g.add_node(reg, KK_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Kick]; n->param[VO_TAIL_MS] = 450;
    if (!g.add_node(reg, KK_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, KK_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(KK_NOTE, 0, KK_OSC, Dst::In, 0);
    ok &= g.connect(KK_NOTE, 1, KK_PENV, Dst::In, 0);
    ok &= g.connect(KK_NOTE, 1, KK_AENV, Dst::In, 0);
    ok &= g.connect(KK_PENV, 0, KK_OSC, Dst::Param, OSC_PITCH, kUnity);
    ok &= g.connect(KK_OSC, 0, KK_VCA, Dst::In, 0);
    ok &= g.connect(KK_AENV, 0, KK_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(KK_VCA, 0, KK_SAT, Dst::In, 0);
    ok &= g.connect(KK_SAT, 0, KK_VOUT, Dst::In, 0);
    ok &= g.connect(KK_BUS, 0, KK_MASTER, Dst::In, 0);
    ok &= g.connect(KK_BUS, 1, KK_MASTER, Dst::In, 1);
    return ok;
}

// Tom: same shape as the kick but a much smaller pitch drop and a resonant low-pass for a
// more "boingy" tonal character — reused for DRUM2's BNG and DRUMS2/3's LT/HT (their own
// per-hit pitch value is what tells them apart, safely, via NOTE_IN's cable).
enum TomNode : int { TM_NOTE = 1, TM_OSC, TM_PENV, TM_AENV, TM_FILT, TM_VCA, TM_VOUT, TM_BUS, TM_MASTER };
bool buildTomGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, TM_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, TM_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_TRI_;
    n->param[OSC_PITCH_MOD] = 6 * 256;
    if (!(n = g.add_node(reg, TM_PENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 50; n->param[ENV_SUSTAIN] = 0; n->param[ENV_RELEASE] = 10;
    if (!(n = g.add_node(reg, TM_AENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 260; n->param[ENV_SUSTAIN] = kUnity; n->param[ENV_RELEASE] = 25;
    if (!(n = g.add_node(reg, TM_FILT, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_LP; n->param[FLT_CUTOFF] = 85 * 256; n->param[FLT_RES] = 11000;
    if (!(n = g.add_node(reg, TM_VCA, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, TM_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Tom]; n->param[VO_TAIL_MS] = 300;
    if (!g.add_node(reg, TM_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, TM_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(TM_NOTE, 0, TM_OSC, Dst::In, 0);
    ok &= g.connect(TM_NOTE, 1, TM_PENV, Dst::In, 0);
    ok &= g.connect(TM_NOTE, 1, TM_AENV, Dst::In, 0);
    ok &= g.connect(TM_PENV, 0, TM_OSC, Dst::Param, OSC_PITCH, kUnity);
    ok &= g.connect(TM_OSC, 0, TM_FILT, Dst::In, 0);
    ok &= g.connect(TM_FILT, 0, TM_VCA, Dst::In, 0);
    ok &= g.connect(TM_AENV, 0, TM_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(TM_VCA, 0, TM_VOUT, Dst::In, 0);
    ok &= g.connect(TM_BUS, 0, TM_MASTER, Dst::In, 0);
    ok &= g.connect(TM_BUS, 1, TM_MASTER, Dst::In, 1);
    return ok;
}

// Snare: a short tonal "pop" (tone) mixed with filtered noise (the "hiss"/"rattle") —
// each half has its own envelope, mixed post-VCA via Mix4 so one doesn't bleed the other's
// decay time the way the old shared-node design did.
enum SnareNode : int { SN_NOTE = 1, SN_OSCT, SN_OSCN, SN_TENV, SN_NENV, SN_FILT, SN_TVCA, SN_NVCA, SN_MIX, SN_VOUT, SN_BUS, SN_MASTER };
bool buildSnareGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, SN_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, SN_OSCT, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_TRI_; n->param[OSC_PITCH] = 55 * 256;
    if (!(n = g.add_node(reg, SN_OSCN, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_NOISE_;
    if (!(n = g.add_node(reg, SN_TENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 80; n->param[ENV_SUSTAIN] = 0; n->param[ENV_RELEASE] = 10;
    if (!(n = g.add_node(reg, SN_NENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 170; n->param[ENV_SUSTAIN] = kUnity; n->param[ENV_RELEASE] = 20;   // the noise sustains, the tone stays a short pop
    if (!(n = g.add_node(reg, SN_FILT, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_HP; n->param[FLT_CUTOFF] = 78 * 256; n->param[FLT_RES] = 4000;
    if (!(n = g.add_node(reg, SN_TVCA, T_VCA_V))) return false; n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, SN_NVCA, T_VCA_V))) return false; n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, SN_MIX, T_MIX4_V))) return false;
    n->param[0] = 16000; n->param[1] = kUnity;   // tone a bit under the noise, matches a classic snare balance
    if (!(n = g.add_node(reg, SN_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Snare]; n->param[VO_TAIL_MS] = 220;
    if (!g.add_node(reg, SN_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, SN_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(SN_NOTE, 1, SN_TENV, Dst::In, 0);
    ok &= g.connect(SN_NOTE, 1, SN_NENV, Dst::In, 0);
    ok &= g.connect(SN_OSCT, 0, SN_TVCA, Dst::In, 0);
    ok &= g.connect(SN_TENV, 0, SN_TVCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(SN_OSCN, 0, SN_FILT, Dst::In, 0);
    ok &= g.connect(SN_FILT, 0, SN_NVCA, Dst::In, 0);
    ok &= g.connect(SN_NENV, 0, SN_NVCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(SN_TVCA, 0, SN_MIX, Dst::In, 0);
    ok &= g.connect(SN_NVCA, 0, SN_MIX, Dst::In, 1);
    ok &= g.connect(SN_MIX, 0, SN_VOUT, Dst::In, 0);
    ok &= g.connect(SN_BUS, 0, SN_MASTER, Dst::In, 0);
    ok &= g.connect(SN_BUS, 1, SN_MASTER, Dst::In, 1);
    return ok;
}

// Clap: filtered noise burst, brighter and shorter than the snare's noise half — a single
// burst (no flam/multi-hit detail, a known simplification).
enum ClapNode : int { CP_NOTE = 1, CP_OSC, CP_FILT, CP_ENV, CP_VCA, CP_VOUT, CP_BUS, CP_MASTER };
bool buildClapGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, CP_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, CP_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_NOISE_;
    if (!(n = g.add_node(reg, CP_FILT, T_FILTER_V))) return false;
    // FLTM_HP, not the original FLTM_BP: a narrow resonant bandpass only passes a thin
    // slice of broadband noise's spectrum, so its aggregate output is inherently much
    // quieter than a highpass's for the same input level (by design — "normalised: 0dB
    // at the centre" only helps a tone sitting AT that one frequency, not noise spread
    // across all of them) — measured directly at 5.8% peak vs. the other noise-based
    // roles' 30-55%, not a level-tuning gap a bigger VO_LEVEL alone could close cleanly.
    n->param[FLT_MODE] = FLTM_HP; n->param[FLT_CUTOFF] = 92 * 256; n->param[FLT_RES] = 5000;
    if (!(n = g.add_node(reg, CP_ENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 110; n->param[ENV_SUSTAIN] = 12000; n->param[ENV_RELEASE] = 15;   // the burst, then a sustained hiss
    if (!(n = g.add_node(reg, CP_VCA, T_VCA_V))) return false; n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, CP_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Clap]; n->param[VO_TAIL_MS] = 150;
    if (!g.add_node(reg, CP_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, CP_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(CP_NOTE, 1, CP_ENV, Dst::In, 0);
    ok &= g.connect(CP_OSC, 0, CP_FILT, Dst::In, 0);
    ok &= g.connect(CP_FILT, 0, CP_VCA, Dst::In, 0);
    ok &= g.connect(CP_ENV, 0, CP_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(CP_VCA, 0, CP_VOUT, Dst::In, 0);
    ok &= g.connect(CP_BUS, 0, CP_MASTER, Dst::In, 0);
    ok &= g.connect(CP_BUS, 1, CP_MASTER, Dst::In, 1);
    return ok;
}

// Hihat closed/open share this same shape (bright high-passed noise), only decay/release
// differ — built by one function parameterized on role, called twice.
enum HatNode : int { HT_NOTE = 1, HT_OSC, HT_FILT, HT_ENV, HT_VCA, HT_VOUT, HT_BUS, HT_MASTER };
bool buildHatGraph(GraphDesc &g, const Registry &reg, bool open) {
    NodeDesc *n;
    if (!g.add_node(reg, HT_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, HT_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_NOISE_;
    if (!(n = g.add_node(reg, HT_FILT, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_HP; n->param[FLT_CUTOFF] = 104 * 256; n->param[FLT_RES] = 2500;
    if (!(n = g.add_node(reg, HT_ENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = open ? 320 : 45; n->param[ENV_SUSTAIN] = kUnity; n->param[ENV_RELEASE] = open ? 40 : 8;
    if (!(n = g.add_node(reg, HT_VCA, T_VCA_V))) return false; n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, HT_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[open ? (int)DrumRole::HihatOpen : (int)DrumRole::HihatClosed];
    n->param[VO_TAIL_MS] = open ? 350 : 60;
    if (!g.add_node(reg, HT_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, HT_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(HT_NOTE, 1, HT_ENV, Dst::In, 0);
    ok &= g.connect(HT_OSC, 0, HT_FILT, Dst::In, 0);
    ok &= g.connect(HT_FILT, 0, HT_VCA, Dst::In, 0);
    ok &= g.connect(HT_ENV, 0, HT_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(HT_VCA, 0, HT_VOUT, Dst::In, 0);
    ok &= g.connect(HT_BUS, 0, HT_MASTER, Dst::In, 0);
    ok &= g.connect(HT_BUS, 1, HT_MASTER, Dst::In, 1);
    return ok;
}
bool buildHatClosedGraph(GraphDesc &g, const Registry &reg) { return buildHatGraph(g, reg, false); }
bool buildHatOpenGraph(GraphDesc &g, const Registry &reg) { return buildHatGraph(g, reg, true); }

// The FX drums (2026-11-25, the owner: "supprime 2 drums batterie afin d'avoir des drums FX à la place"): DRUM2's
// pads 2 (HHC, the same closed hat as CHH) and 7 (RDE, the same open hat as OHH) became a ZAP and a SWP.
// Zap: a triangle diving 4 octaves to its note in ~140 ms (a laser), then its body held (loop) like the kick's.
enum ZapNode : int { ZP_NOTE = 1, ZP_OSC, ZP_PENV, ZP_AENV, ZP_VCA, ZP_VOUT, ZP_BUS, ZP_MASTER };
bool buildZapGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, ZP_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, ZP_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_TRI_;
    n->param[OSC_PITCH_MOD] = 48 * 256;
    if (!(n = g.add_node(reg, ZP_PENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 140; n->param[ENV_SUSTAIN] = 0; n->param[ENV_RELEASE] = 10;
    n->param[ENV_D_CURVE] = 24000;   // fast at first: the dive
    if (!(n = g.add_node(reg, ZP_AENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 200; n->param[ENV_SUSTAIN] = kUnity; n->param[ENV_RELEASE] = 20;
    if (!(n = g.add_node(reg, ZP_VCA, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, ZP_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Zap]; n->param[VO_TAIL_MS] = 300;
    if (!g.add_node(reg, ZP_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, ZP_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(ZP_NOTE, 0, ZP_OSC, Dst::In, 0);
    ok &= g.connect(ZP_NOTE, 1, ZP_PENV, Dst::In, 0);
    ok &= g.connect(ZP_NOTE, 1, ZP_AENV, Dst::In, 0);
    ok &= g.connect(ZP_PENV, 0, ZP_OSC, Dst::Param, OSC_PITCH, kUnity);
    ok &= g.connect(ZP_OSC, 0, ZP_VCA, Dst::In, 0);
    ok &= g.connect(ZP_AENV, 0, ZP_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(ZP_VCA, 0, ZP_VOUT, Dst::In, 0);
    ok &= g.connect(ZP_BUS, 0, ZP_MASTER, Dst::In, 0);
    ok &= g.connect(ZP_BUS, 1, ZP_MASTER, Dst::In, 1);
    return ok;
}
// Sweep: noise through a resonant low-pass falling ~5 octaves (8 kHz -> 260 Hz) in ~180 ms (a whoosh down), then its
// low rumble held (loop).
enum SweepNode : int { SW_NOTE = 1, SW_OSC, SW_FILT, SW_FENV, SW_AENV, SW_VCA, SW_VOUT, SW_BUS, SW_MASTER };
bool buildSweepGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, SW_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, SW_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_NOISE_;
    if (!(n = g.add_node(reg, SW_FILT, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_LP; n->param[FLT_CUTOFF] = 60 * 256; n->param[FLT_RES] = 22000;
    n->param[FLT_CUT_MOD] = 60 * 256;
    if (!(n = g.add_node(reg, SW_FENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 180; n->param[ENV_SUSTAIN] = 0; n->param[ENV_RELEASE] = 10;
    if (!(n = g.add_node(reg, SW_AENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 4; n->param[ENV_DECAY] = 180; n->param[ENV_SUSTAIN] = 16000; n->param[ENV_RELEASE] = 30;
    if (!(n = g.add_node(reg, SW_VCA, T_VCA_V))) return false; n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, SW_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Sweep]; n->param[VO_TAIL_MS] = 300;
    if (!g.add_node(reg, SW_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, SW_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(SW_NOTE, 1, SW_FENV, Dst::In, 0);
    ok &= g.connect(SW_NOTE, 1, SW_AENV, Dst::In, 0);
    ok &= g.connect(SW_FENV, 0, SW_FILT, Dst::Param, FLT_CUTOFF, kUnity);
    ok &= g.connect(SW_OSC, 0, SW_FILT, Dst::In, 0);
    ok &= g.connect(SW_FILT, 0, SW_VCA, Dst::In, 0);
    ok &= g.connect(SW_AENV, 0, SW_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(SW_VCA, 0, SW_VOUT, Dst::In, 0);
    ok &= g.connect(SW_BUS, 0, SW_MASTER, Dst::In, 0);
    ok &= g.connect(SW_BUS, 1, SW_MASTER, Dst::In, 1);
    return ok;
}

// Blip (2026-11-25, the FX drums are 4): a pulse chirping UP two octaves to its note in ~40 ms, short.
enum BlipNode : int { BL_NOTE = 1, BL_OSC, BL_PENV, BL_AENV, BL_VCA, BL_VOUT, BL_BUS, BL_MASTER };
bool buildBlipGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, BL_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, BL_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_PULSE_;
    n->param[OSC_PITCH_MOD] = 24 * 256;
    if (!(n = g.add_node(reg, BL_PENV, T_ENV))) return false;   // 1 at the start, falling to 0: cabled inverted, -24 -> 0 semitones
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 40; n->param[ENV_SUSTAIN] = 0; n->param[ENV_RELEASE] = 10;
    if (!(n = g.add_node(reg, BL_AENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 1; n->param[ENV_DECAY] = 60; n->param[ENV_SUSTAIN] = 14000; n->param[ENV_RELEASE] = 10;
    if (!(n = g.add_node(reg, BL_VCA, T_VCA_V))) return false;
    n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, BL_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Blip]; n->param[VO_TAIL_MS] = 100;
    if (!g.add_node(reg, BL_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, BL_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(BL_NOTE, 0, BL_OSC, Dst::In, 0);
    ok &= g.connect(BL_NOTE, 1, BL_PENV, Dst::In, 0);
    ok &= g.connect(BL_NOTE, 1, BL_AENV, Dst::In, 0);
    ok &= g.connect(BL_PENV, 0, BL_OSC, Dst::Param, OSC_PITCH, -kUnity);   // inverted: the pitch climbs to the note
    ok &= g.connect(BL_OSC, 0, BL_VCA, Dst::In, 0);
    ok &= g.connect(BL_AENV, 0, BL_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(BL_VCA, 0, BL_VOUT, Dst::In, 0);
    ok &= g.connect(BL_BUS, 0, BL_MASTER, Dst::In, 0);
    ok &= g.connect(BL_BUS, 1, BL_MASTER, Dst::In, 1);
    return ok;
}
// Rise: noise swelling through a resonant low-pass that opens ~5 octaves (260 Hz -> 8 kHz) in ~200 ms (a riser), then
// its bright hiss held (loop).
enum RiseNode : int { RS_NOTE = 1, RS_OSC, RS_FILT, RS_FENV, RS_AENV, RS_VCA, RS_VOUT, RS_BUS, RS_MASTER };
bool buildRiseGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, RS_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, RS_OSC, T_OSC))) return false;
    n->param[OSC_WAVE] = WAVE_NOISE_;
    if (!(n = g.add_node(reg, RS_FILT, T_FILTER_V))) return false;
    n->param[FLT_MODE] = FLTM_LP; n->param[FLT_CUTOFF] = 60 * 256; n->param[FLT_RES] = 20000;
    n->param[FLT_CUT_MOD] = 60 * 256;
    if (!(n = g.add_node(reg, RS_FENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 200; n->param[ENV_DECAY] = 10; n->param[ENV_SUSTAIN] = kUnity; n->param[ENV_RELEASE] = 10;
    n->param[ENV_A_CURVE] = -16000;   // slow at first: the rise speeds up
    if (!(n = g.add_node(reg, RS_AENV, T_ENV))) return false;
    n->param[ENV_ATTACK] = 180; n->param[ENV_DECAY] = 10; n->param[ENV_SUSTAIN] = kUnity; n->param[ENV_RELEASE] = 30;
    if (!(n = g.add_node(reg, RS_VCA, T_VCA_V))) return false; n->param[VCA_LEVEL] = 0;
    if (!(n = g.add_node(reg, RS_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = kDrumVoLevel[(int)DrumRole::Rise]; n->param[VO_TAIL_MS] = 200;
    if (!g.add_node(reg, RS_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, RS_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(RS_NOTE, 1, RS_FENV, Dst::In, 0);
    ok &= g.connect(RS_NOTE, 1, RS_AENV, Dst::In, 0);
    ok &= g.connect(RS_FENV, 0, RS_FILT, Dst::Param, FLT_CUTOFF, kUnity);
    ok &= g.connect(RS_OSC, 0, RS_FILT, Dst::In, 0);
    ok &= g.connect(RS_FILT, 0, RS_VCA, Dst::In, 0);
    ok &= g.connect(RS_AENV, 0, RS_VCA, Dst::Param, VCA_LEVEL);
    ok &= g.connect(RS_VCA, 0, RS_VOUT, Dst::In, 0);
    ok &= g.connect(RS_BUS, 0, RS_MASTER, Dst::In, 0);
    ok &= g.connect(RS_BUS, 1, RS_MASTER, Dst::In, 1);
    return ok;
}

// Shared PSRAM-or-malloc init, register, build, load sequence — was hand-copied twice
// already for g_mainEngine/g_drumEngine before this; factored out now that it's x6.

// The graph being built (a GraphDesc is ~6KB). These used to be three function-static
// GraphDescs (initRoleEngine/initPadsEngine/audioInit) — 17.9KB of internal RAM the board
// doesn't have: measured 2.6KB of internal heap left after boot, so the first SD file
// opened by the sample streaming (newlib's per-FILE lock) aborted. Builds only happen
// one at a time on the control side and Engine::load() only reads the graph, so one
// PSRAM scratch serves them all.
static GraphDesc &scratchGraph() {
    static GraphDesc *g = static_cast<GraphDesc *>(smpBigAlloc(sizeof(GraphDesc)));
    return *new (g) GraphDesc();
}

// heapBytes 0: a part, on the shared arena (g_arenaMtx held by the caller); otherwise a temporary engine with its own heap.
bool initRoleEngine(RoleEngine &re, size_t heapBytes, int nvoices, bool (*build)(GraphDesc &, const Registry &),
                     void (*extraRegister)(Registry &) = nullptr) {
    Heap *heap = &g_arena;
    if (heapBytes) {
#ifdef GRVEP_FUSION_USE_PSRAM
        void *mem = heap_caps_malloc(heapBytes, MALLOC_CAP_SPIRAM);
        void *engMem = heap_caps_malloc(sizeof(Engine), MALLOC_CAP_SPIRAM);
#else
        void *mem = malloc(heapBytes);
        void *engMem = malloc(sizeof(Engine));
#endif
        if (!mem || !engMem) return false;
        re.ptr = new (engMem) Engine();
        re.rawMem = mem;
        re.heap.init(mem, heapBytes);
        heap = &re.heap;
    } else if (!(re.ptr = arenaEngine())) {
        return false;
    }
    Memory memCfg{heap, heap};
    if (!re.ptr->init(memCfg, nvoices)) return false;
    register_synth_modules(re.ptr->registry());
    if (extraRegister) extraRegister(re.ptr->registry());
    GraphDesc &g = scratchGraph();
    if (!build(g, re.ptr->registry())) return false;
    if (re.ptr->load(g, nvoices) != Err::Ok) return false;
    re.nvoices = nvoices;
    re.ready = true;
    return true;
}

// ---- Drums, take 3: cooked samples through one shared Pads engine ----
// The 6-separate-live-engines design (one Engine per drum role, see RoleEngine's own
// comment above) correctly fixed the earlier cross-voice corruption bug, but introduced
// a severe performance cliff found this session ("303S + DRUMS = bug et lag"): 4 or more
// of these small Engine instances simultaneously active measured a 2.26x super-linear
// jump in render cost on real ESP32-S3 hardware (1216us for 4 vs. an additive estimate of
// ~700us), well past the 725.6us block budget — T303 alone added a 4th on top of 3 drum
// roles and tipped it over. The buildXGraph() live-synthesis graphs above are repurposed
// as one-shot "cook to sample" sources instead: render each once into a resident .smp
// file (smp_format.h's smp_build()), load all 6 into one Engine running the vendored
// Pads module (engine/modules/sampler_modules.h, T_PADS — built-in choke groups, up to 64
// pads, one shared voice pool) instead of a separate live-synthesis Engine per role. Total
// simultaneously-active Engines drops to 3 (main + T303 + Pads), under the measured
// threshold. Known trade-offs, not silently dropped: DRUMS2/3's decay pot no longer
// live-retunes a hit's envelope (samples play their cooked-in length); per-pad "tone"/
// pitch is now a fixed PadBlob.tune pitch-shift of a cooked sample, not a cable-driven
// live oscillator pitch.
//
// StorageDevice (engine/sampler/storage.h) needs an implementation per backend — the
// vendored engine/ tree only brought in {core,dsp,modules,mi,sampler,offline}, not the
// reference app's own SdStorage (POSIX fd-based)/SimStorage (timing-modeled), neither of
// which matches how this project already talks to its SD card (Arduino's SD.h/File, the
// exact API src/main.cpp already uses on both ESP32 and the simulator — simulator/hal/
// SD.h maps it to ~/Music/). Every read here completes synchronously inside submit()
// itself rather than modeling real async I/O — storage.h's own doc explicitly allows this
// ("memory-mapped flash/PSRAM (completes at once)"). Synchronous is still right now that
// the sample keys, the preview and MODE_DJ stream through it too: every read runs on
// smpLoaderTask (see "SD streaming" below), never on the audio path, so a slow card read
// only delays that task — the Sampler voices ride out a late block with their own
// underrun fade.
//
// Streaming reads 4 KB blocks continuously, so files stay OPEN between reads (the first
// version reopened the file for every block — fine for 7 drum samples loaded once at
// boot, far too slow for a stream). Only kOpenMax at once: the ESP32 SD driver's own
// default is 5 open files for the whole firmware (SD.begin(), max_files), shared with
// main.cpp's own browsing/loading, so the least recently used one is closed and reopened
// on its next read instead.
#if defined(GRVEP_HWV2) && defined(ESP_PLATFORM) && !defined(SIMULATOR)
#define SD_FD_READS 1   // (see SdFileStorage::fdOf())
#include <fcntl.h>
#include <unistd.h>
#else
#define SD_FD_READS 0
#endif
class SdFileStorage : public StorageDevice {
public:
    FileHandle open(const char *name) override {
        std::lock_guard<std::mutex> lk(mtx_);
        if (!path_ && !(path_ = static_cast<char (*)[128]>(smpBigAlloc(sizeof(char[128]) * kMaxFiles)))) return -1;
        for (int i = 0; i < kMaxFiles; i++) if (used_[i] && strcmp(path_[i], name) == 0) { refs_[i]++; return i; }
        for (int i = 0; i < kMaxFiles; i++) if (!used_[i]) {
            File f = SD.open(name, FILE_READ);
            if (!f) return -1;
            strncpy(path_[i], name, sizeof(path_[i]) - 1);
            path_[i][sizeof(path_[i]) - 1] = 0;
            size_[i] = f.size();
            f.close();
            used_[i] = true;
            refs_[i] = 1;
            return i;
        }
        return -1;
    }
    void forget(FileHandle f) override {
        std::lock_guard<std::mutex> lk(mtx_);
        if (f < 0 || f >= kMaxFiles || !used_[f] || --refs_[f] > 0) return;
        used_[f] = false;
        for (Open &o : open_) if (o.handle == f) { o.file.close(); o.handle = -1; }
#if SD_FD_READS
        for (OpenFd &o : fds_) if (o.handle == f) { ::close(o.fd); o.handle = -1; o.fd = -1; }
#endif
    }
    uint32_t size(FileHandle f) const override { return (f >= 0 && f < kMaxFiles && used_[f]) ? size_[f] : 0; }
    // The reads one pump() may do (-1: any), when they run inline on the loader (the simulator, or no reader task): the loader
    // pumps at a raised priority, above loop(); a pump that read 5 blocks in a row kept the UI off core 0 for 92 ms.
    void setReadBudget(int n) { budget_ = n; }
    // The board's reads on their own task (2026-11-23): a 4 KB read is ~7.6 ms of polled SPI on the board's card, ~50-80 a
    // second while ALEA streams. On the loader (core 0, above loop()) they stalled the UI 50 ms in every mode ("ça fait lag
    // les autres modes"); pinned to core 1 they had only what the audio left (~45 a second: underruns). The reader is not
    // pinned and runs below loop(): on core 1 whenever the audio task waits, on core 0 whenever the UI does. It uses no FPU
    // (an Xtensa task using it gets pinned to that core). submit() queues, poll() returns what it read.
    bool startReader() {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        reqQ_ = xQueueCreate(kMaxQueue, sizeof(IoRead));
        doneQ_ = xQueueCreate(kMaxQueue, sizeof(IoDone));
        if (!reqQ_ || !doneQ_) return false;
        // (its stack in PSRAM, 2027-01-02: 6 KB of the internal RAM back, as "pjRec" / "photo", which read the card too)
        async_ = xTaskCreatePinnedToCoreWithCaps(readerMain, "sdRead", 6144, this, kReaderPrio, nullptr, tskNO_AFFINITY, MALLOC_CAP_SPIRAM) == pdPASS;
#endif
        return async_;
    }
    bool submit(const IoRead &r, uint64_t) override {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        if (async_) {
            if (inflight_ >= kMaxQueue || xQueueSend(reqQ_, &r, 0) != pdTRUE) return false;
            inflight_++;
            return true;
        }
#endif
        if (qn_ >= kMaxQueue || budget_ == 0) return false;
        if (budget_ > 0) budget_--;
        q_[qn_].tag = r.tag;
        q_[qn_].ok = read(r);
        qn_++;
        return true;
    }
    // Closes every open file (MODE_USB: no FatFs file may outlive the card being handed to the host). Reads reopen them.
    void closeAll() {
        std::lock_guard<std::mutex> lk(mtx_);
        for (Open &o : open_) if (o.handle >= 0) { o.file.close(); o.handle = -1; }
#if SD_FD_READS
        for (OpenFd &o : fds_) if (o.handle >= 0) { ::close(o.fd); o.handle = -1; o.fd = -1; }
#endif
    }
    bool poll(IoDone &d, uint64_t) override {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        if (async_) {
            if (xQueueReceive(doneQ_, &d, 0) != pdTRUE) return false;
            inflight_--;
            return true;
        }
#endif
        if (qn_ == 0) return false;
        d = q_[0];
        for (int i = 1; i < qn_; i++) q_[i - 1] = q_[i];
        qn_--;
        return true;
    }
    int pending() const override { return async_ ? inflight_ : qn_; }
    std::atomic<int> failReads{0}, failSkip{0};   // tests: the next N reads fail (a card error)
    std::atomic<uint32_t> readUs{0}, readN{0}, readMaxUs{0}, opens{0};
    std::atomic<uint32_t> totUs{0}, totN{0}, totMaxUs{0};   // the same, never reset (the board bridge's smprdus / smprdmax)

private:
    bool read(const IoRead &r) {
        std::lock_guard<std::mutex> lk(mtx_);
        bool ok = false;
        const uint32_t t0 = micros();
        if (r.file >= 0 && r.file < kMaxFiles && used_[r.file]) {
#if SD_FD_READS
            const int fd = g_sdFdReads ? fdOf(r.file) : -1;
            if (!g_sdFdReads) { File *f = file(r.file); if (f && f->seek(r.offset)) ok = (f->read((uint8_t *)r.dst, r.bytes) == (int)r.bytes); }
            else if (fd >= 0 && !bounce_ && lseek(fd, (off_t)r.offset, SEEK_SET) == (off_t)r.offset) {
                // no 4 KB of internal RAM left for the buffer (2027-01-02: every read failed until a restart): a sector at a time, slower
                uint8_t sec[512];
                ok = true;
                for (uint32_t done = 0; ok && done < r.bytes; done += sizeof sec) {
                    const uint32_t n = r.bytes - done < sizeof sec ? r.bytes - done : (uint32_t)sizeof sec;
                    ok = ::read(fd, sec, n) == (ssize_t)n;
                    if (ok) memcpy((uint8_t *)r.dst + done, sec, n);
                }
            }
            else if (fd >= 0 && bounce_ && lseek(fd, (off_t)r.offset, SEEK_SET) == (off_t)r.offset) {
                ok = true;
                for (uint32_t done = 0; ok && done < r.bytes; ) {
                    const uint32_t n = r.bytes - done < kBounce ? r.bytes - done : kBounce;
                    ok = ::read(fd, bounce_, n) == (ssize_t)n;
                    if (ok) memcpy((uint8_t *)r.dst + done, bounce_, n);
                    done += n;
                }
            }
#else
            File *f = file(r.file);
            if (f && f->seek(r.offset)) ok = (f->read((uint8_t *)r.dst, r.bytes) == (int)r.bytes);
#endif
        }
        if (failReads.load(std::memory_order_relaxed) > 0) { if (failSkip > 0) failSkip.fetch_sub(1); else { failReads.fetch_sub(1); ok = false; } }
        const uint32_t dt = micros() - t0;   // the [SMP] line's read time (wall time on the reader's core)
        readUs.fetch_add(dt, std::memory_order_relaxed); readN.fetch_add(1, std::memory_order_relaxed);
        totUs.fetch_add(dt, std::memory_order_relaxed); totN.fetch_add(1, std::memory_order_relaxed);
        if (dt > totMaxUs.load(std::memory_order_relaxed)) totMaxUs.store(dt, std::memory_order_relaxed);
        if (dt > readMaxUs.load(std::memory_order_relaxed)) readMaxUs.store(dt, std::memory_order_relaxed);
        return ok;
    }
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    static constexpr UBaseType_t kReaderPrio = 3;    // loop()'s and the display's (time-sliced with them a tick at a time), far below the audio task
    static void readerMain(void *arg) {
        SdFileStorage *self = static_cast<SdFileStorage *>(arg);
        IoRead r;
        for (;;) {
            if (xQueueReceive(self->reqQ_, &r, portMAX_DELAY) != pdTRUE) continue;
            IoDone d{r.tag, self->read(r)};
            xQueueSend(self->doneQ_, &d, portMAX_DELAY);
        }
    }
    QueueHandle_t reqQ_ = nullptr, doneQ_ = nullptr;
#endif
    bool async_ = false;
    int inflight_ = 0;                 // submitted, not yet polled (the loader's side only)
    std::mutex mtx_;                   // the open files, between the loader (open / forget) and the reader
    // 8 open at once (main.cpp's SD_MAX_FILES = 14; 2 made a folder on the keys reopen a file per read; 4 made ALEA's 8
    // pads, all sounding, reopen a file at almost every read: an open walks /grvsmp/cache's hundreds of entries, one
    // pump() took 92 ms at the loader's raised priority and loop() stalled, ~50 reads a second, 2026-11-22; ALEA now
    // streams 3 at most, AL_MAX_STREAMS; each file open costs ~3.5 KB of internal RAM)
    static constexpr int kMaxFiles = 64, kMaxQueue = 8, kOpenMax = 8;
    struct Open { FileHandle handle = -1; uint32_t used = 0; File file; };
    File *file(FileHandle h) {
        Open *slot = nullptr;
        for (Open &o : open_) {
            if (o.handle == h) { o.used = ++tick_; return &o.file; }
            if (!slot || o.handle < 0 || (slot->handle >= 0 && o.used < slot->used)) slot = &o;
        }
        if (slot->handle >= 0) slot->file.close();
        slot->file = SD.open(path_[h], FILE_READ);
        opens.fetch_add(1, std::memory_order_relaxed);
        // A 512-byte stdio buffer instead of Arduino's 4 KB (2026-11-23, tools/hw_test.py's sdbench on the board's card):
        // a 4 KB block read in 7.6 ms instead of 10.6 (the 4 KB buffer read it into itself and copied it), and each open
        // file keeps ~3.5 KB less of the internal RAM.
        if (slot->file) slot->file.setBufferSize(512);
        slot->handle = slot->file ? h : -1;
        slot->used = ++tick_;
        return slot->handle >= 0 ? &slot->file : nullptr;
    }
    Open open_[kOpenMax];
#if SD_FD_READS
    // HWV2 (proposition 21, 2026-12-04): its SDMMC host reads by DMA, but not into the PSRAM: a read there goes a sector at a time through
    // the driver's 512-byte bounce (one card command each, ~0.55 ms). The ring blocks are in the PSRAM: 4 KB cost ~4.4 ms. Read by POSIX
    // read() (no stdio buffer) into an internal DMA buffer of 4 KB, one multi-sector command, then copied: ~1.3 ms (tools/hw_test.py's
    // sdbench2 on the owner's card).
    static constexpr uint32_t kBounce = 4096;
    uint8_t *bounce_ = nullptr;
    struct OpenFd { FileHandle handle = -1; uint32_t used = 0; int fd = -1; };
    OpenFd fds_[kOpenMax];
    int fdOf(FileHandle h) {
        if (!bounce_) bounce_ = (uint8_t *)heap_caps_aligned_alloc(64, kBounce, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
        OpenFd *slot = nullptr;
        for (OpenFd &o : fds_) {
            if (o.handle == h) { o.used = ++tick_; return o.fd; }
            if (!slot || o.handle < 0 || (slot->handle >= 0 && o.used < slot->used)) slot = &o;
        }
        if (slot->handle >= 0) ::close(slot->fd);
        char full[136];
        snprintf(full, sizeof full, "/sd%s", path_[h]);
        slot->fd = ::open(full, O_RDONLY);
        opens.fetch_add(1, std::memory_order_relaxed);
        slot->handle = slot->fd >= 0 ? h : -1;
        slot->used = ++tick_;
        return slot->fd;
    }
#endif
    uint32_t tick_ = 0;
    bool used_[kMaxFiles] = {};
    char (*path_)[128] = nullptr;      // kMaxFiles paths, in PSRAM on the board (8 KB: internal RAM is nearly full)
    uint32_t size_[kMaxFiles] = {};
    int refs_[kMaxFiles] = {};
    IoDone q_[kMaxQueue] = {};
    int qn_ = 0;
    int budget_ = -1;
};
SdFileStorage g_sdStorage;
// SampleBank itself (not just its heap buffer) moves to PSRAM — its own fixed-size
// member arrays (kMaxSamples=32 slots, kMaxJobs=64, 8 instruments x 64 zones each) are
// embedded directly in the object, not separately heap-allocated, so a plain global
// instance landed them all in scarce internal RAM: confirmed directly, internal RAM
// usage jumped from 41.3% to 66.5% the first time this compiled for ESP32-S3, before
// this fix. Same placement-new-into-heap_caps_malloc pattern already used for every
// Engine object.
SampleBank *g_sampleBankPtr = nullptr;
#define g_sampleBank (*g_sampleBankPtr)

enum PadsNode : int { PD_PADS = 1, PD_MASTER, PD_PSHIFT };
Engine *g_padsEnginePtr = nullptr;
#define g_padsEngine (*g_padsEnginePtr)
Heap g_padsHeap;
bool g_padsReady = false;
constexpr float kPadBaseLevel = 0.6f;

bool buildPadsGraph(GraphDesc &g, const Registry &reg) {
    if (!g.add_node(reg, PD_PADS, T_PADS)) return false;
    if (!g.add_node(reg, PD_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    // No T_BUS_IN in between: BUS_IN has zero real input ports (it reads the special
    // voice-summing accumulator that only VOICE_OUT nodes write into) — it only makes
    // sense downstream of per-voice VOICE_OUT nodes, which Pads (Global-scope, its own
    // direct L/R/AL/AR/BL/BR/CL/CR outputs) is not. Confirmed directly: connecting
    // through BUS_IN failed load() with "bad cable (unknown node or port)" — BUS_IN's own
    // ModuleInfo declares 0 input ports. Pads' own Dry L/R (its outputs 0/1) go straight
    // into MASTER_OUT instead.
    ok &= g.connect(PD_PADS, 0, PD_MASTER, Dst::In, 0);
    ok &= g.connect(PD_PADS, 1, PD_MASTER, Dst::In, 1);
    // bus C (outputs 6 / 7) through GrvEP's pitch shifter (src/grv_pitch_shift.h; 2026-12-05, MICRO's keys: the pitch without the
    // duration), summed into the master with the dry bus; straight through while its shift is 0
    if (!g.add_node(reg, PD_PSHIFT, grv::T_GRV_PITCHSHIFT)) return false;
    ok &= g.connect(PD_PADS, 6, PD_PSHIFT, Dst::In, 0);
    ok &= g.connect(PD_PADS, 7, PD_PSHIFT, Dst::In, 1);
    ok &= g.connect(PD_PSHIFT, 0, PD_MASTER, Dst::In, 0);
    ok &= g.connect(PD_PSHIFT, 1, PD_MASTER, Dst::In, 1);
    return ok;
}

// Cooks one of the per-role graphs above into a resident .smp file: render a single
// untouched hit (ENV_SUSTAIN=0 on every role, so it always decays to silence on its own —
// no note_off needed) for exactly `frames`, write it via smp_format.h's smp_build(), then
// free the temporary Engine entirely — it only ever existed to render this one sound.
constexpr int kCookMaxFrames = 24000;   // ~545ms @44.1kHz, covers every role's own decay+release+tail
// half: stored at 22.05 kHz (pairs averaged; the Sampler reads the header's rate), half the Pads heap (the FX drums).
// (2026-12-10: into `out`, a whole .smp file in memory; cookAndLoadDrumSamples() keeps it in the flash, no longer on the card)
bool cookDrumSample(std::vector<uint8_t> &out, bool (*build)(GraphDesc &, const Registry &), int frames, uint8_t note, const char *label, bool half = false) {
    // PSRAM, not a static global array: a plain `int16_t g_cookPcm[24000]` landed 47KB
    // in scarce internal RAM for a buffer only ever needed transiently during boot-time
    // cooking — part of the same internal-RAM blowup SampleBank's own comment describes.
#ifdef GRVEP_FUSION_USE_PSRAM
    int16_t *pcm = (int16_t *)heap_caps_malloc(kCookMaxFrames * sizeof(int16_t), MALLOC_CAP_SPIRAM);
#else
    int16_t *pcm = (int16_t *)malloc(kCookMaxFrames * sizeof(int16_t));
#endif
    if (!pcm) { Serial.printf("cook %s: pcm alloc failed\n", label); return false; }
    RoleEngine tmp;
    // (72 KB: the engine's plan compiler takes ~45 KB of working tables from the heap since the 2026-12-09 merge; 48 failed: NoMem)
    if (!initRoleEngine(tmp, 72 * 1024, 1, build)) {
        Serial.printf("cook %s: engine init failed\n", label);
#ifdef GRVEP_FUSION_USE_PSRAM
        heap_caps_free(pcm);
#else
        free(pcm);
#endif
        return false;
    }
    tmp.ptr->note_on(note, 127);
    if (frames > kCookMaxFrames) frames = kCookMaxFrames;
    q15 l[kBlock], r[kBlock];
    for (int done = 0; done < frames; ) {
        tmp.ptr->render(l, r);
        tmp.ptr->gc();
        int n = frames - done; if (n > kBlock) n = kBlock;
        for (int i = 0; i < n; i++) pcm[done + i] = l[i];
        done += n;
    }
    tmp.ptr->shutdown();
    tmp.ptr->~Engine();   // placement-new'd (initRoleEngine) — freeing the raw memory below does not call this on its own
    void *engMem = tmp.ptr;
#ifdef GRVEP_FUSION_USE_PSRAM
    heap_caps_free(engMem);
    heap_caps_free(tmp.rawMem);
#else
    free(engMem);
    free(tmp.rawMem);
#endif
    if (half) {
        frames /= 2;
        for (int i = 0; i < frames; i++) pcm[i] = (int16_t)(((int32_t)pcm[2 * i] + pcm[2 * i + 1]) / 2);
    }
    SmpHeader h;
    h.sample_rate = half ? kSampleRate / 2 : kSampleRate;
    h.frames = (uint32_t)frames;
    h.root_note = note;
    out = smp_build(h, pcm);
#ifdef GRVEP_FUSION_USE_PSRAM
    heap_caps_free(pcm);
#else
    free(pcm);
#endif
    return !out.empty();
}

// Reuses the DRUM2 role-grouping already established (KK1/BNG tonal, the rest noise) for
// which cooked sound each pad plays — see audioPlayDrumPad/audioDrumSynthHit's own
// mapping tables below for how each mode's pad convention points at these 6.
// CK_TOM_HI is a second, separately-cooked tom (higher trigger note) rather than one
// cooked sample pitch-shifted live via PadBlob.tune for LT vs HT — set_blob'ing two
// different `tune` values onto the same bank slot measured identically (zero-crossing
// rate unchanged between a -6 and +6 semitone tune), a real discrepancy in the vendored
// Sampler's tune handling not tracked down given the time already spent on it; cooking
// two pitches sidesteps it entirely and is simpler to reason about besides.
enum CookedSample { CK_KICK, CK_TOM, CK_TOM_HI, CK_SNARE, CK_CLAP, CK_HAT_C, CK_HAT_O, CK_ZAP, CK_SWEEP, CK_BLIP, CK_RISE, CK_COUNT };
// Decay: each sample is cooked with a SUSTAINED body (the graphs' amp envelopes hold at
// their sustain level instead of dying), and its pad loops a stretch of that body
// (lstart..lend, crossfaded) forever; the hit's length then comes only from the Pads
// voice's own exponential decay (PadBlob.decay, triggerPadTuned()). That's what lets
// the Decay knob lengthen a hit ("la présence de la drum en durée, un peu comme une
// reverb"), not just cut a fixed one-shot short. Tonal loops (kick/toms) are a whole
// number of periods of the note they were cooked at, so the crossfade doesn't comb.
struct DrumSampleSpec { const char *path; bool (*build)(GraphDesc &, const Registry &); int frames; uint8_t note; const char *label;
                        int32_t lstart, lend, xfade; bool half = false; };   // frames / loop points at 44.1 kHz; half: kept at 22.05
// A frame count at 44.1 kHz in this image's frames (ECO's image runs at 32 kHz, src/eco_image.cpp)
static inline int32_t sr44(int32_t f44) { return (int32_t)((int64_t)f44 * kSampleRate / 44100); }
// The rate the drums were cooked at (at boot: the rate then; a later change of rate keeps the files, the sampler resamples them)
int g_drumCookSr = 44100;
// A one-pole's pole / coefficient given at 44.1 kHz, the same time constant at this image's rate
static inline float srPole(float p44) { return powf(p44, 44100.0f / (float)kSampleRate); }
static inline float srK(float k44) { return 1.0f - srPole(1.0f - k44); }
// (set by audioRateCoeffs(), with every coefficient that depends on the rate: the rate is chosen at run time, ECO = 32 kHz)
int32_t kDcPoleQ15 = 32721;                       // the output's DC blocker
float kDuoRamp = 0.003f;                          // DUO's ramps
float kDuoLoK = 0.035f, kDuoHiK = 0.2994f;        // DUO's kill EQ: one-poles at 250 Hz, 2.5 kHz
float kInHpPole = 0.99149f;                       // the input's 60 Hz high-pass
float kGtUp = 0.045f, kGtDownPole = 0.99962f;     // the input gate's follower
float kGtOpen = 0.0225f, kGtClose = 0.00038f;     // and its gain
const DrumSampleSpec kDrumSamples[CK_COUNT] = {
    { "/grvsmp/kick.smp",   buildKickGraph,        17640, 36, "kick",  11025, 11025 + 5394, 1348 },   // 8 periods of 65.41 Hz
    { "/grvsmp/tom.smp",    buildTomGraph,         14112, 55, "tom",    8820,  8820 + 4500,  900 },   // 20 x 196.0 Hz
    { "/grvsmp/tomhi.smp",  buildTomGraph,         13230, 62, "tomHi",  8820,  8820 + 3604,  901 },   // 24 x 293.7 Hz
    { "/grvsmp/snare.smp",  buildSnareGraph,       18000, 70, "snare", 11025, 11025 + 6615, 2205 },   // noise only by then
    { "/grvsmp/clap.smp",   buildClapGraph,        11500, 72, "clap",   4410,  4410 + 6615, 2205 },
    { "/grvsmp/hatc.smp",   buildHatClosedGraph,    9300, 88, "hatC",   2205,  2205 + 6615, 2205 },
    { "/grvsmp/hato.smp",   buildHatOpenGraph,      9300, 88, "hatO",   2205,  2205 + 6615, 2205 },
    // The FX drums, short (the Pads heap holds every cooked sample whole: 70 KB more took two of ALEA's 8 heads, test 54)
    // (the 4 FX drums at 22.05 kHz: 4 of them whole took the heads of the SD samples, tests 44 / 54)
    { "/grvsmp/zap.smp",    buildZapGraph,          8820, 48, "zap",    5292,  5292 + 3372,  844, true },   // 10 x 130.81 Hz
    { "/grvsmp/sweep.smp",  buildSweepGraph,       11025, 60, "sweep",  8380,  8380 + 2206, 1102, true },   // the rumble
    { "/grvsmp/blip.smp",   buildBlipGraph,         4410, 84, "blip",   2646,  2646 + 1264,  316, true },   // 30 x 1046.5 Hz
    { "/grvsmp/rise.smp",   buildRiseGraph,        11025, 60, "rise",   9262,  9262 + 1324,  662, true },   // the hiss at the top
};
int16_t g_drumSlot[CK_COUNT] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

// ---- The cooked drums in the flash (2026-12-10, the owner: "utilise pcmcache pour la batterie précalculée") ----
// They were written to the card at each boot (/grvsmp/*.smp) and read whole into the Pads heap (208 KB of PSRAM). Now they
// stay in the flash's `pcmcache` partition (GrvEP_16MB.csv, 9.9 MB, unused since AMY), memory-mapped (no RAM), and the Pads
// engine plays them from there (SampleBank::load_mapped(), GrvEP-fusion). Still cooked at each boot (the engine's code decides
// their sound): a file is written only when it differs from the flash's (its size and FNV-1a in the set's directory), so the
// flash is erased only after a firmware that changes a drum. A set per rate (the boot's: 44.1 kHz at 0, ECO's rate at 1 MB).
// No partition / a write failed: that drum is kept in a PSRAM copy (the old cost, outside the Pads heap).
static constexpr uint32_t kDrumFlashSet = 1024 * 1024;
static constexpr uint32_t kDrumFlashSec = 4096;
struct DrumFlashDir {
    char magic[8];                    // "GRVDRM01"
    uint32_t rate;
    uint32_t off[CK_COUNT], bytes[CK_COUNT], sum[CK_COUNT];
};
static uint32_t drumFnv(const uint8_t *p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; i++) { h ^= p[i]; h *= 16777619u; }
    return h;
}
static uint8_t *drumKeepCopy(const std::vector<uint8_t> &f) {   // the fallback: the file in PSRAM, kept
#ifdef GRVEP_FUSION_USE_PSRAM
    uint8_t *m = (uint8_t *)heap_caps_malloc(f.size(), MALLOC_CAP_SPIRAM);
#else
    uint8_t *m = (uint8_t *)malloc(f.size());
#endif
    if (m) memcpy(m, f.data(), f.size());
    return m;
}
int g_drumFlashKept = 0, g_drumFlashWritten = 0, g_drumFlashCopied = 0;   // (the boot's log; the bridge's metrics)

void cookAndLoadDrumSamples() {
    g_drumCookSr = kSampleRate;
    SD.mkdir("/grvsmp");                              // (the samples' cache lives there; the browsers list it)
    const uint32_t base = kSampleRate == 44100 ? 0 : kDrumFlashSet;
    DrumFlashDir dir = {};
    bool dirOk = false, dirty = false;
    uint32_t off = kDrumFlashSec;                     // the files after the directory, each on a 4 KB sector
    const uint8_t *mem[CK_COUNT] = {};                // the fallback copies
    uint32_t bytes[CK_COUNT] = {};
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    const esp_partition_t *part = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, (esp_partition_subtype_t)0xff, "pcmcache");
    if (part && part->size >= base + kDrumFlashSet) {
        if (esp_partition_read(part, base, &dir, sizeof dir) == ESP_OK)
            dirOk = memcmp(dir.magic, "GRVDRM01", 8) == 0 && dir.rate == (uint32_t)kSampleRate;
    } else {
        part = nullptr;
        Serial.println("[DRUMS] no pcmcache partition: the drums in PSRAM");
    }
#else
    void *part = nullptr;
#endif
    std::vector<uint8_t> file;
    bool inFlash[CK_COUNT] = {};
    for (int i = 0; i < CK_COUNT; i++) {
        // CK_TOM_HI served only pad 11 (DRUMS2/3's HT, no mode plays pads 8-15 since X0X left the menu): not cooked since
        // 2026-11-25, its 26 KB of the Pads heap went to the FX drums (structure/CLEANUP.md)
        if (i == CK_TOM_HI) continue;
        if (!cookDrumSample(file, kDrumSamples[i].build, sr44(kDrumSamples[i].frames), kDrumSamples[i].note, kDrumSamples[i].label, kDrumSamples[i].half)) continue;
        bytes[i] = (uint32_t)file.size();
        const uint32_t span = (bytes[i] + kDrumFlashSec - 1) / kDrumFlashSec * kDrumFlashSec;
        const uint32_t sum = drumFnv(file.data(), file.size());
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        if (part && off + span <= kDrumFlashSet) {
            if (dirOk && dir.off[i] == off && dir.bytes[i] == bytes[i] && dir.sum[i] == sum) {
                inFlash[i] = true; g_drumFlashKept++;
            } else {
                if (!dirty) { esp_partition_erase_range(part, base, kDrumFlashSec); dirty = true; }   // (half-written: not trusted)
                if (esp_partition_erase_range(part, base + off, span) == ESP_OK &&
                    esp_partition_write(part, base + off, file.data(), bytes[i]) == ESP_OK) {
                    inFlash[i] = true; g_drumFlashWritten++;
                } else Serial.printf("[DRUMS] %s: flash write failed\n", kDrumSamples[i].label);
            }
        }
#endif
        if (inFlash[i]) { dir.off[i] = off; dir.bytes[i] = bytes[i]; dir.sum[i] = sum; }
        else { dir.off[i] = 0; dir.bytes[i] = 0; mem[i] = drumKeepCopy(file); if (mem[i]) g_drumFlashCopied++; }
        off += span;
    }
    file.clear(); file.shrink_to_fit();
    const uint8_t *map = nullptr;
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    if (part) {
        if (dirty) {
            memcpy(dir.magic, "GRVDRM01", 8); dir.rate = (uint32_t)kSampleRate;
            if (esp_partition_write(part, base, &dir, sizeof dir) != ESP_OK) Serial.println("[DRUMS] flash directory write failed");
        }
        const void *p = nullptr; esp_partition_mmap_handle_t mh;
        if (esp_partition_mmap(part, base, off, ESP_PARTITION_MMAP_DATA, &p, &mh) == ESP_OK) map = (const uint8_t *)p;   // (kept mapped)
        else Serial.println("[DRUMS] flash mmap failed");
    }
#endif
    uint32_t mapped = 0;
    for (int i = 0; i < CK_COUNT; i++) {
        const uint8_t *d = inFlash[i] && map ? map + dir.off[i] : mem[i];
        if (!d) continue;   // (not cooked, or the map failed: that drum is silent)
        const int slot = g_sampleBank.load_mapped(d, bytes[i]);
        if (slot < 0) { Serial.printf("load %s: no free slot\n", kDrumSamples[i].label); continue; }
        g_drumSlot[i] = (int16_t)slot;
        if (d != mem[i]) mapped += bytes[i];
    }
    Serial.printf("[DRUMS] %d kept in the flash, %d written, %d in PSRAM; %u KB mapped\n", g_drumFlashKept, g_drumFlashWritten,
                  g_drumFlashCopied, (unsigned)(mapped / 1024));
}

bool initPadsEngine() {
    // Each of Pads' kPadVoices=8 internal Sampler voices unconditionally allocates a
    // 48KB streaming ring buffer (stream.h's ENGINE_RING_BLOCKS=12), whether or not the
    // sample it ends up playing is resident — 384KB alone, confirmed directly (160KB
    // left load() at "out of memory" with 163KB of it still completely free beforehand,
    // meaning the shortfall was much bigger than that whole budget). Plus resident PCM
    // for the 6 cooked one-shots (~110KB) and compile_plan()'s own Scratch overhead.
    // 768KB was comfortable for that alone. The sample keys, the preview and MODE_DJ now
    // load into the same SampleBank (see "SD streaming" below), each sample holding a RAM
    // head (~186 ms) plus a tail head for reverse starts — about 28KB per streamed file
    // (a short sample is fully resident instead) — so up to 34 of them want ~1MB more.
    // The board's PSRAM size isn't documented anywhere in this repo: try the big heap
    // first, fall back to smaller ones (the original 768KB last) and log what it got. A
    // load that doesn't fit then fails cleanly with KEY_ERR_ALLOC instead of silently.
    // Leave kPadsReserve of PSRAM for what initializes after Pads (T303 and modular engines,
    // the sample loader's stack, GRANU's state, FX Punch's looper buffer...): without AMY's own
    // PSRAM use (removed 2026-11-01) the 1280KB try started to fit, left 3KB, and every later
    // init failed (T303, modular, the loader task) — measured on the board. 448KB reproduces the
    // last working layout (768KB here, 441KB free after). The 768KB try stays the last resort.
#ifdef GRVEP_FUSION_USE_PSRAM
    static const size_t kPadsHeapTry[] = { 2048 * 1024, 1280 * 1024, 576 * 1024 };
#else
    // The simulator gets what the board gets (768 KB, 2 MB of PSRAM): a sample set that doesn't fit there doesn't fit
    // in the tests either (it used to get 2 MB, and 32 keys loaded in the tests that failed on the board, 2026-11-13).
    static const size_t kPadsHeapTry[] = { 576 * 1024, 576 * 1024, 576 * 1024 };
#endif
    // (576 since 2026-12-10: the cooked drums (208 KB) play from the flash, cookAndLoadDrumSamples(); 784 before)
    // (784 = 768 + 16 KB since the 2026-12-09 merge: the engine's command ring (32 x 264 bytes) now comes from this heap, no
    // longer from the Engine object, and the runtime marks lacked it: a STONE / GRANU start far in a file waited for the card)
    // 2026-11-13: Pads comes first now, and keeps back the arena's needs (~800 KB: master FX 314, main 37, T303 32,
    // mod 31, RACK up to ~370 while a big rack reloads), the punch history (176 KB) and kArenaKeep.
    constexpr size_t kPadsReserve = 1088 * 1024;
    size_t kPadsHeapBytes = 0;
    void *mem = nullptr;
    for (size_t bytes : kPadsHeapTry) {
#ifdef GRVEP_FUSION_USE_PSRAM
        if (bytes != kPadsHeapTry[2] && heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM) < bytes + kPadsReserve) continue;
        mem = heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM);
#else
        mem = malloc(bytes);
#endif
        if (mem) { kPadsHeapBytes = bytes; break; }
    }
#ifdef GRVEP_FUSION_USE_PSRAM
    void *engMem = heap_caps_malloc(sizeof(Engine), MALLOC_CAP_SPIRAM);
    void *bankMem = heap_caps_malloc(sizeof(SampleBank), MALLOC_CAP_SPIRAM);
    Serial.printf("pads: heap %uKB, PSRAM free after %uKB\n", (unsigned)(kPadsHeapBytes / 1024),
                  (unsigned)(heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024));
#else
    void *engMem = malloc(sizeof(Engine));
    void *bankMem = malloc(sizeof(SampleBank));
#endif
    if (!mem || !engMem || !bankMem) { Serial.println("pads: alloc failed"); return false; }
    g_padsEnginePtr = new (engMem) Engine();
    g_sampleBankPtr = new (bankMem) SampleBank();
    g_padsHeap.init(mem, kPadsHeapBytes);
    Memory memCfg{&g_padsHeap, &g_padsHeap};
    if (!g_sampleBank.init(g_sdStorage, memCfg)) { Serial.println("pads: SampleBank init failed"); return false; }
    memCfg.bank = &g_sampleBank;
    if (!g_padsEngine.init(memCfg, 1)) { Serial.println("pads: engine init failed"); return false; }
    register_sampler_modules(g_padsEngine.registry());
    grv::registerGrvModules(g_padsEngine.registry());
    GraphDesc &g = scratchGraph();
    if (!buildPadsGraph(g, g_padsEngine.registry())) { Serial.println("pads: build graph failed"); return false; }
    Err padsLoadErr = g_padsEngine.load(g, 1);
    if (padsLoadErr != Err::Ok) { Serial.printf("pads: load failed err=%s\n", err_name(padsLoadErr)); return false; }
    g_padsReady = true;
    return true;
}

// The engine's command queue is single-producer (engine/core/command_queue.h: "the UI /
// control thread posts"), but this facade is called from two tasks: loop() (core 1) and
// main.cpp's audioHandlerTask (core 0, grid notes) — drum hits already came from both,
// and the sample keys / DJ deck (see "SD streaming") add more. Every post to the Pads
// engine goes through these two, serialized. Note the queue is also small
// (ENGINE_CMD_RING=32 in platformio.ini, to save internal RAM) and a full queue DROPS the
// command silently (push() returns false): callers must not burst dozens at once.
static std::mutex g_padsCtl;
// The commands a full queue dropped (2026-12-17, proposition 13: the Pads' posts and FM's queue): DIAG shows them, the bridge's
// "cmddrops"; one that moves in normal use = ENGINE_CMD_RING too small.
static std::atomic<uint32_t> g_cmdDrops{0};
static bool padsSetBlob(const void *data, size_t bytes) {
    std::lock_guard<std::mutex> lk(g_padsCtl);
    const bool ok = g_padsEngine.set_blob(PD_PADS, data, bytes);
    if (!ok) g_cmdDrops.fetch_add(1, std::memory_order_relaxed);
    return ok;
}
static bool padsSetParam(int idx, int32_t v) {
    std::lock_guard<std::mutex> lk(g_padsCtl);
    const bool ok = g_padsEngine.set_param(PD_PADS, idx, v);
    if (!ok) g_cmdDrops.fetch_add(1, std::memory_order_relaxed);
    return ok;
}

// pad: 0..15 — 0..7 is DRUM2's own convention (KK1/SN1/HHC/CLP/BNG/OHH/CHH/RDE), 8..15 is
// DRUMS2/3's (BD/SD/LT/HT/RS/CP/CH/OH) — see setupPadBlobs()'s own table for exactly which
// cooked sample and tune each one plays. vel 0..1 maps to PadSeqEvent's 0..15 level scale
// (set_blob with a PadSeqEvent, not the plain PADS_PUSH set_param, specifically to keep
// per-hit velocity — see sampler_modules.h's own comment on the two push mechanisms).
void triggerPad(int pad, float vel) {
    if (!g_padsReady) return;
    int level = 1 + (int)(vel * 14.0f);
    if (level < 1) level = 1; else if (level > 15) level = 15;
    PadSeqEvent ev; ev.pad = (uint8_t)pad; ev.level = (uint8_t)level; ev.release = 0;
    padsSetBlob(&ev, sizeof(ev));
}

struct PadSetup { uint8_t pad; CookedSample sample; int32_t tuneSemis; uint8_t choke; };
const PadSetup kPadSetup[] = {
    // DRUM2 (0-7)
    // 2026-11-25 (the owner: "4 drums et 4 FX, les FX à la fin"): KK1 SN1 CHH OHH, then ZAP SWP BLP RIS. The clap and the
    // tom left DRUMS / TRIBE; FM1's kits and OMNI's rhythm still play them on pads 13 / 10 (audioDrumLegacyHit()).
    { 0, CK_KICK,  0, 0 }, { 1, CK_SNARE, 0, 0 }, { 2, CK_HAT_C, 0, 1 }, { 3, CK_HAT_O, 0, 1 },
    { 4, CK_ZAP,   0, 0 }, { 5, CK_SWEEP, 0, 0 }, { 6, CK_BLIP,  0, 0 }, { 7, CK_RISE,  0, 0 },
    // DRUMS2/3 (8-15) — LT/HT are two separately-cooked tom pitches (see CK_TOM_HI's own comment)
    { 8, CK_KICK,  0, 0 }, { 9, CK_SNARE, 0, 0 }, { 10, CK_TOM, 0, 0 }, { 11, CK_TOM, 0, 0 },   // 11 was CK_TOM_HI (see cookAndLoadDrumSamples())
    { 12, CK_HAT_C, 0, 2 }, { 13, CK_CLAP, 0, 0 }, { 14, CK_HAT_C, 0, 2 }, { 15, CK_HAT_O, 0, 2 },
};
// Each pad's own "neutral" pitch value (mirrors main.cpp's kDrum2DefaultPitch[] for pads
// 0-7 and kDrumSDefaultPitch[808][] for pads 8-15 — DRUMS already treats 808/909 as
// sounding identical, see kPadSetup's own comment, so one neutral table covers both kits).
// Pitch offsets below are computed relative to THIS baseline, not to the cooked sample's
// own recorded note (which for the noise-ish pads — HHC/CLP/OHH/RDE and their DRUMS
// equivalents — was never meant to equal the "pitch" pot's default position, that pot
// doubling as a brightness/tone knob for those pads, see kDrumSDefaultPitch's own
// comment). This keeps a hit left at its default pitch sounding exactly as before; only an
// actual knob move or the "random pitch" step modifier produces an audible shift.
const uint8_t kPadNeutralPitch[16] = {
    36, 70, 88, 92, 48, 60, 84, 60,      // DRUM2: KK1,SN1,CHH,OHH,ZAP,SWP,BLP,RIS (2026-11-25)
    36, 64, 41, 50, 90, 70, 100, 95,     // DRUMS (808): BD,SD,LT,HT,RS,CP,CH,OH
};

// Each pad's Decay mapping: {the decay knob's default for that pad (main.cpp's
// kDrum2DefaultDecay / kDrumSDefaultDecay[808]), the length in ms (-60 dB) the pad
// sounds at that default — about what the old one-shot samples lasted}. The knob scales
// the length proportionally, so a pad left at its default sounds as before, and e.g.
// CHH's default of 380 still means a short closed hat, not a 380 ms one.
struct PadDecayMap { float defaultMs, naturalMs; };
const PadDecayMap kPadDecay[16] = {
    {400, 500}, {180, 300}, {380, 100}, {350, 450}, {300, 350}, {450, 500}, {120, 150}, {500, 1500},  // DRUM2: KK1 SN1 CHH OHH ZAP SWP BLP RIS (RIS: long, its 200 ms swell must not be half-decayed)
    {450, 500}, {180, 300}, {320, 400}, {260, 350}, {70, 100}, {200, 200}, {55, 100}, {500, 450},   // DRUMS (808)
};

// The pad's blob for one hit: tune offset by (midiPitch - the pad's neutral pitch) and the
// decay above. Sent before every trigger, never restored afterwards: a blob re-sent while
// the pad sounds retunes its voice live (Sampler::set_live(), added for MODE_DJ), so the
// old "restore the base tune" resend undid the pitch knob on every hit. decayMs 0 = the
// pad's default. `vel` (the hit's velocity x the pad's volume, clamped to 0..1 — the hat
// pads' default volume of 1.6 was always capped at full, kept that way) goes into the blob's
// gain, continuous: through PadSeqEvent's 16 levels the quietest hit was still 1/8 of full
// (-18 dB) — the volume pot couldn't go lower ("la réduction de volume n'est pas
// suffisante"). Pitched up, a hit is also turned down 4.5 dB per octave ("les pitch aigus
// sont trop forts": the same energy squeezed into a shorter, brighter sound reads much
// louder). The last values are kept per pad so a re-send for the master volume
// (setupPadBlobs()) doesn't change a hit that is still ringing.
int32_t g_drumTuneOff[16] = {};
float g_drumDecayMs[16] = {};
float g_drumVel[16] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
void sendDrumBlob(int padBlobIdx, int32_t tuneOffsetSemis, float decayMs, float vel) {
    g_drumTuneOff[padBlobIdx] = tuneOffsetSemis; g_drumDecayMs[padBlobIdx] = decayMs; g_drumVel[padBlobIdx] = vel;
    const PadSetup &s = kPadSetup[padBlobIdx];
    const DrumSampleSpec &spec = kDrumSamples[s.sample];
    if (tuneOffsetSemis < -48) tuneOffsetSemis = -48; else if (tuneOffsetSemis > 48) tuneOffsetSemis = 48;
    const PadDecayMap &dm = kPadDecay[padBlobIdx];
    float lenMs = dm.naturalMs * (decayMs > 0.0f ? decayMs / dm.defaultMs : 1.0f);
    if (lenMs < 15.0f) lenMs = 15.0f; else if (lenMs > 8000.0f) lenMs = 8000.0f;
    // up to 2.5x (DRUMS' +8 dB, 2026-11-13; it was clamped at 1x), the Pads gain's own full scale clamping the rest
    float gain = g_masterVolume * kPadBaseLevel * (vel < 0.0f ? 0.0f : (vel > 2.5f ? 2.5f : vel)) * g_busGain[MIX_DRUMS];
    if (tuneOffsetSemis > 0) gain *= powf(2.0f, -0.75f * (float)tuneOffsetSemis / 12.0f);
    int32_t lvl = (int32_t)(gain * 32767.0f);
    if (lvl > 32767) lvl = 32767;
    PadBlob b;
    b.pad = s.pad; b.bus = 0; b.mode = PADM_ONESHOT; b.choke = s.choke; b.filter = 0;
    b.slot = g_drumSlot[s.sample];
    b.start = 0;
    const int32_t q = spec.half ? 2 : 1;   // the loop in the stored file's frames
    #define SRC44(f) ((int32_t)((int64_t)(f) * g_drumCookSr / 44100))   // (in the file's frames)
    b.loop = 1; b.lstart = SRC44(spec.lstart) / q; b.end = SRC44(spec.lend) / q; b.xfade = SRC44(spec.xfade) / q;
#undef SRC44
    b.decay = (int32_t)(lenMs * (float)kSampleRate / 1000.0f);
    b.tail = 440;
    b.gain_l = (q15)lvl; b.gain_r = (q15)lvl;
    b.tune = (s.tuneSemis + tuneOffsetSemis) * 256;
    padsSetBlob(&b, sizeof(b));
}

void triggerPadTuned(int padBlobIdx, float vel, int32_t tuneOffsetSemis, float decayMs) {
    if (!g_padsReady) return;
    if (padBlobIdx < 0 || padBlobIdx >= (int)(sizeof(kPadSetup) / sizeof(kPadSetup[0]))) return;
    sendDrumBlob(padBlobIdx, tuneOffsetSemis, decayMs, vel);
    triggerPad(padBlobIdx, 1.0f);   // full level: the hit's own level is already in the blob's gain
}

void setupPadBlobs() {
    for (int i = 0; i < (int)(sizeof(kPadSetup) / sizeof(kPadSetup[0])); i++) sendDrumBlob(i, g_drumTuneOff[i], g_drumDecayMs[i], g_drumVel[i]);
}

// ---- Master FX chain, part 2: real engine-module-backed effects ----
// REVERB/CHORUS/DELAY/EQ/RESOECHO/REP/BITCRS/RINGMOD/COMPRESSOR/RES were pure no-op
// stubs (confirmed directly: "les FX ne fonctionnent plus en général" — of the 14
// fxList[] slots, only FILT/DRIVE below and FLANGER/TREMOLO elsewhere ever did
// anything). The engine's own Module classes (engine/modules/fx_modules.cpp,
// fx2_modules.cpp) are real, working DSP for all of these. They're graph nodes
// (expect an upstream node for their audio input) — but Module itself (engine/core/
// module.h) is a plain interface (init/set_param/process) that works fine instantiated
// standalone, no Graph/Engine/node-routing needed: q15 IS int16_t (engine/dsp/q.h), so
// the already-mixed raw PCM this file works on needs no conversion at all.
//
// The concrete classes (Delay/Chorus/Reverb/Comp/Eq3/Shifter/TunedComb/Shaper) are all
// in anonymous namespaces inside their own .cpp files (internal linkage) — not nameable
// here. The public, intended way to construct one from outside is the SAME mechanism
// the Engine/Graph system itself uses: register_fx_modules()/register_fx2_modules()/
// register_synth_modules() populate a Registry with {info, create} function pointers
// keyed by the T_* ids already in fx_modules.h/fx2_modules.h/synth_modules.h; `create`
// is a plain `Module *(*)(Memory&)` — calling it needs no concrete type name.
//
// One wrinkle: modules process ENGINE_BLOCK=32 frames per call, vs this file's own
// 128-frame AMY blocks — applyMasterFx() loops 4x over 32-frame sub-chunks for whichever
// of these are active, using a small scratch buffer rather than assuming in/out can
// alias the same memory for every module (not proven safe to assume).
namespace {
Registry   g_fxRegistry;
Module    *g_fxReverb = nullptr, *g_fxChorus = nullptr;
Module    *g_fxDelayMod = nullptr, *g_fxResDelayMod = nullptr;   // DELAY / RES — separate instances
Module    *g_fxEq3 = nullptr;
Module    *g_fxResoDelayMod = nullptr;                           // RESOECHO — own Delay instance, see audioSetResoEcho()
Module    *g_fxFoldL = nullptr, *g_fxFoldR = nullptr;            // REP + BITCRS (shared — see their own fxList comment)
Module    *g_fxShifter = nullptr;                                 // RINGMOD
Module    *g_fxComp = nullptr;                                   // COMPRESSOR
Module    *g_fxFlanger = nullptr;                                 // FLANGER

bool g_reverbOn=false, g_chorusOn=false, g_fxDelayOn=false, g_resDelayOn=false;
bool g_eqOn=false, g_combOn=false, g_foldOn=false, g_ringmodOn=false, g_compOn=false;
bool g_flangerOn=false;
}  // namespace
// The engine modules of the grid's new cells: PHASER, RESO (two tuned combs, one a channel).
Module *g_fxPhaser = nullptr, *g_fxCombL = nullptr, *g_fxCombR = nullptr;
bool g_phaserOn = false, g_resoOn = false;
const q15 g_zeroCv[kBlock] = {};   // RESO's comb pitch CV: none (flash, not RAM)
constexpr int kTapeLen = 1024;                               // ~23 ms: 4 ms base + up to ~5 ms of wow / flutter
int16_t *g_tapeBuf = nullptr;                                // 2 x kTapeLen, the shared arena (fxModulesInit())
namespace {

Module *fxCreate(int id, Memory &mem) {
    const ModuleType *t = g_fxRegistry.get(id);
    return t ? t->create(mem) : nullptr;
}
}  // namespace

void fxModulesInit() {
    register_fx_modules(g_fxRegistry);
    register_fx2_modules(g_fxRegistry);
    register_synth_modules(g_fxRegistry);   // Shaper (T_SHAPER_G) for REP/BITCRS
    register_strings_modules(g_fxRegistry);   // Ensemble (the FX library, 2026-12-19)
    grv::registerGrvMasterFx(g_fxRegistry);   // TP SL DK CR, DRIVE: F3's cells are RACK's modules (2026-12-23)
    grv::registerGrvDrive(g_fxRegistry);
    // 3 Delay instances (DELAY/RES/RESOECHO — see audioSetResoEcho()'s own comment on
    // why RESOECHO switched from TunedComb to a 3rd Delay) + Reverb + the small ones.
    // From the shared arena (g_arenaMtx held by audioInit()), created once: 314 KB on the board (2026-11-13, the
    // board's flags ENGINE_FX_MONO / ENGINE_REVERB_HALF, which the simulator builds with too). It had a 512 KB heap.
    const size_t before = g_arena.used();
    Memory mem{&g_arena, &g_arena};
    g_fxReverb      = fxCreate(T_REVERB, mem);
    g_fxChorus      = fxCreate(T_CHORUS, mem);
    g_fxDelayMod    = fxCreate(T_DELAY, mem);
    // RES's and RESECHO's own delays are no longer made (merged into DELAY's types, 2026-11-16): their room goes to
    // the grid's new cells.
    g_fxEq3         = fxCreate(T_EQ3, mem);
    g_fxPhaser      = fxCreate(T_PHASER, mem);
    g_fxCombL       = fxCreate(T_COMB, mem);
    g_fxCombR       = fxCreate(T_COMB, mem);
    g_tapeBuf       = (int16_t *)g_arena.alloc(2 * kTapeLen * sizeof(int16_t));
    if (g_tapeBuf) memset(g_tapeBuf, 0, 2 * kTapeLen * sizeof(int16_t));
    g_fxFoldL       = fxCreate(T_SHAPER_G, mem);
    g_fxFoldR       = fxCreate(T_SHAPER_G, mem);
    g_fxShifter     = fxCreate(T_SHIFTER, mem);
    g_fxComp        = fxCreate(T_COMP, mem);
    g_fxFlanger     = fxCreate(T_FLANGER, mem);
    if (!g_fxReverb || !g_fxChorus || !g_fxDelayMod || !g_fxEq3 || !g_fxPhaser || !g_fxCombL || !g_fxCombR
        || !g_tapeBuf || !g_fxFoldL || !g_fxFoldR || !g_fxShifter || !g_fxComp || !g_fxFlanger) {
        Serial.println("fx modules: one or more failed to init (out of heap?)");
    }
    Serial.printf("fx modules: %u bytes of the arena\n", (unsigned)(g_arena.used() - before));
}

// ---- Master FX chain, part 1: FILT + DRIVE ----
// Applied post-mix, on the final summed stereo signal (main engine + every drum role),
// in audioEngineRenderBlock() — matching the old AMY-era "bus 0" design's own stated
// intent ("reaches literally everything mixed into bus 0 uniformly: drums, samples,
// patches, T303, etc."), which a per-engine FX chain structurally couldn't do once SYNTH
// and the drum roles became separate Engine instances. audioSetFiltBus()/
// audioSetLadderFilter()/audioSetDrive() were pure no-op stubs left over from the Phase 1
// skeleton — confirmed directly: "pour synth et drums, les FX ne fonctionnent pas".
//
// Hand-rolled with engine/dsp/svf.h's own free functions (svf_coef_f/svf_tick_f), not a
// graph node: cheap (a couple of float multiply-adds per sample per channel), and this
// turn already spent its CPU budget fixing two real overruns (OSCX idle cost, N_FILTER's
// per-voice SVF) — not the moment to add a new per-block Engine instance for this.
bool g_filtOn = false, g_ladderOn = false, g_driveOn = false;
uint8_t g_filtMode = FLTM_LP;   // FLTM_LP/HP/BP, audioSetFiltBus's own `type`
float g_driveAmt = 0.0f, g_driveLevel = 1.0f;
SvfCoefF g_filtCoef[2];    // [0]=L,[1]=R — audioSetFiltBus's own filter (SVF: real LP/HP/BP)
SvfStateF g_filtState[2];
SvfCoefF g_ladderCoef[2];  // audioSetLadderFilter's own filter (SVF in LP mode — see its own comment)
SvfStateF g_ladderState[2];
// DRIVE's "Tone" post-distortion tilt (see audioSetDrive()'s own comment on why this
// replaced a plain `x *= tone` gain multiply) — same SVF core as FILT/LADDER, LP mode,
// cutoff swept by the Tone knob.
SvfCoefF g_driveToneCoef[2];
SvfStateF g_driveToneState[2];

// ---- Master FX chain, part 3: the hand-written FX of the 4x4 grid (2026-11-16) ----
// The owner, 2026-11-16: "certains FX sonnent pas très bien ... compléter la grille de 4 par 4, voire supprimer /
// fusionner les autres FX ... t'inspirer des custom firmware du FM1 et des FX présents sur la plupart des groovebox".
// The FM-1 firmwares (Sloop, Felucca) are GPL-3.0: their FX are design references only (Sloop's DUST, DUCK, gate,
// tape wobble), none of their code is here. DRIVE keeps its loudness (input level normalised before the curve, output
// matched to the input's: the drive is a character knob, not a volume one; it was +15 dB); CRUSH is a real
// bit / sample-rate reducer (BITCRS was REP's wavefold, +10 dB); TAPE, SLICER, DUCK and TREMOLO run at audio rate on
// the shared tempo (TREMOLO used to step the volume every 10 ms).

// The tempo the synced FX follow: a position in the bar in sixteenths, advanced here, re-aligned on the shared
// sequencer's steps (audioFxStepSync(), from the UI thread: a request the audio thread takes at the next block).
float g_fxStepRate = 120.0f / 15.0f / (float)kSampleRate;   // sixteenths a sample
float g_fxClockBpm = 120.0f;   // (audioRateCoeffs() sets the step rate again from it)
float g_fxStepPh = 0.0f;                                     // 0..16
std::atomic<int> g_fxSyncReq{-1};

static inline float fxSinApprox(float ph) {                  // sin(2 pi ph), ph 0..1: a parabola pair, ~0.1 % off
    float x = ph - floorf(ph);
    x = x < 0.5f ? x : x - 1.0f;                             // -0.5..0.5
    const float y = 8.0f * x - 16.0f * x * fabsf(x);         // -1..1
    return 0.225f * (y * fabsf(y) - y) + y;
}
static inline float fxTanhR(float x) {                       // tanh's rational approximation (exact slope at 0)
    return x >= 3.0f ? 1.0f : x <= -3.0f ? -1.0f : x * (27.0f + x * x) / (27.0f + 9.0f * x * x);
}
// The FX's per-sample helpers without a division or a libm call (the board's FX benchmark, GRVEP_FX_BENCH,
// 2026-11-17: a float division and floorf() a sample were most of DRIVE's 220 us, TAPE's 195, TREMOLO's 87).
static inline float fxFloor(float x) { int i = (int)x; return (float)(x < (float)i ? i - 1 : i); }
static inline float fxSin01(float x) {                       // fxSinApprox() for x already in 0..1
    x = x < 0.5f ? x : x - 1.0f;
    const float y = 8.0f * x - 16.0f * x * fabsf(x);
    return 0.225f * (y * fabsf(y) - y) + y;
}
// tanh by a table: 64 steps a unit over 0..4 (linear interpolation, < 4e-4 off), odd; 1.0 past 4.
constexpr int kTanhTabN = 257;
static const float g_tanhTab[kTanhTabN] = {   // tanh(i / 64): a constant table (flash), not 1 KB of internal RAM
    0.0000000f, 0.0156237f, 0.0312398f, 0.0468407f, 0.0624187f, 0.0779664f, 0.0934763f, 0.1089409f,
    0.1243530f, 0.1397053f, 0.1549907f, 0.1702023f, 0.1853332f, 0.2003767f, 0.2153263f, 0.2301757f,
    0.2449187f, 0.2595492f, 0.2740616f, 0.2884502f, 0.3027097f, 0.3168350f, 0.3308211f, 0.3446634f,
    0.3583574f, 0.3718989f, 0.3852840f, 0.3985088f, 0.4115701f, 0.4244644f, 0.4371888f, 0.4497406f,
    0.4621172f, 0.4743163f, 0.4863360f, 0.4981744f, 0.5098300f, 0.5213013f, 0.5325873f, 0.5436870f,
    0.5545997f, 0.5653250f, 0.5758624f, 0.5862119f, 0.5963736f, 0.6063476f, 0.6161344f, 0.6257346f,
    0.6351490f, 0.6443783f, 0.6534236f, 0.6622861f, 0.6709671f, 0.6794679f, 0.6877902f, 0.6959355f,
    0.7039056f, 0.7117023f, 0.7193275f, 0.7267832f, 0.7340715f, 0.7411945f, 0.7481545f, 0.7549536f,
    0.7615942f, 0.7680786f, 0.7744092f, 0.7805885f, 0.7866188f, 0.7925027f, 0.7982428f, 0.8038414f,
    0.8093011f, 0.8146244f, 0.8198140f, 0.8248723f, 0.8298019f, 0.8346053f, 0.8392851f, 0.8438437f,
    0.8482836f, 0.8526075f, 0.8568176f, 0.8609165f, 0.8649066f, 0.8687903f, 0.8725700f, 0.8762480f,
    0.8798267f, 0.8833083f, 0.8866951f, 0.8899894f, 0.8931933f, 0.8963091f, 0.8993387f, 0.9022844f,
    0.9051483f, 0.9079322f, 0.9106383f, 0.9132684f, 0.9158245f, 0.9183086f, 0.9207223f, 0.9230676f,
    0.9253462f, 0.9275599f, 0.9297103f, 0.9317991f, 0.9338280f, 0.9357986f, 0.9377123f, 0.9395708f,
    0.9413755f, 0.9431279f, 0.9448294f, 0.9464814f, 0.9480853f, 0.9496423f, 0.9511538f, 0.9526211f,
    0.9540453f, 0.9554276f, 0.9567693f, 0.9580715f, 0.9593353f, 0.9605617f, 0.9617519f, 0.9629069f,
    0.9640276f, 0.9651150f, 0.9661702f, 0.9671939f, 0.9681872f, 0.9691509f, 0.9700858f, 0.9709928f,
    0.9718727f, 0.9727263f, 0.9735544f, 0.9743576f, 0.9751367f, 0.9758924f, 0.9766255f, 0.9773365f,
    0.9780261f, 0.9786950f, 0.9793437f, 0.9799729f, 0.9805830f, 0.9811748f, 0.9817487f, 0.9823053f,
    0.9828450f, 0.9833684f, 0.9838760f, 0.9843682f, 0.9848455f, 0.9853083f, 0.9857571f, 0.9861923f,
    0.9866143f, 0.9870235f, 0.9874202f, 0.9878049f, 0.9881779f, 0.9885395f, 0.9888902f, 0.9892301f,
    0.9895597f, 0.9898793f, 0.9901892f, 0.9904896f, 0.9907809f, 0.9910632f, 0.9913370f, 0.9916024f,
    0.9918597f, 0.9921092f, 0.9923510f, 0.9925855f, 0.9928128f, 0.9930332f, 0.9932468f, 0.9934539f,
    0.9936546f, 0.9938493f, 0.9940379f, 0.9942208f, 0.9943981f, 0.9945700f, 0.9947367f, 0.9948982f,
    0.9950548f, 0.9952065f, 0.9953537f, 0.9954963f, 0.9956346f, 0.9957686f, 0.9958985f, 0.9960245f,
    0.9961465f, 0.9962649f, 0.9963796f, 0.9964908f, 0.9965986f, 0.9967030f, 0.9968043f, 0.9969025f,
    0.9969976f, 0.9970899f, 0.9971793f, 0.9972659f, 0.9973500f, 0.9974314f, 0.9975103f, 0.9975868f,
    0.9976610f, 0.9977329f, 0.9978025f, 0.9978701f, 0.9979355f, 0.9979990f, 0.9980605f, 0.9981201f,
    0.9981779f, 0.9982339f, 0.9982882f, 0.9983408f, 0.9983918f, 0.9984413f, 0.9984892f, 0.9985356f,
    0.9985807f, 0.9986243f, 0.9986666f, 0.9987076f, 0.9987473f, 0.9987858f, 0.9988232f, 0.9988594f,
    0.9988944f, 0.9989284f, 0.9989614f, 0.9989933f, 0.9990243f, 0.9990543f, 0.9990834f, 0.9991116f,
    0.9991389f, 0.9991654f, 0.9991910f, 0.9992159f, 0.9992400f, 0.9992634f, 0.9992861f, 0.9993080f,
    0.9993293f,
};
static inline float fxTanhT(float x) {
    const float a = fabsf(x) * 64.0f;
    if (a >= (float)(kTanhTabN - 1)) return x < 0.0f ? -1.0f : 1.0f;
    const int i = (int)a;
    const float y = g_tanhTab[i] + (g_tanhTab[i + 1] - g_tanhTab[i]) * (a - (float)i);
    return x < 0.0f ? -y : y;
}

// DRIVE (2026-12-22, the owner: "pour le FX d'overdrive, que ça n'impacte pas le volume du son, et que les différents type
// d'overdrive aient bien plus de caractère"). Four voicings, each its own filtering around its own curve:
//  0 OVRD  a screamer: the lows split off before the clipper (one-pole at 720 Hz) and added back clean after, the mids pushed
//          into an asymmetric soft clip (a bias: even harmonics, warm);
//  1 DIST  a hard op-amp clip: the highs above 1 kHz boosted before, the curve flat past its knee (square-ish, aggressive);
//  2 FUZZ  a biased transistor: an x^2 term (an octave-ish edge), squared off hard, and a gate under 12 % of the peak that
//          sputters the decays (its DC out after);
//  3 FOLD  a wavefolder: the wave folded over itself, rounded into a sine fold (smooth, metallic, rich at Drv 1).
// The loudness: the output matched to the input's over 250 ms, both weighted as the ear does (the highs above ~1.5 kHz count
// +6 dB: a distortion's new harmonics no longer sound louder at the same RMS), so the knob is the character, Lvl the level.
uint8_t g_driveType = 0;
float g_drvPeak = 0.02f, g_drvInRms = 0.0f, g_drvOutRms = 0.0f, g_drvGain = 1.0f;
float g_drvDcX[2] = {0, 0}, g_drvDcY[2] = {0, 0};
float g_drvSplit[2] = {0, 0}, g_drvWIn[2] = {0, 0}, g_drvWOut[2] = {0, 0};
float kDrvPeakRel = 1.0f - expf(-1.0f / (0.4f * (float)kSampleRate));   // (audioRateCoeffs())
// Switched on: the loudness match starts from the signal's own ratio (g_drvGain = its target at once), not from x1:
// the curve's output is near full scale, so the first ~50 ms came out at up to +23 dB (peak 28000 for a 2000 signal).
std::atomic<bool> g_drvReset{false};
float kDrvPeakRel8 = 1.0f - expf(-8.0f / (0.4f * (float)kSampleRate));   // (audioRateCoeffs())   // the same release, updated every 8 samples
float kDrvRmsK = 1.0f - expf(-1.0f / (0.25f * (float)kSampleRate));   // (audioRateCoeffs())
float kDrvSplitOv = 1.0f - expf(-6.2831853f * 720.0f / (float)kSampleRate);   // (audioRateCoeffs())
float kDrvSplitDs = 1.0f - expf(-6.2831853f * 1000.0f / (float)kSampleRate);  // (audioRateCoeffs())
float kDrvW = 1.0f - expf(-6.2831853f * 1500.0f / (float)kSampleRate);        // (audioRateCoeffs())
static inline float drvClamp(float x, float m) { return x > m ? m : x < -m ? -m : x; }
// One sample of channel ch through the type's voicing; u = the input over its peak times the drive, x = the raw input.
static inline float driveShape(uint8_t type, int ch, float x, float pre, float invPk) {
    const float u = x * pre;
    switch (type) {
        case 1: {   // DIST: highs pushed in, then a hard clip with a short cubic knee
            g_drvSplit[ch] += (u - g_drvSplit[ch]) * kDrvSplitDs;
            float v = u + 1.5f * (u - g_drvSplit[ch]);
            v = drvClamp(v, 1.2f);
            return 1.0f * (v - 0.19290123f * v * v * v);   // flat at +-1.2 (y = 0.889)
        }
        case 2: {   // FUZZ: biased, squared off, gated
            float a = drvClamp(u, 6.0f);
            const float m = fabsf(x) * invPk;               // the input over its peak: the gate's measure
            float v = fxTanhT(3.0f * (a + 0.45f * a * fabsf(a)) + 0.6f);
            v -= 0.5370496f;                                // tanh(0.6): the bias' rest level
            if (m < 0.12f) v *= m * (1.0f / 0.12f);         // sputter
            const float o = v - g_drvDcX[ch] + 0.995f * g_drvDcY[ch];
            g_drvDcX[ch] = v; g_drvDcY[ch] = o;
            return o;
        }
        case 3: {   // FOLD: a triangle fold rounded into a sine fold
            float t = u * 0.25f + 0.25f; t -= fxFloor(t);
            const float tri = 4.0f * fabsf(t - 0.5f) - 1.0f;
            return tri * (1.5f - 0.5f * tri * tri);
        }
        default: {  // OVRD: the lows kept clean, the mids into an asymmetric soft clip
            g_drvSplit[ch] += (x - g_drvSplit[ch]) * kDrvSplitOv;
            const float lo = g_drvSplit[ch];
            const float c = fxTanhT((x - lo) * pre + 0.25f) - 0.24491866f;   // the mids clipped (tanh(0.25): the bias' rest)
            return c + 0.8f * lo * invPk;
        }
    }
}

// CRUSH: bits 2..16, a sample held `down` samples (1 = full rate), mix.
float g_crushLevels = 32768.0f, g_crushMix = 1.0f;
int g_crushDown = 1, g_crushCnt = 0;
float g_crHold[2] = {0, 0};
bool g_crushOn = false;

// TAPE: wow (0.55 Hz) and flutter (6.3 Hz) on a short delay, age = darker, softly saturated, a little hiss.
int g_tapeW = 0;
float g_tapeWow = 0.4f, g_tapeFlut = 0.3f, g_tapeAge = 0.3f, g_tapeMix = 1.0f, g_tapePhW = 0.0f, g_tapePhF = 0.0f;
float g_tapeLp[2] = {0, 0};
uint32_t g_tapeNoise = 22222u;
bool g_tapeOn = false;

// TREMOLO: rate as a note value (sixteenths a cycle), depth, shape 0 sine 1 triangle 2 square, mode 0 trem 1 pan.
float g_tremPeriod = 4.0f, g_tremDepth = 0.6f, g_tremGl = 1.0f, g_tremGr = 1.0f;
uint8_t g_tremShape = 0, g_tremMode = 0;
bool g_tremOn = false;

// SLICER: a 16-step gate pattern at a note value; a closed step falls to 1 - depth; len = how much of an open step
// stays open; a 2 ms ramp both ways (no clicks).
static const uint16_t kSlicerPat[8] = {0xFFFF, 0xAAAA, 0xBBBB, 0x9292, 0xDDDD, 0x88AA, 0xEEEE, 0xCCCC};
float g_slcSlice = 1.0f, g_slcDepth = 1.0f, g_slcLen = 0.6f, g_slcGain = 1.0f;
uint8_t g_slcPat = 0;
bool g_slcOn = false;

// DUCK: the sidechain pump of every groovebox (Sloop's DUCK follows its kick; here the beat): a drop of `depth` at
// each period start, back over `rel` of it, a 3 ms ramp into the drop.
float g_duckPeriod = 4.0f, g_duckDepth = 0.6f, g_duckRel = 0.6f, g_duckGain = 1.0f;
bool g_duckOn = false;

float kGate2ms = 1.0f - expf(-1.0f / (0.002f * (float)kSampleRate));   // (audioRateCoeffs())
float kGate3ms = 1.0f - expf(-1.0f / (0.003f * (float)kSampleRate));   // (audioRateCoeffs())


// ---- Chain order: FX run in the order the user switched them on ----
// main.cpp's fxOrderList[] (fxList[] indices, first-activated first) is pushed here by
// audioSetFxOrder() on every toggle, so "DELAY then FILT" gives synth > delay > filter >
// out. Double-buffered: the UI thread writes the inactive copy then flips g_fxOrderCur,
// the audio thread snapshots the current one once per block.
// ST_RESO / ST_RES: RESECHO's and RES's delays, merged into DELAY's types (2026-11-16) — no fxList[] slot reaches
// them any more (structure/CLEANUP.md). ST_FOLD: the wavefolder the other modes still set (audioSetWavefold(): the
// 303's patches, EXP...), run in this fixed order since no grid cell lists it (REP's fold is DRIVE's FOLD now).
enum FxStage : uint8_t {
    ST_FILT, ST_DRIVE, ST_REVERB, ST_CHORUS, ST_FLANGER, ST_DELAY, ST_EQ, ST_RESO,
    ST_FOLD, ST_RING, ST_COMP, ST_RES,
    ST_PHASER, ST_CRUSH, ST_TAPE, ST_TREM, ST_SLICER, ST_DUCK, ST_COMB,
    ST_LIB0, ST_LIB_END = ST_LIB0 + 16,   // F3's 16 cells, each a RACK module (2026-12-23, g_cellFx[]): main.cpp's order entries 32 + cell
    ST_COUNT = ST_LIB_END, ST_NONE = 0xFF
};
// fxList[] index -> stage: the 4x4 grid (main.cpp's fxList[], same order).
const uint8_t kFxIdxToStage[] = {
    ST_FILT, ST_DRIVE, ST_REVERB, ST_CHORUS, ST_FLANGER, ST_DELAY, ST_EQ, ST_PHASER,
    ST_CRUSH, ST_TAPE, ST_TREM, ST_RING, ST_COMP, ST_SLICER, ST_DUCK, ST_COMB,
    ST_NONE,   // 16 RAND: no audio (main.cpp plays the notes off their values)
};
// An order entry: 0..16 the built-in FX above (the punch, R1-R3's macros, EXP), 32 + c F3's cell c (2026-12-23).
constexpr uint8_t kFxCellOrder0 = 32;
static inline uint8_t fxOrderStage(uint8_t fx) {
    if (fx < sizeof(kFxIdxToStage)) return kFxIdxToStage[fx];
    if (fx >= kFxCellOrder0 && fx < kFxCellOrder0 + 16) return (uint8_t)(ST_LIB0 + fx - kFxCellOrder0);
    return ST_NONE;
}
constexpr int kFxOrderMax = 32;
uint8_t g_fxOrder[2][kFxOrderMax];
uint8_t g_fxOrderLen[2] = {0, 0};
std::atomic<uint8_t> g_fxOrderCur{0};

// ---- The FX library's rack modules on the master chain (2026-12-19, the owner: "que tous les FX soient simplement des module
// paramêtrable, que ce soit via le menu F3 ou les module de rack") ----
// main.cpp's fxList[] past RAND are the rack's FX modules (Spectral, Ensemble, Hadamard, Repeat, Erosion, Glitch): each its engine
// module made at its switch-on (fxCreate(): the shared arena; freed at its switch-off: a REPEAT's 176 KB kept left RACK no room to load,
// board 2026-12-19), its values the rack's (rack.c's units, converted by
// rack_graph.cpp's own code, rack_fx_node()), run as one stage of the chain in the activation order (ST_LIB0 + k).
// Since 2026-12-23 (the owner: "tous les modules de rack doivent pouvoir se retrouver en FX et inversement [...] la même manière d'être
// réglés", "mettre 2 fois le même FX dans la grille"): one instance a cell of F3's grid, whatever module it holds (the same module twice:
// two instances, each its values). A mono module (FILTER, SAT, COMB: rack_fx_node_mono()) is a pair, L and R.
// Since 2026-12-27 the table holds LIGNES's 16 cells too (16 + line x 8 + k: the two inputs' own FX, run by lnBlock() in the input's
// block, under g_lnFxBusy; never in the master chain, whose stages reach the first 16 only).
constexpr int kLibFxMax = 32;
constexpr int kLnCell0 = 16;            // LIGNES's first cell
struct LibFx { int16_t type = -1, rtype = -1; Module *m = nullptr, *m2 = nullptr; int16_t convIr = -1, convLen = -1; float sr = 0; std::atomic<bool> on{false}; };   // (sr: the rate it was made at)
LibFx g_libFx[kLibFxMax];
std::atomic<bool> g_libFxBusy{false};   // the audio thread is in applyMasterFx()
std::atomic<bool> g_lnFxBusy{false};    // the audio thread is in lnBlock() (LIGNES's cells)
bool libFxOn(int k) { return k >= 0 && k < kLibFxMax && g_libFx[k].m && g_libFx[k].on.load(std::memory_order_relaxed); }
bool fxStageOn(uint8_t st) {
    switch (st) {
        case ST_FILT:    return g_filtOn || g_ladderOn;
        case ST_DRIVE:   return g_driveOn;
        case ST_REVERB:  return g_reverbOn;
        case ST_CHORUS:  return g_chorusOn;
        case ST_FLANGER: return g_flangerOn;
        case ST_DELAY:   return g_fxDelayOn;
        case ST_EQ:      return g_eqOn;
        case ST_RESO:    return g_combOn;
        case ST_FOLD:    return g_foldOn && g_fxFoldL && g_fxFoldR;
        case ST_RING:    return g_ringmodOn;
        case ST_COMP:    return g_compOn;
        case ST_RES:     return g_resDelayOn;
        case ST_PHASER:  return g_phaserOn && g_fxPhaser;
        case ST_CRUSH:   return g_crushOn;
        case ST_TAPE:    return g_tapeOn && g_tapeBuf;
        case ST_TREM:    return g_tremOn;
        case ST_SLICER:  return g_slcOn;
        case ST_DUCK:    return g_duckOn;
        case ST_COMB:    return g_resoOn && g_fxCombL && g_fxCombR;
        default:         if (st >= ST_LIB0 && st < ST_LIB_END) return libFxOn(st - ST_LIB0); break;
    }
    return false;
}

void fxOrderPublish(const uint8_t *fxIdx, uint8_t count) {
    uint8_t w = (uint8_t)(1 - g_fxOrderCur.load(std::memory_order_relaxed));
    if (count > kFxOrderMax) count = kFxOrderMax;
    memcpy(g_fxOrder[w], fxIdx, count);
    g_fxOrderLen[w] = count;
    g_fxOrderCur.store(w, std::memory_order_release);
}

// MONO (2026-12-27, the owner: "Je veux pouvoir régler dans paramètres mono ou stéréo pour alléger un peu le cpu"): PARAM's CANAUX. The
// mix is folded to (L + R) / 2 in audioEngineRenderBlock()'s loop, then what follows it runs on one channel: the master FX (each one's
// left side; a mono pair (FOLD, COMB, F3's FILTER / SAT / COMB cells) its left instance alone), the speaker's EQ (eqRunMono()), the
// limiter; the right side is the left one's copy. A stereo module gets the same pointer on both inputs and its two outputs averaged (a
// stereo reverb, a chorus, a ping-pong folded); GrvEP's own DRIVE and TAPE (grv_drive.h, grv_master_fx.h) then compute one side. The
// right sides' states are kept equal to the left ones' where they are ours (FILT, DRIVE, CRUSH, TAPE, the EQ), so a switch back to
// STEREO is seamless there; an engine module's right instance (a mono pair) restarts from where it stopped. HWV2's speaker plays the
// left channel only: in MONO it gets the right one too. Read once a block (g_monoBlk: the audio task's).
static std::atomic<bool> g_monoOut{false};
static bool g_monoBlk = false;   // (audioSetMonoOut() / audioMonoOut(): beside audioSetVolume(), out of this namespace)

// FILT's per-sample code, on a 32-frame chunk: in applyMasterFx(), or after the punch looper while a filter punch plays over a
// loop (applyPunch(), 2026-11-30, the owner: "loop 1/4 + LP/HP sweep ne fonctionne pas": the loop replays what was recorded
// before the sweep, so a sweep placed before it changed nothing)
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
IRAM_ATTR
#endif
static void filtChunk(q15 *l, q15 *r, int n) {
    const int nch = g_monoBlk ? 1 : 2;   // (MONO: the left side, then copied)
    for (int i = 0; i < n; i++) {
        for (int ch = 0; ch < nch; ch++) {
            q15 &smp = ch ? r[i] : l[i];
            float x = (float)smp * (1.0f / 32768.0f);
            float lp, bp, hp;
            if (g_filtOn) {
                svf_tick_f(g_filtCoef[ch], g_filtState[ch], x, lp, bp, hp);
                x = (g_filtMode == FLTM_HP) ? hp : (g_filtMode == FLTM_BP) ? bp : lp;
            }
            if (g_ladderOn) {
                // Approximated with the same TPT SVF core in LP mode (real resonant
                // self-oscillation via its own k/Q, not a true 4-pole ladder's cascaded
                // one-poles+soft-clip) — a reasonable stand-in, not bit-exact Moog
                // character; flagged here rather than silently presented as the real thing.
                svf_tick_f(g_ladderCoef[ch], g_ladderState[ch], x, lp, bp, hp);
                x = lp;
            }
            smp = svf_out_f(x);
        }
    }
    if (nch == 1) { for (int i = 0; i < n; i++) r[i] = l[i]; g_filtState[1] = g_filtState[0]; g_ladderState[1] = g_ladderState[0]; }
}
static std::atomic<bool> g_filtPunch{false};   // a filter punch (LP / HP SWEEP, PHONE) held: audioPunchFilt()
static bool g_filtPostBlk = false;               // this block's FILT runs after the looper
extern volatile uint8_t g_punchMode;             // the looper's mode (PunchLoopMode, below): 0 = PL_NONE

#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
// In internal instruction RAM, like the engine's own SC_HOT process() methods: from the flash, its code is read through
// the cache the display (core 0) shares, and TAPE measured 230 us under a chord for 106 us in the warm benchmark.
__attribute__((noinline)) IRAM_ATTR
#endif
void applyMasterFx(int16_t *stereo, int frames) {
    g_filtPostBlk = g_filtPunch.load(std::memory_order_relaxed) && g_punchMode != 0 && fxStageOn(ST_FILT);
    // Stage list for this block: activation order first, then any active stage that
    // isn't listed (switched on by a path that skipped fxOrderAdd()) in the historical
    // fixed order, so nothing that's on can silently drop out of the chain.
    uint8_t stages[ST_COUNT];
    int nStages = 0;
    bool listed[ST_COUNT] = {};
    {
        uint8_t cur = g_fxOrderCur.load(std::memory_order_acquire);
        uint8_t len = g_fxOrderLen[cur];
        for (uint8_t i = 0; i < len; i++) {
            uint8_t fx = g_fxOrder[cur][i];
            uint8_t st = fxOrderStage(fx);
            if (st == ST_NONE || listed[st]) continue;
            listed[st] = true;
            if (fxStageOn(st)) stages[nStages++] = st;
        }
        for (uint8_t st = 0; st < ST_COUNT; st++)
            if (!listed[st] && fxStageOn(st)) stages[nStages++] = st;
    }
    // The synced FX's bar position: re-aligned on a sequencer step (a jump only when it drifted by over a quarter step),
    // advanced by the block whatever runs.
    {
        const int req = g_fxSyncReq.exchange(-1, std::memory_order_acq_rel);
        if (req >= 0) {
            float d = (float)req - g_fxStepPh;
            if (d > 8.0f) d -= 16.0f; else if (d < -8.0f) d += 16.0f;
            if (fabsf(d) > 0.25f) g_fxStepPh = (float)req;
        }
    }
    const float stepPh0 = g_fxStepPh;
    g_fxStepPh += g_fxStepRate * (float)frames;
    while (g_fxStepPh >= 16.0f) g_fxStepPh -= 16.0f;
    if (nStages == 0) return;

    // Every stage works on 32-frame (ENGINE_BLOCK) chunks — the module-backed FX process
    // that size — with FILT/DRIVE's own float SVF code run per sample on the same chunk.
    // q15 IS int16_t (engine/dsp/q.h), so no sample conversion for the modules.
    ProcessCtx ctx{};
    for (int base = 0; base < frames; base += kBlock) {
        int n = frames - base; if (n > kBlock) n = kBlock;
        ctx.frames = n;
        q15 l[kBlock], r[kBlock], outl[kBlock], outr[kBlock];
        const bool mono = g_monoBlk;   // (MONO: l alone is kept up to date, r is l's copy at the end)
        if (mono) for (int i = 0; i < n; i++) l[i] = stereo[2*(base+i)];
        else for (int i = 0; i < n; i++) { l[i] = stereo[2*(base+i)]; r[i] = stereo[2*(base+i)+1]; }

        auto runStereo = [&](Module *m) {
            if (!m) return;
            Ports p{}; p.in[0] = l; p.in[1] = mono ? l : r; p.out[0] = outl; p.out[1] = outr;
            m->process(ctx, p);
            if (mono) for (int i = 0; i < n; i++) l[i] = (q15)(((int32_t)outl[i] + (int32_t)outr[i]) >> 1);   // (a stereo FX folded)
            else for (int i = 0; i < n; i++) { l[i] = outl[i]; r[i] = outr[i]; }
        };
        for (int s = 0; s < nStages; s++) {
            switch (stages[s]) {
                case ST_FILT:
                    if (!g_filtPostBlk) filtChunk(l, r, n);
                    break;
                case ST_DRIVE: {
                    // The input normalised by its slow peak (the same drive on a quiet pad and on a loud kit), the type's voicing
                    // (driveShape()), the tone low-pass, then the output brought back to the input's loudness (both weighted:
                    // +6 dB above ~1.5 kHz, 250 ms) times Lvl. tanh by its rational approximation (tanhf() cost ~255 us a block).
                    // The peak and the gain before the curve once per 8 samples, from those 8's own peak.
                    auto wsq = [](float v, float& st) { st += (v - st) * kDrvW; const float w = v + (v - st); return w * w; };
                    float pre = 1.0f, invPk = 1.0f / fmaxf(g_drvPeak, 0.02f);
                    if (g_drvReset.exchange(false, std::memory_order_acq_rel)) {
                        // just switched on: the peak, the two loudness meters and the gain primed from this chunk (input and
                        // voicing, the tone filter left out), so the first samples come out at the input's level
                        int pk = 0;
                        for (int k = 0; k < n; k++) { const int a = abs((int)l[k]), b = mono ? a : abs((int)r[k]); pk = a > pk ? a : pk; pk = b > pk ? b : pk; }
                        g_drvPeak = fmaxf((float)pk * (1.0f / 32768.0f), 0.02f);
                        invPk = 1.0f / g_drvPeak;
                        const float pr = (1.0f + g_driveAmt) * invPk;
                        float si = 0.0f, so = 0.0f;
                        for (int pass = 0; pass < 2; pass++) {   // (the first pass settles the filters' states)
                            si = so = 0.0f;
                            for (int k = 0; k < n; k++) for (int ch = 0; ch < (mono ? 1 : 2); ch++) {
                                const float x = (float)(ch ? r[k] : l[k]) * (1.0f / 32768.0f), y = driveShape(g_driveType, ch, x, pr, invPk);
                                const float wi = wsq(x, g_drvWIn[ch]), wo = wsq(y, g_drvWOut[ch]);
                                si += mono ? wi + wi : wi; so += mono ? wo + wo : wo;   // (MONO: the right side's, the same)
                            }
                        }
                        g_drvInRms = si / (float)n; g_drvOutRms = so / (float)n;
                        g_drvGain = so > 1e-9f ? constrain(sqrtf(si / so), 0.02f, 8.0f) : 0.02f;
                    }
                    for (int i = 0; i < n; i++) {
                        const float xl = (float)l[i] * (1.0f / 32768.0f), xr = mono ? xl : (float)r[i] * (1.0f / 32768.0f);
                        if ((i & 7) == 0) {
                            int pk = 0;
                            for (int k = i; k < i + 8 && k < n; k++) { const int a = abs((int)l[k]), b = mono ? a : abs((int)r[k]); pk = a > pk ? a : pk; pk = b > pk ? b : pk; }
                            const float pf = (float)pk * (1.0f / 32768.0f);
                            g_drvPeak = pf > g_drvPeak ? pf : g_drvPeak + (pf - g_drvPeak) * kDrvPeakRel8;
                            invPk = 1.0f / fmaxf(g_drvPeak, 0.02f);
                            pre = (1.0f + g_driveAmt) * invPk;
                        }
                        float y[2];
                        for (int ch = 0; ch < (mono ? 1 : 2); ch++) {
                            const float v = driveShape(g_driveType, ch, ch ? xr : xl, pre, invPk);
                            float lp, bp, hp;
                            svf_tick_f(g_driveToneCoef[ch], g_driveToneState[ch], v, lp, bp, hp);
                            y[ch] = lp;
                        }
                        if (mono) {   // (the right side's meters: the left ones')
                            const float wi = wsq(xl, g_drvWIn[0]), wo = wsq(y[0], g_drvWOut[0]);
                            g_drvInRms += (wi + wi - g_drvInRms) * kDrvRmsK;
                            g_drvOutRms += (wo + wo - g_drvOutRms) * kDrvRmsK;
                        } else {
                            g_drvInRms += (wsq(xl, g_drvWIn[0]) + wsq(xr, g_drvWIn[1]) - g_drvInRms) * kDrvRmsK;
                            g_drvOutRms += (wsq(y[0], g_drvWOut[0]) + wsq(y[1], g_drvWOut[1]) - g_drvOutRms) * kDrvRmsK;
                        }
                        if ((i & 7) == 0 && g_drvOutRms > 1e-9f) {
                            const float gt = constrain(sqrtf(g_drvInRms / g_drvOutRms), 0.02f, 8.0f);
                            g_drvGain += (gt - g_drvGain) * 0.02f;
                        }
                        const float gg = g_drvGain * g_driveLevel;
                        l[i] = svf_out_f(y[0] * gg);
                        if (!mono) r[i] = svf_out_f(y[1] * gg);
                    }
                    if (mono) { g_driveToneState[1] = g_driveToneState[0]; g_drvWIn[1] = g_drvWIn[0]; g_drvWOut[1] = g_drvWOut[0]; }
                    break;
                }
                case ST_CRUSH:
                    {
                    const float lv = g_crushLevels * (1.0f / 32768.0f), inv = 1.0f / g_crushLevels;
                    auto rnd = [](float v) { return (float)(int)(v < 0.0f ? v - 0.5f : v + 0.5f); };   // roundf() without the call
                    if (mono) for (int i = 0; i < n; i++) {
                        if (++g_crushCnt >= g_crushDown) { g_crushCnt = 0; g_crHold[0] = g_crHold[1] = rnd((float)l[i] * lv) * inv; }
                        const float dl = (float)l[i] * (1.0f / 32768.0f);
                        l[i] = svf_out_f(dl + (g_crHold[0] - dl) * g_crushMix);
                    }
                    else for (int i = 0; i < n; i++) {
                        if (++g_crushCnt >= g_crushDown) {
                            g_crushCnt = 0;
                            g_crHold[0] = rnd((float)l[i] * lv) * inv;
                            g_crHold[1] = rnd((float)r[i] * lv) * inv;
                        }
                        const float dl = (float)l[i] * (1.0f / 32768.0f), dr = (float)r[i] * (1.0f / 32768.0f);
                        l[i] = svf_out_f(dl + (g_crHold[0] - dl) * g_crushMix);
                        r[i] = svf_out_f(dr + (g_crHold[1] - dr) * g_crushMix);
                    }
                    }
                    break;
                case ST_TAPE: {
                    // the delay's modulation once a block (cheap), interpolated over it
                    const float dt = (float)n / (float)kSampleRate;
                    const float d0 = 180.0f + g_tapeWow * 110.0f * fxSinApprox(g_tapePhW) + g_tapeFlut * 14.0f * fxSinApprox(g_tapePhF);
                    g_tapePhW += 0.55f * dt; if (g_tapePhW >= 1.0f) g_tapePhW -= 1.0f;
                    g_tapePhF += 6.3f * dt;  if (g_tapePhF >= 1.0f) g_tapePhF -= 1.0f;
                    const float d1 = 180.0f + g_tapeWow * 110.0f * fxSinApprox(g_tapePhW) + g_tapeFlut * 14.0f * fxSinApprox(g_tapePhF);
                    const float lpk = 1.0f - expf(-6.2832f * (16000.0f - g_tapeAge * 13000.0f) / (float)kSampleRate);
                    const float sat = 1.0f + g_tapeAge * 2.0f, invSat = 1.0f / sat;
                    const float dd = (d1 - d0) / (float)n;
                    const float hiss = g_tapeAge * 0.006f;
                    for (int i = 0; i < n; i++) {
                        int16_t *bl = g_tapeBuf, *br = g_tapeBuf + kTapeLen;
                        bl[g_tapeW] = l[i]; br[g_tapeW] = mono ? l[i] : r[i];   // (MONO: the right line kept current)
                        const float d = d0 + dd * (float)i;
                        float rp = (float)g_tapeW - d; if (rp < 0.0f) rp += (float)kTapeLen;
                        const int a = (int)rp, b = (a + 1) & (kTapeLen - 1);
                        const float f = rp - (float)a;
                        g_tapeW = (g_tapeW + 1) & (kTapeLen - 1);
                        g_tapeNoise = g_tapeNoise * 1664525u + 1013904223u;
                        const float nz = ((float)(int32_t)g_tapeNoise * (1.0f / 2147483648.0f)) * hiss;
                        for (int ch = 0; ch < (mono ? 1 : 2); ch++) {
                            const int16_t *bf = ch ? br : bl;
                            float w = ((float)bf[a] + ((float)bf[b] - (float)bf[a]) * f) * (1.0f / 32768.0f);
                            w = fxTanhT(w * sat) * invSat + nz;          // unity for a small signal, peaks rounded
                            g_tapeLp[ch] += (w - g_tapeLp[ch]) * lpk;
                            q15 &smp = ch ? r[i] : l[i];
                            const float dry = (float)smp * (1.0f / 32768.0f);
                            smp = svf_out_f(dry + (g_tapeLp[ch] - dry) * g_tapeMix);
                        }
                    }
                    if (mono) g_tapeLp[1] = g_tapeLp[0];
                    break;
                }
                case ST_TREM: {
                    // the phase advanced by an addition (one division a chunk, not one a sample, and no floorf())
                    const float inc = g_fxStepRate / g_tremPeriod;
                    float ph0 = (stepPh0 + g_fxStepRate * (float)base) / g_tremPeriod;
                    ph0 -= fxFloor(ph0);
                    for (int i = 0; i < n; i++) {
                        float ph = ph0 + inc * (float)i;
                        if (ph >= 1.0f) ph -= 1.0f;
                        float u;                                           // 0..1
                        if (g_tremShape == 1) u = ph < 0.5f ? 2.0f * ph : 2.0f - 2.0f * ph;
                        else {
                            float sn = fxSin01(ph);
                            if (g_tremShape == 2) sn = constrain(sn * 4.0f, -1.0f, 1.0f);
                            u = 0.5f + 0.5f * sn;
                        }
                        const float gl = 1.0f - g_tremDepth * u;
                        const float gr = g_tremMode ? 1.0f - g_tremDepth * (1.0f - u) : gl;
                        g_tremGl += (gl - g_tremGl) * kGate2ms; g_tremGr += (gr - g_tremGr) * kGate2ms;
                        if (mono) { l[i] = (q15)((float)l[i] * (0.5f * (g_tremGl + g_tremGr))); continue; }   // (an autopan folded)
                        l[i] = (q15)((float)l[i] * g_tremGl);
                        r[i] = (q15)((float)r[i] * g_tremGr);
                    }
                    break;
                }
                case ST_SLICER: {
                    const float inc = g_fxStepRate / g_slcSlice;
                    const float sp0 = (stepPh0 + g_fxStepRate * (float)base) / g_slcSlice;   // >= 0
                    for (int i = 0; i < n; i++) {
                        const float sp = sp0 + inc * (float)i;
                        const int ki = (int)sp;
                        const int k = ki & 15;
                        const float inSl = sp - (float)ki;
                        const bool open = (kSlicerPat[g_slcPat & 7] >> (15 - k) & 1) && inSl < g_slcLen;
                        const float gt = open ? 1.0f : 1.0f - g_slcDepth;
                        g_slcGain += (gt - g_slcGain) * kGate2ms;
                        l[i] = (q15)((float)l[i] * g_slcGain);
                        if (!mono) r[i] = (q15)((float)r[i] * g_slcGain);
                    }
                    break;
                }
                case ST_DUCK: {
                    const float inc = g_fxStepRate / g_duckPeriod, invRel = 1.0f / g_duckRel;
                    float ph0 = (stepPh0 + g_fxStepRate * (float)base) / g_duckPeriod;
                    ph0 -= fxFloor(ph0);
                    for (int i = 0; i < n; i++) {
                        float ph = ph0 + inc * (float)i;
                        if (ph >= 1.0f) ph -= 1.0f;
                        const float u = ph < g_duckRel ? ph * invRel : 1.0f;
                        const float gt = 1.0f - g_duckDepth * (1.0f - u) * (1.0f - u);
                        g_duckGain += (gt - g_duckGain) * (gt < g_duckGain ? kGate3ms : 0.02f);
                        l[i] = (q15)((float)l[i] * g_duckGain);
                        if (!mono) r[i] = (q15)((float)r[i] * g_duckGain);
                    }
                    break;
                }
                case ST_PHASER: runStereo(g_fxPhaser); break;
                case ST_COMB: {
                    Ports pl{}; pl.in[0] = l; pl.in[1] = g_zeroCv; pl.out[0] = outl;
                    g_fxCombL->process(ctx, pl);
                    if (mono) { for (int i = 0; i < n; i++) l[i] = outl[i]; break; }
                    Ports pr{}; pr.in[0] = r; pr.in[1] = g_zeroCv; pr.out[0] = outr;
                    g_fxCombR->process(ctx, pr);
                    for (int i = 0; i < n; i++) { l[i] = outl[i]; r[i] = outr[i]; }
                    break;
                }
                case ST_REVERB:  runStereo(g_fxReverb); break;
                case ST_LIB0: case ST_LIB0 + 1: case ST_LIB0 + 2: case ST_LIB0 + 3:
                case ST_LIB0 + 4: case ST_LIB0 + 5: case ST_LIB0 + 6: case ST_LIB0 + 7:
                case ST_LIB0 + 8: case ST_LIB0 + 9: case ST_LIB0 + 10: case ST_LIB0 + 11:
                case ST_LIB0 + 12: case ST_LIB0 + 13: case ST_LIB0 + 14: case ST_LIB0 + 15: {   // F3's cells: the shared clock as their
                    // transport (Repeat's beats, Slicer / Duck)
                    Transport tr;
                    tr.running = true; tr.bpm = (int32_t)lroundf(g_fxClockBpm);
                    tr.beat_q32 = (uint64_t)((double)(stepPh0 + g_fxStepRate * (float)base) * 0.25 * 4294967296.0);
                    tr.inc_q32 = (uint64_t)((double)g_fxStepRate * 0.25 * 4294967296.0);
                    ctx.transport = &tr; ctx.silence = g_zeroCv;
                    const LibFx &f = g_libFx[stages[s] - ST_LIB0];
                    if (f.m2) {   // a mono pair: L, R (a comb's pitch CV: none); MONO: L alone
                        Ports pl{}; pl.in[0] = l; pl.in[1] = g_zeroCv; pl.out[0] = outl;
                        f.m->process(ctx, pl);
                        if (mono) for (int i = 0; i < n; i++) l[i] = outl[i];
                        else {
                            Ports pr{}; pr.in[0] = r; pr.in[1] = g_zeroCv; pr.out[0] = outr;
                            f.m2->process(ctx, pr);
                            for (int i = 0; i < n; i++) { l[i] = outl[i]; r[i] = outr[i]; }
                        }
                    } else runStereo(f.m);
                    ctx.transport = nullptr;
                    break;
                }
                case ST_CHORUS:  runStereo(g_fxChorus); break;
                case ST_FLANGER: runStereo(g_fxFlanger); break;
                case ST_DELAY:   runStereo(g_fxDelayMod); break;
                case ST_EQ:      runStereo(g_fxEq3); break;
                case ST_RESO:    runStereo(g_fxResoDelayMod); break;
                case ST_FOLD: {
                    // Shaper: n_in=1,n_out=1 (mono) — one instance per channel.
                    Ports pl{}; pl.in[0] = l; pl.out[0] = outl;
                    g_fxFoldL->process(ctx, pl);
                    if (mono) { for (int i = 0; i < n; i++) l[i] = outl[i]; break; }
                    Ports pr{}; pr.in[0] = r; pr.out[0] = outr;
                    g_fxFoldR->process(ctx, pr);
                    for (int i = 0; i < n; i++) { l[i] = outl[i]; r[i] = outr[i]; }
                    break;
                }
                case ST_RING:    runStereo(g_fxShifter); break;
                case ST_COMP:    runStereo(g_fxComp); break;
                case ST_RES:     runStereo(g_fxResDelayMod); break;
            }
        }
        if (mono) for (int i = 0; i < n; i++) stereo[2*(base+i)] = stereo[2*(base+i)+1] = l[i];
        else for (int i = 0; i < n; i++) { stereo[2*(base+i)] = l[i]; stereo[2*(base+i)+1] = r[i]; }
    }
}

// ---- Master limiter: always on, not a togglable FX ----
// Polyphonic voices sum additively — a single note never clips, but several at once
// easily can (measured directly: a 6-note chord at full volume pegged 11 of 35 shapes at
// exactly 32766/32767 — real digital clipping, not a per-shape loudness-imbalance
// artifact, confirmed by checking single-note peaks separately, which stayed well under
// scale). Reported as "les instruments saturent beaucoup" — hard brick-wall clipping
// (the plain min/max clamp audioEngineRenderBlock already had) sounds like exactly that:
// a harsh digital crackle the instant a chord's sum crosses the ceiling. A soft limiter
// — gain reduction that engages smoothly approaching the ceiling, released over tens of
// ms rather than snapping back — fixes the audible character without touching any
// shape's own level the rest of the time (threshold sits above typical single/double-
// note peaks, per the sweep). Linked stereo (one envelope from max(|L|,|R|), same gain
// both channels) so loud moments don't shift the stereo image.
float g_limEnv = 0.0f;
// A digital gain before the limiter (HWV2, 2026-11-30, the owner: "augmente encore le volume du synthé de 10 dB": the codec's outputs
// were already at their +4.5 dB max): the limiter holds the peaks it raises past kLimThresh
#ifndef HWV2_DIGITAL_DB
#define HWV2_DIGITAL_DB 0
#endif
static float g_outBoost = powf(10.0f, (float)HWV2_DIGITAL_DB / 20.0f) / 32768.0f;   // (the simulator: 0 dB, its runner's "outboost")
constexpr float kLimThresh = 0.82f;                 // ~26900/32767 — headroom above typical single-note peaks
float kLimAttack = 1.0f - expf(-1.0f / (0.0001f * kSampleRate));   // (audioRateCoeffs())   // ~0.1ms — fast enough for a chord's constructive-interference peaks
float kLimRelease = 1.0f - expf(-1.0f / (0.08f * kSampleRate));   // (audioRateCoeffs())    // ~80ms

// The master volume at OFF silences the output itself (2026-11-30, the owner: "si je règle le volume du master sur off, le synthé
// continue à faire du son"): the volume scales each source, not what the delays / reverbs / the looper already hold, which rang on.
// A ~20 ms ramp, no click; any other volume leaves the output untouched (the sources already carry it).
static std::atomic<bool> g_outOpen{true};
static float g_outGain = 1.0f;
static void applyOutputGate(int16_t *stereo, int frames) {
    const float target = g_outOpen.load(std::memory_order_relaxed) ? 1.0f : 0.0f;
    if (g_outGain == target && target == 1.0f) return;
    const float k = 1.0f / (0.02f * (float)kSampleRate);
    for (int i = 0; i < frames; i++) {
        if (g_outGain < target) { g_outGain += k; if (g_outGain > target) g_outGain = target; }
        else if (g_outGain > target) { g_outGain -= k; if (g_outGain < target) g_outGain = target; }
        stereo[2 * i] = (int16_t)((float)stereo[2 * i] * g_outGain);
        stereo[2 * i + 1] = (int16_t)((float)stereo[2 * i + 1] * g_outGain);
    }
}

#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
__attribute__((noinline)) IRAM_ATTR
#endif
void applyMasterLimiter(int16_t *stereo, int frames) {
    float env = g_limEnv;                      // (locals: no global read and written a sample)
    const float boost = g_outBoost, atk = kLimAttack, rel = kLimRelease;
    if (g_monoBlk) {   // (MONO: L = R, one side computed)
        for (int i = 0; i < frames; i++) {
            const float l = (float)stereo[2 * i] * g_outBoost, peak = fabsf(l);
            env += (peak - env) * (peak > env ? atk : rel);
            float gain = env > kLimThresh ? kLimThresh / env : 1.0f;
            if (peak * gain > 0.98f) gain = 0.98f / peak;
            stereo[2 * i] = stereo[2 * i + 1] = svf_out_f(l * gain);
        }
        g_limEnv = env;
        return;
    }
    for (int i = 0; i < frames; i++) {
        float l = (float)stereo[2 * i] * boost;
        float r = (float)stereo[2 * i + 1] * boost;
        float peak = fabsf(l) > fabsf(r) ? fabsf(l) : fabsf(r);
        env += (peak - env) * (peak > env ? atk : rel);
        float gain = env > kLimThresh ? kLimThresh / env : 1.0f;
        if (peak * gain > 0.98f) gain = 0.98f / peak;   // a peak faster than the attack: held at once (never a clip; with the boost, 2026-11-30)
        stereo[2 * i] = svf_out_f(l * gain);
        stereo[2 * i + 1] = svf_out_f(r * gain);
    }
    g_limEnv = env;
}

// ---- FX Punch: looper + crusher (MODE_* FX-trigger hold, main.cpp's fxPunchApply()) ----
// The looper kinds (LOOP 1/4..1/32, STUTTER, REVERSE, TAPESTOP, HALFSPD) used to live in
// AMY (amy_punch_*(), amy.c), whose output no longer reaches the DAC in this fork — they
// silently did nothing. Same idea, on the final mix here: a ring keeps the last
// g_punchLen frames of output; a held punch replaces the output with a read from it.
// One ring only (PSRAM is tight here, not AMY's two 2 s buffers): a LOOP freezes the
// capture while it plays, so the repeated audio can't be overwritten under it; the
// rate-based kinds read the live, still-written history. Allocated on first use
// (audioPunchPrepare(), when the punch overlay opens) and kept.
// BITCRUSH/ALIAS were REP's wavefold at extreme gain — loud and harsh ("beaucoup trop
// fort"); they are now a real bit-depth / sample-rate reduction that keeps the level.
enum PunchLoopMode : uint8_t { PL_NONE, PL_FIXED, PL_RATE };
int16_t *g_punchBuf = nullptr;            // interleaved stereo, g_punchLen frames; set by audioPunchPrepare(): capturing from then on
int16_t *g_punchMem = nullptr;            // the same ring, allocated at boot (punchAlloc()) and not captured into before
uint32_t g_punchLen = 0, g_punchWrite = 0;
volatile uint8_t g_punchMode = PL_NONE;
uint32_t g_punchLoopStart = 0, g_punchLoopLen = 0;
float g_punchLoopPos = 0.0f;              // in the loop window, frames (a rate other than 1 reads between frames)
float g_punchRead = 0.0f, g_punchRate = 1.0f, g_punchDecel = 0.0f;
// The punches held, combined (2026-11-24, the owner: "combiner plusieurs FX punch en même temps"): the UI posts one
// request for all of them (main.cpp's fxPunchLooperUpdate()), the audio task applies it at a block's start. A loop
// (LOOP 1/4..1/32, STUTTER) plays at the rate REVERSE (x-1) and HALFSPD (x0.5) give it and slows down under TAPESTOP;
// without a loop the same rate reads the live history (as REVERSE / HALFSPD / TAPESTOP alone did).
struct PunchReq { float loopSec, rate, tapeSec; };
PunchReq g_punchReq = {0.0f, 1.0f, 0.0f};
std::atomic<uint32_t> g_punchReqSeq{0};
uint32_t g_punchReqSeen = 0;
float g_punchRateSet = 1.0f;              // the rate last requested (a change restarts the rate, not the loop)
bool  g_punchTapeSet = false;
volatile int g_crushBits = 16, g_crushHold = 1;
int16_t g_crushHeld[2] = {0, 0};
int g_crushCount = 0;

inline int16_t punchReadInterp(float pos, int ch) {
    while (pos < 0.0f) pos += (float)g_punchLen;
    uint32_t i0 = (uint32_t)pos % g_punchLen, i1 = (i0 + 1) % g_punchLen;
    float frac = pos - floorf(pos);
    float s0 = g_punchBuf[2 * i0 + ch], s1 = g_punchBuf[2 * i1 + ch];
    return (int16_t)(s0 + (s1 - s0) * frac);
}

// The audio task's side of a request (applyPunch(), at a block's start).
void punchApplyReq(const PunchReq& q) {
    const bool loop = q.loopSec > 0.0f, tape = q.tapeSec > 0.0f;
    if (loop) {
        uint32_t len = (uint32_t)(q.loopSec * (float)kSampleRate);
        if (len < kBlock) len = kBlock;
        if (len > g_punchLen - kBlock) len = g_punchLen - kBlock;
        if (g_punchMode != PL_FIXED) {                  // a new loop: the last `len` frames, ending now (capture stops)
            g_punchLoopStart = (g_punchWrite + g_punchLen - len) % g_punchLen;
            g_punchLoopPos = q.rate < 0.0f ? (float)len - 1.0f : 0.0f;
        } else {                                         // another length under a loop: from its start (a roll) while
            const uint32_t avail = (g_punchWrite + g_punchLen - g_punchLoopStart) % g_punchLen;   // the frozen audio holds it
            if (len > avail) g_punchLoopStart = (g_punchWrite + g_punchLen - len) % g_punchLen;
            g_punchLoopPos = fmodf(g_punchLoopPos, (float)len);
        }
        g_punchLoopLen = len;
        g_punchMode = PL_FIXED;
    } else if (q.rate != 1.0f || tape) {
        if (g_punchMode != PL_RATE) {                    // from a loop or from nothing: read from now
            g_punchRead = (float)g_punchWrite - 1.0f;
            if (g_punchRead < 0.0f) g_punchRead += (float)g_punchLen;
        }
        g_punchMode = PL_RATE;
    } else g_punchMode = PL_NONE;
    if (g_punchMode == PL_NONE || q.rate != g_punchRateSet || tape != g_punchTapeSet) {
        g_punchRate = g_punchMode == PL_NONE ? 1.0f : q.rate;
        g_punchDecel = (g_punchMode != PL_NONE && tape) ? powf(0.01f, 1.0f / (q.tapeSec * (float)kSampleRate)) : 0.0f;
        g_punchRateSet = g_punchMode == PL_NONE ? 1.0f : q.rate; g_punchTapeSet = g_punchMode != PL_NONE && tape;
    }
}

static void applyPunchCrush(int16_t *stereo, int frames) {
    if (g_crushBits < 16 || g_crushHold > 1) {
        const int shift = 16 - g_crushBits, hold = g_crushHold;
        // Rounded to the nearest step, not floored: a plain >> rounds toward -inf, which
        // turns near-silence into a constant -1 step (a DC/hiss floor after every sound).
        auto quant = [shift](int32_t x) -> int16_t {
            if (shift <= 0) return (int16_t)x;
            x = ((x + (1 << (shift - 1))) >> shift) << shift;
            return (int16_t)(x > 32767 ? 32767 : x);
        };
        for (int i = 0; i < frames; i++) {
            if (g_crushCount <= 0) {
                g_crushHeld[0] = quant(stereo[2 * i]);
                g_crushHeld[1] = quant(stereo[2 * i + 1]);
                g_crushCount = hold;
            }
            g_crushCount--;
            stereo[2 * i] = g_crushHeld[0]; stereo[2 * i + 1] = g_crushHeld[1];
        }
    }
}

static void applyPunchLoop(int16_t *stereo, int frames) {
    if (!g_punchBuf) return;
    const uint32_t seq = g_punchReqSeq.load(std::memory_order_acquire);
    if (seq != g_punchReqSeen) {
        const PunchReq q = g_punchReq;
        if (g_punchReqSeq.load(std::memory_order_acquire) == seq) { g_punchReqSeen = seq; punchApplyReq(q); }   // else: next block
    }
    const uint8_t mode = g_punchMode;
    if (mode != PL_FIXED) {
        uint32_t w = g_punchWrite;
        for (int i = 0; i < frames; i++) {
            g_punchBuf[2 * w] = stereo[2 * i]; g_punchBuf[2 * w + 1] = stereo[2 * i + 1];
            if (++w >= g_punchLen) w = 0;
        }
        g_punchWrite = w;
    }
    if (mode == PL_FIXED) {
        const float len = (float)g_punchLoopLen;
        for (int i = 0; i < frames; i++) {
            if (g_punchRate == 0.0f) { stereo[2 * i] = stereo[2 * i + 1] = 0; continue; }
            if (g_punchRate == 1.0f) {   // the plain loop: whole frames, as before
                const uint32_t r = (g_punchLoopStart + (uint32_t)g_punchLoopPos) % g_punchLen;
                stereo[2 * i] = g_punchBuf[2 * r]; stereo[2 * i + 1] = g_punchBuf[2 * r + 1];
            } else {
                const float at = (float)g_punchLoopStart + g_punchLoopPos;
                stereo[2 * i] = punchReadInterp(at, 0); stereo[2 * i + 1] = punchReadInterp(at, 1);
            }
            g_punchLoopPos += g_punchRate;
            if (g_punchLoopPos >= len) g_punchLoopPos -= len;
            else if (g_punchLoopPos < 0.0f) g_punchLoopPos += len;
            if (g_punchDecel > 0.0f) { g_punchRate *= g_punchDecel; if (fabsf(g_punchRate) < 0.01f) g_punchRate = 0.0f; }
        }
    } else if (mode == PL_RATE) {
        // The read cursor may lag at most the ring minus one block behind the write one.
        // REVERSE/HALFSPD then jump back to "now" (a reverse that keeps re-reversing the
        // latest audio); TAPESTOP has run out of tape by then and stays silent.
        const float maxAge = (float)(g_punchLen - (uint32_t)frames);
        for (int i = 0; i < frames; i++) {
            float age = (float)g_punchWrite - g_punchRead;
            while (age < 0.0f) age += (float)g_punchLen;
            if (age > maxAge) {
                if (g_punchDecel > 0.0f) { g_punchRate = 0.0f; g_punchRead = (float)g_punchWrite; }
                else g_punchRead = (float)g_punchWrite - 1.0f;
            }
            if (g_punchRate == 0.0f) { stereo[2 * i] = stereo[2 * i + 1] = 0; continue; }
            stereo[2 * i] = punchReadInterp(g_punchRead, 0);
            stereo[2 * i + 1] = punchReadInterp(g_punchRead, 1);
            g_punchRead += g_punchRate;
            if (g_punchRead >= (float)g_punchLen) g_punchRead -= (float)g_punchLen;
            if (g_punchDecel > 0.0f) { g_punchRate *= g_punchDecel; if (fabsf(g_punchRate) < 0.01f) g_punchRate = 0.0f; }
        }
    }
}

// The crusher after the looper (2026-11-26, the owner: "je n'arrive pas à activer Loop 1/8 en même temps que bitcrush"):
// before it, a held loop replaced the crushed mix by its uncrushed history.
void applyPunch(int16_t *stereo, int frames) {
    applyPunchLoop(stereo, frames);
    if (g_filtPostBlk) {
        for (int base = 0; base < frames; base += kBlock) {
            const int n = frames - base > kBlock ? kBlock : frames - base;
            q15 l[kBlock], r[kBlock];
            for (int i = 0; i < n; i++) { l[i] = stereo[2 * (base + i)]; r[i] = stereo[2 * (base + i) + 1]; }
            filtChunk(l, r, n);
            for (int i = 0; i < n; i++) { stereo[2 * (base + i)] = l[i]; stereo[2 * (base + i) + 1] = r[i]; }
        }
    }
    applyPunchCrush(stereo, frames);
}

void setSvfCutoffRes(SvfCoefF *coef, float cutoffHz, float resonance) {
    float hz = cutoffHz < 20.0f ? 20.0f : (cutoffHz > (float)kSampleRate * 0.45f ? (float)kSampleRate * 0.45f : cutoffHz);
    float g = tanf(3.14159265f * hz / (float)kSampleRate);
    float k = resonance > 0.05f ? 1.0f / resonance : 20.0f;   // resonance is a Q-like value; near-0 clamped away from a divide blow-up
    SvfCoefF c;
    c.a1 = 1.0f / (1.0f + g * (g + k));
    c.a2 = g * c.a1;
    c.a3 = g * c.a2;
    c.k = k;
    coef[0] = coef[1] = c;
}

}  // namespace

void audioSetFxOrder(const uint8_t *fxIdx, uint8_t count) { fxOrderPublish(fxIdx, count); }

#ifdef SIMULATOR
bool g_simOfflineAudio = false;   // set by simulator/sim_test.cpp before setup(): it renders blocks itself, no device
#endif

extern "C" void usbAudioCardTick(const int16_t *stereoBlock, int frames);
// The render function handed to the audio output: the engines' mix (FX, limiter included),
// then the USB audio card's feed (a no-op off the board).
// The hardware test bridge (tools/hw_test.py, src/hw_test.cpp): the output's left channel measured as the simulator's
// runner measures it (integers: the board's FPU has no double), then silenced while a test drives the board (the owner,
// 2026-11-22: "en n'oubliant pas de mute le clavier").
static std::atomic<bool>     g_testMute{false};
static std::atomic<uint32_t> g_testResetGen{0};
static portMUX_TYPE          g_testMux = portMUX_INITIALIZER_UNLOCKED;
static AudioTestStats        g_testWin;
static uint32_t              g_testGenSeen = 0;
static int16_t               g_testPrev = 0;
static int32_t               g_testPrevD = 0;
static bool                  g_testArmed = false;
void audioTestMute(bool on) { g_testMute.store(on, std::memory_order_relaxed); }
bool audioTestMuted() { return g_testMute.load(std::memory_order_relaxed); }
void audioTestMeasure() { g_testResetGen.fetch_add(1, std::memory_order_relaxed); }
void audioTestStatsGet(AudioTestStats* out) {
    taskENTER_CRITICAL(&g_testMux);
    *out = g_testWin;
    taskEXIT_CRITICAL(&g_testMux);
}
static void audioTestTap(int16_t *stereo, int frames) {
    AudioTestStats b{};
    const uint32_t gen = g_testResetGen.load(std::memory_order_relaxed);
    const bool reset = gen != g_testGenSeen;
    g_testGenSeen = gen;
    uint32_t n0 = reset ? 0 : g_testWin.count;
    for (int i = 0; i < frames; i++, n0++) {
        const int16_t v = stereo[i * 2];
        const int32_t d = (int32_t)v - g_testPrev;
        b.sumSq += (int64_t)v * v; b.diffSq += (int64_t)d * d; g_testPrev = v;
        const int32_t dd = d - g_testPrevD < 0 ? g_testPrevD - d : d - g_testPrevD;
        if (n0 >= 2 && dd > b.jump) b.jump = dd;
        g_testPrevD = d;
        const int32_t a = v < 0 ? -(int32_t)v : v;
        if (a > b.peak) b.peak = a;
        if (a >= 32767) b.clips++;
        if (v & 0xFF) b.fine++;
        if (v < -64) g_testArmed = true;
        else if (v > 64 && g_testArmed) { b.upCross++; g_testArmed = false; }
    }
    b.count = (uint32_t)frames;
    taskENTER_CRITICAL(&g_testMux);
    if (reset) g_testWin = AudioTestStats{};
    g_testWin.sumSq += b.sumSq; g_testWin.diffSq += b.diffSq; g_testWin.count += b.count;
    g_testWin.clips += b.clips; g_testWin.upCross += b.upCross; g_testWin.fine += b.fine;
    if (b.peak > g_testWin.peak) g_testWin.peak = b.peak;
    if (b.jump > g_testWin.jump) g_testWin.jump = b.jump;
    taskEXIT_CRITICAL(&g_testMux);
}

#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include "esp_cpu.h"
#endif
// The render's stages, timed on the board (2026-12-07, the bridge's "prof": what the audio core spends with nothing playing, the
// fixed cost under every mode). CPU cycles (240 MHz) summed per stage, read and reset by audioProfTake().
enum { PR_IN, PR_MAIN, PR_PADS, PR_ENG, PR_GC, PR_OTH, PR_FE, PR_LOOP, PR_FX, PR_PUNCH, PR_EQ, PR_TAIL, PR_TAP, PR_N };
static const char *const kPrName[PR_N] = {"in", "main", "pads", "eng", "gc", "oth", "fe", "loop", "fx", "punch", "eq", "tail", "tap"};
static uint32_t g_prCyc[PR_N], g_prCalls;
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
static inline uint32_t prNow() { return (uint32_t)esp_cpu_get_cycle_count(); }
#elif defined(SIMULATOR) && !defined(__EMSCRIPTEN__)
#include <chrono>
// (the simulators, 2026-12-27: nanoseconds x 0.24, as the board's 240 MHz cycles; the runner's "prof". A PC's figures: a ratio between
// two settings, never the board's microseconds. Not the web build: its render runs in an audio worklet, where the clock behind
// steady_clock (performance.now()) does not exist: the worklet died at its first block, the page silent)
static inline uint32_t prNow() {
    return (uint32_t)((uint64_t)std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() * 6u / 25u);
}
#else
static inline uint32_t prNow() { return 0; }
#endif
#define PR_BEGIN uint32_t prT = prNow()
#define PR_MARK(st) do { const uint32_t n_ = prNow(); g_prCyc[st] += n_ - prT; prT = n_; } while (0)
// "in 12 main 80 ..." in us per call of 64 frames (the budget 1451)
void audioProfTake(char *o, int n) {
    int k = 0;
    const uint32_t calls = g_prCalls ? g_prCalls : 1;
    for (int i = 0; i < PR_N && k < n; i++) k += snprintf(o + k, n - k, "%s%s %u", i ? " " : "", kPrName[i], (unsigned)(g_prCyc[i] / 240u / calls));
    memset(g_prCyc, 0, sizeof g_prCyc); g_prCalls = 0;
}
static void audioOutRender(int16_t *stereo, int frames) {
    audioEngineRenderBlock(stereo, frames);
    const uint32_t prT0 = prNow();
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    if (g_testMute.load(std::memory_order_relaxed))   // (the test bridge's measures: only while it runs a script, the output muted)
#endif
    audioTestTap(stereo, frames);
    if (g_testMute.load(std::memory_order_relaxed)) memset(stereo, 0, sizeof(int16_t) * 2 * (size_t)frames);
    usbAudioCardTick(stereo, frames);
    g_prCyc[PR_TAP] += prNow() - prT0;
}

// The output's once-a-second statistics (the ESP32 one measures; the others never call this):
// a line on the serial port whenever a buffer rendered late or the DMA ran dry (an audible
// dropout), plus the first few seconds after boot so a flash can be checked from the log.
// The audio task's load over the last second, per mille of the block budget (render average / budget): what FX
// activation checks (audioLoad()) so a stack of FX cannot starve loop() on the shared core (the owner, 2026-11-13:
// "si j'active tous les FX en même temps, ça lag vachement"; all 14 on a chord: 1400 of 1451 us). 0 where unmeasured.
std::atomic<uint16_t> g_audioLoadPm{0};
float audioLoad() { return g_audioLoadPm.load(std::memory_order_relaxed) / 1000.0f; }
// The report's lines are written here, on the audio task, and printed by loop() (audioReportFlush()): a Serial.printf on
// the audio task blocked it ~15 ms at 115200 bauds (two lines), past the DMA ring's ~8.7 ms: the report itself made a
// dropout every second it had something to say (2026-11-22, found with the USB test bridge under ALEA's load).
static char              g_reportText[2][176];
static std::atomic<bool> g_reportReady[2] = {};
static void reportPost(int i, const char *fmt, ...) {
    if (g_reportReady[i].load(std::memory_order_acquire)) return;   // the last one not printed yet: dropped
    va_list ap; va_start(ap, fmt); vsnprintf(g_reportText[i], sizeof g_reportText[i], fmt, ap); va_end(ap);
    g_reportReady[i].store(true, std::memory_order_release);
}
void audioReportFlush() {
    for (int i = 0; i < 2; i++)
        if (g_reportReady[i].load(std::memory_order_acquire)) { Serial.print(g_reportText[i]); g_reportReady[i].store(false, std::memory_order_release); }
}
static std::atomic<uint16_t> g_sideLoadPm{0};   // the second core's render, per mille of a block, over the last second
float audioSideLoad() { return (float)g_sideLoadPm.load(std::memory_order_relaxed) / 1000.0f; }
static void sideStart();   // the second core's render task (below, before audioEngineRenderBlock())
static void audioOutReport(const audio_out_stats_t *s) {
    static int bootReports = 3;
    if (s->budget_us) g_audioLoadPm.store((uint16_t)(1000u * s->avg_us / s->budget_us), std::memory_order_relaxed);
    // The sampler's misses over the last second: a playhead that found its block not yet read from the card (heard as a
    // short fade to silence), and blocks that arrived after they were needed. Printed whenever there was one.
    if (g_sampleBankPtr) {
        static uint32_t lastUr = 0, lastLate = 0, lastReads = 0;
        const uint32_t ur = g_sampleBank.stats.underruns.load(std::memory_order_relaxed);
        const uint32_t lt = g_sampleBank.stats.late_reads.load(std::memory_order_relaxed);
        const uint32_t rd = g_sampleBank.stats.block_reads.load(std::memory_order_relaxed);
        // and what a card read cost (the loader's wall time per 4 KB read, the worst one, the files reopened)
        const uint32_t rus = g_sdStorage.readUs.exchange(0), rn = g_sdStorage.readN.exchange(0);
        const uint32_t rmax = g_sdStorage.readMaxUs.exchange(0), ro = g_sdStorage.opens.exchange(0);
        if (ur != lastUr || lt != lastLate)
            reportPost(0, "[SMP] %u underruns, %u late blocks, %u reads in the last second (%u us avg, %u max, %u reopens)\n",
                          (unsigned)(ur - lastUr), (unsigned)(lt - lastLate), (unsigned)(rd - lastReads),
                          (unsigned)(rn ? rus / rn : 0), (unsigned)rmax, (unsigned)ro);
        lastUr = ur; lastLate = lt; lastReads = rd;
    }
    int sideAvg = 0, sideMax = 0;   // the second core's share (FM1 / SIREN / METAL / MACHINE), per mille of a block
    audioSideLoadTake(&sideAvg, &sideMax);
    g_sideLoadPm.store((uint16_t)sideAvg, std::memory_order_relaxed);
    if (s->late == 0 && s->underruns == 0 && bootReports <= 0) return;
    if (bootReports > 0) bootReports--;
    reportPost(1, "[AUDIO] %u blocks, %u late, render avg %u us / worst %u us (budget %u us), %u dropouts; core 0 %d%% / worst %d%%; FM voices %d+%d\n",
                  (unsigned)s->blocks, (unsigned)s->late, (unsigned)s->avg_us, (unsigned)s->worst_us,
                  (unsigned)s->budget_us, (unsigned)s->underruns, sideAvg / 10, sideMax / 10, audioFeVoiceCap(0), audioFeVoiceCap(1));
}

static void audioOutStart() {
#ifdef SIMULATOR
    if (g_simOfflineAudio) return;
#endif
    audio_out_set_report(audioOutReport);
    sideStart();
    if (!audio_out_start(audioOutRender, kSampleRate)) Serial.println("audio: output failed to start");
}

#ifdef GRVEP_FX_BENCH
// The FX benchmark (build flag GRVEP_FX_BENCH, main.cpp's fxBenchRun()): applyMasterFx() timed alone on a synthetic
// signal (a three-saw chord at about -12 dBFS), before the audio output starts, so nothing is heard and nothing else
// renders meanwhile. One block = the output's 64 frames (budget 1451 us). The signal is made outside the timing.
void audioFxBenchRun(int blocks, uint32_t *avgUs, uint32_t *worstUs) {
    static int16_t buf[2 * 64];
    static uint32_t ph[3] = {0, 0, 0};
    static const uint32_t inc[3] = {10712867u, 13497445u, 16053780u};   // ~110, 138.6, 164.8 Hz
    uint64_t total = 0; uint32_t worst = 0;
    for (int b = 0; b < blocks; b++) {
        for (int i = 0; i < 64; i++) {
            int32_t v = 0;
            for (int k = 0; k < 3; k++) { ph[k] += inc[k]; v += (int32_t)(ph[k] >> 16) - 32768; }
            v = v / 12;
            buf[2 * i] = (int16_t)v; buf[2 * i + 1] = (int16_t)v;
        }
        const uint32_t t0 = micros();
        applyMasterFx(buf, 64);
        const uint32_t dt = micros() - t0;
        total += dt; if (dt > worst) worst = dt;
        if ((b & 31) == 31) vTaskDelay(1);   // (outside the timing) setup() runs on core 0 since loop() moved there: IDLE0 must run or the task watchdog reboots
    }
    *avgUs = (uint32_t)(total / (uint64_t)(blocks > 0 ? blocks : 1)); *worstUs = worst;
}
void audioFxBenchStartOutput() { audioOutStart(); }
#endif

// The PSRAM left after a stage of the start (and the largest block, what a big heap can still get): the memory map
// the engine-management work starts from (the owner, 2026-11-13: RACK found no PSRAM left). No-op off the board.
void psramMark(const char *stage) {
#ifdef GRVEP_FUSION_USE_PSRAM
    Serial.printf("[PSRAM] %-10s free %4uKB, largest block %4uKB; internal free %u\n", stage,
                  (unsigned)(heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024),
                  (unsigned)(heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM) / 1024),
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
#else
    (void)stage;
#endif
}

namespace { bool rackInit(); void feHostInit(); }
int g_bootRate = 44100;
const char *audioBootError() { return g_bootErr; }
void punchAlloc();
void sirenAlloc();
void metalSetVoices(int n);
void metalSetCap(int n); int metalCap(); int metalMaxVoices();
int audioMetalSounding();
void metalSetHalfRate(bool half);
void metalAlloc();
void recAlloc();

void audioRateCoeffs();
bool dxEngineInit();   // (FM2's DX7, below)
void audioInit() {
    psramMark("boot");
    // the rate (ECO 32 kHz or 44.1 kHz: main.cpp set it from the saved quality, audioSetSampleRate() before audioReady)
    sc::set_sample_rate(g_bootRate);
    g_feEco = g_bootRate == GRV_ECO_SR;
    audioRateCoeffs();
    // The PSRAM, carved once in this order (structure/ENGINE_PLAN.md): the Pads heap (samples and drums), the punch
    // history, then the shared arena with everything that's left but kArenaKeep — the master FX and the four parts'
    // engines (main, T303, mod, RACK) all live there. Nothing asks the PSRAM for a big block after this.
    // ---- Drums: cook each role's sound to a .smp file, then load all 6 into one shared
    // Pads engine — see that section's own comment (above triggerPad()) for why this
    // replaced the one-live-Engine-per-role design.
    if (initPadsEngine()) {
        cookAndLoadDrumSamples();
        setupPadBlobs();
    } else {
        bootErr("pads: drums silent");
    }
    psramMark("pads");

    punchAlloc();          // at boot: it used to be allocated at the first FX menu, from what was left
    sirenAlloc();          // MODE_SIREN's delay and reverb (~56 KB), before the arena takes the rest
    metalAlloc();          // MODE_METAL's Ring delays (~18 KB)
#ifdef GRVEP_HWV2
    recAlloc();            // MICRO's record ring (32 KB): at the first REC the arena had taken the rest ("PLUS DE MEMOIRE", 2026-11-30)
#endif
    modePoolInit();        // the sequencers' patterns (~127 KB), before the arena takes the rest
    psramMark("sequencers");
    if (!arenaInit()) { bootErr("arena: no PSRAM"); audioReady = true; return; }
    psramMark("arena");

    std::unique_lock<ArenaLock> lk(g_arenaMtx);
    // N_OSCX (T_OSCX, register_osc_engines) allocates a per-voice Karplus string buffer (2048 int16 = 4KB) even on
    // shapes that never select OSCX_KARP: the main graph takes 37 KB (board, 2026-11-13).
    if (!(g_mainEnginePtr = arenaEngine()) || !g_mainEngine.init(Memory{&g_arena, &g_arena}, kMainVoices)) {
        bootErr("engine: init (heap?)"); audioReady = true; return;
    }
    register_synth_modules(g_mainEngine.registry());
    register_osc_engines(g_mainEngine.registry());

    GraphDesc &g = scratchGraph();
    if (!buildMainGraph(g)) { bootErr("engine: main graph"); audioReady = true; return; }
    if (g_mainEngine.load(g, kMainVoices) != Err::Ok) { bootErr("engine: load (heap?)"); audioReady = true; return; }

    g_mainReady = true;
    audioReady = true;

    fxModulesInit();

    if (!initRoleEngine(g_t303Role, 0, kT303Voices, buildT303Graph))
        bootErr("T303: init");
    if (!initRoleEngine(g_modRole, 0, kModVoices, buildModularGraph, register_osc_engines))
        bootErr("Modular: init");
    if (!dxEngineInit())
        bootErr("DX7: init");
    lk.unlock();
    rackInit();
    // FM1's host: its state in PSRAM and its envelope tables (128 pow / exp). It used to be made at the first entry into
    // FM1, on the audio thread: a 8.8 ms block and a dropout on the board (2026-11-13).
    feHostInit();
    psramMark("parts");

#ifndef GRVEP_FX_BENCH
    audioOutStart();   // last: every engine is ready before the first block is asked for
#endif
}

// SAW_FM and SUPERSAW both route through N_OSCX (T_OSCX) — measured directly on real
// ESP32-S3 hardware against the 725.6us/block budget: SAW_FM stays safe up to 4 held notes
// (533us) and crosses over at 5 (772us); SUPERSAW is pricier per voice (its OSCX_SSAW engine
// sums several internal detuned oscillators per instance) and crosses over at 4 (929us,
// vs. 593us at 3). The other 33 shapes use plain T_OSC — far cheaper, no cap needed, still
// the full kMainVoices=6. Reported as general "lag... sur SYNTH" (confirmed: this is a real
// audio-render overrun, not a UI/visual lag). Capping these two shapes' own polyphony at the
// measured-safe count is cheaper than a structural per-shape Engine::load() (an 85-250ms
// stall on every switch into/out of them) — a new note past the cap steals the OLDEST held
// note (FIFO), the same "oldest wins" policy a polyphony-limited hardware synth typically
// uses. Only enforced going forward: switching INTO one of these shapes while already
// holding more notes than its cap (from a previous, uncapped shape) doesn't retroactively
// cut any of them — simpler and less surprising than silently killing notes on a shape
// change the user didn't ask to change loudness-wise.
constexpr int kSawFmMaxVoices    = 4;
constexpr int kSupersawMaxVoices = 3;
uint8_t g_mainHeldNotes[kMainVoices];
int g_mainHeldCount = 0;

int oscxShapeVoiceCap(SynthShape s) {
    if (s == SHAPE_SAW_FM) return kSawFmMaxVoices;
    if (s == SHAPE_SUPERSAW) return kSupersawMaxVoices;
    return kMainVoices;   // every other shape: no cap beyond the engine's own voice count
}

void audioAllNotesOff() {
    if (g_mainReady) g_mainEngine.all_notes_off();
    g_mainHeldCount = 0;
}

void audioNoteOn(uint8_t note, float velocity) {
    if (!g_mainReady) return;
    bool alreadyHeld = false;
    for (int i = 0; i < g_mainHeldCount; i++) if (g_mainHeldNotes[i] == note) { alreadyHeld = true; break; }
    if (!alreadyHeld) {
        int cap = oscxShapeVoiceCap(g_currentMainShape);
        if (g_mainHeldCount >= cap) {
            g_mainEngine.note_off(g_mainHeldNotes[0]);
            for (int i = 1; i < g_mainHeldCount; i++) g_mainHeldNotes[i-1] = g_mainHeldNotes[i];
            g_mainHeldCount--;
        }
        if (g_mainHeldCount < kMainVoices) g_mainHeldNotes[g_mainHeldCount++] = note;
    }
    float scaled = velocity * shapeGain[g_currentMainShape];
    int vel127 = (int)(scaled * 127.0f);
    if (vel127 < 1) vel127 = 1;
    if (vel127 > 127) vel127 = 127;
    g_mainEngine.note_on(note, vel127);
}

void audioNoteOff(uint8_t note) {
    if (g_mainReady) g_mainEngine.note_off(note);
    for (int i = 0; i < g_mainHeldCount; i++) {
        if (g_mainHeldNotes[i] == note) {
            for (int j = i+1; j < g_mainHeldCount; j++) g_mainHeldNotes[j-1] = g_mainHeldNotes[j];
            g_mainHeldCount--;
            break;
        }
    }
}

void audioSetEnvelope(const EnvParams &env) {
    g_mainEnv = env;
    if (!g_mainReady) return;
    g_mainEngine.set_param(N_ENV, ENV_ATTACK, env.atk);
    g_mainEngine.set_param(N_ENV, ENV_DECAY, env.dec);
    g_mainEngine.set_param(N_ENV, ENV_SUSTAIN, (int32_t)(env.sus * 32767.0f));
    g_mainEngine.set_param(N_ENV, ENV_RELEASE, env.rel);
}

void audioSetT303Volume(float vol) {
    g_t303Volume = vol;
    if (g_t303Role.ready) g_t303Engine.set_param(T3_VOUT, VO_LEVEL, (int32_t)(t303Volume() * kT303BaseLevel * 32767.0f));
}

void audioSetMonoOut(bool on) { g_monoOut.store(on, std::memory_order_relaxed); }   // (PARAM's CANAUX AUDIO: MONO, above applyMasterFx())
bool audioMonoOut() { return g_monoOut.load(std::memory_order_relaxed); }
void audioSetVolume(float vol) {
    g_volReal.store(vol < 0.0f ? 0.0f : vol, std::memory_order_relaxed);   // (applied at the mix, ramped; g_masterVolume stays kVolRef)
    if (g_t303Role.ready) g_t303Engine.set_param(T3_VOUT, VO_LEVEL, (int32_t)(t303Volume() * kT303BaseLevel * 32767.0f));   // (its own level: relative)
}

// Early approximation, not the real Phase 3 per-shape graph table: picks a wave +
// filter character per SynthShape so switching presets is actually audible, using
// live set_param calls on the EXISTING graph (changing a node's param value isn't a
// structural graph change, so no Engine::load() stall) rather than AMY's original
// per-shape patches (Juno/DX7 bank numbers, custom ALGO FM configs — none of that is
// portable to this engine as-is). Cutoff is in semitones (pitch units), not Hz.
struct ShapeParams { uint8_t wave; uint8_t filterMode; int32_t cutoffSemi; int32_t res; };
static const ShapeParams kShapeTable[SHAPE_COUNT] = {
    /*SAW*/            {WAVE_SAW_,   FLTM_LP, 90,  6000},
    /*SAW_FM*/         {WAVE_SAW_,   FLTM_LP, 85,  8000},
    /*SQUARE*/         {WAVE_PULSE_, FLTM_LP, 90,  6000},
    /*SINE*/           {WAVE_SINE_,  FLTM_LP, 100, 2000},
    /*SUPERSAW*/       {WAVE_SAW_,   FLTM_LP, 95,  4000},
    /*ACID*/           {WAVE_SAW_,   FLTM_LP, 70,  16000},
    /*BASS*/           {WAVE_SAW_,   FLTM_LP, 55,  8000},
    /*PLUCK*/          {WAVE_TRI_,   FLTM_LP, 85,  6000},
    /*NOISE_WHITE*/    {WAVE_NOISE_, FLTM_LP, 120, 2000},
    /*NOISE_PINK*/     {WAVE_NOISE_, FLTM_LP, 80,  2000},
    /*NOISE_BROWN*/    {WAVE_NOISE_, FLTM_LP, 55,  2000},
    /*JUNO_BRASS*/     {WAVE_SAW_,   FLTM_LP, 85,  6000},
    /*JUNO_STRINGS*/   {WAVE_SAW_,   FLTM_LP, 80,  4000},
    /*JUNO_PIANO*/     {WAVE_TRI_,   FLTM_LP, 105, 4000},  // cutoff raised 90->105 (matches DX7_BELLS) — reported "J:PNO parait étouffer"; measured cutoff's own effect as modest (~8%, WAVE_TRI_'s sparse harmonics are the bigger factor), kept as the quick, low-risk fix
    /*JUNO_ORGAN*/     {WAVE_PULSE_, FLTM_LP, 95,  3000},
    /*JUNO_CHOIR*/     {WAVE_SAW_,   FLTM_LP, 75,  3000},
    /*DX7_EP*/         {WAVE_TRI_,   FLTM_LP, 88,  5000},
    /*DX7_BELLS*/      {WAVE_SINE_,  FLTM_LP, 105, 3000},
    /*DX7_BASS*/       {WAVE_SAW_,   FLTM_LP, 50,  7000},
    /*DX7_BRASS*/      {WAVE_SAW_,   FLTM_LP, 85,  7000},
    /*DX7_STRINGS*/    {WAVE_SAW_,   FLTM_LP, 80,  4000},
    /*DX7_ORGAN*/      {WAVE_PULSE_, FLTM_LP, 95,  3000},
    /*DX7_VOICE*/      {WAVE_SINE_,  FLTM_LP, 82,  3000},
    /*TECHNO_LEAD*/    {WAVE_SAW_,   FLTM_LP, 95,  10000},
    /*RAVE_BASS*/      {WAVE_SAW_,   FLTM_LP, 48,  9000},
    /*HOOVER*/         {WAVE_SAW_,   FLTM_LP, 90,  12000},
    /*TECHNO_STAB*/    {WAVE_PULSE_, FLTM_LP, 92,  9000},
    /*ACID_WOBBLE*/    {WAVE_SAW_,   FLTM_LP, 65,  17000},
    /*ELECTRO_PLUCK*/  {WAVE_PULSE_, FLTM_LP, 88,  8000},
    /*INDUSTRIAL*/     {WAVE_SAW_,   FLTM_LP, 70,  14000},
    /*JUNO_ORGAN2*/    {WAVE_PULSE_, FLTM_LP, 92,  4000},
    /*JUNO_FRONTIER*/  {WAVE_SAW_,   FLTM_LP, 88,  5000},
    /*FM_DRIFT*/       {WAVE_SAW_,   FLTM_LP, 75,  11000},
    /*FM_BELL*/        {WAVE_SINE_,  FLTM_LP, 100, 4000},
    /*SAT_DRIFT*/      {WAVE_SAW_,   FLTM_LP, 80,  13000},
};

void audioSetShape(SynthShape shape) {
    if (!g_mainReady || shape >= SHAPE_COUNT) return;
    g_currentMainShape = shape;
    const ShapeParams &sp = kShapeTable[shape];
    g_mainEngine.set_param(N_FILTER, FLT_MODE, sp.filterMode);
    g_mainEngine.set_param(N_FILTER, FLT_CUTOFF, sp.cutoffSemi * 256);
    g_mainEngine.set_param(N_FILTER, FLT_RES, sp.res);
    if (shape == SHAPE_SAW_FM) {
        g_mainEngine.set_param(N_OSC, OSC_LEVEL, 0);
        g_mainEngine.set_param(N_OSCX, OSCX_ENGINE, OSCX_FM2);
        g_mainEngine.set_param(N_OSCX, OSCX_TIMBRE, 20000);   // FM2 timbre = modulation index (0..8 rad)
        g_mainEngine.set_param(N_OSCX, OSCX_MORPH, 12000);    // FM2 morph = freq ratio (0.5..12, stepped)
        g_mainEngine.set_param(N_OSCX, OSCX_LEVEL, kUnity);
    } else if (shape == SHAPE_SUPERSAW) {
        g_mainEngine.set_param(N_OSC, OSC_LEVEL, 0);
        g_mainEngine.set_param(N_OSCX, OSCX_ENGINE, OSCX_SSAW);
        g_mainEngine.set_param(N_OSCX, OSCX_TIMBRE, 22000);   // SSAW timbre = detune spread (up to +-4.5%)
        g_mainEngine.set_param(N_OSCX, OSCX_MORPH, 26000);    // SSAW morph = centre voice -> full unison
        g_mainEngine.set_param(N_OSCX, OSCX_LEVEL, kUnity);
    } else {
        g_mainEngine.set_param(N_OSC, OSC_WAVE, sp.wave);
        g_mainEngine.set_param(N_OSC, OSC_LEVEL, kUnity);
        g_mainEngine.set_param(N_OSCX, OSCX_LEVEL, 0);
    }
}

// Inverse of this file's own hzToPitchUnits()/resoQ conventions, and the two hardcoded
// OSCX_TIMBRE literals audioSetShape() uses for SAW_FM/SUPERSAW above (20000/22000) — so a
// pot-dispatch site's own tracked cutoff/resonance/depth can re-sync to EXACTLY what this
// shape's baseline actually is on a shape change, not an approximation that could still
// jump on the pot's first touch afterward.
void audioGetShapeDefaults(SynthShape shape, float *cutoffHz, float *resonance, float *fmDepth) {
    if (shape >= SHAPE_COUNT) shape = SHAPE_SAW;
    const ShapeParams &sp = kShapeTable[shape];
    if (cutoffHz) *cutoffHz = 440.0f * powf(2.0f, ((float)sp.cutoffSemi - 69.0f) / 12.0f);
    if (resonance) *resonance = 1.0f + ((float)sp.res / 32767.0f) * 3.0f;
    if (fmDepth) *fmDepth = (shape == SHAPE_SUPERSAW) ? (22000.0f / 32767.0f) : (20000.0f / 32767.0f);
}

// ratio is a frequency multiplier (AMY's own convention, kept so main.cpp's existing
// call sites — MODE_SYNTH's joystick-Y bend at +-1 semitone (was +-2, reported as too
// wide), OMNI's chord envelope, I303's slide — don't need to change): 2^(semitones/12).
// OSC_PITCH's param (not a
// modulation cable) is otherwise an unused flat baseline on this graph — the per-note
// pitch itself comes entirely from N_NOTE's own cable into N_OSC's input 0 — so adding
// the bend offset directly onto it live, uniformly across every active voice, needs no
// graph change. This was a no-op stub left over from the Phase 1 skeleton, which read as
// "lost the joystick bending" once the rest of MODE_SYNTH came back to life.
constexpr int32_t kOscCenterPitch = 60 * 256;

void audioSetPitchBend(float ratio) {
    if (!g_mainReady) return;
    float semis = (ratio > 0.0f) ? 12.0f * log2f(ratio) : 0.0f;
    int32_t units = kOscCenterPitch + (int32_t)lroundf(semis * 256.0f);
    g_mainEngine.set_param(N_OSC, OSC_PITCH, units);
    // SAW_FM/SUPERSAW mute N_OSC (OSC_LEVEL=0 in audioSetShape()) and sound through N_OSCX
    // instead — bending only N_OSC's own pitch left those two shapes' bend completely
    // inaudible (reported: "toujours le même problème sur le bending" persisted after the
    // +-1 semitone range fix, because for these two shapes nothing was ever reaching the
    // oscillator actually making sound). OSCX_PITCH uses the identical "baseline the pitch
    // CV is measured around" convention as OSC_PITCH (both default to 60*kSemi in their own
    // ModuleInfo), so the same kOscCenterPitch+bend value applies unchanged.
    g_mainEngine.set_param(N_OSCX, OSCX_PITCH, units);
}

// Render entry point for the HAL audio-out callback (wired in Phase 1d/2's
// engine_hal_sim/engine_hal_esp32/engine_hal_web). Replaces AMY's amy_render_audio() role.

// polyBLEP: a saw / square's step band-limited (the strum's until 2026-12-10, SIREN's since)
namespace {
inline float polyBlep(float t, float dt) {
    if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}
}  // namespace

// ==================== SIREN (MODE_SIREN) ====================
// A dub siren (2026-11-27, the owner: "un SIREN, qui serait comme un drums, mais avec des FX avec delay et reverb [...]
// une siren de dub"), after the DIY / open-source ones' common design (a 555 or a microcontroller oscillator, its pitch
// swept by a slow LFO, a held trigger, a tape / bucket-brigade delay pushed to self-oscillation, a spring reverb), written
// here: kSirenVoices voices (an oscillator, its pitch = base + LFO x depth + a rise while held, a fall over the release,
// a linear attack and an exponential release), then the bus's own feedback delay (half rate, its time slewed: turned
// while it echoes, the echoes bend like a tape's) and a small reverb (Freeverb's comb + all-pass structure, 4 + 2 a
// side). Its own mixer bus (MIX_SIREN), before the master FX like the other voices. The UI posts a voice's parameters
// and its gate (audioSirenSet()); the audio thread picks them up at a block's start.
namespace {
constexpr int kSirenVoices = 4;
constexpr int kSirenCtl = 16;                    // control rate: the pitch / envelope every 16 samples
struct SirenVoice {
    SirenParams next;                            // UI-written
    std::atomic<uint32_t> gen{0};
    std::atomic<bool> gateNext{false}, trigNext{false};
    // audio thread
    uint32_t seenGen = 0;
    SirenParams p{};
    bool gate = false, on = false;
    float phase = 0, inc = 0, incTo = 0, lfoPh = 0, rise = 0, fall = 0, env = 0, envTo = 0, rel = 0;
    float dInc = 0, dEnv = 0;                    // the per-sample ramps to incTo / envTo (no division a sample)
    float shPrev = 0;                            // the LFO's sample & hold (shape 5)
    uint32_t ctl = 0;
};
SirenVoice g_siren[kSirenVoices];
std::atomic<float> g_sirBend{0.0f}, g_sirLfoMul{1.0f};
std::atomic<float> g_sirDlyMs{375.0f}, g_sirFb{0.55f}, g_sirTone{0.45f}, g_sirRvb{0.30f};
// the delay: mono, half rate (22.05 kHz), 1 s; the reverb's lines: int16 (PSRAM, sirenAlloc(), before the arena)
// the lines sized for the highest rate (kMaxSampleRate), used at the run-time rate's lengths (audioRateCoeffs())
constexpr uint32_t kSirDlyMax = kMaxSampleRate / 2;
constexpr int kSirCombMax[4] = {1116, 1188, 1277, 1356}, kSirApMax[4] = {556, 441, 579, 464};   // Freeverb's, at 44.1 kHz
uint32_t kSirDlyLen = kSirDlyMax;
int kSirCombLen[4] = {1116, 1188, 1277, 1356}, kSirApLen[4] = {556, 441, 579, 464};
int16_t *g_sirMem = nullptr;
int16_t *g_sirDly = nullptr, *g_sirComb[4] = {}, *g_sirAp[4] = {};
uint32_t g_sirDlyW = 0, g_sirCombI[4] = {}, g_sirApI[4] = {};
float g_sirCombLp[4] = {}, g_sirDlyLp = 0, g_sirDlySmp = 375.0f * (float)kSampleRate / 2000.0f, g_sirIn2 = 0, g_sirOutA = 0, g_sirOutB = 0;
bool g_sirOdd = false;
uint32_t g_sirTailLeft = 0;                      // samples still rendered after the last voice: the echoes' tail
std::atomic<uint8_t> g_sirSounding{0};           // voices sounding (tests)

inline float sirOsc(uint8_t wave, float t, float dt) {
    switch (wave) {
        case 1: return 4.0f * fabsf(t - 0.5f) - 1.0f;                                     // TRI
        case 2: return (2.0f * t - 1.0f - polyBlep(t, dt)) * 0.8f;                        // SAW (rising)
        case 3: { float t2 = t + 0.5f; if (t2 >= 1.0f) t2 -= 1.0f;                       // SQUARE
                  return ((t < 0.5f ? 1.0f : -1.0f) + polyBlep(t, dt) - polyBlep(t2, dt)) * 0.7f; }
        default: { float y = t < 0.5f ? 2.0f * t : 2.0f * t - 2.0f;                       // SINE (parabolic)
                   float q = 4.0f * y * (1.0f - fabsf(y)); return 0.225f * (q * fabsf(q) - q) + q; }
    }
}
// 2^x without libm (the voices' control step, from the flash: expf / exp2f / cosf cost more than the oscillator), 0.4 cent at most
inline float sirExp2(float x) {
    x = x < -60.0f ? -60.0f : (x > 30.0f ? 30.0f : x);
    const float fl = floorf(x);
    const float f = x - fl;
    const float p = 1.0f + f * (0.6951786f + f * (0.2261557f + f * 0.0782177f));
    union { float f; int32_t i; } u = {p};
    u.i += (int32_t)fl << 23;
    return u.f;
}
inline float sirLfo(SirenVoice &v) {            // 0..1
    const float t = v.lfoPh;
    switch (v.p.lfoShape) {
        case 1: return 1.0f - 2.0f * fabsf(t - 0.5f);                                     // TRI
        case 2: return t < 0.5f ? 0.0f : 1.0f;                                            // SQUARE: two tones
        case 3: return t;                                                                 // RAMP UP: the "whoop"
        case 4: return 1.0f - t;                                                          // RAMP DOWN
        case 5: return v.shPrev;                                                          // S&H: random steps
        default: { const float q = 4.0f * t * (1.0f - t);                                 // SINE: 0.5 - 0.5 cos(2 pi t) = sin(pi t)^2
                   const float sn = 0.225f * (q * q - q) + q; return sn * sn; }             // (parabolic sine, no libm)
    }
}
// One control step of a voice: its pitch (inc) and level targets for the next kSirenCtl samples.
inline void sirControl(SirenVoice &v) {
    const float dt = (float)kSirenCtl / (float)kSampleRate;
    const float lfoHz = v.p.lfoHz * g_sirLfoMul.load(std::memory_order_relaxed);
    v.lfoPh += lfoHz * dt;
    if (v.lfoPh >= 1.0f) { v.lfoPh -= floorf(v.lfoPh); static uint32_t rng = 0x1234567u; rng = rng * 1664525u + 1013904223u; v.shPrev = (float)(rng >> 8) / 16777216.0f; }
    if (v.gate) {
        v.rise = fminf(fmaxf(v.rise + v.p.sweep * dt, -36.0f), 36.0f);
        v.envTo = v.env + (1.0f - v.env) * fminf(1.0f, dt * 1000.0f / fmaxf(v.p.attackMs, 1.0f)) + 1e-6f;
        if (v.envTo > 1.0f) v.envTo = 1.0f;
    } else {
        const float relS = fmaxf(v.p.releaseMs, 5.0f) / 1000.0f;
        v.fall += v.p.drop * dt / relS;                                                   // the drop, over the release
        v.envTo = v.env * sirExp2(-6.6365f * dt / relS);                                 // exp(-4.6 dt / relS)
        if (v.envTo < 0.0005f) { v.envTo = 0.0f; v.on = false; }
    }
    const float semis = v.p.baseNote + sirLfo(v) * v.p.lfoDepth + v.rise - v.fall + g_sirBend.load(std::memory_order_relaxed);
    const float hz = 440.0f * sirExp2((semis - 69.0f) * (1.0f / 12.0f));
    v.incTo = fminf(hz, 15000.0f) / (float)kSampleRate;
    if (v.inc == 0.0f) v.inc = v.incTo;
    constexpr float kInv = 1.0f / (float)kSirenCtl;
    v.dInc = (v.incTo - v.inc) * kInv; v.dEnv = (v.envTo - v.env) * kInv;
}
inline void sirSync() {
    for (SirenVoice &v : g_siren) {
        const uint32_t g = v.gen.load(std::memory_order_acquire);
        if (g != v.seenGen) {
            v.seenGen = g;
            const bool gateOn = v.gateNext.load(std::memory_order_relaxed);
            const bool trig = v.trigNext.exchange(false, std::memory_order_relaxed);
            v.p = v.next;
            if (gateOn && (!v.gate || trig)) {                                             // a new trigger
                if (!v.on) { v.phase = 0; v.inc = 0; v.lfoPh = 0; v.env = 0; }
                v.rise = 0; v.fall = 0; v.on = true; v.ctl = 0;
            }
            v.gate = gateOn;
        }
    }
}
inline float sirClamp(float x) { return x > 0.999f ? 0.999f : (x < -0.999f ? -0.999f : x); }   // (fminf / fmaxf: libm calls here)
// The siren's bus into L / R (q15): the voices, the delay, the reverb. Returns false when silent (nothing written).
// Board (2026-11-27): one siren held 0.26 -> 0.50 of the block budget, four 0.59, the echoes alone 0.50 (it was 0.93 for
// one: a division a sample a voice, fminf / fmaxf, a double, libm in the control step; in IRAM: -0.07 for 3.3 KB, not taken).
std::atomic<uint8_t> g_audioQuality{1};
bool sirenRender(q15 *L, q15 *R, int n) {
    sirSync();
    int sounding = 0;
    for (SirenVoice &v : g_siren) sounding += v.on;
    g_sirSounding.store((uint8_t)sounding, std::memory_order_relaxed);
    if (sounding) g_sirTailLeft = (uint32_t)kSampleRate * 8;                              // the echoes: 8 s at most after
    else if (!g_sirTailLeft) return false;
    else g_sirTailLeft = g_sirTailLeft > (uint32_t)n ? g_sirTailLeft - (uint32_t)n : 0;
    if (!g_sirMem) return false;
    const float lvl = 0.033f * g_masterVolume;  // -12 dB on 2026-11-27 (the owner: "la siren est trop forte"; 0.13 ~ FM1's arpeggio)
    const float dlyTo = fminf(fmaxf(g_sirDlyMs.load(std::memory_order_relaxed), 20.0f), 990.0f) * ((float)kSampleRate / 2000.0f);   // ms -> the half-rate line's samples
    const float fb = g_sirFb.load(std::memory_order_relaxed), tone = g_sirTone.load(std::memory_order_relaxed);
    const bool eco = g_audioQuality.load(std::memory_order_relaxed) == 0;                // ECO: no reverb (its 8 lines a sample)
    const float rvb = eco ? 0.0f : g_sirRvb.load(std::memory_order_relaxed);
    float lpK = 0.08f + 0.85f * tone;                                                     // the feedback path's low-pass
    float cbK = 0.75f;                                                                    // the combs' damping
    if (kSampleRate != 44100) { lpK = srK(lpK); cbK = srK(cbK); }                         // (given at 44.1 kHz: ECO 16 kHz the same in Hz)
    float e2 = 0.0f;                                                                      // (a float: doubles are software here)
    for (int i = 0; i < n; i++) {
        float dry = 0.0f, send = 0.0f;
        for (SirenVoice &v : g_siren) {
            if (!v.on) continue;
            if (v.ctl == 0) { sirControl(v); v.ctl = kSirenCtl; }
            v.inc += v.dInc; v.env += v.dEnv; v.ctl--;
            const float x = sirOsc(v.p.wave, v.phase, v.inc) * v.env * v.p.level;
            v.phase += v.inc; if (v.phase >= 1.0f) v.phase -= 1.0f;
            dry += x; send += x * v.p.send;
        }
        // the delay, every other sample (half rate), its time slewed (tape-like bends when turned)
        g_sirIn2 += send;
        if (g_sirOdd) {
            g_sirDlySmp += (dlyTo - g_sirDlySmp) * 0.0015f;
            float rp = (float)g_sirDlyW - g_sirDlySmp;
            while (rp < 0.0f) rp += (float)kSirDlyLen;
            uint32_t i0 = (uint32_t)rp; if (i0 >= kSirDlyLen) i0 -= kSirDlyLen;
            const uint32_t i1 = i0 + 1 >= kSirDlyLen ? 0 : i0 + 1;
            const float fr = rp - floorf(rp);
            const float y = ((float)g_sirDly[i0] * (1.0f - fr) + (float)g_sirDly[i1] * fr) * (1.0f / 32768.0f);
            g_sirDlyLp += (y - g_sirDlyLp) * lpK;
            float w = g_sirIn2 * 0.5f + g_sirDlyLp * fb;
            w = w / (1.0f + fabsf(w) * 0.6f) * 1.3f;                                       // soft clip: a self-oscillation stays in bounds
            w = sirClamp(w);
            g_sirDly[g_sirDlyW] = (int16_t)(w * 32767.0f);
            if (++g_sirDlyW >= kSirDlyLen) g_sirDlyW = 0;
            g_sirOutA = g_sirOutB; g_sirOutB = y;
            g_sirIn2 = 0.0f;
        }
        const float echo = g_sirOdd ? g_sirOutB : 0.5f * (g_sirOutA + g_sirOutB);
        g_sirOdd = !g_sirOdd;
        // the reverb (Freeverb's structure): the dry and the echoes into 4 combs, then two all-passes a side
        float side[2] = {0.0f, 0.0f};
        if (!eco) {
            const float rin = (dry * 0.5f + echo) * 0.06f;
            float cs = 0.0f;
            for (int c = 0; c < 4; c++) {
                const uint32_t ix = g_sirCombI[c];
                const float o = (float)g_sirComb[c][ix] * (1.0f / 32768.0f);
                g_sirCombLp[c] = o * cbK + g_sirCombLp[c] * (1.0f - cbK);
                const float wv = sirClamp(rin + g_sirCombLp[c] * 0.86f);
                g_sirComb[c][ix] = (int16_t)(wv * 32767.0f);
                g_sirCombI[c] = ix + 1 >= (uint32_t)kSirCombLen[c] ? 0 : ix + 1;
                cs += o;
            }
            side[0] = side[1] = cs;
            for (int a = 0; a < 4; a++) {
                float &s = side[a >> 1];
                const uint32_t ix = g_sirApI[a];
                const float b = (float)g_sirAp[a][ix] * (1.0f / 32768.0f);
                const float o = b - s;
                g_sirAp[a][ix] = (int16_t)(sirClamp(s + b * 0.5f) * 32767.0f);
                g_sirApI[a] = ix + 1 >= (uint32_t)kSirApLen[a] ? 0 : ix + 1;
                s = o;
            }
        }
        const float mono = dry + echo;
        float l = (mono + side[0] * rvb * 3.0f) * lvl, r = (mono + side[1] * rvb * 3.0f) * lvl;
        e2 += l * l;
        l = l > 1.0f ? 1.0f : (l < -1.0f ? -1.0f : l); r = r > 1.0f ? 1.0f : (r < -1.0f ? -1.0f : r);
        L[i] = (q15)(l * 32767.0f); R[i] = (q15)(r * 32767.0f);
    }
    if (!sounding && e2 < 1e-9f * (float)n) g_sirTailLeft = 0;                                    // the tail has died out
    return true;
}
}  // namespace

void sirenAlloc() {   // audioInit(), before the arena: the delay line and the reverb's
    size_t n = kSirDlyMax;
    for (int c = 0; c < 4; c++) n += (size_t)kSirCombMax[c] + (size_t)kSirApMax[c];
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    int16_t *m = (int16_t *)heap_caps_malloc(n * 2, MALLOC_CAP_SPIRAM);
#else
    int16_t *m = (int16_t *)malloc(n * 2);
#endif
    if (!m) { Serial.println("siren: no memory for its delay"); return; }
    memset(m, 0, n * 2);
    int16_t *q = m;
    g_sirDly = q; q += kSirDlyMax;
    for (int c = 0; c < 4; c++) { g_sirComb[c] = q; q += kSirCombMax[c]; }
    for (int a = 0; a < 4; a++) { g_sirAp[a] = q; q += kSirApMax[a]; }
    g_sirMem = m;
    Serial.printf("siren: %u KB for its delay and reverb\n", (unsigned)(n * 2 / 1024));
}
void audioSirenSet(uint8_t voice, const SirenParams &p, bool gate, bool trigger) {
    if (voice >= kSirenVoices) return;
    SirenVoice &v = g_siren[voice];
    v.next = p;
    v.gateNext.store(gate, std::memory_order_relaxed);
    if (trigger) v.trigNext.store(true, std::memory_order_relaxed);
    v.gen.fetch_add(1, std::memory_order_release);
}
void audioSirenJoy(float bendSemis, float lfoMul) {
    g_sirBend.store(bendSemis, std::memory_order_relaxed);
    g_sirLfoMul.store(lfoMul, std::memory_order_relaxed);
}
void audioSirenFx(float delayMs, float feedback, float tone, float reverb) {
    g_sirDlyMs.store(delayMs, std::memory_order_relaxed);
    g_sirFb.store(feedback, std::memory_order_relaxed);
    g_sirTone.store(tone, std::memory_order_relaxed);
    g_sirRvb.store(reverb, std::memory_order_relaxed);
}
void audioSetQuality(uint8_t q) { g_audioQuality.store(q > 2 ? 2 : q, std::memory_order_relaxed); metalSetVoices(q == 0 ? 3 : q == 1 ? 4 : 6); metalSetHalfRate(q == 0); }
int audioSirenSounding() { return g_sirSounding.load(std::memory_order_relaxed); }

// ==================== METAL (MODE_METAL) ====================
// SOPHIE's voices (src/metal_sophie.inc, MIT), on the DRUMS bus.
constexpr float kMetalLevel = 1.8f;   // its kick ~ DRUMS's (2026-12-01: 1.0 was 6 dB under)
#include "metal_sophie.inc"
// ==================== MACHINE (MODE_MACHINE) ====================
constexpr float kMachineLevel = 1.0f;
#include "machine_dsp.inc"
#include "acoustic_dsp.inc"   // DRUMS2's realistic drums (2026-12-22)
#include "serum_dsp.inc"      // SERUM's FM / wavetable synth (2026-12-22)
#include "onde_dsp.inc"       // ONDE's folded shapes (2026-12-31; after SERUM: its tables, its maths)
static uint32_t g_seCyc = 0, g_seCalls = 0;
static uint32_t g_acCyc = 0, g_acCalls = 0;
int audioAcouCostUs() { const uint32_t c = g_acCalls ? g_acCalls : 1; const int us = (int)(g_acCyc / 240u / c); g_acCyc = 0; g_acCalls = 0; return us; }   // (ACOUSTIC's, the bridge's accost; the board only)
int audioSerumCostUs() { const uint32_t c = g_seCalls ? g_seCalls : 1; const int us = (int)(g_seCyc / 240u / c); g_seCyc = 0; g_seCalls = 0; return us; }   // (us a block since the last call; the board only)

// ==================== FELUCCA / BAUD (MODE_FELUCA, "FM1") ====================
// The Felucca-Engines and the VA engine (felucca_host.c), voices of their own like the strum's, mixed in
// audioEngineRenderBlock() before the master FX. The host runs on the audio thread only: the UI's requests go through
// a small queue (single consumer; producers serialized by a mutex: loop() and audioHandlerTask both call here), applied
// at the start of a block. Rendered only while one of the two modes is open.
namespace {
enum FeOp : uint8_t { FEOP_LOAD, FEOP_ON, FEOP_OFF, FEOP_ALLOFF, FEOP_KNOB };
struct FeCmd { uint8_t op, a, b, part; int16_t c; };   // part: 0 FM1, 1 FM2 (fe_part()); 6 bytes
constexpr uint32_t kFeQueue = 64;
FeCmd g_feQ[kFeQueue];
std::atomic<uint32_t> g_feHead{0}, g_feTail{0};
std::mutex g_feMux;
std::atomic<bool> g_feOpen{false};          // a FELUCA / BAUD mode is open: the host renders
std::atomic<int> g_feEngine[FE_PARTS] = {};        // each part's engine loaded (UI side), for the gain
std::atomic<float> g_feInstGain[FE_PARTS] = {1.0f, 1.0f};   // its level make-up (fe_inst_gain())
int g_feKnobUi[FE_PARTS][4] = {};           // the knobs as the UI set them (audioFeKnobValue())
std::atomic<int32_t> g_feJoyBend[FE_PARTS] = {}, g_feJoyCut[FE_PARTS] = {};   // audioFeJoy(), applied by the audio thread
bool g_feInit = false;                      // set by audioInit() (fe_init() before the audio starts)
// One Felucca voice peaks near VOICE_FS (24000) at full amplitude, the VA's presets carry their own Level (often
// -10..-20 dB): each its make-up, then the VOL pot as the other engines (g_masterVolume ~0.7 at the default).
// The owner, 2026-11-13: "FM1 est 12 dB trop fort" (tools/fm1_levels.py had brought every instrument to ~3000 RMS,
// SYNTH's shapes sat at 450-1550): both make-ups x 1/4, -12 dB; the per-instrument table (fm1_gain.inc) is relative.
constexpr float kFm1Level = 0.25f;
constexpr float kFeGain = 0.5f * kFm1Level, kBaudGain = 2.8f * kFm1Level;
constexpr float kFeRackLevel = 3.6f;   // RACK's F1 into its graph (then its Lvl 0.8, RACK's gain, the master volume): FM1's own level (sim, 2026-12-11)
bool fePush(FeCmd c) {
    std::lock_guard<std::mutex> lk(g_feMux);
    const uint32_t h = g_feHead.load(std::memory_order_relaxed), t = g_feTail.load(std::memory_order_acquire);
    if (h - t >= kFeQueue) { g_cmdDrops.fetch_add(1, std::memory_order_relaxed); return false; }    // full: dropped (64 deep: a chord and a few knob moves per block at most)
    g_feQ[h % kFeQueue] = c;
    g_feHead.store(h + 1, std::memory_order_release);
    return true;
}
// The host of the rate (g_feEco: src/felucca_host_eco.c), made at its first use; the last instrument loaded on each part and the
// knobs turned since, so that a change of rate loads them again in the other host (feRateSwitch())
bool g_feInit44 = false, g_feInitEco = false;
uint8_t g_feLastInst[FE_PARTS] = {}, g_feLastHold[FE_PARTS] = {};
bool g_feLastHas[FE_PARTS] = {};
int16_t g_feLastKnob[FE_PARTS][4] = {};
uint8_t g_feLastKnobSet[FE_PARTS] = {};
void feHostInit() {   // audioInit(), before the audio starts
    if (g_feEco) { if (!g_feInitEco) { feeco_init(); g_feInitEco = true; } }
    else if (!g_feInit44) { fe_init(); g_feInit44 = true; }
    g_feInit = true;
}
void feRateSwitch(bool toEco) {   // the audio stopped (audioSetSampleRate())
    for (int pt = 0; pt < FE_PARTS; pt++) { fe_part(pt); fe_all_off(); }
    g_feEco = toEco;
    feHostInit();
    for (int pt = 0; pt < FE_PARTS; pt++) {
        fe_part(pt);
        if (!g_feLastHas[pt]) continue;
        fe_load_inst_hold(g_feLastInst[pt], g_feLastHold[pt]);
        for (int k = 0; k < 4; k++) if (g_feLastKnobSet[pt] & (1u << k)) fe_knob_set(k, g_feLastKnob[pt][k]);
    }
    fe_part(0);
}
void feService() {                          // audio thread
    if (!g_feInit) return;
    uint32_t t = g_feTail.load(std::memory_order_relaxed);
    const uint32_t h = g_feHead.load(std::memory_order_acquire);
    for (; t != h; t++) {
        const FeCmd &c = g_feQ[t % kFeQueue];
        fe_part(c.part);
        switch (c.op) {
            case FEOP_LOAD:   fe_load_inst_hold(c.a, c.b);
                              if (c.part < FE_PARTS) { g_feLastInst[c.part] = c.a; g_feLastHold[c.part] = c.b; g_feLastHas[c.part] = true; g_feLastKnobSet[c.part] = 0; }
                              break;
            case FEOP_ON:     fe_note_on(c.a, c.b); break;
            case FEOP_OFF:    fe_note_off(c.a); break;
            case FEOP_ALLOFF: fe_all_off(); break;
            case FEOP_KNOB:   fe_knob_set(c.a, c.c);
                              if (c.part < FE_PARTS && c.a < 4) { g_feLastKnob[c.part][c.a] = c.c; g_feLastKnobSet[c.part] |= (uint8_t)(1u << c.a); }
                              break;
        }
    }
    g_feTail.store(t, std::memory_order_release);
}
}  // namespace

// ==================== DX7 (FM2's sound since 2026-12-11) ====================
// The owner: "remplacer FM2 par le mode DX7, qui serait très similaire à FM1, mais avec les instruments de DX7". FM2 keeps its
// mode, patterns, track and bus (MIX_FM2); its part (kFeDxPart) plays the RACK's DX7 voice (T_DX7, the 128 factory patches of
// ritual/core/dx7_factory.c) on a small engine of its own: NOTE -> DX7 -> VOICE OUT, rendered only while it sounds.
// K1-K4: ALGO (1..32), FDBK (0..99), BRIL (the modulators' levels -30..+30, the carriers kept: dx7_carrier_mask()),
// REL (the release's times x 10..400 %); the patch is converted again and posted whole (set_blob) at each change.
namespace {
constexpr int kFeDxPart = 1;             // FM2's part: the DX7 engine, not Felucca's part 1
enum DxNode : int { DXN_NOTE = 1, DXN_DX7, DXN_VOUT, DXN_BUS, DXN_MASTER };
constexpr int kDxVoices = 6;              // RACK's FM cap (a voice ~0.1 of the block on the board)
constexpr float kDxLevel = 0.6f;          // after VO 0.5: an E.PIANO note ~ FM1's ACID (rms ~1370 vs 1550, sim, 2026-12-11)
RoleEngine g_dxRole;
#define g_dxEngine (*g_dxRole.ptr)
std::mutex g_dxCtl;                       // loop() and the keys' task both post (the engine's queue has one producer)
std::atomic<int> g_dxHeld{0};
std::atomic<uint32_t> g_dxUntilMs{0};
int g_dxInst = 0, g_dxKnob[4] = {1, 0, 0, 100};
int g_dxPlay[4] = {1, 0, 0, 100}; bool g_dxPlayOn = false;   // RAND's values played instead of the knobs' (audioFeKnobsPlay())
int32_t g_dxTune = 0;
uint32_t g_dxRelMs = 500;
constexpr int kDxKnobMin[4] = {1, 0, -30, 10}, kDxKnobMax[4] = {32, 99, 30, 400};
const char *const kDxKnobName[4] = {"ALGO", "FDBK", "BRIL", "REL"};

bool buildDxGraph(GraphDesc &g, const Registry &reg);
}  // namespace
bool dxEngineInit() { return initRoleEngine(g_dxRole, 0, kDxVoices, buildDxGraph, register_dx7_module); }   // audioInit(), the arena held
namespace {
bool buildDxGraph(GraphDesc &g, const Registry &reg) {
    NodeDesc *n;
    if (!g.add_node(reg, DXN_NOTE, T_NOTE_IN)) return false;
    if (!(n = g.add_node(reg, DXN_DX7, T_DX7))) return false;
    n->param[DX7_GAIN] = 8192;
    if (!(n = g.add_node(reg, DXN_VOUT, T_VOICE_OUT))) return false;
    n->param[VO_LEVEL] = 16384;
    n->param[VO_TAIL_MS] = 4000;
    if (!g.add_node(reg, DXN_BUS, T_BUS_IN)) return false;
    if (!g.add_node(reg, DXN_MASTER, T_MASTER_OUT)) return false;
    bool ok = true;
    ok &= g.connect(DXN_NOTE, 0, DXN_DX7, Dst::In, 0);
    ok &= g.connect(DXN_NOTE, 1, DXN_DX7, Dst::In, 1);
    ok &= g.connect(DXN_DX7, 0, DXN_VOUT, Dst::In, 0);
    ok &= g.connect(DXN_BUS, 0, DXN_MASTER, Dst::In, 0);
    ok &= g.connect(DXN_BUS, 1, DXN_MASTER, Dst::In, 1);
    return ok;
}
// g_dxCtl held.
void dxSendPatch() {
    if (!g_dxRole.ready) return;
    const int pi = g_dxInst & 127;
    dx7_patch_t p = dx7_factory[pi];
    const int* K = g_dxPlayOn ? g_dxPlay : g_dxKnob;   // (RAND: its values for this note)
    p.algorithm = (uint8_t)K[0];
    p.feedback = K[1] / 99.0f;
    const int car = dx7_carrier_mask(p.algorithm);
    const float rel = K[3] / 100.0f;
    for (int k = 0; k < DX7_OPS; k++) {
        if (!(car & (1 << k))) { int l = (int)p.op[k].level + K[2]; p.op[k].level = (uint8_t)(l < 0 ? 0 : l > 99 ? 99 : l); }
        p.op[k].eg_t[3] = (uint32_t)lroundf(p.op[k].eg_t[3] * rel);
    }
    p.rel_ms = (uint32_t)lroundf(p.rel_ms * rel);
    const Dx7Patch d = dx7_convert(p);
    g_dxRelMs = d.release_ms;
    g_dxEngine.set_blob(DXN_DX7, &d, sizeof d);
    g_dxEngine.set_param(DXN_DX7, DX7_GAIN, (int32_t)lroundf(fm_patch_gain[pi] * 8192.0f));
    g_dxEngine.set_param(DXN_DX7, DX7_TUNE, g_dxTune);
}
void dxLoad(int inst) {
    std::lock_guard<std::mutex> lk(g_dxCtl);
    g_dxInst = inst < 0 ? 0 : inst & 127;
    const dx7_patch_t &f = dx7_factory[g_dxInst];
    g_dxKnob[0] = f.algorithm < 1 ? 1 : f.algorithm > 32 ? 32 : f.algorithm;
    g_dxKnob[1] = (int)lroundf(f.feedback * 99.0f);
    g_dxKnob[2] = 0;
    g_dxKnob[3] = 100;
    g_dxPlayOn = false;
    dxSendPatch();
}
void dxKnob(int k, int v) {
    if (k < 0 || k > 3) return;
    std::lock_guard<std::mutex> lk(g_dxCtl);
    v = v < kDxKnobMin[k] ? kDxKnobMin[k] : v > kDxKnobMax[k] ? kDxKnobMax[k] : v;
    if (v == g_dxKnob[k] && !g_dxPlayOn) return;
    g_dxKnob[k] = v; g_dxPlayOn = false;   // (a knob turned: the knobs' values again)
    dxSendPatch();
}
void dxNoteOn(uint8_t note, int vel) {
    if (!g_dxRole.ready) return;
    std::lock_guard<std::mutex> lk(g_dxCtl);
    g_dxHeld++;
    g_dxEngine.note_on(note, vel);
}
void dxNoteOff(uint8_t note) {
    if (!g_dxRole.ready) return;
    std::lock_guard<std::mutex> lk(g_dxCtl);
    g_dxEngine.note_off(note);
    if (g_dxHeld > 0) g_dxHeld--;
    const uint32_t until = millis() + g_dxRelMs + 600;
    if ((int32_t)(until - g_dxUntilMs.load()) > 0) g_dxUntilMs.store(until);
}
void dxAllOff() {
    if (!g_dxRole.ready) return;
    std::lock_guard<std::mutex> lk(g_dxCtl);
    g_dxEngine.all_notes_off();
    g_dxHeld = 0;
    g_dxUntilMs.store(millis() + 300);
}
void dxJoy(float x) {   // X bends +-1 semitone (posted only when it moves; +-2 until 2026-12-18)
    if (!g_dxRole.ready) return;
    const int32_t t = (int32_t)lroundf(x * 256.0f);
    std::lock_guard<std::mutex> lk(g_dxCtl);
    if (t == g_dxTune) return;
    g_dxTune = t;
    g_dxEngine.set_param(DXN_DX7, DX7_TUNE, t);
}
}  // namespace
int  audioDxCount() { return DX7_FACTORY_COUNT; }
const char *audioDxName(int i) { return dx7_factory[i & 127].name; }
int  audioDxAlgo(int i) { return dx7_factory[i & 127].algorithm; }
const char *audioDxKnobLabel(int k) { return k >= 0 && k < 4 ? kDxKnobName[k] : ""; }
// the DX7's most voices (0: all kDxVoices), a new note stealing past it (GENE: its chords and melody, the releases no longer piling up)
std::atomic<int> g_dxCapUser{kDxVoices};   // audioDxVoiceMax()'s; the governor goes under it, never over (feVoiceGovern())
void audioDxVoiceMax(int n) {
    if (!g_dxRole.ready) return;
    std::lock_guard<std::mutex> lk(g_dxCtl);
    n = n <= 0 || n > kDxVoices ? kDxVoices : n;
    g_dxCapUser.store(n, std::memory_order_relaxed);
    g_dxEngine.set_voice_mode(VoiceMode::Poly, false, 0, n);
}
int audioDxVoicesActive() { return g_dxRole.ready ? g_dxEngine.active_voices() : 0; }
int audioDxVoiceCap() { return g_dxRole.ready ? g_dxEngine.audio_voice_cap() : 0; }
void audioDxKnobRange(int k, int *mn, int *mx) { if (k < 0 || k > 3) k = 0; *mn = kDxKnobMin[k]; *mx = kDxKnobMax[k]; }
int  audioDxFind(const char *name) {
    for (int i = 0; i < DX7_FACTORY_COUNT; i++) if (!strncasecmp(dx7_factory[i].name, name, strlen(name))) return i;
    return 0;
}

void audioFeOpen(bool open) {
    if (!open) { for (int p = 0; p < FE_PARTS; p++) fePush({FEOP_ALLOFF, 0, 0, (uint8_t)p, 0}); dxAllOff(); }
    g_feOpen.store(open, std::memory_order_release);
}
// part 2 = RACK's F1 module (2026-12-11): the host's part 1, free since FM2 plays the DX7 (kFeDxPart)
constexpr int kFeRackPart = 2;
static inline uint8_t fePart(int part) { return (uint8_t)(part == kFeRackPart ? 1 : part > 0 && part < FE_PARTS ? part : 0); }
// What each part (FM1, DX7, RACK's) was last asked to load: a mode entered again keeps the instrument as its knobs left it (2026-12-31, the
// owner: "dans le mode piste, quand je re-rentre dans un mode, ça modifie potentiellement ses paramètres, par exemple FM avec K1-4")
static int s_feAsked[3] = {-1, -1, -1};
bool audioFeLoadedIs(int inst, bool hold, int part) { return part >= 0 && part < 3 && s_feAsked[part] == (inst | (hold ? 0x10000 : 0)); }
void audioFeLoad(int inst, bool hold, int part) {
    if (part >= 0 && part < 3) s_feAsked[part] = inst | (hold ? 0x10000 : 0);
    if (part == kFeDxPart) { dxLoad(inst); return; }
    const uint8_t pt = fePart(part);
    g_feEngine[pt].store(fe_inst_engine(inst), std::memory_order_relaxed);
    g_feInstGain[pt].store(fe_inst_gain(inst), std::memory_order_relaxed);
    for (int k = 0; k < 4; k++) g_feKnobUi[pt][k] = fe_inst_knob(inst, k);
    fePush({FEOP_LOAD, (uint8_t)inst, (uint8_t)(hold ? 1 : 0), pt, 0});
}
void audioFeNoteOn(uint8_t note, float vel, int part) {
    int v = (int)lroundf(vel * 127.0f);
    if (part == kFeDxPart) { dxNoteOn(note, v < 1 ? 1 : v > 127 ? 127 : v); return; }
    fePush({FEOP_ON, note, (uint8_t)(v < 1 ? 1 : v > 127 ? 127 : v), fePart(part), 0});
}
void audioFeNoteOff(uint8_t note, int part) { if (part == kFeDxPart) { dxNoteOff(note); return; } fePush({FEOP_OFF, note, 0, fePart(part), 0}); }
void audioFeAllOff(int part) {   // part -1: both
    if (part < 0 || part == kFeDxPart) dxAllOff();
    for (int p = 0; p < FE_PARTS; p++) if (part < 0 || p == fePart(part)) fePush({FEOP_ALLOFF, 0, 0, (uint8_t)p, 0});
}
// The knobs as the UI last set them: the loaded instrument's own values from audioFeLoad() on, then each audioFeKnob().
// Reading the host instead gave the previous instrument's values until the audio thread applied the load, so the
// first turn after a change jumped (the owner, 2026-11-13: "je veux que les potards règlent les valeurs de manière
// relative, pas absolue, sinon ça effectue des sauts").
void audioFeKnob(int k, int value, int part) {
    if (part == kFeDxPart) { dxKnob(k, value); return; }
    const uint8_t pt = fePart(part);
    if (k >= 0 && k < 4) g_feKnobUi[pt][k] = value;
    fePush({FEOP_KNOB, (uint8_t)k, 0, pt, (int16_t)value});
}
// RAND (main.cpp's FX library, 2026-12-19): the part plays these K1-K4 values (each in its knob's range) instead of the knobs', the
// knobs' values kept (audioFeKnobValue() unchanged); on false: the knobs' values again.
void audioFeKnobsPlay(const int v[4], bool on, int part) {
    if (part == kFeDxPart) {
        std::lock_guard<std::mutex> lk(g_dxCtl);
        if (!on && !g_dxPlayOn) return;
        for (int k = 0; k < 4 && on; k++) g_dxPlay[k] = v[k] < kDxKnobMin[k] ? kDxKnobMin[k] : v[k] > kDxKnobMax[k] ? kDxKnobMax[k] : v[k];
        g_dxPlayOn = on;
        dxSendPatch();
        return;
    }
    const uint8_t pt = fePart(part);
    for (int k = 0; k < 4; k++) fePush({FEOP_KNOB, (uint8_t)k, 0, pt, (int16_t)(on ? v[k] : g_feKnobUi[pt][k])});
}
int  audioFeKnobValue(int k, int part) {
    if (part == kFeDxPart) return k >= 0 && k < 4 ? g_dxKnob[k] : 0;
    return k >= 0 && k < 4 ? g_feKnobUi[fePart(part)][k] : 0;
}
// The joystick alone in FM1 (SAMPLER_PLAN.md step 1): X bends +-2 semitones, Y up opens the filter, down closes it
// (+-40 knob steps; the engines that have no filter ignore it). A dead zone keeps a resting stick at 0.
void audioFeJoy(float x, float y, int part) {
    auto dz = [](float v) { return fabsf(v) < 0.08f ? 0.0f : (v > 0 ? v - 0.08f : v + 0.08f) / 0.92f; };
    if (part == kFeDxPart) { dxJoy(dz(x)); return; }
    const uint8_t pt = fePart(part);   // (the host's part is the audio thread's: applied there, before the render)
    g_feJoyBend[pt].store((int32_t)lroundf(dz(x) * 16.0f), std::memory_order_relaxed);   // (16 = a semitone: +-1, the owner 2026-12-18 "un demi ton, pas un ton entier")
    g_feJoyCut[pt].store((int32_t)lroundf(-dz(y) * 40.0f * 256.0f), std::memory_order_relaxed);
}

// ==================== RACK (MODE_RACK) ====================
// The RitualMachine's module rack (ritual/, proposition 18): rack_t is pure data that main.cpp edits with
// ritual/core/rack.h; rack_graph_build() compiles it into a GraphDesc for a fifth Engine instance, played
// from the keyboard. Same rebuild rules as the friend's engine_synth.cpp: a changed structure or voice
// count reloads the graph (Engine::load swaps it at the next block), otherwise only the moved values are
// posted (set_param / set_edge_depth / set_blob).
// Created on the first entry into the mode, never before (its heap and graphs are all PSRAM).
// No sample bank: the rack's sampler module (SM) is not offered in MODE_RACK.
namespace {
struct RackState {
    rack_t rack;
    synth_params_t params;
    RackGraph cur, last;
    ConvBlob convBlobs[(kConvMaxTaps + kConvChunk - 1) / kConvChunk];   // rackSendConv()'s scratch (~2.3 KB, not internal RAM)
    int16_t convTaps[kConvMaxTaps];
    rack_t empty;                             // rackFlush()'s silent rack (here, not on a caller's stack)
    bool haveLast = false;
    int lastVoices = 0;
};
// Measured: an empty rack 3 KB, an OSC ~6 KB (+2.3 KB per voice), a delay in row M 177 KB (one 1 s line
// per channel), a reverb 97 KB; a reload needs room for new instances next to the old ones. All of it from the
// shared arena (g_arena): the engine is created at boot, what one rack takes the other parts can use when it's
// smaller (it had its own heap, sized at the first entry from what was left: on the board that found nothing).
constexpr uint32_t kRackTailMs = 4000;        // after the last note-off: release + the delay / reverb of row M
// ...and past it, as long as the rack still sounds: a delay with a long feedback (1 s, 85 %) rings well past 4 s and
// stopping the render there cut its echoes dead and froze them in the line, to come back at the next note (the
// owner, 2026-11-16: "le delay dans rack ... s'arrete brusquement"). The render stops once the output stayed under
// kRackQuiet for kRackQuietMs (more than the longest delay time, the gap between two echoes), kRackTailMaxMs at most.
constexpr int      kRackQuiet = 8;            // peak, raw engine output (q15): ~-72 dBFS
constexpr uint32_t kRackQuietMs = 1300;       // > the delay line's 1 s
// No limit any more (2026-12-15, the owner: "au bout d'un moment, le mode rack s'interrompt"): a Delay's Fb at 1..1.5 keeps a loop
// going on purpose, and the 60 s cap cut it dead (its line frozen until the next note). RACK renders as long as it is audible.
constexpr uint32_t kRackTailMaxMs = 0xFFFFFFFFu;
std::atomic<uint32_t> g_rackLoudMs{0};        // last block whose peak passed kRackQuiet (audio thread)
std::atomic<uint32_t> g_rackOffMs{0};         // last note-off that left no key held
// The demo rack at full cfg.volume measured 9435 RMS for one note (SYNTH's shapes: 450-1550, tests 02/16):
// scaled to the same range at the VOL pot's default (0.7), following it like the other engines.
// The owner, 2026-11-13: "pour RACK, c'est 8 dB trop fort": 0.23 x 10^(-8/20); then 2026-11-26 his MASTER's RACK track
// had gone to +12 dB, its maximum ("règle le rack à 0 dB par défaut"): +12 dB here, 0.23 x 10^(+4/20), and a saved
// mixer of the previous version gets its RACK gain 12 dB lower (main.cpp's mixLoad()).
constexpr float kRackGain = 0.23f * 1.585f;
// The synth types (proposition 08) next to the demo rack's level, measured 2026-11-24 in the simulator (test 63): one note of
// FM patch 1 190 RMS, a 4-note Strings chord 211, against the modular rack's one note 685: +10.6 dB / +10.2 dB.
constexpr float kRackTypeGain[SYNTH_TYPE_COUNT] = {1.0f, 3.4f, 3.25f};
std::atomic<float> g_rackTypeGain{1.0f};      // the loaded graph's type (set after its load, read by the audio thread)
RackState *g_rk = nullptr;
Engine *g_rackEng = nullptr;
// The machine clock's tempo sent to RACK's engine (2026-12-11, the owner: "Glitch [...] ne marche pas correctement": it was never sent,
// the engine stayed at 120 BPM, Glitch's Div and the synced modulators off the device's tempo); 0 = to send (after a load, a rate change)
static int g_rackTrBpm = 0;
std::mutex g_rackCtl;                         // the engine has one control thread; loop() and audioHandlerTask both post
std::atomic<bool> g_rackReady{false};
std::atomic<int> g_rackHeld{0};
// RACK's IN (the audio input as a source, 2026-12-15): set by audioRackApply(); the rack then renders all the time, the input is pushed to
// its ring (grv_input_in.h), and main.cpp's rackInputPoll() sets the codec's input / PGA from In / Gain
}  // namespace (these three are read by main.cpp)
std::atomic<bool> g_rackInput{false};
// The GrvEP modes placed in the rack (2026-12-19, src/grv_mode_in.h): the buses taken out of the master mix into the rack's graph (bit 0 FM1,
// 1 DX7, 2 DRUMS, 3 SIREN; set by audioRackApply(), the rack then rendered all the time)
std::atomic<uint8_t> g_rackRoute{0};
uint8_t audioRackRoute() { return g_rackRoute.load(std::memory_order_relaxed); }
std::atomic<int> g_rackInSel{1}, g_rackInGain{12};
namespace {
std::atomic<uint32_t> g_rackUntilMs{0};
bool g_rackDirty = false;                     // a reload was refused (the previous one not swapped in yet): retried by audioRackTick()
bool g_rackFlushed = false;
std::atomic<bool> g_rackF1{false};                     // a F1 module in the rack: its notes go to the host's part 1 too
int g_rkF1Inst = -1, g_rkF1Knob[4] = {};
std::atomic<bool> g_rackFull{false};                   // the sounding graph was replaced by an empty one to make room (rackLoad())

bool rackSameStructure(const GraphDesc &a, const GraphDesc &b) {
    if (a.n_nodes != b.n_nodes || a.n_edges != b.n_edges) return false;
    for (int i = 0; i < a.n_nodes; i++) if (a.node[i].id != b.node[i].id || a.node[i].type != b.node[i].type) return false;
    for (int i = 0; i < a.n_edges; i++) {
        const EdgeDesc &x = a.edge[i], &y = b.edge[i];
        if (x.src_id != y.src_id || x.src_port != y.src_port || x.dst_id != y.dst_id || x.dst_port != y.dst_port ||
            x.dst_kind != y.dst_kind || x.delayed != y.delayed) return false;
    }
    return true;
}

void rackSendConv(const RackGraph &r, int k) {
    ConvBlob *b = g_rk->convBlobs;
    int16_t *taps = g_rk->convTaps;
    const int len = r.conv_len[k] < 16 ? 16 : (r.conv_len[k] > kConvMaxTaps ? kConvMaxTaps : r.conv_len[k]);
    conv_builtin_ir(r.conv_ir[k], len, taps);
    const int n = conv_blobs(taps, len, b);
    for (int i = 0; i < n; i++) g_rackEng->set_blob(r.conv_node[k], &b[i], sizeof(ConvBlob));
}

void rackSendVoiceMode() {
    const rack_t &r = g_rk->rack;
    const bool mono = synth_config_is_mono(&r.cfg);
    g_rackEng->set_voice_mode(mono ? VoiceMode::Mono : VoiceMode::Poly, mono && r.cfg.legato, synth_config_glide_ms(&r.cfg));
}

// Lock held. Loads g_rk->cur. True when loaded or deferred to audioRackTick() (the previous load not swapped in
// yet, or the old graph flushed to make room); a deferred load that then fails raises g_rackFull.
bool rackLoad() {
    if (g_rackEng->switching()) { g_rackDirty = true; return true; }
    const int nv = synth_config_voices(&g_rk->rack.cfg);
    std::unique_lock<ArenaLock> al(g_arenaMtx);
    Err e = g_rackEng->load(g_rk->cur.g, nv);
    if (e == Err::NoMem) {   // the tracks' cache gives its place first
        al.unlock();
        const bool more = audioFrzGiveBack();
        al.lock();
        if (more) e = g_rackEng->load(g_rk->cur.g, nv);
    }
    if (e == Err::NoMem && !g_rackFlushed) {
        // A load builds the new instances next to the sounding ones: a big rack replaced by another one may not fit
        // twice. Swap in an empty rack first (a short silence); audioRackTick() frees the old graph and loads again.
        rack_clear(&g_rk->empty);
        g_rk->empty.cfg = g_rk->rack.cfg;
        if (rack_graph_build(g_rk->empty, g_rk->params, g_rackEng->registry(), g_rk->last) &&
            g_rackEng->load(g_rk->last.g, nv) == Err::Ok) {
            Serial.printf("rack: no room for the new graph next to the old one (arena largest free %u): emptied first\n",
                          (unsigned)g_arena.largest_free());
            g_rk->haveLast = false;
            g_rackFlushed = g_rackDirty = true;
            return true;
        }
    }
    if (e != Err::Ok) { Serial.printf("rack: load failed (%s, arena %u/%u, largest free %u)\n", err_name(e), (unsigned)g_arena.used(),
                                      (unsigned)g_arena.capacity(), (unsigned)g_arena.largest_free());
                        if (g_rackFlushed) g_rackFull = true;   // deferred: the UI hears of it through audioRackTakeFull()
                        g_rackFlushed = g_rackDirty = false;
                        return false; }
    al.unlock();
    g_rackFlushed = false;
    g_rackTrBpm = 0;   // (the tempo again)
    g_rackTypeGain.store(kRackTypeGain[g_rk->rack.cfg.type < SYNTH_TYPE_COUNT ? g_rk->rack.cfg.type : 0], std::memory_order_relaxed);
    rackSendVoiceMode();
    const RackGraph &c = g_rk->cur;
    if (c.fm) g_rackEng->set_blob(c.dx7_node, &c.fm_patch, sizeof c.fm_patch);
    for (int k = 0; k < c.dx_count; k++) g_rackEng->set_blob(c.dx_node[k], &c.dx_patch[k], sizeof(Dx7Patch));   // (DX modules, 2026-12-11)
    for (int i = 0; i < c.ms_count; i++) g_rackEng->set_blob(c.ms_node[i], &c.ms_blob[i], sizeof(MotionBlob));
    for (int k = 0; k < c.conv_count; k++) rackSendConv(c, k);
    g_rk->last = g_rk->cur;
    g_rk->haveLast = true;
    g_rk->lastVoices = nv;
    g_rackDirty = false;
    return true;
}

// Lock held. Posts what moved since the last graph; false = needs a reload.
bool rackUpdateInPlace() {
    RackGraph &c = g_rk->cur, &o = g_rk->last;
    if (!g_rk->haveLast || synth_config_voices(&g_rk->rack.cfg) != g_rk->lastVoices) return false;
    if (!rackSameStructure(o.g, c.g) || o.fm != c.fm) return false;
    for (int k = 0; k < c.g.n_edges; k++)
        if (c.g.edge[k].depth != o.g.edge[k].depth && !g_rackEng->set_edge_depth(k, c.g.edge[k].depth)) return false;
    for (int i = 0; i < c.g.n_nodes; i++)
        for (int p = 0; p < kMaxParams; p++)
            if (c.g.node[i].param[p] != o.g.node[i].param[p] && !g_rackEng->set_param(c.g.node[i].id, p, c.g.node[i].param[p])) return false;
    if (c.fm && memcmp(&c.fm_patch, &o.fm_patch, sizeof(Dx7Patch)) != 0) g_rackEng->set_blob(c.dx7_node, &c.fm_patch, sizeof c.fm_patch);
    if (c.dx_count != o.dx_count) return false;
    for (int k = 0; k < c.dx_count; k++)
        if (memcmp(&c.dx_patch[k], &o.dx_patch[k], sizeof(Dx7Patch)) != 0) g_rackEng->set_blob(c.dx_node[k], &c.dx_patch[k], sizeof(Dx7Patch));
    for (int i = 0; i < c.ms_count; i++)
        if (memcmp(&c.ms_blob[i], &o.ms_blob[i], sizeof(MotionBlob)) != 0) g_rackEng->set_blob(c.ms_node[i], &c.ms_blob[i], sizeof(MotionBlob));
    for (int k = 0; k < c.conv_count; k++)
        if (c.conv_ir[k] != o.conv_ir[k] || c.conv_len[k] != o.conv_len[k]) rackSendConv(c, k);
    rackSendVoiceMode();
    o = c;
    return true;
}

bool rackInit() {
    if (g_rackEng) return g_rackReady.load();
    {
        std::lock_guard<ArenaLock> al(g_arenaMtx);
        void *st = g_arena.alloc(sizeof(RackState));
        if (!st || !(g_rackEng = arenaEngine()) || !g_rackEng->init(Memory{&g_arena, &g_arena}, SYNTH_MAX_VOICES)) {
            Serial.println("rack: no room in the arena");
            return false;
        }
        g_rk = new (st) RackState();
    }
    Registry &reg = g_rackEng->registry();
    register_synth_modules(reg);
    register_fx_modules(reg);
    register_fx2_modules(reg);
    register_strings_modules(reg);
    register_para_modules(reg);
    register_dx7_module(reg);
    grv::registerGrvExtIn(reg);   // FM1 as a rack source (F1, 2026-12-11)
    grv::registerGrvInput(reg);   // the audio input as a rack source (IN, 2026-12-15)
    grv::registerGrvExciter(reg);   // a row without a source (2026-12-12)
    grv::registerGrvMasterFx(reg);  // TP SL DK CR: the master's own FX (2026-12-19)
    grv::registerGrvDrive(reg);     // DV: the master's DRIVE (2026-12-23)
    grv::registerGrvModeIn(reg);    // FM1 DX7 DRUMS MPC SIREN as rack modules (2026-12-19)
    register_motion_module(reg);
    register_osc_engines(reg);
    register_mi_osc(reg);
    // The friend's demo rack (rack_init) minus its delay and reverb in row M: those two alone take 270 KB
    // (177 + 97, measured), loaded at boot for nothing, and GrvEP's own FX chain (B1) already has both.
    rack_clear(&g_rk->rack);
    rack_insert(&g_rk->rack, 0, MOD_OSC);
    rack_insert(&g_rk->rack, 1, MOD_FILTER);
    rack_insert(&g_rk->rack, 2, MOD_SAT);
    rack_insert(&g_rk->rack, 3, MOD_LFO);
    g_rk->rack.slot[3].tgt_id = g_rk->rack.slot[1].id;   // LFO -> filter cutoff
    g_rk->rack.slot[3].tgt_param = 0;
    g_rk->rack.slot[3].v[MP_LF_DEPTH] = 1.5f;            // octaves of cutoff
    g_rk->rack.cfg.voices = 4;                 // his default is mono (1); the keyboard plays chords here
    g_rk->rack.cfg.mono = 0;
    // The Strings type (proposition 08): his default is the engine's 32 voices, never measured on the board (his ADR-037:
    // host-tested only). GrvEP starts at 8, the Modular type's count, and MODE_RACK lets P6 go up to 16 (kRackStrMaxVoices).
    g_rk->rack.cfg.str_voices = 8;
    synth_params_default(&g_rk->params);
    std::lock_guard<std::mutex> lk(g_rackCtl);
    if (!rack_graph_build(g_rk->rack, g_rk->params, reg, g_rk->cur) || !rackLoad()) { Serial.println("rack: first build failed"); return false; }
    g_rackReady = true;
    Serial.println("rack: ready");
    return true;
}
}  // namespace

bool audioRackEnter() { return g_rackReady.load(); }

// Each engine heap's payload in use, its high water and its size: what the engine-management work sizes the
// shared memory from (structure/ENGINE_PLAN.md).
void audioHeapReport() {
    auto one = [](const char *name, const Heap &h) {
        if (h.capacity()) Serial.printf("[HEAP] %-6s used %4uKB, high %4uKB of %4uKB\n", name, (unsigned)(h.used() / 1024),
                                        (unsigned)(h.high_water() / 1024), (unsigned)(h.capacity() / 1024));
    };
    one("arena", g_arena); one("pads", g_padsHeap);
}

void audioRackExit() { audioRackAllNotesOff(); }

rack_t *audioRack() { return g_rackReady ? &g_rk->rack : nullptr; }
synth_params_t *audioRackParams() { return g_rackReady ? &g_rk->params : nullptr; }

// RACK's F1 (FM1 as a shared source, 2026-12-11): the first F1 module's instrument and knobs sent to the host's part 1 when they move.
void rackF1Sync() {
    const rack_t &r = g_rk->rack;
    int sl = -1;
    for (int i = 0; i < r.count && sl < 0; i++) if (r.slot[i].type == MOD_FM1SRC) sl = i;
    if (sl < 0) {
        if (g_rackF1.exchange(false)) audioFeAllOff(kFeRackPart);
        g_rkF1Inst = -1;
        return;
    }
    const rack_slot_t &s = r.slot[sl];
    int inst = (int)lroundf(s.v[MP_F1_INST]) - 1;
    inst = inst < 0 ? 0 : inst >= fe_inst_count() ? fe_inst_count() - 1 : inst;
    if (inst != g_rkF1Inst) { audioFeAllOff(kFeRackPart); audioFeLoad(inst, false, kFeRackPart); g_rkF1Inst = inst; for (int k = 0; k < 4; k++) g_rkF1Knob[k] = INT32_MIN; }
    const int e = fe_inst_engine(inst);
    for (int k = 0; k < 4; k++) {
        int mn, mx; fe_knob_range(e, k, &mn, &mx);
        const int v = (int)lroundf(mn + s.v[MP_F1_K1 + k] * (float)(mx - mn));
        if (v != g_rkF1Knob[k]) { audioFeKnob(k, v, kFeRackPart); g_rkF1Knob[k] = v; }
    }
    g_rackF1.store(true, std::memory_order_relaxed);
}

bool audioRackApply() {
    if (!g_rackReady) return false;
    std::lock_guard<std::mutex> lk(g_rackCtl);
    if (!rack_graph_build(g_rk->rack, g_rk->params, g_rackEng->registry(), g_rk->cur)) return false;   // over the graph limits: keep the old sound
    rackF1Sync();
    {   // the IN module (the first one): the input pushed, the rack rendered all the time, the codec's input / PGA
        const rack_t &r = g_rk->rack;
        int sl = -1;
        for (int i = 0; i < r.count && sl < 0; i++) if (r.slot[i].type == MOD_INPUT && !r.slot[i].cut) sl = i;
        if (sl >= 0) {
            g_rackInSel.store(r.slot[sl].v[MP_IN_SEL] > 0.5f ? 2 : 1, std::memory_order_relaxed);
            g_rackInGain.store((int)lroundf(r.slot[sl].v[MP_IN_GAIN]), std::memory_order_relaxed);
        }
        g_rackInput.store(sl >= 0, std::memory_order_release);
        uint8_t rt = 0;                                              // the GrvEP modes placed: their buses into the graph
        for (int i = 0; i < r.count; i++) {
            const int t = r.slot[i].type;
            if (!rack_is_mode_module(t) || r.slot[i].cut) continue;
            rt |= (uint8_t)(1 << (t == MOD_MFM1 ? 0 : t == MOD_MDX7 ? 1 : t == MOD_MSIREN ? 3 : 2));
        }
        g_rackRoute.store(rt, std::memory_order_release);
    }
    if (rackUpdateInPlace()) return true;
    return rackLoad();
}

bool audioRackTakeFull() { return g_rackFull.exchange(false); }

// Test runner only: holds `bytes` of the arena (0 = gives them back), as other loaded instruments would.
size_t audioArenaLargestFree() { return g_arena.largest_free(); }   // (the bridge / runner's arenafree)
void audioArenaTestHold(size_t bytes) {
    static void *held = nullptr;
    std::lock_guard<ArenaLock> al(g_arenaMtx);
    g_arena.free(held);
    held = bytes ? g_arena.alloc(bytes) : nullptr;
    Serial.printf("arena: %u KB held for the test, %u of %u KB in use\n", held ? (unsigned)(bytes / 1024) : 0u,
                  (unsigned)(g_arena.used() / 1024), (unsigned)(g_arena.capacity() / 1024));
}

void audioRackTick() {
    if (!g_rackReady) return;
    std::lock_guard<std::mutex> lk(g_rackCtl);
    {
        std::lock_guard<ArenaLock> al(g_arenaMtx);
        g_rackEng->gc();                       // [CONTROL]: frees a graph the audio thread has swapped out (before a retried load)
    }
    if (g_rackDirty && !g_rackEng->switching()) rackLoad();
}

void audioRackNoteOn(uint8_t note, float vel) {
    if (!g_rackReady) return;
    int v = (int)(vel * 127.0f);
    if (v < 1) v = 1; else if (v > 127) v = 127;
    {
        std::lock_guard<std::mutex> lk(g_rackCtl);
        g_rackHeld++;
        g_rackEng->note_on(note, v);
    }
    if (g_rackF1.load(std::memory_order_relaxed)) audioFeNoteOn(note, vel, kFeRackPart);   // FM1 in the rack (F1)
}

void audioRackNoteOff(uint8_t note) {
    if (!g_rackReady) return;
    if (g_rackF1.load(std::memory_order_relaxed)) audioFeNoteOff(note, kFeRackPart);
    std::lock_guard<std::mutex> lk(g_rackCtl);
    g_rackEng->note_off(note);
    if (g_rackHeld > 0) g_rackHeld--;
    if (g_rackHeld == 0) { g_rackUntilMs = millis() + kRackTailMs; g_rackOffMs = millis(); }
}

void audioRackAllNotesOff() {
    if (!g_rackReady) return;
    audioFeAllOff(kFeRackPart);
    std::lock_guard<std::mutex> lk(g_rackCtl);
    g_rackEng->all_notes_off();
    g_rackHeld = 0;
    g_rackUntilMs = millis() + kRackTailMs;
    g_rackOffMs = millis();
}

// The friend's engine_synth_osc_preview(), for his ui_graphs.c's draw_mi_preview() (ritual/core/audio.h): `n`
// samples of a Mutable Instruments model at a pitch whose period is `period` samples. Control side only
// (mi_render_preview uses one static oscillator). 1 = periodic, 2 = struck (its decay was rendered).
extern "C" int audio_osc_preview(int model, float timbre, float morph, float harm, int period, int16_t *out, int n) {
    if (model < 0 || model >= MI_MODELS || period < 2 || n <= 0) return 0;
    auto q = [](float v) { return static_cast<q15>(lroundf(fmaxf(0.0f, fminf(1.0f, v)) * 32767.0f)); };
    const double hz = static_cast<double>(kSampleRate) / period;
    const int32_t pitch = static_cast<int32_t>(lround((69.0 + 12.0 * log2(hz / 440.0)) * 256.0));
    const bool struck = mi_model_percussive(model);
    mi_render_preview(model, q(timbre), q(morph), q(harm), pitch, 8 * period, struck ? 4 : 1, out, n);
    return struck ? 2 : 1;
}

// The loaded rack graph's size (the test runner's "racknodes" / "rackedges").
void audioRackGraphStats(int *nodes, int *edges) {
    *nodes = g_rackReady ? g_rk->last.g.n_nodes : 0;
    *edges = g_rackReady ? g_rk->last.g.n_edges : 0;
}


void granAudioService();   // MODE_GRANULAR2 / MODE_BREAK's command list, see "SD streaming" below

static std::atomic<uint64_t> g_framesRendered{0};
uint32_t audioClockMs() { return (uint32_t)(g_framesRendered.load(std::memory_order_relaxed) * 1000ULL / (uint64_t)kSampleRate); }

// The 303's DC blocker (~10 Hz high-pass): its pulse is not centred (a 93 % pulse averages 0.86 of full scale), so a
// narrow one (SQR's P2 at full, NAP, SQ2's PWM) came out up to 12 dB louder through the low-pass, all of it DC.
static inline void t303DcBlock(q15 *L, q15 *R) {
    static int32_t x1[2] = {}, y1[2] = {};   // Q15 << 8
    q15 *ch[2] = {L, R};
    for (int c = 0; c < 2; c++) {
        q15 *b = ch[c];
        for (int k = 0; k < kBlock; k++) {
            const int32_t x = (int32_t)b[k] << 8;
            const int32_t y = x - x1[c] + (int32_t)(((int64_t)y1[c] * kDcPoleQ15) >> 15);   // pole 0.99857: 10 Hz (at 44.1 kHz; scaled to the image's rate)
            x1[c] = x; y1[c] = y;
            const int32_t o = y >> 8;
            b[k] = (q15)(o > 32767 ? 32767 : (o < -32768 ? -32768 : o));
        }
    }
}

// MODE_MASTER's mixer: a source's block scaled by its gain (Q12, 4096 = 0 dB; scale false: the pads, whose gain is in
// their blobs), and its peak kept for the meters (audioBusPeak()). Returns that peak.
static std::atomic<uint32_t> g_stemLastMs[MIX_COUNT] = {};   // each bus's last sound (a recorded loop's tracks: audioRecStemActive())
static uint32_t g_mixNowMs = 1;                                // the block's time (set by the render, read by both cores)
static inline int32_t mixPeakKeep(int bus, int32_t pk) {
    if (pk > 32767) pk = 32767;
    if (pk > 16) g_stemLastMs[bus].store(g_mixNowMs, std::memory_order_relaxed);
    if (pk > (int32_t)g_busPeak[bus].load(std::memory_order_relaxed)) g_busPeak[bus].store((uint16_t)pk, std::memory_order_relaxed);
    return pk;
}
static inline int32_t mixBusScale(q15 *L, q15 *R, int bus, bool scale = true) {
    const int32_t g = g_busGainQ12[bus].load(std::memory_order_relaxed);
    int32_t pk = 0;
    if (scale && g != 4096) {
        for (int k = 0; k < kBlock; k++) {
            int32_t l = (L[k] * g) >> 12, r = (R[k] * g) >> 12;
            l = l > 32767 ? 32767 : (l < -32768 ? -32768 : l);
            r = r > 32767 ? 32767 : (r < -32768 ? -32768 : r);
            L[k] = (q15)l; R[k] = (q15)r;
            const int32_t a = l < 0 ? -l : l, b = r < 0 ? -r : r;
            if (a > pk) pk = a;
            if (b > pk) pk = b;
        }
    } else {
        for (int k = 0; k < kBlock; k++) {
            const int32_t a = L[k] < 0 ? -(int32_t)L[k] : L[k], b = R[k] < 0 ? -(int32_t)R[k] : R[k];
            if (a > pk) pk = a;
            if (b > pk) pk = b;
        }
    }
    return mixPeakKeep(bus, pk);
}

// ==================== MICRO: the device's audio input (2026-11-30, MODE_MICRO, src/modes/micro.inc) ====================
// The audio output's task hands each block of the codec's ADC (HWV2: I2S full duplex, src/audio_out_esp32.cpp; the test runner: its
// own signal) to audioInputBlock() just before rendering the block of the same frames: the render mixes it in (the monitor, before the
// master FX: they apply to it), its peak is kept (the meter), and while recording it goes, mono, into a ring that loop() writes to the
// card (audioRecTake()). Off (no monitor, no recording) it costs a copy a block.
static int16_t g_inBlk[256];                       // the block's input, mono (the channel picked: L, R or L+R)
// the monitor's low-pass, two one-poles (12 dB / octave; 2026-11-30, the owner: "il y a le larsen facile pour le mode micro [...] trop
// bien dans les aigus"): on what is heard only, never on what is recorded; 0 = off
static int16_t g_inMonBlk[256];
static std::atomic<int32_t> g_inToneQ15{0};
static int32_t g_inTone1 = 0, g_inTone2 = 0;
static int g_inFrames = 0;
static std::atomic<int32_t> g_inMonQ12{0};         // the monitor's gain (4096 = x1)
static std::atomic<int32_t> g_inPeak{0};
static std::atomic<uint8_t> g_inChan{2};
static std::atomic<int32_t> g_inGainQ8{256};       // the digital gain after the codec's PGA (256 = x1): passive mics (2026-11-30)
// The input's noise (2026-12-05, the owner: "pour le mode MICRO, j'aimerais réduire un peu le bruit d'entrée"): after the gain, a one-pole
// high-pass at 60 Hz (rumble, the ADC's offset), then a soft gate (a downward expander): under the threshold the level falls as the square
// of (level / threshold), never below `floor`, opening in ~1 ms, closing in ~60 ms (no chatter on a decaying note). On the monitor, the
// recording and the scope. The noise measured before / after it: audioInputNoise() (the board bridge's "micnoise" / "micgated").
static std::atomic<float> g_gateThr{0.0f}, g_gateFloor{1.0f};   // threshold in samples (0: off), the lowest gain
static float g_hpX = 0.0f, g_hpY = 0.0f, g_gateEnv = 0.0f, g_gateG = 1.0f;
static float g_hpS[2][2] = {};   // a stereo take's own high-passes (x, y), left / right (2026-12-25)
static bool g_gateOpen = true; static int32_t g_gateHold = 0;   // the gate's state, its hold left (samples)
// The threshold follows the noise (2026-12-07, the owner: "les paramètres de filtre du bruit n'affectent pas l'enregistrement [...] le bruit est
// toujours autant présent"): a fixed one, after the gain, sat under the noise as soon as the gain was raised (a passive mic: the gate stayed
// open). g_nf: the noise's PEAK, the quietest half-second window of the last 12 s (minimum statistics: any steady noise is learnt in half
// a second, a quieter window taken at once; a sound held 12 s without a gap would be taken for the noise; nothing
// learnt while the input records: a take is not the noise, 2026-12-07, the owner: "le premier sample record est parfois beaucoup plus fort"); the gate's threshold = max(the
// fixed one, g_nf x g_gateAuto). A peak, not
// an RMS (2026-12-07): the board's input noise is spikes over a low floor (RMS 5, peaks ~65 at +12 dB), a threshold from the RMS stayed
// under the spikes and the gate never closed. Windows mostly padded with zeros (the board's short DMA reads) are not the noise.
static std::atomic<float> g_gateAuto{0.0f}, g_nfScale{1.0f};
static constexpr int kNfHist = 24;   // windows kept (12 s)
static float g_nf = 0.0f, g_nfWinPk = 0.0f, g_nfHist[kNfHist];
static uint32_t g_nfWinN = 0, g_nfWinZ = 0, g_nfHistN = 0;
static double g_nzPre = 0.0, g_nzPost = 0.0; static uint32_t g_nzN = 0;   // (sums of squares, the audio task's; read by audioInputNoise())
static std::atomic<uint32_t> g_nzPreQ{0}, g_nzPostQ{0};                    // the last second's RMS x 100, published
static int16_t *g_recRing = nullptr;
static constexpr uint32_t kRecRing = 16384;        // samples (32 KB of PSRAM, 0.37 s: loop() writes it out every pass)
// a stereo take (2026-12-25, PARAM's REC CANAUX): frames of 2 samples; the ring grown to kRecRingSt at its first one (the same 0.37 s),
// else it holds half the time. g_recCapF: the frames it holds (a power of 2), g_recCh the take's channels (set while no take runs)
static constexpr uint32_t kRecRingSt = 32768;
static uint32_t g_recRingN = kRecRing, g_recCapF = kRecRing;
static std::atomic<uint8_t> g_recCh{1};
static std::atomic<uint32_t> g_recHead{0}, g_recTail{0}, g_recLost{0};
static std::atomic<bool> g_recOn{false};
// MICRO's oscilloscope (2026-12-01, the owner: "une visualisation de type oscilloscope du son actuellement en entrée"): the last
// samples of the input, after its gain
static constexpr uint32_t kScopeN = 2048;
static int16_t *g_scope = nullptr;               // (PSRAM, recAlloc())
static std::atomic<uint32_t> g_scopeW{0};
static std::atomic<uint8_t> g_recSrc{0};        // 0 the input (MICRO), 1 the output (LOOP, 2026-12-01: after the FX and the limiter)
// ==================== DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO) ====================
// The owner: "un mode s'inspirant du teenage engineering ep 136 affin d'utiliser le synthé comme un mixeur audio de 2 pistes différentes"
// (the EP-136 K.O. Sidekick: two channels, a crossfader, FX), with two devices plugged in: the codec's left ADC on input 1, its right on
// input 2 (codec_es8388_dual()), each a mono channel: its 3-band kill EQ (two-pole splits at 250 Hz / 2.5 kHz, ramped), its DJ filter
// (a Chamberlin SVF: low-pass left of the centre, high-pass right, off at the centre), its volume; then a constant-power crossfader
// (a momentary cut from the joystick / the keys overrides it). Mixed before the master FX, as MICRO's monitor (the master volume too).
struct DuoCh { float lo = 0, lo2 = 0, hi = 0, hi2 = 0, s1 = 0, s2 = 0, wet = 0, g[3] = {1, 1, 1}, cut = 1; uint32_t hn = 0; int32_t hpk = 0; };
static DuoCh g_duoCh[2];
// The channels' level history for the screen's scrolling view (2026-12-02, DUO drawn as DJ): one byte per kDuoHistFrames (-48..0 dB of
// the channel's input as it arrives: what a pause records shows too, DUO's cursor drawn over it), kDuoHistN of them (~47 s), PSRAM at the first DUO block
static constexpr uint32_t kDuoHistFrames = 512, kDuoHistN = 4096;
static uint8_t* g_duoHist = nullptr;                       // [2][kDuoHistN]
static std::atomic<uint32_t> g_duoHistW{0};                // entries written (both channels)
static std::atomic<bool> g_duoOn{false};
static std::atomic<float> g_duoVol[2] = {{0.8f}, {0.8f}}, g_duoFilt[2] = {{0.5f}, {0.5f}}, g_duoXf{0.5f};
static std::atomic<uint8_t> g_duoKill[2] = {{0}, {0}};    // bit 0 low, 1 mid, 2 high, 3 the whole channel
static std::atomic<int8_t> g_duoXfMom{0};                  // -1 / +1: the crossfader held at A / B (momentary), 0: its position
static std::atomic<int32_t> g_duoPk[2] = {{0}, {0}};
static int16_t g_duoOut[256];
// The TIME SHIFT (2026-12-02, the owner: "quand on met pause [...] ça enregistre la ligne en amont. Ce qui permet après de jouer ce qui a
// été entré en pause [...] synchroniser deux instruments a posteriori"): per channel, mode 1 PAUSE = the channel silent, its input
// pushed into a ring the UI writes to the card; mode 2 = the channel plays what the UI reads back from the card into another ring,
// its input still recorded: a delayed channel (a tape delay as long as the pauses). 4 rings of 8 KB, PSRAM, taken while in DUO.
static constexpr uint32_t kDuoShN = 4096;
struct DuoShift {
    int16_t *w = nullptr, *r = nullptr;
    std::atomic<uint32_t> wH{0}, wT{0}, rH{0}, rT{0}, lost{0}, under{0};
    std::atomic<uint8_t> mode{0};
    std::atomic<bool> flush{false};                // the UI's seek: the read ring emptied at the next block
    uint8_t lastMode = 0; float fade = 1.0f;       // (the audio task's: a 6 ms fade in after a change, a seek, a gap)
    bool waitData = true;                          // (emptied by a seek / a start: not a gap until the first sample is back)
};
static DuoShift g_duoSh[2];
static std::atomic<bool> g_duoShOn{false};
static void duoBlock(const int16_t *in, int frames) {
    const float kLoK = kDuoLoK, kHiK = kDuoHiK;   // one-pole: 250 Hz, 2.5 kHz (audioRateCoeffs())
    const int8_t mom = g_duoXfMom.load(std::memory_order_relaxed);
    const float xf = mom < 0 ? 0.0f : mom > 0 ? 1.0f : g_duoXf.load(std::memory_order_relaxed);
    const float gx[2] = {cosf(xf * 1.5707963f), sinf(xf * 1.5707963f)};
    const float out = g_masterVolume * (1.0f / 0.7f);
    // the DJ filter: a TPT state-variable filter (Zavalishin), stable at any cutoff (2026-12-02: the Chamberlin one before blew up
    // above ~7 kHz, NaN, and the whole mix went silent the moment K3 / K4 left the centre); q 0.8; the wet mix ramps in / out
    float fg[2], fa[2], fWet[2]; bool lp[2];
    constexpr float kK = 1.0f / 0.8f;
    for (int c = 0; c < 2; c++) {
        const float p = g_duoFilt[c].load(std::memory_order_relaxed);
        float fc = 18000.0f; lp[c] = true; fWet[c] = 0.0f;
        if (p < 0.47f) { fc = 150.0f * powf(18000.0f / 150.0f, p / 0.47f); fWet[c] = 1.0f; }
        else if (p > 0.53f) { fc = 20.0f * powf(4000.0f / 20.0f, (p - 0.53f) / 0.47f); lp[c] = false; fWet[c] = 1.0f; }
        else if (g_duoCh[c].wet > 0.001f) lp[c] = g_duoFilt[c].load(std::memory_order_relaxed) < 0.5f;
        if (!lp[c] && fWet[c] == 0.0f) fc = 20.0f;
        fg[c] = tanf(3.14159265f * fminf(fc, fminf(18000.0f, 0.45f * (float)kSampleRate)) / (float)kSampleRate);   // (under Nyquist: ECO 16 kHz)
        fa[c] = 1.0f / (1.0f + fg[c] * (fg[c] + kK));
    }

    int32_t pk[2] = {g_duoPk[0].load(std::memory_order_relaxed), g_duoPk[1].load(std::memory_order_relaxed)};
    float kt[2][4];
    for (int c = 0; c < 2; c++) {
        const uint8_t k = g_duoKill[c].load(std::memory_order_relaxed);
        for (int b = 0; b < 3; b++) kt[c][b] = (k >> b) & 1 ? 0.0f : 1.0f;
        kt[c][3] = (k & 8) ? 0.0f : g_duoVol[c].load(std::memory_order_relaxed) * gx[c];
    }
    // the time shift: each channel's source (the input, nothing, or the card's recording), its input recorded while shifted
    const bool shOn = g_duoShOn.load(std::memory_order_acquire);
    uint8_t shMode[2] = {0, 0};
    uint32_t wH[2] = {0, 0}, wT[2] = {0, 0}, rH[2] = {0, 0}, rT[2] = {0, 0}, lostN[2] = {0, 0}, underN[2] = {0, 0};
    if (shOn) for (int c = 0; c < 2; c++) {
        DuoShift &sh = g_duoSh[c];
        shMode[c] = sh.mode.load(std::memory_order_relaxed);
        wH[c] = sh.wH.load(std::memory_order_relaxed); wT[c] = sh.wT.load(std::memory_order_acquire);
        rH[c] = sh.rH.load(std::memory_order_acquire); rT[c] = sh.rT.load(std::memory_order_relaxed);
        if (sh.flush.load(std::memory_order_acquire)) { rT[c] = rH[c]; sh.rT.store(rT[c], std::memory_order_release); sh.flush.store(false, std::memory_order_release); sh.fade = 0.0f; sh.waitData = true; }
        if (shMode[c] != sh.lastMode) { sh.lastMode = shMode[c]; sh.fade = 0.0f; sh.waitData = true; }
    }
    for (int i = 0; i < frames; i++) {
        float mix = 0.0f;
        for (int c = 0; c < 2; c++) {
            DuoCh &d = g_duoCh[c];
            const int16_t raw = in[2 * i + c];
            float x = (float)raw * (1.0f / 32768.0f);
            if (shMode[c]) {
                DuoShift &sh = g_duoSh[c];
                if (wH[c] - wT[c] < kDuoShN) { sh.w[wH[c] % kDuoShN] = raw; wH[c]++; } else lostN[c]++;
                if (shMode[c] == 3) {}                      // (DIRECT, still recording: the input as it is)
                else if (shMode[c] == 1) x = 0.0f;
                else if (rH[c] != rT[c]) { x = (float)sh.r[rT[c] % kDuoShN] * (1.0f / 32768.0f); rT[c]++; sh.waitData = false; }
                else { x = 0.0f; if (!sh.waitData) underN[c]++; sh.fade = 0.0f; }
                if (sh.fade < 1.0f) { x *= sh.fade; sh.fade += 1.0f / 256.0f; }
            }
            const int32_t a = raw < 0 ? -(int32_t)raw : raw;
            if (a > pk[c]) pk[c] = a;
            d.lo += (x - d.lo) * kLoK; d.lo2 += (d.lo - d.lo2) * kLoK;   // two poles (12 dB / octave): a kill that kills
            d.hi += (x - d.hi) * kHiK; d.hi2 += (d.hi - d.hi2) * kHiK;   // (the low-passed at 2.5 kHz: high = x - hi2)
            const float lo = d.lo2, high = x - d.hi2, mid = x - lo - high;
            for (int b = 0; b < 3; b++) d.g[b] += (kt[c][b] - d.g[b]) * kDuoRamp;
            d.cut += (kt[c][3] - d.cut) * kDuoRamp;
            float y = lo * d.g[0] + mid * d.g[1] + high * d.g[2];
            {                                                   // the DJ filter (always run: no click when it comes in)
                const float v1 = (d.s1 + fg[c] * (y - d.s2)) * fa[c], v2 = d.s2 + fg[c] * v1;
                d.s1 = 2.0f * v1 - d.s1; d.s2 = 2.0f * v2 - d.s2;
                const float fy = lp[c] ? v2 : y - kK * v1 - v2;
                d.wet += (fWet[c] - d.wet) * kDuoRamp;
                y += (fy - y) * d.wet;
            }
            if (!(y == y)) { y = 0.0f; d.s1 = d.s2 = 0.0f; }     // (never a NaN through: it would silence the mix for good)
            if (a > d.hpk) d.hpk = a;                       // (the history: what arrives, 2026-12-02: a pause shows what it records)
            mix += y * d.cut;
        }
        if (++g_duoCh[0].hn >= kDuoHistFrames) {               // the history: an entry per 512 frames
            g_duoCh[0].hn = 0;
            const uint32_t w = g_duoHistW.load(std::memory_order_relaxed);
            for (int c = 0; c < 2; c++) {
                const float pk = (float)g_duoCh[c].hpk * (1.0f / 32767.0f);
                const float db = pk > 0.0039f ? 20.0f * log10f(pk) : -48.0f;
                if (g_duoHist) g_duoHist[c * kDuoHistN + (w % kDuoHistN)] = (uint8_t)(db <= -48.0f ? 0 : db >= 0.0f ? 255 : (db + 48.0f) * (255.0f / 48.0f));
                g_duoCh[c].hpk = 0;
            }
            g_duoHistW.store(w + 1, std::memory_order_release);
        }
        float s = mix * out * 32767.0f;
        s = s > 32767.0f ? 32767.0f : (s < -32768.0f ? -32768.0f : s);
        g_duoOut[i] = (int16_t)s;
    }
    g_duoPk[0].store(pk[0], std::memory_order_relaxed); g_duoPk[1].store(pk[1], std::memory_order_relaxed);
    if (shOn) for (int c = 0; c < 2; c++) if (shMode[c]) {
        DuoShift &sh = g_duoSh[c];
        sh.wH.store(wH[c], std::memory_order_release);
        sh.rT.store(rT[c], std::memory_order_release);
        if (lostN[c]) sh.lost.fetch_add(lostN[c], std::memory_order_relaxed);
        if (underN[c]) sh.under.fetch_add(underN[c], std::memory_order_relaxed);
    }
}
// ---- the time shift's UI side (src/modes/duo.inc) ----
bool audioDuoShiftBegin() {   // DUO's entry: the rings (32 KB of PSRAM; kept until audioDuoShiftEnd())
    for (int c = 0; c < 2; c++) {
        DuoShift &sh = g_duoSh[c];
        if (!sh.w) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
            sh.w = (int16_t *)heap_caps_malloc(kDuoShN * 2, MALLOC_CAP_SPIRAM); sh.r = (int16_t *)heap_caps_malloc(kDuoShN * 2, MALLOC_CAP_SPIRAM);
#else
            sh.w = (int16_t *)malloc(kDuoShN * 2); sh.r = (int16_t *)malloc(kDuoShN * 2);
#endif
        }
        if (!sh.w || !sh.r) { Serial.println("[DUO] no memory for the time shift"); return false; }
        sh.mode.store(0); sh.wH.store(0); sh.wT.store(0); sh.rH.store(0); sh.rT.store(0); sh.flush.store(false);
    }
    g_duoShOn.store(true, std::memory_order_release);
    return true;
}
void audioDuoShiftEnd() {     // DUO's exit: off, then (a block later on the board) the rings back to the heap
    g_duoShOn.store(false, std::memory_order_release);
    for (int c = 0; c < 2; c++) g_duoSh[c].mode.store(0);
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    vTaskDelay(pdMS_TO_TICKS(10));                // (the audio task's block in progress, ~1.5 ms)
    for (int c = 0; c < 2; c++) { free(g_duoSh[c].w); free(g_duoSh[c].r); g_duoSh[c].w = g_duoSh[c].r = nullptr; }
#endif
}
void audioDuoShiftMode(int c, uint8_t mode) { if (c >= 0 && c < 2 && g_duoShOn.load()) g_duoSh[c].mode.store(mode, std::memory_order_release); }
int audioDuoShiftTake(int c, int16_t *out, int n) {   // the recorded input, to the card
    if (c < 0 || c > 1 || !g_duoSh[c].w) return 0;
    DuoShift &sh = g_duoSh[c];
    const uint32_t h = sh.wH.load(std::memory_order_acquire), t = sh.wT.load(std::memory_order_relaxed);
    int k = (int)(h - t); if (k > n) k = n;
    for (int i = 0; i < k; i++) out[i] = sh.w[(t + (uint32_t)i) % kDuoShN];
    sh.wT.store(t + (uint32_t)k, std::memory_order_release);
    return k;
}
int audioDuoShiftRoom(int c) {                         // the read ring's room (0 while a seek is pending)
    if (c < 0 || c > 1 || !g_duoSh[c].r || g_duoSh[c].flush.load(std::memory_order_acquire)) return 0;
    const DuoShift &sh = g_duoSh[c];
    return (int)(kDuoShN - (sh.rH.load(std::memory_order_relaxed) - sh.rT.load(std::memory_order_acquire)));
}
int audioDuoShiftFill(int c) {                         // the samples read back, not played yet (a seek pending: none)
    if (c < 0 || c > 1 || !g_duoSh[c].r || g_duoSh[c].flush.load(std::memory_order_acquire)) return 0;
    const DuoShift &sh = g_duoSh[c];
    return (int)(sh.rH.load(std::memory_order_relaxed) - sh.rT.load(std::memory_order_acquire));
}
void audioDuoShiftPut(int c, const int16_t *s, int n) {
    if (c < 0 || c > 1 || !g_duoSh[c].r) return;
    DuoShift &sh = g_duoSh[c];
    const uint32_t h = sh.rH.load(std::memory_order_relaxed);
    for (int i = 0; i < n; i++) sh.r[(h + (uint32_t)i) % kDuoShN] = s[i];
    sh.rH.store(h + (uint32_t)n, std::memory_order_release);
}
void audioDuoShiftSeek(int c) { if (c >= 0 && c < 2) g_duoSh[c].flush.store(true, std::memory_order_release); }   // the read ring emptied
uint32_t audioDuoShiftGaps(int c) { return c < 0 || c > 1 ? 0 : g_duoSh[c].lost.load() + g_duoSh[c].under.load(); }
uint32_t audioDuoShiftLost(int c) { return c < 0 || c > 1 ? 0 : g_duoSh[c].lost.load(); }   // (the recording's share of the gaps)
void audioDuoSet(bool on) { g_duoOn.store(on); }
void audioDuoChannel(int c, float vol, float filt, uint8_t kills) {
    if (c < 0 || c > 1) return;
    g_duoVol[c].store(vol); g_duoFilt[c].store(filt); g_duoKill[c].store(kills);
}
void audioDuoXfade(float pos, int8_t momentary) { g_duoXf.store(pos < 0 ? 0 : pos > 1 ? 1 : pos); g_duoXfMom.store(momentary); }
bool audioDuoHist(int c, float seconds, uint8_t* out, int bins) {   // the last `seconds` of channel c, oldest first, `bins` columns
    if (c < 0 || c > 1 || !g_duoHist || bins <= 0) return false;
    const uint32_t w = g_duoHistW.load(std::memory_order_acquire);
    uint32_t span = (uint32_t)(seconds * (float)kSampleRate / (float)kDuoHistFrames);
    if (span < (uint32_t)bins) span = (uint32_t)bins;
    if (span > kDuoHistN - 1) span = kDuoHistN - 1;
    const uint8_t* h = g_duoHist + c * kDuoHistN;
    for (int b = 0; b < bins; b++) {                            // each column the loudest of its entries
        const uint32_t e0 = (uint32_t)((uint64_t)span * b / bins), e1 = (uint32_t)((uint64_t)span * (b + 1) / bins);
        uint8_t m = 0;
        for (uint32_t e = e0; e < (e1 > e0 ? e1 : e0 + 1); e++) {
            const uint32_t age = span - e;                      // (entries back from the newest)
            if (age > w) continue;
            const uint8_t v = h[(w - age) % kDuoHistN];
            if (v > m) m = v;
        }
        out[b] = m;
    }
    return true;
}
int  audioDuoPeak(int c) { return c < 0 || c > 1 ? 0 : (int)g_duoPk[c].exchange(0, std::memory_order_relaxed); }

// ==================== LIGNES: the two inputs at once, each its gain and its own FX (2026-12-27, MODE_LIGNES: src/modes/lignes.inc) ====================
// The owner: "un mode comme sample permettant de lire les entrées audio, mais cette fois-ci les 2 entrées audio en même temps, régler le
// gain de chacune des entrées audio, et ainsi que mettre des FX, mais de manière indépendante sur les 2 lignes". The codec as DUO's
// (codec_es8388_dual(): its left ADC on input 1, its right on input 2, each its PGA), each channel a LINE: a 60 Hz high-pass, its digital
// gain (what the PGA's 3 dB steps do not give, ramped), its 8 cells of FX (F3's library modules: g_libFx[kLnCell0 + line x 8 + k], made /
// freed by audioLibFxSet() as F3's cells, run here in the cells' order), its level and balance (ramped); the two summed into g_lnOut,
// mixed by the render before the master FX (so the master volume, F3's FX on top). Run from audioInputBlock(), before the render of
// the same frames. A line is mono (one channel computed) until a stereo module gives two different sides (a reverb, a chorus, a
// ping-pong): from that cell on it is stereo (a mono pair FILTER / SAT / COMB then runs both its instances), held a second after the
// sides last differed (the right instances kept warm); MONO (PARAM's CANAUX) folds every stereo module as the master chain does.
static std::atomic<bool> g_lnOn{false};
static std::atomic<float> g_lnGain[2] = {{1.0f}, {1.0f}};                    // linear, the digital part
static std::atomic<float> g_lnVolL[2] = {{1.0f}, {1.0f}}, g_lnVolR[2] = {{1.0f}, {1.0f}};   // the level x the balance, per side
static std::atomic<int32_t> g_lnPkIn[2] = {{0}, {0}}, g_lnPkOut[2] = {{0}, {0}};          // (read: reset)
static std::atomic<uint8_t> g_lnClip{0};                                       // bit per line: its ADC or its gain clipped (read: reset)
static std::atomic<int> g_lnFrames{0};                                         // the frames of g_lnOut not mixed yet (the render takes them)
static std::atomic<uint8_t> g_lnStereo{0};                                     // bit per line: stereo at its end (the screen)
struct LnLine { float hpX = 0.0f, hpY = 0.0f, g = 1.0f, vl = 1.0f, vr = 1.0f; uint16_t stHold[8] = {}; };
static LnLine g_lnL[2];
static int16_t *g_lnOut = nullptr;                                             // [2 x 256], PSRAM at the first audioLinesSet(true)
static void lnBlock(const int16_t *in, int frames) {
    if (!g_lnOut) return;
    g_lnFxBusy.store(true);                  // (seq_cst: audioLibFxSet() frees a line's module only once it is off and this is false)
    const bool mono = g_monoOut.load(std::memory_order_relaxed);
    const float ramp = 1.0f / (0.006f * (float)kSampleRate);                  // (~6 ms)
    const uint16_t stHoldN = (uint16_t)(kSampleRate / kBlock);                // (a second of chunks)
    float gT[2], vlT[2], vrT[2];
    int32_t pkIn[2], pkOut[2];
    for (int c = 0; c < 2; c++) {
        gT[c] = g_lnGain[c].load(std::memory_order_relaxed);
        vlT[c] = g_lnVolL[c].load(std::memory_order_relaxed); vrT[c] = g_lnVolR[c].load(std::memory_order_relaxed);
        pkIn[c] = g_lnPkIn[c].load(std::memory_order_relaxed); pkOut[c] = g_lnPkOut[c].load(std::memory_order_relaxed);
    }
    uint8_t clip = 0, stereoEnd = 0;
    // the synced modules (a Delay's Sync, SLICER, DUCK, REPEAT...): the master chain's transport, its bar position as applyMasterFx()
    // will start this block from (it advances it after)
    const float stepPh0 = g_fxStepPh;
    Transport tr; tr.running = true; tr.bpm = (int32_t)lroundf(g_fxClockBpm);
    tr.inc_q32 = (uint64_t)((double)g_fxStepRate * 0.25 * 4294967296.0);
    ProcessCtx ctx{};
    ctx.transport = &tr; ctx.silence = g_zeroCv;
    for (int base = 0; base < frames; base += kBlock) {
        const int n = frames - base > kBlock ? kBlock : frames - base;
        ctx.frames = n;
        tr.beat_q32 = (uint64_t)((double)(stepPh0 + g_fxStepRate * (float)base) * 0.25 * 4294967296.0);
        float accL[kBlock], accR[kBlock];
        for (int i = 0; i < n; i++) accL[i] = accR[i] = 0.0f;
        for (int c = 0; c < 2; c++) {
            LnLine &L = g_lnL[c];
            q15 l[kBlock], r[kBlock], ol[kBlock], orr[kBlock];
            for (int i = 0; i < n; i++) {            // the input: the high-pass, the digital gain
                const int16_t raw = in[2 * (base + i) + c];
                if (raw >= 32700 || raw <= -32700) clip |= (uint8_t)(1 << c);
                const float x = (float)raw;
                L.hpY = kInHpPole * (L.hpY + x - L.hpX); L.hpX = x;
                L.g += (gT[c] - L.g) * ramp;
                float y = L.hpY * L.g;
                if (y > 32767.0f) { y = 32767.0f; clip |= (uint8_t)(1 << c); } else if (y < -32768.0f) { y = -32768.0f; clip |= (uint8_t)(1 << c); }
                const int32_t s = (int32_t)(y < 0.0f ? y - 0.5f : y + 0.5f);
                l[i] = (q15)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
                const int32_t a = s < 0 ? -s : s;
                if (a > pkIn[c]) pkIn[c] = a;
            }
            bool st = false;                         // two different sides from here on
            for (int k = 0; k < 8; k++) {
                const LibFx &f = g_libFx[kLnCell0 + c * 8 + k];
                if (!f.on.load() || !f.m) continue;   // (seq_cst, as the busy flag: audioLibFxSet()'s off() then waits for this block's end)
                if (f.m2) {                          // a mono pair: its right instance only on a stereo line
                    Ports pl{}; pl.in[0] = l; pl.in[1] = g_zeroCv; pl.out[0] = ol;
                    f.m->process(ctx, pl);
                    memcpy(l, ol, (size_t)n * sizeof(q15));
                    if (st) {
                        Ports pr{}; pr.in[0] = r; pr.in[1] = g_zeroCv; pr.out[0] = orr;
                        f.m2->process(ctx, pr);
                        memcpy(r, orr, (size_t)n * sizeof(q15));
                    }
                    continue;
                }
                Ports p{}; p.in[0] = l; p.in[1] = st ? r : l; p.out[0] = ol; p.out[1] = orr;   // (the same buffer twice: DRIVE / TAPE compute one side)
                f.m->process(ctx, p);
                if (mono) { for (int i = 0; i < n; i++) l[i] = (q15)(((int32_t)ol[i] + (int32_t)orr[i]) >> 1); continue; }   // (MONO: folded)
                if (!st) {
                    bool diff = false;
                    for (int i = 0; i < n; i++) if (ol[i] != orr[i]) { diff = true; break; }
                    if (diff) L.stHold[k] = stHoldN; else if (L.stHold[k]) L.stHold[k]--;
                    if (!L.stHold[k]) { memcpy(l, ol, (size_t)n * sizeof(q15)); continue; }   // (both sides the same: still mono)
                    st = true;
                } else L.stHold[k] = stHoldN;
                memcpy(l, ol, (size_t)n * sizeof(q15)); memcpy(r, orr, (size_t)n * sizeof(q15));
            }
            if (st) stereoEnd |= (uint8_t)(1 << c);
            const q15 *rr = st ? r : l;
            for (int i = 0; i < n; i++) {            // the level and the balance
                L.vl += (vlT[c] - L.vl) * ramp; L.vr += (vrT[c] - L.vr) * ramp;
                const float a = (float)l[i] * L.vl, b = (float)rr[i] * L.vr;
                accL[i] += a; accR[i] += b;
                const float m = fmaxf(fabsf(a), fabsf(b));
                if (m > (float)pkOut[c]) pkOut[c] = (int32_t)(m > 32767.0f ? 32767.0f : m);
            }
        }
        for (int i = 0; i < n; i++) {
            const float a = accL[i], b = accR[i];
            g_lnOut[2 * (base + i)] = (int16_t)(a > 32767.0f ? 32767.0f : a < -32768.0f ? -32768.0f : a);
            g_lnOut[2 * (base + i) + 1] = (int16_t)(b > 32767.0f ? 32767.0f : b < -32768.0f ? -32768.0f : b);
        }
    }
    for (int c = 0; c < 2; c++) { g_lnPkIn[c].store(pkIn[c], std::memory_order_relaxed); g_lnPkOut[c].store(pkOut[c], std::memory_order_relaxed); }
    if (clip) g_lnClip.fetch_or(clip, std::memory_order_relaxed);
    g_lnStereo.store(stereoEnd, std::memory_order_relaxed);
    g_lnFrames.store(frames, std::memory_order_release);
    g_lnFxBusy.store(false);
}
void audioLinesSet(bool on) {
    if (on && !g_lnOut) {   // (1 KB: PSRAM, kept; the internal heap is short)
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        g_lnOut = (int16_t *)heap_caps_calloc(2 * 256, sizeof(int16_t), MALLOC_CAP_SPIRAM);
#else
        g_lnOut = (int16_t *)calloc(2 * 256, sizeof(int16_t));
#endif
        if (!g_lnOut) { Serial.println("[LIGNES] no memory for the mix"); return; }
    }
    if (!on) g_lnFrames.store(0, std::memory_order_relaxed);
    g_lnOn.store(on);
}
// line c's digital gain (linear), its level (0..2) and balance (-1 left .. +1 right; at the centre both sides at the level), muted or not
void audioLinesLine(int c, float gainLin, float vol, float pan, bool mute) {
    if (c < 0 || c > 1) return;
    pan = pan < -1.0f ? -1.0f : pan > 1.0f ? 1.0f : pan;
    vol = mute ? 0.0f : (vol < 0.0f ? 0.0f : vol > 2.0f ? 2.0f : vol);
    g_lnGain[c].store(gainLin < 0.0f ? 0.0f : gainLin > 16.0f ? 16.0f : gainLin, std::memory_order_relaxed);
    g_lnVolL[c].store(vol * (pan <= 0.0f ? 1.0f : 1.0f - pan), std::memory_order_relaxed);
    g_lnVolR[c].store(vol * (pan >= 0.0f ? 1.0f : 1.0f + pan), std::memory_order_relaxed);
}
int  audioLinesPeak(int c, bool out) {   // the input after its gain (out false) or the line's output (true), since the last read
    if (c < 0 || c > 1) return 0;
    return (int)(out ? g_lnPkOut[c] : g_lnPkIn[c]).exchange(0, std::memory_order_relaxed);
}
uint8_t audioLinesClip() { return g_lnClip.exchange(0, std::memory_order_relaxed); }   // bit per line, since the last read
uint8_t audioLinesStereo() { return g_lnStereo.load(std::memory_order_relaxed); }

void grnRecBlock(const int16_t* in, int n);   // GRANU (below)

// ==================== SPEAKER EQ AND CALIBRATION (2026-12-14, MODE_HPCAL: src/modes/hpcal.inc) ====================
// GrvEP's own DSP. The EQ: SPK_EQ_BANDS peaking biquads (RBJ's cookbook, Q 1.41: an octave wide, half an octave apart, 125 Hz .. 11.3 kHz)
// on both channels at the end of the render, before the limiter; a band at 0 dB is skipped; the whole EQ is skipped with PARAM's JACK
// SEUL (the speaker off, audioSpkEqSpeaker()). The UI posts the gains (audioSpkEqSet()); the audio task makes the coefficients when they
// changed or the rate did (ECO). The calibration's signals REPLACE the output (audioCalTone(): a sine or a pink noise, x the master
// volume, its level glided: no click at a step), and audioInputBlock() correlates the input with a sine at the frequency measured
// (audioCalMeasure*(): the tone's own level, the rest of what the microphone hears rejected).
static constexpr float kSpkQ = 1.41f;
static float g_spkEqDbPost[SPK_EQ_BANDS];             // the UI's gains (read by the audio task when g_spkEqGen moves)
static std::atomic<uint32_t> g_spkEqGen{1};
static std::atomic<bool> g_spkEqOn{false}, g_spkEqSpeaker{true};
static uint32_t g_spkEqGenUsed = 0;
static float g_spkEqRateUsed = 0.0f;
struct SpkBq { float b0, b1, b2, a1, a2; bool on; };
static constexpr int kOutEqStages = 6;                 // an output's own EQ (PARAM's EQ HP / EQ JACK): HP x2, low shelf, two peaks, high shelf
static constexpr int kSpkStages = SPK_EQ_BANDS + kOutEqStages;   // the speaker: the calibration's bands, then its own EQ
static SpkBq g_spkBq[kSpkStages];
static float g_spkZ[kSpkStages][2][2];                 // the stages' states, per channel (transposed direct form II)
static SpkBq g_jackBq[kOutEqStages];
static float g_jackZ[kOutEqStages][2][2];
static std::atomic<bool> g_spkCalBypass{false};        // MODE_HPCAL's MESURE: the bare speaker (every stage off)
static std::atomic<bool> g_outEqAB{false};             // PARAM's A/B: heard without any EQ while set
static std::atomic<bool> g_outEqTestOff{false};        // the simulator's runner: the tests measure the synth, not the speaker ("outeq on")
void audioOutEqTestOff(bool off) { g_outEqTestOff.store(off, std::memory_order_relaxed); }

// THE OUTPUTS' EQ (2026-12-16, the owner: "dans les param tu va faire 2 menu : EQ SPK et EQ JACK qui ouvriront de quoi correctement et
// constament régler ces sorties là"). Each output its own EQ, always on (no longer with MODE_HPCAL's F3, which switches only its fitted
// bands): 0 = the speaker's (was the protection of 2026-12-15, from the owner's speaker report: under ~600 Hz H2 / H3 within 0..10 dB of
// the tone, a narrow +9..+14 dB resonance at ~6.4 kHz, +14 dB at 1.6 kHz), 1 = the jack's. ONE DAC feeds both (the speaker plays LOUT1,
// the headphones' left channel too): the speaker's EQ plays while the speaker is on (SORTIES HP + JACK, HP SEUL: the headphones hear it
// then), the jack's with SORTIES = JACK SEUL. Stages: a 4th-order Butterworth high-pass (hpHz, 0 off), a low shelf, two peaks (their
// own Q), a high shelf (RBJ's shelves, slope 1); a gain at 0 skips its stage.
static AudioOutEq g_outEq[2] = {
    {true, 480.0f, 0.0f, 120.0f, -3.0f, 1600.0f, 0.7f, -4.0f, 6400.0f, 0.0f, 0.0f, 10000.0f},   // (2026-12-22: a wide bell, the highs a shelf)
    {true, 0.0f,   0.0f, 120.0f,  0.0f, 1000.0f, 0.7f,  0.0f, 6400.0f, 0.7f, 0.0f, 6000.0f},
};
float audioSpkEqBandHz(int b) { return 125.0f * powf(2.0f, (float)b * 0.5f); }
static SpkBq spkBqMake(float db, float hz, float fs) {
    SpkBq q{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, false};
    if (fabsf(db) < 0.05f || hz >= 0.45f * fs) return q;
    const float A = powf(10.0f, db / 40.0f), w = 6.2831853f * hz / fs, cw = cosf(w), al = sinf(w) / (2.0f * kSpkQ);
    const float a0 = 1.0f + al / A;
    q.b0 = (1.0f + al * A) / a0; q.b1 = -2.0f * cw / a0; q.b2 = (1.0f - al * A) / a0;
    q.a1 = -2.0f * cw / a0;      q.a2 = (1.0f - al / A) / a0;
    q.on = true;
    return q;
}
static SpkBq spkBqPeak(float db, float hz, float Q, float fs) {   // a peaking band of its own Q
    SpkBq q{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, false};
    if (fabsf(db) < 0.05f || hz >= 0.45f * fs) return q;
    const float A = powf(10.0f, db / 40.0f), w = 6.2831853f * hz / fs, cw = cosf(w), al = sinf(w) / (2.0f * Q);
    const float a0 = 1.0f + al / A;
    q.b0 = (1.0f + al * A) / a0; q.b1 = -2.0f * cw / a0; q.b2 = (1.0f - al * A) / a0;
    q.a1 = -2.0f * cw / a0;      q.a2 = (1.0f - al / A) / a0;
    q.on = true;
    return q;
}
static SpkBq spkBqShelf(float db, float hz, bool high, float fs) {   // RBJ's shelves, S = 1
    SpkBq q{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, false};
    if (fabsf(db) < 0.05f) return q;
    if (hz > 0.45f * fs) hz = 0.45f * fs;
    const float A = powf(10.0f, db / 40.0f), w = 6.2831853f * hz / fs, cw = cosf(w), sw = sinf(w);
    const float al = sw * 0.5f * sqrtf(2.0f), sA = 2.0f * sqrtf(A) * al;
    float b0, b1, b2, a0, a1, a2;
    if (!high) {
        b0 = A * ((A + 1) - (A - 1) * cw + sA); b1 = 2 * A * ((A - 1) - (A + 1) * cw); b2 = A * ((A + 1) - (A - 1) * cw - sA);
        a0 = (A + 1) + (A - 1) * cw + sA;       a1 = -2 * ((A - 1) + (A + 1) * cw);    a2 = (A + 1) + (A - 1) * cw - sA;
    } else {
        b0 = A * ((A + 1) + (A - 1) * cw + sA); b1 = -2 * A * ((A - 1) + (A + 1) * cw); b2 = A * ((A + 1) + (A - 1) * cw - sA);
        a0 = (A + 1) - (A - 1) * cw + sA;       a1 = 2 * ((A - 1) - (A + 1) * cw);      a2 = (A + 1) - (A - 1) * cw - sA;
    }
    q.b0 = b0 / a0; q.b1 = b1 / a0; q.b2 = b2 / a0; q.a1 = a1 / a0; q.a2 = a2 / a0; q.on = true;
    return q;
}
static SpkBq spkBqHp(float hz, float Q, float fs) {   // RBJ's high-pass
    SpkBq q{};
    const float w = 6.2831853f * hz / fs, cw = cosf(w), al = sinf(w) / (2.0f * Q), a0 = 1.0f + al;
    q.b0 = (1.0f + cw) * 0.5f / a0; q.b1 = -(1.0f + cw) / a0; q.b2 = q.b0;
    q.a1 = -2.0f * cw / a0;         q.a2 = (1.0f - al) / a0;
    q.on = true;
    return q;
}
static SpkBq outEqMake(const AudioOutEq& e, int k, float fs) {   // stage k of an output's EQ (off: an identity marked off)
    const SpkBq off{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, false};
    if (!e.on) return off;
    switch (k) {
        case 0: case 1: return e.hpHz < 20.0f ? off : spkBqHp(e.hpHz, k == 0 ? 0.5412f : 1.3066f, fs);   // (a 4th order's two Qs)
        case 2:  return spkBqShelf(e.loDb, e.loHz, false, fs);
        case 3:  return spkBqPeak(e.midDb, e.midHz, e.midQ, fs);
        case 4:  return e.hiQ <= 0.0f ? spkBqShelf(e.hiDb, e.hiHz, true, fs) : spkBqPeak(e.hiDb, e.hiHz, e.hiQ, fs);   // (hiQ 0: a high shelf)
        default: return spkBqShelf(e.shDb, e.shHz, true, fs);
    }
}
void audioOutEqSet(int which, const AudioOutEq& e) {   // (the UI's thread; the audio task makes the coefficients at the next block)
    g_outEq[which & 1] = e;
    g_spkEqGen.fetch_add(1, std::memory_order_release);
}
void audioOutEqAB(bool bypass) { g_outEqAB.store(bypass, std::memory_order_relaxed); }
bool audioOutEqABOn() { return g_outEqAB.load(std::memory_order_relaxed); }
int  audioOutEqLive() {   // which output's EQ plays now: 0 the speaker's, 1 the jack's
    return g_spkEqSpeaker.load(std::memory_order_relaxed) ? 0 : 1;
}
void audioSpkCalBypass(bool on) { g_spkCalBypass.store(on, std::memory_order_relaxed); }
float audioSpkProtHpHz() { return g_outEq[0].on ? g_outEq[0].hpHz : 0.0f; }
static float spkBqDb(const SpkBq& q, float c1, float s1, float c2, float s2) {
    const float nr = q.b0 + q.b1 * c1 + q.b2 * c2, ni = -(q.b1 * s1 + q.b2 * s2);
    const float dr = 1.0f + q.a1 * c1 + q.a2 * c2, di = -(q.a1 * s1 + q.a2 * s2);
    return 10.0f * log10f((nr * nr + ni * ni) / (dr * dr + di * di));
}
float audioOutEqResponseDb(int which, float hz) {   // an output's own EQ at hz
    const float fs = (float)kSampleRate, w = 6.2831853f * hz / fs;
    const float c1 = cosf(w), s1 = sinf(w), c2 = cosf(2.0f * w), s2 = sinf(2.0f * w);
    float out = 0.0f;
    for (int k = 0; k < kOutEqStages; k++) { const SpkBq q = outEqMake(g_outEq[which & 1], k, fs); if (q.on) out += spkBqDb(q, c1, s1, c2, s2); }
    return out;
}
float audioSpkProtResponseDb(float hz) { return audioOutEqResponseDb(0, hz); }   // the speaker's own EQ (MODE_HPCAL's fit counts it)
float audioSpkEqResponseDb(const float* db, float hz) {   // the speaker's whole EQ at hz (the UI's fit and its curve), the same filters
    const float fs = (float)kSampleRate, w = 6.2831853f * hz / fs;
    const float c1 = cosf(w), s1 = sinf(w), c2 = cosf(2.0f * w), s2 = sinf(2.0f * w);
    float out = audioSpkProtResponseDb(hz);
    for (int b = 0; b < SPK_EQ_BANDS; b++) {
        const SpkBq q = spkBqMake(db[b], audioSpkEqBandHz(b), fs);
        if (q.on) out += spkBqDb(q, c1, s1, c2, s2);
    }
    return out;
}
void audioSpkEqSet(const float* db, bool on) {
    for (int b = 0; b < SPK_EQ_BANDS; b++) g_spkEqDbPost[b] = db[b];
    g_spkEqGen.fetch_add(1, std::memory_order_release);
    g_spkEqOn.store(on, std::memory_order_relaxed);
}
void audioSpkEqSpeaker(bool speakerOn) { g_spkEqSpeaker.store(speakerOn, std::memory_order_relaxed); }
// In IRAM, both channels in one pass (2026-12-17: from the flash, one channel at a time, ~20 stages cost ~190 us a block on the board,
// in every mode; the same arithmetic per channel, so the same output)
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
__attribute__((noinline)) IRAM_ATTR
#endif
static void eqRun(int16_t *stereo, int frames, SpkBq* bq, float (*z)[2][2], int n0, int nst) {   // the stages n0..nst-1 that are on
    bool any = false;
    for (int b = n0; b < nst; b++) any |= bq[b].on;
    if (!any) return;
    float x[2 * 128];
    for (int i0 = 0; i0 < frames; i0 += 128) {
        const int n = frames - i0 < 128 ? frames - i0 : 128;
        const int16_t *src = stereo + 2 * i0;
        for (int i = 0; i < 2 * n; i++) x[i] = (float)src[i];
        for (int b = n0; b < nst; b++) {
            const SpkBq &q = bq[b];
            if (!q.on) continue;
            const float b0 = q.b0, b1 = q.b1, b2 = q.b2, a1 = q.a1, a2 = q.a2;
            float l1 = z[b][0][0], l2 = z[b][0][1], r1 = z[b][1][0], r2 = z[b][1][1];
            for (int i = 0; i < 2 * n; i += 2) {
                const float il = x[i], yl = b0 * il + l1;
                l1 = b1 * il - a1 * yl + l2;
                l2 = b2 * il - a2 * yl;
                x[i] = yl;
                const float ir = x[i + 1], yr = b0 * ir + r1;
                r1 = b1 * ir - a1 * yr + r2;
                r2 = b2 * ir - a2 * yr;
                x[i + 1] = yr;
            }
            z[b][0][0] = l1; z[b][0][1] = l2; z[b][1][0] = r1; z[b][1][1] = r2;
        }
        int16_t *dst = stereo + 2 * i0;
        for (int i = 0; i < 2 * n; i++) { const float v = x[i]; dst[i] = (int16_t)(v > 32767.0f ? 32767.0f : (v < -32768.0f ? -32768.0f : v)); }
    }
}
// MONO (PARAM's CANAUX): the left side alone, the right one its copy, the right states the left ones' (a switch back: seamless)
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
__attribute__((noinline)) IRAM_ATTR
#endif
static void eqRunMono(int16_t *stereo, int frames, SpkBq* bq, float (*z)[2][2], int n0, int nst) {
    bool any = false;
    for (int b = n0; b < nst; b++) any |= bq[b].on;
    if (!any) return;
    float x[128];
    for (int i0 = 0; i0 < frames; i0 += 128) {
        const int n = frames - i0 < 128 ? frames - i0 : 128;
        const int16_t *src = stereo + 2 * i0;
        for (int i = 0; i < n; i++) x[i] = (float)src[2 * i];
        for (int b = n0; b < nst; b++) {
            const SpkBq &q = bq[b];
            if (!q.on) continue;
            const float b0 = q.b0, b1 = q.b1, b2 = q.b2, a1 = q.a1, a2 = q.a2;
            float l1 = z[b][0][0], l2 = z[b][0][1];
            for (int i = 0; i < n; i++) {
                const float il = x[i], yl = b0 * il + l1;
                l1 = b1 * il - a1 * yl + l2;
                l2 = b2 * il - a2 * yl;
                x[i] = yl;
            }
            z[b][0][0] = z[b][1][0] = l1; z[b][0][1] = z[b][1][1] = l2;
        }
        int16_t *dst = stereo + 2 * i0;
        for (int i = 0; i < n; i++) { const float v = x[i]; dst[2 * i] = dst[2 * i + 1] = (int16_t)(v > 32767.0f ? 32767.0f : (v < -32768.0f ? -32768.0f : v)); }
    }
}
static void applySpeakerEq(int16_t *stereo, int frames) {
    const uint32_t gen = g_spkEqGen.load(std::memory_order_acquire);
    if (gen != g_spkEqGenUsed || g_spkEqRateUsed != (float)kSampleRate) {
        g_spkEqGenUsed = gen; g_spkEqRateUsed = (float)kSampleRate;
        const float fs = (float)kSampleRate;
        auto put = [](SpkBq& d, float (*zz)[2], const SpkBq& s) { const bool was = d.on; d = s; if (!was && d.on) memset(zz, 0, sizeof(float) * 4); };
        for (int b = 0; b < SPK_EQ_BANDS; b++) put(g_spkBq[b], g_spkZ[b], spkBqMake(g_spkEqDbPost[b], audioSpkEqBandHz(b), fs));
        for (int k = 0; k < kOutEqStages; k++) {
            put(g_spkBq[SPK_EQ_BANDS + k], g_spkZ[SPK_EQ_BANDS + k], outEqMake(g_outEq[0], k, fs));
            put(g_jackBq[k], g_jackZ[k], outEqMake(g_outEq[1], k, fs));
        }
    }
    if (g_spkCalBypass.load(std::memory_order_relaxed) || g_outEqAB.load(std::memory_order_relaxed) || g_outEqTestOff.load(std::memory_order_relaxed)) return;
    // the two sides equal, samples and filter states (FM1, the DX7, a centred kit without a stereo FX): one computed, bit for bit the same
    auto same = [&](float (*z)[2][2], int nst) {
        const uint32_t *w = reinterpret_cast<const uint32_t *>(stereo);
        for (int i = 0; i < frames; i++) if ((w[i] & 0xFFFFu) != (w[i] >> 16)) return false;
        for (int b = 0; b < nst; b++) if (memcmp(z[b][0], z[b][1], sizeof z[b][0])) return false;
        return true;
    };
    const bool jackOnly = !g_spkEqSpeaker.load(std::memory_order_relaxed);
    auto run = g_monoBlk || same(jackOnly ? g_jackZ : g_spkZ, jackOnly ? kOutEqStages : kSpkStages) ? eqRunMono : eqRun;
    if (!g_spkEqSpeaker.load(std::memory_order_relaxed)) { run(stereo, frames, g_jackBq, g_jackZ, 0, kOutEqStages); return; }   // JACK SEUL
    run(stereo, frames, g_spkBq, g_spkZ, g_spkEqOn.load(std::memory_order_relaxed) ? 0 : SPK_EQ_BANDS, kSpkStages);
}

// the calibration's signals
static std::atomic<int> g_calKind{0};                  // 0 none, 1 a sine, 2 a pink noise
static std::atomic<float> g_calHz{1000.0f}, g_calDb{-18.0f};
static float g_calPh = 0.0f, g_calCur = 0.0f;          // the sine's phase, the level glided to
static float g_calHzCur = 0.0f;                        // the sine's frequency now: a new one waits until the level has faded out (2026-12-15)
static float g_calPk[7] = {};                          // the pink noise's filter (Paul Kellet's)
static uint32_t g_calRng = 22222u;
// The metronome's click (2026-12-23, the owner: "même à 100%, on entend pas le métronome": it was DRUMS's closed hat at 0.4, short,
// under the DRUMS track's gain): a 1.2 kHz beep (the 1: 1.8 kHz) decaying over ~30 ms, mixed after the punch (a held loop does not
// replay it), through the speaker's EQ, x the master volume; level 0..100 % -> up to half of full scale
static std::atomic<int> g_metroReq{0};   // 0 none, else the level 1..100, +1000 the bar's 1
static float g_metroC = 0, g_metroS = 0, g_metroK = 0, g_metroAmp = 0, g_metroDec = 0;
void audioMetroClick(float level, bool one) {
    int l = (int)(level * 100.0f + 0.5f); if (l < 1) return; if (l > 100) l = 100;
    g_metroReq.store(l + (one ? 1000 : 0), std::memory_order_release);
}
static void applyMetro(int16_t *stereo, int frames) {
    const int req = g_metroReq.exchange(0, std::memory_order_acquire);
    if (req) {
        const bool one = req >= 1000;
        const float hz = one ? 1800.0f : 1200.0f;
        g_metroK = 2.0f * sinf(3.14159265f * hz / (float)kSampleRate);   // (a magic-circle oscillator: no sinf a sample)
        g_metroC = 1.0f; g_metroS = 0.0f;
        float vol = g_volReal.load(std::memory_order_relaxed) * (1.0f / 0.7f); if (vol > 2.0f) vol = 2.0f;
        g_metroAmp = (float)(req % 1000) * 0.01f * 16000.0f * vol * (one ? 1.0f : 0.8f);
        g_metroDec = expf(-1.0f / (0.03f * (float)kSampleRate));
    }
    if (g_metroAmp < 1.0f) return;
    for (int i = 0; i < frames; i++) {
        g_metroC -= g_metroK * g_metroS; g_metroS += g_metroK * g_metroC;
        const float v = g_metroS * g_metroAmp; g_metroAmp *= g_metroDec;
        for (int c = 0; c < 2; c++) {
            int32_t o = stereo[2 * i + c] + (int32_t)v;
            stereo[2 * i + c] = (int16_t)(o > 32767 ? 32767 : (o < -32768 ? -32768 : o));
        }
    }
}
void audioCalTone(int kind, float hz, float dbfs) {
    g_calHz.store(hz, std::memory_order_relaxed);
    g_calDb.store(dbfs, std::memory_order_relaxed);
    g_calKind.store(kind, std::memory_order_release);
}
static void applyCalTone(int16_t *stereo, int frames) {
    const int kind = g_calKind.load(std::memory_order_acquire);
    if (!kind && g_calCur < 1.0f) return;
    const float vol = g_volReal.load(std::memory_order_relaxed) * (1.0f / 0.7f);
    const float target = kind ? 32767.0f * powf(10.0f, g_calDb.load(std::memory_order_relaxed) / 20.0f) * (vol > 2.0f ? 2.0f : vol) : 0.0f;
    // a new frequency (the sweep's next point): the tone fades out, changes, fades in, a clean beep each (2026-12-15, the owner: "le test
    // est fait avec des sons bizarres": the sine jumped from one point to the next while sounding)
    const float hzReq = g_calHz.load(std::memory_order_relaxed);
    if (kind != 1 || g_calCur < 2.0f) { if (g_calHzCur != hzReq) g_calPh = 0.0f; g_calHzCur = hzReq; }
    const bool swap = kind == 1 && g_calHzCur != hzReq;
    const float inc = g_calHzCur / (float)kSampleRate;
    const float glide = 1.0f - expf(-1.0f / (0.005f * (float)kSampleRate));   // 5 ms
    for (int i = 0; i < frames; i++) {
        g_calCur += ((swap ? 0.0f : target) - g_calCur) * glide;
        float v;
        if (kind == 2) {
            g_calRng = g_calRng * 1664525u + 1013904223u;
            const float w = ((float)(int32_t)g_calRng) * (1.0f / 2147483648.0f);
            float *b = g_calPk;
            b[0] = 0.99886f * b[0] + w * 0.0555179f; b[1] = 0.99332f * b[1] + w * 0.0750759f; b[2] = 0.96900f * b[2] + w * 0.1538520f;
            b[3] = 0.86650f * b[3] + w * 0.3104856f; b[4] = 0.55000f * b[4] + w * 0.5329522f; b[5] = -0.7616f * b[5] - w * 0.0168980f;
            v = (b[0] + b[1] + b[2] + b[3] + b[4] + b[5] + b[6] + w * 0.5362f) * 0.11f;   // (~ the sine's RMS at the same level)
            b[6] = w * 0.115926f;
        } else {
            v = sinf(6.2831853f * g_calPh);
            g_calPh += inc; if (g_calPh >= 1.0f) g_calPh -= 1.0f;
        }
        const float s = v * g_calCur;
        const int16_t o = (int16_t)(s > 32767.0f ? 32767.0f : (s < -32768.0f ? -32768.0f : s));
        stereo[2 * i] = stereo[2 * i + 1] = o;
    }
}

// the measure at the input
static std::atomic<uint32_t> g_calMReq{0};
static uint32_t g_calMSeen = 0;
static float g_calMHz = 1000.0f; static int g_calMSettleMs = 150;
static double g_calMI = 0, g_calMQ = 0, g_calMSq = 0, g_calMPh = 0;
// the 2nd and 3rd harmonics, correlated in the same pass (2026-12-15, the owner wants the report read: a speaker that buzzes or distorts)
static double g_calMI2 = 0, g_calMQ2 = 0, g_calMI3 = 0, g_calMQ3 = 0;
static float g_calMH2 = -120.0f, g_calMH3 = -120.0f, g_calMRes = -120.0f;   // dBFS, dBFS, the rest (all but the tone) in dBFS
static int g_calMSkip = 0, g_calMN = 0, g_calMLen = 0;
static std::atomic<bool> g_calMDone{false}, g_calMActive{false};
static float g_calMTone = -120.0f, g_calMRms = -120.0f;
static int32_t g_calMPk = 0; static float g_calMPkDb = -120.0f;   // the input's peak over the measure (an overload, 2026-12-15)
float audioCalMeasurePeakDb() { return g_calMPkDb; }
void audioCalMeasureHarm(float *h2Db, float *h3Db, float *restDb) { *h2Db = g_calMH2; *h3Db = g_calMH3; *restDb = g_calMRes; }
void audioCalMeasureStart(float hz, int settleMs) {
    g_calMDone.store(false, std::memory_order_relaxed);
    g_calMHz = hz; g_calMSettleMs = settleMs;
    g_calMActive.store(true, std::memory_order_relaxed);
    g_calMReq.fetch_add(1, std::memory_order_release);
}
bool audioCalMeasureGet(float *toneDb, float *rmsDb) {
    if (!g_calMDone.load(std::memory_order_acquire)) return false;
    *toneDb = g_calMTone; *rmsDb = g_calMRms;
    return true;
}
static void calMeasureBlock(const int16_t *in, int frames) {   // from audioInputBlock()
    if (!g_calMActive.load(std::memory_order_relaxed)) return;
    const uint32_t req = g_calMReq.load(std::memory_order_acquire);
    if (req != g_calMSeen) {
        g_calMSeen = req;
        g_calMI = g_calMQ = g_calMSq = g_calMPh = 0; g_calMN = 0; g_calMPk = 0;
        g_calMI2 = g_calMQ2 = g_calMI3 = g_calMQ3 = 0;
        g_calMSkip = g_calMSettleMs * kSampleRate / 1000;
        g_calMLen = kSampleRate / 4;                                    // 250 ms
    }
    if (g_calMDone.load(std::memory_order_relaxed)) return;
    const double inc = 6.283185307179586 * (double)g_calMHz / (double)kSampleRate;
    for (int i = 0; i < frames; i++) {
        if (g_calMSkip > 0) { g_calMSkip--; continue; }
        const double x = 0.5 * ((double)in[2 * i] + (double)in[2 * i + 1]);
        { const int32_t a = in[2 * i] < 0 ? -in[2 * i] : in[2 * i], b = in[2 * i + 1] < 0 ? -in[2 * i + 1] : in[2 * i + 1]; if (a > g_calMPk) g_calMPk = a; if (b > g_calMPk) g_calMPk = b; }
        const double c1 = cos(g_calMPh), s1 = sin(g_calMPh);
        g_calMI += x * c1; g_calMQ += x * s1; g_calMSq += x * x;
        const double c2 = c1 * c1 - s1 * s1, s2 = 2.0 * s1 * c1;           // 2 ph, 3 ph from ph (no more cos / sin)
        g_calMI2 += x * c2; g_calMQ2 += x * s2;
        g_calMI3 += x * (c2 * c1 - s2 * s1); g_calMQ3 += x * (s2 * c1 + c2 * s1);
        g_calMPh += inc; if (g_calMPh > 6.283185307179586) g_calMPh -= 6.283185307179586;
        if (++g_calMN >= g_calMLen) {
            const double amp = 2.0 * sqrt(g_calMI * g_calMI + g_calMQ * g_calMQ) / g_calMN;
            const double rms = sqrt(g_calMSq / g_calMN);
            g_calMTone = amp > 0.01 ? (float)(20.0 * log10(amp / 32768.0)) : -120.0f;
            g_calMRms = rms > 0.01 ? (float)(20.0 * log10(rms / 32768.0)) : -120.0f;
            g_calMPkDb = g_calMPk > 0 ? (float)(20.0 * log10(g_calMPk / 32768.0)) : -120.0f;
            auto hdb = [](double i, double q, int n, bool ok) {
                const double a = 2.0 * sqrt(i * i + q * q) / n;
                return ok && a > 0.01 ? (float)(20.0 * log10(a / 32768.0)) : -120.0f;
            };
            g_calMH2 = hdb(g_calMI2, g_calMQ2, g_calMN, 2.0 * g_calMHz < 0.45 * kSampleRate);
            g_calMH3 = hdb(g_calMI3, g_calMQ3, g_calMN, 3.0 * g_calMHz < 0.45 * kSampleRate);
            {   // the rest: the whole power minus the tone's (a sine's power = amp^2 / 2): noise, harmonics, rattle
                const double rest = g_calMSq / g_calMN - 0.5 * amp * amp;
                g_calMRes = rest > 1e-4 ? (float)(10.0 * log10(rest / (32768.0 * 32768.0))) : -120.0f;
            }
            g_calMActive.store(false, std::memory_order_relaxed);
            g_calMDone.store(true, std::memory_order_release);
            return;
        }
    }
}

// The input processed only while something uses it (2026-12-18, measured in GENE with the bridge's "prof": ~75 us of every 1451 us
// block, in every mode): the UI says when a mode / a recording wants it (audioInputUse()); the monitor, a recording of the input, DUO and
// RACK's IN keep it on whatever the UI says.
static std::atomic<bool> g_inUse{true};
void audioInputUse(bool on) { g_inUse.store(on, std::memory_order_relaxed); }
extern "C" void audioInputBlock(const int16_t *in, int frames) {
    calMeasureBlock(in, frames > 256 ? 256 : frames);   // (MODE_HPCAL's measure)
    PR_BEGIN;
    struct PrEnd { uint32_t &t; ~PrEnd() { g_prCyc[PR_IN] += prNow() - t; } } prEnd{prT};
    if (frames > 256) frames = 256;
    if (g_lnOn.load(std::memory_order_relaxed)) lnBlock(in, frames);   // LIGNES: the two inputs, their FX (none of the rest needed)
    if (!g_inUse.load(std::memory_order_relaxed) && !g_inMonQ12.load(std::memory_order_relaxed) && !g_duoOn.load(std::memory_order_relaxed) &&
        !g_rackInput.load(std::memory_order_relaxed) && !(g_recOn.load(std::memory_order_relaxed) && g_recSrc.load(std::memory_order_relaxed) == 0)) {
        g_inFrames = 0;
        g_inPeak.store(0, std::memory_order_relaxed);
        return;
    }
    const uint8_t ch = g_inChan.load(std::memory_order_relaxed);
    int32_t pk = g_inPeak.load(std::memory_order_relaxed);
    const bool rec = g_recOn.load(std::memory_order_relaxed) && g_recRing && g_recSrc.load(std::memory_order_relaxed) == 0;
    const uint8_t recCh = g_recCh.load(std::memory_order_relaxed);
    uint32_t h = g_recHead.load(std::memory_order_relaxed);
    const uint32_t t = g_recTail.load(std::memory_order_acquire);
    const int32_t gq = g_inGainQ8.load(std::memory_order_relaxed);
    const int32_t tq = g_inToneQ15.load(std::memory_order_relaxed);
    const uint32_t sw = g_scopeW.load(std::memory_order_relaxed);
    const float gthr = g_gateThr.load(std::memory_order_relaxed), gfloor = g_gateFloor.load(std::memory_order_relaxed);
    const float gauto = g_gateAuto.load(std::memory_order_relaxed);
    {   // a gain changed: the noise's estimate scaled with it
        const float sc = g_nfScale.exchange(1.0f, std::memory_order_relaxed);
        if (sc != 1.0f) { g_nf *= sc; for (int k = 0; k < kNfHist; k++) g_nfHist[k] *= sc; }
    }
    const float gthrE = gthr > 0.0f && gauto > 0.0f && g_nf * gauto > gthr ? g_nf * gauto : gthr;
    // a GATE, not an expander (2026-12-10, the owner: "le noise limiteur de sample modifie le volume en live": the ratio-4 expander under
    // the threshold lowered a soft sound ~4..10 dB and followed its dynamics): open = gain 1 exactly; it opens over gthrE, closes once the
    // follower stays under gthrC for kGtHoldMs (hysteresis: a sound fading stays whole), then the gain falls to the floor over ~60 ms
    const float gthrC = gthrE * 0.5f > (g_nf < gthrE * 0.85f ? g_nf : gthrE * 0.85f) ? gthrE * 0.5f : (g_nf < gthrE * 0.85f ? g_nf : gthrE * 0.85f);
    const int32_t holdN = (int32_t)(kSampleRate * 0.12f);
    float nzPre = 0.0f, nzPost = 0.0f;   // (the block's sums: the S3 has no double FPU)
    int zeros = 0;                       // frames of digital silence (the board pads a short DMA read with zeros)
    float blkPk = 0.0f;
    for (int i = 0; i < frames; i++) {
        if ((in[2 * i] | in[2 * i + 1]) == 0) zeros++;
        int32_t s = ch == 0 ? in[2 * i] : ch == 1 ? in[2 * i + 1] : ((int32_t)in[2 * i] + in[2 * i + 1]) >> 1;
        s = (s * gq) >> 8;
        {   // the noise: the high-pass, then the gate
            const float x = (float)s;
            g_hpY = kInHpPole * (g_hpY + x - g_hpX); g_hpX = x;            // (1 - 2 pi 60 / 44100)
            float y = g_hpY;
            const float a = y < 0.0f ? -y : y;
            nzPre += y * y;
            if (a > blkPk) blkPk = a;
            if (gthr > 0.0f) {
                g_gateEnv = a > g_gateEnv ? g_gateEnv + (a - g_gateEnv) * kGtUp : g_gateEnv * kGtDownPole;   // 0.5 ms up, 60 ms down
                if (g_gateEnv >= gthrE) { g_gateOpen = true; g_gateHold = holdN; }
                else if (g_gateEnv >= gthrC) g_gateHold = holdN;
                else if (g_gateHold > 0) g_gateHold--;
                else g_gateOpen = false;
                const float tg = g_gateOpen ? 1.0f : gfloor;
                g_gateG += (tg - g_gateG) * (tg > g_gateG ? kGtOpen : kGtClose);                          // 1 ms open, 60 ms close
                y *= g_gateG;
            } else { g_gateG = 1.0f; g_gateOpen = true; g_gateHold = 0; }
            nzPost += y * y;
            s = (int32_t)(y < 0.0f ? y - 0.5f : y + 0.5f);
        }
        if (s > 32767) s = 32767; else if (s < -32768) s = -32768;
        g_inBlk[i] = (int16_t)s;
        if (g_scope) g_scope[(sw + (uint32_t)i) & (kScopeN - 1)] = (int16_t)s;
        if (tq) { g_inTone1 += ((s - g_inTone1) * tq) >> 15; g_inTone2 += ((g_inTone1 - g_inTone2) * tq) >> 15; g_inMonBlk[i] = (int16_t)g_inTone2; }
        else g_inMonBlk[i] = (int16_t)s;
        const int32_t a = s < 0 ? -s : s;
        if (a > pk) pk = a;
        if (rec) {
            if (h - t < g_recCapF) {
                if (recCh == 1) g_recRing[h % g_recCapF] = (int16_t)s;
                else {   // stereo: each ADC channel its own gain and high-pass, the gate's gain shared (both channels picked), else s twice
                    int16_t* d = g_recRing + (size_t)(h % g_recCapF) * 2;
                    if (ch == 2) {
                        for (int c = 0; c < 2; c++) {
                            const float x = (float)((in[2 * i + c] * gq) >> 8);
                            g_hpS[c][1] = kInHpPole * (g_hpS[c][1] + x - g_hpS[c][0]); g_hpS[c][0] = x;
                            const float y = g_hpS[c][1] * g_gateG;
                            int32_t v = (int32_t)(y < 0.0f ? y - 0.5f : y + 0.5f);
                            d[c] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
                        }
                    } else d[0] = d[1] = (int16_t)s;
                }
                h++;
            }
            else g_recLost.fetch_add(1, std::memory_order_relaxed);
        }
    }
    // the noise's estimate (see g_nf), a window every half second
    if (blkPk > g_nfWinPk) g_nfWinPk = blkPk;
    g_nfWinN += (uint32_t)frames; g_nfWinZ += (uint32_t)zeros;
    if (rec) { g_nfWinPk = 0.0f; g_nfWinN = 0; g_nfWinZ = 0; }   // (recording: the take's sound is not the noise)
    else if (g_nfWinN >= (uint32_t)(kSampleRate / 2)) {
        if (g_nfWinZ * 8 < g_nfWinN * 7) {   // (zeros do not raise a peak: only a window almost all padding is skipped)
            g_nfHist[g_nfHistN % kNfHist] = g_nfWinPk < 2.0f ? 2.0f : g_nfWinPk;
            g_nfHistN++;
            const int n = g_nfHistN < (uint32_t)kNfHist ? (int)g_nfHistN : kNfHist;
            float m = g_nfHist[0];
            for (int k = 1; k < n; k++) if (g_nfHist[k] < m) m = g_nfHist[k];
            g_nf = m * 1.25f;   // (the minimum of 24 peaks sits under the noise's usual peak: its bias)
        }
        g_nfWinPk = 0.0f; g_nfWinN = 0; g_nfWinZ = 0;
    }
    g_nzPre += nzPre; g_nzPost += nzPost; g_nzN += (uint32_t)frames;
    if (g_nzN >= (uint32_t)kSampleRate) {   // a second: the RMS published
        g_nzPreQ.store((uint32_t)(sqrt(g_nzPre / g_nzN) * 100.0), std::memory_order_relaxed);
        g_nzPostQ.store((uint32_t)(sqrt(g_nzPost / g_nzN) * 100.0), std::memory_order_relaxed);
        g_nzPre = g_nzPost = 0.0; g_nzN = 0;
    }
    g_inFrames = frames;
    grnRecBlock(g_inBlk, frames);   // GRANU: the input into its buffer (REC)
    if (g_rackInput.load(std::memory_order_relaxed)) grv::grvInputPush(g_inBlk, frames);   // RACK's IN
    g_scopeW.store(sw + (uint32_t)frames, std::memory_order_release);
    g_inPeak.store(pk, std::memory_order_relaxed);
    if (rec) g_recHead.store(h, std::memory_order_release);
    if (g_duoOn.load(std::memory_order_relaxed)) duoBlock(in, frames);
}
void audioInputSetMonitor(float gain) { g_inMonQ12.store((int32_t)(gain * 4096.0f), std::memory_order_relaxed); }
void audioInputSetGain(float g) { g_inGainQ8.store((int32_t)lroundf((g < 1.0f ? 1.0f : g > 64.0f ? 64.0f : g) * 256.0f), std::memory_order_relaxed); }
void audioInputSetTone(float hz) {
    g_inToneQ15.store(hz <= 0.0f ? 0 : (int32_t)lroundf((1.0f - expf(-6.2831853f * hz / (float)kSampleRate)) * 32767.0f), std::memory_order_relaxed);
}
void audioInputSetGate(float thr, float floorGain) {
    g_gateFloor.store(floorGain < 0.0f ? 0.0f : floorGain > 1.0f ? 1.0f : floorGain, std::memory_order_relaxed);
    g_gateThr.store(thr > 0.0f ? thr : 0.0f, std::memory_order_relaxed);
}
void audioInputSetGateAuto(float mult) { g_gateAuto.store(mult > 0.0f ? mult : 0.0f, std::memory_order_relaxed); }
// a gain raised: the estimate raised with it; lowered: kept (the next quieter window takes the real one at once; scaled down it could
// land under the real noise, the ADC's own noise does not follow the PGA, and never rise again)
void audioInputNoiseScale(float k) { if (k > 1.0f) g_nfScale.store(g_nfScale.load(std::memory_order_relaxed) * k, std::memory_order_relaxed); }
float audioInputNoiseFloor() { return g_nf; }
float audioInputNoise(bool gated) { return (float)(gated ? g_nzPostQ : g_nzPreQ).load(std::memory_order_relaxed) / 100.0f; }
void audioInputSetChannel(uint8_t ch) { g_inChan.store(ch > 2 ? 2 : ch, std::memory_order_relaxed); }
void audioInputScope(int16_t *out, int n) {   // the last n samples of the input, oldest first (n <= 2048)
    if (n > (int)kScopeN) n = (int)kScopeN;
    if (!g_scope) { memset(out, 0, (size_t)n * 2); return; }
    const uint32_t w = g_scopeW.load(std::memory_order_acquire);
    for (int i = 0; i < n; i++) out[i] = g_scope[(w - (uint32_t)n + (uint32_t)i) & (kScopeN - 1)];
}
int  audioInputPeak() { return (int)g_inPeak.exchange(0, std::memory_order_relaxed); }
void recAlloc() {   // audioInit(), before the arena (HWV2: the device's input)
    if (!g_duoHist) { g_duoHist = (uint8_t*)smpBigAlloc(2 * kDuoHistN); if (g_duoHist) memset(g_duoHist, 0, 2 * kDuoHistN); }
    if (!g_scope) { g_scope = (int16_t *)smpBigAlloc(kScopeN * sizeof(int16_t)); if (g_scope) memset(g_scope, 0, kScopeN * sizeof(int16_t)); }
    if (g_recRing) return;
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    g_recRing = (int16_t *)heap_caps_malloc(kRecRing * sizeof(int16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
    g_recRing = (int16_t *)malloc(kRecRing * sizeof(int16_t));
#endif
    Serial.printf("[MICRO] record ring %s\n", g_recRing ? "ready (32 KB)" : "FAILED");
    psramMark("micro rec");
}
bool audioRecStart(uint8_t ch) {
    ch = ch == 2 ? 2 : 1;
    if (ch == 2 && g_recRing && g_recRingN < kRecRingSt && !g_recOn.load()) {   // the first stereo take: the ring grown (kept; no take runs)
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        int16_t* r = (int16_t *)heap_caps_malloc(kRecRingSt * sizeof(int16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
        int16_t* r = (int16_t *)malloc(kRecRingSt * sizeof(int16_t));
#endif
        if (r) { int16_t* old = g_recRing; g_recRing = r; g_recRingN = kRecRingSt; free(old); }
        else Serial.println("[REC] stereo: no 64 KB of PSRAM, the ring holds 0.18 s");
    }
    if (!g_recRing) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        g_recRing = (int16_t *)heap_caps_malloc(kRecRing * sizeof(int16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
        g_recRing = (int16_t *)malloc(kRecRing * sizeof(int16_t));
#endif
        if (!g_recRing) return false;
    }
    if (g_recOn.load() && ch != g_recCh.load()) return false;   // (another take runs in the other format: one ring)
    g_recCh.store(ch);
    g_recCapF = g_recRingN / ch;
    g_hpS[0][0] = g_hpS[0][1] = g_hpS[1][0] = g_hpS[1][1] = 0.0f;
    g_recTail.store(g_recHead.load()); g_recLost.store(0);
    g_recOn.store(true);
    return true;
}
void audioRecStop() { g_recOn.store(false); }
uint8_t audioRecChannels() { return g_recCh.load(); }
void audioRecSource(uint8_t src) { g_recSrc.store(src ? 1 : 0); }
// ---- The tracks of a recorded loop (2026-12-24, the owner: "pour le mode d'enregistrement X2 de B1, si jamais il y a plusieurs pistes, je
// veux qu'il y ai un .wav master, et un .wav par pistes jouées") ----
// While the output records (src 1), each block's MASTER buses are summed mono from their sources' blocks, before the master FX (a track =
// its own sound, its MASTER gain and the volume in it, after a mode routed into RACK is taken out), and each bus's last sound kept
// (mixPeakKeep(), always: audioRecStemActive()). audioRecStemsStart(mask) adds the chosen buses to the record ring: written frame by frame with the master's
// sample, at the same index, so a track and the master stay aligned to the sample (one head, one tail). The Pads engine renders the drums
// and the sample keys together: its block goes to SAMPLES when only sample keys sound, else to DRUMS.
static q15 (*g_stemBlk)[kBlock] = nullptr;               // [MIX_COUNT] this block's tracks (PSRAM, with the ring; the audio task writes it)
static std::atomic<uint16_t> g_stemPk[MIX_COUNT] = {};    // each track's peak since audioRecStemsStart()
static int16_t* g_stemRing = nullptr;                     // [g_stemCap frames][g_stemN]
static uint32_t g_stemCap = 0;
static uint8_t g_stemN = 0, g_stemBus[MIX_COUNT];
static std::atomic<bool> g_stemWant{false};               // loop()'s request
static std::atomic<bool> g_stemOn{false};                 // the audio task's view, taken at a call's start (the ack)
static std::atomic<uint32_t> g_stemGen{0};                // render calls since (loop() waits for one after a change)
// The output recorded (REC, DJ's F4, LOOP's output; 2026-12-24, the owner: "l'audio enregistré via B1 X2 [...] est beaucoup plus faible
// que l'audio original quand on le lit dans SAMPLES"): taken after the master FX and the punch, BEFORE the metronome, the calibration
// tone and the speaker's EQ (a take played back went through the EQ's 480 Hz high-pass twice), at the output's own gain (HWV2's +10 dB)
// and as at volume 100 % (the volume is applied again when it is played: it counted twice), through a limiter of its own.
static float g_recLimEnv = 0.0f;
static float recGain() {   // the output's gain, the master volume taken out (as at 100 %, main.cpp's kVolUnity 0.7)
    const float vr = g_volReal.load(std::memory_order_relaxed);
    const float v = vr > 0.175f ? vr : 0.175f;
    return g_outBoost * (0.7f / v);
}
static void stemBuild(const q15* const (&src)[MIX_COUNT][3][2]) {
    // the output's own gain (HWV2's +10 dB, the jack's boost: the master gets it before its limiter), so the tracks keep the master's levels
    const int32_t og = (int32_t)(g_outBoost * 32768.0f * 4096.0f);   // (the master's gain without its volume: the tracks are taken before the mix's)
    for (int b = 0; b < MIX_COUNT; b++) {
        int32_t pk = 0;
        for (int k = 0; k < kBlock; k++) {
            int32_t m = 0;
            for (int j = 0; j < 3; j++) if (src[b][j][0]) m += (int32_t)src[b][j][0][k] + src[b][j][1][k];
            m = (int32_t)(((int64_t)m * og) >> 13);   // (>> 12 the gain, >> 1 the mono)
            m = m > 32767 ? 32767 : m < -32768 ? -32768 : m;
            g_stemBlk[b][k] = (q15)m;
            const int32_t a = m < 0 ? -m : m;
            if (a > pk) pk = a;
        }
        if (pk > (int32_t)g_stemPk[b].load(std::memory_order_relaxed)) g_stemPk[b].store((uint16_t)pk, std::memory_order_relaxed);
    }
}
uint8_t audioRecStemActive(uint32_t withinMs) {   // the buses heard in the last withinMs
    const uint32_t now = millis();
    uint8_t m = 0;
    for (int b = 0; b < MIX_COUNT; b++) { const uint32_t t = g_stemLastMs[b].load(); if (t && now - t <= withinMs) m |= (uint8_t)(1u << b); }
    return m;
}
static void stemWaitCall() {   // until the audio task has started a render call after a change (100 ms at most)
#ifdef SIMULATOR
    if (g_simVirtualTime) return;   // (the test runner renders between loop()'s passes: no call in flight; its delay() would move the clock)
#endif
    const uint32_t g0 = g_stemGen.load();
    for (int i = 0; i < 100 && g_stemGen.load() - g0 < 2; i++) delay(1);
}
void audioRecStemsStop() {
    if (!g_stemWant.load() && !g_stemRing) return;
    g_stemWant.store(false);
    stemWaitCall();
    free(g_stemRing); g_stemRing = nullptr; g_stemN = 0; g_stemCap = 0;
    free(g_stemBlk); g_stemBlk = nullptr;
}
int audioRecStemsStart(uint8_t mask) {   // loop(): the tracks of mask written with the master from now; the tracks' count (0: none)
    audioRecStemsStop();
    uint8_t n = 0;
    for (int b = 0; b < MIX_COUNT; b++) if (mask & (1u << b)) g_stemBus[n++] = (uint8_t)b;
    if (!n) return 0;
    uint32_t cap = 98304u / (2u * n);                     // 96 KB of PSRAM at most (the board has ~140 KB free in MPC2)
    if (cap > g_recCapF) cap = g_recCapF;
    for (; cap >= 2048 && !g_stemRing; cap /= 2) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        g_stemRing = (int16_t*)heap_caps_malloc((size_t)cap * n * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
        g_stemRing = (int16_t*)malloc((size_t)cap * n * 2);
#endif
        if (g_stemRing) g_stemCap = cap;
    }
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    if (g_stemRing) g_stemBlk = (q15 (*)[kBlock])heap_caps_malloc(sizeof(q15) * MIX_COUNT * kBlock, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
    if (g_stemRing) g_stemBlk = (q15 (*)[kBlock])malloc(sizeof(q15) * MIX_COUNT * kBlock);
#endif
    if (!g_stemRing || !g_stemBlk) { free(g_stemRing); g_stemRing = nullptr; Serial.printf("[REC] tracks: no PSRAM for %d\n", n); return 0; }
    memset(g_stemBlk, 0, sizeof(q15) * MIX_COUNT * kBlock);
    g_stemN = n;
    for (int b = 0; b < MIX_COUNT; b++) g_stemPk[b].store(0);
    g_stemWant.store(true);
    stemWaitCall();
    Serial.printf("[REC] %d tracks with the master, ring %u frames\n", n, (unsigned)g_stemCap);
    return n;
}
void audioRecStemPeakReset() { for (int b = 0; b < MIX_COUNT; b++) g_stemPk[b].store(0); }   // (the loop's start: what came before it is dropped)
int audioRecStemBus(int i) { return i >= 0 && i < g_stemN ? g_stemBus[i] : -1; }
int audioRecStemPeak(int i) { return i >= 0 && i < g_stemN ? (int)g_stemPk[g_stemBus[i]].load() : 0; }
// LOOP's source "SORTIE": the output, mono, after the master FX and the limiter (before the volume's OFF gate). fit: the frames the ring
// takes (counted at the call's start, the tracks written by the frame loop at the same indexes)
static void recOutput(const int16_t *stereo, int frames, uint32_t h, int fit) {
    if (!g_recOn.load(std::memory_order_relaxed) || !g_recRing || g_recSrc.load(std::memory_order_relaxed) != 1) return;
    const float g = recGain() * 0.5f;   // (g_outBoost holds the 1 / 32768: the limiter's units)
    const bool st = g_recCh.load(std::memory_order_relaxed) == 2;
    for (int i = 0; i < fit; i++) {
        const float l = (float)stereo[2 * i] * g, r = (float)stereo[2 * i + 1] * g, m = l + r;
        const float a = st ? (fabsf(l) > fabsf(r) ? fabsf(l) : fabsf(r)) * 2.0f : fabsf(m);   // (stereo: the louder side, at the mono's scale)
        g_recLimEnv += (a - g_recLimEnv) * (a > g_recLimEnv ? kLimAttack : kLimRelease);
        float lg = g_recLimEnv > kLimThresh ? kLimThresh / g_recLimEnv : 1.0f;
        if (a * lg > 0.98f) lg = 0.98f / a;
        if (!st) g_recRing[(h + i) % g_recCapF] = svf_out_f(m * lg);
        else { int16_t* d = g_recRing + (size_t)((h + i) % g_recCapF) * 2; d[0] = svf_out_f(2.0f * l * lg); d[1] = svf_out_f(2.0f * r * lg); }
    }
    if (fit < frames) g_recLost.fetch_add((uint32_t)(frames - fit), std::memory_order_relaxed);
    g_recHead.store(h + (uint32_t)fit, std::memory_order_release);
}
uint32_t audioRecLost() { return g_recLost.load(); }
int audioRecTakeStems(int16_t *out, int16_t *stems, int max) {   // loop(): as audioRecTake(), and the tracks' samples ([frame][track]) when on
    if (!g_recRing) return 0;
    const uint32_t h = g_recHead.load(std::memory_order_acquire);
    uint32_t t = g_recTail.load(std::memory_order_relaxed);
    const bool st = stems && g_stemRing && g_stemOn.load(std::memory_order_acquire);
    int n = 0;
    const uint8_t ch = g_recCh.load(std::memory_order_relaxed);
    while (t != h && n < max) {
        if (ch == 1) out[n] = g_recRing[t % g_recCapF];
        else { const int16_t* d = g_recRing + (size_t)(t % g_recCapF) * 2; out[2 * n] = d[0]; out[2 * n + 1] = d[1]; }
        if (st) memcpy(stems + (size_t)n * g_stemN, g_stemRing + (size_t)(t % g_stemCap) * g_stemN, (size_t)g_stemN * 2);
        n++; t++;
    }
    g_recTail.store(t, std::memory_order_release);
    return n;
}
uint32_t audioRecHead() { return g_recHead.load(std::memory_order_acquire); }   // the frames recorded so far (wraps)
// loop(), the consumer: the frames before `to` dropped (never back, never past the head); the ring's next frame. REC's loop keeps the
// last ones while it waits for its 0/L (project.inc).
uint32_t audioRecDropTo(uint32_t to) {
    const uint32_t h = g_recHead.load(std::memory_order_acquire), t = g_recTail.load(std::memory_order_relaxed);
    if ((int32_t)(to - h) > 0) to = h;
    if ((int32_t)(to - t) <= 0) return t;
    g_recTail.store(to, std::memory_order_release);
    return to;
}
int audioRecTake(int16_t *out, int max) { return audioRecTakeStems(out, nullptr, max); }   // loop(): the samples recorded since the last call (max at most)

// ---- The second core (2026-12-07, the owner: "utiliser correctement l'entièreté du esp32 s3") ----
// Before, core 1 rendered everything and core 0 ran the UI and the card (measured: core 0 idle 45-60 %, a third of it taken by the
// inputs' scan, now ~20 %). "audio2", a task pinned to core 0, takes one job a block from the audio task while the load asks for it
// (g_sideOn, feVoiceGovern()): SIREN / METAL / MACHINE (renderOthers(): their own voices, no Engine, no arena), kicked at the engine
// block's start (feStart()) and waited for after the Engines (feFinish()), which this core renders meanwhile. Measured with a METAL
// pattern: 0.39 -> 0.37 of the block. The FM parts' voices could go too (every other sounding voice; felucca_host.c's part is per
// thread), but it costs more than it gains on this chip (kFeSplit, below: the two cores contend for the memory). The audio task waits
// by spinning on a flag. Core 0's own tasks (loop(), kbd, disp, smpLoad) and its idle task (the task watchdog watches it: an FM chord
// rendered there starved it and the board rebooted) keep what the job leaves: the governor takes FM voices away past 60 % of core 0.
// The simulator runs the job at once, on the audio thread.
bool grnRender(q15* L, q15* R, int n);   // GRANU (below)
alignas(4) static q15 grnL[kBlock], grnR[kBlock];
alignas(4) static q15 feL[kBlock];
alignas(4) static q15 sirL[kBlock], sirR[kBlock];
alignas(4) static q15 metL[kBlock], metR[kBlock];
alignas(4) static q15 macL[kBlock], macR[kBlock];
alignas(4) static q15 odL[kBlock], odR[kBlock];   // ONDE (on MIX_SYNTH)
alignas(4) static q15 seL[kBlock], seR[kBlock];   // SERUM (on the 303's bus)

// A job: the FM parts' voices of mask[p] (0: none) into acc[p], then SIREN / METAL / MACHINE (renderOthers()).
struct SideJob { uint32_t mask[FE_PARTS]; uint32_t stopped[FE_PARTS]; int32_t acc[FE_PARTS][FE_BLOCK]; };
static SideJob g_sideJob;
static std::atomic<bool> g_sideBusy{false};           // a job is out (set by the audio task, cleared by audio2 once done)
static std::atomic<bool> g_dualCore{true};          // the bridge's "dualcore 0|1" (to compare)
static std::atomic<uint32_t> g_sideUsSum{0}, g_sideBlocks{0}, g_sideUsMax{0};
static std::atomic<uint32_t> g_sideUsGov{0};          // the side render's time since the governor's last call (feVoiceGovern())
static bool g_sideOn = false;                         // the load asks for the second core (feVoiceGovern(): on past 50 % of the block,
                                                      // off again after a second under 42 % for both parts' sum)

// SERUM (2026-12-22, the owner: "en qualité normal, SERUM + DRUMS ou DRUMS2 saccade, alors qu'en qualité ECO ça marche"): rendered on the
// audio task's core always, never in audio2's job: with it, SERUM's voices and METAL / ACOUSTIC's went to core 0 together under load (over a
// block at 44.1 kHz) while core 1 waited. Now core 1 renders SERUM while core 0 renders the drums.
static void renderSerum() {
    // SERUM: its voices, on the old 303's bus (MASTER's SERUM track)
    {   // (its cost, the bridge's "secost": us a block, averaged)
        const uint32_t t0 = prNow();
        const bool on = serumRender(seL, seR, kBlock);
        g_seCyc += prNow() - t0; g_seCalls++;
        if (on) mixBusScale(seL, seR, MIX_303);
        else { memset(seL, 0, sizeof(seL)); memset(seR, 0, sizeof(seR)); }
        if (ondeRender(odL, odR, kBlock)) mixBusScale(odL, odR, MIX_SYNTH);   // ONDE, on this core too
        else { memset(odL, 0, sizeof(odL)); memset(odR, 0, sizeof(odR)); }
    }
}
static void renderOthers(bool serum) {
    if (serum) renderSerum();
    // SIREN: its voices, delay and reverb (rendered while it sounds or echoes)
    if (sirenRender(sirL, sirR, kBlock)) mixBusScale(sirL, sirR, MIX_SIREN);
    else { memset(sirL, 0, sizeof(sirL)); memset(sirR, 0, sizeof(sirR)); }
    // METAL: SOPHIE's voices, on the DRUMS bus (its gain; the meter keeps the larger peak)
    auto synPeak = [](int32_t pk) { if (pk > (int32_t)g_drumSynPeak.load(std::memory_order_relaxed)) g_drumSynPeak.store((uint16_t)pk, std::memory_order_relaxed); };
    if (metalRender(metL, metR, kBlock)) synPeak(mixBusScale(metL, metR, MIX_DRUMS));
    else { memset(metL, 0, sizeof(metL)); memset(metR, 0, sizeof(metR)); }
    // MACHINE: its synthesized drums, on the DRUMS bus
    // ACOUSTIC (DRUMS2's drums, DRUMS's acoustic models): added into MACHINE's block (no buffer of its own: internal RAM), the bus's gain after
    const bool mac = machineRender(macL, macR, kBlock);
    if (!mac) { memset(macL, 0, sizeof(macL)); memset(macR, 0, sizeof(macR)); }
    const uint32_t tAc = prNow();
    const bool acOn = acousticRender(macL, macR, kBlock);
    g_acCyc += prNow() - tAc; g_acCalls++;   // (its cost, the bridge's "accost")
    if (acOn || mac) synPeak(mixBusScale(macL, macR, MIX_DRUMS));
    // GRANU: its grains, on the SAMPLES bus
    if (grnRender(grnL, grnR, kBlock)) mixBusScale(grnL, grnR, MIX_SAMPLES);
    else { memset(grnL, 0, sizeof(grnL)); memset(grnR, 0, sizeof(grnR)); }
}

static void sideRunJob() {   // audio2 (the simulator: the audio task itself, at once). (felucca_host.c's part is per thread: no race)
    SideJob &j = g_sideJob;
    for (int pt = 0; pt < FE_PARTS; pt++) {
        j.stopped[pt] = 0;
        if (!j.mask[pt]) continue;
        memset(j.acc[pt], 0, sizeof j.acc[pt]);
        fe_part(pt);
        fe_render_voices(j.acc[pt], j.mask[pt], &j.stopped[pt]);
    }
    renderOthers(false);   // (SERUM: on the audio task, renderSerum())
}
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
static TaskHandle_t g_sideTaskH = nullptr;
unsigned audioSideStackFree() { return g_sideTaskH ? (unsigned)uxTaskGetStackHighWaterMark(g_sideTaskH) : 0; }
static void sideTask(void *) {
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        const int64_t t0 = esp_timer_get_time();
        sideRunJob();
        const uint32_t us = (uint32_t)(esp_timer_get_time() - t0);
        g_sideUsSum.fetch_add(us, std::memory_order_relaxed); g_sideBlocks.fetch_add(1, std::memory_order_relaxed);
        g_sideUsGov.fetch_add(us, std::memory_order_relaxed);
        if (us > g_sideUsMax.load(std::memory_order_relaxed)) g_sideUsMax.store(us, std::memory_order_relaxed);
        g_sideBusy.store(false, std::memory_order_release);
    }
}
void cpuProbeStart();   // src/cpu_probe.cpp: the cores' use, sampled at each tick
static void sideStart() {
    cpuProbeStart();
    if (xTaskCreatePinnedToCore(sideTask, "audio2", 4096, nullptr, configMAX_PRIORITIES - 2, &g_sideTaskH, 0) != pdPASS) {
        g_sideTaskH = nullptr; Serial.println("[BOOT] FAILED: audio2 (the second core's render): all on core 1");
    } else Serial.println("audio: the second core takes FM voices, SIREN, METAL, MACHINE under load");
}
static inline bool sideReady() { return g_sideTaskH && g_sideOn && g_dualCore.load(std::memory_order_relaxed); }
static inline void sideKick() {
    g_sideBusy.store(true, std::memory_order_release);
    xTaskNotifyGive(g_sideTaskH);
}
#else
unsigned audioSideStackFree() { return 0; }
static void sideStart() {}
static inline bool sideReady() { return g_sideOn && g_dualCore.load(std::memory_order_relaxed); }
static inline void sideKick() { sideRunJob(); }   // (at once: the same steps, in turn)
#endif
static inline void sideWait() { while (g_sideBusy.load(std::memory_order_acquire)) {} }

static uint32_t g_feSplitNo[3];   // FM blocks of 3 voices or more: not split (the load did not ask), not split (unused), split
// The bridge's "fesplit": the three counts since the last call, "notready busy split"
void audioFeSplitTake(char *o, int n) { snprintf(o, n, "%u %u %u", (unsigned)g_feSplitNo[0], (unsigned)g_feSplitNo[1], (unsigned)g_feSplitNo[2]); g_feSplitNo[0] = g_feSplitNo[1] = g_feSplitNo[2] = 0; }
// FELUCA / BAUD: the Felucca host's voices, mono; its two parts (FM1, FM2, 2026-11-27) each on its own bus, summed in feL. In two halves
// around the Engines' render: feStart() at the engine block's start (the queued notes, each part's block work, the joystick; under load
// every other sounding voice of a part of 3 or more given to audio2 with SIREN / METAL / MACHINE, kicked at once), feFinish() after the
// Engines (this core's voices, audio2's waited for and summed, the stopped voices, the post, the gain). Returns whether audio2 was kicked.
static_assert(kBlock == FE_BLOCK, "one Felucca block per engine block");
static uint32_t g_feMine[FE_PARTS];
// How many voices of a part audio2 takes: a voice costs core 0 about twice what it costs core 1 (measured 2026-12-07: the two cores share
// the flash cache and the PSRAM, and core 0 also runs the UI), so an even split left this core waiting. Balanced as it plays: over 32
// split blocks, this core waited for audio2 more than 25 us on average: one voice less; less than 5 us: one more (up to 5).
static int g_sideK = 2;
// OFF (2026-12-07, measured on HWV2 with FM1's HOWL, 8 voices): a voice costs 0.045 of a block on core 1 alone, 0.069 on core 0 alone
// (core 1 waiting) and 0.16 on core 0 while core 1 renders too, core 1 itself slowing down meanwhile (0.61 -> 0.70-0.73 for fewer
// voices): the two cores contend for the memory (the cache, the internal RAM and PSRAM buses; the voices' state moved to internal RAM
// and the render in IRAM changed nothing) and core 0 also runs the UI. Split or balanced, the chord cost more than on one core. Kept,
// to try again with another split (another engine, another chip).
static constexpr bool kFeSplit = false;
static uint32_t g_sideWaitCyc = 0, g_sideWaitN = 0;
static void sideBalance(uint32_t waitCyc) {
    g_sideWaitCyc += waitCyc;
    if (++g_sideWaitN < 32) return;
    const uint32_t us = g_sideWaitCyc / g_sideWaitN / 240u;
    if (us > 25 && g_sideK > 0) g_sideK--;
    else if (us < 5 && g_sideK < 5) g_sideK++;
    g_sideWaitCyc = g_sideWaitN = 0;
}
int audioSideVoices() { return g_sideK; }
static bool feStart() {
    const bool fe = g_feOpen.load(std::memory_order_acquire);
    const bool side = sideReady();
    if (fe) feService();
    for (int pt = 0; pt < FE_PARTS; pt++) {
        g_feMine[pt] = 0; g_sideJob.mask[pt] = 0;
        if (!fe) continue;
        fe_part(pt);
        const uint32_t act = fe_active_mask();
        if (!act) continue;
        fe_set_joy(g_feJoyBend[pt].load(std::memory_order_relaxed), g_feJoyCut[pt].load(std::memory_order_relaxed));
        fe_render_begin();
        if (kFeSplit && __builtin_popcount(act) >= 3) {
            if (!side) { g_feSplitNo[0]++; g_feMine[pt] = act; continue; }
            g_feSplitNo[2]++;
            // audio2's share: g_sideK voices of the part (its sounding voices from the newest slots), at least one left here
            const int n = __builtin_popcount(act), k = g_sideK < n - 1 ? g_sideK : n - 1;
            int given = 0;
            for (int i = FE_NVOICE - 1; i >= 0; i--) if ((act >> i) & 1) { (given < k ? g_sideJob.mask[pt] : g_feMine[pt]) |= 1u << i; if (given < k) given++; }
        } else g_feMine[pt] = act;
    }
    if (fe) fe_part(0);
    if (side) sideKick();
    return side;
}
static void feFinish(bool side) {
    const bool fe = g_feOpen.load(std::memory_order_acquire);
    int32_t acc[FE_PARTS][FE_BLOCK];
    uint32_t stopped[FE_PARTS] = {};
    for (int pt = 0; pt < FE_PARTS; pt++) {
        if (!g_feMine[pt]) continue;
        memset(acc[pt], 0, sizeof acc[pt]);
        fe_part(pt);
        fe_render_voices(acc[pt], g_feMine[pt], &stopped[pt]);
    }
    if (side) {
        bool split = false;
        for (int pt = 0; pt < FE_PARTS; pt++) if (g_sideJob.mask[pt]) split = true;
        const uint32_t w0 = prNow();
        sideWait();
        if (split) sideBalance(prNow() - w0);
    }
    if (!fe) { memset(feL, 0, sizeof(feL)); memset(grv::g_grvExtIn, 0, sizeof grv::g_grvExtIn); return; }
    for (int pt = 0; pt < FE_PARTS; pt++) {
        q15 *dst = pt ? grv::g_grvExtIn : feL;   // (part 1: RACK's F1 since 2026-12-11, into its graph at the next block)
        const uint32_t theirs = side ? g_sideJob.mask[pt] : 0;
        if (!g_feMine[pt] && !theirs) { memset(dst, 0, sizeof(q15) * kBlock); continue; }   // (no voice: no engine has a post)
        fe_part(pt);
        if (!g_feMine[pt]) memset(acc[pt], 0, sizeof acc[pt]);
        if (theirs) { for (int k = 0; k < FE_BLOCK; k++) acc[pt][k] += g_sideJob.acc[pt][k]; stopped[pt] |= g_sideJob.stopped[pt]; }
        fe_render_stopped(stopped[pt]);
        fe_render_end(acc[pt]);
        const int bus = MIX_FM1;
        const float gain = (g_feEngine[pt].load(std::memory_order_relaxed) == FE_ENG_VA ? kBaudGain : kFeGain)
                           * g_feInstGain[pt].load(std::memory_order_relaxed)
                           * (pt ? kFeRackLevel : g_masterVolume * (float)g_busGainQ12[bus].load(std::memory_order_relaxed) * (1.0f / 4096.0f));
        const int32_t g = (int32_t)(gain * 32768.0f);
        for (int k = 0; k < FE_BLOCK; k++) {
            int32_t x = (int32_t)(((int64_t)acc[pt][k] * g) >> 15);
            dst[k] = (q15)(x > 32767 ? 32767 : x < -32768 ? -32768 : x);
        }
        if (!pt) mixBusScale(dst, dst, bus, false);   // (its gain is in g above): the peak (RACK's F1: the RACK bus's, after its graph)
    }
    fe_part(0);
}
// FM1 / FM2's voices under load (2026-12-07, the owner: "certains instruments de FM1 crash quand on joue plusieurs notes en même temps";
// measured on the board: 8 voices of the heaviest instruments took the audio core to 1.1..1.6 of its block). After each render, with the
// other core idle again (no Felucca call can race), the block's time against its budget: 3 blocks over 80 % in a row (or the side render
// over 60 % of core 0: the UI's share) and a part sounding 3 voices or more, the part sounding the most loses one (felucca_host.c's cap:
// its oldest fades out over a block, a new note then takes the oldest); under 55 % a voice comes back every 400 ms. It also switches the
// side render on / off (g_sideOn). The simulator renders far faster than real time: its runner can force a load (audioFeGovernTestLoad()).
static int g_feGovTestPm = -1;
static std::atomic<int> g_loadFast{0};
int audioLoadFast() { return g_loadFast.load(std::memory_order_relaxed); }
void audioFeGovernTestLoad(int pm) { g_feGovTestPm = pm; }
// A part's most voices, whatever the load (GENE, 2026-12-18: FM1's bass mono, its release tail no longer a 2nd voice next to the DX7's;
// the owner: "le son qui grésille parfois quand pleins de choses sont jouées"). Applied by the governor, on the audio task.
static std::atomic<uint8_t> g_feCapMax[FE_PARTS] = {};
void audioFeVoiceMax(int part, int n) { if (part >= 0 && part < FE_PARTS) g_feCapMax[part].store((uint8_t)(n <= 0 || n > FE_NVOICE ? 0 : n), std::memory_order_relaxed); }
static inline int feCapMax(int pt) { const int m = g_feCapMax[pt].load(std::memory_order_relaxed); return m ? m : FE_NVOICE; }
static void feVoiceGovern(uint32_t us, int frames) {
    const float perPm = 1000.0f * (float)kSampleRate / (1e6f * (float)frames);
    const int pm = g_feGovTestPm >= 0 ? g_feGovTestPm : (int)((float)us * perPm);
    const int sidePm = (int)((float)g_sideUsGov.exchange(0, std::memory_order_relaxed) * perPm);
    { static int ema = 0; ema += ((pm << 4) - ema) >> 5; g_loadFast.store(ema >> 4, std::memory_order_relaxed); }
    {   // the side render on / off
        static uint16_t low = 0;
        if (!g_sideOn) { if (pm > 500) { g_sideOn = true; low = 0; } }
        else if (pm + sidePm < 420) { if (++low > 700) g_sideOn = false; }   // (~1 s of calls; the sum: what one core would take)
        else low = 0;
    }
    if (!g_feOpen.load(std::memory_order_acquire)) return;
    for (int pt = 0; pt < FE_PARTS; pt++) if (fe_voice_cap_of(pt) > feCapMax(pt)) { fe_part(pt); fe_set_voice_cap(feCapMax(pt)); fe_part(0); }
    static uint8_t over = 0;
    static uint32_t lastUp = 0;
    const uint32_t now = millis();
    if (pm > 800 || sidePm > 600) {
        if (++over < 3) return;
        over = 0; lastUp = now;
        int best = -1, bn = 2;
        for (int pt = 0; pt < FE_PARTS; pt++) { fe_part(pt); const int n = fe_voices_active(); if (n > bn) { bn = n; best = pt; } }
        // the DX7 (2026-12-18, GENE on the board: a heavy patch's 4 voices took ~680 us of the 1451, 20-35 dropouts a second): its engine's
        // cap lowered (2 at least) when it sounds more voices than every Felucca part; a new note then steals within it
        const int dxn = g_dxRole.ready ? g_dxEngine.active_voices() : 0;
        // METAL (2026-12-18, MPC on the board: its kit and cymbals are all METAL, 4 long voices kept the second core busy whole blocks and
        // the task watchdog rebooted the board): its cap lowered (2 at least) the same way (metalSetCap(): the voices past it fade out)
        const int mtn = audioMetalSounding();
        // ACOUSTIC (DRUMS2, 2026-12-22: its long cymbals and the room, ~0.07 of the block a voice on the board) the same way
        const int acn = audioAcouSounding();
        // SERUM (2026-12-22: ~0.1 of the block a voice on the board) the same way
        const int sen = audioSerumSounding();
        const int odn = audioOndeSounding();   // ONDE
        if (odn > 1 && odn * 2 > sen + acn + mtn + bn) audioOndeSetCap(odn - 1);
        else if (sen > 2 && sen >= acn && sen >= mtn && sen >= bn && sen >= dxn) audioSerumSetCap(sen - 1);
        else if (acn > 2 && acn >= mtn && acn >= bn && acn >= dxn) audioAcouSetCap(acn - 1);
        else if (mtn > 2 && mtn >= bn && mtn >= dxn) metalSetCap(mtn - 1);           // (one engine lowered a time: the one sounding the most)
        else if (dxn > 2 && dxn >= bn) g_dxEngine.audio_voice_cap(dxn - 1);
        else if (best >= 0) { fe_part(best); fe_set_voice_cap(bn - 1); }
        fe_part(0);
        return;
    }
    over = 0;
    if (pm < 550 && sidePm < 450 && now - lastUp >= 400) {
        lastUp = now;
        for (int pt = 0; pt < FE_PARTS; pt++) { fe_part(pt); if (fe_voice_cap() < feCapMax(pt)) fe_set_voice_cap(fe_voice_cap() + 1); }
        fe_part(0);
        if (g_dxRole.ready) { const int c = g_dxEngine.audio_voice_cap(); if (c < g_dxCapUser.load(std::memory_order_relaxed)) g_dxEngine.audio_voice_cap(c + 1); }
        if (metalCap() < metalMaxVoices()) metalSetCap(metalCap() + 1);
        if (audioAcouCap() < audioAcouMaxVoices()) audioAcouSetCap(audioAcouCap() + 1);
        if (audioOndeCap() < audioOndeMaxVoices()) audioOndeSetCap(audioOndeCap() + 1);
        if (audioSerumCap() < audioSerumMaxVoices()) audioSerumSetCap(audioSerumCap() + 1);
    }
}
int audioFeVoiceCap(int part) { return fe_voice_cap_of(part); }
void audioDualCoreSet(bool on) { g_dualCore.store(on, std::memory_order_relaxed); }
bool audioDualCore() { return g_dualCore.load(std::memory_order_relaxed); }
bool audioSideActive() { return g_sideOn; }   // the side render is on (the load asked for it)
// The second core's render, per mille of the block budget (as audioLoad() x 1000): its average and worst since the last call.
void audioSideLoadTake(int *avgPm, int *maxPm) {
    const uint32_t n = g_sideBlocks.exchange(0), sum = g_sideUsSum.exchange(0), mx = g_sideUsMax.exchange(0);
    const float budget = 1e6f * (float)kBlock / (float)kSampleRate;
    *avgPm = n ? (int)(1000.0f * (float)sum / (float)n / budget) : 0;
    *maxPm = (int)(1000.0f * (float)mx / budget);
}

// An engine rendered only while it can sound (2026-12-07: the main engine and the Pads, silent, took ~210 us of every 1451 us block,
// a sixth of the audio core under every mode; measured with the bridge's "prof"): while busy (a note held, a pad in use) or a command
// waits, and until its output has stayed silent 400 ms (a release, an echo, the pitch shifter's line). A command (a note) wakes it.
struct QuietSkip {
    uint32_t loudMs = 0;
    bool need(bool busy, uint32_t now) { if (busy) loudMs = now; return now - loudMs < 400; }
    void heard(const q15 *L, const q15 *R, uint32_t now) {
        for (int k = 0; k < kBlock; k++) if ((uint32_t)(L[k] + 8) > 16u || (uint32_t)(R[k] + 8) > 16u) { loudMs = now; return; }
    }
};
static QuietSkip g_mainQuiet, g_padsQuiet;

// The mix (2026-12-27): the block's sum in 32 bits, then the volume and the clamp. A silent source is found by its first words (a voice
// starting later in the block is not: the whole block is looked at, 32 bits at a time, still a third of adding it).
static int32_t g_mixL[kBlock], g_mixR[kBlock];
static inline __attribute__((always_inline)) void mixAdd(const q15 *L, const q15 *R) {
    const uint32_t *a = reinterpret_cast<const uint32_t *>(L), *b = reinterpret_cast<const uint32_t *>(R);
    uint32_t any = 0;
    for (int k = 0; k < kBlock / 2; k += 4) any |= a[k] | a[k + 1] | a[k + 2] | a[k + 3];
    if (R != L) for (int k = 0; k < kBlock / 2; k += 4) any |= b[k] | b[k + 1] | b[k + 2] | b[k + 3];
    if (!any) return;
    for (int k = 0; k < kBlock; k++) { g_mixL[k] += L[k]; g_mixR[k] += R[k]; }
}
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
__attribute__((noinline)) IRAM_ATTR
#endif
static void mixAll(const q15 *const (*src)[2], int n) {
    for (int k = 0; k < kBlock; k++) g_mixL[k] = g_mixR[k] = 0;
    for (int j = 0; j < n; j++) mixAdd(src[j][0], src[j][1]);
}
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
__attribute__((noinline)) IRAM_ATTR
#endif
static void mixOut(int16_t *out, const int32_t *ml, const int32_t *mr, int n, float volTgt, float volK) {
    float g = g_volGainCur;
    const bool ramp = g != volTgt, mono = g_monoBlk;   // the master volume, ramped (g_volReal); at its target exactly (1: bit for bit)
    for (int k = 0; k < n; k++) {
        int32_t l = ml[k], r = mr[k];
        if (ramp && g != volTgt) { g += (volTgt - g) * volK; if (fabsf(volTgt - g) < 1e-5f) g = volTgt; }
        if (mono) l = r = (l + r) >> 1;                 // MONO: the mix folded (a sound in the centre keeps its level)
        if (g != 1.0f) { l = (int32_t)((float)l * g); r = mono ? l : (int32_t)((float)r * g); }
        out[2 * k]     = (int16_t)(l > 32767 ? 32767 : l < -32768 ? -32768 : l);
        out[2 * k + 1] = (int16_t)(r > 32767 ? 32767 : r < -32768 ? -32768 : r);
    }
    g_volGainCur = g;
}
static constexpr int kPadKeyBaseDx = 16 + DX_SMP_KEY_BASE;   // DRUMS's SAMPLE drums (kPadKeyBase + their keys)
std::atomic<bool> g_rateHold{false};       // audioSetSampleRate(): the engines are being reloaded, the blocks are silence
std::atomic<uint32_t> g_rateHoldSeen{0};
#include "freeze.inc"   // the tracks' cache
extern "C" void audioEngineRenderBlock(int16_t *stereo, int frames) {
    // the output's recording: what the ring takes this call, the loop's tracks with it (g_stemOn taken here: one view a call)
    const bool recOut = g_recOn.load(std::memory_order_relaxed) && g_recRing && g_recSrc.load(std::memory_order_relaxed) == 1;
    const bool stemOn = g_stemWant.load(std::memory_order_acquire) && g_stemRing && g_stemBlk;
    g_stemOn.store(stemOn, std::memory_order_release);
    g_stemGen.fetch_add(1, std::memory_order_relaxed);
    const uint32_t recH = g_recHead.load(std::memory_order_relaxed);
    int recFit = 0;
    if (recOut) {
        const uint32_t used = recH - g_recTail.load(std::memory_order_acquire), cap = stemOn && g_stemCap < g_recCapF ? g_stemCap : g_recCapF;
        recFit = used >= cap ? 0 : (int)(cap - used < (uint32_t)frames ? cap - used : (uint32_t)frames);
    }
    if (g_rateHold.load(std::memory_order_acquire)) {
        memset(stereo, 0, sizeof(int16_t) * 2 * (size_t)frames);
        g_rateHoldSeen.fetch_add(1, std::memory_order_release);
        return;
    }
    alignas(4) static q15 blockL[kBlock], blockR[kBlock];
    alignas(4) static q15 padL[kBlock], padR[kBlock];
    alignas(4) static q15 t3L[kBlock], t3R[kBlock];
    alignas(4) static q15 modL[kBlock], modR[kBlock];
    alignas(4) static q15 rkL[kBlock], rkR[kBlock];
    alignas(4) static q15 dxL[kBlock], dxR[kBlock];
    static int blockPos = kBlock;
    if (!g_mainReady) { memset(stereo, 0, (size_t)frames * 4); return; }
    // (the master volume too, 2026-12-01, the owner: "le volume master n'affecte pas le volume de l'écoute")
    const bool duoOn = g_duoOn.load(std::memory_order_relaxed);
    const int lnN = g_lnFrames.exchange(0, std::memory_order_acquire);   // LIGNES's block (taken: a block not refreshed is not played twice)
    const int32_t inMon = (int32_t)((float)g_inMonQ12.load(std::memory_order_relaxed) * g_masterVolume * (1.0f / 0.7f));   // (0.7: main.cpp's kVolUnity, 100 %)
    const uint32_t tEntry = micros();
    const float volTgt = g_volReal.load(std::memory_order_relaxed) / kVolRef;   // (a division: 0.7 / 0.7 is 1 exactly, x (1 / 0.7) is not)
    const float volK = 1.0f / (0.005f * (float)kSampleRate);   // (~5 ms)
    if (g_volGainCur < 0.0f) g_volGainCur = volTgt;
    g_monoBlk = g_monoOut.load(std::memory_order_relaxed);   // (PARAM's CANAUX: this whole block)
    PR_BEGIN;
    uint32_t prLoop0 = prNow(), prInner = 0;
    g_prCalls++;
    granAudioService();
    for (int i = 0; i < frames; ) {
        if (blockPos >= kBlock) {
            // SIREN / METAL / MACHINE on the second core while core 1 renders the Engines, when the load asks for it
            const uint32_t prIn0 = prNow(); prT = prIn0;
            // under load, audio2 (core 0) renders half the FM voices and SIREN / METAL / MACHINE while this core renders the Engines
            const bool side = feStart();
            const uint32_t now = millis();
            g_mixNowMs = now ? now : 1;
            const bool mainRan = g_mainQuiet.need(g_mainHeldCount > 0 || g_mainEngine.commands_pending(), now);
            if (mainRan) {
                g_mainEngine.render(blockL, blockR);
                g_mainQuiet.heard(blockL, blockR, now);
                mixBusScale(blockL, blockR, MIX_SYNTH);
            } else { memset(blockL, 0, sizeof(blockL)); memset(blockR, 0, sizeof(blockR)); }
            PR_MARK(PR_MAIN);
            // 3 Engines (main + T303 + one shared Pads instance for every drum) stay
            // comfortably under the 4-engine performance cliff found this session ("303S +
            // DRUMS = bug et lag") — no render-skip gating needed for Pads the way the 6
            // separate per-role engines it replaced required.
            // No per-block pump() here: every sample is loaded fully resident once at
            // boot (cookAndLoadDrumSamples() already pumps until ready) and nothing ever
            // streams or loads again afterward — pump() exists for ongoing streaming
            // I/O, which this use case never needs.
            if (g_padsReady && g_padsQuiet.need(pads_busy() || g_padsEngine.commands_pending(), now)) {
                g_padsEngine.render(padL, padR); g_padsEngine.gc();
                g_padsQuiet.heard(padL, padR, now);
                mixPeakKeep(MIX_SAMPLES, mixBusScale(padL, padR, MIX_DRUMS, false));   // audioBusPeak() tells them apart
            }
            else { memset(padL, 0, sizeof(padL)); memset(padR, 0, sizeof(padR)); }
            PR_MARK(PR_PADS);
            bool t3Ran = false, modRan = false;
            // (also while commands wait: a pot moved in silence posts several, and a full 32-entry ring drops the
            // next note-on — I303 went mute after any pot move once the simulator got the board's ring size)
            if (g_t303Role.ready && (g_t303Held.load() > 0 || now < g_t303Role.activeUntilMs || g_t303Engine.commands_pending())) { g_t303Engine.render(t3L, t3R); t3Ran = true; t303DcBlock(t3L, t3R); mixBusScale(t3L, t3R, MIX_303); }
            else { memset(t3L, 0, sizeof(t3L)); memset(t3R, 0, sizeof(t3R)); }
            // 4th engine (MODE_MODULAR/AMBIENT/NOOB2/OMNI2's dual-oscillator voice) — same
            // windowed render-skip idiom as T303/Pads so it costs nothing while silent, but
            // unlike T303 it can legitimately render for as long as a note stays held (a
            // sustained pad/drone, not a bounded decay — see g_modHeldNotes's own comment),
            // so this is the one case where a real overlap with T303+a drum hit could
            // reach 4 simultaneously-active engines for longer than a brief tail. Flagged,
            // not yet re-measured on real hardware against the budget this session found
            // ("303S + DRUMS = bug et lag") — worth a direct timing check (see CLAUDE.md's
            // testing methodology) before calling this feature's CPU cost settled.
            if (g_modRole.ready && (g_modHeldNotes > 0 || now < g_modRole.activeUntilMs || g_modEngine.commands_pending())) { g_modEngine.render(modL, modR); modRan = true; mixBusScale(modL, modR, MIX_SYNTH); }
            else { memset(modL, 0, sizeof(modL)); memset(modR, 0, sizeof(modR)); }
            // 5th engine, MODE_RACK only (created on its first entry): rendered while a note is held and for its tail,
            // and while a reloaded graph waits (switching()): the swap only happens in render(), so an edit made in
            // silence used to wait for the next note, which then started on the old graph (a deleted OSC still played).
            if (g_rackReady.load(std::memory_order_acquire) &&
                (g_rackHeld.load() > 0 || g_rackInput.load(std::memory_order_relaxed) || g_rackRoute.load(std::memory_order_relaxed) || now < g_rackUntilMs.load() || g_rackEng->switching() || g_rackEng->commands_pending() ||
                 (now - g_rackLoudMs.load() < kRackQuietMs && now - g_rackOffMs.load() < kRackTailMaxMs))) {
                g_rackEng->render(rkL, rkR);
                int pk = 0;
                for (int k = 0; k < kBlock; k++) { int a = abs((int)rkL[k]), b = abs((int)rkR[k]); if (a > pk) pk = a; if (b > pk) pk = b; }
                if (pk > kRackQuiet) g_rackLoudMs.store(now, std::memory_order_relaxed);
                const int32_t g = (int32_t)(kRackGain * g_rackTypeGain.load(std::memory_order_relaxed) * g_masterVolume * 32768.0f);
                for (int k = 0; k < kBlock; k++) { rkL[k] = (q15)((rkL[k] * g) >> 15); rkR[k] = (q15)((rkR[k] * g) >> 15); }
                mixBusScale(rkL, rkR, MIX_RACK);
            } else { memset(rkL, 0, sizeof(rkL)); memset(rkR, 0, sizeof(rkR)); }
            // FM2's DX7 (2026-12-11): while a key is held, its release, or commands wait
            bool dxRan = false;
            if (g_dxRole.ready && (g_dxHeld.load() > 0 || (int32_t)(g_dxUntilMs.load() - now) > 0 || g_dxEngine.commands_pending())) {
                g_dxEngine.render(dxL, dxR); dxRan = true;
                const int32_t g = (int32_t)(kDxLevel * g_masterVolume * 32768.0f);
                for (int k = 0; k < kBlock; k++) {
                    const int32_t a = (dxL[k] * g) >> 15, b = (dxR[k] * g) >> 15;
                    dxL[k] = (q15)(a > 32767 ? 32767 : a < -32768 ? -32768 : a); dxR[k] = (q15)(b > 32767 ? 32767 : b < -32768 ? -32768 : b);
                }
                mixBusScale(dxL, dxR, MIX_FM2);
            } else { memset(dxL, 0, sizeof(dxL)); memset(dxR, 0, sizeof(dxR)); }
            PR_MARK(PR_ENG);
            // The parts' gc() (frees what a swapped plan left) takes the arena: skipped this block when a load holds it.
            if (g_arenaMtx.tryAudio()) {
                if (mainRan) g_mainEngine.gc();
                if (t3Ran) g_t303Engine.gc();      // only after a render, as before: a gc() costs even when there is nothing to free
                if (modRan) g_modEngine.gc();
                if (dxRan) g_dxEngine.gc();
                g_arenaMtx.unlockAudio();
            }
            PR_MARK(PR_GC);
            if (!side) renderOthers(true); else renderSerum();
            PR_MARK(PR_OTH);
            feFinish(side);
            PR_MARK(PR_FE);
            if (g_frzOn.load(std::memory_order_acquire)) {   // the tracks' cache: recorded, or played in place of their engines
                q15 *fm[1][2] = {{feL, feL}}, *dx[1][2] = {{dxL, dxR}}, *rk[1][2] = {{rkL, rkR}}, *se[1][2] = {{seL, seR}}, *si[1][2] = {{sirL, sirR}}, *od[1][2] = {{odL, odR}};
                q15 *dr[2][2] = {{metL, metR}, {macL, macR}};
                const uint64_t pads = g_padsReady ? pads_playing() : 0, drumPads = 0xFFFFull | (0xFFull << (kPadKeyBaseDx));
                frzUnit(g_frz[FRZ_U_FM1], fm, 1, nullptr, nullptr, false, MIX_FM1);
                frzUnit(g_frz[FRZ_U_DX7], dx, 1, nullptr, nullptr, false, MIX_FM2);
                frzUnit(g_frz[FRZ_U_RACK], rk, 1, nullptr, nullptr, false, MIX_RACK);
                frzUnit(g_frz[FRZ_U_SERUM], se, 1, nullptr, nullptr, false, MIX_303);
                frzUnit(g_frz[FRZ_U_SIREN], si, 1, nullptr, nullptr, false, MIX_SIREN);
                frzUnit(g_frz[FRZ_U_ONDE], od, 1, nullptr, nullptr, false, MIX_SYNTH);
                frzUnit(g_frz[FRZ_U_DRUMS], dr, 2, padL, padR, (pads & ~drumPads) != 0, MIX_DRUMS);
            }
            PR_MARK(PR_OTH);
            // The GrvEP modes placed in the rack (src/grv_mode_in.h): their buses taken out of this block's mix into the rack's next render.
            // The rack's output is scaled by kRackGain x its type's x the master volume: the capture by the inverse (8 at most), so a mode
            // sounds the same through the rack as straight (its own volume and MASTER's track gain already in its block).
            if (const uint8_t rt = g_rackReady.load(std::memory_order_relaxed) ? g_rackRoute.load(std::memory_order_relaxed) : 0) {
                const float og = kRackGain * g_rackTypeGain.load(std::memory_order_relaxed) * g_masterVolume;
                const int32_t inv = og > 0.0005f ? (int32_t)(fminf(1.0f / og, 8.0f) * 4096.0f) : 0;
                auto cap = [&](int bus, q15 *L0, q15 *R0, q15 *L1, q15 *R1, q15 *L2, q15 *R2) {
                    q15 *dl = grv::g_grvModeIn[bus][0], *dr = grv::g_grvModeIn[bus][1];
                    for (int k = 0; k < kBlock; k++) {
                        int32_t l = L0[k], r = R0[k];
                        if (L1) { l += L1[k]; r += R1[k]; }
                        if (L2) { l += L2[k]; r += R2[k]; }
                        l = (l * inv) >> 12; r = (r * inv) >> 12;
                        dl[k] = (q15)(l > 32767 ? 32767 : l < -32768 ? -32768 : l);
                        dr[k] = (q15)(r > 32767 ? 32767 : r < -32768 ? -32768 : r);
                    }
                    for (q15 *b : {L0, R0, L1, R1, L2, R2}) if (b) memset(b, 0, sizeof(q15) * kBlock);
                };
                if (rt & 1) cap(0, feL, feL, nullptr, nullptr, nullptr, nullptr);
                if (rt & 2) cap(1, dxL, dxR, nullptr, nullptr, nullptr, nullptr);
                if (rt & 4) cap(2, padL, padR, metL, metR, macL, macR);
                if (rt & 8) cap(3, sirL, sirR, nullptr, nullptr, nullptr, nullptr);
            }
            if (stemOn) {   // the loop's tracks (above): each bus from its sources, as they go into the mix
                const uint64_t pon = g_padsReady ? pads_playing() : 0;
                const bool padsSmp = !(pon & 0xFFFFull) && (pon & ~0xFFFFull);
                const q15* const src[MIX_COUNT][3][2] = {
                    {{blockL, blockR}, {modL, modR}, {odL, odR}},                                                   // SYNTH
                    {{padsSmp ? nullptr : padL, padR}, {metL, metR}, {macL, macR}},                               // DRUMS
                    {{padsSmp ? padL : nullptr, padR}, {grnL, grnR}, {nullptr, nullptr}},                         // SAMPLES
                    {{t3L, t3R}, {seL, seR}, {nullptr, nullptr}},                                                 // 303 (SERUM)
                    {{feL, feL}, {nullptr, nullptr}, {nullptr, nullptr}},                                         // FM1
                    {{dxL, dxR}, {nullptr, nullptr}, {nullptr, nullptr}},                                         // FM2 (DX7)
                    {{rkL, rkR}, {nullptr, nullptr}, {nullptr, nullptr}},                                         // RACK
                    {{sirL, sirR}, {nullptr, nullptr}, {nullptr, nullptr}},                                       // SIREN
                };
                stemBuild(src);
            }
            // the block's mix: the sources that sound only (twelve were read a sample, most of them silent: ~70 us of every 1451 on the board)
            { const q15 *const src[13][2] = {{odL, odR}, {blockL, blockR}, {padL, padR}, {t3L, t3R}, {modL, modR}, {rkL, rkR}, {dxL, dxR}, {feL, feL}, {sirL, sirR}, {metL, metR}, {macL, macR}, {grnL, grnR}, {seL, seR}};
              mixAll(src, 13); }
            prInner += prT - prIn0;
            blockPos = 0;
        }
        const int n = frames - i < kBlock - blockPos ? frames - i : kBlock - blockPos;
        int32_t *const ml = g_mixL + blockPos, *const mr = g_mixR + blockPos;
        if (stemOn) for (int k = 0; k < n && i + k < recFit; k++) {   // the loop's tracks, at the master's index
            int16_t* d = g_stemRing + (size_t)((recH + (uint32_t)(i + k)) % g_stemCap) * g_stemN;
            for (int j = 0; j < g_stemN; j++) d[j] = g_stemBlk[g_stemBus[j]][blockPos + k];
        }
        if (inMon) for (int k = 0; k < n && i + k < g_inFrames; k++) { const int32_t m = ((int32_t)g_inMonBlk[i + k] * inMon) >> 12; ml[k] += m; mr[k] += m; }   // MICRO's monitor
        if (duoOn) for (int k = 0; k < n && i + k < g_inFrames; k++) { ml[k] += g_duoOut[i + k]; mr[k] += g_duoOut[i + k]; }                              // DUO's mix
        for (int k = 0; k < n && i + k < lnN; k++) { ml[k] += g_lnOut[2 * (i + k)]; mr[k] += g_lnOut[2 * (i + k) + 1]; }                                  // LIGNES's two lines
        mixOut(stereo + 2 * i, ml, mr, n, volTgt, volK);
        blockPos += n; i += n;
    }
    g_framesRendered.fetch_add((uint64_t)frames, std::memory_order_relaxed);
    prT = prNow();
    g_prCyc[PR_LOOP] += prT - prLoop0 - prInner;
    g_libFxBusy.store(true);                 // (seq_cst: audioLibFxSet() frees a library module only once it is off and this is false)
    applyMasterFx(stereo, frames);
    g_libFxBusy.store(false);
    PR_MARK(PR_FX);
    applyPunch(stereo, frames);
    PR_MARK(PR_PUNCH);
    recOutput(stereo, frames, recH, recFit);   // (before the metronome and the speaker's EQ)
    applyMetro(stereo, frames);       // (the metronome's click, BEAT's panel)
    applyCalTone(stereo, frames);     // (MODE_HPCAL: its signals replace the output)
    applySpeakerEq(stereo, frames);   // (the speaker's EQ, MODE_HPCAL)
    PR_MARK(PR_EQ);
    applyMasterLimiter(stereo, frames);
    applyOutputGate(stereo, frames);
    feVoiceGovern(micros() - tEntry, frames);
    PR_MARK(PR_TAIL);
}

// At boot (audioInit()), before the shared arena takes what's left; capturing only starts at audioPunchPrepare():
// recording the mix into the PSRAM ring costs the audio task ~80 us a block (board, 2026-11-13).
void punchAlloc() {
    for (float sec : {1.0f, 0.5f}) {
        uint32_t len = (uint32_t)(sec * (float)kSampleRate);
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        // PSRAM only: smpBigAlloc() falls back to internal RAM, which this size would exhaust.
        int16_t *buf = (int16_t *)heap_caps_malloc((size_t)len * 4, MALLOC_CAP_SPIRAM);
#else
        int16_t *buf = (int16_t *)malloc((size_t)len * 4);
#endif
        if (!buf) continue;
        memset(buf, 0, (size_t)len * 4);
        g_punchLen = len; g_punchWrite = 0;
        g_punchMem = buf;
        Serial.printf("punch: %.1fs history buffer\n", sec);
        psramMark("punch");
        return;
    }
    Serial.println("punch: no memory for the history buffer");
}

void audioPunchPrepare() {
    if (!g_punchBuf) g_punchBuf = g_punchMem;   // published last: the audio task starts capturing from here
}

void audioSetOutputOpen(bool open) { g_outOpen.store(open, std::memory_order_relaxed); }
void audioSetOutBoostDb(float db) { g_outBoost = powf(10.0f, db / 20.0f) / 32768.0f; }
// PARAM's BOOST JACK (2026-12-02, the owner: "la sortie jack est faible par rapport à la sortie haut parleur"): more digital gain before
// the limiter, on top of HWV2_DIGITAL_DB (the codec's outputs are at their +4.5 dB max, the speaker shares the headphones' left channel)
void audioSetJackBoostDb(float db) { audioSetOutBoostDb((float)HWV2_DIGITAL_DB + db); }
void audioPunchFilt(bool on) { g_filtPunch.store(on, std::memory_order_relaxed); }
void audioPunchSet(float loopSec, float rate, float tapeStopSec) {
    g_punchReq = {loopSec, rate, tapeStopSec};
    g_punchReqSeq.fetch_add(1, std::memory_order_release);
}
int   audioPunchMode() { return g_punchMode; }   // tests: 0 off, 1 loop, 2 rate (the live history)
float audioPunchRate() { return g_punchRate; }
uint32_t audioPunchLoopFrames() { return g_punchMode == PL_FIXED ? g_punchLoopLen : 0; }
void audioPunchLoopStart(float seconds) { audioPunchSet(seconds, 1.0f, 0.0f); }
void audioPunchReverseStart() { audioPunchSet(0.0f, -1.0f, 0.0f); }
void audioPunchHalfSpeedStart() { audioPunchSet(0.0f, 0.5f, 0.0f); }
// Multiplicative per-frame decay: the rate reaches ~1% after `seconds` ("motor spinning down").
void audioPunchTapeStopStart(float seconds) { audioPunchSet(0.0f, 1.0f, seconds); }
void audioPunchStop() { audioPunchSet(0.0f, 1.0f, 0.0f); }

void audioPunchCrush(int bits, int hold) {
    g_crushBits = bits < 1 ? 1 : (bits > 16 ? 16 : bits);
    g_crushHold = hold < 1 ? 1 : hold;
}

// ---- USB audio card (ESP32 only) ----
// A REAL USB Audio Class (UAC) microphone device — the host OS sees a native sound card,
// no python bridge script needed. Replaces an earlier piggybacked-CDC approach (same idea
// as a reference project the user pointed at, TYPE-2: mirror audio over the existing
// Serial/CDC link with a sync-marker protocol). That approach's bulk-transfer bandwidth
// measured a hard ceiling around ~7-10KB/s on this chip regardless of tuning (chunk size,
// producer CPU load, baud rate — none of it moved the needle), forcing a lossy 7350Hz/
// 8-bit mono compromise that still sounded "dégeu". A UAC device's isochronous endpoint
// has guaranteed, reserved bandwidth (~1MB/s on full-speed USB) instead of competing bulk
// traffic, easily covering full 44.1kHz/16-bit stereo (176KB/s) with huge margin — the
// right fix once it was clear the bottleneck wasn't anything tunable on this end.
//
// usbAudioCardTick() is called from i2s.c's esp_fill_audio_buffer_task() — a HIGH-PRIORITY
// REAL-TIME FreeRTOS task. This is safe to call directly here (unlike the old CDC bridge's
// Serial.write(), which could spin for up to its tx_timeout_ms under backpressure and once
// caused a real freeze bug): TinyUSB's tud_audio_write() just pushes into its own internal
// FIFO (own header: "call in I2S receive callback", i.e. designed for exactly this kind of
// real-time-task call site) and returns immediately — if the host isn't draining fast
// enough the FIFO simply drops/truncates, it never blocks the caller.
// Off by default (-DGRVEP_USB_AUDIO_CARD=1 to build it): constructing g_usbAudioCard alone registers the UAC
// interface, whose capture fails next to USB MIDI and froze FL Studio (see setup() in main.cpp).
#if !defined(SIMULATOR) && GRVEP_USB_AUDIO_CARD
#include "USBAudioCard.h"

namespace {
USBAudioCard g_usbAudioCard(ENGINE_SR, UAC_BPS_16, UAC_SPK_NONE, UAC_MIC_STEREO);

// TEMP DBG: testing whether stale data sitting in the IN FIFO from before the host
// activates the mic interface (we write() continuously from boot regardless of host
// state) is what corrupts the very first isochronous packets — gate writes on the real
// interface-enable event instead of writing unconditionally from boot.
volatile bool g_micActive = false;

void usbAudioCardOnEvent(void *arg, esp_event_base_t base, int32_t id, void *data) {
    if (id == ARDUINO_USB_AUDIO_CARD_INTERFACE_ENABLE_EVENT) {
        auto *p = (arduino_usb_audio_card_event_data_t *)data;
        if (p->interface_enable.interface == UAC_INTERFACE_MIC) {
            g_micActive = p->interface_enable.enable;
        }
    }
}
}

void usbAudioCardBegin() {
    g_usbAudioCard.onEvent(usbAudioCardOnEvent);
    g_usbAudioCard.begin();
}

extern "C" void usbAudioCardTick(const int16_t *stereoBlock, int frames) {
    if (!g_micActive) return;  // TEMP DBG: don't write until the host has actually activated the stream
    g_usbAudioCard.write(stereoBlock, (uint16_t)(frames * 2 * sizeof(int16_t)));
}
#else
// Only called from i2s.c/main.cpp, both ESP32-only (i2s.c isn't part of the simulator's
// own build at all — see simulator/CMakeLists.txt's AMY_SOURCES) — these branches never
// actually run, kept only so the symbols still exist if anything else ever references them.
void usbAudioCardBegin() {}
extern "C" void usbAudioCardTick(const int16_t *stereoBlock, int frames) {
    (void)stereoBlock;
    (void)frames;
}
#endif

// ==========================================================================
// No-op stubs for the rest of audio_engine.h's surface, filled in per
// structure/MIGRATION_PLAN.md (phase B). tools/amy_report.py lists which are still empty
// and how often main.cpp calls each.
// ==========================================================================
// The main graph's N_FILTER back to `shape`'s own baseline (kShapeTable, as audioSetShape()
// sets it) — undoes any live audioSetFilter() override.
void audioRestoreShapeFilter(SynthShape shape) {
    if (!g_mainReady || shape >= SHAPE_COUNT) return;
    const ShapeParams &sp = kShapeTable[shape];
    g_mainEngine.set_param(N_FILTER, FLT_MODE, sp.filterMode);
    g_mainEngine.set_param(N_FILTER, FLT_CUTOFF, sp.cutoffSemi * 256);
    g_mainEngine.set_param(N_FILTER, FLT_RES, sp.res);
}

// Live filter of the main graph (MOD2/FELU/PRESETS macros, EXP/GEN/POKEMON pots...).
// cutoffHz <= 0 is the callers' long-standing "back to the shape's own filter" (mode
// exits, voice changes). resonance: this codebase's ~1..4 scale (see audioSetFilterFreq).
void audioSetFilter(float cutoffHz, float resonance) {
    if (cutoffHz <= 0.0f) { audioRestoreShapeFilter(g_currentMainShape); return; }
    if (g_mainReady) g_mainEngine.set_param(N_FILTER, FLT_MODE, FLTM_LP);
    audioSetFilterFreq(cutoffHz, resonance);
}

// Legacy AMY-era "every synth channel" variants: the fusion engine has one main graph.
void audioSetAllFilters(float cutoffHz, float resonance) { audioSetFilter(cutoffHz, resonance); }
void audioSetAllFiltersT(float cutoffHz, float resonance, uint8_t filterType) {
    (void)filterType;   // AMY's FILTER_LPF/LPF24... — always a low-pass on N_FILTER
    audioSetFilter(cutoffHz, resonance);
}

// Generic, live cutoff/resonance control for the CURRENT SYNTH shape — was a pure no-op
// stub, confirmed as the reason "SYNTH > SAWFM: je n'arrive pas à changer la texture via
// DEPTH et CUTOFF" and, more broadly, why main.cpp's own pot-dispatch code had to treat
// P4-P7 as "genuinely control nothing" for every shape except SAW_FM's own special case
// ("j'aimerais que plus d'instruments puissent se régler quand c'est possible"). Touches
// the same N_FILTER node audioSetShape()'s kShapeTable sets a per-shape baseline on, so
// this is a live override on top of that baseline, not a separate path.
void audioSetFilterFreq(float cutoffHz, float resonance) {
    if (!g_mainReady) return;
    g_mainEngine.set_param(N_FILTER, FLT_CUTOFF, hzToPitchUnits(cutoffHz));
    // resonance follows this codebase's own 1..4-ish convention (e.g. T303's t303Reso =
    // 1 + pot*2..3) — anchor resonance=1 (a pot at its own zero) to resoQ=0 (gentle), not
    // resoQ=0.25: that offset left LADDER's k=3.9*resoQ already at ~1.0 (near self-
    // oscillation) even at the pot's lowest position, confirmed directly — cutoff barely
    // changed the sound at all (peak/zero-crossing both nearly flat across the pot's full
    // sweep) because a near-self-oscillating resonant peak was dominating regardless of
    // where the cutoff itself sat.
    float resoQ = (resonance - 1.0f) / 3.0f;
    if (resoQ < 0.0f) resoQ = 0.0f; else if (resoQ > 1.0f) resoQ = 1.0f;
    g_mainEngine.set_param(N_FILTER, FLT_RES, (int32_t)(resoQ * 32767.0f));
}

// SAW_FM's own DEPTH+CUTOFF pots — cutoff/resonance go through the same generic
// audioSetFilterFreq() path. Only meaningful while N_OSCX is actually active
// (audioSetShape() mutes it for every shape but SAW_FM/SUPERSAW) — harmless no-op
// otherwise since set_param on a muted node just never reaches the ear.
//
// DEPTH drives BOTH of FM2's own params, not just OSCX_TIMBRE (modulation index) alone —
// confirmed directly (measured zero-crossing rate 24->83->177->298 across depth 0->1,
// a strong, real, monotonic brightness increase with no glitches) that index alone
// already works; the complaint ("la modification de texture n'est pas ouf, contrairement
// au P2 des 303") is a character/range one, not a wiring bug: index alone only ever
// brightens the SAME carrier:modulator ratio, a one-dimensional "more sidebands" sweep.
// T303's P2 (wavefold) feels more dramatic because it sweeps drive AND mix together, two
// dimensions at once. OSCX_MORPH (FM2's frequency ratio, 0.5x..12x, osc_engines.cpp's own
// 16-step table) is FM's actual "flavor" control — low ratios stay closer to harmonic/
// musical, high ratios go inharmonic/bell-like/clangorous. Sweeping it alongside TIMBRE
// gives one knob a qualitative character shift on top of the brightness one, not just a
// louder version of the same tone.
void audioSetFmParams(float depth, float cutoffHz, float resonance) {
    if (!g_mainReady) return;
    int32_t timbre = (int32_t)(depth * 32767.0f);
    if (timbre < 0) timbre = 0; else if (timbre > 32767) timbre = 32767;
    g_mainEngine.set_param(N_OSCX, OSCX_TIMBRE, timbre);
    g_mainEngine.set_param(N_OSCX, OSCX_MORPH, timbre);
    audioSetFilterFreq(cutoffHz, resonance);
}

void audioSetFmDepth(float depth) {
    if (!g_mainReady) return;
    int32_t timbre = (int32_t)(depth * 32767.0f);
    if (timbre < 0) timbre = 0; else if (timbre > 32767) timbre = 32767;
    g_mainEngine.set_param(N_OSCX, OSCX_TIMBRE, timbre);
    g_mainEngine.set_param(N_OSCX, OSCX_MORPH, timbre);
}

// level 0..1.5 (fxList's own declared range; UI's "Lvl" doubles as mix) -> RVB_MIX.
// liveness 0.5..1 -> RVB_DECAY directly (q15 fraction). damping/xover_hz (0..1 /
// 500..8000Hz) are literal Hz targets here, so they're converted to the module's
// pitch-unit params (MIDI note * 256) via the standard log2 note formula.
void audioSetReverb(float level, float liveness, float damping, float xover_hz) {
    g_reverbOn = level > 0.0001f;
    if (!g_fxReverb) return;
    if (!g_reverbOn) { g_fxReverb->set_param(RVB_MIX, 0); return; }
    g_fxReverb->set_param(RVB_MIX, (int32_t)(constrain(level, 0.0f, 1.0f) * kUnity));
    g_fxReverb->set_param(RVB_DECAY, (int32_t)(constrain(liveness, 0.0f, 1.0f) * kUnity));
    float dampHz = 12000.0f - constrain(damping, 0.0f, 1.0f) * 10000.0f;   // 1=dark(2000Hz)..0=bright(12000Hz)
    g_fxReverb->set_param(RVB_DAMP, (int32_t)((69.0f + 12.0f * log2f(dampHz / 440.0f)) * 256.0f));
    g_fxReverb->set_param(RVB_BANDWIDTH, (int32_t)((69.0f + 12.0f * log2f(xover_hz / 440.0f)) * 256.0f));
}

// Chorus's LFO rate/depth are fixed internally (no native per-param control) — lfo_freq
// has no mapping; depth instead picks among the module's 3 fixed voicings (I/II/I+II),
// a documented simplification rather than a literal 1:1 param.
void audioSetChorus(float level, float lfo_freq, float depth) {
    (void)lfo_freq;
    g_chorusOn = level > 0.0001f;
    if (!g_fxChorus) return;
    if (!g_chorusOn) { g_fxChorus->set_param(CHR_MODE, CHRM_OFF); return; }
    int mode = depth > 0.66f ? CHRM_I_II : depth > 0.33f ? CHRM_II : CHRM_I;
    g_fxChorus->set_param(CHR_MODE, mode);
    g_fxChorus->set_param(CHR_MIX, (int32_t)(constrain(level, 0.0f, 1.0f) * kUnity));
}

// FLANGER used to route through AMY's config_chorus() — confirmed dead: nothing in this
// build's render path (audioEngineRenderBlock(), the new engine's own render+mix
// pipeline) ever calls AMY's render/mix functions any more, so that call only mutated
// AMY state nobody ever reads. Replaced with the engine's own Flanger module. FLG_RATE
// is "pitch units relative to 1Hz" (fx2_modules.cpp's own lfo_inc() comment) — a
// DIFFERENT convention from the "MIDI-note*256 relative to A4=440Hz" units this file
// uses for absolute-pitch params elsewhere (RVB_DAMP, SFT_FREQ, etc.) — do not reuse
// that other formula here. max_delay_ms is remapped from the UI's 5-100ms range onto
// ~0.5-20ms: Flanger::init()'s own delay-line room is only ~22ms (0.022*kSampleRate+8
// samples), and DelayLine::read()'s single wraparound correction does not bounds-check
// a request past that — confirmed by reading it directly, a real out-of-bounds read,
// not just an audio-quality clamp.
static float g_flangerFb = 0.5f;                     // 2026-11-16: the jet's feedback on the knob (it was the module's default)
void audioSetFlangerFb(float fb) { g_flangerFb = fb; }
void audioSetFlanger(float level, float lfo_freq, float depth, float max_delay_ms, bool on) {
    g_flangerOn = on;
    if (!g_fxFlanger) return;
    if (!on) { g_fxFlanger->set_param(FLG_MIX, 0); return; }
    g_fxFlanger->set_param(FLG_MIX, (int32_t)(constrain(level, 0.0f, 1.0f) * kUnity));
    float hz = constrain(lfo_freq, 0.02f, 100.0f);
    g_fxFlanger->set_param(FLG_RATE, (int32_t)(3072.0f * log2f(hz)));
    g_fxFlanger->set_param(FLG_DEPTH, (int32_t)(constrain(depth, 0.0f, 1.0f) * kUnity));
    float dlyMs = constrain(max_delay_ms, 5.0f, 100.0f);
    float remappedMs = 0.5f + (dlyMs - 5.0f) / (100.0f - 5.0f) * (20.0f - 0.5f);
    g_fxFlanger->set_param(FLG_DELAY, (int32_t)(remappedMs * 16.0f));
    g_fxFlanger->set_param(FLG_FEEDBACK, (int32_t)(constrain(g_flangerFb, -0.9f, 0.9f) * 32767.0f));
}

// Shared by DELAY (fxList slot 5) and RES (slot 13, audioSetResDelay() below) — same
// signature/units, different Module instance each, per fxList's own "the two sound
// genuinely different" intent (see audioSetResDelay()'s declaration comment).
static void setDelayModule(Module *m, bool &onFlag, float level, float delay_ms, float feedback, float filter_coef) {
    onFlag = level > 0.0001f;
    if (!m) return;
    if (!onFlag) { m->set_param(DLY_MIX, 0); return; }
    m->set_param(DLY_MIX, (int32_t)(constrain(level, 0.0f, 1.0f) * kUnity));
    m->set_param(DLY_TIME, (int32_t)(delay_ms * 16.0f));   // native units: ms*16
    m->set_param(DLY_FEEDBACK, (int32_t)(constrain(feedback, 0.0f, 1.0f) * 31000.0f));
    // filter_coef (-1..1, this FX's "Tone") -> a damping cutoff: -1=dark(1000Hz)..1=bright(15000Hz)
    float hz = 8000.0f + constrain(filter_coef, -1.0f, 1.0f) * 7000.0f;
    m->set_param(DLY_DAMP, (int32_t)((69.0f + 12.0f * log2f(hz / 440.0f)) * 256.0f));
}
void audioSetDelay(float level, float delay_ms, float feedback, float filter_coef) {
    setDelayModule(g_fxDelayMod, g_fxDelayOn, level, delay_ms, feedback, filter_coef);
}
void audioSetResDelay(float level, float delay_ms, float feedback, float filter_coef) {
    setDelayModule(g_fxResDelayMod, g_resDelayOn, level, delay_ms, feedback, filter_coef);
}

// Own Delay instance (NOT TunedComb — tried first, measured directly as nearly
// inaudible: TunedComb's CMB_TUNE is a musical-pitch delay length, ~ms-scale at most;
// feeding it a 100-700ms tempo-synced echo time converts to a 1-10Hz "pitch", far
// outside its designed range and effectively a no-op). A Delay at high feedback gives
// the genuinely self-sustaining, resonant-sounding echo this FX actually wants. wild
// scales how much of `feedback` reaches the delay's own feedback param (0=gentle
// quick decay matching RES's character, 1=near-self-oscillating), matching this FX's
// existing "Wild" intent exactly.
void audioSetResoEcho(float level, float feedback, float damp, float wild, float delay_ms, bool on) {
    g_combOn = on;
    if (!g_fxResoDelayMod) return;
    if (!on) { g_fxResoDelayMod->set_param(DLY_MIX, 0); return; }
    g_fxResoDelayMod->set_param(DLY_MIX, (int32_t)(constrain(level, 0.0f, 1.5f) / 1.5f * kUnity));
    g_fxResoDelayMod->set_param(DLY_TIME, (int32_t)(delay_ms * 16.0f));
    float fb = constrain(feedback, 0.0f, 1.0f) * (0.3f + constrain(wild, 0.0f, 1.0f) * 0.7f);
    g_fxResoDelayMod->set_param(DLY_FEEDBACK, (int32_t)(fb * 31000.0f));
    float dampHz = 8000.0f - constrain(damp, 0.0f, 1.0f) * 7200.0f;   // 1=dark(800Hz)..0=bright(8000Hz)
    g_fxResoDelayMod->set_param(DLY_DAMP, (int32_t)((69.0f + 12.0f * log2f(dampHz / 440.0f)) * 256.0f));
}

// type (0=Overdrive,1=Distort,2=Fuzz,3=Destrukt) only varies the pre-gain curve here —
// a coarser approximation than the old 4 genuinely distinct AMY algorithms, scoped down
// given the master FX chain itself (see its own comment) is new, hand-rolled DSP, not a
// port of AMY's own drive code.
// Reported "OVRD ne fait rien ou augmente simplement le son": confirmed directly — two
// real bugs, not a perception issue. (1) "Tone" was literally `x *= tone`, a second
// amplitude multiply stacked on top of "Lvl" with zero actual tone-shaping, so the whole
// knob just changed loudness. Fixed: Tone now sweeps a real post-distortion SVF lowpass
// (same core as FILT/LADDER) from a dark ~400Hz tilt (tone=0) up to a near-full-bandwidth
// ~16kHz pass (tone=1) — the harmonics the saturation stage generates are genuinely
// filtered, not just scaled. (2) kTypeGain's pre-gain multipliers were too small to ever
// drive this engine's typical signal level (~0.08 normalized for a single held note,
// measured directly — most content never gets near full scale) into tanh's visibly
// curving region: OVRD's old 2.0 gave a max pre-gain of only 3x even at Drv=1.0 (0.08*3=
// 0.24, tanh(0.24)=0.236 — indistinguishable from clean). Rescaled 5x across all four
// types so default Drv=0.5 already lands OVRD in clearly-audible warmth territory
// (0.08*6=0.48, tanh=0.45) while DSTR at Drv=1.0 still reaches full hard-clip/fuzz.
// 2026-11-16: the input is normalised by its own peak first (applyMasterFx()), so the gain is now over the signal's
// peak: Drv 0 = the curve's knee, 1 = several times past it; FOLD (3) folds the wave over itself (REP's place).
void audioSetDrive(float drive, float tone, float level, uint8_t type, bool on) {
    static const float kTypeGain[4] = {7.0f, 14.0f, 10.0f, 6.0f};   // (2026-12-22: OVRD's mids, DIST's clip, FUZZ's bias, FOLD's folds)
    if (on && !g_driveOn) {
        g_drvSplit[0] = g_drvSplit[1] = g_drvDcX[0] = g_drvDcX[1] = g_drvDcY[0] = g_drvDcY[1] = 0.0f;
        g_drvWIn[0] = g_drvWIn[1] = g_drvWOut[0] = g_drvWOut[1] = 0.0f;
        g_drvReset.store(true, std::memory_order_release);
    }
    g_driveOn = on;
    g_driveType = type < 4 ? type : 0;
    g_driveAmt = drive * kTypeGain[g_driveType];
    g_driveLevel = level;
    if (on) {
        float toneHz = 700.0f * powf(25.0f, constrain(tone, 0.0f, 1.0f));   // 700 Hz .. 17.5 kHz (was 400 .. 16 k: the default 0.6 hid the harmonics at 3.6 kHz)
        toneHz = fminf(toneHz, 0.45f * (float)kSampleRate);
        setSvfCutoffRes(g_driveToneCoef, toneHz, 0.7f);
    }
}

// ---- The 4x4 grid's new FX (2026-11-16, see "Master FX chain, part 3") ----
void audioFxClock(float bpm) {
    g_fxClockBpm = constrain(bpm, 20.0f, 300.0f); g_fxStepRate = g_fxClockBpm / 15.0f / (float)kSampleRate;
    const int b = (int)lroundf(g_fxClockBpm);   // (loop(): the same thread as RACK's other posts)
    if (g_rackReady && b != g_rackTrBpm) {
        std::lock_guard<std::mutex> lk(g_rackCtl);
        if (g_rackEng->set_transport(b, true, false)) g_rackTrBpm = b;
    }
}
void audioFxStepSync(int step) {
    g_fxSyncReq.store(step & 15, std::memory_order_release);
    // RACK's clock (Glitch's Auto draws on its beats) back to beat 0 at each bar of the shared clock: stopped then started in the same
    // block, the engine's start puts its position at 0.
    if ((step & 15) == 0 && g_rackReady && g_rackTrBpm > 0) {
        std::lock_guard<std::mutex> lk(g_rackCtl);
        if (g_rackEng->set_transport(g_rackTrBpm, false, false)) g_rackEng->set_transport(g_rackTrBpm, true, false);
    }
}

// DELAY's types: 0 CLEAN (bright), 1 TAPE (dark, its time wobbling), 2 RESO (feedback pushed near self-oscillation,
// bright: RESECHO's sound). level 0..1 is the wet share up to 0.6 (the module cross-fades: past it the dry fades).
void audioSetDelayType(float level, float delay_ms, float feedback, uint8_t type, bool on) {
    g_fxDelayOn = on && level > 0.0001f;
    Module *m = g_fxDelayMod;
    if (!m) return;
    if (!g_fxDelayOn) { m->set_param(DLY_MIX, 0); return; }
    m->set_param(DLY_MIX, (int32_t)(constrain(level, 0.0f, 1.0f) * 0.6f * kUnity));
    m->set_param(DLY_TIME, (int32_t)(delay_ms * 16.0f));
    float fb = constrain(feedback, 0.0f, 0.95f), hz = 12000.0f, tmod = 0.0f;
    if (type == 1) { hz = 2600.0f; tmod = 1.6f; }
    else if (type == 2) { fb = 0.6f + fb * 0.4f; hz = 7000.0f; }
    else if (type == 3) { hz = 9000.0f; while (delay_ms * 2.0f > ENGINE_DELAY_MAX_MS) delay_ms *= 0.5f; }   // PING PONG (2026-12-09): the
    // echoes left / right in turn, a period of 2 x the time on the one line (ENGINE_FX_MONO): a time past half the line halved (still on
    // the tempo)
    m->set_param(DLY_TIME, (int32_t)(delay_ms * 16.0f));
    m->set_param(DLY_PINGPONG, type == 3 ? 1 : 0);
    m->set_param(DLY_FEEDBACK, std::min<int32_t>((int32_t)(constrain(fb, 0.0f, 0.985f) * 32767.0f), 31000)   /* the master DELAY as before (the module now takes up to 32767) */);
    m->set_param(DLY_DAMP, (int32_t)((69.0f + 12.0f * log2f(hz / 440.0f)) * 256.0f));
    m->set_param(DLY_TIME_MOD, (int32_t)(tmod * 16.0f));
}

void audioSetCrush(float bits, float down, float mix, bool on) {
    g_crushOn = on;
    g_crushLevels = powf(2.0f, constrain(bits, 2.0f, 16.0f) - 1.0f);
    g_crushDown = (int)constrain(lroundf(down), 1L, 32L);
    g_crushMix = constrain(mix, 0.0f, 1.0f);
}
void audioSetTape(float wow, float flutter, float age, float mix, bool on) {
    g_tapeOn = on;
    g_tapeWow = constrain(wow, 0.0f, 1.0f); g_tapeFlut = constrain(flutter, 0.0f, 1.0f);
    g_tapeAge = constrain(age, 0.0f, 1.0f); g_tapeMix = constrain(mix, 0.0f, 1.0f);
}
void audioSetTremolo(float periodSteps, float depth, uint8_t shape, uint8_t mode, bool on) {
    g_tremOn = on;
    g_tremPeriod = constrain(periodSteps, 0.25f, 64.0f);
    g_tremDepth = constrain(depth, 0.0f, 1.0f);
    g_tremShape = shape < 3 ? shape : 0; g_tremMode = mode ? 1 : 0;
}
void audioSetSlicer(float sliceSteps, uint8_t pattern, float depth, float len, bool on) {
    g_slcOn = on;
    g_slcSlice = constrain(sliceSteps, 0.25f, 8.0f);
    g_slcPat = pattern & 7; g_slcDepth = constrain(depth, 0.0f, 1.0f); g_slcLen = constrain(len, 0.1f, 1.0f);
}
void audioSetDuck(float periodSteps, float depth, float release, bool on) {
    g_duckOn = on;
    g_duckPeriod = constrain(periodSteps, 1.0f, 16.0f);
    g_duckDepth = constrain(depth, 0.0f, 1.0f); g_duckRel = constrain(release, 0.05f, 1.0f);
}
void audioSetPhaser(float mix, float rateHz, float depth, float feedback, bool on) {
    g_phaserOn = on;
    if (!g_fxPhaser) return;
    if (!on) { g_fxPhaser->set_param(PHS_MIX, 0); return; }
    g_fxPhaser->set_param(PHS_MIX, (int32_t)(constrain(mix, 0.0f, 1.0f) * kUnity));
    g_fxPhaser->set_param(PHS_RATE, (int32_t)(3072.0f * log2f(constrain(rateHz, 0.03f, 12.0f))));
    g_fxPhaser->set_param(PHS_DEPTH, (int32_t)(constrain(depth, 0.0f, 1.0f) * kUnity));
    g_fxPhaser->set_param(PHS_FEEDBACK, (int32_t)(constrain(feedback, -0.9f, 0.9f) * 32767.0f));
    g_fxPhaser->set_param(PHS_STAGES, 3);
}
// The FX library (main.cpp's fxList[] past RAND, 2026-12-19): rack FX module k (rack.h's MOD_*), the rack's values v[0..nv) (rack.c's
// units, the module's own defaults for the rest: the caller gives them all), on / off. Its engine module is made at its first switch-on
// (the shared arena; false: no room, left off). Its parameters are set as RACK sets them (rack_fx_node()), the module's defaults first.
bool audioLibFxSet(int k, int rackType, const float *v, int nv, bool on) {
    if (k < 0 || k >= kLibFxMax) return false;
    if (on && g_arena.largest_free() < 220 * 1024) audioFrzGiveBack();   // (REPEAT's history: 176 KB)
    LibFx &f = g_libFx[k];
    std::atomic<bool> &busy = k < kLnCell0 ? g_libFxBusy : g_lnFxBusy;   // (the master chain's cells / LIGNES's)
    auto off = [&f, &busy]() {                                  // seq_cst, then the busy flag (Dekker): either the audio thread sees it off,
        f.on.store(false);                                      //   or this sees it in the chain and waits for its block's end
        for (int i = 0; i < 40 && busy.load(); i++) delay(1);
    };
    auto drop = [&]() {
        off();
        std::lock_guard<ArenaLock> al(g_arenaMtx);
        if (f.m) destroy_module(g_arena, f.m);
        if (f.m2) destroy_module(g_arena, f.m2);
        f.m = f.m2 = nullptr; f.type = f.rtype = -1; f.convIr = f.convLen = -1;
    };
    if (!on) { if (f.m) drop(); return true; }
    rack_slot_t s{};
    s.type = (uint8_t)rackType;
    for (int i = 0; i < nv && i < MOD_PARAM_MAX; i++) s.v[i] = v[i];
    NodeDesc nd{};
    for (int p = 0; p < kMaxParams; p++) nd.param[p] = INT32_MIN;
    int t = rack_fx_node_mono(s, &nd);
    const bool mono = t >= 0;
    if (!mono) t = rack_fx_node(s, &nd);
    if (t < 0) return false;
    if (f.m && (f.type != t || f.rtype != rackType || f.sr != (float)kSampleRate)) drop();   // another module in the cell, or the rate changed (ECO: made again)
    bool fresh = false;
    if (!f.m) {
        std::lock_guard<ArenaLock> al(g_arenaMtx);
        Memory mem{&g_arena, &g_arena};
        const size_t before = g_arena.used();
        f.m = fxCreate(t, mem);
        if (f.m && mono) { f.m2 = fxCreate(t, mem); if (!f.m2) { destroy_module(g_arena, f.m); f.m = nullptr; } }
        if (!f.m) { Serial.printf("fx cell %d: no room for module %d (arena largest free %u)\n", k, t, (unsigned)g_arena.largest_free()); return false; }
        f.type = (int16_t)t; f.rtype = (int16_t)rackType; f.sr = (float)kSampleRate; fresh = true;
        Serial.printf("fx cell %d: module %d made, %u bytes of the arena\n", k, t, (unsigned)(g_arena.used() - before));
    }
    if (fresh) if (const ModuleType *mt = g_fxRegistry.get(t)) for (int p = 0; p < mt->info->n_param; p++) {
        f.m->set_param(p, mt->info->param[p].def);
        if (f.m2) f.m2->set_param(p, mt->info->param[p].def);
    }
    for (int p = 0; p < kMaxParams; p++) if (nd.param[p] != INT32_MIN) { f.m->set_param(p, nd.param[p]); if (f.m2) f.m2->set_param(p, nd.param[p]); }
    if (rackType == MOD_CAB && (nd.param[CNV_IR] != f.convIr || nd.param[CNV_LENGTH] != f.convLen)) {   // the cab's IR, computed here
        if (!fresh) off();                                      //   (set_blob outside the audio thread's block)
        const int len = nd.param[CNV_LENGTH] < 16 ? 16 : (nd.param[CNV_LENGTH] > kConvMaxTaps ? kConvMaxTaps : nd.param[CNV_LENGTH]);
        int16_t *taps = (int16_t *)heap_caps_malloc(kConvMaxTaps * sizeof(int16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        ConvBlob *b = (ConvBlob *)heap_caps_malloc((kConvMaxTaps / kConvChunk + 1) * sizeof(ConvBlob), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (taps && b) {
            conv_builtin_ir(nd.param[CNV_IR], len, taps);
            const int nb = conv_blobs(taps, len, b);
            for (int i = 0; i < nb; i++) f.m->set_blob(&b[i], sizeof(ConvBlob));
            f.convIr = (int16_t)nd.param[CNV_IR]; f.convLen = (int16_t)nd.param[CNV_LENGTH];
        }
        heap_caps_free(taps); heap_caps_free(b);
    }
    f.on.store(true);
    return true;
}
// RESO: a tuned resonator (the engine's TunedComb, one a channel) on the whole mix — drums and pads ring at `note`.
void audioSetReso(float note, float feedback, float damp, float mix, bool on) {
    g_resoOn = on;
    for (Module *m : {g_fxCombL, g_fxCombR}) {
        if (!m) continue;
        if (!on) { m->set_param(CMB_MIX, 0); continue; }
        m->set_param(CMB_TUNE, (int32_t)(constrain(note, 24.0f, 108.0f) * 256.0f));
        m->set_param(CMB_FEEDBACK, (int32_t)(constrain(feedback, 0.0f, 0.97f) * 32767.0f));
        m->set_param(CMB_DAMP, (int32_t)((135.0f - constrain(damp, 0.0f, 1.0f) * 60.0f) * 256.0f));
        m->set_param(CMB_INTERVAL, 0);
        m->set_param(CMB_MIX, (int32_t)(constrain(mix, 0.0f, 1.0f) * kUnity));
    }
}

// low/mid/high (0..4, 1.0=flat — this FX's own existing convention) converted to the
// module's dB-tenths units (20*log10(gain), clamped to its own declared ±15dB range).
void audioSetEqMidF(float hz) {
    if (g_fxEq3) g_fxEq3->set_param(EQ_MIDF, (int32_t)((69.0f + 12.0f * log2f(constrain(hz, 100.0f, 8000.0f) / 440.0f)) * 256.0f));
}
void audioSetEq(float low, float mid, float high) {
    g_eqOn = !(fabsf(low - 1.0f) < 0.001f && fabsf(mid - 1.0f) < 0.001f && fabsf(high - 1.0f) < 0.001f);
    if (!g_fxEq3) return;
    auto toDbTenths = [](float gain) -> int32_t {
        float g = gain < 0.001f ? 0.001f : gain;
        return (int32_t)constrain(20.0f * log10f(g) * 10.0f, -150.0f, 150.0f);
    };
    g_fxEq3->set_param(EQ_LOW, toDbTenths(low));
    g_fxEq3->set_param(EQ_MID, toDbTenths(mid));
    g_fxEq3->set_param(EQ_HIGH, toDbTenths(high));
}

// Shared by REP and BITCRS (fxList slots 8-9) — both always called through this one
// function already (see their own comment in main.cpp: BITCRS is "wavefold at extreme
// gain to simulate bit-depth reduction", not a separate crusher), so one Shaper pair
// (SHPM_FOLD) backs both, preserving today's existing conflated behavior rather than
// introducing a new, different-sounding dedicated bit-crusher. gain>1 catches both an
// active FX and MODE_POKEMON's own baseline wavefold (baseWf, applied even with the FX
// off — see main.cpp's own case 8/9) uniformly, since both route through this same gain.
// The Shaper's SHP_DRIVE is in octaves of input gain (Q8: 256 = x2, 0 = x1, clamped at
// 6*256 = x64 — synth_modules.cpp's gain_q8()), not a multiplier. Every caller here thinks in
// plain gain (REP's 3.5x, the 303's 1x..10x fold), so they all go through this.
static int32_t shaperDriveFromGain(float gain) {
    if (gain <= 1.0f) return 0;
    int32_t d = (int32_t)(log2f(gain) * 256.0f);
    return d > 6 * 256 ? 6 * 256 : d;
}

void audioSetWavefold(float gain) {
    g_foldOn = gain > 1.001f;
    if (!g_fxFoldL || !g_fxFoldR) return;
    if (!g_foldOn) { g_fxFoldL->set_param(SHP_MIX, 0); g_fxFoldR->set_param(SHP_MIX, 0); return; }
    int32_t drive = shaperDriveFromGain(constrain(gain, 1.0f, 128.0f));
    for (Module *m : {g_fxFoldL, g_fxFoldR}) {
        m->set_param(SHP_MODE, SHPM_FOLD);
        m->set_param(SHP_DRIVE, drive);
        m->set_param(SHP_MIX, kUnity);
    }
}

void audioSetLadderFilter(float cutoffHz, float resonance, bool on) {
    g_ladderOn = on;
    if (on) setSvfCutoffRes(g_ladderCoef, cutoffHz, resonance);
}

void audioSetFiltBus(float cutoffHz, float resonance, uint8_t type, bool on) {
    g_filtOn = on;
    g_filtMode = (type == 1) ? FLTM_HP : (type == 2) ? FLTM_BP : FLTM_LP;
    if (on) setSvfCutoffRes(g_filtCoef, cutoffHz, resonance);
}

// Shifter mode 0 = literal carrier multiply — true ring modulation (the engine's own
// RINGMOD was previously conflated in spirit with TREMOLO's volume-LFO, but that's a
// control-rate effect, far too coarse for a carrier in the 20-2000Hz audio range this
// FX actually needs; Shifter is the correct engine-native fit for genuine ring mod).
static int32_t g_ringMode = 0;                        // 0 ring, 1 shift up, 2 shift down (the Shifter's modes)
void audioSetRingMode(uint8_t mode) { g_ringMode = mode < 3 ? mode : 0; }
void audioSetRingmod(float freqHz, float mix, bool on) {
    g_ringmodOn = on;
    if (!g_fxShifter) return;
    if (!on) { g_fxShifter->set_param(SFT_MIX, 0); return; }
    g_fxShifter->set_param(SFT_MODE, g_ringMode);
    float hz = constrain(freqHz, 20.0f, 8000.0f);
    g_fxShifter->set_param(SFT_FREQ, (int32_t)((69.0f + 12.0f * log2f(hz / 440.0f)) * 256.0f));
    g_fxShifter->set_param(SFT_MIX, (int32_t)(constrain(mix, 0.0f, 1.0f) * kUnity));
}

// threshold (0.05..1, a linear fraction-of-peak) -> CMP_THRESH dB via 20*log10().
// ratio (1..20, already "x:1") -> CMP_RATIO's own x10 native units. Attack/release/
// makeup aren't exposed in this FX's UI — left at the module's own fixed defaults,
// matching this FX's existing "fixed 5ms/80ms attack/release" documented behavior.
static float g_compMakeupDb = 0.0f, g_compRelMs = 80.0f;
void audioSetCompExtra(float releaseMs, float makeupDb) { g_compRelMs = releaseMs; g_compMakeupDb = makeupDb; }
void audioSetCompressor(float threshold, float ratio, bool on) {
    g_compOn = on;
    if (!g_fxComp) return;
    if (!on) { g_fxComp->set_param(CMP_MIX, 0); return; }
    float thr = constrain(threshold, 0.001f, 1.0f);
    g_fxComp->set_param(CMP_THRESH, (int32_t)constrain(20.0f * log10f(thr), -60.0f, 0.0f));
    g_fxComp->set_param(CMP_RATIO, (int32_t)constrain(ratio * 10.0f, 10.0f, 200.0f));
    // The module's own default makeup gain is +6dB — confirmed directly this masked the
    // actual gain reduction entirely in testing (a loud signal came out ~2x LOUDER, not
    // quieter). This FX's UI has no makeup control, so force it to 0dB rather than
    // inherit a hidden, surprising boost.
    g_fxComp->set_param(CMP_MAKEUP, (int32_t)constrain(g_compMakeupDb, 0.0f, 24.0f));
    g_fxComp->set_param(CMP_RELEASE, (int32_t)constrain(g_compRelMs, 10.0f, 1000.0f));
    g_fxComp->set_param(CMP_MIX, kUnity);
}

void audioPlayDrumPad(uint8_t col, float vel) {
    // col follows DRUM2's own pad convention (KK1/SN1/HHC/CLP/BNG/OHH/CHH/RDE,
    // kDrum2Labels in main.cpp — NOT DRUMS_BD..OH, confirmed via main.cpp:1867's own
    // comment: "Reuses DRUM2's own 8 pads"). This is pad-blob slots 0-7, set up 1:1 by
    // kPadSetup above — no extra mapping needed here any more.
    uint8_t pad = (col < 8) ? col : 0;
    triggerPadTuned(pad, vel, 0, 0.0f);
}

// amyWave carries AMY's own wave-type ids (SINE=0, PULSE=1, SAW_DOWN=2, SAW_UP=3,
// TRIANGLE=4, NOISE=5, see src/amy_ids.h) — t303AmyWave() in main.cpp
// still returns these, unchanged, so map them onto this engine's own WAVE_* ids here
// rather than touching every call site.
uint8_t t303WaveFromAmy(uint8_t amyWave) {
    switch (amyWave) {
        case 1: return WAVE_PULSE_;      // PULSE
        case 2: return WAVE_SAW_DOWN_;   // SAW_DOWN
        case 3: return WAVE_SAW_;        // SAW_UP
        case 4: return WAVE_TRI_;        // TRIANGLE
        case 5: return WAVE_NOISE_;      // NOISE
        default: return WAVE_SINE_;      // SINE
    }
}

float   g_t303LastCut = 1000.0f;        // the cutoff the pots set (Hz), the joystick's offset applies on it
int32_t g_t303JoyCut = 0;               // the joystick's cutoff offset (pitch units, 256 a semitone)
int32_t g_t303JoyBend = 0;
void t303ApplyParams(float cutoff, float reso, float envMod) {
    if (!g_t303Role.ready) return;
    g_t303LastCut = cutoff;
    g_t303Engine.set_param(T3_FILTER, FLT_CUTOFF, hzToPitchUnits(cutoff) + g_t303JoyCut);
    // 0.3..1.0 of full scale, not 0..1: even the TB-303's own lowest Reso setting has
    // clearly audible resonance, never a flat/neutral filter.
    float resoQ = (0.3f + 0.7f * (reso - 1.0f) / 2.0f);
    if (resoQ < 0.0f) resoQ = 0.0f; else if (resoQ > 1.0f) resoQ = 1.0f;
    g_t303Engine.set_param(T3_FILTER, FLT_RES, (int32_t)(resoQ * 32767.0f));
    if (g_t303FilterEdge >= 0) {
        float d = envMod / 10.0f;   // t303EnvMod's own range is 0..10 (pots[4].value*10)
        if (d < 0.0f) d = 0.0f; else if (d > 1.0f) d = 1.0f;
        g_t303Engine.set_edge_depth(g_t303FilterEdge, (q15)(d * 32767.0f));
    }
}

static void t303WaveReset();   // below, next to audioT303Wave()
void audioT303Init(float cutoff, float reso, float envMod, float decay, uint8_t amyWave) {
    if (!g_t303Role.ready) return;
    t303ApplyParams(cutoff, reso, envMod);
    g_t303Engine.set_param(T3_ENV, ENV_DECAY, (int32_t)decay);
    g_t303Engine.set_param(T3_OSC, OSC_WAVE, t303WaveFromAmy(amyWave));
    t303WaveReset();
}

void audioT303NoteOn(uint8_t midiNote, float vel) {
    if (!g_t303Role.ready) return;
    int vel127 = (int)(vel * 127.0f);
    if (vel127 < 1) vel127 = 1;
    if (vel127 > 127) vel127 = 127;
    // decay can reach ~3000ms (t303Decay = 30 * 100^pot) — same "cover the longest
    // built-in decay plus release/tail margin" approach as the drum roles' own window.
    // A held note keeps the voice rendering past that (g_t303Held): it used to go silent 3.3 s after
    // its note-on, key still down (I303 "le sustain n'affecte pas la durée", 2026-11-02).
    g_t303Role.activeUntilMs = millis() + 3300;
    if (g_t303Held.load() < 32) g_t303Held++;
    g_t303Engine.note_on(midiNote, vel127);
}

void audioT303NoteOff(uint8_t midiNote) {
    if (!g_t303Role.ready) return;
    g_t303Engine.note_off(midiNote);
    if (g_t303Held.load() > 0) g_t303Held--;
    const uint32_t tail = millis() + (uint32_t)g_t303ReleaseMs + 300;   // the release, then a margin
    if ((int32_t)(tail - g_t303Role.activeUntilMs) > 0) g_t303Role.activeUntilMs = tail;
}

// Every voice of the T303 engine off (mode switches): forgets the held count, keeps the release tail.
void audioT303AllNotesOffEngine() {
    if (!g_t303Role.ready) return;
    g_t303Engine.all_notes_off();
    g_t303Held = 0;
    g_t303Role.activeUntilMs = millis() + (uint32_t)g_t303ReleaseMs + 300;
}

// The T303 envelope's release (ms) also sets how long a released voice stays allocated (VO_TAIL_MS)
// and how long the engine keeps rendering after the last note-off.
static void t303SetRelease(float relMs) {
    if (relMs < 1.0f) relMs = 1.0f;
    g_t303ReleaseMs = relMs;
    g_t303Engine.set_param(T3_ENV, ENV_RELEASE, (int32_t)relMs);
    g_t303Engine.set_param(T3_VOUT, VO_TAIL_MS, (int32_t)relMs + 400);
}

void audioT303Params(float cutoff, float reso, float envMod, float decay) {
    if (!g_t303Role.ready) return;
    t303ApplyParams(cutoff, reso, envMod);
    g_t303Engine.set_param(T3_ENV, ENV_DECAY, (int32_t)decay);
}

void audioT303SetAmpEnv(float atkMs, float sus, float relMs) {
    if (!g_t303Role.ready) return;
    g_t303Engine.set_param(T3_ENV, ENV_ATTACK, (int32_t)atkMs);
    g_t303Engine.set_param(T3_ENV, ENV_SUSTAIN, (int32_t)(sus * 32767.0f));
    t303SetRelease(relMs);
}


void audioT303SetSustain(float sustain) {
    if (g_t303Role.ready) g_t303Engine.set_param(T3_ENV, ENV_SUSTAIN, (int32_t)(sustain * 32767.0f));
}

// Same technique as audioSetPitchBend() (SYNTH's own joystick bend): ratio is a frequency
// multiplier (2^(semitones/12)), added live to OSC_PITCH's otherwise-unused flat
// baseline — see that function's own comment for why this needs no graph change. This is
// what main.cpp's own extensive slide/bend call sites already assume.
// The joystick alone in I303 / 303S (SAMPLER_PLAN.md step 1): X bends +-2 semitones, Y up opens the filter, down
// closes it (+-2 octaves on the pots' cutoff). Sent only when it moved (each is one or three engine commands).
void audioT303Joy(float x, float y) {
    if (!g_t303Role.ready) return;
    auto dz = [](float v) { return fabsf(v) < 0.08f ? 0.0f : (v > 0 ? v - 0.08f : v + 0.08f) / 0.92f; };
    const int32_t bend = (int32_t)lroundf(dz(x) * 2.0f * 32.0f) * 8;          // 1/32 semitone steps
    const int32_t cut = (int32_t)lroundf(-dz(y) * 24.0f * 8.0f) * 32;         // 1/8 semitone steps
    if (bend != g_t303JoyBend) {
        g_t303JoyBend = bend;
        g_t303Engine.set_param(T3_OSC, OSC_PITCH, kT303CenterPitch + bend);
        g_t303Engine.set_param(T3_SUB1, OSC_PITCH, kT303CenterPitch - 12 * 256 + bend);
        g_t303Engine.set_param(T3_SUB2, OSC_PITCH, kT303CenterPitch - 24 * 256 + bend);
    }
    if (cut != g_t303JoyCut) {
        g_t303JoyCut = cut;
        g_t303Engine.set_param(T3_FILTER, FLT_CUTOFF, hzToPitchUnits(g_t303LastCut) + cut);
    }
}

void audioT303PitchBend(float ratio) {
    if (!g_t303Role.ready) return;
    float semis = (ratio > 0.0f) ? 12.0f * log2f(ratio) : 0.0f;
    const int32_t bend = (int32_t)lroundf(semis * 256.0f);
    g_t303Engine.set_param(T3_OSC, OSC_PITCH, kT303CenterPitch + bend);
    g_t303Engine.set_param(T3_SUB1, OSC_PITCH, kT303CenterPitch - 12 * 256 + bend);   // the sub-octaves slide along
    g_t303Engine.set_param(T3_SUB2, OSC_PITCH, kT303CenterPitch - 24 * 256 + bend);
}

// A new wave starts from a plain one: 50 % pulse width and no PWM (the UI then applies its P2, main.cpp's
// t303ApplyP2()). SQF used to keep NAP's 2 % width when picked after it.
static void t303WaveReset() {
    g_t303Engine.set_param(T3_OSC, OSC_PW, 16384);
    g_t303Engine.set_param(T3_LFO, LFO_LEVEL, 0);
}
void audioT303Wave(uint8_t amyWave) {
    if (!g_t303Role.ready) return;
    g_t303Engine.set_param(T3_OSC, OSC_WAVE, t303WaveFromAmy(amyWave));
    t303WaveReset();
}

// SQ2's P2: the PWM depth, 0 .. +-0.43 of the width around 50 % (the width stays >= 7 %).
void audioT303Pwm(float depth) {
    if (!g_t303Role.ready) return;
    depth = depth < 0.0f ? 0.0f : (depth > 1.0f ? 1.0f : depth);
    g_t303Engine.set_param(T3_LFO, LFO_LEVEL, (int32_t)(depth * 14000.0f));
}


void audioT303Duty(float duty) {
    if (!g_t303Role.ready) return;
    int32_t pw = (int32_t)(duty * 32767.0f);
    if (pw < 1024) pw = 1024; else if (pw > 31744) pw = 31744;
    g_t303Engine.set_param(T3_OSC, OSC_PW, pw);
}

// depth 0..1 (P2's own pot range) -> SHP_DRIVE (input gain 1x..10x, through
// shaperDriveFromGain()) and SHP_MIX (dry/wet — 0 at depth=0 so the pot's bottom end is a
// clean passthrough, not a flat SHPM_FOLD coloration). Explicitly sets SHP_MODE=SHPM_FOLD every
// call (not just once at graph build time) so switching P1's wave away from TRI2/SAW2 — and
// back to any wave that routes P2 here (PULSE/NAP/default) — can't leave the shaper stuck
// in SHPM_DIODE from a previous audioT303WavefoldAsym() call.
// Until 2026-11-01 the drive was written as 256 + depth*9*256, which the Shaper reads as
// 2^(1 + 9*depth), clamped at x64: SAW at full P2 folded so many times that nothing was left
// under the 303's filter (near-silence). A sine fold of a ramp at gain g is mostly harmonic
// g/2, so even 10x left SAW silent: the fold now stops at 7x and never takes more than 60% of
// the mix (measured: SAW 458 -> 327 -> 200 RMS over P2, NAP 2784 -> 560). Test 15_t303_p2.
constexpr float kT303FoldMaxMix = 0.6f;
// --- DISTO (6th t303Patch, see t303CyclePatch() in main.cpp) --------------------------
// First attempt used SHPM_DIODE (asymmetric: the negative half is driven at a REDUCED,
// scaled-down gain before its own tanh) — reported directly as muffling the acid sound
// instead of sharpening it, which tracks: half the waveform never gets driven as hard as
// the other, so the overall result is quieter/duller, not sharper. SHPM_TANH is symmetric
// (same curve both polarities, no half-wave attenuation) — driven hard, it's the standard
// warm-but-aggressive analog-style saturation character, closer to what driving a real
// 303 past clean headroom (or the well-known diode-clipper overdrive mod many 303 clones
// get) actually sounds like: bright and biting, not smothered.
// This is now a dedicated PATCH (one of 6 selectable T303 voicings, t303CyclePatch() in
// main.cpp), not a blendable FX — so unlike P2's texture knob below, mix commits fully
// (1.0) rather than leaving a clean sliver; selecting a different patch cleanly reverts.
// audioT303Wavefold()/audioT303WavefoldAsym() both check g_t303DistoOn FIRST and, if set,
// apply this fixed drv/mix instead of their own depth-driven logic — so every one of their
// ~15 call sites across main.cpp (P1-wave dispatch, P2-texture pot deltas, mode-entry
// inits) keeps re-asserting DISTO for free, with zero changes to any of those call sites.
static bool  g_t303DistoOn  = false;
static float g_t303DistoDrv = 16.0f;   // 1x..20x
static float g_t303DistoMix = 1.0f;    // 0..1

// Pushes the override (or reverts to depth=0's clean passthrough) into T3_SHAPE
// immediately, not just the flag — several of the ~15 Wavefold/WavefoldAsym call sites
// only fire on a wave switch or mode entry, or are gated on the P2 pot actually moving, so
// toggling DISTO from patch-select can't rely on one of them re-firing soon on its own.
void audioT303SetDisto(bool on, float drv, float mix) {
    g_t303DistoOn  = on;
    g_t303DistoDrv = constrain(drv, 1.0f, 20.0f);
    g_t303DistoMix = constrain(mix, 0.0f, 1.0f);
    if (!g_t303Role.ready) return;
    if (on) {
        g_t303Engine.set_param(T3_SHAPE, SHP_MODE, SHPM_TANH);
        g_t303Engine.set_param(T3_SHAPE, SHP_DRIVE, shaperDriveFromGain(g_t303DistoDrv));
        g_t303Engine.set_param(T3_SHAPE, SHP_MIX, (int32_t)(g_t303DistoMix * 32767.0f));
    } else {
        g_t303Engine.set_param(T3_SHAPE, SHP_MODE, SHPM_FOLD);
        g_t303Engine.set_param(T3_SHAPE, SHP_DRIVE, 0);
        g_t303Engine.set_param(T3_SHAPE, SHP_MIX, 0);
    }
}

void audioT303Wavefold(float depth) {
    if (!g_t303Role.ready) return;
    if (g_t303DistoOn) {
        g_t303Engine.set_param(T3_SHAPE, SHP_MODE, SHPM_TANH);
        g_t303Engine.set_param(T3_SHAPE, SHP_DRIVE, shaperDriveFromGain(g_t303DistoDrv));
        g_t303Engine.set_param(T3_SHAPE, SHP_MIX, (int32_t)(g_t303DistoMix * 32767.0f));
        return;
    }
    if (depth < 0.0f) depth = 0.0f; else if (depth > 1.0f) depth = 1.0f;
    g_t303Engine.set_param(T3_SHAPE, SHP_MODE, SHPM_FOLD);
    g_t303Engine.set_param(T3_SHAPE, SHP_DRIVE, shaperDriveFromGain(1.0f + depth * 6.0f));
    g_t303Engine.set_param(T3_SHAPE, SHP_MIX, (int32_t)(depth * kT303FoldMaxMix * 32767.0f));
}

// Genuine asymmetric distortion for TRI2/SAW2's own P2 mapping, not a relabeled symmetric
// fold. Was previously a pure alias of audioT303Wavefold() (SHPM_FOLD, symmetric sine-fold
// — identical for +v and -v) — reported directly: "le P2 qui change la forme d'onde dans
// 303S n'a pas l'air d'impacter le son correctement, ça change bel et bien la texture mais
// il y a qqch qui ne va pas", matching this function's own prior comment admitting "a true
// asymmetric fold is a DSP addition, not wired here". SHPM_DIODE (synth_modules.cpp) applies
// a different tanh curve to each polarity — a classic diode-clipper asymmetry, the vendored
// Shaper's only mode that actually treats +v/-v differently — giving TRI2/SAW2 a real
// asymmetric character distinct from the other waves' symmetric fold, instead of the exact
// same effect under a different name.
// DRIVE 1x..10x, same reasoning as audioT303Wavefold() above.
void audioT303WavefoldAsym(float depth) {
    if (!g_t303Role.ready) return;
    if (g_t303DistoOn) {
        g_t303Engine.set_param(T3_SHAPE, SHP_MODE, SHPM_TANH);
        g_t303Engine.set_param(T3_SHAPE, SHP_DRIVE, shaperDriveFromGain(g_t303DistoDrv));
        g_t303Engine.set_param(T3_SHAPE, SHP_MIX, (int32_t)(g_t303DistoMix * 32767.0f));
        return;
    }
    if (depth < 0.0f) depth = 0.0f; else if (depth > 1.0f) depth = 1.0f;
    g_t303Engine.set_param(T3_SHAPE, SHP_MODE, SHPM_DIODE);
    g_t303Engine.set_param(T3_SHAPE, SHP_DRIVE, shaperDriveFromGain(1.0f + depth * 9.0f));
    g_t303Engine.set_param(T3_SHAPE, SHP_MIX, (int32_t)(depth * 32767.0f));
}

void audioT303SetFilterType(uint8_t filterType) {
    if (!g_t303Role.ready) return;
    // AMY's own FILTER_LPF=1/FILTER_BPF=2/FILTER_HPF=3/FILTER_LPF24=4 (amy.h) — LPF24 is
    // the classic resonant-ladder 303 sound; the other three swap to a single-section SVF
    // of the matching mode instead of trying to approximate them on the ladder.
    if (filterType == 4) { g_t303Engine.set_param(T3_FILTER, FLT_ALGO, FLTA_LADDER); return; }
    g_t303Engine.set_param(T3_FILTER, FLT_ALGO, FLTA_SVF);
    g_t303Engine.set_param(T3_FILTER, FLT_MODE, filterType == 2 ? FLTM_BP : filterType == 3 ? FLTM_HP : FLTM_LP);
}

// ---- SW2: the 303's sub-octave layers (SWF / SQF / SNF waves) ----
// Two extra oscillators in the 303's own voice (T3_SUB1 = -12, T3_SUB2 = -24 semitones,
// buildT303Graph()), so they follow its notes, slides and bends by construction — the AMY
// version needed its own sub-channels and per-note calls (audioSW2NoteOn/Off, gone).
// Init picks their wave, SetBlend their levels, Deactivate silences them.
void audioSW2Init(float cutoff, float reso, float decay, uint8_t numVoices, uint8_t wave) {
    (void)cutoff; (void)reso; (void)decay; (void)numVoices;   // the voice's own filter/envelope/polyphony apply
    if (!g_t303Role.ready) return;
    const int32_t w = t303WaveFromAmy(wave);
    g_t303Engine.set_param(T3_SUB1, OSC_WAVE, w);
    g_t303Engine.set_param(T3_SUB2, OSC_WAVE, w);
    g_t303Engine.set_param(T3_SUB1, OSC_LEVEL, 0);   // silent until the blend
    g_t303Engine.set_param(T3_SUB2, OSC_LEVEL, 0);
}

void audioSW2Deactivate() {
    if (!g_t303Role.ready) return;
    g_t303Engine.set_param(T3_SUB1, OSC_LEVEL, 0);
    g_t303Engine.set_param(T3_SUB2, OSC_LEVEL, 0);
}

// P2 0 -> 0.5: f-1 fades in (a = P2 * 2); P2 0.5 -> 1: f-1 full, f-2 fades in. Each layer at
// most half the main oscillator's level, as in GrvEP's AMY version.
void audioSW2SetBlend(float p2) {
    if (!g_t303Role.ready) return;
    if (p2 < 0.0f) p2 = 0.0f; else if (p2 > 1.0f) p2 = 1.0f;
    const float a = (p2 < 0.5f) ? p2 * 2.0f : 1.0f;
    const float b = (p2 < 0.5f) ? 0.0f : (p2 - 0.5f) * 2.0f;
    g_t303Engine.set_param(T3_SUB1, OSC_LEVEL, (int32_t)(a * 0.5f * kUnity));
    g_t303Engine.set_param(T3_SUB2, OSC_LEVEL, (int32_t)(b * 0.5f * kUnity));
}

// The sub-octaves are part of the 303's voice: its own note on/off drives them.
// midiNote and decayMs both apply per hit via triggerPadTuned/kPadNeutralPitch/kPadDecay
// above.
void audioDrum2Hit(uint8_t padIdx, float vel, uint8_t midiNote, float decayMs) {
    int pad = padIdx < 8 ? padIdx : 0;
    triggerPadTuned(pad, vel, (int32_t)midiNote - (int32_t)kPadNeutralPitch[pad], decayMs);
}
// The pad's sound cut over fadeMs (MPC's charley: the hat closed at the key's release, 2026-12-18)
void audioDrum2Choke(uint8_t padIdx, uint8_t fadeMs) {
    if (!g_padsReady || padIdx >= 8) return;
    PadSeqEvent ev; ev.pad = padIdx; ev.level = fadeMs ? fadeMs : 1; ev.release = 2;
    padsSetBlob(&ev, sizeof(ev));
}

// pad is DRUMS2/3's own convention (config.h's DRUMS_BD/SD/LT/HT/RS/CP/CH/OH) — pad-blob
// slots 8-15 (kPadSetup), offset +8 from pad-blob slots 0-7's DRUM2 convention. kit
// (808/909) still picks the same samples either way, same simplification as before.
// Pitch and decay per hit, same as audioDrum2Hit above.
// The DRUM2 pads' layout before 2026-11-25 (0 KK1, 1 SN1, 2 ZAP, 3 CLP, 4 BNG, 5 OHH, 6 CHH, 7 SWP), which FM1's
// generated kits and OMNI's rhythm keep: each old pad on the engine's pad of the same sound (the clap and the tom on
// DRUMS2/3's pads 13 / 10), its note and decay converted so a hit sounds as it did (its old neutral pitch and decay map).
struct LegacyPad { uint8_t pad, neutral; float defMs, natMs; };
static const LegacyPad kLegacyPad[8] = {
    {0, 36, 400, 500}, {1, 70, 180, 300}, {4, 48, 300, 350}, {13, 85, 150, 200},
    {10, 55, 220, 400}, {3, 92, 350, 450}, {2, 88, 380, 100}, {5, 60, 450, 500},
};
uint8_t audioDrumLegacyNeutral(uint8_t oldPad) { return kLegacyPad[oldPad & 7].neutral; }
void audioDrumLegacyHit(uint8_t oldPad, float vel, uint8_t note, float decayMs) {
    const LegacyPad &L = kLegacyPad[oldPad & 7];
    const int p = L.pad;
    const float dec = decayMs <= 0.0f ? 0.0f
                    : decayMs * (L.natMs / L.defMs) * (kPadDecay[p].defaultMs / kPadDecay[p].naturalMs);
    triggerPadTuned(p, vel, (int32_t)note - (int32_t)L.neutral, dec);
}

void audioDrumSynthHit(uint8_t kit, uint8_t pad, float vel, uint8_t pitch, float decayMs) {
    (void)kit;
    int padBlobIdx = (pad < 8 ? pad : 0) + 8;
    triggerPadTuned(padBlobIdx, vel, (int32_t)pitch - (int32_t)kPadNeutralPitch[padBlobIdx], decayMs);
}

void audioDrumSynthAllOff(uint8_t kit) {
    (void)kit;
    if (g_padsReady) padsSetParam(PADS_STOP, 1);
}

// ch is config.h's MOD3_OSCA_CH(14)/MOD3_OSCB_CH(15) — only OSCA drives the single real
// oscillator now (see buildModularGraph's own comment on the single-oscillator trade-off);
// OSCB's calls are accepted but otherwise do nothing, rather than main.cpp needing its own
// ch==MOD3_OSCB_CH guards at every call site.

void audioModularOscInit(uint8_t ch, uint8_t tableIdx) {
    if (!g_modRole.ready || ch != MOD3_OSCA_CH) return;
    if (tableIdx >= OSCX_ENGINES) tableIdx = OSCX_ENGINES - 1;
    g_modEngine.set_param(MODN_OSC, OSCX_ENGINE, tableIdx);
}

// Same underlying param as audioModularOscInit — two names survive from the original
// AMY-era API (OscInit at mode-entry/preset-load, SetTable for a live mid-note table swap).
void audioModularSetTable(uint8_t ch, uint8_t tableIdx) {
    audioModularOscInit(ch, tableIdx);
}

void audioModularSetWtPos(uint8_t ch, float pos01) {
    if (!g_modRole.ready || ch != MOD3_OSCA_CH) return;
    if (pos01 < 0.0f) pos01 = 0.0f; else if (pos01 > 1.0f) pos01 = 1.0f;
    g_modEngine.set_param(MODN_OSC, OSCX_MORPH, (int32_t)(pos01 * 32767.0f));
}

void modRetunePitch() {
    if (!g_modRole.ready) return;
    g_modEngine.set_param(MODN_OSC, OSCX_PITCH, (int32_t)lroundf(g_modBendSemis * 256.0f));
}

// detuneSemisB is unused now (no osc B to detune) — kept in the signature since main.cpp's
// extensive existing call sites all pass it (osc B's detune amount from kAmbientPresets[]
// or a mode's own pot); removing the parameter would mean touching every call site for a
// value that's harmless to keep accepting and ignoring.
void audioModularNoteOn(uint8_t note, float vel, float detuneSemisB) {
    (void)detuneSemisB;
    if (!g_modRole.ready) return;
    int vel127 = (int)(vel * 127.0f);
    if (vel127 < 1) vel127 = 1; else if (vel127 > 127) vel127 = 127;
    g_modHeldNotes++;
    g_modEngine.note_on(note, vel127);
}

void audioModularNoteOff(uint8_t note) {
    if (!g_modRole.ready) return;
    g_modEngine.note_off(note);
    if (g_modHeldNotes > 0) g_modHeldNotes--;
    if (g_modHeldNotes == 0) g_modRole.activeUntilMs = millis() + (uint32_t)g_modEnvReleaseMs + 200;
}

void audioModularAllNotesOff() {
    if (!g_modRole.ready) return;
    g_modEngine.all_notes_off();
    g_modHeldNotes = 0;
    g_modRole.activeUntilMs = millis() + (uint32_t)g_modEnvReleaseMs + 200;
}

void audioModularSetFilter(float cutoffHz, float resonance) {
    if (!g_modRole.ready) return;
    g_modEngine.set_param(MODN_FILTER, FLT_CUTOFF, hzToPitchUnits(cutoffHz));
    float resoQ = (resonance - 1.0f) / 3.0f;
    if (resoQ < 0.0f) resoQ = 0.0f; else if (resoQ > 1.0f) resoQ = 1.0f;
    g_modEngine.set_param(MODN_FILTER, FLT_RES, (int32_t)(resoQ * 32767.0f));
}

void audioModularSetEnvelope(const EnvParams &env) {
    if (!g_modRole.ready) return;
    g_modEnvReleaseMs = (float)env.rel;
    g_modEngine.set_param(MODN_ENV, ENV_ATTACK, env.atk);
    g_modEngine.set_param(MODN_ENV, ENV_DECAY, env.dec);
    g_modEngine.set_param(MODN_ENV, ENV_SUSTAIN, (int32_t)(env.sus * 32767.0f));
    g_modEngine.set_param(MODN_ENV, ENV_RELEASE, env.rel);
}

void audioModularSetPitchBend(float ratio) {
    if (!g_modRole.ready) return;
    g_modBendSemis = (ratio > 0.0f) ? 12.0f * log2f(ratio) : 0.0f;
    modRetunePitch();
}


// =====================================================================================
// ==== SD streaming: sample keys (MODE_SAMPLE / SS2), the preview, MODE_DJ's deck ====
// =====================================================================================
// All of these play through the vendored engine's own streaming sampler — the same
// SampleBank + Pads engine as the drums (initPadsEngine()) — instead of GrvEP's AMY-era
// "decode the whole file into PSRAM" pipelines:
//   * a WAV/MP3 is converted once into the engine's .smp format (smp_import.h, cached on
//     the card); SampleBank::load() then keeps only a short RAM head of it, and the Pads
//     voices' Sampler streams the rest from the card through a ring of 4 KB blocks;
//   * ONE loader task (smpLoaderTask) runs the conversions and SampleBank::pump() — the
//     friend's own split (framework/boards/hwv1/card_task.cpp: all of the sampler's card
//     I/O on one task; the audio thread never waits on the card, a late block is an
//     underrun the Sampler fades over);
//   * every key, the preview and the deck are Pads pads (PadBlob), sharing its 8 voices
//     with the drums.
// What this changes in the facade's API (inherited from GrvEP): no "large key" path any
// more — every key streams through audioPlayKey()/audioPlayKeyRev(); MODE_DJ holds the whole track, not ~30 s chunks, so its single "chunk" is
// the whole track (touches both ends; the waveform covers all of it).

void grnService();   // GRANU's buffer (below)

namespace {

constexpr int kPadKeyBase  = 16;                                 // 0..15 are the drum pads (kPadSetup)
constexpr int kPadPreview  = kPadKeyBase + SAMPLE_KEY_TOTAL;    // 56 (keys 32-39: ALEA's)
constexpr int kPadDJA      = kPadPreview + 1;                    // 57: deck A
constexpr int kPadDJB      = kPadDJA + 1;                        // 58: deck B (2026-12-01: two decks; STONE / GRANU sound over it in their modes)
constexpr int kPadDJGrain  = kPadDJB + 1;                        // 59 (one grain pad since the second deck)
constexpr int kDJGrainPads = 1;
static_assert(kPadDJGrain + kDJGrainPads <= kPadCount, "not enough Pads pads");

// A key's head: a note starts at once whatever the card does. 90 ms = 2 blocks (+ 2 for the end, for reverse), 16 KB a
// key: 150 ms (24 KB) fitted 6 keys in the Pads heap's ~180 KB free; past what fits, a key streams from its start
// (SampleBank, GrvEP-fusion change) — one card read late (~20-40 ms) instead of not loading (2026-11-13).
constexpr int      kKeyHeadMs       = 90;
// ALEA's 8 pads (keys 32-39) keep their heads whatever the 32 sample keys took first: those leave this much of the Pads
// heap free (8 heads of 8 KB + one pick in flight). Before (2026-11-21), a folder on SAMPL's keys (or SAMPS, an FM1 kit)
// left ALEA none: each hit waited for a card read, two hits at once for two in a row ("si je joue 2 samples en même temps
// ça bug un peu"). The 32 keys keep ~9 heads fewer (the others stream from their start, one card read late).
constexpr uint32_t kAleaHeadSpare   = 72 * 1024;
// ALEA's pads (keys 32-39) held whole up to ~0.75 s (44.1 kHz mono): the sequencer hits them from memory, no card read
// (2026-11-22, the owner: "si je place plein de samples sur le séquenceur, ça commence à complètement bugger / lagger").
constexpr uint32_t kAleaWholeMax    = 64 * 1024;   // (the Pads heap: 8 voices' rings 384 KB + the cooked drums 192 KB)
constexpr int      kDJHeadMs        = 150;
constexpr uint32_t kUnloadGraceMs   = 300;    // a released sample stays loaded a moment (a re-pick of the same file is free,
                                              // and a push already queued for it can still start safely)
constexpr int32_t  kStopTail        = 220;    // 5 ms fade when a key / the deck stops
constexpr float    kScratchMaxSpeed = 6.0f;   // x real time. Upstream measured underruns at 8x with an 8-block ring (12 here)
constexpr uint32_t kLoaderBudgetMs  = 15;     // conversion steps per loader iteration before pumping the streams again
// every key a different file + preview, STONE, the 2 DJ decks, GRANU / SLICER's 5, MODE_GRAIN's (+ slack). +4 until 2026-12-27 (the owner: "par moment,
// je n'arrive plus du tout à charger le moindre sample"): the 32 keys filled by a kit / an automap, DRUMS's 8 sample drums, SLICER... filled the
// table and every later load got no source (SAMPL: "TROP DE FICHIERS"). 52 + the 10 cooked drums stay under SampleBank::kMaxSamples (64).
constexpr int      kMaxSources      = SAMPLE_KEY_TOTAL + 12;

enum SrcState : uint8_t { SRC_FREE, SRC_WAIT, SRC_CONVERT, SRC_LOAD, SRC_READY, SRC_FAILED };

// One file in use, shared by every key / the preview / the deck that uses the same path. path/refs/state changes
// go under g_srcMux; `slot` and the conversion are the loader task's; frames/rate/wave are set before READY.
struct SmpSource {
    char path[128] = {};
    char cache[40] = {};
    std::atomic<uint8_t> state{SRC_FREE};
    uint8_t err = KEY_ERR_NONE;
    bool normalize = false;
    bool needConv = false;                    // its cache was checked: it needs a conversion (waits for the running one)
    int16_t headMs = kKeyHeadMs;
    uint32_t spare = 0;                       // the Pads heap its heads leave free for later loads (kAleaHeadSpare)
    uint32_t wholeMax = 0;                    // held whole up to this size when it fits (kAleaWholeMax)
    int16_t slot = -1;
    uint8_t refs = 0;
    uint8_t tries = 0;                        // automatic retries after a card / memory failure (scanSources(), kSmpRetries)
    uint32_t failMs = 0;                      // when the loader first saw it FAILED (0: not yet)
    uint32_t releasedMs = 0;
    uint32_t frames = 0, rate = 0;
    std::atomic<uint32_t> readyGen{0};        // +1 each time it is ready (a REC take read again once closed: SLICER cuts it again)
    std::atomic<uint32_t> progress{0};        // frames converted so far (MODE_DJ's "Chargement..." readout)
    std::atomic<uint8_t> pct{0};              // the conversion's share done, 0..99 (SAMPL's "CHARGEMENT 42%", audioKeyLoadStage())
    uint8_t wave[SMP_WAVE_BINS] = {};
    uint8_t *blockPeaks = nullptr;            // one peak per kSmpBlockFrames (smpViewWave()'s zoom), PSRAM, or none
    uint32_t blockPeakCount = 0;
    // A DJ deck's cache made before the block peaks (no "PK"): the loader task reads them from its frames (djPeaksStep(), 2026-12-02:
    // MODE_DJ's scrolling view and tempo), djPkN of djPkTotal done so far
    uint8_t *djPk = nullptr;
    std::atomic<uint32_t> djPkN{0};
    uint32_t djPkTotal = 0;
    // The frames where its users start playing (STONE's window, GRANU / BREAK's slice edges): the loader task keeps the
    // blocks around them in memory (SampleBank::set_marks()), so a start far into the file does not wait for a card read
    // (a slice retriggered over and over started 20-40 ms late each time, the owner 2026-11-18: "des à-coups et des
    // pauses"). Written by the main side (smpSetMarks(), a sequence count odd while it writes), read by the loader.
    uint32_t markWant[kSmpMaxSlices] = {};
    uint8_t  nMarkWant = 0;
    std::atomic<uint32_t> markSeq{0};
    uint32_t markDone = 0;                    // the sequence the bank holds (loader task)
    uint32_t markChangedMs = 0;               // when the set last changed: applied once it stays 150 ms (a window moved by
                                              // the joystick would read the card at every step)
};

SmpSource   *g_src = nullptr;                  // kMaxSources, in PSRAM
SmpImporter *g_imp = nullptr;                  // one conversion at a time (PSRAM: it holds a 4 KB block)
std::atomic<int> g_convSrc{-1};                // the source being converted (written by the loader task only)
std::mutex   g_srcMux;
std::mutex   g_loaderMux;                      // held for each loader iteration: audioDJCloseFiles() waits on it
std::atomic<bool> g_abortConv{false};

// Users of the table, as index + 1 (0 = none) — main side.
uint8_t g_keySrc1[SAMPLE_KEY_TOTAL] = {};
uint8_t g_previewSrc1 = 0;
uint8_t g_djSrcs[2] = {0, 0};   // MODE_DJ's two decks' sources (g_djSrc1: the current deck's, below)
bool    g_previewPending = false;              // play the preview as soon as it is ready
float   g_previewVel = 1.0f;
float   g_sampleVolume = 1.0f;

// What each key pad's PadBlob last said, so a hit only re-sends it when it changed: the engine's command queue holds
// just ENGINE_CMD_RING=32 commands (see padsSetBlob()), and an SS2 step can hit many keys at once.
struct KeyBlobSent { int16_t slot = -1; int16_t gain = -1; uint8_t rev = 0; int32_t tune = 0, decay = 0, start = 0; };
KeyBlobSent g_keyBlob[SAMPLE_KEY_TOTAL];
static uint8_t g_keyBus[SAMPLE_KEY_TOTAL] = {};    // the Pads bus audioKeyWin() plays a key on: 0 dry, 3 the pitch shifter (MICRO)

SmpSource *src1(uint8_t s1) { return (s1 && g_src) ? &g_src[s1 - 1] : nullptr; }
bool srcReady(uint8_t s1) { SmpSource *s = src1(s1); return s && s->state.load() == SRC_READY; }
bool padSounding(int pad) { return (pads_playing() >> pad) & 1ull; }

void dropBlockPeaks(SmpSource &s) { free(s.blockPeaks); s.blockPeaks = nullptr; s.blockPeakCount = 0; free(s.djPk); s.djPk = nullptr; s.djPkN = 0; s.djPkTotal = 0; }

uint8_t smpAcquire(const char *path, bool normalize, int headMs, uint32_t spare = 0, uint32_t wholeMax = 0) {
    if (!g_src || !path || !path[0]) return 0;
    std::lock_guard<std::mutex> lk(g_srcMux);
    int freeIdx = -1;
    for (int i = 0; i < kMaxSources; i++) {
        SmpSource &s = g_src[i];
        const uint8_t st = s.state.load();
        if (st == SRC_FREE) { if (freeIdx < 0) freeIdx = i; continue; }
        if (strcmp(s.path, path) != 0) continue;
        if (st == SRC_FAILED) { s.err = KEY_ERR_NONE; s.failMs = 0; s.tries = 0; s.state = SRC_WAIT; }   // asked again: try again (card reinserted, file fixed)
        s.refs++;
        return (uint8_t)(i + 1);
    }
    if (freeIdx < 0) {
        static uint32_t said = 0;
        if (millis() - said > 2000) { said = millis(); Serial.printf("smp: no free source for %s (%d in use)\n", path, kMaxSources); }
        return 0;
    }
    SmpSource &s = g_src[freeIdx];
    snprintf(s.path, sizeof s.path, "%s", path);
    smpCachePath(path, s.cache, sizeof s.cache);
    s.err = KEY_ERR_NONE;
    s.normalize = normalize;
    s.headMs = (int16_t)headMs;
    s.spare = spare;
    s.wholeMax = wholeMax;
    s.needConv = false;
    s.slot = -1;
    s.refs = 1;
    s.tries = 0; s.failMs = 0;
    s.frames = s.rate = 0;
    s.progress = 0;
    memset(s.wave, 0, sizeof s.wave);
    dropBlockPeaks(s);
    s.markSeq.fetch_add(2); s.nMarkWant = 0; s.markDone = s.markSeq.load();   // no marks for a new file
    s.state = SRC_WAIT;
    return (uint8_t)(freeIdx + 1);
}

// The frames where a source's users start playing (see SmpSource::markWant): replaces the whole set (n 0: none).
void smpSetMarks(SmpSource &s, const int32_t *frames, int n) {
    if (n > kSmpMaxSlices) n = kSmpMaxSlices;
    bool same = n == s.nMarkWant;
    for (int i = 0; i < n && same; i++) same = s.markWant[i] == (uint32_t)(frames[i] > 0 ? frames[i] : 0);
    if (same) return;
    s.markSeq.fetch_add(1);                                               // odd: being written
    for (int i = 0; i < n; i++) s.markWant[i] = (uint32_t)(frames[i] > 0 ? frames[i] : 0);
    s.nMarkWant = (uint8_t)n;
    s.markChangedMs = millis();
    s.markSeq.fetch_add(1);
}

// Loader task: hands the changed mark sets to the bank (retried each pass while the bank defers one).
void syncMarks() {
    for (int i = 0; i < kMaxSources; i++) {
        SmpSource &s = g_src[i];
        if (s.state.load() != SRC_READY || s.slot < 0) continue;
        const uint32_t q = s.markSeq.load();
        if (q == s.markDone || (q & 1u) || millis() - s.markChangedMs < 150) continue;
        uint32_t fr[kSmpMaxSlices];
        const int n = s.nMarkWant;
        for (int k = 0; k < n; k++) fr[k] = s.markWant[k];
        if (s.markSeq.load() != q) continue;                              // changed while copied: next pass
        if (g_sampleBank.set_marks(s.slot, fr, n)) s.markDone = q;
    }
}

void smpRelease(uint8_t s1) {
    if (!s1 || !g_src) return;
    std::lock_guard<std::mutex> lk(g_srcMux);
    SmpSource &s = g_src[s1 - 1];
    if (s.refs && --s.refs == 0) s.releasedMs = millis();
}

// ---- loader task ----

uint64_t nowUs() {   // micros() wraps after ~71 min; SampleBank::pump() compares deadlines in 64 bits
    static uint32_t last = 0;
    static uint64_t hi = 0;
    const uint32_t m = micros();
    if (m < last) hi += 1ull << 32;
    last = m;
    return hi | m;
}

// smpCacheValid() for a source: also keeps the file's block peaks.
bool srcCacheValid(SmpSource &s) {
    uint8_t *pk = nullptr; uint32_t n = 0;
    const bool ok = smpCacheValid(s.path, s.cache, s.wave, &s.frames, &s.rate, &pk, &n);
    std::lock_guard<std::mutex> lk(g_srcMux);
    dropBlockPeaks(s);
    s.blockPeaks = pk; s.blockPeakCount = n;
    return ok;
}

volatile int g_testLoadFail = 0;   // tests: the next N bank loads fail (as an open refused with the internal RAM short)
void startBankLoad(SmpSource &s) {
    const int slot = g_testLoadFail > 0 ? (g_testLoadFail--, -1) : g_sampleBank.load(s.cache, s.headMs, s.spare, s.wholeMax);
    if (slot < 0) {                                                       // no free bank slot (or the file vanished)
        s.err = KEY_ERR_ALLOC; s.state = SRC_FAILED;
        Serial.printf("smp: %s: no bank slot (pads heap %u/%uKB used)\n", s.path,
                      (unsigned)(g_padsHeap.used() / 1024), (unsigned)(g_padsHeap.capacity() / 1024));
        return;
    }
    s.slot = (int16_t)slot;
    s.markDone = s.markSeq.load() - 2;                                    // a new bank slot: its marks again
    s.state = SRC_LOAD;
}

constexpr int kSmpRetries = 4;
constexpr uint32_t kSmpRetryMs = 1500;
static bool g_smpRetryClose = false;            // a retry asked: the streams' open files closed first (loader task)
std::atomic<uint32_t> g_smpRetries{0};          // automatic retries since boot (the runner's / bridge's smpretries)
// One pass over the table: finished head loads become READY, released sources are unloaded, and the next waiting
// file is claimed (its cache checked, else its conversion started). Returns the index claimed, or -1.
int scanSources() {
    std::lock_guard<std::mutex> lk(g_srcMux);
    const uint32_t now = millis();
    int next = -1;
    for (int i = 0; i < kMaxSources; i++) {
        if (i == g_convSrc) continue;
        SmpSource &s = g_src[i];
        const uint8_t st = s.state.load();
        if (st == SRC_FREE) continue;
        if (st == SRC_LOAD) {
            if (g_sampleBank.ready(s.slot)) {
                const SampleSlot *sl = g_sampleBank.slot(s.slot);
                s.frames = sl->h.frames;
                s.rate = sl->h.sample_rate;
                s.readyGen.fetch_add(1);
                s.state = SRC_READY;
            } else if (g_sampleBank.failed(s.slot)) {
                s.err = KEY_ERR_ALLOC;   // the header was checked before load(): a failure here is the heads not fitting the heap
                s.state = SRC_FAILED;
                Serial.printf("smp: %s: heads don't fit (pads heap %u/%uKB used, largest free %uKB)\n", s.path,
                              (unsigned)(g_padsHeap.used() / 1024), (unsigned)(g_padsHeap.capacity() / 1024),
                              (unsigned)(g_padsHeap.largest_free() / 1024));
            }
        }
        if (s.refs == 0) {
            if (now - s.releasedMs < kUnloadGraceMs) continue;
            if (s.slot >= 0 && !g_sampleBank.can_unload(s.slot)) continue;
            if (s.slot >= 0) g_sampleBank.unload(s.slot);
            s.slot = -1;
            dropBlockPeaks(s);
            s.state = SRC_FREE;
            continue;
        }
        // A load that failed on the card or the memory is tried again by itself (2026-12-27, the owner: "par moment, je n'arrive plus du
        // tout à charger le moindre sample"): only SAMPL asked its keys again; DRUMS's sample drums, SLICER, GRANU, DJ, SAMPS kept the
        // failure until the file was picked again. A failed open is often the card's file descriptors taken (SD_MAX_FILES: the streams
        // keep 8, a REC loop opens up to 10) or the internal RAM short for a moment: the streams' files are closed first (they reopen).
        if (s.state.load() == SRC_FAILED && s.refs && (s.err == KEY_ERR_IO || s.err == KEY_ERR_ALLOC) && s.tries < kSmpRetries) {
            if (!s.failMs) { s.failMs = now ? now : 1; continue; }
            if (now - s.failMs < kSmpRetryMs) continue;
            if (s.slot >= 0) {
                if (!g_sampleBank.can_unload(s.slot)) continue;
                g_sampleBank.unload(s.slot);
                s.slot = -1;
            }
            s.tries++; s.failMs = 0;
            Serial.printf("smp: %s failed (err %u): tried again (%u/%d)\n", s.path, (unsigned)s.err, (unsigned)s.tries, kSmpRetries);
            s.err = KEY_ERR_NONE; s.needConv = false;
            s.state = SRC_WAIT;
            g_smpRetryClose = true;
            g_smpRetries.fetch_add(1);
        }
        // A file being recorded (recWavBusy(), 2026-12-27): a source on it (loaded before the take started, or asked while it records)
        // waits for the take's end, then loads it again (the live .smp, or the whole take converted). Picked while it recorded, a REC take
        // was converted as far as the card held it (1.2 s of 4) and that source kept for good (smpAcquire() returns a READY one as it is).
        if (recWavBusy(s.path)) {
            if (st == SRC_READY || st == SRC_FAILED || st == SRC_LOAD) {
                if (s.slot >= 0 && !g_sampleBank.can_unload(s.slot)) continue;   // (a voice still on it, a head read in flight: next pass)
                if (s.slot >= 0) g_sampleBank.unload(s.slot);
                s.slot = -1;
                dropBlockPeaks(s);
                s.needConv = false; s.err = KEY_ERR_NONE; s.frames = 0; s.progress = 0; s.pct = 0;
                s.state = SRC_WAIT;
                Serial.printf("smp: %s is being recorded: loaded again once it is closed\n", s.path);
            }
            continue;
        }
        // One conversion at a time: while one runs, a file already known to need its own waits (needConv), the
        // others (already in the cache) are claimed and load meanwhile. Claiming a second conversion used to call
        // SmpImporter::begin(), which aborts the running one, and left that file stuck in SRC_CONVERT for good: a
        // folder of 32 keys converted one file at the end and loaded none of the others (board, 2026-11-13).
        if (st == SRC_WAIT && next < 0 && !(g_convSrc >= 0 && s.needConv)) {
            if (s.slot >= 0) {                                   // a failed load asked again: free its old slot first
                if (!g_sampleBank.can_unload(s.slot)) continue;
                g_sampleBank.unload(s.slot);
                s.slot = -1;
            }
            s.state = SRC_CONVERT;                               // claimed
            next = i;
        }
    }
    return next;
}

// One conversion step. Drops the conversion when its source was released or MODE_USB asked for quiet.
void convertStep() {
    SmpSource &s = g_src[g_convSrc];
    bool drop;
    { std::lock_guard<std::mutex> lk(g_srcMux); drop = s.refs == 0; }
    const bool quiet = g_abortConv.exchange(false), busy = recWavBusy(s.path);   // (busy: its WAV is being written again)
    if (drop || quiet || busy) {
        g_imp->abort();
        std::lock_guard<std::mutex> lk(g_srcMux);
        if (s.refs == 0) s.state = SRC_FREE;
        else if (busy && !quiet) { s.needConv = false; s.state = SRC_WAIT; }
        else { s.err = KEY_ERR_IO; s.state = SRC_FAILED; }
        g_convSrc = -1;
        return;
    }
    const SmpImporter::Result r = g_imp->step();
    s.rate = g_imp->rate();
    s.progress = g_imp->frames();
    s.pct = g_imp->percent();
    if (r == SmpImporter::RUNNING) return;
    if (r == SmpImporter::DONE && srcCacheValid(s)) startBankLoad(s);
    else { s.err = r == SmpImporter::FAILED ? g_imp->error() : KEY_ERR_IO; s.state = SRC_FAILED; }
    if (s.state.load() == SRC_FAILED) Serial.printf("smp: %s failed (err %u)\n", s.path, (unsigned)s.err);
    else Serial.printf("smp: converted %s (%u frames @ %u Hz)\n", s.path, (unsigned)s.frames, (unsigned)s.rate);
    g_convSrc = -1;
}

struct FineView;                                // the zoomed waveform (below, smpViewWave())
extern FineView *g_fine;
void fineViewStep();
void djPeaksStep();                            // MODE_DJ's decks without block peaks (below)
void slicerStep();                             // MODE_SLICER's transients (below)

// The streams' reads run above loop() (priority 3, core 0), the rest below it (2026-11-21): at 2, the loader only ran in
// loop()'s one-tick yields, ~1 card read a pass (~45 a second, the board's [SMP] line) while 3-4 voices need ~90: ALEA
// crackled ("ça grésille un peu quand je joue 3-4 samples en même temps", 15-39 underruns a second). The conversions
// (15 ms steps) and the zoomed views stay below loop(): the UI keeps the core while a file converts.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
constexpr UBaseType_t kLoaderPrioLow = 2, kLoaderPrioStream = 4;
#define LOADER_PRIO(p) vTaskPrioritySet(nullptr, (p))
#else
#define LOADER_PRIO(p) ((void)0)
#endif
// Card reads a pump at the raised priority when they run inline on the loader (the simulator; on the board they have their
// own task, SdFileStorage::startReader()): while a pad sounds one, at rest 3 (a folder on the 32 keys loads faster).
constexpr int kPumpReads = 3, kPumpReadsPlaying = 1;
static std::atomic<uint32_t> g_smpConvs{0};   // conversions started (a REC take has its .smp already: none; the runner's smpconvs)
void smpLoaderTask(void *) {
    for (;;) {
        bool converting;
        {
            std::lock_guard<std::mutex> lk(g_loaderMux);
            if (g_smpRetryClose) { g_smpRetryClose = false; g_sdStorage.closeAll(); }   // (a retry: free the card's file descriptors)
            // Up to 4 files claimed a pass (a folder put on the keys: the cached ones load at once, ~200 ms a file at one a pass)
            for (int claim = 0; claim < 4; claim++) {
            const int next = scanSources();
            if (next < 0) break;
            {
                SmpSource &s = g_src[next];
                if (srcCacheValid(s)) startBankLoad(s);
                else if (g_convSrc >= 0) { s.needConv = true; s.state = SRC_WAIT; }   // after the one converting now
                else if (g_imp->begin(s.path, s.cache, s.normalize)) { s.progress = 0; s.pct = 0; g_convSrc = next; g_smpConvs.fetch_add(1); }
                else { s.err = g_imp->error(); s.state = SRC_FAILED; Serial.printf("smp: %s unreadable (err %u)\n", s.path, (unsigned)s.err); }
            }
            }
            const uint32_t t0 = millis();
            while (g_convSrc >= 0 && millis() - t0 < kLoaderBudgetMs) convertStep();
            syncMarks();
            LOADER_PRIO(kLoaderPrioStream);
            g_sdStorage.setReadBudget(g_padsReady && pads_playing() ? kPumpReadsPlaying : kPumpReads);
            g_sampleBank.pump(nowUs());
            g_sdStorage.setReadBudget(-1);
            LOADER_PRIO(kLoaderPrioLow);
            if (g_fine) fineViewStep();
            djPeaksStep();
            slicerStep();
            grnService();   // GRANU's buffer
            converting = g_convSrc >= 0;
        }
        vTaskDelay(pdMS_TO_TICKS(converting ? 1 : 2));
    }
}

// ---- pads ----

q15 smpGain(float mul) {
    float g = g_masterVolume * kPadBaseLevel * g_sampleVolume * mul * g_busGain[MIX_SAMPLES];
    if (g > 1.0f) g = 1.0f; else if (g < 0.0f) g = 0.0f;
    return (q15)(g * 32767.0f);
}

void smpSendBlob(int pad, int16_t slot, uint8_t mode, int32_t start, int32_t end, int32_t tune, bool reverse,
                 q15 gain, uint8_t loop = 0, int32_t lstart = 0, int32_t xfade = 0, int32_t decay = 0) {
    PadBlob b;
    b.pad = (uint8_t)pad;
    b.bus = 0;
    b.mode = mode;
    b.loop = loop;
    b.lstart = lstart;
    b.xfade = xfade;
    b.slot = slot;
    b.start = start;
    b.end = end;
    b.tune = tune;
    b.tail = kStopTail;
    b.gain_l = b.gain_r = gain;
    b.reverse = reverse ? 1 : 0;
    b.decay = decay;
    padsSetBlob(&b, sizeof b);
}

void smpPadEvent(int pad, float vel, bool release) {
    PadSeqEvent ev;
    ev.pad = (uint8_t)pad;
    int level = (int)lroundf(vel * 15.0f);        // the pad sounds at (level + 1) / 16 of its gain
    ev.level = (uint8_t)(level < 0 ? 0 : (level > 15 ? 15 : level));
    ev.release = release ? 1 : 0;
    padsSetBlob(&ev, sizeof ev);
}

// Where a reversed key starts: the end of its sound, not of its file (the owner, 2026-11-19: "les altérations reverse
// ne s'entendent pas, peut-être parce que la fin du sample est silence"): the last block whose peak passes ~-40 dB
// (the block peaks of the cache, else the overview's bins); 0 = the file's end (no peaks, or loud to the end).
int32_t smpSoundEnd(const SmpSource &s) {
    const uint8_t *pk = s.blockPeaks ? s.blockPeaks : s.wave;
    const uint32_t n = s.blockPeaks ? s.blockPeakCount : SMP_WAVE_BINS;
    if (!n || !s.frames) return 0;
    uint32_t b = n;
    while (b > 0 && pk[b - 1] <= 2) b--;
    if (b == 0 || b == n) return 0;
    const uint64_t fr = s.blockPeaks ? (uint64_t)b * kSmpBlockFrames : (uint64_t)b * s.frames / n;
    return fr >= s.frames ? 0 : (int32_t)fr - 1;
}

// semis: the pitch (SAMPS's pads, 2026-11-19), decayMs > 0: an exponential decay (-60 dB then), gainMul: the pad's own gain
void smpPlayKey(uint8_t k, float vel, bool rev, float semis = 0.0f, float decayMs = 0.0f, float gainMul = 1.0f) {
    if (k >= SAMPLE_KEY_TOTAL || !g_padsReady) return;
    SmpSource *s = src1(g_keySrc1[k]);
    if (!s || s->state.load() != SRC_READY) return;
    const q15 gain = smpGain(gainMul);
    const int32_t tune = (int32_t)lroundf(fmaxf(-48.0f, fminf(48.0f, semis)) * 256.0f);
    const int32_t decay = decayMs > 0.0f ? (int32_t)(decayMs * kSampleRate / 1000.0f) : 0;
    // reversed: from the end of the sound (a start kept in memory: the source's mark, when nothing else marks it)
    const int32_t rstart = rev ? smpSoundEnd(*s) : 0;
    if (rstart > 0 && s->nMarkWant == 0) smpSetMarks(*s, &rstart, 1);
    KeyBlobSent &sent = g_keyBlob[k];
    if (sent.slot != s->slot || sent.gain != gain || sent.rev != (uint8_t)rev || sent.tune != tune || sent.decay != decay
        || sent.start != rstart) {
        smpSendBlob(kPadKeyBase + k, s->slot, PADM_GATE, rstart, 0, tune, rev, gain, 0, 0, 0, decay);
        sent.start = rstart;
        sent.slot = s->slot; sent.gain = gain; sent.rev = rev; sent.tune = tune; sent.decay = decay;
    }
    smpPadEvent(kPadKeyBase + k, vel, false);
}

void smpStopPad(int pad) { if (g_padsReady && padSounding(pad)) smpPadEvent(pad, 0.0f, true); }

void smpPlayPreview() {
    SmpSource *s = src1(g_previewSrc1);
    if (!g_padsReady || !s || s->state.load() != SRC_READY) return;
    smpSendBlob(kPadPreview, s->slot, PADM_GATE, 0, 0, 0, false, smpGain(1.0f));
    smpPadEvent(kPadPreview, g_previewVel, false);
}

// ---- MODE_DJ ----

struct DjDeck {
    bool loaded = false, playing = false, reverse = false, stuttering = false, scratching = false;
    bool scratchRev = false;
    float speed = 1.0f, grain = 0.0f;
    float gain = 1.0f, filt = 0.0f;   // 2026-12-01: its level (volume x crossfader) and its DJ filter (-1 low-pass .. 0 off .. +1 high-pass)
    int32_t scratchTune = 0;
    uint32_t frames = 0, rate = 0, pos = 0;
    uint32_t stutterPos = 0, stutterLen = 0;
    float stutLenSec = 0.0f, stutSmooth = 0.0f, stutRate = 1.0f;   // audioDJSetStutterParams()
    bool stutRev = false;
    uint32_t loadGen = 0, waveGen = 0, pushMs = 0, grainDueMs = 0;
    uint8_t grainNext = 0;
};
// Two decks (2026-12-01, the owner: "ce mode DJ comportera deux pistes, une piste A et B"): every audioDJ*() takes its deck (A by default)
// and works on g_djDeck[g_djCur] through these names (loop() is the only caller: the deck picked stays picked through the call).
DjDeck g_djDeck[2];
int g_djCur = 0;
#define g_dj (g_djDeck[g_djCur])
#define g_djSrc1 (g_djSrcs[g_djCur])
#define kPadDJ (g_djCur ? kPadDJB : kPadDJA)
struct DjSel { int prev; explicit DjSel(int d) : prev(g_djCur) { g_djCur = d & 1; } ~DjSel() { g_djCur = prev; } };

int32_t djTune(float speed) { return (int32_t)lroundf(12.0f * 256.0f * log2f(speed)); }   // pitch units (1/256 semitone)

// The deck's PadBlob for its current state. Re-sent while it plays, the Pads module applies its tune / direction to the
// sounding voice at once (Sampler::set_live()); the other fields are for the next push.
void djSendBlob() {
    SmpSource *s = src1(g_djSrc1);
    if (!s || s->state.load() != SRC_READY) return;
    PadBlob b;
    b.pad = (uint8_t)kPadDJ;
    b.mode = PADM_GATE;
    b.slot = s->slot;
    b.tail = kStopTail;
    b.gain_l = b.gain_r = smpGain(g_dj.gain);
    if (g_dj.stuttering) {
        b.start = (int32_t)g_dj.stutterPos; b.end = (int32_t)(g_dj.stutterPos + g_dj.stutterLen);
        b.tune = djTune(g_dj.speed * g_dj.stutRate); b.reverse = g_dj.stutRev ? 1 : 0;
        b.loop = 1; b.lstart = (int32_t)g_dj.stutterPos;
        b.xfade = (int32_t)(g_dj.stutSmooth * 0.5f * (float)g_dj.stutterLen);   // the Sampler caps it at half the loop
    } else {
        b.start = (int32_t)g_dj.pos; b.end = 0;
        b.tune = g_dj.scratching ? g_dj.scratchTune : djTune(g_dj.speed);
        b.reverse = (g_dj.scratching ? g_dj.scratchRev : g_dj.reverse) ? 1 : 0;
    }
    // the deck's DJ filter (2026-12-01): low-pass under 0 (18 kHz .. 150 Hz), high-pass over 0 (20 Hz .. 4 kHz), off near the centre
    const float f = g_dj.filt;
    if (f < -0.04f || f > 0.04f) {
        const float t = (fabsf(f) - 0.04f) / 0.96f;
        const float hz = f < 0.0f ? 18000.0f * powf(150.0f / 18000.0f, t) : 20.0f * powf(4000.0f / 20.0f, t);
        SvfCoefF c[2];
        setSvfCutoffRes(c, hz, 0.9f);
        b.filter = f < 0.0f ? 1 : 2;
        b.a1 = c[0].a1; b.a2 = c[0].a2; b.a3 = c[0].a3; b.k = c[0].k;
    }
    padsSetBlob(&b, sizeof b);
}

// (Re)starts the deck's pad from g_dj.pos (or the stutter window).
void djStart() {
    if (g_dj.frames < 2) return;
    if (!g_dj.stuttering) {
        if (g_dj.reverse && g_dj.pos == 0) g_dj.pos = g_dj.frames - 1;                 // backwards from the very start: from the end
        if (!g_dj.reverse && g_dj.pos >= g_dj.frames - 1) g_dj.pos = 0;
    }
    djSendBlob();
    smpPadEvent(kPadDJ, 1.0f, false);
    g_dj.pushMs = millis();
}

// The playhead: the Pads module publishes where each pad's sound is in its file once per block.
uint32_t djPos() {
    if (g_dj.playing && !g_dj.stuttering && millis() - g_dj.pushMs > 40) {               // the first blocks after a push may
        const int32_t p = pads_position(kPadDJ);                                          // still show the voice's old place
        if (p >= 0) g_dj.pos = (uint32_t)p < g_dj.frames ? (uint32_t)p : g_dj.frames - 1;
    }
    return g_dj.pos;
}

void djSpawnGrain() {
    const uint32_t now = millis();
    if ((int32_t)(now - g_dj.grainDueMs) < 0) return;
    const float gapMs = DJ_GRAIN_GAP_MS_MAX + (DJ_GRAIN_GAP_MS_MIN - DJ_GRAIN_GAP_MS_MAX) * g_dj.grain;
    g_dj.grainDueMs = now + (uint32_t)gapMs;
    SmpSource *s = src1(g_djSrc1);
    if (!s) return;
    const uint32_t len = (uint32_t)((uint64_t)g_dj.rate * (DJ_GRAIN_LEN_MS_MIN + random(DJ_GRAIN_LEN_MS_MAX - DJ_GRAIN_LEN_MS_MIN)) / 1000);
    if (len + 2 >= g_dj.frames) return;
    // Like GrvEP's grains (taken from the ring of recently played audio): somewhere in the last second before the playhead.
    int64_t start = (int64_t)djPos() - (int64_t)random((long)g_dj.rate);
    if (start < 0) start = 0;
    if (start + len >= g_dj.frames) start = g_dj.frames - len - 1;
    const float scatter = (random(2001) / 1000.0f - 1.0f) * DJ_GRAIN_PITCH_SCATTER;     // +- semitones
    const int pad = kPadDJGrain + g_dj.grainNext;
    g_dj.grainNext = (uint8_t)((g_dj.grainNext + 1) % kDJGrainPads);
    smpSendBlob(pad, s->slot, PADM_ONESHOT, (int32_t)start, (int32_t)(start + len),
                djTune(g_dj.speed) + (int32_t)lroundf(scatter * 256.0f), false, smpGain(0.7f));
    smpPadEvent(pad, 1.0f, false);
}

void djService() {
    SmpSource *s = src1(g_djSrc1);
    if (!g_dj.loaded) {
        if (s && s->state.load() == SRC_READY) {
            g_dj.loaded = true;
            g_dj.frames = s->frames;
            g_dj.rate = s->rate;
            g_dj.pos = 0;
            g_dj.loadGen++;
            g_dj.waveGen++;
        }
        return;
    }
    if (!g_dj.playing) return;
    if (g_dj.stuttering || padSounding(kPadDJ) || millis() - g_dj.pushMs < 500) {
        djPos();
        if (g_dj.grain > 0.01f && !g_dj.stuttering) djSpawnGrain();
        return;
    }
    // The pad stopped by itself: the end of the track (or start, backwards) — or a drum mode's PADS_STOP
    // (audioDrumSynthAllOff() stops every pad). At an end, rewind for the next Play; otherwise stay where it was.
    g_dj.playing = false;
    g_dj.scratching = false;
    const uint32_t margin = g_dj.rate / 2;
    if (g_dj.reverse ? g_dj.pos < margin : g_dj.pos + margin >= g_dj.frames) g_dj.pos = g_dj.reverse ? g_dj.frames - 1 : 0;
}

void smpServiceMain() {
    if (g_previewPending) {
        SmpSource *p = src1(g_previewSrc1);
        const uint8_t st = p ? p->state.load() : (uint8_t)SRC_FAILED;
        if (st == SRC_READY) { g_previewPending = false; smpPlayPreview(); }
        else if (st == SRC_FAILED || st == SRC_FREE) g_previewPending = false;
    }
    for (int d = 0; d < 2; d++) { DjSel sel_(d); djService(); }
}

SampleLoadState smpLoadInfo(uint8_t s1, float *decodedSec, uint8_t *err) {
    SmpSource *s = src1(s1);
    if (decodedSec) *decodedSec = 0.0f;
    if (err) *err = KEY_ERR_NONE;
    if (!s) return SAMPLE_NONE;
    switch (s->state.load()) {
        case SRC_READY:  return SAMPLE_READY;
        case SRC_FAILED: if (err) *err = s->err; return SAMPLE_FAILED;
        case SRC_FREE:   return SAMPLE_NONE;
        default:
            if (decodedSec && s->rate) *decodedSec = (float)s->progress.load() / (float)s->rate;
            return SAMPLE_LOADING;
    }
}

// [f0, f1] of a ready source in `bins` columns: the max of its block peaks over each column, or of its overview.
// ---- The zoomed waveform from the audio itself ----
// The block peaks hold one value per 4 KB block (2048 frames, ~45 ms): a view shorter than 128 of them (~5.5 s) had
// several columns per value, blocky ("ça devient grossier et pixelisé", the owner 2026-11-18). Such a view is asked
// here (main side), and the loader task reads its frames from the .smp, a few blocks a pass, folding them into one peak
// per column, off screen; the finished view replaces the block peaks' at once (the owner, 2026-11-18: "qu'on ne voie
// pas le défilement de l'augmentation de qualité": the columns used to appear from left to right). While the view
// moves, the block peaks; two finished buffers, the screen reading one while the loader fills the other.
constexpr int kFineCols = 128;                  // the screen's columns
constexpr int kFineBuf = 256;                   // the folded view's: the view and half of it on each side (a nudge, a
                                                // zoom in stay covered while the next one is read)
struct FineView {
    std::atomic<uint32_t> reqSeq{0};            // main side: odd while it writes the request
    uint8_t  s1 = 0; uint32_t a = 0, b = 0;     // the request: source, frames [a, b)
    uint32_t reqMs = 0;                         // when it was made: read once it stays kFineSettleMs
    std::atomic<uint32_t> pubSeq{0};            // the request the published buffer shows
    std::atomic<uint8_t>  pubIdx{0};            // which of shown[] the screen reads
    uint8_t  pubS1[2] = {};                     // each buffer's source and frames [pubA, pubB)
    uint32_t pubA[2] = {}, pubB[2] = {};
    uint8_t  shown[2][kFineBuf] = {};
    uint8_t  shownAvg[2][kFineBuf] = {};        // each column's mean level (2026-12-22: the body under the peak, smpViewWave()'s avg)
    // loader side
    uint8_t  col[kFineBuf] = {};               // being folded (never on screen)
    uint32_t sum[kFineBuf] = {};               // its |frames| summed (the mean level)
    uint8_t  colAvg[kFineBuf] = {};
    uint32_t viewSeq = 0, doneSeq = 0, ca = 0, cb = 0, nextBlk = 0, endBlk = 0;
    uint8_t  cs1 = 0;                           // the source being folded
    uint32_t binW = 1, fileEnd = 0;             // a column's frames; the file's end (cb may pass it)
    // the blocks to read, in order: first those the last finished view does not cover (the edge a nudged window
    // uncovers), then the rest; nEdge segments are the uncovered ones (published together with the old picture as
    // soon as they are read, then the whole view)
    uint32_t segA[3] = {}, segB[3] = {};
    int      nSeg = 0, segI = 0, nEdge = 0;
    bool     edgeShown = false;
    bool     published = true;
    char     path[40] = {};
    File     f;
    bool     open = false;
    int16_t  *buf = nullptr;                    // one block (PSRAM)
};
FineView *g_fine = nullptr;
// A view is read once it has stayed this long, one block a pass while a sample plays (the owner, 2026-11-18: "le son du
// mode stone lag à chaque changement de portions": a window turned under a held note asked a new view at every step, and
// its 60-130 card reads went before the note's own)
constexpr uint32_t kFineSettleMs = 150;
uint32_t g_fineMySeq = 0;                       // main side: the sequence of its last request

// The max of a finished view's columns over frames [c0, c1), or -1 when the view does not cover them.
int fineRemap(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0, uint32_t c1) {
    if (pb <= pa || c0 < pa || c1 > pb) return -1;
    const uint64_t pspan = pb - pa;
    int k0 = (int)((uint64_t)(c0 - pa) * kFineBuf / pspan), k1 = (int)(((uint64_t)(c1 - pa) * kFineBuf + pspan - 1) / pspan);
    if (k1 <= k0) k1 = k0 + 1;
    uint8_t m = 0;
    for (int k = k0; k < k1 && k < kFineBuf; k++) if (old[k] > m) m = old[k];
    return m;
}

// The same for the mean levels: their mean over [c0, c1)
int fineRemapAvg(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0, uint32_t c1) {
    if (pb <= pa || c0 < pa || c1 > pb) return -1;
    const uint64_t pspan = pb - pa;
    int k0 = (int)((uint64_t)(c0 - pa) * kFineBuf / pspan), k1 = (int)(((uint64_t)(c1 - pa) * kFineBuf + pspan - 1) / pspan);
    if (k1 <= k0) k1 = k0 + 1;
    uint32_t t = 0; int n = 0;
    for (int k = k0; k < k1 && k < kFineBuf; k++) { t += old[k]; n++; }
    return n ? (int)(t / n) : 0;
}
// The columns' mean levels from their sums (a column past the file's end: what it holds)
void fineAvgs(FineView &v) {
    for (int c = 0; c < kFineBuf; c++) {
        const uint32_t m = (uint32_t)((uint64_t)v.sum[c] * 22 / (10ull * (v.binW ? v.binW : 1))) >> 7;   // (mean |x| x 2.2: ~ a sine's peak)
        v.colAvg[c] = (uint8_t)(m > 255 ? 255 : m);
    }
}
void finePublish(FineView &v, const uint8_t *cols, const uint8_t *avgs) {
    const uint8_t idx = (uint8_t)(1u - v.pubIdx.load());
    memcpy(v.shown[idx], cols, kFineBuf);
    memcpy(v.shownAvg[idx], avgs, kFineBuf);
    v.pubS1[idx] = v.cs1; v.pubA[idx] = v.ca; v.pubB[idx] = v.cb;
    v.pubIdx.store(idx);
    v.pubSeq.store(v.viewSeq);
}

void fineViewStep() {
    FineView &v = *g_fine;
    const uint32_t q = v.reqSeq.load();
    if (q & 1u) return;
    if (q != v.doneSeq) {
        if (millis() - v.reqMs < kFineSettleMs) return;
        const uint8_t s1 = v.s1; uint32_t a = v.a, b = v.b;
        if (v.reqSeq.load() != q) return;
        {   // the margins: half the view on each side, the whole within 128 blocks (what a view may span)
            const uint32_t span = b > a ? b - a : 0, cap = (uint32_t)kFineCols * kSmpBlockFrames;
            uint32_t m = span / 2;
            if (span + 2 * m > cap) m = span < cap ? (cap - span) / 2 : 0;
            SmpSource *sm = src1(s1);
            const uint32_t fr = sm ? sm->frames : b;
            a = a > m ? a - m : 0;
            b = b + m < fr ? b + m : fr;
            // Its columns on a grid of the file (multiples of their width): two views of the same zoom fold the frames
            // they share into the same columns, so the swap from one to the next changes no pixel there
            const uint32_t w = (b - a + kFineBuf - 1) / kFineBuf > 0 ? (b - a + kFineBuf - 1) / kFineBuf : 1;
            a = a / w * w;
            b = a + w * kFineBuf;
            v.binW = w; v.fileEnd = fr;
        }
        v.doneSeq = q;
        SmpSource *s = src1(s1);
        if (!s || s->state.load() != SRC_READY || b <= a) { v.nextBlk = v.endBlk = 0; return; }
        if (!v.open || strcmp(v.path, s->cache) != 0) {
            if (v.open) v.f.close();
            snprintf(v.path, sizeof v.path, "%s", s->cache);
            v.f = SD.open(v.path, FILE_READ);
            v.open = (bool)v.f;
        }
        v.ca = a; v.cb = b; v.cs1 = s1;
        {   // the reading order (see segA): the uncovered edges first
            const uint32_t bEnd = b < v.fileEnd ? b : v.fileEnd;
            const uint32_t b0 = a / kSmpBlockFrames, b1 = bEnd > a ? (bEnd - 1) / kSmpBlockFrames + 1 : b0;
            const uint8_t pi = v.pubIdx.load();
            const uint32_t pa = v.pubS1[pi] == s1 ? v.pubA[pi] : 0, pb = v.pubS1[pi] == s1 ? v.pubB[pi] : 0;
            v.nSeg = v.segI = v.nEdge = 0; v.edgeShown = false;
            if (pb > pa && pa < b && pb > a && (pa > a || pb < b)) {
                const uint32_t ca0 = pa > a ? pa : a, cb0 = pb < b ? pb : b;      // the covered frames
                const uint32_t cbl0 = ca0 / kSmpBlockFrames, cbl1 = (cb0 - 1) / kSmpBlockFrames + 1;
                if (cbl0 > b0) { v.segA[v.nSeg] = b0; v.segB[v.nSeg++] = cbl0; }
                if (cbl1 < b1) { v.segA[v.nSeg] = cbl1; v.segB[v.nSeg++] = b1; }
                v.nEdge = v.nSeg;
                if (cbl1 > cbl0) { v.segA[v.nSeg] = cbl0; v.segB[v.nSeg++] = cbl1; }
            } else { v.segA[0] = b0; v.segB[0] = b1; v.nSeg = 1; }
            v.nextBlk = v.segA[0]; v.endBlk = v.segB[0];
        }
        memset(v.col, 0, sizeof v.col);
        memset(v.sum, 0, sizeof v.sum);
        v.viewSeq = q;
        v.published = !v.open;
        if (!v.open) v.nextBlk = v.endBlk;
    }
    const uint32_t t0 = micros(), budget = (g_padsReady && pads_playing()) ? 500 : 3000;
    while (v.nextBlk < v.endBlk && micros() - t0 < budget) {
        if (!v.f.seek((v.nextBlk + 1) * kSmpBlockBytes) || v.f.read((uint8_t *)v.buf, kSmpBlockBytes) != (int)kSmpBlockBytes) {
            v.nextBlk = v.endBlk; v.f.close(); v.open = false; v.published = true; return;   // (reopened at the next request)
        }
        const uint32_t f0 = v.nextBlk * kSmpBlockFrames;
        const uint32_t lo = f0 > v.ca ? f0 : v.ca, hi = f0 + kSmpBlockFrames < v.cb ? f0 + kSmpBlockFrames : v.cb;
        for (uint32_t fr = lo; fr < hi; fr++) {
            const int c = (int)((fr - v.ca) / v.binW);
            int x = v.buf[fr - f0]; if (x < 0) x = -x;
            const uint8_t m = (uint8_t)(x >> 7 > 255 ? 255 : x >> 7);
            if (m > v.col[c]) v.col[c] = m;
            v.sum[c] += (uint32_t)x;
        }
        v.nextBlk++;
        if (v.nextBlk >= v.endBlk && v.segI + 1 < v.nSeg) {               // the next segment
            v.segI++;
            if (v.segI == v.nEdge && !v.edgeShown && v.nEdge > 0) {        // the edges read: shown with the old picture
                const uint8_t pi = v.pubIdx.load();
                uint8_t merged[kFineBuf], mergedAvg[kFineBuf];
                const uint64_t span = v.cb - v.ca;
                fineAvgs(v);
                for (int c = 0; c < kFineBuf; c++) {
                    const uint32_t c0 = v.ca + (uint32_t)(span * c / kFineBuf), c1 = v.ca + (uint32_t)(span * (c + 1) / kFineBuf);
                    const int o = fineRemap(v.shown[pi], v.pubA[pi], v.pubB[pi], c0, c1);
                    merged[c] = o >= 0 ? (uint8_t)o : v.col[c];
                    const int oa = fineRemapAvg(v.shownAvg[pi], v.pubA[pi], v.pubB[pi], c0, c1);
                    mergedAvg[c] = o >= 0 && oa >= 0 ? (uint8_t)oa : v.colAvg[c];
                }
                finePublish(v, merged, mergedAvg);
                v.edgeShown = true;
            }
            v.nextBlk = v.segA[v.segI]; v.endBlk = v.segB[v.segI];
        }
    }
    if (!v.published && v.nextBlk >= v.endBlk && v.segI + 1 >= v.nSeg) {   // finished: shown at once
        fineAvgs(v);
        finePublish(v, v.col, v.colAvg);
        v.published = true;
    }
}

// MODE_DJ's decks whose cache has no block peaks (made before them): read them from its frames, only while no pad sounds (on the board,
// read during playback they took the streams' card time: 183 underruns in 20 s, 2026-12-02), then kept in a side file next to the
// cache ("<hash>.pk", read in one go at the next load). Loader task, one deck a pass, the first deck first.
void djPeaksStep() {
    static File f;
    static uint8_t fS1 = 0;
    static int16_t *buf = nullptr;
    for (int d = 0; d < 2; d++) {
        const uint8_t s1 = g_djSrcs[d];
        SmpSource *sm = src1(s1);
        if (!sm || sm->state.load() != SRC_READY || sm->blockPeaks || !sm->frames) continue;
        const uint32_t total = (sm->frames + kSmpBlockFrames - 1) / kSmpBlockFrames;
        char side[48];
        snprintf(side, sizeof side, "%s", sm->cache);
        char *dot = strrchr(side, '.');
        if (dot && (size_t)(dot - side) + 4 < sizeof side) strcpy(dot, ".pk"); else continue;
        if (!sm->djPk) {
            uint8_t *pk = (uint8_t *)smpBigAlloc(total);
            if (!pk) continue;
            uint32_t got = 0;
            File sf = SD.open(side, FILE_READ);                               // computed before
            if (sf) { if (sf.size() == total && sf.read(pk, total) == (int)total) got = total; sf.close(); }
            std::lock_guard<std::mutex> lk(g_srcMux);
            sm->djPk = pk; sm->djPkTotal = total; sm->djPkN = got;
            if (got) continue;
        }
        uint32_t i = sm->djPkN.load();
        if (i >= sm->djPkTotal) continue;
        if (g_padsReady && pads_playing()) return;                            // a deck (or anything) plays: the card is the streams'
        if (!buf && !(buf = (int16_t *)smpBigAlloc(kSmpBlockBytes))) return;
        if (!f || fS1 != s1) { if (f) f.close(); f = SD.open(sm->cache, FILE_READ); fS1 = s1; if (!f) return; }
        const uint32_t t0 = micros();
        while (i < sm->djPkTotal && micros() - t0 < 3000) {
            if (!f.seek((i + 1) * kSmpBlockBytes)) { f.close(); return; }
            const int got = f.read((uint8_t *)buf, kSmpBlockBytes);
            if (got <= 0) { sm->djPkTotal = i; break; }                       // (a short file: what was read)
            int m = 0;
            for (int k = 0; k < got / 2; k++) { int x = buf[k]; if (x < 0) x = -x; if (x > m) m = x; }
            sm->djPk[i++] = (uint8_t)(m >> 7 > 255 ? 255 : m >> 7);
        }
        sm->djPkN.store(i);
        if (i >= sm->djPkTotal && sm->djPkTotal == total) {                   // done: kept for the next load
            f.close();
            SdWriteGuard g_;
            File w = SD.open(side, FILE_WRITE);
            if (w) { w.write(sm->djPk, total); w.close(); }
        }
        return;
    }
}

// avg (2026-12-22, the owner on SLICER: "ça l'affiche comme un gros pâté"): each column's body level too, or null. A long view (the
// block peaks: each the loudest of 2048 frames, ~46 ms) gives the quietest of its block peaks (between the hits: the song's inner
// envelope); a zoomed view its frames' mean |x| x 2.2.
bool smpViewWave(uint8_t s1, float f0, float f1, uint8_t *out, int bins, uint8_t *avg = nullptr) {
    SmpSource *s = src1(s1);
    if (!out || !s || s->state.load() != SRC_READY) return false;
    f0 = f0 < 0.0f ? 0.0f : (f0 > 1.0f ? 1.0f : f0);
    f1 = f1 < f0 ? f0 : (f1 > 1.0f ? 1.0f : f1);
    uint32_t fa = (uint32_t)((double)f0 * s->frames), fb = (uint32_t)((double)f1 * s->frames);
    const bool fine = g_fine && bins == kFineCols && fb > fa + kFineCols && fb - fa < (uint32_t)kFineCols * kSmpBlockFrames;
    if (fine && (g_fine->s1 != s1 || g_fine->a != fa || g_fine->b != fb)) {
        g_fine->reqSeq.fetch_add(1);
        g_fine->s1 = s1; g_fine->a = fa; g_fine->b = fb; g_fine->reqMs = millis();
        g_fineMySeq = g_fine->reqSeq.fetch_add(1) + 1;
    }
    const uint8_t *src = s->blockPeaks ? s->blockPeaks : s->wave;
    const uint32_t n = s->blockPeaks ? s->blockPeakCount : SMP_WAVE_BINS;
    for (int b = 0; b < bins; b++) {
        uint32_t lo = (uint32_t)((f0 + (f1 - f0) * b / bins) * n);
        uint32_t hi = (uint32_t)((f0 + (f1 - f0) * (b + 1) / bins) * n);
        if (lo >= n) lo = n - 1;
        if (hi <= lo) hi = lo + 1;
        uint8_t m = 0;
        uint8_t mn = 255;
        const float cw = (f1 - f0) * (float)n / (float)bins;            // the column's width in peaks
        if (cw < 1.0f && n > 1) {                                       // narrower than a peak: between its neighbours,
            float p = (f0 + (f1 - f0) * (b + 0.5f) / bins) * (float)n - 0.5f;   // not a staircase (the zoom's fallback
            if (p < 0.0f) p = 0.0f;                                     // while its frames are read, smpViewWave())
            uint32_t i0 = (uint32_t)p;
            if (i0 >= n - 1) i0 = n - 2;
            const float t = p - (float)i0;
            m = (uint8_t)lroundf((float)src[i0] * (1.0f - t) + (float)src[i0 + 1] * (t > 1.0f ? 1.0f : t));
        } else {
            for (uint32_t i = lo; i < hi && i < n; i++) { if (src[i] > m) m = src[i]; if (src[i] < mn) mn = src[i]; }
        }
        out[b] = m;
        if (avg) avg[b] = mn < m ? mn : (uint8_t)(m * 6 / 10);   // (one block peak or less: 0.6 of it)
    }
    if (fine) {
        // The last folded view (wider than the screen's, kFineBuf) drawn on this one where it covers it: the current
        // view once folded, and while the next is read (a window nudged, a zoom) the picture keeps its detail instead of
        // falling back to the block peaks
        const uint8_t i = g_fine->pubIdx.load();
        if (g_fine->pubS1[i] == s1) {
            const uint64_t span = fb - fa;
            for (int c = 0; c < bins; c++) {
                const uint32_t c0 = fa + (uint32_t)(span * c / bins), c1 = fa + (uint32_t)(span * (c + 1) / bins);
                const int o = fineRemap(g_fine->shown[i], g_fine->pubA[i], g_fine->pubB[i], c0, c1);
                if (o >= 0) out[c] = (uint8_t)o;
                if (o >= 0 && avg) { const int oa = fineRemapAvg(g_fine->shownAvg[i], g_fine->pubA[i], g_fine->pubB[i], c0, c1); if (oa >= 0) avg[c] = (uint8_t)oa; }
            }
        }
    }
    return true;
}

bool smpLoaderBusy() { return g_convSrc >= 0; }
}  // namespace

// ==================== GRANU: a granular sampler on one buffer in memory (2026-12-08) ====================
// The owner: "je veux repenser le mode GRANU : manipulation d'un seul sample, le tout sur une même page, un vrai sampler granulaire, tu
// peux t'inspirer du EVIL PET" (Endorphin.es's granular box: design only). One buffer of mono 16-bit frames in the Pads heap (the
// PSRAM has no room left; the Pads heap neither: its voices' rings take ~614 of its 768 KB): from the shared arena (~480 KB free
// with RACK's default rack), what it gives past kGrnArenaKeep (RACK's reloads), up to kGrnMaxSec: ~3 s at 44.1 kHz, ~6 s in LONG
// (the frames averaged by pairs: 22.05 kHz), filled from a card's file
// (its .smp cache, read by the loader task) or from the input (audioInputBlock(): once from the start, or LIVE: a ring always
// recording, the grains reading behind the write head, with an overdub feedback: Evil Pet as an effect). Grains: kGrnGrains at most,
// each a window (attack / decay split by SHAPE over a sin^2 table) read at its pitch with linear interpolation, panned (SPREAD);
// spawned by 7 voices (6 keys and the drone, each its envelope) at DENSITY a second (randomised intervals: a regular train is a comb),
// from POSITION + the scan (SPEED: 0 = frozen) + SPRAY, DETUNE cents at random, a share reversed. SAMPLES bus. All in floats: the S3's
// single-precision FPU; no division or libm call a sample.
static constexpr int   kGrnGrains = 24, kGrnVoices = 7;   // (voice 6: the drone)
static constexpr float kGrnMaxSec = 20.0f;
static constexpr uint32_t kGrnArenaKeep = 64 * 1024;      // the arena left to the parts (nothing reloads a graph while GRANU is open; freed at its exit)
struct GrnParams {
    float pos = 0.25f, sizeMs = 90.0f, dens = 24.0f, pitch = 0.0f, spray = 0.05f, spread = 0.3f, detune = 0.0f, shape = 0.0f;
    float rev = 0.0f, speed = 0.0f, level = 0.8f, fb = 0.5f, attackMs = 30.0f, releaseMs = 600.0f, bend = 0.0f, scrub = 0.0f;
};
static GrnParams g_grnP;                                    // the UI's copy, published through a sequence lock
static std::atomic<uint32_t> g_grnPSeq{0};
static int16_t* g_grnBuf = nullptr;                         // the buffer (Pads heap; loader task alloc / free)
static uint32_t g_grnCap = 0;
static std::atomic<uint32_t> g_grnLen{0}, g_grnW{0};       // the frames that hold sound, the write head (recording)
static std::atomic<uint32_t> g_grnRate{44100};
static std::atomic<uint8_t>  g_grnRec{0};                   // 0 off, 1 once from the start, 2 LIVE (a ring)
static std::atomic<bool>     g_grnLong{false};              // LONG: the frames averaged by pairs (half the rate, twice the time)
static int32_t g_grnHalf = 0; static bool g_grnHalfHave = false;   // (the input's pair in progress)
static std::atomic<bool>     g_grnWant{false};              // GRANU open: the buffer wanted (false: the render stops reading, then it is freed)
static std::atomic<bool>     g_grnReadOk{false};            // the render may read it (set by the loader once allocated)
static std::atomic<bool>     g_grnReading{false};           // the render is reading it (the loader frees only when not)
static std::atomic<uint8_t>  g_grnState{0};                 // 0 none, 1 empty, 2 loading, 3 ready, 4 failed, 5 no memory
static std::atomic<int8_t>   g_grnNote[kGrnVoices];          // a voice's note (semitones + 64), -1 released
static std::atomic<uint32_t> g_grnLoadFrames{0}, g_grnFileFrames{0};
static char     g_grnPath[128];
static std::atomic<bool> g_grnLoadReq{false};
static bool     g_grnFit = false;                          // the load's part whole in the buffer (SLICER, 2026-12-11): its frames averaged by g_grnDiv
static constexpr uint32_t kGrnDivMax = 16;                 // (at most: 2.8 kHz; past it the part's end is cut)
static std::atomic<uint32_t> g_grnDiv{1};                  // the file's frames a buffer frame (1; 2 LONG; more: a part fitted)
static float    g_grnFrom = 0.0f, g_grnTo = 1.0f;          // the part of the file read (SLICER's window, 2026-12-10; GRANU: all of it)
static std::atomic<float> g_grnVPos[kGrnVoices];             // a voice's own position (0..1 of the buffer; < 0: POSITION's) (SLICER's keys)
static std::atomic<uint32_t> g_grnGrainsMax{0};             // the most grains at once (the tests)
static std::atomic<uint32_t> g_grnSpawned{0};
static std::atomic<uint16_t> g_grnVis[kGrnGrains];           // where each grain reads (x 65535 of the buffer) | 0xFFFF none (the screen)
static std::atomic<uint8_t>  g_grnVisA[kGrnGrains];
struct GrnGrain { float pos, inc, age, len, ia, ib, a, gl, gr; uint8_t v; bool on; };
struct GrnVoice { float env = 0.0f, semis = 0.0f, timer = 0.0f; bool gate = false; };
// The drone voice's places (2026-12-22, the owner on SLICER > GRANU: "le mode maintien on [...] additionne plutôt que de répartir les
// portions sélectionnées"): up to 16 parts of the buffer [a, b) (fractions); set, each grain of voice 6 starts at random in one of
// them (picked by their widths): one cloud spread over the parts. None: POSITION / the scan as before. A sequence lock (the UI writes).
static std::atomic<uint32_t> g_grnRSeq{0};
static float g_grnRA[16], g_grnRB[16];
static int   g_grnRN = 0;
// SLICER's focus (2026-12-26, the owner: "que la totalité du sample se joue, et que appuyer sur les touches permette de sélectionner
// momentanément une portion sur laquelle se concentrer"): the share of the drone's grains taken in its parts (the rest from the
// playhead: a crossfade grain by grain, SLICER's FONDU), how they are placed (0 NUAGE anywhere in them, 1 BOUCLE a playhead of their
// own looping them at SPEED, 2 FIGE at their start; SPRAY around it, a share of the parts), and a jump of the playhead (SAUT, SYNC).
static std::atomic<float>   g_grnFocusMix{1.0f};
static std::atomic<uint8_t> g_grnFocusMode{0};
static std::atomic<float>   g_grnScanReq{-1.0f};
static float g_grnLScan = 0.0f;                               // BOUCLE's playhead (fractions of the buffer, along the parts)
static GrnGrain g_grn[kGrnGrains];
static GrnVoice g_grnVo[kGrnVoices];
static float    g_grnScan = 0.0f;
static uint32_t g_grnRnd = 0x2545F491u;
static float    g_grnSin2[258];
static inline float grnRand() { g_grnRnd ^= g_grnRnd << 13; g_grnRnd ^= g_grnRnd >> 17; g_grnRnd ^= g_grnRnd << 5; return (float)(g_grnRnd >> 8) * (1.0f / 16777216.0f); }   // 0..1
static void grnTables() {
    if (g_grnSin2[256] > 0.5f) return;
    for (int i = 0; i <= 257; i++) { const float s = sinf(1.5707963f * (float)(i > 256 ? 256 : i) / 256.0f); g_grnSin2[i] = s * s; }
}
// the audio task: the input's block into the buffer (REC), before the render
void grnRecBlock(const int16_t* in, int n) {
    const uint8_t rec = g_grnRec.load(std::memory_order_relaxed);
    if (!rec || !g_grnReadOk.load(std::memory_order_acquire) || !g_grnBuf || !g_grnCap) return;
    uint32_t w = g_grnW.load(std::memory_order_relaxed);
    static int16_t half[128];
    const bool lg = g_grnLong.load(std::memory_order_relaxed);
    if (lg) {                                               // LONG: a frame for two (their mean)
        int m = 0;
        for (int i = 0; i < n; i++) {
            if (!g_grnHalfHave) { g_grnHalf = in[i]; g_grnHalfHave = true; }
            else { half[m++] = (int16_t)((g_grnHalf + in[i]) >> 1); g_grnHalfHave = false; }
        }
        in = half; n = m;
    }
    if (rec == 1) {                                         // once: from the start, until the buffer is full
        for (int i = 0; i < n && w < g_grnCap; i++) g_grnBuf[w++] = in[i];
        g_grnLen.store(w, std::memory_order_release);
        if (w >= g_grnCap) g_grnRec.store(0, std::memory_order_relaxed);
    } else {                                                // LIVE: the ring, the old sound kept x feedback (overdub)
        const int32_t fb = (int32_t)(g_grnP.fb * 32767.0f);
        for (int i = 0; i < n; i++) {
            int32_t s = in[i] + ((g_grnBuf[w] * fb) >> 15);
            g_grnBuf[w] = (int16_t)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
            if (++w >= g_grnCap) w = 0;
        }
        g_grnLen.store(g_grnCap, std::memory_order_release);
    }
    g_grnW.store(w, std::memory_order_relaxed);
    g_grnRate.store((uint32_t)kSampleRate / (lg ? 2u : 1u), std::memory_order_relaxed);
    g_grnDiv.store(lg ? 2u : 1u, std::memory_order_relaxed);
}
// the audio task (or audio2): the grains, false when silent
bool grnRender(q15* L, q15* R, int n) {
    if (!g_grnWant.load(std::memory_order_relaxed) || !g_grnReadOk.load(std::memory_order_acquire)) {
        for (auto& g : g_grn) g.on = false;
        for (int i = 0; i < kGrnGrains; i++) g_grnVis[i].store(0xFFFF, std::memory_order_relaxed);
        return false;
    }
    g_grnReading.store(true, std::memory_order_release);
    if (!g_grnReadOk.load(std::memory_order_acquire)) { g_grnReading.store(false, std::memory_order_release); return false; }
    GrnParams p;
    for (int t = 0; t < 4; t++) {                           // the UI's settings (a sequence lock: retried while written)
        const uint32_t s0 = g_grnPSeq.load(std::memory_order_acquire);
        if (s0 & 1u) continue;
        p = g_grnP;
        if (g_grnPSeq.load(std::memory_order_acquire) == s0) break;
    }
    const uint32_t len = g_grnLen.load(std::memory_order_acquire);
    const uint8_t rec = g_grnRec.load(std::memory_order_relaxed);
    const float ratio = (float)g_grnRate.load(std::memory_order_relaxed) / (float)kSampleRate;
    const float blkMs = 1000.0f * (float)n / (float)kSampleRate;
    bool any = false;
    // the voices: their envelopes (a block at a time), a grain train each
    const float glen = fmaxf(16.0f, p.sizeMs * 0.001f * (float)kSampleRate);
    const float interval = (float)kSampleRate / fmaxf(0.5f, p.dens);
    const float overlap = fmaxf(1.0f, p.dens * p.sizeMs * 0.001f);
    const float norm = 1.0f / sqrtf(overlap);
    const float a = 0.5f - 0.47f * p.shape;                 // SHAPE: the window's attack share (0.5 a Hann .. 0.03 a hit)
    static float s_ra[16], s_rb[16]; static int s_rn = 0;   // the drone's parts (g_grnRA..), copied when not being written
    {
        const uint32_t q0 = g_grnRSeq.load(std::memory_order_acquire);
        if (!(q0 & 1u)) {
            float ra[16], rb[16]; const int rn = g_grnRN < 16 ? g_grnRN : 16;
            for (int i = 0; i < rn; i++) { ra[i] = g_grnRA[i]; rb[i] = g_grnRB[i]; }
            if (g_grnRSeq.load(std::memory_order_acquire) == q0) {
                bool same = rn == s_rn;   // (new parts: BOUCLE's playhead from their start)
                for (int i = 0; same && i < rn; i++) same = ra[i] == s_ra[i] && rb[i] == s_rb[i];
                if (!same) g_grnLScan = 0.0f;
                memcpy(s_ra, ra, sizeof(float) * rn); memcpy(s_rb, rb, sizeof(float) * rn); s_rn = rn;
            }
        }
    }
    float rTot = 0.0f;
    for (int i = 0; i < s_rn; i++) rTot += fmaxf(0.0f, s_rb[i] - s_ra[i]);
    const float fMix = g_grnFocusMix.load(std::memory_order_relaxed);
    const uint8_t fMode = g_grnFocusMode.load(std::memory_order_relaxed);
    {
        const float rq = g_grnScanReq.exchange(-1.0f, std::memory_order_relaxed);
        if (rq >= 0.0f && len >= 256) g_grnScan = fminf(rq, 0.999f) * (float)len;
    }
    for (int v = 0; v < kGrnVoices; v++) {
        GrnVoice& vo = g_grnVo[v];
        const int8_t nt = g_grnNote[v].load(std::memory_order_relaxed);
        if (nt >= 0) { if (!vo.gate) vo.timer = 0.0f; vo.gate = true; vo.semis = (float)(nt - 64); }
        else vo.gate = false;
        const float vpos = g_grnVPos[v].load(std::memory_order_relaxed);
        if (vo.gate) vo.env = fminf(1.0f, vo.env + blkMs / fmaxf(1.0f, p.attackMs));
        else vo.env = fmaxf(0.0f, vo.env - blkMs / fmaxf(1.0f, p.releaseMs));
        if (vo.env <= 0.0f || len < 256) continue;
        any = true;
        vo.timer -= (float)n;
        int guard = 0;
        while (vo.timer <= 0.0f && guard++ < 8) {           // spawn: a free grain (none: skipped)
            vo.timer += interval * (0.5f + grnRand());
            int k = 0; while (k < kGrnGrains && g_grn[k].on) k++;
            if (k == kGrnGrains) break;
            GrnGrain& g = g_grn[k];
            const bool back = grnRand() < p.rev;
            const float semis = p.pitch + vo.semis + p.bend + p.detune * 0.01f * (grnRand() * 2.0f - 1.0f);
            const float inc = ratio * exp2f(semis * (1.0f / 12.0f)) * (back ? -1.0f : 1.0f);
            const float span = glen * fabsf(inc) + 4.0f;
            float st;
            if (rec == 2) {                                 // LIVE: behind the write head, POSITION the delay
                const float w = (float)g_grnW.load(std::memory_order_relaxed);
                st = w - span - fminf(1.0f, p.pos + p.spray * grnRand()) * ((float)len - 3.0f * span);   // (never across the head)
                if (back) st += span - 4.0f;
            } else if (v == kGrnVoices - 1 && s_rn > 0 && rTot > 0.0f && (fMix >= 1.0f || grnRand() < fMix)) {   // the drone over its parts
                float u;                                    // (NUAGE: anywhere, by width; BOUCLE: around its playhead; FIGE: from their start)
                if (fMode == 0) u = grnRand() * rTot;
                else {
                    const float sp = p.spray * (grnRand() * 2.0f - 1.0f) * 0.5f * rTot;
                    u = fMode == 2 ? fabsf(sp) : g_grnLScan + sp;
                    while (u < 0.0f) u += rTot;
                    while (u >= rTot) u -= rTot;
                }
                int r = 0;
                while (r < s_rn - 1 && u > fmaxf(0.0f, s_rb[r] - s_ra[r])) { u -= fmaxf(0.0f, s_rb[r] - s_ra[r]); r++; }
                st = fminf(fmaxf((s_ra[r] + fminf(u, fmaxf(0.0f, s_rb[r] - s_ra[r]))) * (float)len, 0.0f), (float)len - 1.0f);
            } else {                                        // the place (POSITION / the key's, the scan: looping), then SPRAY around it
                st = ((vpos >= 0.0f ? vpos : p.pos) + p.scrub) * (float)len + g_grnScan;
                while (st < 0.0f) st += (float)len;
                while (st >= (float)len) st -= (float)len;
                // (kept within the sample: around its start, the spray wrapped to its end, another sound: SLICER's first key, 2026-12-11)
                st = fminf(fmaxf(st + p.spray * (grnRand() * 2.0f - 1.0f) * 0.5f * (float)len, 0.0f), (float)len - 1.0f);
            }
            while (st < 0.0f) st += (float)len;
            while (st >= (float)len) st -= (float)len;
            if (rec != 2) {                                 // a sample: the grain within its frames (its end and start do not join: a click)
                const float room = (float)len - 2.0f;
                if (span >= room) st = back ? room : 0.0f;
                else if (back) st = fmaxf(st, span);
                else st = fminf(st, room - span);
            }
            const float pan = 0.5f + p.spread * (grnRand() - 0.5f);
            g.pos = st; g.inc = inc; g.age = 0.0f; g.len = glen; g.a = a;
            g.ia = 256.0f / (a * glen); g.ib = 256.0f / ((1.0f - a) * glen);
            const float amp = vo.env * norm * p.level;
            g.gl = amp * sqrtf(1.0f - pan); g.gr = amp * sqrtf(pan);
            g.v = (uint8_t)v; g.on = true;
            g_grnSpawned.fetch_add(1, std::memory_order_relaxed);
        }
    }
    if (len >= 256 && fMode == 1 && rTot > 0.0f) {         // BOUCLE's playhead (frozen speed: real time)
        g_grnLScan += (p.speed != 0.0f ? p.speed : 1.0f) * ratio * (float)n / (float)len;
        while (g_grnLScan >= rTot) g_grnLScan -= rTot;
        while (g_grnLScan < 0.0f) g_grnLScan += rTot;
    }
    // the scan (SPEED x real time through the buffer; 0 = frozen)
    if (len >= 256 && rec != 2) {
        g_grnScan += p.speed * ratio * (float)n;
        const float fl = (float)len;
        while (g_grnScan >= fl) g_grnScan -= fl;
        while (g_grnScan < 0.0f) g_grnScan += fl;
    }
    if (n > kBlock) n = kBlock;
    static float accL[kBlock], accR[kBlock];
    for (int i = 0; i < n; i++) { accL[i] = 0.0f; accR[i] = 0.0f; }
    uint32_t live = 0;
    const float fl = (float)len;
    for (int k = 0; k < kGrnGrains; k++) {
        GrnGrain& g = g_grn[k];
        if (!g.on) { g_grnVis[k].store(0xFFFF, std::memory_order_relaxed); continue; }
        if (len < 256) { g.on = false; continue; }
        live++;
        any = true;
        const float env = g_grnVo[g.v].env;               // (the voice's release fades its grains too)
        const float gl = g.gl * (env > 0.0f ? 1.0f : 0.0f), gr = g.gr * (env > 0.0f ? 1.0f : 0.0f);
        const float edge = g.a * g.len;
        float pos = g.pos, age = g.age;
        for (int i = 0; i < n; i++) {
            if (age >= g.len) { g.on = false; break; }
            const float x = age < edge ? age * g.ia : (g.len - age) * g.ib;   // 0..256 on each side
            const int xi = (int)x;
            const float w = g_grnSin2[xi > 256 ? 256 : xi];
            int i0 = (int)pos;
            const float fr = pos - (float)i0;
            if (i0 >= (int)len) i0 -= (int)len; else if (i0 < 0) i0 += (int)len;
            int i1 = i0 + 1; if (i1 >= (int)len) i1 = 0;
            const float s = ((float)g_grnBuf[i0] + fr * (float)(g_grnBuf[i1] - g_grnBuf[i0])) * w;
            accL[i] += s * gl; accR[i] += s * gr;
            pos += g.inc; age += 1.0f;
            if (pos >= fl) pos -= fl; else if (pos < 0.0f) pos += fl;
        }
        g.pos = pos; g.age = age;
        g_grnVis[k].store(g.on ? (uint16_t)(pos / fl * 65534.0f) : 0xFFFF, std::memory_order_relaxed);
        g_grnVisA[k].store((uint8_t)fminf(255.0f, 255.0f * (g.gl + g.gr) * 2.0f), std::memory_order_relaxed);
    }
    g_grnReading.store(false, std::memory_order_release);
    if (live > g_grnGrainsMax.load(std::memory_order_relaxed)) g_grnGrainsMax.store(live, std::memory_order_relaxed);
    if (!any) return false;
    const float out = g_masterVolume * kPadBaseLevel * g_sampleVolume;
    for (int i = 0; i < n; i++) {
        int32_t l = (int32_t)(accL[i] * out), r = (int32_t)(accR[i] * out);
        L[i] = (q15)(l > 32767 ? 32767 : l < -32768 ? -32768 : l);
        R[i] = (q15)(r > 32767 ? 32767 : r < -32768 ? -32768 : r);
    }
    return true;
}
// the loader task: the buffer taken / given back, a file's .smp read into it
void grnService() {
    static uint8_t src = 0;
    static File f;
    static uint32_t frames = 0;
    if (!g_grnWant.load(std::memory_order_acquire)) {
        if (g_grnBuf) {                                     // given back once the render no longer reads it
            g_grnReadOk.store(false, std::memory_order_release);
            if (g_grnReading.load(std::memory_order_acquire)) return;
            if (f) f.close();
            if (src) { smpRelease(src); src = 0; }
            { std::unique_lock<ArenaLock> al(g_arenaMtx); g_arena.free(g_grnBuf); }
            g_grnBuf = nullptr; g_grnCap = 0;
            g_grnLen.store(0); g_grnW.store(0); g_grnRec.store(0);
            g_grnState.store(0);
        }
        return;
    }
    if (!g_grnBuf) {                                        // taken: what the arena gives past the parts' share
        size_t bytes;
        {
            std::unique_lock<ArenaLock> al(g_arenaMtx);
            const size_t fr = g_arena.largest_free();
            bytes = fr > kGrnArenaKeep + 32768 ? fr - kGrnArenaKeep : 0;
            const size_t mx = (size_t)(kGrnMaxSec * (float)kMaxSampleRate) * 2;
            if (bytes > mx) bytes = mx;
            bytes &= ~(size_t)3;
            g_grnBuf = bytes >= 44100 ? (int16_t*)g_arena.alloc(bytes) : nullptr;
        }
        if (!g_grnBuf) { g_grnState.store(5); g_grnWant.store(false); Serial.printf("[GRANU] no memory (arena largest free %u)\n", (unsigned)g_arena.largest_free()); return; }
        g_grnCap = (uint32_t)(bytes / 2);
        memset(g_grnBuf, 0, bytes);
        g_grnLen.store(0); g_grnW.store(0);
        g_grnState.store(1);
        g_grnReadOk.store(true, std::memory_order_release);
        Serial.printf("[GRANU] buffer %u KB (%.1f s at 44.1 kHz), arena largest free %u KB\n", (unsigned)(bytes / 1024), g_grnCap / 44100.0f, (unsigned)(g_arena.largest_free() / 1024));
    }
    if (g_grnLoadReq.exchange(false)) {                     // a file asked: its .smp made (the loader converts it), then read
        if (f) f.close();
        if (src) { smpRelease(src); src = 0; }
        g_grnRec.store(0);
        src = smpAcquire(g_grnPath, true, kKeyHeadMs);
        frames = 0;
        g_grnLoadFrames.store(0); g_grnFileFrames.store(0);
        g_grnState.store(src ? 2 : 4);
    }
    if (g_grnState.load() != 2 || !src) return;
    SmpSource* s = src1(src);
    if (!s) { g_grnState.store(4); return; }
    const uint8_t st = s->state.load();
    if (st == SRC_FAILED) { smpRelease(src); src = 0; g_grnState.store(4); return; }
    if (st != SRC_READY) return;
    if (!f) {
        f = SD.open(s->cache, FILE_READ);
        uint8_t hdr[64];
        if (!f || f.read(hdr, sizeof hdr) != (int)sizeof hdr) { if (f) f.close(); smpRelease(src); src = 0; g_grnState.store(4); return; }
        frames = s->frames;
        g_grnFileFrames.store(frames);
        const uint32_t from = (uint32_t)(g_grnFrom * (float)frames), to = (uint32_t)(g_grnTo * (float)frames);
        const uint32_t b0 = from / kSmpBlockFrames;          // (from the block holding the part's start; to its end)
        frames = to > b0 * kSmpBlockFrames + 256 ? to - b0 * kSmpBlockFrames : (uint32_t)s->frames - b0 * kSmpBlockFrames;
        uint32_t div = g_grnLong.load() ? 2u : 1u;
        if (g_grnFit && g_grnCap) { const uint32_t need = (frames + g_grnCap - 1) / g_grnCap; if (need > div) div = need > kGrnDivMax ? kGrnDivMax : need; }
        g_grnDiv.store(div);
        g_grnRate.store((s->rate ? s->rate : 44100) / div);
        g_grnReadOk.store(false, std::memory_order_release);   // (the render stops while the buffer changes)
        while (g_grnReading.load(std::memory_order_acquire)) vTaskDelay(1);
        g_grnLen.store(0);
        f.seek(kSmpBlockBytes * (1 + (uint32_t)(g_grnFrom * (float)s->frames) / kSmpBlockFrames));
        g_grnReadOk.store(true, std::memory_order_release);
    }
    const uint32_t div = g_grnDiv.load();
    const uint32_t fit = g_grnCap * div;                    // (source frames)
    const uint32_t want = frames < fit ? frames : fit;
    uint32_t got = g_grnLoadFrames.load();
    static int32_t acc = 0;                                 // (div > 1: the sum of the buffer frame in progress)
    if (!got) acc = 0;
    for (int b = 0; b < 4 && got < want; b++) {             // 4 blocks a pass (the streams keep their reads)
        uint32_t n = want - got < kSmpBlockFrames ? want - got : kSmpBlockFrames;
        if (div == 1) {                                     // straight into the buffer
            const int r = f.read((uint8_t*)(g_grnBuf + got), n * 2);
            if (r <= 0) { got = want; break; }
            got += (uint32_t)r / 2;
            continue;
        }
        bool end = false;
        for (uint32_t k = 0; k < n; k += 256) {             // LONG / fitted: by 256 frames (on the stack), averaged by div
            int16_t tmp[256];
            const uint32_t m = n - k < 256 ? n - k : 256;
            const int r = f.read((uint8_t*)tmp, m * 2);
            if (r <= 0) { end = true; break; }
            const uint32_t q = (uint32_t)r / 2;
            for (uint32_t i = 0; i < q; i++) {
                acc += tmp[i];
                const uint32_t g = got + i;
                if (g % div == div - 1) { g_grnBuf[g / div] = (int16_t)(acc / (int32_t)div); acc = 0; }
            }
            got += q;
        }
        if (end) { got = want; break; }
    }
    g_grnLoadFrames.store(got);
    g_grnLen.store(got / div, std::memory_order_release);
    if (got >= want) {
        f.close(); smpRelease(src); src = 0;
        g_grnState.store(3);
        Serial.printf("[GRANU] %s: %u frames in memory (of %u, 1/%u)\n", g_grnPath, (unsigned)got, (unsigned)frames, (unsigned)div);
    }
}
// ---- the UI's side ----
void audioGrainOpen(bool on) {
    if (on) audioFrzGiveBack();   // (its buffer: what the arena has)
    if (on) { grnTables(); for (auto& n : g_grnNote) n.store(-1); for (auto& q : g_grnVPos) q.store(-1.0f); g_grnFocusMix.store(1.0f); g_grnFocusMode.store(0); }
    else { for (auto& n : g_grnNote) n.store(-1); g_grnRec.store(0); }
    g_grnWant.store(on, std::memory_order_release);
    if (!on) g_grnLoadReq.store(false);
}
void audioGrainLong(bool on) { g_grnLong.store(on); }
bool audioGrainIsLong() { return g_grnLong.load(); }
void audioGrainLoad(const char* path, float from, float to, bool fit) {
    g_grnFit = fit;
    snprintf(g_grnPath, sizeof g_grnPath, "%s", path);
    g_grnFrom = from < 0.0f ? 0.0f : from > 0.99f ? 0.99f : from; g_grnTo = to <= g_grnFrom ? 1.0f : to > 1.0f ? 1.0f : to;
    g_grnLoadReq.store(true, std::memory_order_release);
}
float audioGrainFrom() {   // the buffer's start, fraction of the file (the part's start rounded down to its block)
    const uint32_t ff = g_grnFileFrames.load();
    return ff ? (float)((uint32_t)(g_grnFrom * (float)ff) / kSmpBlockFrames * kSmpBlockFrames) / (float)ff : 0.0f;
}
void audioGrainDroneParts(const float* a, const float* b, int n) {
    if (n < 0) n = 0; if (n > 16) n = 16;
    g_grnRSeq.fetch_add(1, std::memory_order_acq_rel);
    for (int i = 0; i < n; i++) { g_grnRA[i] = a[i] < 0.0f ? 0.0f : a[i] > 1.0f ? 1.0f : a[i]; g_grnRB[i] = b[i] < g_grnRA[i] ? g_grnRA[i] : b[i] > 1.0f ? 1.0f : b[i]; }
    g_grnRN = n;
    g_grnRSeq.fetch_add(1, std::memory_order_acq_rel);
}
void audioGrainFocus(float mix, uint8_t mode) {
    g_grnFocusMix.store(mix < 0.0f ? 0.0f : mix > 1.0f ? 1.0f : mix, std::memory_order_relaxed);
    g_grnFocusMode.store(mode, std::memory_order_relaxed);
}
void audioGrainScanTo(float frac) { g_grnScanReq.store(frac < 0.0f ? 0.0f : frac, std::memory_order_relaxed); }
void audioGrainNotePos(int voice, int semis, float pos) {
    if (voice < 0 || voice >= kGrnVoices) return;
    g_grnVPos[voice].store(pos, std::memory_order_relaxed);
    audioGrainNote(voice, semis);
}
void audioGrainParams(float pos, float sizeMs, float dens, float pitch, float spray, float spread, float detune, float shape, float rev,
                      float speed, float level, float fb, float attackMs, float releaseMs, float bend, float scrub) {
    g_grnPSeq.fetch_add(1, std::memory_order_acq_rel);
    g_grnP = GrnParams{pos, sizeMs, dens, pitch, spray, spread, detune, shape, rev, speed, level, fb, attackMs, releaseMs, bend, scrub};
    g_grnPSeq.fetch_add(1, std::memory_order_acq_rel);
}
void audioGrainNote(int voice, int semis) { if (voice >= 0 && voice < kGrnVoices) g_grnNote[voice].store(semis < -64 ? (int8_t)-1 : (int8_t)(semis + 64 > 127 ? 127 : semis + 64)); }
void audioGrainRec(uint8_t mode) {                          // 0 stop, 1 once from the start, 2 LIVE
    if (mode == 1) { g_grnW.store(0); g_grnLen.store(0); g_grnScan = 0.0f; }
    if (mode == 2 && g_grnRec.load() != 2) { g_grnW.store(0); }
    g_grnRec.store(mode, std::memory_order_release);
}
uint8_t  audioGrainRecMode() { return g_grnRec.load(); }
uint8_t  audioGrainState() { return g_grnState.load(); }
uint32_t audioGrainLen() { return g_grnLen.load(); }
uint32_t audioGrainCap() { return g_grnCap; }
uint32_t audioGrainRate() { return g_grnRate.load(); }
uint32_t audioGrainDiv() { return g_grnDiv.load(); }
uint32_t audioGrainWrite() { return g_grnW.load(); }
float    audioGrainScan() { const uint32_t l = g_grnLen.load(); return l ? g_grnScan / (float)l : 0.0f; }
float    audioGrainLoadFrac() { const uint32_t f = g_grnFileFrames.load(); return f ? (float)g_grnLoadFrames.load() / (float)f : 0.0f; }
uint32_t audioGrainSpawned() { return g_grnSpawned.load(); }
uint32_t audioGrainMaxGrains(bool reset) { const uint32_t m = g_grnGrainsMax.load(); if (reset) g_grnGrainsMax.store(0); return m; }
int audioGrainVis(uint16_t* pos, uint8_t* amp, int max) {   // the sounding grains' places (x 65534) and levels: the screen's dots
    int n = 0;
    for (int k = 0; k < kGrnGrains && n < max; k++) { const uint16_t p = g_grnVis[k].load(std::memory_order_relaxed); if (p != 0xFFFF) { pos[n] = p; amp[n] = g_grnVisA[k].load(std::memory_order_relaxed); n++; } }
    return n;
}
// the buffer's waveform: 128 columns' peaks of [0, len) (0..255), from the frames (a stride of them: cheap)
void audioGrainWave(uint8_t* out, int cols) {
    const uint32_t len = g_grnLen.load(std::memory_order_acquire);
    if (!g_grnBuf || !g_grnReadOk.load() || len < (uint32_t)cols) { memset(out, 0, (size_t)cols); return; }
    for (int c = 0; c < cols; c++) {
        const uint32_t a = (uint32_t)((uint64_t)len * c / cols), b = (uint32_t)((uint64_t)len * (c + 1) / cols);
        const uint32_t step = (b - a) / 48 + 1;
        int pk = 0;
        for (uint32_t i = a; i < b; i += step) { const int s = g_grnBuf[i]; const int x = s < 0 ? -s : s; if (x > pk) pk = x; }
        out[c] = (uint8_t)(pk >> 7);
    }
}
// the buffer to a WAV (SAUVER): copies 4 KB at a time into `dst` (loop() writes them): returns the frames copied, 0 at the end
uint32_t audioGrainCopy(uint32_t from, int16_t* dst, uint32_t n) {
    const uint32_t len = g_grnLen.load();
    if (!g_grnBuf || from >= len) return 0;
    if (n > len - from) n = len - from;
    memcpy(dst, g_grnBuf + from, n * 2);
    return n;
}
// The sampler's underruns so far (the test runner's "underruns").
uint32_t audioSmpUnderruns() { return g_sampleBank.stats.underruns.load(std::memory_order_relaxed); }
uint32_t audioSmpConversions() { return g_smpConvs.load(std::memory_order_relaxed); }
uint32_t audioSmpRetries() { return g_smpRetries.load(std::memory_order_relaxed); }
void audioSmpReadCost(uint32_t *n, uint32_t *us, uint32_t *maxUs, bool resetMax) {   // the stream reads' count and time since boot
    *n = g_sdStorage.totN.load(); *us = g_sdStorage.totUs.load(); *maxUs = g_sdStorage.totMaxUs.load();
    if (resetMax) g_sdStorage.totMaxUs.store(0);
}
uint32_t audioSmpReads() { return g_sampleBank.stats.block_reads.load(std::memory_order_relaxed); }   // the streams' card reads
// The test runner's "keyheads": how many of the keys [from, from + n) have their start in memory (a hit starts at once).
uint32_t audioPadsHeapFree() { return (uint32_t)g_padsHeap.largest_free(); }   // the test runners' "padsfree"
// The keys whose sample is held whole (resident: never read from the card while it plays). The test runners' "aleawhole".
int audioKeysWhole(uint8_t from, uint8_t n) {
    int c = 0;
    std::lock_guard<std::mutex> lk(g_srcMux);
    for (uint8_t k = from; k < from + n && k < SAMPLE_KEY_TOTAL; k++) {
        const SmpSource *s = src1(g_keySrc1[k]);
        const SampleSlot *sl = (s && s->state.load() == SRC_READY) ? g_sampleBank.slot(s->slot) : nullptr;
        if (sl && sl->resident) c++;
    }
    return c;
}
int audioKeysWithHeads(uint8_t from, uint8_t n) {
    int c = 0;
    std::lock_guard<std::mutex> lk(g_srcMux);
    for (uint8_t k = from; k < from + n && k < SAMPLE_KEY_TOTAL; k++) {
        const SmpSource *s = src1(g_keySrc1[k]);
        const SampleSlot *sl = (s && s->state.load() == SRC_READY) ? g_sampleBank.slot(s->slot) : nullptr;
        if (sl && sl->n_heads > 0) c++;
    }
    return c;
}
namespace {

bool smpAnyLoadPending() {
    if (!g_src) return false;
    for (int i = 0; i < kMaxSources; i++) {
        const uint8_t st = g_src[i].state.load();
        if (g_src[i].refs && (st == SRC_WAIT || st == SRC_CONVERT || st == SRC_LOAD)) return true;
    }
    return false;
}

void smpCloseFiles() {
    std::lock_guard<std::mutex> lk(g_loaderMux);   // not in the middle of a loader iteration
    g_sdStorage.closeAll();
}

// Forward-declared near g_masterVolume: audioSetVolume()/audioSetSampleVolume() changed the pads' gain. The key pads
// get it at their next hit (re-sending all 32 blobs at once would overflow the engine's 32-command queue); the deck,
// which keeps playing, gets it now.
static void smpRefreshGains() {
    for (KeyBlobSent &k : g_keyBlob) k.gain = -1;
    if (g_dj.playing && g_padsReady) djSendBlob();
}

}  // namespace

// ---- MODE_STONE: one SD sample played across the keyboard ----
// Rebuilt on the engine's streaming sampler (was an empty stub since the migration): the
// sample loads like a key's (smpAcquire: converted once to .smp, streamed from the card),
// and each held note is one of STONE_VOICES dedicated Pads pads, tuned to the note.
// Behaviour kept from GrvEP's AMY version: round-robin voices (oldest stolen), note 69 plays
// the file at its own pitch, a [start,end] window, an optional loop over that window, a
// 40 ms release fade.
namespace {
// 58..63: over the DJ deck's 2 grain pads, which sound only in MODE_DJ (switchMode() stops them), as STONE / GRANU only
// in theirs (2026-11-21: the 64 pads were all taken once ALEA's 8 keys came; GRANU went from 12 grain pads to 6, next to
// the Pads engine's 8 voices)
constexpr int     kPadStone      = kPadDJB;   // (58..63: only in STONE / GRANU, whose entry stops them)
#define kStoneRelease ((int32_t)(0.040f * (float)kSampleRate))   // (the run-time rate)
static_assert(kPadStone + STONE_VOICES <= kPadCount, "not enough Pads pads for STONE");
struct StoneBlobSent {
    int16_t slot = -1; int32_t start = -1, end = -1, tune = 0, gain = -1; uint8_t loop = 0xFF;
    bool operator==(const StoneBlobSent &o) const {
        return slot == o.slot && start == o.start && end == o.end && tune == o.tune && gain == o.gain && loop == o.loop;
    }
};
uint8_t       g_stoneSrc1 = 0;
uint8_t       g_stoneNote[STONE_VOICES];
uint8_t       g_stoneRR = 0;
bool          g_stoneLoop = false;
float         g_stoneStart = 0.0f, g_stoneEnd = 1.0f;
StoneBlobSent g_stoneBlob[STONE_VOICES];

// The window in frames, as a voice plays it.
void stoneWindowFrames(const SmpSource &s, int32_t &st, int32_t &en) {
    const int32_t frames = (int32_t)s.frames;
    st = (int32_t)(g_stoneStart * (float)frames); en = (int32_t)(g_stoneEnd * (float)frames);
    if (st > frames - 2) st = frames - 2;
    if (st < 0) st = 0;
    if (en < st + 2) en = st + 2;
    if (en > frames) en = frames;
}

// A loop recorded by REC (BOUCLEnnn.wav, its tracks BOUCLEnnn_DRUMS.wav...; src/project.inc)
bool smpIsLoopTake(const char *path) {
    const char *b = strrchr(path, '/');
    return !strncmp(b ? b + 1 : path, "BOUCLE", 6);
}
// The loop crossfade of a window loop [st, en) played forward (rev: backwards), in the source's frames: 10 ms, at most a quarter of the
// loop. Its fade-in material comes from outside the loop (Pre) when the file has it there, else from the loop's own edge (Post).
// Without it the wrap jumped from the window's end to its start: a click every turn (STONE's LOOP, GRANU's LOP, the owner 2026-11-18).
void smpLoopXfade(const SmpSource &s, int32_t st, int32_t en, bool rev, PadBlob &b) {
    int32_t lo = st < en ? st : en, hi = st < en ? en : st;
    // REC's loop looped whole (2027-01-02, the owner: "si on le loop, on entend le changement"): its end runs into its start in the file
    // (project.inc's seam), and the Post fade below started the loop 10 ms in: every turn 10 ms short, out of time.
    if (smpIsLoopTake(s.path) && lo == 0 && hi >= (int32_t)s.frames - 1) return;
    int32_t x = (int32_t)(s.rate ? s.rate : 48000) / 100;
    if (x > (hi - lo) / 4) x = (hi - lo) / 4;
    if (x < 1) return;
    b.xfade = x;
    b.xpost = rev ? (hi + x > (int32_t)s.frames ? 1 : 0) : (lo < x ? 1 : 0);
}

// Sends voice v's blob (start/end/loop/tune/gain) when it changed; `live`: the voice sounds, the Pads module applies the
// window to it at once (PadBlob.live_window) instead of at the next push.
void stoneSendBlob(int v, const SmpSource &s, uint8_t note, bool live) {
    int32_t st, en;
    stoneWindowFrames(s, st, en);
    StoneBlobSent want;
    want.slot = s.slot; want.start = st; want.end = en; want.tune = ((int32_t)note - 69) * 256;
    want.gain = smpGain(1.0f); want.loop = g_stoneLoop ? 1 : 0;
    StoneBlobSent &sent = g_stoneBlob[v];
    if (sent == want) return;   // re-send only on change: the command queue is 32 deep
    PadBlob b;
    b.pad = (uint8_t)(kPadStone + v);
    b.mode = PADM_GATE;
    b.slot = s.slot;
    b.start = st; b.end = en;
    b.loop = want.loop; b.lstart = st;
    b.soft = st == 0 && smpIsLoopTake(s.path) ? 1 : 0;
    if (b.loop) smpLoopXfade(s, st, en, false, b);
    b.tune = want.tune;
    b.tail = kStoneRelease;
    b.gain_l = b.gain_r = (q15)want.gain;
    b.live_window = live ? 1 : 0;
    padsSetBlob(&b, sizeof b);
    sent = want;
}

void stoneReleaseVoice(int v) {
    g_stoneNote[v] = 0xFF;
    if (g_padsReady && padSounding(kPadStone + v)) smpPadEvent(kPadStone + v, 0.0f, true);
}
}  // namespace

void audioStoneInit() {
    memset(g_stoneNote, 0xFF, sizeof g_stoneNote);
    g_stoneRR = 0;
    for (StoneBlobSent &b : g_stoneBlob) b = StoneBlobSent{};
}

void audioLoadStone(const char* path) {
    const uint8_t n = smpAcquire(path, true, kKeyHeadMs);   // before the release: the same file keeps its slot
    audioStoneAllNotesOff();
    smpRelease(g_stoneSrc1);
    g_stoneSrc1 = n;
    for (StoneBlobSent &b : g_stoneBlob) b = StoneBlobSent{};
}

bool audioIsStoneReady() { return srcReady(g_stoneSrc1); }
SampleLoadState audioStoneLoadInfo(float* decodedSec, uint8_t* err) { return smpLoadInfo(g_stoneSrc1, decodedSec, err); }
bool audioStoneViewWave(float f0, float f1, uint8_t* out128) { return smpViewWave(g_stoneSrc1, f0, f1, out128, 128, nullptr); }
uint32_t audioStoneLengthMs() {
    SmpSource *s = src1(g_stoneSrc1);
    return (s && s->state.load() == SRC_READY && s->rate) ? (uint32_t)((uint64_t)s->frames * 1000u / s->rate) : 0;
}

void audioStoneNoteOn(uint8_t note, float velocity) {
    SmpSource *s = src1(g_stoneSrc1);
    if (!g_padsReady || !s || s->state.load() != SRC_READY) return;
    int v = -1;
    for (int i = 0; i < STONE_VOICES; i++) if (g_stoneNote[i] == 0xFF && !padSounding(kPadStone + i)) { v = i; break; }
    if (v < 0) for (int i = 0; i < STONE_VOICES; i++) if (g_stoneNote[i] == 0xFF) { v = i; break; }   // a releasing one
    if (v < 0) { v = g_stoneRR; g_stoneRR = (uint8_t)((g_stoneRR + 1) % STONE_VOICES); }          // steal
    g_stoneNote[v] = note;
    stoneSendBlob(v, *s, note, false);
    smpPadEvent(kPadStone + v, velocity, false);
}

void audioStoneNoteOff(uint8_t note) {
    for (int i = 0; i < STONE_VOICES; i++) if (g_stoneNote[i] == note) stoneReleaseVoice(i);
}

void audioStoneAllNotesOff() {
    for (int i = 0; i < STONE_VOICES; i++) stoneReleaseVoice(i);
}

// The release fade is the pad's own tail now (kStoneRelease) — nothing to step by hand.
bool audioComputeStoneWaveform(uint8_t* waveform128) {
    SmpSource *s = src1(g_stoneSrc1);
    if (!waveform128 || !s || s->state.load() != SRC_READY) return false;
    memcpy(waveform128, s->wave, SMP_WAVE_BINS);
    return true;
}

// Held notes follow at once (the window is heard while it is edited); a released one fades out as it was.
void audioStoneApplyWindow(float startFrac, float endFrac, bool loopMode) {
    g_stoneStart = constrain(startFrac, 0.0f, 1.0f);
    g_stoneEnd   = constrain(endFrac, 0.0f, 1.0f);
    g_stoneLoop  = loopMode;
    SmpSource *s = src1(g_stoneSrc1);
    if (!g_padsReady || !s || s->state.load() != SRC_READY) return;
    { int32_t st, en; stoneWindowFrames(*s, st, en); smpSetMarks(*s, &st, 1); }   // its start stays in memory
    for (int v = 0; v < STONE_VOICES; v++)
        if (g_stoneNote[v] != 0xFF && padSounding(kPadStone + v)) stoneSendBlob(v, *s, g_stoneNote[v], true);
}

void audioStoneSetLoopMode(bool loop) { audioStoneApplyWindow(g_stoneStart, g_stoneEnd, loop); }
bool audioStoneGetLoopMode() { return g_stoneLoop; }

// ---- MODE_GRANULAR2 / MODE_BREAK: up to 4 SD samples cut into slices ----
// Rebuilt on the streaming sampler (was an empty stub since the migration). A slice is a pad
// window [start, end) of the sample; reversed slices use the sampler's reversed window
// (GrvEP-fusion addition, sampler_modules.cpp: end < start plays from start down to end);
// LOP loops the slice while held, FUL loops from the slice to the end of the sample. Voices
// ("osc" indices: the keys 0-31, the sequencer 32, BREAK's own) get a pad from the pool
// 52-63, shared with STONE (the two modes are never active together).
// Every play/stop goes through one command list run by the audio thread at each block start
// (granAudioService(), from audioEngineRenderBlock()): it alone touches the voice->pad map,
// and a play scheduled at an audioClockMs() time starts within one block of it — the
// sequencer chains slices back to back on those times.
namespace {
constexpr int kPadGranBase  = kPadStone;
constexpr int kPadGranCount = kPadCount - kPadGranBase;     // 6 (since 2026-11-21, was 12)
constexpr int kGranOscMax   = 64;
#define kGranRelease ((int32_t)(0.010f * (float)kSampleRate))   // GrvEP's 10 ms release (the run-time rate)
struct GranSample {
    uint8_t src1 = 0, nSlices = 0;
    int32_t s0[GRAN2_MAX_SLICES] = {}, e0[GRAN2_MAX_SLICES] = {};
    float boost = 1.0f;                 // its voices raised (SLICER's recorded input, 2026-12-05: a quiet take at -1 dBFS); <= 1: none
};
enum GranOp : uint8_t { GOP_PLAY, GOP_FUL, GOP_STOP, GOP_LIVE };
struct GranCmd {
    std::atomic<uint8_t> state{0};      // 0 free, 2 pending (filled under g_granPushMux)
    uint8_t op = 0, osc = 0, sample = 0, slice = 0, mode = 0, note = 69;
    bool reverse = false;
    float vel = 0.0f, frac = 0.0f;
    uint32_t atMs = 0, seq = 0;
};
constexpr int kGranCmds = 32;
// Everything GRANU keeps (~1.2 KB), in PSRAM (smpBigAlloc, audioStreamWorkersInit()): internal
// RAM is the board's scarcest resource (tools/check_ram_budget.py caught it in .bss).
struct GranState {
    GranSample sample[GRAN2_ENGINE_SAMPLES];
    GranCmd    cmd[kGranCmds];
    // audio thread only
    int8_t   oscPad[kGranOscMax];
    int8_t   padOsc[kPadGranCount];
    uint32_t padUse[kPadGranCount] = {};
    uint32_t use = 0;
    GranState() { memset(oscPad, -1, sizeof oscPad); memset(padOsc, -1, sizeof padOsc); }
};
GranState *g_gs = nullptr;
std::mutex g_granPushMux;               // producers: loop() (sequencers) and the key task
uint32_t   g_granSeq = 0;

bool granPush(const GranCmd &c) {
    if (!g_gs) return false;
    std::lock_guard<std::mutex> lk(g_granPushMux);
    for (GranCmd &e : g_gs->cmd) {
        if (e.state.load(std::memory_order_acquire) != 0) continue;
        e.op = c.op; e.osc = c.osc; e.sample = c.sample; e.slice = c.slice; e.mode = c.mode; e.note = c.note;
        e.reverse = c.reverse; e.vel = c.vel; e.frac = c.frac; e.atMs = c.atMs; e.seq = ++g_granSeq;
        e.state.store(2, std::memory_order_release);
        return true;
    }
    return false;   // 32 commands pending: drop (never seen in practice)
}

int granPadFor(uint8_t osc) {
    GranState &gs = *g_gs;
    if (osc >= kGranOscMax) return -1;
    if (gs.oscPad[osc] >= 0) return gs.oscPad[osc];
    int best = -1;
    for (int i = 0; i < kPadGranCount && best < 0; i++) if (gs.padOsc[i] < 0 && !padSounding(kPadGranBase + i)) best = i;
    for (int i = 0; i < kPadGranCount && best < 0; i++) if (!padSounding(kPadGranBase + i)) best = i;
    if (best < 0) { best = 0; for (int i = 1; i < kPadGranCount; i++) if (gs.padUse[i] < gs.padUse[best]) best = i; }
    if (gs.padOsc[best] >= 0) gs.oscPad[gs.padOsc[best]] = -1;   // stolen from another voice
    gs.padOsc[best] = (int8_t)osc;
    gs.oscPad[osc] = (int8_t)best;
    return best;
}

std::atomic<uint8_t> g_granBus{0};   // audioGranular2SetBus()
void granExec(const GranCmd &c) {
    if (!g_padsReady) return;
    if (c.op == GOP_STOP) {
        if (c.osc < kGranOscMax && g_gs->oscPad[c.osc] >= 0) {
            const int pad = kPadGranBase + g_gs->oscPad[c.osc];
            if (padSounding(pad)) smpPadEvent(pad, 0.0f, true);
        }
        return;
    }
    if (c.sample >= GRAN2_ENGINE_SAMPLES) return;
    const GranSample &g = g_gs->sample[c.sample];
    SmpSource *src = src1(g.src1);
    if (!src || src->state.load() != SRC_READY || src->frames < 4) return;
    const int32_t frames = (int32_t)src->frames;
    int32_t st, en; uint8_t loop;
    if (c.op == GOP_FUL || c.mode == 2) {          // from a point to the end of the sample, looping
        float f = c.op == GOP_FUL ? c.frac : (c.slice < g.nSlices ? (float)g.s0[c.slice] / (float)frames : 0.0f);
        int32_t at = (int32_t)(constrain(f, 0.0f, 1.0f) * (float)frames);
        if (at > frames - 2) at = 0;
        if (!c.reverse) { st = at; en = 0; }
        else { st = (c.op == GOP_FUL ? frames - at : at) - 1; if (st < 2) st = frames - 1; en = 1; }   // FUL's frac is in reversed time
        loop = 1;
    } else {
        if (c.slice >= g.nSlices) return;
        const int32_t s0 = g.s0[c.slice], e0 = g.e0[c.slice];
        if (!c.reverse) { st = s0; en = e0; }
        else { st = e0 - 1; en = s0 > 0 ? s0 : 1; }
        loop = c.mode == 1 ? 1 : 0;
    }
    int slot;
    if (c.op == GOP_LIVE) {                        // only the voice that sounds (its window / speed now, no new start)
        if (c.osc >= kGranOscMax || g_gs->oscPad[c.osc] < 0) return;
        slot = g_gs->oscPad[c.osc];
        if (!padSounding(kPadGranBase + slot)) return;
    } else {
        slot = granPadFor(c.osc);
        if (slot < 0) return;
        g_gs->padUse[slot] = ++g_gs->use;
    }
    const int pad = kPadGranBase + slot;
    PadBlob b;
    b.pad = (uint8_t)pad;
    b.mode = PADM_GATE;
    b.slot = src->slot;
    b.start = st; b.end = en;
    b.loop = loop; b.lstart = st;
    b.reverse = c.reverse ? 1 : 0;
    b.soft = st == 0 && smpIsLoopTake(src->path) ? 1 : 0;
    if (loop) smpLoopXfade(*src, st, en > 1 ? en : (c.reverse ? 0 : frames), c.reverse, b);
    b.tune = ((int32_t)c.note - 69) * 256;
    b.tail = kGranRelease;
    b.bus = g_granBus.load(std::memory_order_relaxed);
    {   // (a boost: 2^sh x a gain <= 1, as the keys' takes)
        float bo = g.boost > 1.0f ? g.boost : 1.0f; uint8_t sh = 0;
        while (bo > 1.0001f && sh < 6) { bo *= 0.5f; sh++; }
        b.boost = sh;
        b.gain_l = b.gain_r = smpGain(bo < 1.0f ? bo : 1.0f);
    }
    b.live_window = c.op == GOP_LIVE ? 1 : 0;
    padsSetBlob(&b, sizeof b);
    if (c.op != GOP_LIVE) smpPadEvent(pad, c.vel, false);
}
}  // namespace

// Audio thread, once per block: runs every command that is due, in the order they were issued.
void granAudioService() {
    if (!g_gs) return;
    const uint32_t now = audioClockMs();
    GranCmd *cmd = g_gs->cmd;
    int ready[kGranCmds], n = 0;
    for (int i = 0; i < kGranCmds; i++) {
        GranCmd &c = cmd[i];
        if (c.state.load(std::memory_order_acquire) == 2 && (int32_t)(now - c.atMs) >= 0) ready[n++] = i;
    }
    for (int i = 1; i < n; i++)                      // insertion sort by issue order (n <= 32)
        for (int j = i; j > 0 && cmd[ready[j]].seq < cmd[ready[j - 1]].seq; j--) std::swap(ready[j], ready[j - 1]);
    for (int i = 0; i < n; i++) {
        granExec(cmd[ready[i]]);
        cmd[ready[i]].state.store(0, std::memory_order_release);
    }
}

void audioLoadGranular2Source(const char* path, uint8_t sampleIdx) {
    if (sampleIdx >= GRAN2_ENGINE_SAMPLES || !g_gs) return;
    const uint8_t n = smpAcquire(path, !smpIsTake(path), kKeyHeadMs);   // (a take: its level kept, SLICER raises it)
    smpRelease(g_gs->sample[sampleIdx].src1);
    g_gs->sample[sampleIdx] = GranSample{};
    g_gs->sample[sampleIdx].src1 = n;
}

bool audioIsGranular2Ready(uint8_t sampleIdx) { return g_gs && sampleIdx < GRAN2_ENGINE_SAMPLES && srcReady(g_gs->sample[sampleIdx].src1); }
uint8_t srcLoadStage(uint8_t s1, uint8_t *pct, uint8_t *err);
uint8_t audioGranular2LoadStage(uint8_t sampleIdx, uint8_t *pct, uint8_t *err) {   // KLS_* (SLICER's "CONVERSION 42%", 2026-12-27)
    return srcLoadStage(g_gs && sampleIdx < GRAN2_ENGINE_SAMPLES ? g_gs->sample[sampleIdx].src1 : 0, pct, err);
}
uint32_t audioGranular2LoadGen(uint8_t sampleIdx) {   // +1 at each time its source is ready (0: none)
    SmpSource *s = g_gs && sampleIdx < GRAN2_ENGINE_SAMPLES ? src1(g_gs->sample[sampleIdx].src1) : nullptr;
    return s ? s->readyGen.load() : 0;
}
int32_t audioGranular2Peak(uint8_t sampleIdx) {   // the loaded sample's peak (its overview: 128 steps of 1 / 256), 0 none
    SmpSource *s = g_gs && sampleIdx < GRAN2_ENGINE_SAMPLES ? src1(g_gs->sample[sampleIdx].src1) : nullptr;
    if (!s || s->state.load() != SRC_READY) return 0;
    int m = 0;
    for (int i = 0; i < SMP_WAVE_BINS; i++) m = s->wave[i] > m ? s->wave[i] : m;
    return (int32_t)m * 128 + 64;
}
SampleLoadState audioGranular2LoadInfo(uint8_t sampleIdx, float* decodedSec, uint8_t* err) {
    return smpLoadInfo(g_gs && sampleIdx < GRAN2_ENGINE_SAMPLES ? g_gs->sample[sampleIdx].src1 : 0, decodedSec, err);
}
bool audioGranular2ViewWave(uint8_t sampleIdx, float f0, float f1, uint8_t* out128, uint8_t* avg128) {
    return g_gs && sampleIdx < GRAN2_ENGINE_SAMPLES && smpViewWave(g_gs->sample[sampleIdx].src1, f0, f1, out128, 128, avg128);
}

// The slice edges of sample i stay in memory (a slice starts there forward, the previous one backwards).
void granMarks(GranSample &g) {
    SmpSource *src = src1(g.src1);
    if (!src) return;
    int32_t fr[kSmpMaxSlices];
    int n = 0;
    for (int i = 0; i < g.nSlices && n < kSmpMaxSlices; i++) {
        fr[n++] = g.s0[i];
        if (i + 1 >= g.nSlices || g.e0[i] != g.s0[i + 1]) { if (n < kSmpMaxSlices) fr[n++] = g.e0[i]; }
    }
    smpSetMarks(*src, fr, n);
}

// Equal slices (4 or 8) until audioApplyGranular2Splits() moves them; the waveform for the display.
uint8_t audioComputeGranular2Slices(uint8_t sampleIdx, uint8_t nSlices, uint8_t* waveform128) {
    if (!audioIsGranular2Ready(sampleIdx)) return 0;
    if (nSlices != 4 && nSlices != 8) nSlices = 8;
    GranSample &g = g_gs->sample[sampleIdx];
    SmpSource *src = src1(g.src1);
    const int32_t frames = (int32_t)src->frames;
    for (int i = 0; i < nSlices; i++) {
        g.s0[i] = (int32_t)((int64_t)frames * i / nSlices);
        g.e0[i] = (int32_t)((int64_t)frames * (i + 1) / nSlices);
    }
    g.nSlices = nSlices;
    granMarks(g);
    if (waveform128) memcpy(waveform128, src->wave, SMP_WAVE_BINS);
    return nSlices;
}

// splits: N+1 fractions, slice i = [splits[i], splits[i+1]]. lopMode was AMY-specific (its LOP
// presets had to extend to the end of the sample); a pad loops its window either way.
void audioApplyGranular2Splits(uint8_t sampleIdx, float* splits, int N, bool lopMode) {
    (void)lopMode;
    if (!splits || N < 1 || !audioIsGranular2Ready(sampleIdx)) return;
    GranSample &g = g_gs->sample[sampleIdx];
    const int32_t frames = (int32_t)src1(g.src1)->frames;
    if (N > GRAN2_MAX_SLICES) N = GRAN2_MAX_SLICES;
    for (int i = 0; i < N; i++) {
        int32_t s0 = (int32_t)(constrain(splits[i], 0.0f, 1.0f) * (float)frames);
        int32_t e0 = (int32_t)(constrain(splits[i + 1], 0.0f, 1.0f) * (float)frames);
        if (s0 > frames - 2) s0 = frames - 2;
        if (e0 < s0 + 2) e0 = s0 + 2;
        if (e0 > frames) e0 = frames;
        g.s0[i] = s0; g.e0[i] = e0;
    }
    g.nSlices = (uint8_t)N;
    granMarks(g);
}

// Any 8 windows (MODE_SLICER: its slices shortened, its cuts moved), fractions of the sample.
void audioSetGranular2Windows(uint8_t sampleIdx, const float* f0, const float* f1, int n) {
    if (!f0 || !f1 || n < 1 || !audioIsGranular2Ready(sampleIdx)) return;
    GranSample &g = g_gs->sample[sampleIdx];
    const int32_t frames = (int32_t)src1(g.src1)->frames;
    if (n > GRAN2_MAX_SLICES) n = GRAN2_MAX_SLICES;
    for (int i = 0; i < n; i++) {
        int32_t s0 = (int32_t)(constrain(f0[i], 0.0f, 1.0f) * (float)frames);
        int32_t e0 = (int32_t)(constrain(f1[i], 0.0f, 1.0f) * (float)frames);
        if (s0 > frames - 2) s0 = frames - 2;
        if (e0 < s0 + 2) e0 = s0 + 2;
        if (e0 > frames) e0 = frames;
        g.s0[i] = s0; g.e0[i] = e0;
    }
    g.nSlices = (uint8_t)n;
    granMarks(g);
}

// ==================== SLICER: the transients (2026-12-04) ====================
// MODE_SLICER's sample: the loader task reads its converted file once (slicerStep(), beside djPeaksStep()): the mean |x| of every
// kSlcHop frames over its first kSlcMaxSec, then the 7 strongest rises after the first sound, apart from each other, each refined on its
// frames (the first one past the attack's level, 32 frames before it). The UI asks (audioSlicerDetect()) and polls (audioSlicerResult()).
namespace {
constexpr uint32_t kSlcHop = 256, kSlcMaxSec = 30;
struct SlcJob {
    std::atomic<uint8_t> state{0};      // 0 idle, 1 asked, 2 being read (loader), 3 done, 4 failed
    uint8_t s1 = 0, n = 8;              // 8 or 16 slices
    uint16_t grid = 0;                  // the sample = that many steps (a REC loop, 2026-12-27; 0: none)
    float f0 = 0.0f, f1 = 1.0f;         // the part of the sample cut (SLICER's window, 2026-12-10)
    float cuts[17] = {};
};
SlcJob g_slc;
}
void audioSlicerDetect(uint8_t sampleIdx, int nCuts, float f0, float f1, int gridSteps) {
    if (!g_gs || sampleIdx >= GRAN2_ENGINE_SAMPLES) return;
    g_slc.s1 = g_gs->sample[sampleIdx].src1;
    g_slc.n = nCuts == 16 ? 16 : 8;
    g_slc.grid = (uint16_t)(gridSteps > 0 && gridSteps <= 1024 ? gridSteps : 0);
    g_slc.f0 = f0 < 0.0f ? 0.0f : f0 > 1.0f ? 1.0f : f0;
    g_slc.f1 = f1 <= g_slc.f0 ? 1.0f : f1 > 1.0f ? 1.0f : f1;
    g_slc.state.store(1);
}
int audioSlicerResult(float* cuts) {
    const uint8_t s = g_slc.state.load();
    if (s == 3) { memcpy(cuts, g_slc.cuts, (g_slc.n + 1) * sizeof(float)); g_slc.state.store(0); return 1; }
    if (s == 4) { g_slc.state.store(0); return -1; }
    return 0;
}
// The cuts from the envelope (hops of kSlcHop frames); f reads the frames to refine them. false: nothing to cut.
static bool slcAnalyse(const uint16_t* env, uint32_t H, uint32_t frames, File& f, float* cuts, int N, uint32_t hB, uint32_t eWin) {   // N slices: cuts[0..N]; env[h] = hop hB + h; eWin: the part's end (frames)
    uint32_t emax = 0;
    for (uint32_t h = 0; h < H; h++) if (env[h] > emax) emax = env[h];
    if (emax < 8 || H < 16) return false;
    uint32_t h0 = 0;                                          // the first sound (a quiet bed before it, under 10 %, left out)
    while (h0 < H && env[h0] * 10u < emax) h0++;
    if (h0 >= H) h0 = 0;
    uint32_t hEnd = H;                                        // the sound's end
    while (hEnd > h0 + 8 && env[hEnd - 1] * 100u < emax) hEnd--;
    auto score = [&](uint32_t h) -> float {
        if (h < 2 || h >= H) return 0.0f;
        const float base = (float)(env[h - 1] > env[h - 2] ? env[h - 1] : env[h - 2]);
        const float d = (float)env[h] - base;
        return d <= 0.0f ? 0.0f : d * (1.0f + d / (base + 0.05f * (float)emax));
    };
    constexpr int kCand = 48;
    uint32_t ch[kCand]; float cs[kCand]; int nc = 0;
    for (uint32_t h = h0 + 2; h < hEnd; h++) {
        const float sc = score(h);
        if (sc <= 0.0f) continue;
        bool peak = true;                                     // a local maximum over +-3 hops
        for (uint32_t k = (h > 3 ? h - 3 : 0); k <= h + 3 && peak; k++) if (k != h && score(k) > sc) peak = false;
        if (!peak) continue;
        int at = nc < kCand ? nc++ : kCand - 1;
        if (at == kCand - 1 && nc == kCand && cs[at] >= sc) continue;
        while (at > 0 && cs[at - 1] < sc) { ch[at] = ch[at - 1]; cs[at] = cs[at - 1]; at--; }
        ch[at] = h; cs[at] = sc;
    }
    uint32_t gap = (hEnd - h0) / (uint32_t)(6 * N); if (gap < 4) gap = 4;
    uint32_t cut[16]; int n = 0;
    cut[n++] = h0;
    for (int i = 0; i < nc && n < N; i++) {
        bool ok = ch[i] >= h0 + gap;
        for (int j = 0; j < n && ok; j++) ok = (ch[i] > cut[j] ? ch[i] - cut[j] : cut[j] - ch[i]) >= gap;
        if (ok) cut[n++] = ch[i];
    }
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && cut[j] < cut[j - 1]; j--) { const uint32_t t = cut[j]; cut[j] = cut[j - 1]; cut[j - 1] = t; }
    while (n < N) {                                           // fewer rises: the longest slice halved
        int w = 0; uint32_t wl = 0;
        for (int i = 0; i < n; i++) { const uint32_t l = (i + 1 < n ? cut[i + 1] : hEnd) - cut[i]; if (l > wl) { wl = l; w = i; } }
        if (wl < 2) break;
        for (int i = n; i > w + 1; i--) cut[i] = cut[i - 1];
        cut[w + 1] = cut[w] + wl / 2; n++;
    }
    if (n < N) return false;
    int16_t win[2 * kSlcHop];
    for (int i = 0; i < N; i++) {                             // each cut on its frames
        const uint32_t h = cut[i];
        uint32_t fr = (hB + (h ? h - 1 : 0)) * kSlcHop;
        if (i == 0 && h0 == 0) { cuts[0] = (float)(hB * kSlcHop) / frames; continue; }
        if (!f.seek(kSmpBlockBytes + fr * 2) || f.read((uint8_t*)win, sizeof win) != (int)sizeof win) { cuts[i] = (float)((hB + h) * kSlcHop) / frames; continue; }
        int pk = 0;
        for (int k = 0; k < (int)(2 * kSlcHop); k++) { const int a = win[k] < 0 ? -win[k] : win[k]; if (a > pk) pk = a; }
        int thr = pk / 5;
        if (h >= 2 && env[h - 2] * 5 / 2 > thr) thr = env[h - 2] * 5 / 2;
        if (thr > pk) thr = pk;
        int k = 0;
        while (k < (int)(2 * kSlcHop) && (win[k] < 0 ? -win[k] : win[k]) < thr) k++;
        const int32_t c = (int32_t)fr + k - 32;
        cuts[i] = (float)(c > 0 ? c : 0) / (float)frames;
    }
    for (int i = 1; i < N; i++) if (cuts[i] <= cuts[i - 1]) cuts[i] = cuts[i - 1] + 64.0f / frames;
    uint64_t e = (uint64_t)(hB + hEnd) * kSlcHop + 2205;
    if (hEnd >= H) e = (uint64_t)(hB + H + 1) * kSlcHop >= eWin ? eWin : (uint64_t)(hB + H) * kSlcHop;   // (a long file: the part analysed)
    if (e > eWin) e = eWin;
    cuts[N] = (float)(e < frames ? e : frames) / (float)frames;
    if (cuts[N] <= cuts[N - 1]) cuts[N] = (float)eWin / (float)frames;
    return true;
}
// A loop of the REC panel (2026-12-27, the owner: "FM1 et/ou DRUMS > record via B1 > utiliser de ce record dans le SLICER"): the file
// is `grid` steps long, so its slices start on steps: the window's start, then the steps whose onset is the strongest (each scored over
// an eighth of a step before it to three eighths after: a step's notes come a little late, never early), a step's halves when there are
// more slices than steps; a silent step goes by its place in the bar (the beat before the off-beat). No cut moved onto its frames (the
// slices stay whole steps: BREAK / the sequencer keep the loop's time), the last one at the window's end. false: too short a grid.
static bool slcGridCuts(const uint16_t* env, uint32_t H, uint32_t frames, float* cuts, int N, uint32_t hB, uint32_t w0, uint32_t eWin, int grid) {
    if (grid <= 0 || eWin <= w0 + 64) return false;
    constexpr int kPts = 128;                                 // (64 steps at most: PAS, MPC's 4 bars)
    double st = (double)frames / (double)grid;
    int sub = 1;                                              // (2: half steps...)
    uint32_t pt[kPts]; int np = 0;
    for (;;) {                                                // the points: w0, then the (sub-)steps inside the window
        np = 0;
        pt[np++] = w0;
        for (int64_t k = (int64_t)((double)w0 / st) + 1; np < kPts; k++) {
            const double x = (double)k * st;
            if (x >= (double)eWin - st * 0.25) break;
            if (x <= (double)w0 + st * 0.25) continue;
            pt[np++] = (uint32_t)llround(x);
        }
        if (np >= N || st * 0.5 < 441.0 || sub >= 8) break;   // (a slice of 10 ms at least, at 44.1 kHz)
        st *= 0.5; sub *= 2;
    }
    if (np < N) return false;
    uint32_t emax = 0;
    for (uint32_t h = 0; h < H; h++) if (env[h] > emax) emax = env[h];
    auto rise = [&](int64_t h) -> float {
        if (h < 2 || h >= (int64_t)H) return 0.0f;
        const float base = (float)(env[h - 1] > env[h - 2] ? env[h - 1] : env[h - 2]);
        const float d = (float)env[h] - base;
        return d <= 0.0f ? 0.0f : d * (1.0f + d / (base + 0.05f * (float)emax + 1.0f));
    };
    const int64_t before = (int64_t)(st / 8.0 / kSlcHop) + 1, after = (int64_t)(st * 3.0 / 8.0 / kSlcHop) + 2;
    float sc[kPts];
    for (int i = 1; i < np; i++) {
        const int64_t h = (int64_t)(pt[i] / kSlcHop) - (int64_t)hB;
        float best = 0.0f;
        for (int64_t k = h - before; k <= h + after; k++) { const float r = rise(k); if (r > best) best = r; }
        const int64_t q = llround((double)pt[i] / st);           // its place: the trailing zeros of its index on the (sub-)grid
        int tz = 0; for (int64_t v = q; v && !(v & 1) && tz < 12; v >>= 1) tz++;
        sc[i] = best + 0.001f * (float)(emax + 1) * (float)(tz + 1);
    }
    bool take[kPts] = {};
    take[0] = true;
    for (int c = 1; c < N; c++) {                             // the N - 1 best
        int bi = -1;
        for (int i = 1; i < np; i++) if (!take[i] && (bi < 0 || sc[i] > sc[bi])) bi = i;
        if (bi < 0) return false;
        take[bi] = true;
    }
    int n = 0;
    for (int i = 0; i < np && n < N; i++) if (take[i]) cuts[n++] = (float)((double)pt[i] / (double)frames);
    cuts[N] = (float)((double)eWin / (double)frames);
    return n == N;
}
// Loader task: a few blocks a pass (one every 15 ms while a pad sounds: the card is the streams' first).
namespace {
void slicerStep() {
    static File f;
    static uint16_t *env = nullptr;
    static int16_t *buf = nullptr;
    static uint32_t H = 0, done = 0, frames = 0, nextUs = 0, hB = 0, eWin = 0;
    auto finish = [&](uint8_t st) {
        if (f) f.close();
        free(env); env = nullptr; free(buf); buf = nullptr;
        uint8_t exp = 2;
        g_slc.state.compare_exchange_strong(exp, st);
    };
    uint8_t st = g_slc.state.load();
    if (st == 1) {
        if (f) f.close();
        free(env); env = nullptr;
        SmpSource *sm = src1(g_slc.s1);
        if (!sm || sm->state.load() != SRC_READY || !sm->frames || !sm->rate) { g_slc.state.store(4); return; }
        frames = (uint32_t)sm->frames;
        hB = (uint32_t)(g_slc.f0 * (float)frames) / kSlcHop;                    // (the window: from its hop)
        eWin = (uint32_t)(g_slc.f1 * (float)frames); if (eWin > frames) eWin = frames;
        if (eWin < hB * kSlcHop + 16 * kSlcHop) eWin = frames;
        const uint32_t len = eWin - hB * kSlcHop;
        uint32_t span = len < kSlcMaxSec * sm->rate ? len : kSlcMaxSec * sm->rate;
        H = span / kSlcHop; done = 0;
        env = (uint16_t *)smpBigAlloc(H * sizeof(uint16_t) + 2);
        if (!buf) buf = (int16_t *)smpBigAlloc(kSmpBlockBytes);
        f = SD.open(sm->cache, FILE_READ);
        if (!env || !buf || !f || H < 16) { g_slc.state.store(2); finish(4); return; }
        g_slc.state.store(2);
        return;
    }
    if (st != 2 || !env || !f) return;
    const bool busy = g_padsReady && pads_playing();
    if (busy && (int32_t)(micros() - nextUs) < 0) return;
    const uint32_t t0 = micros();
    constexpr uint32_t kHopsBlk = kSmpBlockFrames / kSlcHop;
    while (done < H && (busy ? micros() == t0 : micros() - t0 < 3000)) {
        const uint32_t b = (hB + done) / kHopsBlk;
        if (!f.seek((b + 1) * kSmpBlockBytes)) { finish(4); return; }
        const int got = f.read((uint8_t *)buf, kSmpBlockBytes);
        if (got <= 0) { H = done; break; }
        const int nfr = got / 2;
        for (uint32_t k = (hB + done) % kHopsBlk; k < kHopsBlk && done < H; k++) {
            const int a = (int)(k * kSlcHop);
            if (a >= nfr) { H = done; break; }
            uint32_t sum = 0;
            const int e = a + (int)kSlcHop < nfr ? a + (int)kSlcHop : nfr;
            for (int j = a; j < e; j++) sum += (uint32_t)(buf[j] < 0 ? -buf[j] : buf[j]);
            env[done++] = (uint16_t)(sum / (uint32_t)(e - a));
        }
    }
    nextUs = micros() + 15000;
    if (done < H) return;
    float cuts[17];
    const uint32_t w0 = (uint32_t)((double)g_slc.f0 * (double)frames);
    if (!(g_slc.grid && slcGridCuts(env, H, frames, cuts, g_slc.n, hB, w0, eWin, g_slc.grid))
        && !slcAnalyse(env, H, frames, f, cuts, g_slc.n, hB, eWin)) { finish(4); return; }
    memcpy(g_slc.cuts, cuts, sizeof cuts);
    finish(3);
}
}  // namespace

void audioPlayGranular2(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool reverse, float vel, uint8_t playMode, uint16_t attackMs, uint32_t amyTime, uint8_t midiNote) {
    (void)attackMs;   // the pad starts at once (a 1 ms fade when mid-sample), the sequencer's 2 ms cut included
    GranCmd c;
    c.op = GOP_PLAY; c.osc = oscIdx; c.sample = sampleIdx; c.slice = sliceIdx; c.reverse = reverse;
    c.vel = vel; c.mode = playMode; c.note = midiNote;
    c.atMs = amyTime == UINT32_MAX ? audioClockMs() : amyTime;
    granPush(c);
}

void audioGranular2Live(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool reverse, uint8_t playMode, uint8_t midiNote) {
    GranCmd c;
    c.op = GOP_LIVE; c.osc = oscIdx; c.sample = sampleIdx; c.slice = sliceIdx; c.reverse = reverse;
    c.mode = playMode; c.note = midiNote; c.atMs = audioClockMs();
    granPush(c);
}

void audioGranular2SetBus(uint8_t bus) { g_granBus.store(bus > 3 ? 0 : bus, std::memory_order_relaxed); }

void audioPlayGranular2Ful(uint8_t oscIdx, uint8_t sampleIdx, bool reverse, float vel, float startFrac) {
    GranCmd c;
    c.op = GOP_FUL; c.osc = oscIdx; c.sample = sampleIdx; c.reverse = reverse; c.vel = vel; c.frac = startFrac;
    c.atMs = audioClockMs();
    granPush(c);
}

void audioGranular2SetBoost(uint8_t sampleIdx, float boost) {
    if (g_gs && sampleIdx < GRAN2_ENGINE_SAMPLES) g_gs->sample[sampleIdx].boost = boost < 1.0f ? 1.0f : boost > 64.0f ? 64.0f : boost;
}
void audioStopGranular2(uint8_t oscIdx, uint32_t atMs) {
    GranCmd c;
    c.op = GOP_STOP; c.osc = oscIdx; c.atMs = atMs == UINT32_MAX ? audioClockMs() : atMs;
    granPush(c);
}

bool audioGranular2HasReverse(uint8_t sampleIdx) { return audioIsGranular2Ready(sampleIdx); }   // no separate reversed copy any more

uint32_t audioGranular2SampleLenMs(uint8_t sampleIdx) {
    if (!audioIsGranular2Ready(sampleIdx)) return 0;
    SmpSource *src = src1(g_gs->sample[sampleIdx].src1);
    return src->rate ? (uint32_t)((uint64_t)src->frames * 1000u / src->rate) : 0;
}

void audioUnloadGranular2Slot(uint8_t sampleIdx) {
    if (sampleIdx >= GRAN2_ENGINE_SAMPLES || !g_gs) return;
    smpRelease(g_gs->sample[sampleIdx].src1);
    g_gs->sample[sampleIdx] = GranSample{};
}

void audioUnloadGranular2() { for (uint8_t i = 0; i < GRAN2_ENGINE_SAMPLES; i++) audioUnloadGranular2Slot(i); }

void audioStreamWorkersInit() {
    if (g_src) return;
    if (!g_padsReady) { Serial.println("smp: no Pads engine, sample streaming disabled"); return; }
    void *tbl = smpBigAlloc(sizeof(SmpSource) * kMaxSources);
    void *imp = smpBigAlloc(sizeof(SmpImporter));
    if (!tbl || !imp) { Serial.println("smp: alloc failed, sample streaming disabled"); free(tbl); free(imp); return; }
    SmpSource *t = static_cast<SmpSource *>(tbl);
    for (int i = 0; i < kMaxSources; i++) new (&t[i]) SmpSource();
    g_imp = new (imp) SmpImporter();
    g_src = t;
    if (void *gm = smpBigAlloc(sizeof(GranState))) g_gs = new (gm) GranState();   // GRANU/BREAK (PSRAM)
    else Serial.println("smp: GRANU state alloc failed (GRANU/BREAK silent)");
    {                                                                     // the zoomed waveform (smpViewWave())
        void *fv = smpBigAlloc(sizeof(FineView)), *fb = smpBigAlloc(kSmpBlockBytes);
        if (fv && fb) { g_fine = new (fv) FineView(); g_fine->buf = static_cast<int16_t *>(fb); }
        else { free(fv); free(fb); Serial.println("smp: zoom view alloc failed (block peaks only)"); }
    }
    // Low priority on core 0 like GrvEP's own SD workers; the stream reads themselves run on the reader task
    // (SdFileStorage::startReader()), the conversions here.
    // Its stack (MP3 decoding + SD) goes to PSRAM on the board: internal RAM is nearly full (CLAUDE.md, "RAM is tight"),
    // and this task never writes to flash, which is what a PSRAM stack would forbid.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    BaseType_t ok = xTaskCreatePinnedToCoreWithCaps(smpLoaderTask, "smpLoad", 16384, nullptr, 2, nullptr, 0, MALLOC_CAP_SPIRAM);
#else
    BaseType_t ok = xTaskCreatePinnedToCore(smpLoaderTask, "smpLoad", 16384, nullptr, 2, nullptr, 0);
#endif
    Serial.printf("smp: loader task %s, card reads %s\n", ok == pdPASS ? "started" : "FAILED",
                  g_sdStorage.startReader() ? "on their own task" : "inline");
}

// ---- sample keys ----

// The 32 sample keys hold something: their heads take the Pads heap, ALEA's pads keep to their own heads then (whole
// samples only when the 32 keys are empty: test 54_alea_deux_pads).
static bool smpKeysInUse() {
    for (uint8_t k = 0; k < SAMPLE_KEY_COUNT; k++) if (g_keySrc1[k]) return true;
    return false;
}
// A recorded take (REC's /PROJETS/, the modes' /REC/): never normalised by the conversion, whoever loads it first (2026-12-27: SAMPL kept a
// /PROJETS/ take's level, SLICER normalised it, and the cache, one per file, was the first one's: a take came back 6x too loud in SAMPL after
// SLICER had loaded it, or quieter in SLICER after SAMPL). Its users raise it at playback (SAMPL's MicSlot::boost, SLICER's boost).
bool smpIsTake(const char* path) { return path && (!strncmp(path, "/PROJETS/", 9) || !strncmp(path, "/REC/", 5)); }
void audioLoadKey(const char* path, uint8_t keyIdx) {
    if (keyIdx >= SAMPLE_KEY_TOTAL) return;
    // (a REC take of /PROJETS/ keeps its level: SAMPL gives it audioRecReplayBoost(); normalised, a quiet take played 6x too loud)
    const uint8_t n = smpAcquire(path, !smpIsTake(path), kKeyHeadMs,     // before the release: the same file keeps its slot
                                 keyIdx < SAMPLE_KEY_COUNT ? kAleaHeadSpare : 0,
                                 keyIdx < SAMPLE_KEY_COUNT || smpKeysInUse() ? 0 : kAleaWholeMax);
    smpStopPad(kPadKeyBase + keyIdx);
    smpRelease(g_keySrc1[keyIdx]);
    g_keySrc1[keyIdx] = n;
    g_keyBlob[keyIdx].slot = -1;
}

void audioPlayKey(uint8_t keyIdx, float vel)    { smpPlayKey(keyIdx, vel, false); }
void audioPlayKeyRev(uint8_t keyIdx, float vel) { smpPlayKey(keyIdx, vel, true); }
void audioPlayKeyEx(uint8_t keyIdx, float vel, bool rev, float semis, float decayMs, float gainMul) {
    smpPlayKey(keyIdx, vel, rev, semis, decayMs, gainMul);
}
void audioStopKey(uint8_t keyIdx) { if (keyIdx < SAMPLE_KEY_TOTAL) smpStopPad(kPadKeyBase + keyIdx); }
void audioUnloadKey(uint8_t k) {   // MICRO's delete: the key empty
    if (k >= SAMPLE_KEY_TOTAL || !g_keySrc1[k]) return;
    smpStopPad(kPadKeyBase + k);
    smpRelease(g_keySrc1[k]);
    g_keySrc1[k] = 0;
    g_keyBlob[k].slot = -1;
}

// MICRO's keys (2026-11-30, the owner: "enregistrer et lire plusieurs samples via les touches [...] les raccourcir, les allonger, un peu
// comme le mode stone"): a key played on its window [f0, f1) of its sample (fractions), once or looping (STONE's crossfade), forward or
// backwards, transposed. Its start stays in memory (the source's mark: no card read late at the attack).
void audioPlayKeyWin(uint8_t k, float vel, float f0, float f1, bool loop, bool rev, float semis, float boost) {
    audioKeyWin(k, vel, f0, f1, -1.0f, loop, rev, semis, boost, true);
}
// LOOP's looper (2026-12-02): a key's window played from `from` (a fraction of the sample inside the window, -1: its start; the loop
// still wraps to the window's start), or, trig false, the blob alone sent to the sounding key (its speed, direction, level live: the
// Sampler's GrvEP-fusion live tune / direction; its playhead kept). gain: the take's boost x its level (0: silent, still running).
// MICRO's pitch shift (semitones, the duration kept): the shifter on the Pads' bus C. Sent only on a change (the queue is 32 deep).
static int32_t g_pshiftSent = 0;
void audioKeyPitchShift(float semis) {
    if (!g_padsReady) return;
    const int32_t v = (int32_t)lroundf(fmaxf(-24.0f, fminf(24.0f, semis)) * 256.0f);
    if (v == g_pshiftSent) return;
    std::lock_guard<std::mutex> lk(g_padsCtl);
    if (g_padsEngine.set_param(PD_PSHIFT, grv::PSH_SHIFT, v)) g_pshiftSent = v;
}
void audioKeysSetBus(uint8_t first, uint8_t n, uint8_t bus) {
    for (int k = first; k < first + n && k < SAMPLE_KEY_TOTAL; k++) g_keyBus[k] = bus > 3 ? 0 : bus;
}
void audioKeyWin(uint8_t k, float vel, float f0, float f1, float from, bool loop, bool rev, float semis, float boost, bool trig, bool liveWindow) {
    if (k >= SAMPLE_KEY_TOTAL || !g_padsReady) return;
    SmpSource *s = src1(g_keySrc1[k]);
    if (!s || s->state.load() != SRC_READY || s->frames < 8) return;
    const int32_t fr = (int32_t)s->frames;
    int32_t a = (int32_t)(fminf(fmaxf(f0, 0.0f), 1.0f) * (float)fr), e = (int32_t)(fminf(fmaxf(f1, 0.0f), 1.0f) * (float)fr);
    if (a > fr - 4) a = fr - 4;
    if (e < a + 4) e = a + 4;
    if (e > fr) e = fr;
    int32_t st, en;
    if (!rev) { st = a; en = e; } else { st = e - 1; en = a > 0 ? a : 1; }
    if (st > 0) {   // its start in memory (LOOP: its slices' starts already are, audioKeySliceMarks(): kept)
        bool have = false;
        for (int i = 0; i < s->nMarkWant && !have; i++) have = s->markWant[i] == (uint32_t)st;
        if (!have) smpSetMarks(*s, &st, 1);
    }
    PadBlob b;
    b.pad = (uint8_t)(kPadKeyBase + k);
    b.bus = g_keyBus[k];
    b.mode = PADM_GATE;
    b.slot = s->slot;
    b.start = st; b.end = en;
    b.loop = loop ? 1 : 0; b.lstart = st;
    b.reverse = rev ? 1 : 0;
    b.soft = st == 0 && smpIsLoopTake(s->path) ? 1 : 0;
    b.live_window = !trig && liveWindow ? 1 : 0;      // (MICRO's knobs on a sounding key: its window moves, the key goes on)
    if (loop) smpLoopXfade(*s, st, en, rev, b);
    if (from >= 0.0f) {                               // (LOOP: from inside the window; the loop still wraps to its start)
        int32_t fs = (int32_t)(fminf(from, 1.0f) * (float)fr);
        if (!rev) fs = fs < a ? a : (fs > e - 4 ? e - 4 : fs);
        else fs = fs > e - 1 ? e - 1 : (fs < a + 4 ? a + 4 : fs);
        if (fs != st) { smpSetMarks(*s, &fs, 1); b.start = fs; }
    }
    b.tune = (int32_t)lroundf(fmaxf(-48.0f, fminf(48.0f, semis)) * 256.0f);
    b.tail = kStopTail;
    uint8_t sh = 0;                                   // boost (a take raised at playback): 2^sh x a gain <= 1
    while (boost > 1.0001f && sh < 6) { boost *= 0.5f; sh++; }
    b.boost = sh;
    b.gain_l = b.gain_r = smpGain(boost < 1.0f ? boost : 1.0f);
    padsSetBlob(&b, sizeof b);
    g_keyBlob[k].slot = -1;   // (smpPlayKey() sends its own blob again)
    if (trig) smpPadEvent(kPadKeyBase + k, vel, false);
}
void audioKeySliceMarks(uint8_t k, int n) {   // LOOP: n equal slices' starts stay in memory
    if (k >= SAMPLE_KEY_TOTAL || !g_padsReady) return;
    SmpSource *s = src1(g_keySrc1[k]);
    if (!s || s->state.load() != SRC_READY || s->frames < 8) return;
    if (n > kSmpMaxSlices) n = kSmpMaxSlices;
    int32_t fr[kSmpMaxSlices];
    for (int i = 0; i < n; i++) fr[i] = (int32_t)((int64_t)s->frames * i / n);
    smpSetMarks(*s, fr, n);
}
// Where a sounding key / STONE plays, as a fraction of its sample (-1: silent): the scrolling views of MICRO and STONE (2026-12-02)
float audioKeyPlayFrac(uint8_t k) {
    if (k >= SAMPLE_KEY_TOTAL || !g_padsReady) return -1.0f;
    SmpSource *s = src1(g_keySrc1[k]);
    const int pad = kPadKeyBase + k;
    if (!s || !s->frames || !padSounding(pad)) return -1.0f;
    const int32_t p = pads_position(pad);
    return p < 0 ? -1.0f : (float)p / (float)s->frames;
}
float audioStonePlayFrac() {   // the first sounding voice
    SmpSource *s = src1(g_stoneSrc1);
    if (!s || !s->frames || !g_padsReady) return -1.0f;
    for (int i = 0; i < STONE_VOICES; i++) {
        const int v = (g_stoneRR + STONE_VOICES - 1 - i) % STONE_VOICES;
        if (!padSounding(kPadStone + v)) continue;
        const int32_t p = pads_position(kPadStone + v);
        if (p >= 0) return (float)p / (float)s->frames;
    }
    return -1.0f;
}
bool audioKeyViewWave(uint8_t k, float f0, float f1, uint8_t* out128) {
    return k < SAMPLE_KEY_TOTAL && smpViewWave(g_keySrc1[k], f0, f1, out128, 128);
}

float audioSampleLevel() { return kPadBaseLevel * g_sampleVolume * g_busGain[MIX_SAMPLES]; }
// the key boost that plays an output take (REC, not normalised: audioLoadKey()) back at the level it was heard: the take holds the
// output's gain at volume 100 %, a sample key plays at kPadBaseLevel x the volume (0.7 at 100 %) x the mode's level (kVolUnity 0.7 in
// a mode with its track: main.cpp's audioSetSampleVolume(local)) and the output's gain again
float audioRecReplayBoost() { return 1.0f / (kPadBaseLevel * 0.7f * 0.7f * g_outBoost * 32768.0f); }
float audioMasterVolume() { return g_volReal.load(std::memory_order_relaxed); }
void audioSetSampleVolume(float v) {
    g_sampleVolume = v < 0.0f ? 0.0f : (v > 2.0f ? 2.0f : v);
    smpRefreshGains();
}

// MODE_MASTER's mixer (audio_engine.h). From loop() only, never in bursts: a DRUMS change re-sends the 16 drum blobs
// (as the volume does), a SAMPLES change the sample keys' and the DJ deck's.
void audioSetBusGain(int bus, float gain) {
    if (bus < 0 || bus >= MIX_COUNT) return;
    gain = gain < 0.0f ? 0.0f : (gain > 4.0f ? 4.0f : gain);
    if (gain == g_busGain[bus]) return;
    g_busGain[bus] = gain;
    g_busGainQ12[bus].store((int32_t)lroundf(gain * 4096.0f), std::memory_order_relaxed);
    if (bus == MIX_DRUMS && g_padsReady) setupPadBlobs();
    if (bus == MIX_SAMPLES) smpRefreshGains();
}

// DRUMS / SAMPLES: the pads' output, counted for whichever of the two has a pad sounding (pads 0..15 are the drums).
float audioBusPeak(int bus) {
    if (bus < 0 || bus >= MIX_COUNT) return 0.0f;
    float pk = (float)g_busPeak[bus].exchange(0, std::memory_order_relaxed) / 32767.0f;
    if (bus == MIX_DRUMS || bus == MIX_SAMPLES) {
        const uint64_t on = g_padsReady ? pads_playing() : 0;
        if (!(bus == MIX_DRUMS ? (on & 0xFFFFull) : (on & ~0xFFFFull))) pk = 0.0f;
        // METAL / MACHINE (DRUMS's synthesized drums) sound on the DRUMS bus without a pad: their own peak (2026-12-09)
        if (bus == MIX_DRUMS) pk = fmaxf(pk, (float)g_drumSynPeak.exchange(0, std::memory_order_relaxed) / 32767.0f);
    }
    return pk;
}

bool audioKeyLoaded(uint8_t keyIdx) { return keyIdx < SAMPLE_KEY_TOTAL && srcReady(g_keySrc1[keyIdx]); }

void audioTestLoadFail(int n) { g_testLoadFail = n; }
void audioTestReadFail(int n, int skip) { g_sdStorage.failSkip = skip; g_sdStorage.failReads = n; }
bool audioKeySourced(uint8_t keyIdx) { return keyIdx < SAMPLE_KEY_TOTAL && g_keySrc1[keyIdx] != 0; }

// Where a key's load is (2026-12-24, the owner: "dans SAMPL, certains reste bloqué en LOADING..., je veux un affichage de chargement en
// pourcentage, et un affichage de l'erreur"): KLS_* (audio_engine.h), *pct the conversion's share, *err the failure's KEY_ERR_*.
uint8_t audioKeyLoadStage(uint8_t keyIdx, uint8_t *pct, uint8_t *err) {
    return srcLoadStage(keyIdx < SAMPLE_KEY_TOTAL ? g_keySrc1[keyIdx] : 0, pct, err);
}
uint8_t srcLoadStage(uint8_t s1, uint8_t *pct, uint8_t *err) {
    if (pct) *pct = 0;
    if (err) *err = KEY_ERR_NONE;
    SmpSource *s = src1(s1);
    if (!s) return KLS_NONE;
    switch (s->state.load()) {
        case SRC_READY:   return KLS_READY;
        case SRC_FAILED:  if (err) *err = s->err; return KLS_FAILED;
        case SRC_LOAD:    if (pct) *pct = 100; return KLS_LOAD;
        case SRC_CONVERT: if (pct) *pct = s->pct.load(); return KLS_CONVERT;
        case SRC_WAIT:    return s->needConv ? KLS_QUEUED : KLS_WAIT;
        default:          return KLS_NONE;
    }
}

uint8_t audioKeyError(uint8_t keyIdx) {
    SmpSource *s = keyIdx < SAMPLE_KEY_TOTAL ? src1(g_keySrc1[keyIdx]) : nullptr;
    return (s && s->state.load() == SRC_FAILED) ? s->err : KEY_ERR_NONE;
}

// A key whose sample streams from the card (not held whole), and a key sounding now: ALEA keeps its streamed sounds at
// what the card can feed (AL_MAX_STREAMS in main.cpp).
bool audioKeyStreamed(uint8_t keyIdx) {
    SmpSource *s = keyIdx < SAMPLE_KEY_TOTAL ? src1(g_keySrc1[keyIdx]) : nullptr;
    if (!s || s->state.load() != SRC_READY) return false;
    const SampleSlot *sl = g_sampleBank.slot(s->slot);
    return sl && !sl->resident;
}
bool audioKeySounding(uint8_t keyIdx) { return keyIdx < SAMPLE_KEY_TOTAL && g_padsReady && padSounding(kPadKeyBase + keyIdx); }
uint32_t audioKeyLengthMs(uint8_t keyIdx) {
    SmpSource *s = keyIdx < SAMPLE_KEY_TOTAL ? src1(g_keySrc1[keyIdx]) : nullptr;
    if (!s || s->state.load() != SRC_READY || !s->rate) return 0;
    return (uint32_t)((uint64_t)s->frames * 1000 / s->rate);
}

void audioClearAllKeys() {
    for (uint8_t k = 0; k < SAMPLE_KEY_COUNT; k++) {
        if (!g_keySrc1[k]) continue;
        smpStopPad(kPadKeyBase + k);                       // only the sounding ones post a command (8 voices at most)
        smpRelease(g_keySrc1[k]);
        g_keySrc1[k] = 0;
        g_keyBlob[k].slot = -1;
    }
}

// FM1's SD kits borrow the 32 sample keys: the files SAMPL / SAMPS had on them are noted (PSRAM, once until the
// return) and loaded again when FM1 gives the keys back.
static char (*g_keyBorrowed)[128] = nullptr;
static bool g_keysBorrowed = false;
void audioKeysBorrow() {
    if (g_keysBorrowed) return;
    if (!g_keyBorrowed && !(g_keyBorrowed = static_cast<char (*)[128]>(smpBigAlloc(sizeof(char[128]) * SAMPLE_KEY_COUNT)))) return;
    for (uint8_t k = 0; k < SAMPLE_KEY_COUNT; k++) {
        SmpSource *src = src1(g_keySrc1[k]);
        snprintf(g_keyBorrowed[k], 128, "%s", src ? src->path : "");
    }
    g_keysBorrowed = true;
}
void audioKeysReturn() {
    if (!g_keysBorrowed) return;
    audioClearAllKeys();
    for (uint8_t k = 0; k < SAMPLE_KEY_COUNT; k++) if (g_keyBorrowed[k][0]) audioLoadKey(g_keyBorrowed[k], k);
    g_keysBorrowed = false;
}

void audioStopAllSamples() {
    for (uint8_t k = 0; k < SAMPLE_KEY_TOTAL; k++) smpStopPad(kPadKeyBase + k);
    smpStopPad(kPadPreview);
    g_previewPending = false;
}

// Every key streams now (see this section's header): no separate large-file path.
bool audioKeyStreamStillPlaying(uint8_t keyIdx) { return keyIdx < SAMPLE_KEY_TOTAL && padSounding(kPadKeyBase + keyIdx); }

void audioSSTick() { smpServiceMain(); }

bool audioSSStreamActive() {
    const uint64_t mask = ((1ull << (SAMPLE_KEY_TOTAL + 1)) - 1) << kPadKeyBase;   // the keys and the preview
    return (pads_playing() & mask) != 0;
}
bool audioSSJobBusy() { return smpLoaderBusy(); }
void audioSSCloseFiles() { smpCloseFiles(); }
void audioSSForceQuiesce() { if (smpLoaderBusy()) g_abortConv = true; }

// ---- preview / legacy loaders ----

void audioLoadAndPlay(const char* path, uint16_t preset, float vel) {
    (void)preset;
    smpStopPad(kPadPreview);
    const uint8_t n = smpAcquire(path, true, kKeyHeadMs);
    smpRelease(g_previewSrc1);
    g_previewSrc1 = n;
    g_previewVel = vel;
    g_previewPending = vel > 0.0f;
    smpServiceMain();                                      // already converted and loaded: plays now
}

bool audioLoadFromSD(const char* path, uint16_t preset)    { audioLoadAndPlay(path, preset, 0.0f); return g_previewSrc1 != 0; }
bool audioLoadWavFromSD(const char* path, uint16_t preset) { return audioLoadFromSD(path, preset); }
bool audioLoadMp3FromSD(const char* path, uint16_t preset) { return audioLoadFromSD(path, preset); }

void audioPlaySamplePreset(uint16_t preset, float vel) {
    (void)preset;
    g_previewVel = vel;
    if (srcReady(g_previewSrc1)) smpPlayPreview();
    else g_previewPending = g_previewSrc1 != 0;
}

void audioStopSamplePreset(uint16_t preset) {
    (void)preset;
    g_previewPending = false;
    smpStopPad(kPadPreview);
}

bool audioIsStreamingDone() { return !smpAnyLoadPending(); }

// ---- MODE_DJ ----

void audioLoadDJTrack(const char* path, int deck) { DjSel sel_(deck);
    if (g_dj.playing) smpStopPad(kPadDJ);
    const float speed = g_dj.speed, gain = g_dj.gain, filt = g_dj.filt;   // the deck's faders keep their place across tracks
    const uint32_t gen = g_dj.loadGen, wgen = g_dj.waveGen;
    g_dj = DjDeck{};
    g_dj.speed = speed; g_dj.gain = gain; g_dj.filt = filt;
    g_dj.loadGen = gen;
    g_dj.waveGen = wgen + 1;                               // the old track's waveform goes now: "Chargement..." shows instead
    const uint8_t n = smpAcquire(path, false, kDJHeadMs);  // no normalizing: a whole track keeps its own mastering
    smpRelease(g_djSrc1);
    g_djSrc1 = n;
    smpServiceMain();
}

bool audioDJIsLoaded(int deck) { DjSel sel_(deck); return g_dj.loaded; }
bool audioDJCanPlayYet(int deck) { DjSel sel_(deck); return g_dj.loaded; }

uint8_t audioDJLoadError(int deck) { DjSel sel_(deck);
    SmpSource *s = src1(g_djSrc1);
    return (s && s->state.load() == SRC_FAILED) ? s->err : KEY_ERR_NONE;
}

// main.cpp shows this divided by 20000 as "seconds decoded" (GrvEP's own DJ playback rate): report the converted
// frames in those units so the readout stays right whatever the file's own sample rate is.
uint32_t audioDJGetDecodedFrames(int deck) { DjSel sel_(deck);
    SmpSource *s = src1(g_djSrc1);
    if (!s || !s->rate) return 0;
    return (uint32_t)((uint64_t)s->progress.load() * 20000u / s->rate);
}

uint32_t audioDJGetLoadGen(int deck) { DjSel sel_(deck); return g_dj.loadGen; }
// One "chunk" = the whole track: its waveform changes when a load starts (none to show) and when it completes. It
// used to change only on completion, so the previous track's waveform stayed up during the whole new conversion.
uint32_t audioDJGetChunkGen(int deck) { DjSel sel_(deck); return g_dj.waveGen; }

void audioDJPlayPause(bool playing, int deck) { DjSel sel_(deck);
    if (!g_dj.loaded) { g_dj.playing = false; return; }
    if (playing == g_dj.playing) return;
    if (playing) {
        g_dj.playing = true;
        djStart();
    } else {
        djPos();
        if (g_dj.stuttering) g_dj.pos = g_dj.stutterPos;
        g_dj.playing = g_dj.stuttering = g_dj.scratching = false;
        smpStopPad(kPadDJ);
    }
}

bool audioDJIsPlaying(int deck) { DjSel sel_(deck); return g_dj.playing; }
void audioDJTick() { smpServiceMain(); }

void audioDJSeek(float posFrac, int deck) { DjSel sel_(deck);
    if (!g_dj.loaded || g_dj.frames < 2) return;
    posFrac = posFrac < 0.0f ? 0.0f : (posFrac > 1.0f ? 1.0f : posFrac);
    g_dj.pos = (uint32_t)(posFrac * (float)(g_dj.frames - 1));
    g_dj.stuttering = false;
    if (g_dj.playing) djStart();
}

float audioDJGetPosFrac(int deck) { DjSel sel_(deck); return g_dj.frames ? (float)djPos() / (float)g_dj.frames : 0.0f; }

// The cursor over the waveform, in "reading order": main.cpp mirrors it back when reversed (chronoFrac = 1 - t).
float audioDJGetChunkProgressFrac(int deck) { DjSel sel_(deck);
    const float f = audioDJGetPosFrac();
    return g_dj.reverse ? 1.0f - f : f;
}
// 1.0 = normal, pitch follows (a turntable's fader). Applied to the sounding voice at once, no retrigger.
void audioDJSetSpeed(float speed, int deck) { DjSel sel_(deck);
    g_dj.speed = speed < 0.25f ? 0.25f : (speed > 4.0f ? 4.0f : speed);
    if (g_dj.playing && !g_dj.scratching) djSendBlob();
}
float audioDJGetSpeed(int deck) { DjSel sel_(deck); return g_dj.speed; }

// Continues backwards from where it is (the voice's direction flips in place; its stream follows).
void audioDJSetReverse(bool reverse, int deck) { DjSel sel_(deck);
    g_dj.reverse = reverse;
    if (g_dj.playing && !g_dj.scratching && !g_dj.stuttering) { djPos(); djSendBlob(); }
}
bool audioDJGetReverse(int deck) { DjSel sel_(deck); return g_dj.reverse; }
bool audioDJIsReverseReady(int deck) { DjSel sel_(deck); return g_dj.loaded; }

bool audioDJComputeWaveform(uint8_t* waveform128, int deck) { DjSel sel_(deck);
    SmpSource *s = src1(g_djSrc1);
    if (!g_dj.loaded || !s) return false;
    static_assert(SMP_WAVE_BINS == 128, "MODE_DJ draws 128 bins");
    memcpy(waveform128, s->wave, SMP_WAVE_BINS);
    return true;
}

// A deck's waveform over its frames [a, b) (a < 0 or b past the end: those columns 0), for MODE_DJ's scrolling view (2026-12-01, the
// owner: "un zoom et un défilement dynamique"): the block peaks (one per 2048 frames), between two neighbours when a column is narrower
// (smpViewWave()'s fallback); not the fine view, which one window (STONE's, GRANU's) holds at a time.
bool audioDJViewWave(int32_t a, int32_t b, uint8_t* out, int bins, int deck) { DjSel sel_(deck);
    SmpSource *s = src1(g_djSrc1);
    if (!g_dj.loaded || !s || !out || bins <= 0 || b <= a || !s->frames) return false;
    const uint32_t dn = s->djPkN.load();
    const bool own = !s->blockPeaks && s->djPk && dn >= s->djPkTotal && dn > 1;   // the peaks the loader read (djPeaksStep()), once complete
    const uint8_t *pk = s->blockPeaks ? s->blockPeaks : own ? s->djPk : s->wave;
    const uint32_t n = s->blockPeaks ? s->blockPeakCount : own ? dn : SMP_WAVE_BINS;
    const double fpp = (s->blockPeaks || own) ? (double)kSmpBlockFrames : (double)s->frames / n, fr = (double)s->frames;
    for (int c = 0; c < bins; c++) {
        const double x0 = a + (double)(b - a) * c / bins, x1 = a + (double)(b - a) * (c + 1) / bins;
        if (x1 <= 0.0 || x0 >= fr || n < 2) { out[c] = 0; continue; }
        const double p0 = (x0 < 0.0 ? 0.0 : x0) / fpp, p1 = (x1 > fr ? fr : x1) / fpp;
        uint8_t m = 0;
        if (p1 - p0 < 1.0) {
            double p = (p0 + p1) * 0.5 - 0.5; if (p < 0.0) p = 0.0;
            uint32_t i0 = (uint32_t)p; if (i0 >= n - 1) i0 = n - 2;
            const double t = p - i0 > 1.0 ? 1.0 : p - i0;
            m = (uint8_t)lround(pk[i0] * (1.0 - t) + pk[i0 + 1] * t);
        } else for (uint32_t i = (uint32_t)p0; i < (uint32_t)p1 + 1 && i < n; i++) if (pk[i] > m) m = pk[i];
        out[c] = m;
    }
    return true;
}
// Its block peaks (the tempo's detection, main.cpp): nullptr while none (a cache without them: the 128 bins of the whole)
const uint8_t* audioDJPeaks(uint32_t* n, uint32_t* framesPerPeak, int deck) { DjSel sel_(deck);
    SmpSource *s = src1(g_djSrc1);
    if (!g_dj.loaded || !s) return nullptr;
    *framesPerPeak = kSmpBlockFrames;
    if (s->blockPeaks && s->blockPeakCount) { *n = s->blockPeakCount; return s->blockPeaks; }
    const uint32_t dn = s->djPkN.load();                                  // the loader's (djPeaksStep()): once a minute or all is read
    if (s->djPk && (dn >= s->djPkTotal || (uint64_t)dn * kSmpBlockFrames >= 60ull * (s->rate ? s->rate : 44100))) { *n = dn; return s->djPk; }
    return nullptr;
}
float audioDJGetLengthSeconds(int deck) { DjSel sel_(deck); return g_dj.rate ? (float)g_dj.frames / (float)g_dj.rate : 0.0f; }

// A real scratch: the joystick sets the deck's speed and direction on the sounding voice (GrvEP had to re-trigger
// 150 ms windows, AMY having no live playhead). Same scale as GrvEP — DJ_SCRATCH_MAX_STEP_SEC of track per 10 ms tick
// at full deflection — capped at kScratchMaxSpeed so the stream can keep up.
void audioDJScratchNudge(float jx, int deck) { DjSel sel_(deck);
    if (!g_dj.loaded || !g_dj.playing || g_dj.stuttering) return;
    if (fabsf(jx) <= DJ_SCRATCH_DEADZONE) return;
    float v = jx * (DJ_SCRATCH_MAX_STEP_SEC / 0.010f);      // track seconds per real second, signed
    float a = fabsf(v);
    a = a < 0.05f ? 0.05f : (a > kScratchMaxSpeed ? kScratchMaxSpeed : a);
    const int32_t tune = djTune(a);
    const bool rev = v < 0.0f;
    if (g_dj.scratching && tune == g_dj.scratchTune && rev == g_dj.scratchRev) return;   // nothing new: no command
    g_dj.scratching = true;
    g_dj.scratchTune = tune;
    g_dj.scratchRev = rev;
    djSendBlob();
}

void audioDJScratchEnd(int deck) { DjSel sel_(deck);
    if (!g_dj.scratching) return;
    g_dj.scratching = false;
    if (g_dj.playing) { djPos(); djSendBlob(); }
}

void audioDJSetGrainAmount(float amount01, int deck) { DjSel sel_(deck); g_dj.grain = amount01 < 0.0f ? 0.0f : (amount01 > 1.0f ? 1.0f : amount01); }
float audioDJGetGrainAmount(int deck) { DjSel sel_(deck); return g_dj.grain; }

// A stutter length in frames, clamped to config.h's DJ_STUTTER_* range.
static uint32_t djStutterFrames(float sec) {
    sec = sec < DJ_STUTTER_MIN_SEC ? DJ_STUTTER_MIN_SEC : (sec > DJ_STUTTER_MAX_SEC ? DJ_STUTTER_MAX_SEC : sec);
    const uint32_t len = (uint32_t)(sec * (float)g_dj.rate);
    return len < DJ_STUTTER_MIN_FRAMES ? DJ_STUTTER_MIN_FRAMES : len;
}

void audioDJSetStutterParams(float lengthSec, float smooth01, float rate, bool reverse, int deck) { DjSel sel_(deck);
    smooth01 = smooth01 < 0.0f ? 0.0f : (smooth01 > 1.0f ? 1.0f : smooth01);
    rate = rate < 0.25f ? 0.25f : (rate > 4.0f ? 4.0f : rate);
    const bool restart = fabsf(lengthSec - g_dj.stutLenSec) > 0.03f * (g_dj.stutLenSec > 0.0f ? g_dj.stutLenSec : 1.0f)
                         || fabsf(smooth01 - g_dj.stutSmooth) > 0.04f;
    const bool live = fabsf(rate - g_dj.stutRate) > 0.005f || reverse != g_dj.stutRev;
    g_dj.stutLenSec = lengthSec;
    g_dj.stutRate = rate;
    g_dj.stutRev = reverse;
    if (restart) g_dj.stutSmooth = smooth01;
    if (!g_dj.stuttering || !g_dj.playing) return;
    if (restart) {                                          // new loop region: restart it from the same start point
        g_dj.stutterLen = djStutterFrames(g_dj.stutLenSec);
        if (g_dj.stutterPos + g_dj.stutterLen >= g_dj.frames) g_dj.stutterLen = g_dj.frames - g_dj.stutterPos - 1;
        djStart();
    } else if (live) {
        djSendBlob();                                       // tune / direction on the sounding voice
    }
}

// Loops a short BPM-synced window at the playhead (the pad's region loop) until released; then resumes from where
// the stutter started, as GrvEP did.
void audioDJStutterStart(float bpmForSync, int deck) { DjSel sel_(deck);
    if (!g_dj.loaded || !g_dj.playing || g_dj.stuttering || !g_dj.rate) return;
    if (bpmForSync < 1.0f) bpmForSync = 1.0f;
    const uint32_t len = djStutterFrames(g_dj.stutLenSec > 0.0f ? g_dj.stutLenSec : 60.0f / bpmForSync / 4.0f);
    if (len + 2 >= g_dj.frames) return;
    uint32_t p = djPos();
    if (p + len >= g_dj.frames) p = g_dj.frames - len - 1;
    g_dj.scratching = false;
    g_dj.stuttering = true;
    g_dj.stutterPos = p;
    g_dj.stutterLen = len;
    djStart();
}

void audioDJStutterEnd(int deck) { DjSel sel_(deck);
    if (!g_dj.stuttering) return;
    g_dj.stuttering = false;
    g_dj.pos = g_dj.stutterPos;
    if (g_dj.playing) djStart();
}

bool audioDJIsStuttering(int deck) { DjSel sel_(deck); return g_dj.stuttering; }

// 2026-12-01: each deck's level (its volume x the crossfader, 0..1.5) and its DJ filter (-1 low-pass .. 0 off .. +1 high-pass), applied
// on the sounding voice at once; a loop of `beats` beats from the playhead (0: off; the stutter's window, at the shared tempo).
void audioDJSetGain(float gain, int deck) { DjSel sel_(deck); g_dj.gain = gain < 0.0f ? 0.0f : (gain > 1.5f ? 1.5f : gain); if (g_dj.playing) djSendBlob(); }
void audioDJSetFilter(float pos, int deck) { DjSel sel_(deck); g_dj.filt = pos < -1.0f ? -1.0f : (pos > 1.0f ? 1.0f : pos); if (g_dj.playing) djSendBlob(); }
void audioDJLoop(float beats, float bpmNow, int deck) {
    DjSel sel_(deck);
    if (beats <= 0.0f) { if (g_dj.stuttering) { g_dj.stuttering = false; djPos(); g_dj.pos = g_dj.stutterPos; if (g_dj.playing) djStart(); } return; }
    if (!g_dj.loaded || !g_dj.playing || !g_dj.rate) return;
    const uint32_t len = (uint32_t)(60.0f / (bpmNow < 1.0f ? 1.0f : bpmNow) * beats * (float)g_dj.rate);
    if (len + 2 >= g_dj.frames) return;
    uint32_t p = g_dj.stuttering ? g_dj.stutterPos : djPos();
    if (p + len >= g_dj.frames) p = g_dj.frames - len - 1;
    g_dj.scratching = false; g_dj.stuttering = true; g_dj.stutterPos = p; g_dj.stutterLen = len; g_dj.stutSmooth = 0.05f; g_dj.stutRate = 1.0f; g_dj.stutRev = false;
    djStart();
}
uint32_t audioDJPosFrames(int deck) { DjSel sel_(deck); return djPos(); }
uint32_t audioDJRate(int deck) { DjSel sel_(deck); return g_dj.rate; }
// MODE_USB support (see audio_engine.h): the loader task is the only background SD user left.
bool audioDJStreamActive() { return g_djDeck[0].playing || g_djDeck[1].playing; }
bool audioDJJobBusy() { return smpLoaderBusy(); }
void audioDJCloseFiles() { smpCloseFiles(); }
void audioDJForceQuiesce() { if (smpLoaderBusy()) g_abortConv = true; }

// ==================== THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07; 16 kHz since 2026-12-20: GRV_ECO_SR) ====================
// The owner: "je ne veux pas 2 versions [...] mais régler le mode eco dans les paramètres audio quality". The engine's rate is a
// variable (engine/dsp/config.h: sc::set_sample_rate(), Braids' and Plaits' tables with it), FM1 / FM2 have a host per rate
// (src/felucca_host_eco.c), every coefficient here comes from audioRateCoeffs(). A change stops the blocks (silence), reloads every
// engine's graph (new instances: their coefficients are computed at their creation), the master FX's modules, the FM instruments,
// and clocks the output at the rate. What a mode sends at its entry (T303's sound, the synth's shape...) is sent again at the next
// entry; the drums cooked at boot keep their rate (the sampler resamples them).
void metalRate();
void audioRateCoeffs() {
    kDcPoleQ15 = (int32_t)lroundf(srPole(32721.0f / 32768.0f) * 32768.0f);
    kDuoRamp = srK(0.003f);
    kDuoLoK = srK(1.0f - 0.9650f); kDuoHiK = srK(1.0f - 0.7006f);
    kInHpPole = srPole(0.99149f);
    kGtUp = srK(0.045f); kGtDownPole = srPole(0.99962f);
    kGtOpen = srK(0.0225f); kGtClose = srK(0.00038f);
    kDrvPeakRel = 1.0f - expf(-1.0f / (0.4f * (float)kSampleRate));
    kDrvPeakRel8 = 1.0f - expf(-8.0f / (0.4f * (float)kSampleRate));
    kDrvRmsK = 1.0f - expf(-1.0f / (0.25f * (float)kSampleRate));
    kDrvSplitOv = 1.0f - expf(-6.2831853f * 720.0f / (float)kSampleRate);
    kDrvSplitDs = 1.0f - expf(-6.2831853f * 1000.0f / (float)kSampleRate);
    kDrvW = 1.0f - expf(-6.2831853f * 1500.0f / (float)kSampleRate);
    kGate2ms = 1.0f - expf(-1.0f / (0.002f * (float)kSampleRate));
    kGate3ms = 1.0f - expf(-1.0f / (0.003f * (float)kSampleRate));
    kLimAttack = 1.0f - expf(-1.0f / (0.0001f * kSampleRate));
    kLimRelease = 1.0f - expf(-1.0f / (0.08f * kSampleRate));
    kSirDlyLen = (uint32_t)kSampleRate / 2;
    for (int i = 0; i < 4; i++) { kSirCombLen[i] = sr44(kSirCombMax[i]); kSirApLen[i] = sr44(kSirApMax[i]); }
    g_sirDlyW = 0; for (int i = 0; i < 4; i++) { g_sirCombI[i] = 0; g_sirApI[i] = 0; }
    g_sirDlySmp = 375.0f * (float)kSampleRate / 2000.0f;
    if (g_sirMem) { size_t n = kSirDlyMax; for (int c = 0; c < 4; c++) n += (size_t)kSirCombMax[c] + (size_t)kSirApMax[c]; memset(g_sirMem, 0, n * 2); }
    g_fxStepRate = g_fxClockBpm / 15.0f / (float)kSampleRate;
    metalRate();
}
int audioSampleRate() { return kSampleRate; }
namespace { void feRateSwitch(bool toEco); bool rackLoad(); }
// An engine shut down for a rate change, started again on the arena: its shutdown() gives its command ring back to the heap (the
// engine's change of 2026-12-09), only init() takes it again (the registry's types stay: init's builtin ones are refused as duplicates).
static bool rateRestart(Engine &e, int nv) { e.shutdown(); return e.init(Memory{&g_arena, &g_arena}, nv); }
static void rateOk(bool &ok, bool part, const char *name) { if (!part) { ok = false; Serial.printf("[ECO] %s: reload failed\n", name); } }
bool audioSetSampleRate(int sr) {
    sr = sr < 44100 ? GRV_ECO_SR : 44100;   // (ECO: any rate under 44.1 kHz asked, e.g. a test's old 32000)
    if (!audioReady) { g_bootRate = sr; return true; }   // (the boot: audioInit() starts at it)
    if (sr == kSampleRate) return true;
    // the blocks silent: wait for the audio task to have seen it (a block in progress finishes first)
    g_rateHold.store(true, std::memory_order_release);
    bool offline = false;
#ifdef SIMULATOR
    offline = g_simOfflineAudio;   // (the test runner renders on this thread: nothing in progress)
#endif
    if (!offline) {
        const uint32_t seen = g_rateHoldSeen.load(std::memory_order_acquire);
        for (int i = 0; i < 200 && g_rateHoldSeen.load(std::memory_order_acquire) - seen < 2; i++) delay(1);
    }
    bool ok = true;
    sc::set_sample_rate(sr);
    audioRateCoeffs();
    if (g_feInit) feRateSwitch(sr == GRV_ECO_SR);
    {
        std::unique_lock<ArenaLock> lk(g_arenaMtx);
        if (g_mainReady) { GraphDesc &g = scratchGraph(); rateOk(ok, rateRestart(g_mainEngine, kMainVoices) && buildMainGraph(g) && g_mainEngine.load(g, kMainVoices) == Err::Ok, "main"); }
        if (g_t303Role.ready) { GraphDesc &g = scratchGraph(); rateOk(ok, rateRestart(*g_t303Role.ptr, g_t303Role.nvoices) && buildT303Graph(g, g_t303Role.ptr->registry()) && g_t303Role.ptr->load(g, g_t303Role.nvoices) == Err::Ok, "T303"); }
        if (g_modRole.ready) { GraphDesc &g = scratchGraph(); rateOk(ok, rateRestart(*g_modRole.ptr, g_modRole.nvoices) && buildModularGraph(g, g_modRole.ptr->registry()) && g_modRole.ptr->load(g, g_modRole.nvoices) == Err::Ok, "mod"); }
        if (g_dxRole.ready) { GraphDesc &g = scratchGraph(); rateOk(ok, rateRestart(*g_dxRole.ptr, g_dxRole.nvoices) && buildDxGraph(g, g_dxRole.ptr->registry()) && g_dxRole.ptr->load(g, g_dxRole.nvoices) == Err::Ok, "DX7");
                              std::lock_guard<std::mutex> dl(g_dxCtl); g_dxHeld = 0; dxSendPatch(); }
        // the master FX's modules, made again at the rate (their settings: main.cpp's audioRateResync() sends them again)
        Module **fx[] = {&g_fxReverb, &g_fxChorus, &g_fxDelayMod, &g_fxEq3, &g_fxPhaser, &g_fxCombL, &g_fxCombR, &g_fxFoldL, &g_fxFoldR,
                         &g_fxShifter, &g_fxComp, &g_fxFlanger};
        const int fxType[] = {T_REVERB, T_CHORUS, T_DELAY, T_EQ3, T_PHASER, T_COMB, T_COMB, T_SHAPER_G, T_SHAPER_G, T_SHIFTER, T_COMP, T_FLANGER};
        for (Module **m : fx) if (*m) { destroy_module(g_arena, *m); *m = nullptr; }
        Memory mem{&g_arena, &g_arena};
        for (int i = 0; i < (int)(sizeof fx / sizeof fx[0]); i++) { *fx[i] = fxCreate(fxType[i], mem); rateOk(ok, *fx[i] != nullptr, "fx"); }
    }
    if (g_rackEng && g_rackReady.load()) {
        { std::unique_lock<ArenaLock> lk(g_arenaMtx); rateOk(ok, rateRestart(*g_rackEng, SYNTH_MAX_VOICES), "rack init"); g_rackTrBpm = 0; }
        g_rk->haveLast = false;
        std::lock_guard<std::mutex> lk(g_rackCtl);
        rateOk(ok, rackLoad(), "rack");
    }
    // the Pads engine (drums, samples, STONE, DJ, GRANU...) is not made again: its voices take the rate at each start (the sample's
    // own rate over the output's), and its streams are the card loader's (a reload under the loader's reads would free their rings)
    if (g_padsReady) padsSetParam(PADS_STOP, 1);
    audio_out_set_rate(sr);
    g_rateHold.store(false, std::memory_order_release);
    return ok;
}

uint32_t audioCmdDrops() { return g_cmdDrops.load(std::memory_order_relaxed); }   // (proposition 13; g_cmdDrops: beside padsSetBlob())

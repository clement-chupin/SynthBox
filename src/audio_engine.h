#pragma once
#include "config.h"
#include "grv_sd.h"

// Core
void audioInit();
// The sequencers' patterns (TRIBE, TRIG, ALEA, SIREN, METAL, MACHINE, BEAT, DRUMS2, POLY, the automation): cut from a PSRAM reserve taken
// at boot (audio_engine.cpp's kModePool), never freed; past it the PSRAM left, never the internal RAM; nullptr: none.
void *audioModeMem(size_t n);
size_t audioModeMemUsed();
// Renders `frames` interleaved stereo samples: every engine, the strum voices, the master
// FX chain and limiter — the final output. Called by the audio output for every block
// (audio_engine.cpp's audioOutRender(), handed to audio_out_start()) and by the headless
// test runner (simulator/sim_test.cpp).
extern "C" void audioEngineRenderBlock(int16_t *stereo, int frames);
void audioAllNotesOff();
void audioNoteOn(uint8_t note, float velocity);
void audioNoteOff(uint8_t note);
void audioSetEnvelope(const EnvParams &env);
void audioSetPitchBend(float ratio);
void audioSetShape(SynthShape shape);
// Reads back the cutoff/resonance/FM-depth baseline audioSetShape() actually applies for
// this shape (kShapeTable, converted to the same Hz/1..4/0..1 conventions main.cpp's own
// pot formulas use) — lets a pot-dispatch site re-sync its own tracked value to the shape's
// real current state on a shape change, instead of snapping to the pot's unrelated absolute
// position on first touch. Any out-pointer may be null.
void audioGetShapeDefaults(SynthShape shape, float *cutoffHz, float *resonance, float *fmDepth);
void audioRestoreShapeFilter(SynthShape shape); // restore native filter after FX filter off
float audioLoad();         // the audio task's load, 0..1 of the block budget, over the last second (0: unmeasured)
// The second core (2026-12-07): FM1 / FM2, SIREN, METAL, MACHINE rendered on core 0 while core 1 renders the Engines
void audioDualCoreSet(bool on);   // off: all on the audio task again (to compare)
bool audioDualCore();
bool audioSideActive();   // the side render is in use now (on past 50 % of the block, off after a second under 42 %)
void audioSideLoadTake(int* avgPm, int* maxPm);
unsigned audioSideStackFree();                     // the 2nd core's task: stack bytes never used
float audioSideLoad();                             // the 2nd core's render, 0..1 of a block, over the last second   // the 2nd core's render per mille of a block, its average and worst since the last call
void audioFeVoiceMax(int part, int n);              // a part's most voices whatever the load (0: no limit; GENE's mono bass)
int  audioFeVoiceCap(int part);                   // FM1 (0) / FM2 (1): the voices it may sound now (lowered under load, up to 8)
void audioFeGovernTestLoad(int pm);               // tests: the load the voice governor sees, per mille (-1: measured)
void audioHeapReport();   // [HEAP] lines: every engine heap's use, high water and size
const char *audioBootError();   // "" or the first part that failed in audioInit() (DIAG shows it, and a popup at boot)
void psramMark(const char *stage);   // [PSRAM] free / largest block after a start stage (serial)
// MONO (PARAM's CANAUX, 2026-12-27): the mix folded to (L + R) / 2 and everything after it on one channel (less CPU; HWV2's
// speaker, which plays the left channel, then gets the right one too)
void audioSetMonoOut(bool on);
bool audioMonoOut();
void audioSetVolume(float vol);
// ==================== MASTER mode's mixer ====================
// Each sound source's own gain (main.cpp's MODE_MASTER), on top of its fixed make-up (kRackGain, kFm1Level...) and of
// the volumes. SYNTH = the main engine, the ambient / modular voice and the strum plucks; DRUMS = the drum pads (DRUMS,
// OMNI's beat, FM1's generated kits); SAMPLES = every SD sample (SAMPL, SAMPS, STONE, GRANU, BREAK, DJ, FM1's
// SD kits). DRUMS and SAMPLES share the Pads engine: their gain goes into the pads' own gains (a ringing sample
// follows at its next re-send), the others are scaled after their render.
// FM2 (2026-11-27): the Felucca host's second part; SIREN: MODE_SIREN's dub siren and its own delay / reverb.
enum MixBus : uint8_t { MIX_SYNTH, MIX_DRUMS, MIX_SAMPLES, MIX_303, MIX_FM1, MIX_FM2, MIX_RACK, MIX_SIREN, MIX_COUNT };
void  audioSetBusGain(int bus, float gain);   // linear, 0 (mute) .. 4 (+12 dB)
float audioBusPeak(int bus);                  // the source's peak since the last call, 0..1 of full scale
// ==================== SIREN (MODE_SIREN) ====================
// The dub siren's voices (4) and its bus's own feedback delay and reverb (audio_engine.cpp's "SIREN" section).
struct SirenParams {
    float baseNote;      // the oscillator's lowest pitch, MIDI semitones (fractional)
    uint8_t wave;        // 0 SINE 1 TRI 2 SAW 3 SQUARE
    uint8_t lfoShape;    // 0 SINE 1 TRI 2 SQUARE 3 RAMP UP 4 RAMP DOWN 5 S&H
    float lfoHz;
    float lfoDepth;      // semitones the LFO raises the pitch, at its top
    float sweep;         // semitones per second the pitch rises (falls < 0) while held
    float attackMs, releaseMs;
    float drop;          // semitones the pitch falls over the release
    float level;         // 0..1
    float send;          // 0..1 into the delay
};
void audioSirenSet(uint8_t voice, const SirenParams &p, bool gate, bool trigger = false);   // voice 0..3: its parameters, the gate (off: the release); trigger: start again
void audioSirenJoy(float bendSemis, float lfoMul);                     // the joystick: a bend of every voice, the LFOs' speed
void audioSirenFx(float delayMs, float feedback, float tone, float reverb);   // the bus's delay (20..990 ms, feedback 0..1.1), tone 0..1, reverb 0..1
void audioSetQuality(uint8_t q);                                      // 0 ECO 1 NORMAL 2 HAUTE (MODE_PARAM): ECO drops the siren's reverb
// ECO's rate: 16 kHz since 2026-12-20 (the owner: "je veux que le paramètre de qualité ECO soit à environ 16 kHz"; 32 kHz before)
#define GRV_ECO_SR 16000
// The audio's rate (2026-12-07): 44100, or GRV_ECO_SR for ECO (main.cpp's qSampleRate()). Before audioInit() it only notes the rate to
// start at; after, every engine is reloaded at it (~0.1 s of silence; false: a part failed to load). audioSampleRate(): the current one.
bool audioSetSampleRate(int sr);
int audioSampleRate();
int  audioSirenSounding();                                             // voices sounding (tests)
// ==================== METAL (MODE_METAL) ====================
// SOPHIE, a metallic FM percussion synth (Matt Estela's Sophie for Schwung, MIT, src/metal_sophie.inc): 16 pads, each its patch,
// 6 voices; on the DRUMS bus. Fields and ranges as the original's.
#define METAL_PADS 16
#define METAL_ENGINE_PADS 56   // + MPC's cymbals (16..20, their damped 21..23), POLY's (24..31), played as pads 0..7: their own patches, METAL's kept;
                               // MPC's 4 charleys' own (32..43: each its open, release and damped sound, independent of the others), MPC's 2nd cymbal set (48..51, damped 52..55)
enum MetalModel : uint8_t { METAL_FUSE, METAL_STACK, METAL_SPLIT, METAL_SHARD, METAL_PIPE, METAL_BOOM, METAL_KICK, METAL_MODELS };
struct MetalPatch {
    int   model;                     // MetalModel
    float tune;                      // -24..24 semitones
    float color, metal, feedback;    // 0..100
    float sweep;                     // -100..100
    float decay;                     // 0.03..4 s (the audible duration)
    float crush, drive, level;       // 0..100
    float cutoff, resonance;         // 0..100
    int   filter_type;               // 0 LPF 1 HPF 2 NOTCH 3 DJ 4 BPF
    float ring_time;                 // 0.5..30 ms
    float ring_feedback;             // 0..95
    float ring_mix, ring_tone;       // 0..100
    float metal_decay;               // 0..2000 ms (0: the original contour)
    int   feedback_mode;             // 0 RAW 1 SMOOTH
    int   tail_mode;                 // 0 HIT 1 LIVE
};
void audioMetalSetPad(uint8_t pad, const MetalPatch &p);              // a pad's patch (a ringing LIVE tail follows it)
void audioMetalHit(uint8_t pad, float velocity, float tuneOfs = 0.0f, float decayMul = 1.0f);   // a hit (note 36 + pad)
void audioMetalSetPadHold(uint8_t pad, float sus, float sec, bool keep = false);   // a pad's voices stop falling at sus (0 off), then fade over sec; its choke ends them; keep: given up last until then
void audioMetalChoke(uint8_t pad, float fadeMs);   // the pad's sounding voice faded out over fadeMs (a hi-hat closed)
int  audioMetalSounding();                                            // voices sounding (tests)
float audioMetalPadAmp(uint8_t pad);                                  // the loudest envelope sounding that engine pad (tests)
// ==================== MACHINE (MODE_MACHINE) ====================
// Drums synthesized from scratch (src/machine_dsp.inc): 16 models in three families (analog, FM, physical), 16 pads, 6 voices; DRUMS bus.
#define MACHINE_PADS 16
#define MACHINE_MODELS 16
struct MachinePatch {
    int   model;           // 0..15 (machine_dsp.inc's table)
    float tune;            // -24..24 semitones
    float decay;           // 0.02..4 s
    float level;           // 0..100
    float tone, noise, punch, drive;   // 0..1
};
void audioMachineSetPad(uint8_t pad, const MachinePatch &p);
void audioMachineHit(uint8_t pad, float velocity, float tuneOfs = 0.0f, float decayMul = 1.0f);
void audioMachineChoke(uint8_t pad, float fadeMs);
int  audioMachineSounding();
// ACOUSTIC (src/acoustic_dsp.inc, 2026-12-22): DRUMS2's realistic drums, modal synthesis; a patch is a MachinePatch (its fields' meaning:
// the .inc's header). Pads 0..15 DRUMS's, 16..31 DRUMS2's.
#define ACOU_PADS 32
#define ACOU_MODELS 12
void audioAcouSetPad(uint8_t pad, const MachinePatch &p);
void audioAcouHit(uint8_t pad, float velocity, float tuneOfs = 0.0f, float decayMul = 1.0f);
void audioAcouChoke(uint8_t pad, float fadeMs);
int  audioAcouSounding();
// SERUM (src/serum_dsp.inc): its notes, its patch (SE_NP values 0..1, src/serum_params.h), the joystick (bend in semitones, wheel 0..1)
void audioSerumNote(uint8_t note, uint8_t vel, bool on);
void audioSerumAllOff();
// ONDE (src/onde_dsp.inc, 2026-12-31): its notes, its patch (OD_NP values 0..1, src/onde_params.h), the joystick (bend, more fold)
void audioOndeNote(uint8_t note, uint8_t vel, bool on);
void audioOndeAllOff();
void audioOndeSetPatch(const float *p);
void audioOndeSetParam(int i, float v);
void audioOndeJoy(float bendSemis, float wheel);
int  audioOndeSounding();
void audioOndeSetCap(int n);
int  audioOndeCap();
int  audioOndeMaxVoices();
const int8_t *audioOndeScope();   // [2][128]: the newest voice's cycle, x100: folded / out of the filter (null: not yet)
void audioOndeLive(float out[4]); // fold, offset, warp, width as the voice has them now
// ---- the tracks' cache (2026-12-27, src/freeze.inc; its policy: src/freeze_ui.inc) ----
enum { FRZ_U_FM1, FRZ_U_DX7, FRZ_U_RACK, FRZ_U_SERUM, FRZ_U_SIREN, FRZ_U_DRUMS, FRZ_U_ONDE, FRZ_UNITS };
enum { FRZ_NONE, FRZ_CAPTURING, FRZ_READY, FRZ_PLAYING, FRZ_FAILED, FRZ_BUSY };   // BUSY: a command not taken yet
enum { FRZF_NONE, FRZF_STEREO, FRZF_CHANGED };                                    // a capture's failure: two sides (again in stereo), the track's gain / other sounds
bool audioFrzCapture(int unit, uint32_t frames, bool stereo);   // record the unit's next `frames`; false: no memory
bool audioFrzPlay(int unit);                                     // the loop instead of the engine (12 ms fade)
bool audioFrzLive(int unit);                                     // the engine again (the loop kept: READY)
bool audioFrzDrop(int unit);
bool audioFrzSeek(int unit, uint32_t pos);
bool audioFrzPos(int unit, uint32_t *pos, uint32_t *us, uint32_t *len);   // its place (frames) at micros() *us
int  audioFrzState(int unit);
int  audioFrzFail(int unit);
bool audioFrzHeard(int unit);
int  audioFrzKB();
void audioFrzService();
bool audioFrzGiveBack();     // memory needed: the loops not heard freed at once (true: try again), the others asked back
bool audioFrzMemAsked();
int  audioLoadFast();        // the render's load now, per mille (smoothed over ~50 ms; the runner's govload)
void audioSerumSetPatch(const float *p);
void audioSerumSetParam(int i, float v);
void audioSerumJoy(float bendSemis, float wheel);
int  audioSerumSounding();
void audioSerumSetCap(int n);   // the load governor (feVoiceGovern(): 2 at least; the quietest voices past it fade out)
int  audioSerumCap();
int  audioSerumMaxVoices();
int  audioAcouCostUs();    // (ACOUSTIC's render, us a block since the last call: the bridge's accost; 0 off the board)
int  audioSerumCostUs();   // (its render's cost, us a block since the last call: the bridge's secost; 0 off the board)
void audioAcouSetCap(int n); int audioAcouCap(); int audioAcouMaxVoices();   // the load governor's (feVoiceGovern())
// ==================== FELUCCA / BAUD ====================
// MODE_FELUCA ("FM1": the Felucca-Engines, felucca/, Baud Girl's VA presets and GrvEP's own, src/fm1_bank.inc): one host,
// felucca_host.h for the bank and knob descriptors (read-only there); these post to it (audio thread).
void audioFeOpen(bool open);                  // the mode is open (rendered) / closed (its voices stop)
// part: the host's part, 0 = FM1, 1 = FM2 (2026-11-27: two instruments at once, each its own track in MASTER)
bool audioFeLoadedIs(int inst, bool hold, int part);   // the instrument part `part` was last asked to load
void audioFeLoad(int inst, bool hold = false, int part = 0);   // instrument 0..127 of the bank (fe_inst_*); hold: OMNI's continuous chords
void audioFeNoteOn(uint8_t note, float vel, int part = 0);
void audioFeNoteOff(uint8_t note, int part = 0);
void audioFeAllOff(int part = 0);               // -1: both parts
void audioFeKnob(int k, int value, int part = 0);   // knob 0..3, in its own range (fe_knob_range)
int  audioFeKnobValue(int k, int part = 0);
void audioFeKnobsPlay(const int v[4], bool on, int part = 0);   // RAND: these K1-K4 played, the knobs' values kept; false: back to them
void audioFeJoy(float x, float y, int part = 0);
// FM2 = DX7 (2026-12-11): part 1 of the audioFe*() calls plays the DX7 engine; the bank and K1-K4's names for the UI.
int  audioDxCount();
const char *audioDxName(int i);
int  audioDxAlgo(int i);
const char *audioDxKnobLabel(int k);
void audioDxKnobRange(int k, int *mn, int *mx);
int  audioDxFind(const char *name);   // the first patch whose name starts so (0 if none)   // the joystick alone: x -1..1 = pitch bend +-2 semitones, y -1 (up) .. 1 = filter open .. closed
// The T303 engine's own level (303S / I303 and GEST's 303 track), apart from audioSetVolume()'s: a 303 mode's P1 must not move
// the drums playing with it (the owner, 2026-11-02). < 0 = follow audioSetVolume().
void audioSetT303Volume(float vol);
void audioSetFilter(float cutoffHz, float resonance);
void audioSetAllFilters(float cutoffHz, float resonance); // LPF on synth + all sample/seq oscs (0=open)
void audioSetAllFiltersT(float cutoffHz, float resonance, uint8_t filterType); // same but with explicit filter type
void audioSetFilterFreq(float cutoffHz, float resonance); // update cutoff/reso only — no filter_type (no state reset)
void audioSetFmParams(float depth, float cutoffHz, float resonance);
void audioSetFmDepth(float depth);  // feedback only for SHAPE_SAW_FM (ALGO), no filter reset
void audioStopAllSamples();  // velocity=0 on all PCM oscillators (call when leaving sample/seq mode)

// Effects (bus 0)
void audioSetReverb(float level, float liveness, float damping, float xover_hz);
void audioSetChorus(float level, float lfo_freq, float depth);
// FLANGER FX: previously routed through AMY's config_chorus() — confirmed dead, since
// nothing in this build's render path (audioEngineRenderBlock()) ever calls AMY's own
// render/mix functions any more (replaced entirely by the new engine — see that
// function's own comment). Now a real engine Flanger module instance. max_delay_ms is
// remapped onto the module's actual safe delay-line room (~22ms, see its own init())
// rather than passed through 1:1 — the UI's 5-100ms range would otherwise send delay
// requests past the physical buffer, which DelayLine::read()'s single-wrap correction
// does not bounds-check (a real out-of-bounds read, not just a sound artifact).
void audioSetFlanger(float level, float lfo_freq, float depth, float max_delay_ms, bool on);
void audioSetDelay(float level, float delay_ms, float feedback, float filter_coef);
// RES FX (fxList slot 13, "the original ResEcho"): own Delay module instance, separate
// from DELAY's (slot 5) — same signature/semantics as audioSetDelay() but must not
// share its state, matching this project's existing "the two sound genuinely
// different, not a redundant rename" intent (see fxList[]'s own comment on RES).
void audioSetResDelay(float level, float delay_ms, float feedback, float filter_coef);
// RESECHO FX: a SEPARATE delay+resonant-filter-in-feedback engine (not shared with
// the plain DELAY FX above). wild (0..1) tames or unleashes THIS engine's own
// resonance/feedback (0=gentle, 1=full experimental) — see audioSetResoEcho()'s own
// comment in audio_engine.cpp for why this isn't a blend with a second engine.
void audioSetResoEcho(float level, float feedback, float damp, float wild, float delay_ms, bool on);
// DRIVE FX: consolidated distortion — one bus-0 saturation engine, 4 selectable
// algorithms (type: 0=Overdrive gentle tanh, 1=Distort harder saturating
// exponential, 2=Fuzz hard clip, 3=Destrukt foldback), sharing the same
// drive/tone/level trio so switching character doesn't require new knob settings.
// Replaces the old separate audioSetOverdrive()/audioSetDistortion() (each was a
// single-algorithm, filter-sweep-only FX) — see audio_engine.cpp for the rationale.
void audioSetDrive(float drive, float tone, float level, uint8_t type, bool on);
void audioSetEq(float low, float mid, float high);  // 3-band EQ: 1.0=flat, >1 boost, <1 cut
void audioSetWavefold(float gain);  // global wavefold on bus 0: 1.0=dry, >1 folds (gain = 1/threshold)
// Global "ladder"-style resonant LPF on bus 0 (FX FILT, Typ=LADDER): a custom 4-pole
// one-pole cascade with tanh-saturated feedback + per-stage saturation, giving a
// nonlinear, self-compressing rolloff — AMY's own filter types are plain linear
// biquads with no such character (see amy.c's bus-0 processing block for the DSP).
// resonance has no hard ceiling (tanh keeps the loop stable at any gain); ~0-6 is
// the useful range, higher self-oscillates harder.
void audioSetLadderFilter(float cutoffHz, float resonance, bool on);
// FILT FX, Typ=LPF/HPF/BPF: a genuine bus-0 filter, applied in FX activation order
// alongside RESECHO/DRIVE/etc. (see audioSetFiltBus()'s own comment in
// audio_engine.cpp). type: 0=LPF, 1=HPF, 2=BPF.
void audioSetFiltBus(float cutoffHz, float resonance, uint8_t type, bool on);


// Milliseconds of audio rendered since boot: the clock to schedule sound against (it
// advances with the audio itself, unlike millis()).
uint32_t audioClockMs();

// Order the master FX chain runs in: fxList[] indices, first-activated first (main.cpp's
// fxOrderList[]). An active FX missing from the list still runs, after the listed ones.
void audioSetFxOrder(const uint8_t *fxIdx, uint8_t count);
// The FX library (2026-12-19): rack FX module k (rack.h's MOD_*) on GrvEP's master chain, the rack's values v[0..nv); false: no room
size_t audioArenaLargestFree();   // the engines' shared arena: its largest free block (bytes)
bool audioLibFxSet(int k, int rackType, const float *v, int nv, bool on);

// ---- The FX grid's 4x4 (2026-11-16, audio_engine.cpp "Master FX chain, part 3") ----
// The tempo the synced FX (TREMOLO, SLICER, DUCK) follow, and the shared sequencer's step (0..15) they re-align on.
void audioFxClock(float bpm);
void audioFxStepSync(int step);
void audioSetDelayType(float level, float delay_ms, float feedback, uint8_t type, bool on);   // 0 CLEAN 1 TAPE 2 RESO
void audioSetCrush(float bits, float down, float mix, bool on);         // bits 2..16, a sample held `down` samples
void audioSetTape(float wow, float flutter, float age, float mix, bool on);
void audioSetTremolo(float periodSteps, float depth, uint8_t shape, uint8_t mode, bool on);   // shape SIN TRI SQR; mode TREM PAN
void audioSetSlicer(float sliceSteps, uint8_t pattern, float depth, float len, bool on);
void audioSetDuck(float periodSteps, float depth, float release, bool on);
void audioSetPhaser(float mix, float rateHz, float depth, float feedback, bool on);
void audioSetReso(float note, float feedback, float damp, float mix, bool on);
void audioSetEqMidF(float hz);
void audioSetRingMode(uint8_t mode);                  // 0 ring, 1 shift up, 2 shift down
void audioSetCompExtra(float releaseMs, float makeupDb);
void audioSetFlangerFb(float fb);

// RINGMOD FX: multiplies bus 0 by a sine carrier. mix 0=dry, 1=fully ring-modulated.
void audioSetRingmod(float freqHz, float mix, bool on);
// COMPRESSOR FX: feedforward peak envelope follower, linked stereo. threshold is
// linear (bus headroom, not dBFS); ratio 1.0=no compression, higher=more limiting.
void audioSetCompressor(float threshold, float ratio, bool on);

// Preview: aborts any in-progress load, loads file into preview preset and plays.
void audioLoadAndPlay(const char* path, uint16_t preset, float vel);

// Load error codes — set per key when a background load fails.
#define KEY_ERR_NONE    0
#define KEY_ERR_ALLOC   1   // pcm_load / ps_malloc returned NULL → PSRAM exhausted
#define KEY_ERR_FORMAT  2   // unsupported or corrupt file format
#define KEY_ERR_IO      3   // SD open / read failure
#define KEY_ERR_EMPTY   4   // the file holds no audio (0 bytes, or a WAV header alone: a recording never closed)

// Per-key RAM sample assignment for polyphonic playback.
// audioLoadKey: background load into key's dedicated preset (no autoplay).
// audioPlayKey: trigger playback on key's own oscillator (call after loaded).
// audioKeyLoaded: true once the background load completed successfully.
// audioKeyLoadStage: where the key's load is: KLS_NONE (no file asked), KLS_WAIT (not claimed yet), KLS_QUEUED (waits for another
// file's conversion), KLS_CONVERT (*pct 0..99), KLS_LOAD (its start read into memory), KLS_READY, KLS_FAILED (*err KEY_ERR_*).
enum : uint8_t { KLS_NONE, KLS_WAIT, KLS_QUEUED, KLS_CONVERT, KLS_LOAD, KLS_READY, KLS_FAILED };
uint8_t audioKeyLoadStage(uint8_t keyIdx, uint8_t* pct, uint8_t* err);
// audioKeyError: non-zero (KEY_ERR_*) if the last load for this key failed.
void audioLoadKey(const char* path, uint8_t keyIdx);
void audioPlayKey(uint8_t keyIdx, float vel);
void audioPlayKeyRev(uint8_t keyIdx, float vel); // play reversed sample (SS2 slots only; falls back to fwd)
// A key with its own pitch (semitones), decay (ms to -60 dB, 0 = none) and gain (x): SAMPS's pads.
void audioPlayKeyEx(uint8_t keyIdx, float vel, bool rev, float semis, float decayMs, float gainMul);
void audioStopKey(uint8_t keyIdx);           // send note-off for key's oscillator
void audioUnloadKey(uint8_t keyIdx);         // the key empty (MICRO's delete)
void audioSetSampleVolume(float v);          // 0.0–2.0; default 1.0
float audioSampleLevel();                    // a sample key's gain before the master volume (its base level x the sample volume x the SAMPLES bus)
float audioMasterVolume();                   // the master volume (g_masterVolume)
bool audioKeyLoaded(uint8_t keyIdx);
uint8_t audioKeyError(uint8_t keyIdx);
bool audioKeySourced(uint8_t keyIdx);
void audioTestReadFail(int n, int skip);   // tests: N of the sampler's card reads fail, after skip good ones
void audioTestLoadFail(int n);   // tests: the next N sample loads fail   // a file asked on the key (false: none, or the sources' table was full)
void audioPlayKeyWin(uint8_t keyIdx, float vel, float f0, float f1, bool loop, bool rev, float semis, float boost = 1.0f);   // MICRO: its window, loop, direction; boost: x1..x64 (a quiet take)
void audioKeyWin(uint8_t keyIdx, float vel, float f0, float f1, float from, bool loop, bool rev, float semis, float boost, bool trig, bool liveWindow = false);   // liveWindow (trig false): the window applies to the sounding key too
void audioKeysSetBus(uint8_t first, uint8_t n, uint8_t bus);   // the Pads bus those keys play on through audioKeyWin(): 0 dry, 3 the pitch shifter (MICRO)
void audioKeyPitchShift(float semis);         // the pitch shifter of bus 3: semitones, the duration kept (0: straight through)   // LOOP: from a point; trig false: live
void audioKeySliceMarks(uint8_t keyIdx, int n);   // LOOP: n equal slices' starts kept in memory (audioPlayKeyWin() keeps them)
bool audioKeyViewWave(uint8_t keyIdx, float f0, float f1, uint8_t* out128);                                 // its waveform (128 peaks)
float audioKeyPlayFrac(uint8_t keyIdx);   // where the sounding key plays (a fraction of its sample), -1: silent
float audioStonePlayFrac();              // where STONE's last sounding voice plays, -1: silent
uint32_t audioKeyLengthMs(uint8_t keyIdx);   // playback duration in ms (0 if unknown)
void audioClearAllKeys();  // abort pending loads and mark all keys unloaded
void audioKeysBorrow();    // FM1's SD kits take the keys: notes the files on them (once until the return)
void audioKeysReturn();    // gives them back: the noted files loaded again

// Drum pad samples (loaded once at init from .h files)
void audioPlayDrumPad(uint8_t col, float vel);

// ==================== RACK (MODE_RACK) ====================
// The RitualMachine's module rack (ritual/core/rack.h) on its own engine instance, created by the first
// audioRackEnter(). main.cpp edits the rack_t that audioRack() returns with the rack.h functions, then
// calls audioRackApply() (only the moved values are posted when the structure is the same).
#include "core/rack.h"
// The module's number among those of its type (1-based: "FL2"), as GrvEP's RACK screen names them (upstream dropped its rack_instance()
// for "7 FL" names, 2026-12-09's merge).
static inline int rack_instance(const rack_t *r, int slot) {
    int n = 0;
    for (int i = 0; i <= slot; i++) if (r->slot[i].type == r->slot[slot].type) n++;
    return n;
}
bool     audioRackEnter();            // false: the engine could not be created (PSRAM) — the mode stays silent
void     audioRackExit();
rack_t  *audioRack();                 // null until audioRackEnter() succeeded
#include "core/synth_params.h"
synth_params_t *audioRackParams();    // the Strings type's sound (P_STR_*, the amp envelope): edited like the rack, then audioRackApply()
bool     audioRackApply();
void     audioRackTick();             // from loop(): retries a refused reload, frees swapped-out graphs
bool     audioRackTakeFull();         // a deferred reload found no room (the rack stays silent): once per failure
uint8_t  audioRackRoute();   // the GrvEP modes placed in the rack: their buses out of the master mix (bit 0 FM1, 1 DX7, 2 DRUMS, 3 SIREN)
void     audioRackNoteOn(uint8_t note, float vel);
void     audioRackNoteOff(uint8_t note);
void     audioRackAllNotesOff();
void     audioRackGraphStats(int *nodes, int *edges);

// ==================== MICRO: the device's input (src/modes/micro.inc) ====================
extern "C" void audioInputBlock(const int16_t *stereo, int frames);   // the audio task: the codec's block, before rendering it
int      audioDxVoicesActive();               // the DX7 engine's voices sounding
int      audioDxVoiceCap();                   // its voices allowed now (audioDxVoiceMax(), lowered by the load governor)
void     audioDxVoiceMax(int n);              // the DX7's most voices (0: all), a new note stealing past it
void     audioInputUse(bool on);              // the UI: a mode / a recording uses the input now (else not processed, unless monitored / recorded)
void     audioInputSetMonitor(float gain);    // the input heard through the master FX (0 = off)
void     audioInputSetChannel(uint8_t ch);    // 0 left, 1 right, 2 both
void     audioInputSetTone(float hz);         // the monitor's low-pass against feedback (not on the recording), 0 = off
void     audioInputSetGate(float thr, float floorGain);   // MICRO's noise gate: threshold in samples (0 = off), the lowest gain (0..1)
void     audioInputSetGateAuto(float mult);   // the threshold at least the noise's RMS x mult (0: the fixed threshold alone)
void     audioInputNoiseScale(float k);       // the input's gain changed by k: the noise's estimate too
float    audioInputNoiseFloor();              // the noise's RMS as estimated (samples, after the gain)
float    audioInputNoise(bool gated);         // the input's RMS over the last second, in samples: before / after the gate (after the 60 Hz high-pass)
void     audioInputSetGain(float g);          // a digital gain after the codec's PGA (x1..x64): passive mics
// DUO (MODE_DUO): the two inputs as two mixer channels (audio_engine.cpp's "DUO" section)
void audioDuoSet(bool on);
void audioDuoChannel(int c, float vol, float filt, uint8_t kills);   // c 0 A 1 B; filt 0..1 (0.5 off); kills: 1 low 2 mid 4 high 8 all
void audioDuoXfade(float pos, int8_t momentary);                      // 0 A .. 1 B; momentary -1 / +1: held at A / B
int  audioDuoPeak(int c);
bool audioDuoShiftBegin();                          // DUO's time shift: its rings (false: no memory)
void audioDuoShiftEnd();
void audioDuoShiftMode(int c, uint8_t mode);        // 0 the input, 1 paused (silent, recorded), 2 delayed (the card's, recorded), 3 the input, recorded
int  audioDuoShiftTake(int c, int16_t* out, int n); // the recorded input, to the card
int  audioDuoShiftRoom(int c);                      // the read ring's room (0: a seek pending)
int  audioDuoShiftFill(int c);                      // read back, not played yet
void audioDuoShiftPut(int c, const int16_t* s, int n);
void audioDuoShiftSeek(int c);                      // the read ring emptied (a jump)
uint32_t audioDuoShiftGaps(int c);
uint32_t audioDuoShiftLost(int c);                 // the input lost (the write ring full)                  // samples lost / missing (the card too slow)
bool audioDuoHist(int c, float seconds, uint8_t* out, int bins);   // the screen's scrolling view: the last seconds, 0..255 = -48..0 dB
// LIGNES (MODE_LIGNES, 2026-12-27): the two inputs at once, each a line with its gain, its own FX and its level (audio_engine.cpp's
// "LIGNES" section). Its 16 cells of FX are audioLibFxSet()'s 16..31 (16 + line x 8 + k: line A's 8, then line B's).
void    audioLinesSet(bool on);
void    audioLinesLine(int c, float gainLin, float vol, float pan, bool mute);   // c 0 A 1 B: the digital gain (linear), level 0..2, balance -1..1
int     audioLinesPeak(int c, bool out);    // 0..32767 since the last call: the input after its gain / the line's output
uint8_t audioLinesClip();                   // bit per line: its input or its gain clipped since the last call
uint8_t audioLinesStereo();                 // bit per line: two different sides at its end
void audioInputScope(int16_t *out, int n);   // MICRO's oscilloscope: the input's last n samples (n <= 2048), oldest first
int      audioInputPeak();                    // 0..32767 since the last call
// The speaker's EQ and its calibration (MODE_HPCAL, 2026-12-14): SPK_EQ_BANDS peaking bands 125 Hz .. 11.3 kHz half an octave apart
#define SPK_EQ_BANDS 14
float audioSpkEqBandHz(int b);
float audioSpkEqResponseDb(const float* db, float hz);   // the EQ's response (dB) with those gains, at hz
void  audioSpkEqSet(const float* db, bool on);           // the bands' gains (dB), on / off
void  audioSpkEqSpeaker(bool speakerOn);
// Each output's own EQ (2026-12-16, PARAM's EQ HP / EQ JACK; was the speaker's "protection" of 2026-12-15), always on: 0 the speaker's
// (while the speaker plays: the headphones hear it too, one DAC), 1 the jack's (SORTIES = JACK SEUL). A gain at 0 / hpHz under 20: that
// stage off. MODE_HPCAL's fit counts the speaker's (audioSpkProtResponseDb(), included in audioSpkEqResponseDb()).
struct AudioOutEq { bool on; float hpHz, loDb, loHz, midDb, midHz, midQ, hiDb, hiHz, hiQ, shDb, shHz; };
void  audioOutEqSet(int which, const AudioOutEq& e);
float audioOutEqResponseDb(int which, float hz);
void  audioOutEqAB(bool bypass);                          // heard without any EQ (PARAM's A/B), not kept
bool  audioOutEqABOn();
int   audioOutEqLive();                                   // the EQ playing now: 0 the speaker's, 1 the jack's
void  audioSpkCalBypass(bool on);                         // MODE_HPCAL's MESURE: every stage off
float audioSpkProtResponseDb(float hz);                   // the speaker's own EQ at hz
float audioSpkProtHpHz();                                 // its high-pass (0: none)
void  audioMetroClick(float level, bool one);          // the metronome's click, level 0..1 (one: the bar's 1, higher)
void  audioCalTone(int kind, float hz, float dbfs);      // 0 none, 1 a sine at hz, 2 a pink noise: REPLACES the output (x the volume)
void  audioCalMeasureStart(float hz, int settleMs);      // the input correlated with a sine at hz, from settleMs on, over 250 ms
bool  audioCalMeasureGet(float* toneDb, float* rmsDb);   // false: not done yet; else the tone's level and the whole RMS, dBFS
float audioCalMeasurePeakDb();                           // the last measure's input peak, dBFS (0: clipped)
void  audioCalMeasureHarm(float* h2Db, float* h3Db, float* restDb);   // the last measure's 2nd / 3rd harmonics and the rest (all but the tone), dBFS
bool     audioRecStart(uint8_t ch = 1);       // the input into the ring, 1 or 2 channels (false: no memory)
uint8_t  audioRecChannels();                  // the ring's channels (the take's, set by audioRecStart())
void     audioRecStop();
void     audioRecSource(uint8_t src);         // 0 the input (MICRO), 1 the output after the FX and the limiter (LOOP)
int      audioRecTake(int16_t *out, int max); // loop(): the frames recorded since the last call (max at most), audioRecChannels() interleaved
// A loop's tracks (2026-12-24, REC's one loop): MASTER's buses written with the output's recording, at the same indexes
uint8_t  audioRecStemActive(uint32_t withinMs);      // the buses heard in the last withinMs (bit = MixBus)
int      audioRecStemsStart(uint8_t mask);           // the tracks of mask from now (0: none / no memory); their count
void     audioRecStemsStop();
int      audioRecStemBus(int i);                     // track i's MixBus (-1: none)
int      audioRecStemPeak(int i);                    // its peak since the start / the reset
void     audioRecStemPeakReset();
uint32_t audioRecHead();
uint32_t audioRecDropTo(uint32_t to);         // loop(): the frames before `to` dropped; the next frame's index
int      audioRecTakeStems(int16_t *out, int16_t *stems, int max);   // as audioRecTake(), the tracks [frame][track] too
uint32_t audioRecLost();
float audioRecReplayBoost();   // a sample key's boost that plays an output take (REC) at the level it was heard                      // samples the ring had no room for since the start (the card too slow)

// ==================== STONE (sample tone) ====================
// One SD sample played pitched across the keyboard, like a normal synth voice. Polyphony
// is a small round-robin over fixed, directly-addressed oscillators (not an AMY channel).
// audioStoneInit: reset voice-tracking state (call once on entering MODE_STONE).
// audioLoadStone: background load into the sample slot (aborts any in-flight load, like preview).
// audioIsStoneReady: true once the background load completed successfully.
void audioStoneInit();
void audioLoadStone(const char* path);
bool audioIsStoneReady();
void audioStoneNoteOn(uint8_t note, float velocity);
void audioStoneNoteOff(uint8_t note);
void audioStoneAllNotesOff();
// Advances any releasing STONE voices' software fade-out; call every ~10ms from
// main.cpp's loop() (cheap no-op when nothing is releasing).
// Waveform (128 peak bins) from the pristine loaded buffer, for OLED display.
bool audioComputeStoneWaveform(uint8_t* waveform128);
// Re-windows the played sample to [startFrac,endFrac] (0..1) of the loaded buffer —
// start/end/position/size editing, granular2-style. Held notes follow at once (a playhead
// left outside the new window jumps to its start); loopMode is audioStoneSetLoopMode()'s.
void audioStoneApplyWindow(float startFrac, float endFrac, bool loopMode = false);
// Loop mode: when on, notes loop within the current [start,end] window instead of playing
// through once. Held notes follow at once too.
void audioStoneSetLoopMode(bool loop);
bool audioStoneGetLoopMode();

// ==================== DJ (MODE_DJ) ====================
// One mono "deck" for a whole song — scrub/speed/reverse/loop, same 16-bit PSRAM decode
// pipeline as STONE (see config.h's DJ_* block for the capacity tradeoff this implies).
void audioLoadDJTrack(const char* path, int deck = 0);   // deck 0 A, 1 B (2026-12-01: two decks; every audioDJ*() below the same)
bool audioDJIsLoaded(int deck = 0);
// True once EITHER the whole file has finished decoding OR a short prefix is ready — use
// this (not audioDJIsLoaded()) to gate "is the deck usable yet" UI/input, so Play/seek/
// speed become available almost immediately instead of waiting out the full decode.
bool audioDJCanPlayYet(int deck = 0);
// KEY_ERR_* when the last audioLoadDJTrack() failed (unreadable/unsupported file, SD error, out of memory), else
// KEY_ERR_NONE — without it a failed load just looked like an endless "Chargement...".
uint8_t audioDJLoadError(int deck = 0);
// Frames decoded so far for the load currently in flight (0 once a new load starts).
uint32_t audioDJGetDecodedFrames(int deck = 0);
// Increments once per successful NEW track load (not on every chunk swap — see
// audioDJGetChunkGen() for that) — lets the UI know when the loaded track itself changed.
uint32_t audioDJGetLoadGen(int deck = 0);
// Increments on every chunk-boundary swap, seek, or reverse toggle — i.e. whenever the
// currently-displayed ~DJ_CHUNK_SECONDS chunk changes, not just on a brand new track load.
// Use this (not audioDJGetLoadGen()) to know when to recompute the cached waveform.
uint32_t audioDJGetChunkGen(int deck = 0);
// Starts/resumes or stops playback from the current position (see audioDJSeek()).
void audioDJPlayPause(bool playing, int deck = 0);
bool audioDJIsPlaying(int deck = 0);
// Drives chunk-boundary prefetch/handoff — call unconditionally from loop(), regardless
// of whether MODE_DJ is currently on-screen (see its own comment: audio streaming
// shouldn't depend on UI rendering cadence).
void audioDJTick();
// Seeks to a fractional position (0..1) of the estimated whole-track duration and, if
// playing, retriggers from there once the target chunk is decoded in the background (an
// audible retrigger click is expected — this is a real seek, not a smooth scratch; see
// structure/SOFTWARE.md for why AMY has no live-phase API to avoid it).
void audioDJSeek(float posFrac, int deck = 0);
// Current playhead position (0..1 of the estimated whole-track duration), continuously
// estimated from elapsed time (AMY has no live phase readback) — good enough for a UI
// playhead/time readout, not sample-accurate.
float audioDJGetPosFrac(int deck = 0);
// How far playback is through the CURRENTLY DISPLAYED chunk, in that chunk buffer's own
// natural (already-reversed-if-applicable) reading order — use this for an on-screen
// cursor drawn over audioDJComputeWaveform()'s image, not audioDJGetPosFrac() (which is
// relative to the whole track, not the one chunk actually shown).
float audioDJGetChunkProgressFrac(int deck = 0);
// Playback rate, pitch coupled (turntable-style, like a real deck's speed/pitch fader) —
// 1.0 = normal, 0.5 = half speed/an octave down, 2.0 = double/an octave up. Updates a
// SOUNDING voice smoothly with no retrigger (AMY's per-voice fractional midi_note).
void audioDJSetSpeed(float speed, int deck = 0);
float audioDJGetSpeed(int deck = 0);
// Reverse toggle: continues from the current position, streaming chunks backward through
// the file in the background exactly like forward playback streams them ahead (see
// config.h's DJ_* block) — near-unlimited range, not capped to one buffer's worth.
void audioDJSetReverse(bool reverse, int deck = 0);
bool audioDJGetReverse(int deck = 0);
// True once the deck has ANY chunk loaded and playable — every direction change goes
// through the same background chunk-decode-then-activate path as any other seek now, so
// there's no separate one-time "reverse buffer" build to wait for; kept as its own
// function (rather than folding into audioDJCanPlayYet()) since the UI already
// distinguishes "not ready to play at all" from "reverse specifically isn't set up yet".
bool audioDJIsReverseReady(int deck = 0);
// Waveform (128 peak bins) from the CURRENTLY ACTIVE chunk (~DJ_CHUNK_SECONDS), for OLED
// display — mirrors audioComputeStoneWaveform(). Unlike the old one-shot design (which
// held the whole track in RAM and could show all of it), this necessarily shows only the
// active chunk — pair with audioDJGetChunkProgressFrac() for the on-screen cursor, not
// audioDJGetPosFrac().
bool audioDJComputeWaveform(uint8_t* waveform128, int deck = 0);
// Estimated whole-track length in seconds (exact for wav, CBR-ratio estimate for mp3).
// 0 if not loaded.
float audioDJGetLengthSeconds(int deck = 0);

// ---- Dynamic/experimental performance controls ----
// Manual scratch: jx is the raw joystick X reading, -1..1 (sign = direction, magnitude =
// scrub speed). Call every ~10ms while |jx| exceeds the deadzone; call audioDJScratchEnd()
// once when it returns to center (cheap no-op if no gesture was in progress). Confined to
// whatever's currently resident in RAM (no SD access) — see audio_engine.cpp's comment on
// why a sustained scratch can't range further than that without a real decode.
void audioDJScratchNudge(float jx, int deck = 0);
void audioDJScratchEnd(int deck = 0);
// Granular spray: amount 0..1, 0 = no grains (default/at rest). Grains are short one-shot
// snippets read from already-resident audio, layered on top of the main deck signal — call
// continuously (every ~10ms) from the joystick Y reading; the actual spawn scheduling runs
// inside audioDJTick().
void audioDJSetGrainAmount(float amount01, int deck = 0);
float audioDJGetGrainAmount(int deck = 0);
// Stutter/glitch: freezes the playhead and loops a short (BPM-synced) window until released.
// bpmForSync is the app's current global BPM (used only to size the loop window).
void audioDJStutterStart(float bpmForSync, int deck = 0);
void audioDJStutterEnd(int deck = 0);
bool audioDJIsStuttering(int deck = 0);
// The stutter's settings (MODE_DJ's P4-P7): loop length in seconds (0 = the default, a quarter beat of the BPM passed
// to audioDJStutterStart()), smoothing 0..1 (crossfade at the loop's seam, up to half the loop), the loop's playback
// rate (x the deck speed, pitch follows) and direction. Applied at once to a stutter in progress: length/smoothing
// restart the loop at its start point, rate/direction change the sounding voice in place.
// FX Punch on the final mix (main.cpp's fxPunchApply()): a history ring (allocated at boot, recorded into from
// audioPunchPrepare(), when the punch overlay opens) replayed while a punch is held.
void audioPunchPrepare();
// Every punch held at once (2026-11-24): a loop of `loopSec` (0: none; a new loop repeats the last loopSec, another length
// under it keeps its start), read at `rate` (1, -1 REVERSE, 0.5 HALFSPD, -0.5 both), slowing to a stop over tapeStopSec
// (0: no TAPESTOP). Without a loop, the rate reads the live history. (1, 1, 0) with no loop = off.
void audioPunchSet(float loopSec, float rate, float tapeStopSec);
void audioPunchFilt(bool on);
void audioSetOutputOpen(bool open);
void audioSetOutBoostDb(float db);    // a digital gain before the limiter (HWV2: HWV2_DIGITAL_DB at boot; the simulator 0)   // false: the output ramps to silence, FX tails included (the master volume at OFF)   // a filter punch held (LP / HP SWEEP, PHONE): FILT after the looper while a loop plays
void audioSetJackBoostDb(float db);                // PARAM's BOOST JACK: dB on top of the board's digital gain
int   audioPunchMode();          // tests: 0 off, 1 a loop, 2 a rate on the live history
float audioPunchRate();
uint32_t audioPunchLoopFrames();
void audioPunchLoopStart(float seconds);   // LOOP 1/4..1/32, STUTTER: repeat the last `seconds` (one punch alone)
void audioPunchReverseStart();
void audioPunchHalfSpeedStart();
void audioPunchTapeStopStart(float seconds);
void audioPunchStop();
void audioPunchCrush(int bits, int hold);  // bit depth (16 = off) and sample-and-hold length (1 = off)
void audioDJSetStutterParams(float lengthSec, float smooth01, float rate, bool reverse, int deck = 0);
void audioDJSetGain(float gain, int deck = 0);              // the deck's level: volume x crossfader, 0..1.5
void audioDJSetFilter(float pos, int deck = 0);            // its DJ filter: -1 low-pass .. 0 off .. +1 high-pass
void audioDJLoop(float beats, float bpmNow, int deck = 0); // a loop of `beats` beats from the playhead (0: off)
uint32_t audioDJPosFrames(int deck = 0);
uint32_t audioDJRate(int deck = 0);
bool audioDJViewWave(int32_t a, int32_t b, uint8_t* out, int bins, int deck = 0);   // its waveform over frames [a, b) (scrolling, zoomed)
const uint8_t* audioDJPeaks(uint32_t* n, uint32_t* framesPerPeak, int deck = 0);  // its block peaks (the tempo's detection), or nullptr

// ---- USB Mass Storage mode support (MODE_USB, main.cpp) ----
// Nothing may touch SD (background grain decode, the .pcm16 cache builder) while the SD card
// is exposed raw to the USB host — audioDJJobBusy()/audioDJForceQuiesce() let main.cpp poll
// and force-abort that background activity without exposing the file-static state directly.
bool audioDJStreamActive();  // playing or a grain job in flight — used to keep SD polling off the audio path
bool audioDJJobBusy();       // true if a grain-decode or pcm16-cache-build task is in flight
void audioDJCloseFiles();    // closes open cache/tee files; only call with no grain job in flight
void audioDJForceQuiesce();  // bumps the track generation so any in-flight pcm16 build aborts ASAP (does not touch playback state)

// ==================== Sample keys: streaming state ====================
// Every key (SS2 slots and MODE_SAMPLE keys) streams from the SD through the engine's
// sampler and plays with audioPlayKey()/audioPlayKeyRev().
// True while keyIdx's pad is still sounding (SS2's FUL alteration doesn't retrigger then).
bool audioKeyStreamStillPlaying(uint8_t keyIdx);
// Drives the shared streaming voice's chunk-boundary prefetch/handoff — call
// unconditionally from loop(), same reasoning as audioDJTick().
void audioSSTick();

// See audioDJJobBusy()/audioDJForceQuiesce()'s own comment — same purpose, SS2 side.
void audioStreamWorkersInit();  // once at boot, while internal RAM is still unfragmented
bool audioSSStreamActive();
bool audioSSJobBusy();
void audioSSCloseFiles();
void audioSSForceQuiesce();

// Legacy wrappers (delegate to audioLoadAndPlay with vel=0)
bool audioLoadFromSD(const char* path, uint16_t preset);
bool audioLoadWavFromSD(const char* path, uint16_t preset);
bool audioLoadMp3FromSD(const char* path, uint16_t preset);
void audioPlaySamplePreset(uint16_t preset, float vel);
void audioStopSamplePreset(uint16_t preset);

// Returns true when the background load task has finished filling the buffer
bool audioIsStreamingDone();

extern bool audioReady;

// ==================== GRANULAR2 (multi-sample) ====================
// Fixed x4 layout: 4 samples (TL=S0, TR=S1, BL=S2, BR=S3), 4 slices each, fwd+rev rows.
// playMode: 0=NRM one-shot slice, 1=LOP loop-slice while held, 2=FUL loop full sample while held.
// FUL mode: audioPlayGranular2Ful re-registers GRAN2_TAIL_BASE+sampleIdx at key press as a
// pointer into the existing buffer starting at the slice position (no PSRAM copy), then loops
// [slice→end] while held.  Splits update FWD and REV presets live.
void audioLoadGranular2Source(const char* path, uint8_t sampleIdx);
bool audioIsGranular2Ready(uint8_t sampleIdx);
uint8_t audioComputeGranular2Slices(uint8_t sampleIdx, uint8_t nSlices, uint8_t* waveform128);
void audioApplyGranular2Splits(uint8_t sampleIdx, float* splits, int N, bool lopMode = false);
// amyTime: audioClockMs() timestamp at which playback should start; UINT32_MAX = immediate.
// midiNote: playback pitch relative to the slice's registered base note (69) — 69=native
// rate, 57 (-1 octave)=half speed, etc. (MODE_BREAK's half-speed performance key).
void audioGranular2SetBoost(uint8_t sampleIdx, float boost);   // that sample's voices x boost (1..64; SLICER's recorded input)
void audioPlayGranular2(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool reverse, float vel, uint8_t playMode = 0, uint16_t attackMs = 5, uint32_t amyTime = UINT32_MAX, uint8_t midiNote = 69);
// FUL mode: startFrac = splits[sliceIdx] (fwd) or 1-splits[sliceIdx+1] (rev)
void audioPlayGranular2Ful(uint8_t oscIdx, uint8_t sampleIdx, bool reverse, float vel, float startFrac);
void audioStopGranular2(uint8_t oscIdx, uint32_t atMs = UINT32_MAX);
// A sounding voice (oscIdx) takes its slice's window and the note's speed again, without restarting (SLICER's edits while it plays);
// nothing when that voice is silent.
void audioGranular2Live(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool reverse, uint8_t playMode, uint8_t midiNote);   // (atMs: on the audio clock, audioClockMs(); default now)
// The granular voices' Pads bus (0 dry, 3 MICRO's pitch shifter, audioKeyPitchShift()): SLICER's slices' pitch (2026-12-07)
void audioGranular2SetBus(uint8_t bus);
bool audioGranular2HasReverse(uint8_t sampleIdx);  // false if PSRAM exhausted during load
uint32_t audioGranular2SampleLenMs(uint8_t sampleIdx);
// MODE_SLICER (2026-12-04): any windows (fractions), the transients looked for on the loader task, then polled (1 done: 9 cuts, the
// last the sound's end; -1 failed; 0 not yet)
void audioSetGranular2Windows(uint8_t sampleIdx, const float* f0, const float* f1, int n);
void audioSlicerDetect(uint8_t sampleIdx, int nCuts = 8, float f0 = 0.0f, float f1 = 1.0f, int gridSteps = 0);   // 8 or 16 slices, within [f0, f1] of the sample; gridSteps: the sample is a loop of that many steps (the cuts on them)

int  audioSlicerResult(float* cuts);   // nCuts + 1 fractions (the last: the end)  // total sample duration in ms (0 if not loaded)

// ---- GRANU (2026-12-08): a granular sampler on one buffer in memory (audio_engine.cpp's "GRANU" section) ----
void audioGrainOpen(bool on);                     // the mode entered / left: its buffer taken (the loader task) / given back
void audioGrainLoad(const char* path, float from = 0.0f, float to = 1.0f, bool fit = false);   // fit: the whole part, its frames averaged to fit (SLICER)
uint32_t audioGrainDiv();   // the file's frames a buffer frame (1, 2 LONG, more fitted)
//   // a card's file into the buffer (its .smp: converted once); from / to: a part of it (SLICER's window)
float audioGrainFrom();                           // the buffer's start, fraction of the file (the part's start, rounded down to a block)
void audioGrainDroneParts(const float* a, const float* b, int n);   // the drone (voice 6) spread over n parts [a, b) of the buffer (0: POSITION)
void audioGrainNotePos(int voice, int semis, float pos);   // a voice at its own place (0..1 of the buffer; < 0: POSITION's) (SLICER's keys)
void audioGrainFocus(float mix, uint8_t mode);     // the drone's grains in its parts: their share (0..1), 0 NUAGE 1 BOUCLE 2 FIGE (SLICER)
void audioGrainScanTo(float frac);                 // the playhead to that place (0..1 of the buffer) (SLICER: SAUT, SYNC)
void audioGrainLong(bool on);                     // LONG: the buffer at half the rate (twice the time), for the next load / REC
bool audioGrainIsLong();
void audioGrainParams(float pos, float sizeMs, float dens, float pitch, float spray, float spread, float detune, float shape, float rev,
                      float speed, float level, float fb, float attackMs, float releaseMs, float bend, float scrub);
void audioGrainNote(int voice, int semis);        // voices 0..5 the keys, 6 the drone; semis < -64: released
void audioGrainRec(uint8_t mode);                 // 0 stop, 1 the input once from the start, 2 LIVE (a ring, overdub x fb)
uint8_t  audioGrainRecMode();
uint8_t  audioGrainState();                       // 0 none, 1 empty, 2 loading, 3 ready, 4 failed, 5 no memory
uint32_t audioGrainLen();                         // frames holding sound
uint32_t audioGrainCap();
uint32_t audioGrainRate();
uint32_t audioGrainWrite();
float    audioGrainScan();                        // the scan's place (fraction)
float    audioGrainLoadFrac();
uint32_t audioGrainSpawned();
uint32_t audioGrainMaxGrains(bool reset);
int      audioGrainVis(uint16_t* pos, uint8_t* amp, int max);
void     audioGrainWave(uint8_t* out, int cols);
uint32_t audioGrainCopy(uint32_t from, int16_t* dst, uint32_t n);

// ---- Long SD samples (GRANU, STONE): load progress and zoomed waveforms, like MODE_DJ ----
// The state of a sample's background load. `decodedSec` (optional): seconds converted so far while LOADING;
// `err` (optional): KEY_ERR_* when FAILED.
enum SampleLoadState : uint8_t { SAMPLE_NONE, SAMPLE_LOADING, SAMPLE_READY, SAMPLE_FAILED };
SampleLoadState audioGranular2LoadInfo(uint8_t sampleIdx, float* decodedSec, uint8_t* err);
uint8_t audioGranular2LoadStage(uint8_t sampleIdx, uint8_t* pct, uint8_t* err);   // KLS_* (as audioKeyLoadStage())
int32_t audioGranular2Peak(uint8_t sampleIdx);                                    // the loaded sample's peak (0: none)
uint32_t audioGranular2LoadGen(uint8_t sampleIdx);                                 // +1 each time its file is ready (read again: changed)
bool smpIsTake(const char* path);                                                 // a recorded take (/PROJETS/, /REC/): not normalised
SampleLoadState audioStoneLoadInfo(float* decodedSec, uint8_t* err);
// The waveform of [f0, f1] (fractions of the file) in 128 columns, for a view zoomed on the edited window: from the
// file's block peaks (~46 ms each at 44.1 kHz), or the stretched overview for a cache converted before they existed.
bool audioGranular2ViewWave(uint8_t sampleIdx, float f0, float f1, uint8_t* out128, uint8_t* avg128 = nullptr);   // avg128: each column's mean level (or null)
bool audioStoneViewWave(float f0, float f1, uint8_t* out128);
uint32_t audioStoneLengthMs();   // 0 if not loaded
void audioUnloadGranular2Slot(uint8_t sampleIdx);  // free one slot's presets and PSRAM
void audioUnloadGranular2();

// ==================== TB-303 ENGINE (T303_CH) ====================
// Monophonic synth: SAW/SQR + resonant LPF + filter envelope (EG1) + amp envelope (EG0)
void audioT303Init(float cutoff, float reso, float envMod, float decay, uint8_t amyWave);
void audioT303NoteOn(uint8_t midiNote, float vel);
void audioT303NoteOff(uint8_t midiNote);
void audioT303AllNotesOffEngine();   // every T303 voice off (mode switch), held count forgotten
void audioT303Params(float cutoff, float reso, float envMod, float decay);  // update synth params live
void audioT303SetAmpEnv(float atkMs, float sus, float relMs);               // no-op for monophonic 303 (uses single EG)
void audioT303SetSustain(float sustain);                                    // 0.0=pluck, 1.0=full sustain
void audioT303PitchBend(float ratio);
void audioT303Joy(float x, float y);                                        // the joystick alone (I303 / 303S): x bend +-2 st, y up opens the filter
void audioT303Wave(uint8_t amyWave);                                        // any AMY wave constant
void audioT303Pwm(float depth);                                              // SQ2's P2: pulse-width modulation depth 0..1 (a 1.5 Hz sine)
void audioT303Duty(float duty);                                             // PULSE duty 0.5→0.01 for continuous wave morphing
void audioT303Wavefold(float depth);                                        // wavefolder depth 0→1 symmetric — drives signal into triangle fold (1x→8x)
void audioT303WavefoldAsym(float depth);                                    // wavefolder depth 0→1 positive-only (TRI2: fold peaks, preserve bass)
void audioT303SetDisto(bool on, float drv, float mix);                      // 6th t303Patch (DISTO) — hard-driven symmetric saturation override for T3_SHAPE, see .cpp
void audioT303SetFilterType(uint8_t filterType);                            // "patch"/algo select — filter_type only, light touch (no reconfigure)

// ==================== SxF (sous-octaves : SWF/SQF/SNF, wave types pour 303S/I303) ====================
// Base sur T303_CH ; sous-canaux SW2_CH_BASE+0 (f-1, -12 demi-tons) et +1 (f-2, -24 demi-tons).
// P2 0→0.5: a=P2*2 (0→1), b=0  — ajoute f-1
// P2 0.5→1: a=1.0,  b=(P2-0.5)*2 — ajoute f-2 en gardant f-1 à plein
void audioSW2Init(float cutoff, float reso, float decay, uint8_t numVoices, uint8_t wave); // init sous-canaux
void audioSW2Deactivate();                               // all-notes-off + restore T303_CH amp
void audioSW2SetBlend(float p2);                         // update a/b from P2

// ==================== DRUM2 (TR-808 style per-pad control) ====================
// Like audioPlayDrumPad but with per-pad pitch (midiNote) and optional EG decay override.
void audioDrum2Hit(uint8_t padIdx, float vel, uint8_t midiNote, float decayMs);
void audioDrum2Choke(uint8_t padIdx, uint8_t fadeMs);   // its sound cut over fadeMs (a hi-hat closed)
// FM1's kits / OMNI's rhythm: a hit on the DRUM2 pads' layout before 2026-11-25 (0 KK1 1 SN1 2 ZAP 3 CLP 4 BNG 5 OHH 6 CHH
// 7 SWP), note in that layout's pitch (audioDrumLegacyNeutral() = the pad's own).
void audioDrumLegacyHit(uint8_t oldPad, float vel, uint8_t note, float decayMs);
uint8_t audioDrumLegacyNeutral(uint8_t oldPad);

// ==================== DRUMS2/DRUMS3 (synthesized 808/909-style kits) ====================
// kit: 0=DRUMS2 (TR-808-flavored), 1=DRUMS3 (TR-909-flavored). pad: DRUMS_BD..DRUMS_OH
// (config.h). pitch: for BD/LT/HT, a literal MIDI note; for SD/RS/CP/CH/OH (noise-based,
// no pitch to speak of) a 0-127 filter-cutoff/"tone" value instead. decayMs: amplitude
// decay time (0 = voice's own built-in default shape, e.g. CP's multi-bump envelope).
void audioDrumSynthHit(uint8_t kit, uint8_t pad, float vel, uint8_t pitch, float decayMs);
void audioDrumSynthAllOff(uint8_t kit);  // stops any still-ringing voice in that kit's osc range (mode exit)

// ==================== MODULAR SYNTH (MODE_MODULAR, wavetable dual-osc) ====================
// Two dedicated dynamic channels (MOD3_OSCA_CH/MOD3_OSCB_CH, config.h) — not part of
// SYNTH_CH — each wave=WAVETABLE. tableIdx (0-4) selects which of the 5 built-in
// wavetables (111/BRAIDS01/PPG_WA00/SINE2SAW/VIRAL); pos01 is the continuous "Serum-style"
// morph position within that table (AMY-native crossfade, see render_wavetable()).
void audioModularOscInit(uint8_t ch, uint8_t tableIdx);
void audioModularSetTable(uint8_t ch, uint8_t tableIdx);  // lighter: preset only, doesn't reset a held note
void audioModularSetWtPos(uint8_t ch, float pos01);
void audioModularNoteOn(uint8_t note, float vel, float detuneSemisB);
void audioModularNoteOff(uint8_t note);
void audioModularAllNotesOff();
void audioModularSetFilter(float cutoffHz, float resonance);
void audioModularSetEnvelope(const EnvParams &env);
void audioModularSetPitchBend(float ratio);

// Real USB Audio Class microphone device (ESP32 only, no-op elsewhere). Call once from
// setup(), before USB.begin() (matches the Arduino core's own AudioCard.ino example's init
// order). The real-time per-block feed is usbAudioCardTick(), called directly from i2s.c
// (own forward declaration there, like the i2s.c-only mixInEngineBlock()) — not declared
// here since nothing outside i2s.c calls it.
void usbAudioCardBegin();

// The hardware test bridge (src/hw_test.cpp, tools/hw_test.py): the audio output's left channel measured over a window
// (audioTestMeasure() starts a new one, from the next block), and silenced while a test drives the board.
struct AudioTestStats { int64_t sumSq, diffSq; int32_t peak, jump; uint32_t clips, upCross, count, fine; };   // fine: samples with low 8 bits
void audioReportFlush();
bool audioKeyStreamed(uint8_t keyIdx);   // its sample streams from the card (not held whole in memory)
bool audioKeySounding(uint8_t keyIdx);   // loop(): prints the audio task's [AUDIO] / [SMP] lines (never printed on the audio task)
void audioTestMute(bool on);
bool audioTestMuted();
void audioTestMeasure();
void audioTestStatsGet(AudioTestStats* out);
uint32_t audioCmdDrops();   // the engine commands a full queue dropped since boot (proposition 13)

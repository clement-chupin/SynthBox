#pragma once
#include "config.h"
#include <SD.h>

// Core
void audioInit();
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
void audioSetVolume(float vol);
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

// OMNI/OMNI2's strum strip: 8 plucked voices (one per strip position) rendered by the
// facade itself, mixed in before the master FX. wave: STRUM_SINE..STRUM_SQR. A new pluck on a
// voice restarts it. Volume follows the VOL pot like every other sound.
enum { STRUM_SINE, STRUM_TRI, STRUM_SAW, STRUM_SQR, STRUM_WAVE_COUNT };
void audioStrumPluck(uint8_t voice, uint8_t midiNote, float vel, uint8_t wave);
void audioStrumAllOff();

// Milliseconds of audio rendered since boot: the clock to schedule sound against (it
// advances with the audio itself, unlike millis()).
uint32_t audioClockMs();

// Order the master FX chain runs in: fxList[] indices, first-activated first (main.cpp's
// fxOrderList[]). An active FX missing from the list still runs, after the listed ones.
void audioSetFxOrder(const uint8_t *fxIdx, uint8_t count);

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

// Per-key RAM sample assignment for polyphonic playback.
// audioLoadKey: background load into key's dedicated preset (no autoplay).
// audioPlayKey: trigger playback on key's own oscillator (call after loaded).
// audioKeyLoaded: true once the background load completed successfully.
// audioKeyError: non-zero (KEY_ERR_*) if the last load for this key failed.
void audioLoadKey(const char* path, uint8_t keyIdx);
void audioPlayKey(uint8_t keyIdx, float vel);
void audioPlayKeyRev(uint8_t keyIdx, float vel); // play reversed sample (SS2 slots only; falls back to fwd)
void audioStopKey(uint8_t keyIdx);           // send note-off for key's oscillator
void audioSetSampleVolume(float v);          // 0.0–2.0; default 1.0
bool audioKeyLoaded(uint8_t keyIdx);
uint8_t audioKeyError(uint8_t keyIdx);
uint32_t audioKeyLengthMs(uint8_t keyIdx);   // playback duration in ms (0 if unknown)
void audioClearAllKeys();  // abort pending loads and mark all keys unloaded

// Drum pad samples (loaded once at init from .h files)
void audioPlayDrumPad(uint8_t col, float vel);

// ==================== RACK (MODE_RACK) ====================
// The RitualMachine's module rack (ritual/core/rack.h) on its own engine instance, created by the first
// audioRackEnter(). main.cpp edits the rack_t that audioRack() returns with the rack.h functions, then
// calls audioRackApply() (only the moved values are posted when the structure is the same).
#include "core/rack.h"
bool     audioRackEnter();            // false: the engine could not be created (PSRAM) — the mode stays silent
void     audioRackExit();
rack_t  *audioRack();                 // null until audioRackEnter() succeeded
bool     audioRackApply();
void     audioRackTick();             // from loop(): retries a refused reload, frees swapped-out graphs
void     audioRackNoteOn(uint8_t note, float vel);
void     audioRackNoteOff(uint8_t note);
void     audioRackAllNotesOff();
uint32_t audioRackHeapUsed();
void     audioRackGraphStats(int *nodes, int *edges);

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
// start/end/position/size editing, granular2-style. Safe to call while notes sound.
// loopMode should match audioStoneSetLoopMode()'s current setting (registers extra
// safety headroom so a live-looping voice doesn't glitch while the window is dragged).
void audioStoneApplyWindow(float startFrac, float endFrac, bool loopMode = false);
// Loop mode: when on, newly-triggered notes loop within the current [start,end]
// window instead of playing through once. Toggle from UI; takes effect on the next
// note-on (does not retroactively change already-sounding voices).
void audioStoneSetLoopMode(bool loop);
bool audioStoneGetLoopMode();

// ==================== DJ (MODE_DJ) ====================
// One mono "deck" for a whole song — scrub/speed/reverse/loop, same 16-bit PSRAM decode
// pipeline as STONE (see config.h's DJ_* block for the capacity tradeoff this implies).
void audioLoadDJTrack(const char* path);
bool audioDJIsLoaded();
// True once EITHER the whole file has finished decoding OR a short prefix is ready — use
// this (not audioDJIsLoaded()) to gate "is the deck usable yet" UI/input, so Play/seek/
// speed become available almost immediately instead of waiting out the full decode.
bool audioDJCanPlayYet();
// KEY_ERR_* when the last audioLoadDJTrack() failed (unreadable/unsupported file, SD error, out of memory), else
// KEY_ERR_NONE — without it a failed load just looked like an endless "Chargement...".
uint8_t audioDJLoadError();
// Frames decoded so far for the load currently in flight (0 once a new load starts).
uint32_t audioDJGetDecodedFrames();
// Increments once per successful NEW track load (not on every chunk swap — see
// audioDJGetChunkGen() for that) — lets the UI know when the loaded track itself changed.
uint32_t audioDJGetLoadGen();
// Increments on every chunk-boundary swap, seek, or reverse toggle — i.e. whenever the
// currently-displayed ~DJ_CHUNK_SECONDS chunk changes, not just on a brand new track load.
// Use this (not audioDJGetLoadGen()) to know when to recompute the cached waveform.
uint32_t audioDJGetChunkGen();
// Starts/resumes or stops playback from the current position (see audioDJSeek()).
void audioDJPlayPause(bool playing);
bool audioDJIsPlaying();
// Drives chunk-boundary prefetch/handoff — call unconditionally from loop(), regardless
// of whether MODE_DJ is currently on-screen (see its own comment: audio streaming
// shouldn't depend on UI rendering cadence).
void audioDJTick();
// Seeks to a fractional position (0..1) of the estimated whole-track duration and, if
// playing, retriggers from there once the target chunk is decoded in the background (an
// audible retrigger click is expected — this is a real seek, not a smooth scratch; see
// structure/SOFTWARE.md for why AMY has no live-phase API to avoid it).
void audioDJSeek(float posFrac);
// Current playhead position (0..1 of the estimated whole-track duration), continuously
// estimated from elapsed time (AMY has no live phase readback) — good enough for a UI
// playhead/time readout, not sample-accurate.
float audioDJGetPosFrac();
// How far playback is through the CURRENTLY DISPLAYED chunk, in that chunk buffer's own
// natural (already-reversed-if-applicable) reading order — use this for an on-screen
// cursor drawn over audioDJComputeWaveform()'s image, not audioDJGetPosFrac() (which is
// relative to the whole track, not the one chunk actually shown).
float audioDJGetChunkProgressFrac();
// Playback rate, pitch coupled (turntable-style, like a real deck's speed/pitch fader) —
// 1.0 = normal, 0.5 = half speed/an octave down, 2.0 = double/an octave up. Updates a
// SOUNDING voice smoothly with no retrigger (AMY's per-voice fractional midi_note).
void audioDJSetSpeed(float speed);
float audioDJGetSpeed();
// Reverse toggle: continues from the current position, streaming chunks backward through
// the file in the background exactly like forward playback streams them ahead (see
// config.h's DJ_* block) — near-unlimited range, not capped to one buffer's worth.
void audioDJSetReverse(bool reverse);
bool audioDJGetReverse();
// True once the deck has ANY chunk loaded and playable — every direction change goes
// through the same background chunk-decode-then-activate path as any other seek now, so
// there's no separate one-time "reverse buffer" build to wait for; kept as its own
// function (rather than folding into audioDJCanPlayYet()) since the UI already
// distinguishes "not ready to play at all" from "reverse specifically isn't set up yet".
bool audioDJIsReverseReady();
// Waveform (128 peak bins) from the CURRENTLY ACTIVE chunk (~DJ_CHUNK_SECONDS), for OLED
// display — mirrors audioComputeStoneWaveform(). Unlike the old one-shot design (which
// held the whole track in RAM and could show all of it), this necessarily shows only the
// active chunk — pair with audioDJGetChunkProgressFrac() for the on-screen cursor, not
// audioDJGetPosFrac().
bool audioDJComputeWaveform(uint8_t* waveform128);
// Estimated whole-track length in seconds (exact for wav, CBR-ratio estimate for mp3).
// 0 if not loaded.
float audioDJGetLengthSeconds();

// ---- Dynamic/experimental performance controls ----
// Manual scratch: jx is the raw joystick X reading, -1..1 (sign = direction, magnitude =
// scrub speed). Call every ~10ms while |jx| exceeds the deadzone; call audioDJScratchEnd()
// once when it returns to center (cheap no-op if no gesture was in progress). Confined to
// whatever's currently resident in RAM (no SD access) — see audio_engine.cpp's comment on
// why a sustained scratch can't range further than that without a real decode.
void audioDJScratchNudge(float jx);
void audioDJScratchEnd();
// Granular spray: amount 0..1, 0 = no grains (default/at rest). Grains are short one-shot
// snippets read from already-resident audio, layered on top of the main deck signal — call
// continuously (every ~10ms) from the joystick Y reading; the actual spawn scheduling runs
// inside audioDJTick().
void audioDJSetGrainAmount(float amount01);
float audioDJGetGrainAmount();
// Stutter/glitch: freezes the playhead and loops a short (BPM-synced) window until released.
// bpmForSync is the app's current global BPM (used only to size the loop window).
void audioDJStutterStart(float bpmForSync);
void audioDJStutterEnd();
bool audioDJIsStuttering();
// The stutter's settings (MODE_DJ's P4-P7): loop length in seconds (0 = the default, a quarter beat of the BPM passed
// to audioDJStutterStart()), smoothing 0..1 (crossfade at the loop's seam, up to half the loop), the loop's playback
// rate (x the deck speed, pitch follows) and direction. Applied at once to a stutter in progress: length/smoothing
// restart the loop at its start point, rate/direction change the sounding voice in place.
// FX Punch on the final mix (main.cpp's fxPunchApply()): a history ring (allocated by
// audioPunchPrepare(), when the punch overlay opens) replayed while a punch is held.
void audioPunchPrepare();
void audioPunchLoopStart(float seconds);   // LOOP 1/4..1/32, STUTTER: repeat the last `seconds`
void audioPunchReverseStart();
void audioPunchHalfSpeedStart();
void audioPunchTapeStopStart(float seconds);
void audioPunchStop();
void audioPunchCrush(int bits, int hold);  // bit depth (16 = off) and sample-and-hold length (1 = off)
void audioDJSetStutterParams(float lengthSec, float smooth01, float rate, bool reverse);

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
void audioPlayGranular2(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool reverse, float vel, uint8_t playMode = 0, uint16_t attackMs = 5, uint32_t amyTime = UINT32_MAX, uint8_t midiNote = 69);
// FUL mode: startFrac = splits[sliceIdx] (fwd) or 1-splits[sliceIdx+1] (rev)
void audioPlayGranular2Ful(uint8_t oscIdx, uint8_t sampleIdx, bool reverse, float vel, float startFrac);
void audioStopGranular2(uint8_t oscIdx);
bool audioGranular2HasReverse(uint8_t sampleIdx);  // false if PSRAM exhausted during load
uint32_t audioGranular2SampleLenMs(uint8_t sampleIdx);  // total sample duration in ms (0 if not loaded)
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
void audioI303SetAmpEnv(float atkMs, float sus, float decMs, float relMs);  // apply amp EG0 to polyphonic I303 voices
void audioT303SetSustain(float sustain);                                    // 0.0=pluck, 1.0=full sustain
void audioT303PitchBend(float ratio);
void audioT303Wave(uint8_t amyWave);                                        // any AMY wave constant
void audioI303Init(float cutoff, float reso, float envMod, float decay, uint8_t amyWave); // polyphonic 303 (6 voices)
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

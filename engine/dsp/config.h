#pragma once
// Engine-wide compile-time constants (ADR-004). Override with -D on the compiler command line.
// Everything time-based in the engine is derived from these; nothing hardcodes 48000 or 32.

#ifndef ENGINE_SR
#define ENGINE_SR 48000           // sample rate, Hz
#endif

#ifndef ENGINE_BLOCK
#define ENGINE_BLOCK 32           // frames per processing block (power of two)
#endif

// ENGINE_FX_MONO=1: the delay and the reverb compute one channel and send it to both outputs (the dry signal keeps its stereo). It halves the
// delay's cost and its memory and saves about a third of the reverb's cost; the effects lose their stereo width. Off by default.
#ifndef ENGINE_FX_MONO
#define ENGINE_FX_MONO 0
#endif

// ENGINE_FILTER_EXACT=1: the filter recomputes its coefficients for every sample whenever its cutoff is modulated. By default it does that only
// when the modulation is not a smooth line over the block (audio-rate FM, sample & hold) and interpolates the coefficients otherwise.
#ifndef ENGINE_FILTER_EXACT
#define ENGINE_FILTER_EXACT 0
#endif

// ENGINE_REVERB_HALF=1: the reverb tank (delay lines, diffusers, damping, output taps) runs at half the sample rate, 2:1 decimated and 1:2
// interpolated with half-band / cubic FIRs. It halves the reverb's cost and the memory of its lines; the reverb loses some of the top octave
// (its own damping filters are usually below that). The rest of the engine stays at ENGINE_SR. Off by default.
#ifndef ENGINE_REVERB_HALF
#define ENGINE_REVERB_HALF 0
#endif

// The voice ceiling: 32 for the Strings type (ADR-037). The engine's pointer tables are sized by it (about 13 KB of static RAM and 6 KB per
// live plan at 32 on the ESP32-S3); a patch only builds the voices it asks for.
#ifndef ENGINE_MAX_VOICES
#define ENGINE_MAX_VOICES 32
#endif

// Entries of the control -> audio command ring (a power of two). Each entry is about 270 bytes (it can carry a 256 byte blob), so the
// default of 512 costs 137 KB, taken from the engine's bulk heap at init (PSRAM on the ESP32, whose build uses 128).
#ifndef ENGINE_PADSEQ_HITS
#define ENGINE_PADSEQ_HITS 160    // hits of one pattern of the pads' sequencer (sequencer.h), at most 255: 8 bytes each in the Engine object
#endif
static_assert(ENGINE_PADSEQ_HITS > 0 && ENGINE_PADSEQ_HITS <= 255, "ENGINE_PADSEQ_HITS: 1..255 (a chunk counts its pattern's hits in a byte)");

#ifndef ENGINE_CMD_RING
#define ENGINE_CMD_RING 512
#endif

// SC_HOT marks the audio functions that every patch runs (module process() methods). On the ESP32 they are placed in internal instruction RAM:
// the code of flash is read through a 16 KB cache that the display code on the other core shares, so a redraw of the screen evicts the engine's
// code and slows the audio core (and the engine's own code is bigger than the cache, so every block starts with cold misses). IRAM costs the same
// amount of internal RAM as it uses. Define ENGINE_NO_IRAM to turn it off.
#if defined(ARDUINO_ARCH_ESP32) && !defined(ENGINE_NO_IRAM)
#include <esp_attr.h>
#define SC_HOT IRAM_ATTR
#else
#define SC_HOT
#endif
// SC_INLINE: a small helper defined in a header and called from SC_HOT code, forced inline: left out of line, the compiler put its one
// copy in flash (an `inline` function is not SC_HOT) and the audio path called into flash for it (HWV2, 2026-11-19: DelayLine::
// read_hermite, once a sample in the Delay, the Chorus, the Flanger; svf_coef_batch, the Filter's coefficients).
#if defined(__GNUC__) && defined(GRVEP_FUSION_IRAM_ALL)                 // GrvEP-fusion: a plain inline here (see SC_HOT_X)
#define SC_INLINE inline __attribute__((always_inline))
#else
#define SC_INLINE inline
#endif
// GrvEP-fusion: GrvEP's firmware keeps ~50 KB less internal RAM free than the Ritual Machine's, and the IRAM his engine gained between
// our merge base and c972b2e (+53 KB, merged 2026-12-09: the internal heap fell to 0 at boot, the audio task was not created) does not
// fit. SC_HOT_X marks the sites placed in flash again: the Braids / MI render, Pads, Hadamard, Gain, Glitch, the Filter's FM
// coefficient paths and Engine::run / render / transport_block (in flash before the merge too), and OscEngines and the Shaper (in
// IRAM before, their code grew by 10 KB: not in every patch; Osc, the Filter and the envelopes stay). SC_INLINE is a plain inline.
// GRVEP_FUSION_IRAM_ALL gives back his placements.
// 2026-12-15 (the owner: "optimise aussi Hadamard, Glitch et Erosion"): Hadamard's process() back in IRAM (SC_HOT), with GrvEP's Erosion:
// run from the flash, their instruction-cache misses at each block cost as much as their work (board: HD +0.171 -> +0.063 of the block,
// ER +0.081 -> +0.034). Glitch (GL) and DGlitch (GX) gained 0.027 / 0.024 for 3.7 KB of internal RAM: left in the flash (the heap fell to
// 8.8 KB with all four). 2026-12-24: Hadamard and Erosion back in the flash too (4.7 KB of heap: the internal heap fell to ~5 KB while
// SAMPL recorded, the owner could not load samples); they cost their old figures again when used (HD ~+0.17, ER ~+0.08 of the block).
#ifdef GRVEP_FUSION_IRAM_ALL
#define SC_HOT_X SC_HOT
#else
#define SC_HOT_X
#endif

static_assert((ENGINE_BLOCK & (ENGINE_BLOCK - 1)) == 0 && ENGINE_BLOCK >= 8 && ENGINE_BLOCK <= 256,
              "ENGINE_BLOCK must be a power of two in 8..256");
static_assert(ENGINE_SR >= 8000 && ENGINE_SR <= 96000, "ENGINE_SR out of range");

namespace sc {
// GrvEP-fusion: the rate is set at run time (GrvEP's ECO runs everything at 32 kHz, 2026-12-07): ENGINE_SR is the build's
// highest, what buffers are sized for (kMaxSampleRate); kSampleRate / kControlRate are variables, set by set_sample_rate()
// before any graph is loaded (a module computes its coefficients at its load: a change reloads every graph).
constexpr int kMaxSampleRate = ENGINE_SR;
extern int kSampleRate;
constexpr int kBlock      = ENGINE_BLOCK;
extern int kControlRate;                                 // Hz: one control tick per block
void set_sample_rate(int sr);                            // (engine/dsp/config.cpp: Braids' and Plaits' rate-dependent values too)
constexpr int kMaxVoices  = ENGINE_MAX_VOICES;
}  // namespace sc

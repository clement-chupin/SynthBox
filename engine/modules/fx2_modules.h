#pragma once
// More effects. All global scope and stereo (ins L, R; outs L, R) except Comb (a voice-scope processor). Parameters are int32 in the
// units given below; see framework/docs/DESIGN.md (ADR-031) for the choices.
#include "engine/core/command_queue.h"
#include "engine/core/module.h"

namespace sc {

enum Fx2Type : int { T_PHASER = 61, T_FLANGER, T_TREMOLO, T_COMP, T_EQ3, T_SHIFTER, T_CONV, T_COMB,
                     // per-voice (mono: in 0 / out 0, same parameters) versions of the cheap ones, for a branch of the rack before its Para point (ADR-041)
                     T_PHASER_V = 74, T_FLANGER_V, T_TREMOLO_V, T_COMP_V, T_EQ3_V, T_SHIFTER_V };

// Phaser: 2..8 first-order all-pass stages (stages 1..4 = 2, 4, 6, 8) swept by a triangle LFO (R channel 90 degrees ahead).
//   rate  pitch units relative to 1 Hz (12 * 256 per octave)     depth q15 (x 4 octaves of sweep)     center pitch units (MIDI * 256)
//   feedback q15 signed     mix q15 (0.5 = deepest notches)
enum { PHS_RATE, PHS_DEPTH, PHS_CENTER, PHS_FEEDBACK, PHS_STAGES, PHS_MIX, PHS_N };

// Flanger: a modulated delay of the input with feedback.   delay 1/16 ms (center, 0.5 .. 10 ms)   depth q15 (fraction of the delay)
//   rate like the phaser     feedback q15 signed     mix q15 (wet added to the dry signal)
enum { FLG_RATE, FLG_DEPTH, FLG_DELAY, FLG_FEEDBACK, FLG_MIX, FLG_N };

// Tremolo / auto-pan.   rate like the phaser   depth q15   shape 0 sine, 1 triangle, 2 soft square   mode 0 tremolo (both channels), 1 auto-pan
enum { TRM_RATE, TRM_DEPTH, TRM_SHAPE, TRM_MODE, TRM_N };

// Compressor (stereo linked, feed-forward peak detector).   threshold dB (-60 .. 0)   ratio x10 (10 .. 200)   attack ms   release ms
//   makeup dB (0 .. 24)   mix q15 (parallel compression)
enum { CMP_THRESH, CMP_RATIO, CMP_ATTACK, CMP_RELEASE, CMP_MAKEUP, CMP_MIX, CMP_N };

// 3-band EQ: low shelf (150 Hz), peaking mid, high shelf (6 kHz).   gains in 1/10 dB (+-15 dB)   midf pitch units
enum { EQ_LOW, EQ_MID, EQ_MIDF, EQ_HIGH, EQ_N };

// Ring modulator / frequency shifter.   mode 0 ring, 1 shift up, 2 shift down   freq pitch units relative to 1 Hz   mix q15
enum { SFT_MODE, SFT_FREQ, SFT_MIX, SFT_N };

// Convolver (short impulse response, direct form, stereo): built-in cabinets and body resonances, or any IR, played from set_blob.
//   ir / length: what the mapper asked for (the module plays the IR it last received whole, see ConvBlob)     mix q15
//   level q15 (output trim, 0.5 = unity of the normalised IR)
// The IR is computed at control time (conv_builtin_ir: double maths, too slow for the audio thread on the S3) and sent in ConvBlob chunks;
// the module switches IR and length together when the last chunk has arrived. Until then it plays the 1x12 cab at 256 taps (from init).
// On the ESP32-S3 the dot products run on PIE (pie_conv2_s16 in fft_s3.S, 8 multiply-adds per instruction), bit-identical to the C path.
enum { CNV_IR, CNV_LENGTH, CNV_MIX, CNV_LEVEL, CNV_N };
enum { CNVIR_CAB_1X12, CNVIR_CAB_4X12, CNVIR_CAB_BRIGHT, CNVIR_CAB_DARK, CNVIR_ACOUSTIC, CNVIR_VIOLIN, CNVIR_DRUM, CNVIR_PHONE, CNVIR_CUSTOM, CNVIR_COUNT };
constexpr int kConvMaxTaps = 512;
constexpr int kConvChunk = 120;
// One chunk of an IR of `total` taps: taps [start, start + count). The IR becomes active when a chunk ends at `total`.
struct ConvBlob { uint16_t start, count, total, pad; int16_t tap[kConvChunk]; };
static_assert(sizeof(ConvBlob) <= kCmdBlobMax, "a chunk must fit in one command");
// The built-in IR `which` (CNVIR_*) at `len` taps (16 .. 512) as the q15 taps the Convolver plays, into out[kConvMaxTaps] (zeros after len).
// Control time only: double maths, about 5 KB of stack.
void conv_builtin_ir(int which, int len, int16_t *out);
// Fills `out` with the chunks that send `n` taps (n <= kConvMaxTaps); returns how many (at most 5).
int conv_blobs(const int16_t *taps, int n, ConvBlob *out);

// Comb (voice scope): in 0 audio, in 1 pitch CV; out 0. A tuned feedback comb (resonator) that follows the key.
//   tune pitch units (the note plays at `tune` + CV)   feedback q15 signed (negative = odd harmonics only)   damp cutoff pitch units
//   interval semitones of a second comb added to the first (0 = off)   mix q15
enum { CMB_TUNE, CMB_FEEDBACK, CMB_DAMP, CMB_INTERVAL, CMB_MIX, CMB_N };

// Gain (the user, 2026-11-29: "a simple gain module"): out = in x level x trim. The level is what a modulator moves (a VCA: ducking, tremolo,
// a gate); its cable adds to it (full scale = the whole 0 .. 1 range), clamped, a line over the block for a slow source (no zipper), per
// sample for a fast one (amplitude modulation). Trim is a fixed gain after it. About 3 cycles a sample unmodulated, 5 modulated.
//   level q15 (0 .. 1)     trim 1/10 dB (-24 .. +24 dB)
constexpr int T_GAIN = 84, T_GAIN_V = 85;
enum { GAIN_LEVEL, GAIN_TRIM, GAIN_N };

// Glitch (stereo, global; 2026-11-29): a buffer that keeps the last second of its input; while Act is on (its value plus its cable at
// the block's end, at least one half: a macro, a key, an LFO, a sequencer lane) it plays one of three things instead of the input:
//   Repeat   the last `div` of sound before Act, looped (a beat repeat; each pass `decay` quieter)
//   Reverse  the same slice backwards, looped
//   Stop     the live sound slowed to a halt over `div` (a tape stop), then silence
// `div` is a length of the machine clock's beat (Transport::bpm, running or not): GLITCH_DIVS below, at most a second. A Repeat or a
// Reverse reads the new length at the end of each pass (a roll: 1/8 -> 1/16 -> 1/32 while held). Each pass fades in and out over
// about 1.3 ms, and Act fades the glitch in and out over the same, so nothing clicks. Mix blends it with the input (a cable moves it).
//   mode GLTM_*     act q15     div 0 .. GLITCH_DIVS - 1     mix q15     decay q15 (per pass)
constexpr int T_GLITCH = 86;
// GrvEP-fusion (2026-12-11): auto (0 / 1) = at each beat of the clock a draw: with the chance `prob` (q15) the glitch plays that beat
// (Act's own value ignored; its cable still turns it on).
enum { GLT_MODE, GLT_ACT, GLT_DIV, GLT_MIX, GLT_DECAY, GLT_AUTO, GLT_PROB, GLT_N };
enum { GLTM_REPEAT, GLTM_REVERSE, GLTM_STOP };
constexpr int GLITCH_DIVS = 10;     // 1/2 1/4 1/4T 1/8 1/8T 1/16 1/16T 1/32 1/32T 1/64 (of a whole note; 1/4 = a beat)
constexpr int kGlitchMaxMs = 1000;

// GrvEP-fusion (2026-12-11): Erosion (stereo, global), after the idea of Ableton's (none of its code): a delay of about a millisecond whose
// time is modulated by a sine or by band-passed noise, at audio rates: the sidebands / grit of a worn digital signal. The dry path is
// delayed alike (no comb at Mix < 100 %).
//   mode EROM_*     freq: the FX rate unit (12 kSemi per octave of Hz, as T_SHIFTER)     width q15 (the noise's band: narrow .. wide)
//   amount q15 (a cable adds to it)     mix q15
constexpr int T_EROSION = 87;
enum { ERO_MODE, ERO_FREQ, ERO_WIDTH, ERO_AMOUNT, ERO_MIX, ERO_N };
enum { EROM_SINE, EROM_NOISE, EROM_WIDE };

// GrvEP-fusion (2026-12-11): DGlitch (stereo, global): digital accidents on the sound going through, at random moments. Density sets how
// often (none .. almost always), Destroy how hard (and a little how long), Type which accident: STUT a tiny loop of what just played
// (a skipping buffer), SKIP the read jumping back into the last ~180 ms (a scratched CD), BITS a bit / rate crusher burst, DROP the sound
// cut in packets (dropouts), ERR bit errors (data corruption), ALL one of those drawn per accident. Each accident fades in and out
// over ~0.5 ms; Mix blends it with the input.
//   type DGT_*     density q15     destroy q15 (a cable adds to it)     mix q15
constexpr int T_DGLITCH = 88;
enum { DGL_TYPE, DGL_DENSITY, DGL_DESTROY, DGL_MIX, DGL_N };
enum { DGT_STUT, DGT_SKIP, DGT_BITS, DGT_DROP, DGT_ERR, DGT_ALL };

void register_fx2_modules(Registry &reg);

}  // namespace sc

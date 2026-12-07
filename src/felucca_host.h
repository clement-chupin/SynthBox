#pragma once
// GrvEP's host for the Felucca-Engines (felucca/, MIT, Hügelton Instruments: ANALOG LOFI TRIO WHEEL NOISE PHASE) and
// for MODE_BAUD's Virtual Analog engine (src/baud_va.c, GrvEP's own, after Baud Girl's FM-1+VA manual). Two parts (FM1,
// FM2, fe_part()) of NVOICE voices each, rendered CTL (32) samples at a time, mono, at the engines' own 44.1 kHz.
//
// Thread rule: every fe_* function but the read-only name / count / descriptor ones is called on the AUDIO thread
// only (audio_engine.cpp posts the UI's requests through its own queue and applies them before a render).
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FE_ENG_VA 6            // engine index of MODE_BAUD's VA engine; 0..5 are Felucca's
#define FE_BLOCK  32           // samples per fe_render() call (the engines' CTL)

const char *fe_engine_name(int e);                    // "ANALOG" .. "PHASE", "VA"
// The bank (src/fm1_bank.inc): 128 instruments in 8 categories, in category order.
int         fe_inst_count(void);
const char *fe_inst_name(int i);
int fe_inst_mono(int i);                              // 1: one voice that glides (acid, leads), 0: polyphonic
float       fe_inst_gain(int i);                      // its level make-up (src/fm1_gain.inc, tools/fm1_levels.py)
int         fe_inst_cat(int i);
int         fe_inst_engine(int i);
int         fe_cat_count(void);
const char *fe_cat_name(int c);

// The four parameters on the knobs (Felucca's HOME knobs: engine_t.knob; VA: Cutoff, Resonance, Filter Env,
// Filter Decay, Baud Girl's defaults): label, range, value.
const char *fe_knob_label(int e, int k);
void        fe_knob_range(int e, int k, int *mn, int *mx);

void fe_init(void);
void fe_part(int p);                                  // the part (0 FM1, 1 FM2) the next calls act on (audio thread)
#define FE_PARTS 2
#define FE_NVOICE 8            // voices a part (felucca_host.c's NVOICE)
void fe_load_inst(int i);                             // instrument i: every voice stops, the knobs take its values
void fe_load_inst_hold(int i, int hold);              // the same; hold: polyphonic, a held note keeps its level (OMNI)
int  fe_knob_get(int k);                              // the current engine's knob k (its own range)
int  fe_inst_knob(int i, int k);                      // instrument i's own value of knob k (not loaded)
void fe_knob_set(int k, int v);
void fe_note_on(uint8_t note, uint8_t vel);
void fe_note_off(uint8_t note);
void fe_all_off(void);
void fe_set_joy(int bend16, int cut);                 // the joystick: a pitch bend (16 a semitone), a cutoff offset (knob units << 8)
// Adds one block (FE_BLOCK samples, mono, voice level ~VOICE_FS) to out. Returns the voices that rendered (0: silent).
int  fe_render(int32_t *out);
/* The same in steps, so that two cores can share a part's voices (audio_engine.cpp): begin (the block's work), the voices of a mask
 * each into its own out (the voices stopped over the cap into *stopped), then stopped and end (the post, into the summed out). */
uint32_t fe_active_mask(void);
void fe_render_begin(void);
int  fe_render_voices(int32_t *out, uint32_t mask, uint32_t *stopped);
void fe_render_stopped(uint32_t stopped);
int  fe_render_end(int32_t *out);
int  fe_voices_active(void);                          // the part's sounding voices (not counting those fading out over the cap)
int  fe_voice_cap(void);                              // the voices it may sound (1..NVOICE; audio_engine.cpp lowers it under load)
void fe_set_voice_cap(int n);
int  fe_voice_cap_of(int part);                       // a part's cap, from any thread (g_pt untouched)                         // (above the new cap the oldest fade out over one block)

#ifdef __cplusplus
}
#endif

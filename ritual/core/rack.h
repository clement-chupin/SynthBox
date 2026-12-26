#pragma once
// The synth "rack": an ordered list of module slots the user builds on screen.
// Pure data + rules (no drawing, no audio). The audio engine will compile it later.
//
// Signal rules (left to right):
//  - Audio modules (OSC, FILTER, SAT) form ONE serial chain in slot order, skipping
//    modulators. Each audio module's input is the previous audio module's output and its
//    output goes to the next audio module, or to the OUT at the end of the rack.
//  - A source (OSC, SM = sampler) ADDS its signal to the running chain; a processor (FILTER, SAT)
//    processes everything to its left. So "OC OC FL SA" = two oscillators summed, then
//    filtered, then saturated; "OC FL OC" filters only the first oscillator.
//  - Modulators (LFO, MSEQ, ENV) are not in the audio chain; each has a target:
//    a parameter of any other module (follows the module when slots shift).
//    An OSC is always a source in the chain. Given a target, its own output (at its own pitch)
//    also modulates that parameter (FM, AM, ...); its Mute switch silences it in the chain
//    while the modulation stays intact.
//
// Rows (ADR-041): two branches and row M.
//  - Every module sits on one of RACK_ROWS rows (slot.row). Rows 0 and 1 are two parallel branches: the same notes and voices, each a
//    chain as above (a source adds to its row, a processor processes what is to its left in its row). Row M (ROW_M) is a chain on the sum
//    of both branches (the MIX: rack_t.br_lvl / br_pan, level and pan of each branch); it runs once (shared), then the output.
//    The slot array keeps one global order; a row is that order filtered by row. A modulator's row is only where the editor shows it.
//  - Para: a processor of a branch with slot.para on runs once on the sum of the branch's voices, and so does everything after it in
//    that branch (rack_shared_start). The heavy FX (rack_type_shared_only) always run shared, so they start the shared part too.
//    One way only: a module that must run per voice (rack_type_voice_only: sources, the resonator) cannot follow the shared start of its
//    branch, nor sit in row M. The shared start's slot.penv says how the shared envelopes follow the keys (para_env_t).
//  - FM and Strings have no branches: their voices feed row M.
//
// The pads' FX rack (ADR-041 decisions 23, 47-49): a rack_t with `fx` set is the Pads section's three FX chains. Its rows are FXA, FXB,
// FXC, each a chain of up to RACK_FX_SLOTS effect modules (what row M takes: the effects, the filter, the saturator; no sources, no
// modulators, no Para); `fx_route` says how the chains follow each other. The pads enter at Dry / A / B / C (pad_t.bus).
#include <stdbool.h>
#include <stdint.h>
#include "core/synth_config.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RACK_MAX 16                 // slots, shared by the rows (the rack strip of the UI scrolls sideways, see RACK_VIS in ui_internal.h)
#define RACK_ROWS 3
#define RACK_SHOWN 3                // the values a module's wide tile shows on the RACK map (R1..R3 drive them there)
#define RACK_BRANCHES 2             // rows 0 and 1
#define ROW_M 2                     // the chain on the sum of the branches
#define RACK_FX_SLOTS 4             // modules per chain of the pads' FX rack
typedef enum { RACK_ROUTE_A_B_C, RACK_ROUTE_AB_C, RACK_ROUTE_ABC, RACK_ROUTE_AC_AB, RACK_ROUTE_COUNT } rack_route_t;   // '/' side by side, '+' in a row
#define RACK_OUT (-2)               // returned by rack_audio_next(): goes to the output (a branch: to the MIX of row M)
#define RACK_NONE (-1)

// Order must match MODULES in tools/gen_module_sprites.py. New types are appended (the order is the meaning of slot.type).
typedef enum {
    MOD_OSC, MOD_FILTER, MOD_SAT, MOD_LFO, MOD_MSEQ, MOD_ENV, MOD_SAMPLER, MOD_EG, MOD_COMB,
    MOD_TREM, MOD_EQ, MOD_RING, MOD_PHASER, MOD_FLANGER, MOD_COMP,                            // FX: per voice, or shared after a Para point / in row M
    MOD_DELAY, MOD_REVERB, MOD_CHORUS, MOD_SPECTRAL, MOD_CAB, MOD_ENSEMBLE,                   // FX: always shared (rack_type_shared_only)
    MOD_VEL,                                                                                  // a modulator: the note's velocity (user, 2026-10-11)
    MOD_HADAMARD,                                                                             // FX, always shared: the 8-line FDN reverb (2026-11-18)
    MOD_FOLLOW,                                                                               // a modulator fed by audio cables: an envelope follower (2026-11-29)
    MOD_GAIN,                                                                                 // FX, cheap: a level a modulator moves (a VCA) and a trim (2026-11-29)
    MOD_GLITCH,                                                                               // FX, always shared: Repeat / Reverse / Stop while Act is on (2026-11-29)
    MOD_EROSION,                                                                              // GrvEP-fusion: FX, always shared: a short delay modulated by a sine / noise (2026-12-11)
    MOD_RAND,                                                                                 // GrvEP-fusion: a modulator: random values at a rate, stepped or gliding (2026-12-11)
    MOD_DGLITCH,                                                                              // GrvEP-fusion: FX, always shared: digital accidents at random (2026-12-11)
    MOD_DX7, MOD_STRSRC,                                                                      // GrvEP-fusion: sources like an OSC: a DX7 voice, a Strings voice (2026-12-11)
    MOD_FM1SRC,                                                                               // GrvEP-fusion: FM1 (the Felucca host) as a shared source (2026-12-11)
    MOD_DELAY2,                                                                               // GrvEP-fusion (2026-12-15): the ORIGINAL engine Delay, off the menu (DL plays Delay2 since the same day); DL's parameters
    MOD_INPUT,                                                                                // GrvEP-fusion: the device's audio input as a shared source (GrvEP's Input module) (2026-12-15)
    MOD_TAPE, MOD_SLICER, MOD_DUCK, MOD_CRUSH,                                                // GrvEP-fusion: the master FX grid's own FX (GrvEP's modules), always shared (2026-12-19)
    MOD_MFM1, MOD_MDX7, MOD_MDRUMS, MOD_MMPC, MOD_MSIREN,                                     // GrvEP-fusion: GrvEP's modes as shared sources: their output into the rack (2026-12-19)
    MOD_DRIVE,                                                                                // GrvEP-fusion: the master's DRIVE (GrvEP's module), always shared (2026-12-23)
    MOD_RANDHIT,                                                                              // GrvEP-fusion: RAND, each hit / note of GrvEP's modes varied (no audio node) (2026-12-23)
    MOD_TYPE_COUNT
} module_type_t;

#define MOD_PARAM_MAX 20    // editable parameters per module (floats; enums store their index)

// Parameter indexes (slot.v[i]) per module type. See the descriptor tables in rack.c.
enum { MP_OC_WAVE, MP_OC_PW, MP_OC_LEVEL, MP_OC_COARSE, MP_OC_FINE, MP_OC_MUTE, MP_OC_DEPTH, MP_OC_MORPH, MP_OC_QUAL, MP_OC_HARM,
       MP_OC_COMB,     // GrvEP-fusion: MP_OC_COMB, how it joins the sources before it in its row: 0 Add (summed), 1 Mul (multiplied: ring)
       MP_OC_SYNC };   // GrvEP-fusion (2026-12-25): Off / On, a hard sync on the row's first OSC (classic waves; its phase starts again at each of
                       // that one's periods)
#define OC_FIRST_MI 27         // generator numbers 27.. are the Mutable Instruments models (engine MiOsc, ADR-039; their order is MiModel in mi_osc.h)
#define OC_WAVE_COUNT 74       // 6 classic waves + 21 engines + 47 models; MP_OC_HARM: the models' third control (Plaits' harmonics)
#define OC_FIRST_ENGINE 6      // generator numbers 0..5 are the classic waves, 6.. the engines (Karp Modal FM2 Fold SSaw Vowel Add Dust Strng Gendy Rossl CA Pulsar Tonew FOF Terra Scan Wind Foley Byte SubH); PW becomes Timbre, Mrph = morph
                               // MP_OC_QUAL: Blep / Mip / Naive for Saw, Pulse, Tri and the Strng engine (Blep = Mip there)
enum { MP_FL_TYPE, MP_FL_CUT, MP_FL_RES, MP_FL_ENVAMT, MP_FL_A, MP_FL_D, MP_FL_S, MP_FL_R, MP_FL_ACV, MP_FL_DCV, MP_FL_RCV, MP_FL_FMQ };
                               // MP_FL_FMQ (its cog): Hi / Mid / Lo, the coefficients under audio-rate cutoff FM every 1 / 2 / 4 samples (engine FLT_FM_Q)
enum { MP_SA_MODE, MP_SA_DRIVE, MP_SA_MIX };
enum { MP_LF_SHAPE, MP_LF_RATE, MP_LF_DEPTH };
enum { MP_VL_DEPTH };
enum { MP_EN_A, MP_EN_D, MP_EN_S, MP_EN_DEPTH, MP_EN_R, MP_EN_HOLD, MP_EN_START, MP_EN_ACV, MP_EN_DCV, MP_EN_RCV };
// EG (four-point envelope): point i (0..3) = v[3 i] time ms (0 = unused), v[3 i + 1] level %, v[3 i + 2] curve %; then:
enum { MP_EG_SUS = 12, MP_EG_REL, MP_EG_RCV, MP_EG_ONE, MP_EG_DEPTH };
enum { MP_RS_TUNE, MP_RS_FB, MP_RS_DAMP, MP_RS_INT, MP_RS_MIX };    // RS (tuned resonator): Crs st, Fb %, Dmp Hz, Int st, Mix
enum { MP_MS_POOL };    // MS: index into rack_t.ms (not editable)
// FX modules: the parameters of the effect (the former FX rack's), in the rack's units
enum { MP_TR_RATE, MP_TR_DEPTH, MP_TR_SHAPE, MP_TR_MODE };
enum { MP_EQ_LOW, MP_EQ_MID, MP_EQ_MIDF, MP_EQ_HIGH };
enum { MP_RG_MODE, MP_RG_FREQ, MP_RG_MIX };
enum { MP_PH_RATE, MP_PH_DEPTH, MP_PH_FB, MP_PH_MIX };                     // also the flanger (MP_PH_* = MP_FG_*)
enum { MP_CP_THR, MP_CP_RATIO, MP_CP_REL, MP_CP_GAIN };
enum { MP_DL_TIME, MP_DL_FB, MP_DL_MIX, MP_DL_PONG, MP_DL_SYNC };   /* (SYNC: GrvEP-fusion) */
enum { MP_RV_MIX, MP_RV_DEC, MP_RV_SIZE, MP_RV_DAMP, MP_RV_QUAL, MP_RV_OUT };   // its cog: Qual Hi / Lo (the tank at 24 / 12 kHz), Out Mono / Stereo
enum { MP_CH_MODE, MP_CH_MIX };
enum { MP_SP_MODE, MP_SP_SHIFT, MP_SP_AMT, MP_SP_MIX, MP_SP_HOLD, MP_SP_LO, MP_SP_HI };
enum { MP_CB_IR, MP_CB_LEN, MP_CB_MIX, MP_CB_LEVEL };
enum { MP_ES_RATE, MP_ES_DEPTH, MP_ES_SHIM, MP_ES_MIX };
enum { MP_HD_MIX, MP_HD_DEC, MP_HD_SIZE, MP_HD_DAMP, MP_HD_DIFF, MP_HD_MOD };   // Dec: T60 in seconds; Diff, Mod behind the cog
// EF (envelope follower): the level of the audio cabled into it (any audio module's, either scope), Atk / Rel in ms, Gain its sensitivity,
// Dpth like an LFO's. It runs once (shared) when a source or a target of it is shared, else per voice (rack_slot_is_shared).
enum { MP_EF_ATK, MP_EF_REL, MP_EF_GAIN, MP_EF_DEPTH };
// GN (gain): Lvl 0 .. 1 (what a modulator moves: ducking, tremolo, a gate), Gain the trim after it in dB.
enum { MP_GN_LVL, MP_GN_GAIN };
// GL (glitch): Mode Repeat / Reverse / Stop, Act 0 / 1 (on from one half: a macro, a key, any modulator), Div a note length at the
// tempo (1/2 .. 1/64, triplets), Mix; Dec behind the cog (each repeat quieter).
// GrvEP-fusion (2026-12-11): Act Off / On / Auto (a draw at each beat: with the chance Prob, the glitch plays that beat), Prob.
enum { MP_GL_MODE, MP_GL_DENS, MP_GL_DIV, MP_GL_MIX, MP_GL_FADE };   // GrvEP-fusion: Dens (the chance a beat repeats) in Act's place, Dec named Fade
// ER (erosion, GrvEP-fusion): Mode Sine / Noise / Wide (noise L and R apart), Freq the sine's or the noise band's centre, Width the band,
// Amt the depth (what a modulator moves), Mix.
enum { MP_ER_MODE, MP_ER_FREQ, MP_ER_WIDTH, MP_ER_AMT, MP_ER_MIX };
// RD (random, GrvEP-fusion): Rate a new value N times a second, Smth 0 = steps .. 1 = a glide over the step, Dpth as an LFO's.
enum { MP_RD_RATE, MP_RD_SMOOTH, MP_RD_DEPTH };
// GX (glitch, GrvEP-fusion): Type Stut / Skip / Bits / Drop / Err / All, Dens how often, Dest how hard (what a modulator moves), Mix.
enum { MP_GX_TYPE, MP_GX_DENS, MP_GX_DEST, MP_GX_MIX };
// DX (FM DX7 as a source, GrvEP-fusion): Patch 1..128 (the factory bank), Algo 1..32 and Fb 0..1 (the patch's, set again when the patch
// changes), Lvl. Its own envelopes: a branch whose sources are all DX / ST skips the AMP ENV.
enum { MP_DX_PATCH, MP_DX_ALGO, MP_DX_FB, MP_DX_LVL };
// ST (Strings as a source, GrvEP-fusion): the Strings voice's values (the STRINGS type's page), its own ADSR and one-pole low-pass.
enum { MP_SS_WAVE, MP_SS_OSC, MP_SS_DET, MP_SS_MIX, MP_SS_PW, MP_SS_LVL, MP_SS_A, MP_SS_D, MP_SS_S, MP_SS_R, MP_SS_LP, MP_SS_LPCUT,
       MP_SS_LPENV, MP_SS_LPKEY };
enum { MP_IN_LVL, MP_IN_SEL, MP_IN_GAIN };
// GrvEP-fusion (2026-12-19): the master FX grid's TAPE (TP), SLICER (SL, on RACK's clock), DUCK (DK, on its clock), CRUSH (CR).
enum { MP_TP_WOW, MP_TP_FLUT, MP_TP_AGE, MP_TP_MIX };
enum { MP_SL_DIV, MP_SL_PAT, MP_SL_DEPTH, MP_SL_LEN };
enum { MP_DK_DIV, MP_DK_DEPTH, MP_DK_REL };
enum { MP_CR_BITS, MP_CR_DOWN, MP_CR_MIX };
// GrvEP-fusion (2026-12-23): DRIVE (DV: OVRD / DIST / FUZZ / FOLD, the loudness kept), RAND (RH: Prob / Ampl, read by GrvEP's modes).
enum { MP_DV_TYPE, MP_DV_DRIVE, MP_DV_TONE };   // (no level since 2026-12-24: the output follows the input's loudness)
enum { MP_RH_PROB, MP_RH_AMPL };
// GrvEP-fusion (2026-12-19): a GrvEP mode as a module (FM1, DX7, DRUMS, MPC, SIREN): the mode itself (its sound, patterns, sequencer), its
// output taken into the rack's shared chain instead of the master mix; F4 opens its interface. Lvl 0..2.
enum { MP_MD_LVL };
static inline bool rack_is_mode_module(int t) { return t >= MOD_MFM1 && t <= MOD_MSIREN; }   // GrvEP-fusion: IN, the audio input: its level (0..2), the codec's input 1 / 2, the PGA (0..24 dB)
enum { MP_F1_INST, MP_F1_K1, MP_F1_K2, MP_F1_K3, MP_F1_K4, MP_F1_LVL };   // GrvEP-fusion: FM1's instrument (1..128), its four knobs (0..1 of their range)
// SM (sampler): File = catalog index + 1 (0 = none), Slc 0 = whole sample / n = slice n, Out values are indexes of the enums in rack.c
enum { MP_SM_FILE, MP_SM_LEVEL, MP_SM_COARSE, MP_SM_FINE, MP_SM_LOOP, MP_SM_REV, MP_SM_START, MP_SM_TRACK, MP_SM_SLICE, MP_SM_SMODE };    // MS: index into rack_t.ms (not editable)

/* ---- Motion sequencer data (MS modules). Too big for slot.v[], so it lives in a small pool in rack_t; the MS slot's v[MP_MS_POOL]
 *      holds its pool index. Meaning of the fields: see engine/modules/motion_seq.h. ---- */
#define MS_LANES 4
#define MS_STEPS 16         // = SEQ_MAX_STEPS
#define MS_POOL  2          // MS modules a rack can hold

typedef struct {
    uint8_t  val[MS_STEPS];     // 0..100 (%)
    uint16_t active;            // bit i: step i takes part
    uint8_t  tgt_id;            // module id of the target, 0 = none
    uint8_t  tgt_param;         // parameter index in that module (rack_param_name)
    uint8_t  linear;            // 0 = STEP, 1 = LINEAR (between active steps)
    uint8_t  bipolar;           // 1 = value 50 is "no change", 0 = value 0 is "no change"
    float    depth;             // like a modulator's Dpth
} ms_lane_t;

typedef struct { ms_lane_t lane[MS_LANES]; } ms_pattern_t;

typedef struct {
    uint8_t type;        // module_type_t
    uint8_t id;          // unique, stable while the module exists (slot index changes)
    uint8_t tgt_id;      // modulators: id of the targeted module, 0 = none
    uint8_t tgt_param;   // modulators: parameter index in the target (see rack_param_name)
    uint8_t row;         // 0..RACK_ROWS-1: branch 1, branch 2, ROW_M (a modulator's row is only where the editor shows it)
    uint8_t para;        // a branch processor: 1 = from here on the branch runs once on the sum of its voices (rack_set_para)
    uint8_t penv;        // para_env_t: how the shared envelopes follow the keys, read on the branch's shared start (rack_shared_start)
    uint8_t cut;         // an audio module: 1 = its chain cable (to the next audio module of its row, or the MIX / the output) removed
    float   out_lvl;     // ... that cable's level, 0..1 (1 when made; a source's is its own Lvl instead: rack_chain_level)
    uint8_t loose;       // an audio module outside its row's chain (added from the map's header, cabled by hand): no chain cable in or
                         // out, its neighbours chain past it; where it sits in its row says only whether it runs per voice or once
    float   v[MOD_PARAM_MAX];   // the module's own parameter values (see rack_mparam_*)
    uint8_t shown[RACK_SHOWN];  // the values its wide tile on the RACK map shows, which R1..R3 drive there: parameter index + 1, 0 = free
                                // (chosen with Mod + Select on its page; the free places take the defaults: synth_ui_map_shown)
} rack_slot_t;

/* ---- Cables beyond the chain and a modulator's first target (the user, 2026-11-18: "Audio to"; apps/ritual_machine/docs/UI.md step 12).
 *      Audio: a module's output into a filter, a saturator, a resonator or an effect further down the signal (it sums what comes in), at a
 *      level. The chain's own cable is one too (rack_slot_t.cut, .out_lvl). Modulation: a modulator's targets after its first (tgt_id /
 *      tgt_param and its Dpth), each with its parameter and depth. At most RACK_AUDIO_MAX audio cables into a module and as many out of it,
 *      RACK_MOD_MAX targets per modulator. A cable joins modules by id; deleting a module deletes its cables. ---- */
#define RACK_CABLES    32
#define RACK_AUDIO_MAX 4
#define RACK_MOD_MAX   6
#define RACK_SENDS     2       // shared modules that voice modules may cable into (each takes one of the engine's send buses)
typedef enum { CABLE_AUDIO, CABLE_MOD } rack_cable_kind_t;
typedef struct {
    uint8_t kind;        // rack_cable_kind_t
    uint8_t from, to;    // module ids
    uint8_t param;       // CABLE_MOD: the target's parameter (rack_param_name)
    float   amt;         // CABLE_AUDIO: its level 0..1; CABLE_MOD: its depth in the target's unit (rack_depth_unit)
} rack_cable_t;

typedef struct {
    rack_slot_t slot[RACK_MAX];
    int         count;
    uint8_t     fx;        // 1 = the pads' FX rack (rows = the chains FXA / FXB / FXC)
    uint8_t     fx_route;  // rack_route_t (an FX rack)
    float       br_lvl[RACK_BRANCHES], br_pan[RACK_BRANCHES];   // the MIX at the start of row M: each branch's level (0..1) and pan (-100..100 %)
    synth_config_t cfg;    // general settings (synth type, voices, volume): the GENERAL tab
    ms_pattern_t ms[MS_POOL];   // motion sequencer patterns (see ms_lane_t)
    rack_cable_t cable[RACK_CABLES];   // the cables beyond the chains and the first targets (see rack_cable_t)
    int          n_cables;
} rack_t;

void rack_init(rack_t *r);    // small demo rack (osc, filter, saturator, LFO; delay and reverb in row M; the tests build on it)
void rack_init_sampler(rack_t *r, int file, int loop);   // dev / measurement patch: one sampler (catalog index `file`, loop mode 0 file / 1 off / 2 fwd / 3 ping-pong) into one filter, no effects
void rack_init_startup(rack_t *r);   // the patch the device starts with: four oscillator engines into a filter, delay and reverb in row M
void rack_clear(rack_t *r);   // no modules, default general settings
void rack_init_fx(rack_t *r); // the pads' FX rack, empty, chains side by side
const char *rack_route_name(int route);          // "A/B/C", "A+B/C", "A+B+C", "A+C/A+B"
// The chains' CPU load on the prototype in percent, with all 8 pad voices sounding (measured costs per module, rack.c): over 100 the
// audio drops out. Shown on the FX page; nothing is refused (decision 47).
int  rack_fx_load_pct(const rack_t *fx);
int  rack_fx_param_count(module_type_t t);       // the parameters a chain uses of a module (a filter there has no envelope: Type, Cut, Res)

// Edits. Return false when impossible (full / bad position / against the row rules).
bool rack_insert(rack_t *r, int pos, module_type_t type);   // shifts slots >= pos to the right; row 0 (branch 1), no rule checks
bool rack_insert_row(rack_t *r, int pos, int row, module_type_t type);    // the same on `row`, with the row rules (rack_can_insert)
bool rack_delete(rack_t *r, int pos);                       // clears modulators that targeted it
bool rack_set_row(rack_t *r, int slot, int row);            // moves a module to another row (same slot order), with the row rules
int  rack_add_m(rack_t *r, module_type_t type);             // appends a module to row M (patch setup); its slot, RACK_NONE when refused

// Rows, Para (ADR-041)
bool rack_is_fx(module_type_t t);                // an FX module
bool rack_type_shared_only(module_type_t t);     // the heavy FX: always shared (they start their branch's shared part)
bool rack_type_voice_only(module_type_t t);      // follows the key, so per voice only: the sources and the resonator
bool rack_is_processor(module_type_t t);         // an audio module that processes the chain (not a source)
bool rack_takes_audio(module_type_t t);          // audio cables may come into it: a processor, or the envelope follower
bool rack_can_para(const rack_t *r, int slot);   // a branch processor that may carry the Para switch (not a heavy FX: always shared)
bool rack_set_para(rack_t *r, int slot, bool on);   // false when refused (a per-voice module after it in the branch)
int  rack_shared_start(const rack_t *r, int row);   // a branch's first shared slot (Para on, or a heavy FX), RACK_NONE: all per voice
bool rack_slot_is_shared(const rack_t *r, int slot);   // runs once: row M, from its branch's shared start on; a modulator: its target's
bool rack_can_insert(const rack_t *r, int pos, int row, module_type_t t);   // what rack_insert_row checks

// Module type info
const char *rack_type_code(module_type_t t);     // "OC"
const char *rack_type_name(module_type_t t);     // "Oscillator"
bool        rack_is_audio(module_type_t t);      // part of the audio chain
bool        rack_is_modulator(module_type_t t);  // pure modulator type (LFO, MSEQ, ENV)
bool        rack_can_target(module_type_t t);    // has a single target setting (LFO, ENV and OSC; MS has one per lane)
int         rack_param_count(module_type_t t);
const char *rack_param_name(module_type_t t, int p);       // short (<= 4 chars): "Cut"
const char *rack_param_long(module_type_t t, int p);       // "Cutoff"

// The module's own editable parameters (what its pages show), stored in slot.v[].
int         rack_mparam_count(module_type_t t);
const char *rack_mparam_label(module_type_t t, int i);
/* GrvEP-fusion (2026-12-23): the Delay's Sync value (its index) as a length in 96ths of a beat; 0 = off (the Time in ms) */
int rack_delay_sync_units(int idx);
const char *rack_slot_mparam_label(const rack_slot_t *s, int i);   // the same, as this module shows it (an engine's PW is "Timb")
bool        rack_mparam_adjust(rack_slot_t *s, int i, int dir);                   // true if changed
// Continuous access for knobs (as param_norm in synth_params.h): 0..1 of the range, of the log range for a logarithmic one; not enumerations.
// set_norm rounds to the decimals the parameter shows.
bool        rack_mparam_is_continuous(module_type_t t, int i);
float       rack_mparam_norm(const rack_slot_t *s, int i);
bool        rack_mparam_set_norm(rack_slot_t *s, int i, float n);
// Defaults (ADR-046 phase 5): value i, or every value of a module, back to what a new module starts with (the sampler's File, the
// motion sequencer's pool stay). True if one changed.
bool        rack_mparam_reset(rack_slot_t *s, int i);
bool        rack_slot_reset(rack_t *r, int slot);
void        rack_mparam_format(const rack_slot_t *s, int i, char *out, int n);    // "4.0kHz", "Saw"
// The OSC's Wav is a position in a list ordered simple to complex; a generator's own number (the classic waves 0..5, the engines
// OC_FIRST_ENGINE.., the models OC_FIRST_MI..) is what the engine and the previews use. Each entry also has a type, 'A'..'E' (rack.c).
int         rack_wave_id(int wav);     // Wav (position) -> the generator's number
int         rack_wave_pos(int id);     // the generator's number -> Wav
char        rack_wave_class(int wav);  // A one shape, B blends / stacks, C shaped / table-based, D formant / physical / drums, E noise / chaos / stochastic

// Lookup / connections
int  rack_find(const rack_t *r, int id);                   // slot index or RACK_NONE
int  rack_audio_prev(const rack_t *r, int slot);           // previous audio slot or RACK_NONE
int  rack_audio_next(const rack_t *r, int slot);           // next audio slot or RACK_OUT
bool rack_has_signal(const rack_t *r, int slot);           // a source exists at or before slot (row M: a branch has one, or FM / Strings)
bool rack_slot_is_mod(const rack_t *r, int slot);          // modulator type, or an OSC that has a target (it is also in the audio chain)
bool rack_slot_is_audio(const rack_t *r, int slot);        // in the audio chain (OSC, FILTER, SAT)

// Modulator target editing. dir = +1 / -1. Target cycles: none, each other module, none...
void rack_cycle_target(rack_t *r, int slot, int dir);
void rack_cycle_param(rack_t *r, int slot, int dir);
bool rack_set_target(rack_t *r, int slot, int target, int param);   // modulator `slot` drives parameter `param` of slot `target` (its depth reset); false: refused
bool rack_unlink(rack_t *r, int slot);     // every cable of `slot` gone, both ways: modulation, audio (its chain cables in and out cut); false: none

// The cables (rack_cable_t). A refusal says why in `why` (may be NULL): "4 FL takes no audio", "a loop", ...
float rack_chain_level(const rack_t *r, int slot);                  // an audio module's chain cable level (a source: its Lvl)
void  rack_set_chain_level(rack_t *r, int slot, float v);
int   rack_chain_to(const rack_t *r, int slot);                     // where its chain cable goes: a slot, RACK_OUT (the MIX / the output), RACK_NONE (cut)
int   rack_audio_ins(const rack_t *r, int slot);                    // audio cables into it (its chain's and the others)
int   rack_audio_outs(const rack_t *r, int slot);                   // ... out of it
int   rack_mod_targets(const rack_t *r, int slot);                  // a modulator's targets (its first and the cables)
bool  rack_audio_can(const rack_t *r, int from, int to, char *why, int n);
bool  rack_audio_connect(rack_t *r, int from, int to);              // level 1; false: refused (rack_audio_can)
bool  rack_mod_can(const rack_t *r, int from, int to, char *why, int n);
bool  rack_mod_connect(rack_t *r, int from, int to, int param);     // its first target if it has none, else a cable (depth: the unit's default)
void  rack_cable_remove(rack_t *r, int k);
void  rack_cable_cycle_param(rack_t *r, int k, int dir);            // a modulation cable's parameter, the next one of its target (its depth reset)
void  rack_target_remove(rack_t *r, int slot);                      // a modulator's first target gone (its next cable, if any, becomes the first)
bool  rack_cable_adjust(rack_t *r, int k, int dir);                 // a level by 0.05, a depth by its unit's step; true if changed
void  rack_cable_format(const rack_t *r, int k, char *out, int n);  // "0.80", "+2.00oct"
bool  rack_audio_reaches(const rack_t *r, int from, int to);        // the audio of slot `from` gets to slot `to` (chains and cables)
// A module outside the chains (the map's Add, its header): at the end of `row` (else its start), loose when it is an audio module; a
// modulator without a target. Its slot, RACK_NONE when the rack refuses it there.
int   rack_add_loose(rack_t *r, int row, module_type_t type);

// Motion sequencer lanes (slot must be an MS). A lane's target is a (module, parameter) pair the engine mapper can realise.
ms_pattern_t *rack_ms(rack_t *r, int slot);
const ms_pattern_t *rack_ms_const(const rack_t *r, int slot);
void rack_ms_cycle_target(rack_t *r, int slot, int lane, int dir);                  // none, then every realisable (module, parameter) pair
bool rack_ms_target_ok(module_type_t t, int param);                                 // can a lane drive this parameter?
void rack_ms_target_name(const rack_t *r, const ms_lane_t *l, char *buf, int n);    // "FL1 Cut" or "--"
bool rack_ms_adjust_step(ms_lane_t *l, int step, int dir);                          // value 0..100 in steps of 5 (true = changed)
void rack_ms_toggle_step(ms_lane_t *l, int step);

// Modulation depth in the target's own unit. A modulator's Dpth (and an MS lane's) is a signed value in st (pitch), oct (cutoff, drive) or %
// (level, PW), with a range that suits the target; changing the target resets it to a sensible default of the new unit.
typedef struct { const char *unit; float min, max, step, def; uint8_t decimals; } depth_unit_t;
const depth_unit_t *rack_depth_unit(module_type_t target, int param);      // NULL when the mapper cannot realise that target
int rack_mix_param(module_type_t t);        // the target index of a module's Mix (a modulator moves it: the % unit), -1: it has none
int  rack_depth_index(module_type_t modulator);                            // slot.v[] index of the modulator's depth, -1 when it has none
bool rack_depth_adjust(rack_t *r, int slot, int dir);                      // true if changed
void rack_depth_format(const rack_t *r, int slot, char *out, int n);       // "+12st", "1.50oct", "40%"
float rack_depth_norm(const rack_t *r, int slot);                         // its place 0..1 in the unit's range (a bar)
bool rack_ms_depth_adjust(const rack_t *r, int slot, ms_lane_t *l, int dir);
void rack_ms_depth_format(const rack_t *r, ms_lane_t *l, char *out, int n);

// "7 FL" style short name (the module's number, then its type: the numbers of the Studio), and "4 LF > 7 FL Cutoff" description
// (modulators) / full name.
void rack_slot_name(const rack_t *r, int slot, char *buf, int n);
void rack_describe(const rack_t *r, int slot, char *buf, int n);

#ifdef __cplusplus
}
#endif

#include "core/rack.h"
#include "core/synth_params.h"
#include "core/fine_step.h"
#include "control/param.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// A module's own parameter: its descriptor (framework/control/param.h, the Ritual Machine's text style; def: what a new module
// starts with).
typedef param_desc_t mp_t;

// The Wav list, simple to complex (the user's order, 2026-11-16): a Wav value is the position in this list. A generator keeps its own number (OC_FIRST_ENGINE /
// OC_FIRST_MI below: 0..5 the classic waves, 6..26 the OscEngines engines, 27.. the MiModel order of engine/modules/mi_osc.h): wave_id[Wav] is that number,
// rack_wave_id() / rack_wave_pos() convert. wave_class gives each entry its type, for a menu to pick from later:
//   A  one fixed shape               B  blends and simple stacks of basic waves        C  shaped, filtered or table-based, still harmonic
//   D  formant, physical, percussive E  noise with structure, chaos, stochastic
static const char *const wave_names[] = {"Sine", "Tri", "SawDn", "SawUp", "Pulse", "Noise", "Tonew", "SinTri", "SawSq", "Morph", "SqSub", "SawSub", "SubH", "Buzz", "CSaw", "3Sine", "3Tri", "3Sq", "3Saw", "Pulsar", "Chip", "SqSync", "SwSync", "3Ring", "Strng", "SSaw", "ZLP", "ZHP", "ZBP", "ZPk", "Add", "PhDist", "VA", "VAVcf", "Fold", "FM2", "CA", "WTbl", "WLine", "WMap", "Terra", "Terrn", "Toy", "Vowel", "Vosim", "FOF", "Karp", "Kick", "Modal", "Scan", "Wind", "PBass", "PBassS", "BSnare", "PSnare", "PSnrS", "PHat", "PHat2", "Cymbal", "Dust", "FNoise", "Clock", "Twin", "PNoise", "Foley", "Morse", "DigMod", "Byte", "FbFM", "Rossl", "Chaos", "Gendy", "Grain", "Cloud"};
static const uint8_t wave_id[] = {0, 4, 2, 3, 1, 5, 19, 30, 29, 28, 32, 33, 26, 31, 27, 53, 52, 51, 50, 18, 62, 34, 35, 54, 14, 10, 37, 40, 39, 38, 12, 63, 64, 65, 9, 8, 17, 55, 57, 56, 21, 67, 36, 11, 41, 20, 6, 44, 7, 22, 23, 68, 69, 60, 70, 71, 72, 73, 59, 13, 45, 47, 46, 61, 24, 49, 48, 25, 42, 16, 43, 15, 66, 58};
static const char wave_class[] = "AAAAAAABBBBBBBBBBBBBBBBBBBCCCCCCCCCCCCCCCCCDDDDDDDDDDDDDDDDEEEEEEEEEEEEEEE";
static const char *const qual_names[]   = {"Blep", "Mip", "Naive"};
static const char *const filter_names[] = {"Off", "LP", "BP", "HP", "LP24", "Notch", "LP6", "Ladr", "ChLP", "AP"};
static const char *const sat_names[]    = {"Tanh", "Clip", "Fold", "Crush", "Tube", "Tape", "Diode", "Cheb", "Rect", "Decim"};
static const char *const loop_names[]   = {"File", "Off", "Fwd", "Ping"};
static const char *const dir_names[]    = {"Fwd", "Rev"};
static const char *const track_names[]  = {"Key", "Drum"};
static const char *const trig_names[]   = {"Gate", "Shot"};
static const char *const smode_names[]  = {"On", "Stop"};
static const char *const out_names[]    = {"On", "Mute"};
static const char *const comb_names[]   = {"Add", "Mul"};   // GrvEP-fusion: MP_OC_COMB
static const char *const offon_names[]  = {"Off", "On"};    // GrvEP-fusion: MP_OC_SYNC
static const char *const lfo_names[]    = {"Sine", "Tri", "SawDn", "Pulse"};
static const char *const hml_names[]    = {"Hi", "Mid", "Lo"};
static const char *const hl_names[]     = {"Hi", "Lo"};
static const char *const mst_names[]    = {"Mono", "Stereo"};

static const mp_t osc_mp[] = {
    [MP_OC_WAVE]   = {"Wav", 0, OC_WAVE_COUNT - 1, 2, "", PARAM_ENUM, wave_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_OC_PW]     = {"PW", 0.05f, 0.95f, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_OC_LEVEL]  = {"Lvl", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_OC_COARSE] = {"Crs", -24, 24, 0, "st", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_OC_FINE]   = {"Fine", -50, 50, 0, "ct", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_OC_MUTE]   = {"Out", 0, 1, 0, "", PARAM_ENUM, out_names, 1, 0, PARAM_TEXT_FIXED},       // with a target: Mute silences the chain output, not the modulation
    [MP_OC_DEPTH]  = {"Dpth", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},            // with a target: modulation depth (in the target's unit, see rack_depth_*)
    [MP_OC_MORPH]  = {"Mrph", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},         // engines only
    [MP_OC_QUAL]   = {"Alias", 0, 2, 0, "", PARAM_ENUM, qual_names, 1, 0, PARAM_TEXT_FIXED}, // Saw / Pulse / Tri and Strng: PolyBLEP, mipmap table, naive (GrvEP-fusion: "Q" renamed, 2026-12-25)
    [MP_OC_HARM]   = {"Harm", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},         // MI models: Plaits' harmonics (Braids ignores it)
    [MP_OC_COMB]   = {"Op", 0, 1, 0, "", PARAM_ENUM, comb_names, 1, 0, PARAM_TEXT_FIXED},     // GrvEP-fusion: Add / Mul with the sources before it
    [MP_OC_SYNC]   = {"Sync", 0, 1, 0, "", PARAM_ENUM, offon_names, 1, 0, PARAM_TEXT_FIXED},  // GrvEP-fusion: a hard sync on the row's first OSC
};
_Static_assert(sizeof wave_names / sizeof wave_names[0] == OC_WAVE_COUNT, "wave_names: one name per Wav value (rack.h OC_WAVE_COUNT)");
_Static_assert(sizeof wave_id / sizeof wave_id[0] == OC_WAVE_COUNT && sizeof wave_class == OC_WAVE_COUNT + 1, "wave_id, wave_class: one each per Wav value");

int rack_wave_id(int wav) { return wave_id[wav < 0 ? 0 : (wav >= OC_WAVE_COUNT ? OC_WAVE_COUNT - 1 : wav)]; }
int rack_wave_pos(int id) { for (int i = 0; i < OC_WAVE_COUNT; i++) if (wave_id[i] == id) return i; return 0; }
char rack_wave_class(int wav) { return wave_class[wav < 0 ? 0 : (wav >= OC_WAVE_COUNT ? OC_WAVE_COUNT - 1 : wav)]; }
static const mp_t flt_mp[] = {
    [MP_FL_TYPE]   = {"Typ", 0, FILT_COUNT - 1, 1, "", PARAM_ENUM, filter_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_FL_CUT]    = {"Cut", 20, 18000, 4000, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
    [MP_FL_RES]    = {"Res", 0.5f, 10, 0.7f, "", PARAM_LIN, NULL, 0.1f, 1, PARAM_TEXT_FIXED},
    [MP_FL_ENVAMT] = {"Env", 0, 8, 0, "", PARAM_LIN, NULL, 0.25f, 2, PARAM_TEXT_FIXED},
    [MP_FL_A]      = {"Atk", 1, 5000, 5, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_FL_D]      = {"Dec", 1, 5000, 300, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_FL_S]      = {"Sus", 0, 1, 0, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_FL_R]      = {"Rel", 1, 5000, 200, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_FL_ACV]    = {"ACv", -100, 100, 55, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_FL_DCV]    = {"DCv", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_FL_RCV]    = {"RCv", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_FL_FMQ]    = {"FMq", 0, 2, 0, "", PARAM_ENUM, hml_names, 1, 0, PARAM_TEXT_FIXED},     // audio-rate cutoff FM: exact, or cheaper (a quality trade)
};
static const mp_t sat_mp[] = {
    [MP_SA_MODE]  = {"Mod", 0, 9, 1, "", PARAM_ENUM, sat_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_SA_DRIVE] = {"Drv", 1, 16, 4, "", PARAM_LOG, NULL, 1.25f, 1, PARAM_TEXT_FIXED},
    [MP_SA_MIX]   = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t lfo_mp[] = {
    [MP_LF_SHAPE] = {"Shp", 0, 3, 0, "", PARAM_ENUM, lfo_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_LF_RATE]  = {"Rate", 0.05f, 30, 4, "Hz", PARAM_LOG, NULL, 1.2f, 2, PARAM_TEXT_FIXED},
    [MP_LF_DEPTH] = {"Dpth", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t rs_mp[] = {
    [MP_RS_TUNE] = {"Crs", -24, 24, 0, "st", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_RS_FB]   = {"Fb", -95, 95, 80, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_RS_DAMP] = {"Dmp", 200, 18000, 8000, "Hz", PARAM_LOG, NULL, 1.25f, 0, PARAM_TEXT_FIXED},
    [MP_RS_INT]  = {"Int", 0, 24, 0, "st", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_RS_MIX]  = {"Mix", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t env_mp[] = {
    [MP_EN_A]     = {"Atk", 1, 5000, 5, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_EN_D]     = {"Dec", 1, 5000, 300, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_EN_S]     = {"Sus", 0, 1, 0, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_EN_DEPTH] = {"Dpth", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_EN_R]     = {"Rel", 1, 5000, 200, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_EN_HOLD]  = {"Hld", 0, 2000, 0, "ms", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_EN_START] = {"Str", 0, 1, 0, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_EN_ACV]   = {"ACv", -100, 100, 55, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_EN_DCV]   = {"DCv", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_EN_RCV]   = {"RCv", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
};
static const mp_t eg_mp[] = {            // labels are generic: the EG pages show the selected point (see ui_pages.c / ui_input.c)
    [0]  = {"T1", 0, 2000, 1, "ms", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},   [1]  = {"L1", 0, 100, 100, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED}, [2]  = {"C1", -100, 100, 0, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [3]  = {"T2", 0, 2000, 100, "ms", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED}, [4]  = {"L2", 0, 100, 20, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},  [5]  = {"C2", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [6]  = {"T3", 0, 2000, 0, "ms", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},   [7]  = {"L3", 0, 100, 0, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},   [8]  = {"C3", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [9]  = {"T4", 0, 2000, 0, "ms", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},   [10] = {"L4", 0, 100, 0, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},   [11] = {"C4", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_EG_SUS]   = {"Sus", 1, 4, 2, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_EG_REL]   = {"Rel", 1, 5000, 200, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_EG_RCV]   = {"RCv", -100, 100, 60, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_EG_ONE]   = {"Trig", 0, 1, 0, "", PARAM_ENUM, trig_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_EG_DEPTH] = {"Dpth", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};

static const mp_t sm_mp[] = {
    [MP_SM_FILE]   = {"File", 0, 32, 0, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},                  // shown by name (ui_draw.c); 0 = none
    [MP_SM_LEVEL]  = {"Lvl", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_SM_COARSE] = {"Crs", -24, 24, 0, "st", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_SM_FINE]   = {"Fine", -50, 50, 0, "ct", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_SM_LOOP]   = {"Loop", 0, 3, 0, "", PARAM_ENUM, loop_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_SM_REV]    = {"Dir", 0, 1, 0, "", PARAM_ENUM, dir_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_SM_START]  = {"Start", 0, 5000, 0, "ms", PARAM_LIN, NULL, 10, 0, PARAM_TEXT_FIXED},
    [MP_SM_TRACK]  = {"Trk", 0, 1, 0, "", PARAM_ENUM, track_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_SM_SLICE]  = {"Slc", 0, 16, 0, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},                  // 0 = all
    [MP_SM_SMODE]  = {"Mode", 0, 1, 0, "", PARAM_ENUM, smode_names, 1, 0, PARAM_TEXT_FIXED},
};

// FX modules (ADR-040 / 041): the ranges of the former FX rack, in the rack's units (0..1 for %, Hz, ms, dB).
static const char *const tr_shapes[]  = {"Sine", "Tri", "Square"};
static const char *const tr_modes[]   = {"Trem", "Pan"};
static const char *const rg_modes[]   = {"Ring", "Up", "Down"};
static const char *const off_on[]     = {"Off", "On"};
/* GrvEP-fusion (2026-12-23, the owner: "la synchro au BPM au module Delay, mais toujours avec la possibilité de régler manuellement le
 * temps"): Off = the Time in ms, else a note value on the tempo (the line holds 1 s: longer is held at 1 s) */
static const char *const dl_syncs[]   = {"Off", "1/32", "1/16T", "1/16", "1/8T", "1/16.", "1/8", "1/4T", "1/8.", "1/4", "1/2T", "1/4.", "1/2"};
static const short dl_sync_units[]    = {0, 12, 16, 24, 32, 36, 48, 64, 72, 96, 128, 144, 192};
int rack_delay_sync_units(int idx) {
    const int n = (int)(sizeof dl_sync_units / sizeof dl_sync_units[0]);
    return idx > 0 && idx < n ? dl_sync_units[idx] : 0;
}
static const char *const ch_modes[]   = {"Off", "I", "II", "I+II"};
static const char *const sp_modes[]   = {"Thru", "Freeze", "Gate", "Robot", "Whisp", "Pitch"};
static const char *const cb_names[]   = {"1x12", "4x12", "Bright", "Dark", "Acoust", "Violin", "Drum", "Phone"};
static const char *const gl_modes[]   = {"Rept", "Rev", "Stop"};
static const char *const gx_types[]   = {"Stut", "Skip", "Bits", "Drop", "Err", "All"};   // GrvEP-fusion: Glitch (GX)
static const char *const er_modes[]   = {"Sine", "Noise", "Wide"};      // GrvEP-fusion: Erosion
static const char *const gl_divs[]    = {"1/2", "1/4", "1/4T", "1/8", "1/8T", "1/16", "1/16T", "1/32", "1/32T", "1/64"};   // (engine GLITCH_DIVS)

static const mp_t tr_mp[] = {
    [MP_TR_RATE]  = {"Rate", 0.05f, 20, 4, "Hz", PARAM_LOG, NULL, 1.2f, 2, PARAM_TEXT_FIXED},
    [MP_TR_DEPTH] = {"Dpth", 0, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_TR_SHAPE] = {"Shp", 0, 2, 0, "", PARAM_ENUM, tr_shapes, 1, 0, PARAM_TEXT_FIXED},
    [MP_TR_MODE]  = {"Mode", 0, 1, 0, "", PARAM_ENUM, tr_modes, 1, 0, PARAM_TEXT_FIXED},
};
static const mp_t eq_mp[] = {
    [MP_EQ_LOW]  = {"Low", -15, 15, 0, "dB", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_EQ_MID]  = {"Mid", -15, 15, 0, "dB", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_EQ_MIDF] = {"MidF", 65, 8400, 1000, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
    [MP_EQ_HIGH] = {"High", -15, 15, 0, "dB", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
};
static const mp_t rg_mp[] = {
    [MP_RG_MODE] = {"Mode", 0, 2, 0, "", PARAM_ENUM, rg_modes, 1, 0, PARAM_TEXT_FIXED},
    [MP_RG_FREQ] = {"Freq", 1, 5000, 440, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
    [MP_RG_MIX]  = {"Mix", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t ph_mp[] = {
    [MP_PH_RATE]  = {"Rate", 0.05f, 20, 0.4f, "Hz", PARAM_LOG, NULL, 1.2f, 2, PARAM_TEXT_FIXED},
    [MP_PH_DEPTH] = {"Dpth", 0, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_PH_FB]    = {"Fb", -95, 95, 40, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_PH_MIX]   = {"Mix", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t fg_mp[] = {
    [MP_PH_RATE]  = {"Rate", 0.05f, 20, 0.3f, "Hz", PARAM_LOG, NULL, 1.2f, 2, PARAM_TEXT_FIXED},
    [MP_PH_DEPTH] = {"Dpth", 0, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_PH_FB]    = {"Fb", -95, 95, 40, "%", PARAM_LIN, NULL, 5, 0, PARAM_TEXT_FIXED},
    [MP_PH_MIX]   = {"Mix", 0, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t cp_mp[] = {
    [MP_CP_THR]   = {"Thr", -60, 0, -18, "dB", PARAM_LIN, NULL, 2, 0, PARAM_TEXT_FIXED},
    [MP_CP_RATIO] = {"Rat", 1, 20, 4, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_CP_REL]   = {"Rel", 10, 1000, 150, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_CP_GAIN]  = {"Gain", 0, 24, 0, "dB", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
};
static const mp_t dl_mp[] = {
    [MP_DL_TIME] = {"Time", 20, 1000, 350, "ms", PARAM_LIN, NULL, 10, 0, PARAM_TEXT_FIXED},
    [MP_DL_FB]   = {"Fb", 0, 1.5f, 0.4f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},   /* GrvEP-fusion: up to 1.5 (was 0.95): past 1 the echoes grow, soft-clipped */
    [MP_DL_MIX]  = {"Mix", 0, 1, 0.3f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_DL_PONG] = {"Pong", 0, 1, 0, "", PARAM_ENUM, off_on, 1, 0, PARAM_TEXT_FIXED},
    [MP_DL_SYNC] = {"Sync", 0, 12, 0, "", PARAM_ENUM, dl_syncs, 1, 0, PARAM_TEXT_FIXED},   /* GrvEP-fusion */
};
static const mp_t rv_mp[] = {
    [MP_RV_MIX]  = {"Mix", 0, 1, 0.3f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_RV_DEC]  = {"Dec", 0, 1.2f, 0.6f, "", PARAM_LIN, NULL, 0.02f, 2, PARAM_TEXT_FIXED},   /* GrvEP-fusion: up to 1.2 (was 0.98): past 1 the tail grows, soft-clipped */
    [MP_RV_SIZE] = {"Size", 0, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_RV_DAMP] = {"Damp", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_RV_QUAL] = {"Qual", 0, 1, 0, "", PARAM_ENUM, hl_names, 1, 0, PARAM_TEXT_FIXED},       // Lo: the tank at half the rate, about half the cost
    [MP_RV_OUT]  = {"Out", 0, 1, 0, "", PARAM_ENUM, mst_names, 1, 0, PARAM_TEXT_FIXED},       // Stereo: both sides' taps, about half again of the tank's output cost
};
static const mp_t ch_mp[] = {
    [MP_CH_MODE] = {"Mode", 0, 3, 1, "", PARAM_ENUM, ch_modes, 1, 0, PARAM_TEXT_FIXED},
    [MP_CH_MIX]  = {"Mix", 0, 1, 0.75f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t sp_mp[] = {
    [MP_SP_MODE]  = {"Mode", 0, 5, 0, "", PARAM_ENUM, sp_modes, 1, 0, PARAM_TEXT_FIXED},
    [MP_SP_SHIFT] = {"Shft", -24, 24, 0, "st", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_SP_AMT]   = {"Amt", 0, 1, 0.12f, "", PARAM_LIN, NULL, 0.01f, 2, PARAM_TEXT_FIXED},
    [MP_SP_MIX]   = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_SP_HOLD]  = {"Hold", 0, 1, 0, "", PARAM_ENUM, off_on, 1, 0, PARAM_TEXT_FIXED},
    [MP_SP_LO]    = {"Lo", 20, 20000, 20, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
    [MP_SP_HI]    = {"Hi", 20, 20000, 20000, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
};
static const mp_t cb_mp[] = {
    [MP_CB_IR]    = {"IR", 0, 7, 0, "", PARAM_ENUM, cb_names, 1, 0, PARAM_TEXT_FIXED},
    [MP_CB_LEN]   = {"Len", 64, 512, 256, "", PARAM_LIN, NULL, 32, 0, PARAM_TEXT_FIXED},
    [MP_CB_MIX]   = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_CB_LEVEL] = {"Lvl", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t es_mp[] = {
    [MP_ES_RATE]  = {"Rate", 0.05f, 5, 0.6f, "Hz", PARAM_LOG, NULL, 1.2f, 2, PARAM_TEXT_FIXED},
    [MP_ES_DEPTH] = {"Dpth", 0, 1, 0.7f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_ES_SHIM]  = {"Shim", 0, 1, 0.35f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_ES_MIX]   = {"Mix", 0, 1, 0.7f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t hd_mp[] = {
    [MP_HD_MIX]  = {"Mix", 0, 1, 0.3f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_HD_DEC]  = {"Dec", 0.1f, 30, 2.5f, "s", PARAM_LOG, NULL, 1.12f, 1, PARAM_TEXT_FIXED},
    [MP_HD_SIZE] = {"Size", 0, 1, 0.7f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_HD_DAMP] = {"Damp", 0, 1, 0.4f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_HD_DIFF] = {"Diff", 0, 1, 0.8f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_HD_MOD]  = {"Mod", 0, 1, 0.3f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t ef_mp[] = {
    [MP_EF_ATK]   = {"Atk", 1, 500, 5, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_EF_REL]   = {"Rel", 10, 5000, 150, "ms", PARAM_LOG, NULL, 1.2f, 0, PARAM_TEXT_FIXED},
    [MP_EF_GAIN]  = {"Gain", 0.25f, 8, 1, "x", PARAM_LOG, NULL, 1.12f, 2, PARAM_TEXT_FIXED},
    [MP_EF_DEPTH] = {"Dpth", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t gn_mp[] = {
    [MP_GN_LVL]  = {"Lvl", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_GN_GAIN] = {"Gain", -24, 24, 0, "dB", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
};
static const mp_t gl_mp[] = {
    [MP_GL_MODE] = {"Mode", 0, 2, 0, "", PARAM_ENUM, gl_modes, 1, 0, PARAM_TEXT_FIXED},
    [MP_GL_DENS] = {"Dens", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},   // GrvEP-fusion (2026-12-12, was Act): at each beat of RACK's clock, the chance the glitch plays it (0 never, 1 every beat)
    [MP_GL_DIV]  = {"Div", 0, 9, 5, "", PARAM_ENUM, gl_divs, 1, 0, PARAM_TEXT_FIXED},
    [MP_GL_MIX]  = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_GL_FADE] = {"Fade", 0, 1, 0, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},   // GrvEP-fusion: named Fade (was Dec): each repeat quieter by it
};
static const mp_t gx_mp[] = {                                            // GrvEP-fusion: Glitch (GX)
    [MP_GX_TYPE] = {"Type", 0, 5, 5, "", PARAM_ENUM, gx_types, 1, 0, PARAM_TEXT_FIXED},
    [MP_GX_DENS] = {"Dens", 0, 1, 0.4f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_GX_DEST] = {"Dest", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_GX_MIX]  = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const char *const ss_waves[]   = {"Saw", "Pulse", "Tri"};          // GrvEP-fusion: ST
static const char *const ss_oscs[]    = {"Naive", "BL"};
static const char *const ss_onoff[]   = {"Off", "On"};
static const mp_t dx_mp[] = {                                            // GrvEP-fusion: DX (FM DX7 as a source)
    [MP_DX_PATCH] = {"Ptch", 1, 128, 1, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},   // (shown 1..128)
    [MP_DX_ALGO]  = {"Algo", 1, 32, 1, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_DX_FB]    = {"Fb", 0, 1, 0, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_DX_LVL]   = {"Lvl", 0, 1, 0.8f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t ss_mp[] = {                                            // GrvEP-fusion: ST (Strings as a source)
    [MP_SS_WAVE]  = {"Wave", 0, 2, 0, "", PARAM_ENUM, ss_waves, 1, 0, PARAM_TEXT_FIXED},
    [MP_SS_OSC]   = {"Osc", 0, 1, 1, "", PARAM_ENUM, ss_oscs, 1, 0, PARAM_TEXT_FIXED},
    [MP_SS_DET]   = {"Det", 0, 100, 12, "ct", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_SS_MIX]   = {"Mix", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_SS_PW]    = {"PW", 0.05f, 0.95f, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_SS_LVL]   = {"Lvl", 0, 1, 0.8f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_SS_A]     = {"Atk", 1, 5000, 300, "ms", PARAM_LOG, NULL, 1.15f, 0, PARAM_TEXT_FIXED},
    [MP_SS_D]     = {"Dec", 1, 5000, 500, "ms", PARAM_LOG, NULL, 1.15f, 0, PARAM_TEXT_FIXED},
    [MP_SS_S]     = {"Sus", 0, 1, 0.8f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_SS_R]     = {"Rel", 1, 8000, 900, "ms", PARAM_LOG, NULL, 1.15f, 0, PARAM_TEXT_FIXED},
    [MP_SS_LP]    = {"LP", 0, 1, 1, "", PARAM_ENUM, ss_onoff, 1, 0, PARAM_TEXT_FIXED},
    [MP_SS_LPCUT] = {"Cut", 100, 16000, 4000, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
    [MP_SS_LPENV] = {"Env", 0, 4, 1, "oct", PARAM_LIN, NULL, 0.1f, 1, PARAM_TEXT_FIXED},
    [MP_SS_LPKEY] = {"Key", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t f1_mp[] = {                                            // GrvEP-fusion: F1 (FM1's instrument, played by the host: GrvEP's audio_engine.cpp)
    [MP_F1_INST]  = {"Inst", 1, 128, 6, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_F1_K1]    = {"K1", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.02f, 2, PARAM_TEXT_FIXED},
    [MP_F1_K2]    = {"K2", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.02f, 2, PARAM_TEXT_FIXED},
    [MP_F1_K3]    = {"K3", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.02f, 2, PARAM_TEXT_FIXED},
    [MP_F1_K4]    = {"K4", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.02f, 2, PARAM_TEXT_FIXED},
    [MP_F1_LVL]   = {"Lvl", 0, 1, 0.8f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const char *const in_sels[] = {"1", "2"};                        // GrvEP-fusion: IN's input
static const mp_t in_mp[] = {                                            // GrvEP-fusion: IN, the device's audio input (2026-12-15)
    [MP_IN_LVL]  = {"Lvl", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_IN_SEL]  = {"In", 0, 1, 0, "", PARAM_ENUM, in_sels, 1, 0, PARAM_TEXT_FIXED},
    [MP_IN_GAIN] = {"Gain", 0, 24, 12, "dB", PARAM_LIN, NULL, 3, 0, PARAM_TEXT_FIXED},
};
static const char *const sl_divs[] = {"1/32", "1/16", "1/8", "1/4"};   // GrvEP-fusion: the master's SLICER / DUCK
static const char *const sl_pats[] = {"Plain", "Offbt", "3+1", "Clave", "Skip", "Break", "Tripl", "Half"};
static const char *const dk_divs[] = {"1/8", "1/4", "1/2"};
static const mp_t tp_mp[] = {                                            // GrvEP-fusion: TAPE (2026-12-19)
    [MP_TP_WOW]  = {"Wow", 0, 1, 0.4f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_TP_FLUT] = {"Flut", 0, 1, 0.3f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_TP_AGE]  = {"Age", 0, 1, 0.35f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_TP_MIX]  = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t sl_mp[] = {                                            // GrvEP-fusion: SLICER
    [MP_SL_DIV]   = {"Div", 0, 3, 1, "", PARAM_ENUM, sl_divs, 1, 0, PARAM_TEXT_FIXED},
    [MP_SL_PAT]   = {"Pat", 0, 7, 0, "", PARAM_ENUM, sl_pats, 1, 0, PARAM_TEXT_FIXED},
    [MP_SL_DEPTH] = {"Dpth", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_SL_LEN]   = {"Len", 0.1f, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t dk_mp[] = {                                            // GrvEP-fusion: DUCK
    [MP_DK_DIV]   = {"Div", 0, 2, 1, "", PARAM_ENUM, dk_divs, 1, 0, PARAM_TEXT_FIXED},
    [MP_DK_DEPTH] = {"Dpth", 0, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_DK_REL]   = {"Rel", 0.05f, 1, 0.6f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t cr_mp[] = {                                            // GrvEP-fusion: CRUSH
    [MP_CR_BITS] = {"Bits", 2, 16, 6, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_CR_DOWN] = {"Down", 1, 32, 4, "", PARAM_LIN, NULL, 1, 0, PARAM_TEXT_FIXED},
    [MP_CR_MIX]  = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const char *const dv_types[] = {"Ovrd", "Dist", "Fuzz", "Fold", "Tube", "Tape"};   // GrvEP-fusion: DRIVE (Tube / Tape 2026-12-24)
static const mp_t dv_mp[] = {
    [MP_DV_TYPE]  = {"Type", 0, 5, 0, "", PARAM_ENUM, dv_types, 1, 0, PARAM_TEXT_FIXED},
    [MP_DV_DRIVE] = {"Drv", 0, 1, 0.4f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_DV_TONE]  = {"Tone", 700, 17500, 7600, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
};
static const mp_t rh_mp[] = {                                            // GrvEP-fusion: RAND
    [MP_RH_PROB] = {"Prob", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_RH_AMPL] = {"Ampl", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t md_mp[] = {                                            // GrvEP-fusion: a GrvEP mode as a module (2026-12-19)
    [MP_MD_LVL] = {"Lvl", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t rd_mp[] = {                                            // GrvEP-fusion: Random
    [MP_RD_RATE]   = {"Rate", 0.05f, 30, 4, "Hz", PARAM_LOG, NULL, 1.2f, 2, PARAM_TEXT_FIXED},
    [MP_RD_SMOOTH] = {"Smth", 0, 1, 0, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_RD_DEPTH]  = {"Dpth", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t er_mp[] = {                                            // GrvEP-fusion: Erosion
    [MP_ER_MODE]  = {"Mode", 0, 2, 1, "", PARAM_ENUM, er_modes, 1, 0, PARAM_TEXT_FIXED},
    [MP_ER_FREQ]  = {"Freq", 30, 18000, 2000, "Hz", PARAM_LOG, NULL, 1.12f, 0, PARAM_TEXT_FIXED},
    [MP_ER_WIDTH] = {"Wdth", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_ER_AMT]   = {"Amt", 0, 1, 0.5f, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
    [MP_ER_MIX]   = {"Mix", 0, 1, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
static const mp_t vel_mp[] = {
    [MP_VL_DEPTH] = {"Dpth", 0, 2, 1, "", PARAM_LIN, NULL, 0.05f, 2, PARAM_TEXT_FIXED},
};
#define NMP(a) ((int)(sizeof a / sizeof a[0]))

typedef struct {
    const char *code, *name;
    bool audio, modulator;
    int nparams;
    const char *pshort[4], *plong[4];   // modulation targets (see rack_param_name)
    const mp_t *mp; int nmp;            // module's own parameters
} type_info_t;

static const type_info_t info[MOD_TYPE_COUNT] = {
    [MOD_OSC]    = {"OC", "Oscillator", true,  false, 4, {"Pit", "Lvl", "PW", "Mrph"},   {"Pitch", "Level", "Pulse width", "Morph"}, osc_mp, (int)(sizeof osc_mp / sizeof osc_mp[0])},
    [MOD_FILTER] = {"FL", "Filter",     true,  false, 2, {"Cut", "Res"},         {"Cutoff", "Resonance"}, flt_mp, NMP(flt_mp)},
    [MOD_SAT]    = {"SA", "Saturation", true,  false, 2, {"Drv", "Mix"},         {"Drive", "Mix"}, sat_mp, 3},
    [MOD_LFO]    = {"LF", "LFO",        false, true,  2, {"Rate", "Dpth"},       {"Rate", "Depth"}, lfo_mp, 3},
    [MOD_MSEQ]   = {"MS", "Motion Seq", false, true,  1, {"Dpth"},              {"Depth"}, NULL, 0},
    [MOD_ENV]    = {"EN", "Envelope",   false, true,  1, {"Dpth"},              {"Depth"}, env_mp, 10},
    [MOD_SAMPLER]= {"SM", "Sampler",    true,  false, 1, {"Pit"},               {"Pitch"}, sm_mp, 10},
    [MOD_COMB]   = {"RS", "Resonator",  true,  false, 1, {"Mix"},               {"Mix"}, rs_mp, 5},
    [MOD_EG]     = {"EG", "Multi Env",  false, true,  1, {"Dpth"},              {"Depth"}, eg_mp, 17},
    // ADR-040 / 041. Codes differ from the old FX rack's where those mean another rack module (FL, RS, EN): FG, RG, ES.
    [MOD_TREM]     = {"TR", "Trem / Pan",  true, false, 2, {"Dpth", "Rate"}, {"Depth", "Rate"}, tr_mp, NMP(tr_mp)},
    [MOD_EQ]       = {"EQ", "EQ 3-band",   true, false, 3, {"Mid", "Low", "High"}, {"Mid gain", "Low gain", "High gain"}, eq_mp, NMP(eq_mp)},
    [MOD_RING]     = {"RG", "Ring / Shift", true, false, 2, {"Freq", "Mix"}, {"Frequency", "Mix"}, rg_mp, NMP(rg_mp)},
    [MOD_PHASER]   = {"PH", "Phaser",      true, false, 4, {"Mix", "Rate", "Dpth", "Fb"}, {"Mix", "Rate", "Depth", "Feedback"}, ph_mp, NMP(ph_mp)},
    [MOD_FLANGER]  = {"FG", "Flanger",     true, false, 4, {"Mix", "Rate", "Dpth", "Fb"}, {"Mix", "Rate", "Depth", "Feedback"}, fg_mp, NMP(fg_mp)},
    [MOD_COMP]     = {"CP", "Compressor",  true, false, 1, {"Thr"},         {"Threshold"}, cp_mp, NMP(cp_mp)},
    [MOD_DELAY]    = {"DL", "Delay",       true, false, 3, {"Mix", "Time", "Fb"}, {"Mix", "Time", "Feedback"}, dl_mp, NMP(dl_mp)},
    [MOD_REVERB]   = {"RV", "Reverb",      true, false, 4, {"Mix", "Dec", "Size", "Damp"}, {"Mix", "Decay", "Size", "Damping"}, rv_mp, NMP(rv_mp)},
    [MOD_CHORUS]   = {"CH", "Chorus",      true, false, 1, {"Mix"},         {"Mix"}, ch_mp, NMP(ch_mp)},
    [MOD_SPECTRAL] = {"SP", "Spectral",    true, false, 1, {"Mix"},         {"Mix"}, sp_mp, NMP(sp_mp)},
    [MOD_CAB]      = {"CB", "Cab / Body",  true, false, 1, {"Mix"},         {"Mix"}, cb_mp, NMP(cb_mp)},
    [MOD_ENSEMBLE] = {"ES", "Ensemble",    true, false, 1, {"Mix"},         {"Mix"}, es_mp, NMP(es_mp)},
    // The note's velocity as a source (0 .. 1 = velocity 0 .. 127; the keys play 100, the sequencer its steps' Vel): Tgt / Prm / Dpth
    // like an LFO or an envelope. A target after a Para point or in row M follows the newest key.
    [MOD_VEL]      = {"VL", "Velocity",    false, true, 1, {"Dpth"},        {"Depth"}, vel_mp, NMP(vel_mp)},
    // The 8-line FDN reverb (engine Hadamard, fx_hadamard.cpp): stereo in and out, about a quarter of the plate's cost (2026-11-18)
    [MOD_HADAMARD] = {"HD", "Hadamard",    true, false, 3, {"Mix", "Dec", "Damp"}, {"Mix", "Decay", "Damping"}, hd_mp, NMP(hd_mp)},
    // The envelope follower (engine Follower): audio cables into it, Tgt / Prm / Dpth like an LFO (the user, 2026-11-29: fed by an audio cable)
    [MOD_FOLLOW]   = {"EF", "Follower",    false, true, 1, {"Dpth"},        {"Depth"}, ef_mp, NMP(ef_mp)},
    // A level and a trim (engine Gain: about 3 cycles a sample, 5 modulated): per voice, shared, or in a pads FX chain (the user, 2026-11-29)
    [MOD_GAIN]     = {"GN", "Gain",        true, false, 1, {"Lvl"},         {"Level"}, gn_mp, NMP(gn_mp)},
    // Repeat / Reverse / Stop on the last second (engine Glitch, 192 KB of buffer at 48 kHz): always shared, Act its switch
    [MOD_GLITCH]   = {"GL", "Repeat",      true, false, 2, {"Dens", "Mix"},  {"Density", "Mix"}, gl_mp, NMP(gl_mp)},
    [MOD_EROSION]  = {"ER", "Erosion",     true, false, 4, {"Amt", "Mix", "Freq", "Wdth"}, {"Amount", "Mix", "Frequency", "Width"}, er_mp, NMP(er_mp)},   // GrvEP-fusion
    [MOD_RAND]     = {"RD", "Random",      false, true, 2, {"Rate", "Dpth"}, {"Rate", "Depth"}, rd_mp, NMP(rd_mp)},   // GrvEP-fusion
    [MOD_DX7]      = {"DX", "FM DX7",      true, false, 1, {"Lvl"}, {"Level"}, dx_mp, NMP(dx_mp)},     // GrvEP-fusion: a source
    [MOD_STRSRC]   = {"ST", "Strings",     true, false, 1, {"Lvl"}, {"Level"}, ss_mp, NMP(ss_mp)},     // GrvEP-fusion: a source
    [MOD_FM1SRC]   = {"FM", "FM1",         true, false, 0, {""}, {""}, f1_mp, NMP(f1_mp)},           // GrvEP-fusion: a shared source
    [MOD_DGLITCH]  = {"GX", "Glitch",      true, false, 3, {"Dest", "Mix", "Dens"}, {"Destroy", "Mix", "Density"}, gx_mp, NMP(gx_mp)},   // GrvEP-fusion (GL shown as "Repeat")
    [MOD_DELAY2]   = {"D0", "Delay ref",   true, false, 3, {"Mix", "Time", "Fb"}, {"Mix", "Time", "Feedback"}, dl_mp, NMP(dl_mp)},   // GrvEP-fusion: the original engine Delay (DL plays Delay2), off the menu: tests
    [MOD_INPUT]    = {"IN", "Input",       true, false, 0, {""}, {""}, in_mp, NMP(in_mp)},           // GrvEP-fusion: the audio input, a shared source
    [MOD_TAPE]     = {"TP", "Tape",        true, false, 0, {""}, {""}, tp_mp, NMP(tp_mp)},           // GrvEP-fusion: the master's FX (2026-12-19)
    [MOD_SLICER]   = {"SL", "Slicer",      true, false, 0, {""}, {""}, sl_mp, NMP(sl_mp)},
    [MOD_DUCK]     = {"DK", "Duck",        true, false, 0, {""}, {""}, dk_mp, NMP(dk_mp)},
    [MOD_CRUSH]    = {"CR", "Crush",       true, false, 0, {""}, {""}, cr_mp, NMP(cr_mp)},
    [MOD_MFM1]     = {"M1", "FM1",         true, false, 0, {""}, {""}, md_mp, NMP(md_mp)},           // GrvEP-fusion: GrvEP's modes (2026-12-19)
    [MOD_MDX7]     = {"M7", "DX7",         true, false, 0, {""}, {""}, md_mp, NMP(md_mp)},
    [MOD_MDRUMS]   = {"MD", "DRUMS",       true, false, 0, {""}, {""}, md_mp, NMP(md_mp)},
    [MOD_MMPC]     = {"MP", "MPC",         true, false, 0, {""}, {""}, md_mp, NMP(md_mp)},
    [MOD_MSIREN]   = {"MR", "SIREN",       true, false, 0, {""}, {""}, md_mp, NMP(md_mp)},
    [MOD_DRIVE]    = {"DV", "Drive",       true, false, 0, {""}, {""}, dv_mp, NMP(dv_mp)},           // GrvEP-fusion (2026-12-23)
    [MOD_RANDHIT]  = {"RH", "Rand",        false, false, 0, {""}, {""}, rh_mp, NMP(rh_mp)},          // GrvEP-fusion: no audio, no cable
};

static void depth_reset(rack_t *r, int slot);

const char *rack_type_code(module_type_t t) { return info[t].code; }
const char *rack_type_name(module_type_t t) { return info[t].name; }
bool rack_is_audio(module_type_t t)         { return info[t].audio; }
bool rack_is_modulator(module_type_t t)     { return info[t].modulator; }
bool rack_can_target(module_type_t t)       { return (info[t].modulator && t != MOD_MSEQ) || t == MOD_OSC; }
int  rack_param_count(module_type_t t)      { return info[t].nparams; }
// (an index past the type's parameters, a stale one: "?", never NULL, which a "%s" crashed on the board, 2026-11-19)
const char *rack_param_name(module_type_t t, int p) { return (unsigned)t < MOD_TYPE_COUNT && p >= 0 && p < info[t].nparams && info[t].pshort[p] ? info[t].pshort[p] : "?"; }
const char *rack_param_long(module_type_t t, int p) { return (unsigned)t < MOD_TYPE_COUNT && p >= 0 && p < info[t].nparams && info[t].plong[p] ? info[t].plong[p] : "?"; }

void rack_clear(rack_t *r) {
    memset(r, 0, sizeof *r);
    for (int b = 0; b < RACK_BRANCHES; b++) r->br_lvl[b] = 1.0f;   // the MIX: both branches at full level, centre
    synth_config_init(&r->cfg);
}

void rack_init_fx(rack_t *r) {
    rack_clear(r);
    r->fx = 1;
    r->fx_route = RACK_ROUTE_A_B_C;
}

const char *rack_route_name(int route) {
    static const char *const n[RACK_ROUTE_COUNT] = {"A/B/C", "A+B/C", "A+B+C", "A+C/A+B"};
    return n[route >= 0 && route < RACK_ROUTE_COUNT ? route : 0];
}

// Cycles per 32-frame engine block of each module in a chain (stereo), measured on the prototype 2026-10-11 (tools/padsfx_test.py,
// ESP32-S3 at 240 MHz, 48 kHz); the 8 pad voices and the output; the block's budget as the firmware reports it.
int rack_fx_load_pct(const rack_t *fx) {
    static const uint16_t cost[MOD_TYPE_COUNT] = {
        [MOD_FILTER] = 8300, [MOD_SAT] = 3700, [MOD_TREM] = 4500, [MOD_EQ] = 5900, [MOD_RING] = 5000, [MOD_PHASER] = 19500,
        [MOD_FLANGER] = 15900, [MOD_COMP] = 8700, [MOD_DELAY] = 8800, [MOD_REVERB] = 26000, [MOD_CHORUS] = 12900, [MOD_SPECTRAL] = 19300,
        [MOD_CAB] = 15600, [MOD_ENSEMBLE] = 17800,
        [MOD_HADAMARD] = 6000,                                   // (an estimate from its instruction count: not measured on the board yet)
        [MOD_GAIN] = 700, [MOD_GLITCH] = 2500, [MOD_EROSION] = 4000, [MOD_DGLITCH] = 2500, [MOD_FM1SRC] = 300, [MOD_DELAY2] = 8800, [MOD_INPUT] = 300,
        [MOD_TAPE] = 6000, [MOD_SLICER] = 1200, [MOD_DUCK] = 1200, [MOD_CRUSH] = 1700,   // GrvEP-fusion
        [MOD_MFM1] = 300, [MOD_MDX7] = 300, [MOD_MDRUMS] = 300, [MOD_MMPC] = 300, [MOD_MSIREN] = 300, [MOD_DRIVE] = 4000, [MOD_RANDHIT] = 0,                   // (estimates, not measured on the board yet)
    };
    uint32_t sum = 45000 + 1400;
    for (int i = 0; i < fx->count; i++) sum += cost[fx->slot[i].type < MOD_TYPE_COUNT ? fx->slot[i].type : 0];
    return (int)((sum * 100 + 87000) / 174000);
}

int rack_fx_param_count(module_type_t t) { return t == MOD_FILTER ? MP_FL_RES + 1 : rack_mparam_count(t); }

// Row M of the demo and startup patches: delay 1000 ms at 40 % mix, reverb at 40 % mix.
static void add_delay_reverb(rack_t *r) {
    int k = rack_add_m(r, MOD_DELAY);
    if (k != RACK_NONE) { r->slot[k].v[MP_DL_TIME] = 1000; r->slot[k].v[MP_DL_MIX] = 0.4f; }
    k = rack_add_m(r, MOD_REVERB);
    if (k != RACK_NONE) r->slot[k].v[MP_RV_MIX] = 0.4f;
}

void rack_init(rack_t *r) {
    rack_clear(r);
    rack_insert(r, 0, MOD_OSC);
    rack_insert(r, 1, MOD_FILTER);
    rack_insert(r, 2, MOD_SAT);
    rack_insert(r, 3, MOD_LFO);
    r->slot[3].tgt_id = r->slot[1].id;      // LFO -> filter cutoff
    r->slot[3].tgt_param = 0;
    r->slot[3].v[MP_LF_DEPTH] = 1.5f;       // octaves of cutoff
    add_delay_reverb(r);
}

// The startup patch: four oscillators, each a different engine (Karplus string, Modal, Supersaw, Additive), into one filter; the delay and the
// reverb are on. Eight voices of this is the heaviest thing the default synth does, which is the point: it is the load the engines are tuned for.
void rack_init_startup(rack_t *r) {
    rack_clear(r);
    static const int engine[4] = {0, 1, 4, 6};                       // OSCX_KARP, OSCX_MODAL, OSCX_SSAW, OSCX_ADD
    static const int coarse[4] = {0, 0, 0, 12};
    for (int i = 0; i < 4; i++) {
        rack_insert(r, i, MOD_OSC);
        r->slot[i].v[MP_OC_WAVE] = (float)rack_wave_pos(OC_FIRST_ENGINE + engine[i]);
        r->slot[i].v[MP_OC_COARSE] = (float)coarse[i];
    }
    rack_insert(r, 4, MOD_FILTER);
    add_delay_reverb(r);
}

// Measurement patch for the sampler: nothing but a sampler and one filter (wide open), no effects, so what is measured or heard is the sampler path.
void rack_init_sampler(rack_t *r, int file, int loop) {
    rack_clear(r);
    rack_insert(r, 0, MOD_SAMPLER);
    r->slot[0].v[MP_SM_FILE] = (float)(file + 1);
    r->slot[0].v[MP_SM_LOOP] = (float)loop;
    rack_insert(r, 1, MOD_FILTER);
}

static void ms_pattern_default(ms_pattern_t *p) {
    memset(p, 0, sizeof *p);
    for (int l = 0; l < MS_LANES; l++) {
        for (int i = 0; i < MS_STEPS; i++) p->lane[l].val[i] = 50;
        p->lane[l].bipolar = 1;
        p->lane[l].depth = 1.0f;                                 // (replaced by the unit's default once a target is chosen)
    }
    static const uint8_t demo[4] = {100, 30, 70, 0};            // lane 1: a rising and falling shape on every 4th step
    for (int i = 0; i < 4; i++) { p->lane[0].val[i * 4] = demo[i]; p->lane[0].active |= (uint16_t)(1u << (i * 4)); }
}

static int ms_pool_free(const rack_t *r) {
    for (int p = 0; p < MS_POOL; p++) {
        bool used = false;
        for (int i = 0; i < r->count; i++) if (r->slot[i].type == MOD_MSEQ && (int)r->slot[i].v[MP_MS_POOL] == p) used = true;
        if (!used) return p;
    }
    return -1;
}

bool rack_delete(rack_t *r, int pos) {
    if (pos < 0 || pos >= r->count) return false;
    uint8_t id = r->slot[pos].id;
    for (int i = pos; i < r->count - 1; i++) r->slot[i] = r->slot[i + 1];
    r->count--;
    for (int i = 0; i < r->count; i++)
        if (r->slot[i].tgt_id == id) { r->slot[i].tgt_id = 0; r->slot[i].tgt_param = 0; }
    for (int p = 0; p < MS_POOL; p++)
        for (int l = 0; l < MS_LANES; l++)
            if (r->ms[p].lane[l].tgt_id == id) { r->ms[p].lane[l].tgt_id = 0; r->ms[p].lane[l].tgt_param = 0; }
    for (int k = r->n_cables - 1; k >= 0; k--) if (r->cable[k].from == id || r->cable[k].to == id) rack_cable_remove(r, k);   // its cables
    return true;
}

int rack_find(const rack_t *r, int id) {
    for (int i = 0; i < r->count; i++) if (r->slot[i].id == id) return i;
    return RACK_NONE;
}

bool rack_slot_is_mod(const rack_t *r, int slot) {
    const rack_slot_t *s = &r->slot[slot];
    return info[s->type].modulator || (s->type == MOD_OSC && s->tgt_id != 0);
}

bool rack_slot_is_audio(const rack_t *r, int slot) {
    return info[r->slot[slot].type].audio;                       // an OSC with a target stays in the chain (it can be muted there)
}

// The chain helpers stay inside the slot's row.
// (a loose module is not in the chain: its neighbours chain past it)
static bool chained(const rack_t *r, int i) { return rack_slot_is_audio(r, i) && !r->slot[i].loose; }

int rack_audio_prev(const rack_t *r, int slot) {
    for (int i = slot - 1; i >= 0; i--) if (chained(r, i) && r->slot[i].row == r->slot[slot].row) return i;
    return RACK_NONE;
}

int rack_audio_next(const rack_t *r, int slot) {
    for (int i = slot + 1; i < r->count; i++) if (chained(r, i) && r->slot[i].row == r->slot[slot].row) return i;
    return RACK_OUT;
}

/* ---------------- rows and Para (ADR-041) ---------------- */

static bool is_source(module_type_t t)        { return t == MOD_OSC || t == MOD_SAMPLER || t == MOD_DX7 || t == MOD_STRSRC; }   // (DX, ST: GrvEP-fusion)
bool rack_is_fx(module_type_t t)              { return (t >= MOD_TREM && t <= MOD_ENSEMBLE) || t == MOD_HADAMARD || t == MOD_GAIN || t == MOD_GLITCH || t == MOD_EROSION || t == MOD_DGLITCH || t == MOD_DELAY2 || (t >= MOD_TAPE && t <= MOD_CRUSH) || t == MOD_DRIVE; }
bool rack_type_shared_only(module_type_t t)   { return (t >= MOD_DELAY && t <= MOD_ENSEMBLE) || t == MOD_HADAMARD || t == MOD_GLITCH || t == MOD_EROSION || t == MOD_DGLITCH || t == MOD_FM1SRC || t == MOD_DELAY2 || t == MOD_INPUT || (t >= MOD_TAPE && t <= MOD_CRUSH) || rack_is_mode_module(t) || t == MOD_DRIVE || t == MOD_RANDHIT; }   // (F1: GrvEP-fusion)
bool rack_type_voice_only(module_type_t t)    { return is_source(t) || t == MOD_COMB; }
bool rack_is_processor(module_type_t t)       { return t < MOD_TYPE_COUNT && info[t].audio && !is_source(t); }
bool rack_takes_audio(module_type_t t)        { return rack_is_processor(t) || t == MOD_FOLLOW; }

// A slot that starts its branch's shared part: Para on (a processor that may carry it), or a heavy FX.
static bool starts_shared(const rack_slot_t *s) {
    const module_type_t t = (module_type_t)s->type;
    if (s->loose) return false;                                                 // (outside the chain: it splits nothing)
    return rack_type_shared_only(t) || (s->para && rack_is_processor(t) && !rack_type_voice_only(t));
}

int rack_shared_start(const rack_t *r, int row) {
    if (row < 0 || row >= RACK_BRANCHES || r->fx) return RACK_NONE;
    for (int i = 0; i < r->count; i++) if (r->slot[i].row == row && starts_shared(&r->slot[i])) return i;
    return RACK_NONE;
}

// The follower runs once when what it listens to runs once (an audio cable from a shared module, or `extra`: one about to be made), or
// when one of its targets does (its first, its cables); else per voice. (Its sources and targets are audio modules: no recursion.)
static bool follower_shared(const rack_t *r, int slot, int extra) {
    const rack_slot_t *s = &r->slot[slot];
    if (extra != RACK_NONE && rack_slot_is_shared(r, extra)) return true;
    for (int k = 0; k < r->n_cables; k++) {
        const rack_cable_t *c = &r->cable[k];
        const bool in = c->kind == CABLE_AUDIO;                                  // an audio cable into it, or a modulation cable out of it
        if ((in ? c->to : c->from) != s->id) continue;
        const int o = rack_find(r, in ? c->from : c->to);
        if (o == RACK_NONE || o == slot || !info[r->slot[o].type].audio) continue;
        if (rack_slot_is_shared(r, o)) return true;
    }
    const int ti = s->tgt_id ? rack_find(r, s->tgt_id) : RACK_NONE;
    return ti != RACK_NONE && ti != slot && info[r->slot[ti].type].audio && rack_slot_is_shared(r, ti);
}

bool rack_slot_is_shared(const rack_t *r, int slot) {
    const rack_slot_t *s = &r->slot[slot];
    if (r->fx) return true;
    if (s->type == MOD_FOLLOW) return follower_shared(r, slot, RACK_NONE);
    if (!info[s->type].audio) {                                                 // a modulator runs where its target runs
        const int ti = s->tgt_id ? rack_find(r, s->tgt_id) : RACK_NONE;
        return ti != RACK_NONE && ti != slot && info[r->slot[ti].type].audio && rack_slot_is_shared(r, ti);
    }
    if (s->row >= ROW_M) return true;
    const int ss = rack_shared_start(r, s->row);
    return ss != RACK_NONE && slot >= ss;
}

bool rack_can_para(const rack_t *r, int slot) {
    if (slot < 0 || slot >= r->count || r->fx) return false;
    const module_type_t t = (module_type_t)r->slot[slot].type;
    return r->slot[slot].row < RACK_BRANCHES && rack_is_processor(t) && !rack_type_voice_only(t) && !rack_type_shared_only(t);
}

// The one-way rule: no per-voice-only module in row M, nor after its branch's shared start.
static bool rows_ok(const rack_t *r) {
    for (int i = 0; i < r->count; i++) {
        const rack_slot_t *s = &r->slot[i];
        if (!rack_type_voice_only((module_type_t)s->type)) continue;
        if (s->row >= ROW_M) return false;
        const int ss = rack_shared_start(r, s->row);
        if (ss != RACK_NONE && ss < i) return false;
    }
    return true;
}

bool rack_set_para(rack_t *r, int slot, bool on) {
    if (!rack_can_para(r, slot)) return false;
    const uint8_t old = r->slot[slot].para;
    r->slot[slot].para = on ? 1 : 0;
    if (rows_ok(r)) return true;
    r->slot[slot].para = old;                                                // a per-voice module follows it in the branch
    return false;
}

bool rack_can_insert(const rack_t *r, int pos, int row, module_type_t t) {
    if (r->count >= RACK_MAX || pos < 0 || pos > r->count || t >= MOD_TYPE_COUNT || row < 0 || row >= RACK_ROWS) return false;
    if (t == MOD_MSEQ && ms_pool_free(r) < 0) return false;
    if (r->fx) {                                                             // a chain of the pads: effects only, RACK_FX_SLOTS of them
        int n = 0;
        for (int i = 0; i < r->count; i++) n += r->slot[i].row == row;
        return rack_is_processor(t) && !rack_type_voice_only(t) && n < RACK_FX_SLOTS;
    }
    if (!synth_type_is_rack(r->cfg.type) && (row != ROW_M || !rack_is_processor(t))) return false;   // FM / Strings: effects in row M only
    if (rack_type_voice_only(t)) {
        if (row >= ROW_M) return false;
        for (int i = 0; i < pos; i++) if (r->slot[i].row == row && starts_shared(&r->slot[i])) return false;   // after the shared start
    } else if (rack_type_shared_only(t) && row < ROW_M) {
        for (int i = pos; i < r->count; i++) if (r->slot[i].row == row && rack_type_voice_only((module_type_t)r->slot[i].type)) return false;
    }
    return true;
}

static bool insert_raw(rack_t *r, int pos, int row, module_type_t type) {
    if (r->count >= RACK_MAX || pos < 0 || pos > r->count || type >= MOD_TYPE_COUNT) return false;
    int pool = -1;
    if (type == MOD_MSEQ && (pool = ms_pool_free(r)) < 0) return false;      // both motion sequencers are in use
    int id = 1;                                                                // the lowest number no module has (as the Studio numbers them)
    while (rack_find(r, id) != RACK_NONE) id++;
    for (int i = r->count; i > pos; i--) r->slot[i] = r->slot[i - 1];
    r->slot[pos] = (rack_slot_t){.type = (uint8_t)type, .id = (uint8_t)id, .row = (uint8_t)row, .penv = PARA_ENV_LEGATO, .out_lvl = 1.0f};
    for (int i = 0; i < info[type].nmp; i++) r->slot[pos].v[i] = info[type].mp[i].def;
    if (pool >= 0) { r->slot[pos].v[MP_MS_POOL] = (float)pool; ms_pattern_default(&r->ms[pool]); }
    r->count++;
    return true;
}

bool rack_insert(rack_t *r, int pos, module_type_t type) { return insert_raw(r, pos, 0, type); }

bool rack_insert_row(rack_t *r, int pos, int row, module_type_t type) {
    return rack_can_insert(r, pos, row, type) && insert_raw(r, pos, row, type);
}

int rack_add_m(rack_t *r, module_type_t type) { return rack_insert_row(r, r->count, ROW_M, type) ? r->count - 1 : RACK_NONE; }

bool rack_set_row(rack_t *r, int slot, int row) {
    if (slot < 0 || slot >= r->count || row < 0 || row >= RACK_ROWS) return false;
    rack_slot_t *s = &r->slot[slot];
    const uint8_t from = s->row;
    if (from == row) return true;
    if (r->fx) {                                                             // to another chain, while it has room
        int n = 0;
        for (int i = 0; i < r->count; i++) n += r->slot[i].row == row;
        if (n >= RACK_FX_SLOTS) return false;
        s->row = (uint8_t)row;
        return true;
    }
    if (!synth_type_is_rack(r->cfg.type)) return false;                      // FM / Strings: row M only
    s->row = (uint8_t)row;
    if (rows_ok(r)) return true;
    s->row = from;
    return false;
}

bool rack_has_signal(const rack_t *r, int slot) {
    const int row = r->slot[slot].row;
    if (r->fx) return true;                                                  // the pads feed every chain
    if (row >= ROW_M && !synth_type_is_rack(r->cfg.type)) return true;      // FM / Strings voices feed row M
    for (int i = 0; i < r->count; i++) {
        if (row < ROW_M && (i > slot || r->slot[i].row != row)) continue;   // a branch: its own sources up to the slot; row M: any branch's
        if (row >= ROW_M && r->slot[i].row >= ROW_M) continue;
        if (r->slot[i].type == MOD_OSC && !(r->slot[i].tgt_id && r->slot[i].v[MP_OC_MUTE] > 0.5f)) return true;
        if (r->slot[i].type == MOD_SAMPLER && r->slot[i].v[MP_SM_FILE] > 0.5f) return true;
    }
    return false;
}

void rack_cycle_target(rack_t *r, int slot, int dir) {
    rack_slot_t *s = &r->slot[slot];
    if (!rack_can_target((module_type_t)s->type)) return;
    // candidates: 0 = none, then every other module that takes modulation, in slot order (what the map's Connect offers: rack_mod_can)
    int cur = s->tgt_id ? rack_find(r, s->tgt_id) : RACK_NONE;   // slot index or none
    int n = r->count;
    int pos = cur + 1;                     // 0 = none, 1..n = slot+1
    for (int k = 0; k <= n; k++) {
        pos = (pos + dir + n + 1) % (n + 1);
        if (pos == 0) { s->tgt_id = 0; s->tgt_param = 0; depth_reset(r, slot); return; }
        if (pos - 1 != slot && rack_param_count((module_type_t)r->slot[pos - 1].type) > 0) { s->tgt_id = r->slot[pos - 1].id; s->tgt_param = 0; depth_reset(r, slot); return; }
    }
}

bool rack_set_target(rack_t *r, int slot, int target, int param) {
    if (slot < 0 || slot >= r->count || target < 0 || target >= r->count || slot == target) return false;
    rack_slot_t *s = &r->slot[slot];
    if (!rack_can_target((module_type_t)s->type) || param < 0 || param >= info[r->slot[target].type].nparams) return false;
    s->tgt_id = r->slot[target].id;
    s->tgt_param = (uint8_t)param;
    depth_reset(r, slot);
    return true;
}

bool rack_unlink(rack_t *r, int slot) {
    if (slot < 0 || slot >= r->count) return false;
    const uint8_t id = r->slot[slot].id;
    bool any = false;
    for (int k = r->n_cables - 1; k >= 0; k--)
        if (r->cable[k].from == id || r->cable[k].to == id) { rack_cable_remove(r, k); any = true; }
    if (rack_slot_is_audio(r, slot)) {                                          // its chain cables: out of it, and the one into it
        if (rack_chain_to(r, slot) != RACK_NONE) { r->slot[slot].cut = 1; any = true; }
        const int prev = rack_audio_prev(r, slot);
        if (prev != RACK_NONE && !r->slot[prev].cut) { r->slot[prev].cut = 1; any = true; }
    }
    for (int i = 0; i < r->count; i++) {
        rack_slot_t *s = &r->slot[i];
        if ((i == slot && s->tgt_id) || (i != slot && s->tgt_id == id)) { s->tgt_id = 0; s->tgt_param = 0; any = true; }
    }
    const int own = r->slot[slot].type == MOD_MSEQ ? (int)r->slot[slot].v[MP_MS_POOL] : -1;   // a motion sequencer: its lanes' targets too
    for (int p = 0; p < MS_POOL; p++)
        for (int l = 0; l < MS_LANES; l++) {
            ms_lane_t *ln = &r->ms[p].lane[l];
            if (ln->tgt_id && (p == own || ln->tgt_id == id)) { ln->tgt_id = 0; ln->tgt_param = 0; any = true; }
        }
    return any;
}

void rack_cycle_param(rack_t *r, int slot, int dir) {
    rack_slot_t *s = &r->slot[slot];
    int ti = s->tgt_id ? rack_find(r, s->tgt_id) : RACK_NONE;
    if (!rack_can_target((module_type_t)s->type) || ti == RACK_NONE) return;
    int n = info[r->slot[ti].type].nparams;
    s->tgt_param = (uint8_t)((s->tgt_param + dir + n) % n);
    depth_reset(r, slot);
}

void rack_slot_name(const rack_t *r, int slot, char *buf, int n) {
    snprintf(buf, n, "%d %s", r->slot[slot].id, info[r->slot[slot].type].code);
}

void rack_describe(const rack_t *r, int slot, char *buf, int n) {
    const rack_slot_t *s = &r->slot[slot];
    char me[8];
    rack_slot_name(r, slot, me, sizeof me);
    if (!rack_can_target((module_type_t)s->type)) { snprintf(buf, n, "%s %s", me, info[s->type].name); return; }
    if (s->type == MOD_OSC && !s->tgt_id) { snprintf(buf, n, "%s %s", me, info[s->type].name); return; }
    int ti = s->tgt_id ? rack_find(r, s->tgt_id) : RACK_NONE;
    if (ti == RACK_NONE) { snprintf(buf, n, "%s > (no target)", me); return; }
    char tg[8];
    rack_slot_name(r, ti, tg, sizeof tg);
    snprintf(buf, n, "%s > %s %s", me, tg, info[r->slot[ti].type].plong[s->tgt_param]);
}

/* ---------------- modulation depth units ---------------- */

static const depth_unit_t du_pitch = {"st",  -96, 96, 1,    12, 0};
static const depth_unit_t du_pct   = {"%",  -100, 100, 5,   50, 0};
static const depth_unit_t du_oct   = {"oct",  -8, 8, 0.25f, 2,  2};
static const depth_unit_t du_drive = {"oct",  -4, 4, 0.25f, 1,  2};
static const depth_unit_t du_plain = {"",     -2, 2, 0.05f, 1,  2};      // a target the mapper does not realise

int rack_mix_param(module_type_t t) {
    switch (t) {
        case MOD_SAT: case MOD_RING: case MOD_GLITCH: case MOD_EROSION: case MOD_DGLITCH: return 1;
        case MOD_COMB: case MOD_PHASER: case MOD_FLANGER: case MOD_DELAY: case MOD_DELAY2: case MOD_REVERB: case MOD_CHORUS:   // (DELAY2: GrvEP-fusion)
        case MOD_SPECTRAL: case MOD_CAB: case MOD_ENSEMBLE: case MOD_HADAMARD: return 0;
        default: return -1;
    }
}

const depth_unit_t *rack_depth_unit(module_type_t t, int param) {
    if (param == rack_mix_param(t)) return &du_pct;                       // a Mix: % of its whole range
    switch (t) {
        case MOD_OSC:     return param == 0 ? &du_pitch : &du_pct;     // (Mrph only exists on the engines: the mapper checks)
        case MOD_SAMPLER: return param == 0 ? &du_pitch : NULL;
        // GrvEP-fusion (2026-12-15, the owner: "les modules de RACK ne peuvent pas moduler certains paramètres, comme LFO > Glitch density"):
        // every target a module lists is realised (Res, TR Dpth, EQ, RG Freq, CP Thr were listed and did nothing) and more of them; a
        // rate / a frequency in octaves, the rest in % of the parameter's range (rack_graph.cpp's depth_target(), the engine's BlockMods)
        case MOD_FILTER:  return param == 0 ? &du_oct : (param == 1 ? &du_pct : NULL);
        case MOD_TREM:    return param == 0 ? &du_pct : (param == 1 ? &du_oct : NULL);
        case MOD_EQ:      return param < 3 ? &du_pct : NULL;
        case MOD_RING:    return param == 0 ? &du_oct : NULL;
        case MOD_PHASER: case MOD_FLANGER: return param == 1 ? &du_oct : (param < 4 ? &du_pct : NULL);
        case MOD_COMP:    return param == 0 ? &du_pct : NULL;
        case MOD_DELAY: case MOD_DELAY2: case MOD_REVERB: case MOD_HADAMARD: return param < rack_param_count(t) ? &du_pct : NULL;
        case MOD_SAT:     return param == 0 ? &du_drive : NULL;
        case MOD_GAIN:    return param == 0 ? &du_pct : NULL;         // Lvl: % of 0 .. 1
        case MOD_GLITCH:  return param == 0 ? &du_pct : NULL;         // Act: on while the value and the cable reach 50 %
        case MOD_EROSION: return param == 2 ? &du_oct : (param < 4 ? &du_pct : NULL);   // GrvEP-fusion: Amt, (Mix), Freq, Wdth
        case MOD_DGLITCH: return param < 3 ? &du_pct : NULL;          // GrvEP-fusion: Dest, (Mix), Dens
        default:          return NULL;
    }
}

int rack_depth_index(module_type_t t) {
    switch (t) {
        case MOD_LFO: return MP_LF_DEPTH;
        case MOD_RAND: return MP_RD_DEPTH;   // GrvEP-fusion
        case MOD_ENV: return MP_EN_DEPTH;
        case MOD_OSC: return MP_OC_DEPTH;
        case MOD_EG:  return MP_EG_DEPTH;
        case MOD_VEL: return MP_VL_DEPTH;
        case MOD_FOLLOW: return MP_EF_DEPTH;
        default:      return -1;
    }
}

static const depth_unit_t *unit_of(const rack_t *r, int slot) {
    const rack_slot_t *s = &r->slot[slot];
    int ti = s->tgt_id ? rack_find(r, s->tgt_id) : RACK_NONE;
    const depth_unit_t *u = ti == RACK_NONE ? NULL : rack_depth_unit((module_type_t)r->slot[ti].type, s->tgt_param);
    return u ? u : &du_plain;
}

static bool adjust_in(float *v, const depth_unit_t *u, int dir) {
    float nv = *v + (float)dir * fine_lin_step(u->step, u->decimals);
    if (nv < u->min) nv = u->min;
    if (nv > u->max) nv = u->max;
    if (nv > -u->step * 0.5f && nv < u->step * 0.5f) nv = 0;           // no float drift around zero
    if (nv == *v) return false;
    *v = nv;
    return true;
}

static void format_in(float v, const depth_unit_t *u, char *out, int n) { snprintf(out, n, "%+.*f%s", u->decimals, (double)v, u->unit); }

/* ---------------- the cables beyond the chains and the first targets ---------------- */

static bool says(char *why, int n, const char *fmt, const char *name) {
    if (why && n > 0) snprintf(why, (size_t)n, fmt, name);
    return false;
}

float rack_chain_level(const rack_t *r, int slot) {
    const rack_slot_t *s = &r->slot[slot];
    return s->type == MOD_OSC ? s->v[MP_OC_LEVEL] : s->type == MOD_SAMPLER ? s->v[MP_SM_LEVEL] : s->out_lvl;
}

void rack_set_chain_level(rack_t *r, int slot, float v) {
    rack_slot_t *s = &r->slot[slot];
    v = v < 0 ? 0 : v > 1 ? 1 : v;
    if (s->type == MOD_OSC) s->v[MP_OC_LEVEL] = v;
    else if (s->type == MOD_SAMPLER) s->v[MP_SM_LEVEL] = v;
    else s->out_lvl = v;
}

int rack_chain_to(const rack_t *r, int slot) {
    if (!rack_slot_is_audio(r, slot) || r->slot[slot].cut || r->slot[slot].loose) return RACK_NONE;
    return rack_audio_next(r, slot);
}

int rack_audio_ins(const rack_t *r, int slot) {
    int n = 0;
    const int prev = r->slot[slot].loose || !rack_slot_is_audio(r, slot) ? RACK_NONE : rack_audio_prev(r, slot);   // (a follower: its cables only)
    if (prev != RACK_NONE && !r->slot[prev].cut) n++;
    for (int k = 0; k < r->n_cables; k++) n += r->cable[k].kind == CABLE_AUDIO && r->cable[k].to == r->slot[slot].id;
    return n;
}

int rack_audio_outs(const rack_t *r, int slot) {
    int n = rack_chain_to(r, slot) != RACK_NONE;
    for (int k = 0; k < r->n_cables; k++) n += r->cable[k].kind == CABLE_AUDIO && r->cable[k].from == r->slot[slot].id;
    return n;
}

int rack_mod_targets(const rack_t *r, int slot) {
    const rack_slot_t *s = &r->slot[slot];
    int n = s->tgt_id && rack_find(r, s->tgt_id) != RACK_NONE;
    for (int k = 0; k < r->n_cables; k++) n += r->cable[k].kind == CABLE_MOD && r->cable[k].from == s->id;
    return n;
}

// The audio of `from` reaching `to`: along the chains (a branch's end into row M through the MIX) and the cables. 16 modules: a search.
bool rack_audio_reaches(const rack_t *r, int from, int to) {
    bool seen[RACK_MAX] = {false};
    int stack[RACK_MAX * 4], n = 0;
    stack[n++] = from;
    while (n) {
        const int at = stack[--n];
        if (at == to) return true;
        if (at < 0 || at >= r->count || seen[at]) continue;
        seen[at] = true;
        const int next = rack_chain_to(r, at);
        if (next >= 0) stack[n++] = next;
        else if (next == RACK_OUT && r->slot[at].row < ROW_M)                    // a branch's end: the MIX, then row M's first module
            for (int i = 0; i < r->count; i++) if (r->slot[i].row == ROW_M && chained(r, i)) { stack[n++] = i; break; }
        for (int k = 0; k < r->n_cables && n < RACK_MAX * 4; k++)
            if (r->cable[k].kind == CABLE_AUDIO && r->cable[k].from == r->slot[at].id) {
                const int t = rack_find(r, r->cable[k].to);
                if (t != RACK_NONE) stack[n++] = t;
            }
    }
    return false;
}

// A send bus for voice cables into shared module `to`: it has one already, or one of the RACK_SENDS is free.
static bool send_bus_for(const rack_t *r, int to) {
    uint8_t used[RACK_CABLES];
    int nu = 0;
    for (int k = 0; k < r->n_cables; k++) {
        const rack_cable_t *c = &r->cable[k];
        const int a = rack_find(r, c->from), b = rack_find(r, c->to);
        if (c->kind != CABLE_AUDIO || a == RACK_NONE || b == RACK_NONE || rack_slot_is_shared(r, a) || !rack_slot_is_shared(r, b)) continue;
        if (c->to == r->slot[to].id) return true;
        bool seen = false;
        for (int i = 0; i < nu; i++) seen |= used[i] == c->to;
        if (!seen) used[nu++] = c->to;
    }
    return nu < RACK_SENDS;
}

bool rack_audio_can(const rack_t *r, int from, int to, char *why, int n) {
    char name[8] = "";
    if (to >= 0 && to < r->count) rack_slot_name(r, to, name, sizeof name);
    if (from < 0 || from >= r->count || to < 0 || to >= r->count || !rack_slot_is_audio(r, from)) return says(why, n, "No audio there", name);
    if (from == to) return says(why, n, "Pick another module", name);
    if (!rack_takes_audio((module_type_t)r->slot[to].type)) return says(why, n, "%s takes no audio", name);
    if (rack_chain_to(r, from) == to) return says(why, n, "Already cabled to %s", name);
    for (int k = 0; k < r->n_cables; k++)
        if (r->cable[k].kind == CABLE_AUDIO && r->cable[k].from == r->slot[from].id && r->cable[k].to == r->slot[to].id)
            return says(why, n, "Already cabled to %s", name);
    if (rack_audio_outs(r, from) >= RACK_AUDIO_MAX) return says(why, n, "4 audio cables out at most", name);
    if (rack_audio_ins(r, to) >= RACK_AUDIO_MAX) return says(why, n, "%s: 4 audio cables in at most", name);
    if (r->n_cables >= RACK_CABLES) return says(why, n, "No room for more cables", name);
    if (rack_audio_reaches(r, to, from)) return says(why, n, "%s is before it: a loop", name);
    const bool fs = rack_slot_is_shared(r, from);
    if (r->slot[to].type == MOD_FOLLOW) {                                       // a follower takes either scope: it runs where they meet
        bool voice_in = !fs;                                                    // shared, its voice sources come summed on a send bus
        for (int k = 0; k < r->n_cables && !voice_in; k++) {
            const int a = rack_find(r, r->cable[k].from);
            voice_in = r->cable[k].kind == CABLE_AUDIO && r->cable[k].to == r->slot[to].id && a != RACK_NONE && !rack_slot_is_shared(r, a);
        }
        if (follower_shared(r, to, from) && voice_in && !send_bus_for(r, to)) return says(why, n, "2 shared modules take voice cables at most", name);
        return true;
    }
    const bool ts = rack_slot_is_shared(r, to);
    if (fs && !ts) return says(why, n, "%s runs per voice: before it", name);
    if (!fs && ts && !send_bus_for(r, to)) return says(why, n, "2 shared modules take voice cables at most", name);   // the voices summed on a send bus
    return true;
}

int rack_add_loose(rack_t *r, int row, module_type_t type) {
    if (type >= MOD_TYPE_COUNT || row < 0 || row >= RACK_ROWS) return RACK_NONE;
    int pos = r->count, first = r->count;                                       // its row's end (or its start: the rules may refuse the end)
    for (int i = 0; i < r->count; i++) if (r->slot[i].row == row) { if (first == r->count) first = i; pos = i + 1; }
    if (!rack_can_insert(r, pos, row, type)) pos = first;
    if (!rack_insert_row(r, pos, row, type)) return RACK_NONE;
    if (rack_is_audio(type)) r->slot[pos].loose = 1;
    return pos;
}

bool rack_audio_connect(rack_t *r, int from, int to) {
    if (!rack_audio_can(r, from, to, NULL, 0)) return false;
    r->cable[r->n_cables++] = (rack_cable_t){CABLE_AUDIO, r->slot[from].id, r->slot[to].id, 0, 1.0f};
    return true;
}

bool rack_mod_can(const rack_t *r, int from, int to, char *why, int n) {
    char name[8] = "";
    if (to >= 0 && to < r->count) rack_slot_name(r, to, name, sizeof name);
    if (from < 0 || from >= r->count || to < 0 || to >= r->count) return says(why, n, "No module there", name);
    if (from == to) return says(why, n, "Pick another module", name);
    if (!rack_can_target((module_type_t)r->slot[from].type)) return says(why, n, "It modulates nothing", name);
    if (rack_param_count((module_type_t)r->slot[to].type) <= 0) return says(why, n, "%s takes no modulation", name);
    if (rack_mod_targets(r, from) >= RACK_MOD_MAX) return says(why, n, "6 targets at most", name);
    if (r->slot[from].tgt_id && r->n_cables >= RACK_CABLES) return says(why, n, "No room for more cables", name);
    if (r->slot[from].type == MOD_FOLLOW && info[r->slot[to].type].audio && rack_slot_is_shared(r, to) && !rack_slot_is_shared(r, from)) {
        bool voice_in = false;                                                  // a shared target: the follower runs once, its voice sources on a send bus
        for (int k = 0; k < r->n_cables; k++) voice_in |= r->cable[k].kind == CABLE_AUDIO && r->cable[k].to == r->slot[from].id;
        if (voice_in && !send_bus_for(r, from)) return says(why, n, "2 shared modules take voice cables at most", name);
    }
    return true;
}

bool rack_mod_connect(rack_t *r, int from, int to, int param) {
    if (!rack_mod_can(r, from, to, NULL, 0)) return false;
    rack_slot_t *s = &r->slot[from];
    if (!s->tgt_id || rack_find(r, s->tgt_id) == RACK_NONE) return rack_set_target(r, from, to, param);   // its first target
    const depth_unit_t *u = rack_depth_unit((module_type_t)r->slot[to].type, param);
    r->cable[r->n_cables++] = (rack_cable_t){CABLE_MOD, s->id, r->slot[to].id, (uint8_t)param, u ? u->def : 1.0f};
    return true;
}

void rack_cable_remove(rack_t *r, int k) {
    if (k < 0 || k >= r->n_cables) return;
    for (int i = k; i < r->n_cables - 1; i++) r->cable[i] = r->cable[i + 1];
    r->n_cables--;
}

void rack_cable_cycle_param(rack_t *r, int k, int dir) {
    if (k < 0 || k >= r->n_cables || r->cable[k].kind != CABLE_MOD) return;
    rack_cable_t *c = &r->cable[k];
    const int ti = rack_find(r, c->to);
    if (ti == RACK_NONE) return;
    const int n = info[r->slot[ti].type].nparams;
    if (n <= 0) return;
    c->param = (uint8_t)((c->param + dir + n) % n);
    const depth_unit_t *u = rack_depth_unit((module_type_t)r->slot[ti].type, c->param);
    c->amt = u ? u->def : 1.0f;
}

void rack_target_remove(rack_t *r, int slot) {
    rack_slot_t *s = &r->slot[slot];
    s->tgt_id = 0;
    s->tgt_param = 0;
    for (int k = 0; k < r->n_cables; k++) {
        if (r->cable[k].kind != CABLE_MOD || r->cable[k].from != s->id) continue;
        s->tgt_id = r->cable[k].to;                                             // its next cable becomes its first target
        s->tgt_param = r->cable[k].param;
        const int di = rack_depth_index((module_type_t)s->type);
        if (di >= 0) s->v[di] = r->cable[k].amt;
        rack_cable_remove(r, k);
        return;
    }
}

static const depth_unit_t du_level = {"", 0, 1, 0.05f, 1, 2};

static const depth_unit_t *cable_unit(const rack_t *r, const rack_cable_t *c) {
    if (c->kind == CABLE_AUDIO) return &du_level;
    const int ti = rack_find(r, c->to);
    const depth_unit_t *u = ti == RACK_NONE ? NULL : rack_depth_unit((module_type_t)r->slot[ti].type, c->param);
    return u ? u : &du_plain;
}

bool rack_cable_adjust(rack_t *r, int k, int dir) {
    if (k < 0 || k >= r->n_cables) return false;
    return adjust_in(&r->cable[k].amt, cable_unit(r, &r->cable[k]), dir);
}

void rack_cable_format(const rack_t *r, int k, char *out, int n) {
    if (k < 0 || k >= r->n_cables) { snprintf(out, (size_t)n, "--"); return; }
    const rack_cable_t *c = &r->cable[k];
    if (c->kind == CABLE_AUDIO) snprintf(out, (size_t)n, "%.2f", (double)c->amt);
    else format_in(c->amt, cable_unit(r, c), out, n);
}

bool rack_depth_adjust(rack_t *r, int slot, int dir) {
    const int i = rack_depth_index((module_type_t)r->slot[slot].type);
    return i >= 0 && adjust_in(&r->slot[slot].v[i], unit_of(r, slot), dir);
}

void rack_depth_format(const rack_t *r, int slot, char *out, int n) {
    const int i = rack_depth_index((module_type_t)r->slot[slot].type);
    format_in(i >= 0 ? r->slot[slot].v[i] : 0, unit_of(r, slot), out, n);
}

float rack_depth_norm(const rack_t *r, int slot) {
    const int i = rack_depth_index((module_type_t)r->slot[slot].type);
    const depth_unit_t *u = unit_of(r, slot);
    const float v = i >= 0 ? r->slot[slot].v[i] : 0, f = (v - u->min) / (u->max - u->min);
    return f < 0 ? 0 : (f > 1 ? 1 : f);
}

static void depth_reset(rack_t *r, int slot) {
    const int i = rack_depth_index((module_type_t)r->slot[slot].type);
    if (i >= 0) r->slot[slot].v[i] = unit_of(r, slot)->def;
}

bool rack_ms_depth_adjust(const rack_t *r, int slot, ms_lane_t *l, int dir) {
    (void)slot;
    int ti = l->tgt_id ? rack_find(r, l->tgt_id) : RACK_NONE;
    const depth_unit_t *u = ti == RACK_NONE ? NULL : rack_depth_unit((module_type_t)r->slot[ti].type, l->tgt_param);
    return adjust_in(&l->depth, u ? u : &du_plain, dir);
}

void rack_ms_depth_format(const rack_t *r, ms_lane_t *l, char *out, int n) {
    int ti = l->tgt_id ? rack_find(r, l->tgt_id) : RACK_NONE;
    const depth_unit_t *u = ti == RACK_NONE ? NULL : rack_depth_unit((module_type_t)r->slot[ti].type, l->tgt_param);
    format_in(l->depth, u ? u : &du_plain, out, n);
}

/* ---------------- motion sequencer lanes ---------------- */

ms_pattern_t *rack_ms(rack_t *r, int slot) { return &r->ms[(int)r->slot[slot].v[MP_MS_POOL] % MS_POOL]; }
const ms_pattern_t *rack_ms_const(const rack_t *r, int slot) { return &r->ms[(int)r->slot[slot].v[MP_MS_POOL] % MS_POOL]; }

// What the engine mapper can realise (keep in step with rack_graph.cpp): oscillator pitch / level / PW, filter cutoff, saturation drive.
bool rack_ms_target_ok(module_type_t t, int param) {
    switch (t) {
        case MOD_OSC:    return param < 4;
        case MOD_SAMPLER: return param == 0;
        case MOD_FILTER: return param == 0;
        case MOD_SAT:    return param <= 1;
        case MOD_GAIN:   return param == 0;
        case MOD_GLITCH: return param <= 1;
        case MOD_EROSION: return param <= 1;   // GrvEP-fusion
        case MOD_DGLITCH: return param <= 1;   // GrvEP-fusion
        default:         return param == rack_mix_param(t);
    }
}

void rack_ms_cycle_target(rack_t *r, int slot, int lane, int dir) {
    ms_lane_t *l = &rack_ms(r, slot)->lane[lane];
    // candidates: 0 = none, then (module, parameter) pairs in slot order
    int cand[1 + RACK_MAX * 3][2], n = 1, cur = 0;
    cand[0][0] = 0; cand[0][1] = 0;
    for (int i = 0; i < r->count; i++) {
        if (i == slot) continue;
        for (int p = 0; p < info[r->slot[i].type].nparams; p++) {
            if (!rack_ms_target_ok((module_type_t)r->slot[i].type, p)) continue;
            cand[n][0] = r->slot[i].id; cand[n][1] = p;
            if (l->tgt_id == r->slot[i].id && l->tgt_param == p) cur = n;
            n++;
        }
    }
    cur = (cur + dir + n) % n;
    l->tgt_id = (uint8_t)cand[cur][0];
    l->tgt_param = (uint8_t)cand[cur][1];
    {
        const int ti = l->tgt_id ? rack_find(r, l->tgt_id) : RACK_NONE;
        const depth_unit_t *u = ti == RACK_NONE ? NULL : rack_depth_unit((module_type_t)r->slot[ti].type, l->tgt_param);
        l->depth = (u ? u : &du_plain)->def;
    }
}

void rack_ms_target_name(const rack_t *r, const ms_lane_t *l, char *buf, int n) {
    int ti = l->tgt_id ? rack_find(r, l->tgt_id) : RACK_NONE;
    if (ti == RACK_NONE) { snprintf(buf, n, "--"); return; }
    char nm[8];
    rack_slot_name(r, ti, nm, sizeof nm);
    snprintf(buf, n, "%s %s", nm, info[r->slot[ti].type].pshort[l->tgt_param]);
}

bool rack_ms_adjust_step(ms_lane_t *l, int step, int dir) {
    int v = l->val[step] + dir * 5;
    if (v < 0) v = 0;
    if (v > 100) v = 100;
    bool changed = v != l->val[step];
    l->val[step] = (uint8_t)v;
    return changed;
}

void rack_ms_toggle_step(ms_lane_t *l, int step) { l->active ^= (uint16_t)(1u << step); }

/* ---------------- module parameters ---------------- */

int rack_mparam_count(module_type_t t) { return info[t].nmp; }
const char *rack_mparam_label(module_type_t t, int i) { return info[t].mp[i].name; }

const char *rack_slot_mparam_label(const rack_slot_t *s, int i) {
    if (s->type == MOD_OSC && i == MP_OC_PW && rack_wave_id((int)s->v[MP_OC_WAVE]) >= OC_FIRST_ENGINE) return "Timb";
    return rack_mparam_label((module_type_t)s->type, i);
}

bool rack_mparam_adjust(rack_slot_t *s, int i, int dir) {
    const float nv = pdesc_step(&info[s->type].mp[i], s->v[i], dir, g_fine_step);    // (an enumeration keeps its steps)
    if (nv == s->v[i]) return false;
    s->v[i] = nv;
    return true;
}

bool rack_mparam_is_continuous(module_type_t t, int i) { return i >= 0 && i < info[t].nmp && pdesc_is_continuous(&info[t].mp[i]); }

float rack_mparam_norm(const rack_slot_t *s, int i) {
    const mp_t *d = &info[s->type].mp[i];
    return pdesc_is_continuous(d) ? pdesc_to_norm(d, s->v[i]) : 0.0f;
}

// Back to the value a new module starts with (insert_raw). Not the sampler's File nor the motion sequencer's pool: they are not values.
static bool keeps_value(const rack_slot_t *s, int i) { return (s->type == MOD_SAMPLER && i == MP_SM_FILE) || (s->type == MOD_MSEQ && i == MP_MS_POOL); }

bool rack_mparam_reset(rack_slot_t *s, int i) {
    if (s->type >= MOD_TYPE_COUNT || i < 0 || i >= info[s->type].nmp || keeps_value(s, i)) return false;
    const float d = info[s->type].mp[i].def;
    if (s->v[i] == d) return false;
    s->v[i] = d;
    return true;
}

bool rack_slot_reset(rack_t *r, int slot) {
    if (slot < 0 || slot >= r->count) return false;
    bool any = false;
    for (int i = 0; i < MOD_PARAM_MAX; i++) any |= rack_mparam_reset(&r->slot[slot], i);
    return any;
}

bool rack_mparam_set_norm(rack_slot_t *s, int i, float n) {
    const mp_t *d = &info[s->type].mp[i];
    if (!pdesc_is_continuous(d)) return false;
    const float nv = pdesc_from_norm(d, n);                    // to the precision shown: semitones, cents, counts stay whole
    if (nv == s->v[i]) return false;
    s->v[i] = nv;
    return true;
}

void rack_mparam_format(const rack_slot_t *s, int i, char *out, int n) {
    const mp_t *d = &info[s->type].mp[i];
    const float v = s->v[i];
    if (d->curve != PARAM_ENUM && s->type == MOD_SAMPLER && i == MP_SM_SLICE && v < 0.5f) { snprintf(out, n, "All"); return; }
    pdesc_format(d, v, out, (size_t)n);
}

#include "platform/engine/rack_graph.h"
#include <algorithm>
#include <cmath>
#include "engine/core/engine.h"
#include "engine/modules/builtin.h"
#include "engine/modules/fx_modules.h"
#include "engine/modules/fx2_modules.h"
#include "engine/modules/motion_seq.h"
#include "engine/modules/mi_osc.h"
#include "engine/modules/osc_engines.h"
#include "engine/modules/para_modules.h"
#include "engine/modules/sampler_modules.h"
#include "engine/modules/strings_modules.h"
#include "engine/modules/synth_modules.h"
#include "platform/engine/dx7_convert.h"
#include "platform/engine/fm_patch_gain.h"

namespace sc {
namespace {

constexpr int kSemi = 256;

q15 q(double x) { return static_cast<q15>(std::lround(std::fmax(-1.0, std::fmin(1.0, x)) * 32767.0)); }
// A modulation cable's depth. Full scale is nudged to 32766: an exactly unity cable is wired straight through with no gain stage, so moving the
// depth knob onto or off the maximum would need a full graph rebuild (an audible stall) instead of a live gain change.
q15 qd(double x) { const q15 v = q(x); return v == kUnity ? static_cast<q15>(kUnity - 1) : v; }
int32_t hz_pitch(double hz) { return static_cast<int32_t>(std::lround(69.0 * kSemi + 12.0 * kSemi * std::log2(hz / 440.0))); }

// A rack filter type (FILT_*) as Filter parameters: the SVF types set mode / slope / a Q boost; the light ones (LP6, Ladr, ChLP) set the
// algorithm and pass the rack's Res (Q 0.5..10) as 0..1. Every type is a parameter change of the same node (switching type never rebuilds).
void filter_params(NodeDesc *f, int type, double cut_hz, double res_q) {
    static const int mode[FILT_COUNT] = {FLTM_LP, FLTM_LP, FLTM_BP, FLTM_HP, FLTM_LP, FLTM_NOTCH, FLTM_LP, FLTM_LP, FLTM_LP, FLTM_AP};
    static const int algo[FILT_COUNT] = {FLTA_SVF, FLTA_SVF, FLTA_SVF, FLTA_SVF, FLTA_SVF, FLTA_SVF, FLTA_LP6, FLTA_LADDER, FLTA_CHAM, FLTA_SVF};
    const int sections = type == FILT_LP24 ? 2 : 1;
    f->param[FLT_MODE] = mode[type];
    f->param[FLT_SECTIONS] = sections;
    f->param[FLT_ALGO] = algo[type];
    f->param[FLT_CUTOFF] = hz_pitch(cut_hz);
    if (algo[type] != FLTA_SVF) {
        f->param[FLT_RES] = q((res_q - 0.5) / 9.5);
    } else {
        const double q_last = sections == 2 ? 1.30656 : 0.70711;
        const double boost = (res_q / q_last - 1.0) / 15.0;           // Q of the last section = Butterworth Q x (1 + 15 res)
        f->param[FLT_RES] = q(boost > 0.0 ? boost : 0.0);
    }
}
int32_t filter_fmq(const rack_slot_t &s) { const int q = static_cast<int>(s.v[MP_FL_FMQ]); return q < FLTQ_EXACT ? FLTQ_EXACT : (q > FLTQ_EVERY4 ? FLTQ_EVERY4 : q); }   // Hi Mid Lo = the engine's order
int32_t ms_i(double ms) { return static_cast<int32_t>(std::lround(ms < 1 ? 1 : ms)); }

struct B {
    GraphDesc &g;
    const Registry &reg;
    bool ok = true;
    NodeDesc *add(int id, int type) {
        NodeDesc *n = g.add_node(reg, id, type);
        if (!n) ok = false;
        return n;
    }
    void cable(int src, int sp, int dst, Dst kind, int dp, q15 depth = kUnity, bool delayed = false) { if (!g.connect(src, sp, dst, kind, dp, depth, delayed)) ok = false; }
};

constexpr int kGrvModeIn = 119;   // GrvEP-fusion: GrvEP's ModeIn (src/grv_mode_in.h's T_GRV_MODEIN): a GrvEP mode's output (2026-12-19)
constexpr int kGrvInput = 123;   // GrvEP-fusion: GrvEP's Input module (src/grv_input_in.h's T_GRV_INPUT): the audio input (2026-12-15)
constexpr int kGrvExtIn = 121;   // GrvEP-fusion: GrvEP's ExtIn module (src/grv_ext_in.h's T_GRV_EXTIN), registered by audio_engine.cpp

int node_of(int rack_id) { return RN_MODULES + 2 * (rack_id % 100); }

int osc_wave(int w) {
    static const int map[6] = {WAVE_SINE_, WAVE_PULSE_, WAVE_SAW_DOWN_, WAVE_SAW_, WAVE_TRI_, WAVE_NOISE_};   // Sine Pulse SawDn SawUp Tri Noise
    return map[w < 0 ? 0 : (w > 5 ? 5 : w)];
}
int lfo_shape(int s) {
    static const int map[4] = {LFOS_SINE, LFOS_TRI, LFOS_SAW_DOWN, LFOS_SQUARE};
    return map[s < 0 ? 0 : (s > 3 ? 3 : s)];
}

struct Target { int node; int param; bool supported; int node2 = 0; };   // node2: the right channel's node of a pair (0 = none)

// Where a modulator's cable lands and how many of the rack's depth units (st / oct / %) a full-scale signal means there. The engine modules'
// own modulation ranges are set to match when their nodes are built (OSC_PITCH_MOD 96 st, FLT_CUT_MOD 8 oct, SHP_DRIVE_MOD 4 oct).
struct DepthTarget { int dst; double range; };
int mix_dst(int type) {                                                       // the engine node's Mix parameter
    switch (type) {
        case MOD_SAT: return SHP_MIX;       case MOD_COMB: return CMB_MIX;      case MOD_RING: return SFT_MIX;
        case MOD_PHASER: return PHS_MIX;    case MOD_FLANGER: return FLG_MIX;   case MOD_DELAY: case MOD_DELAY2: return DLY_MIX;   /* (DELAY2: GrvEP-fusion) */
        case MOD_REVERB: return RVB_MIX;    case MOD_CHORUS: return CHR_MIX;    case MOD_SPECTRAL: return SPX_MIX;
        case MOD_CAB: return CNV_MIX;       case MOD_ENSEMBLE: return ENS_MIX;  case MOD_HADAMARD: return HDM_MIX;
        case MOD_GLITCH: return GLT_MIX;
        case MOD_EROSION: return ERO_MIX;   // GrvEP-fusion
        case MOD_DGLITCH: return DGL_MIX;   // GrvEP-fusion
        default: return -1;
    }
}
bool depth_target(const rack_slot_t &t, int param, bool supported, DepthTarget &out) {
    if (!supported) return false;
    if (param == rack_mix_param(static_cast<module_type_t>(t.type)) && mix_dst(t.type) >= 0) {   // a Mix: full scale = its whole range (ModLine)
        out = DepthTarget{mix_dst(t.type), 100.0};
        return true;
    }
    switch (t.type) {
        case MOD_OSC:
            if (rack_wave_id(static_cast<int>(t.v[MP_OC_WAVE])) >= OC_FIRST_MI) {                  // a Mutable Instruments model: the same four
                static const int dst[4] = {MI_PITCH, MI_LEVEL, MI_TIMBRE, MI_MORPH_P};
                out = DepthTarget{dst[param & 3], param == 0 ? 96.0 : 100.0};
                return param < 4;
            }
            if (rack_wave_id(static_cast<int>(t.v[MP_OC_WAVE])) >= OC_FIRST_ENGINE) {              // an engine: pitch, level, timbre, morph
                static const int dst[4] = {OSCX_PITCH, OSCX_LEVEL, OSCX_TIMBRE, OSCX_MORPH};
                out = DepthTarget{dst[param & 3], param == 0 ? 96.0 : 100.0};
                return param < 4;
            }
            out = param == 0 ? DepthTarget{OSC_PITCH, 96.0} : (param == 1 ? DepthTarget{OSC_LEVEL, 100.0} : DepthTarget{OSC_PW, 100.0});
            return param < 3;
        case MOD_SAMPLER: out = DepthTarget{SMPR_TUNE, 96.0}; return param == 0;
        case MOD_FILTER:  out = param == 0 ? DepthTarget{FLT_CUTOFF, 8.0} : DepthTarget{FLT_RES, 100.0}; return param < 2;   // (Res: GrvEP-fusion)
        // GrvEP-fusion (2026-12-15): the targets the engine modules now take once a block (BlockMods, engine/core/module.h): a full-scale
        // cable = the parameter's whole range, so a rate / a frequency's range is its span in octaves, the rest 100 (% of it)
        case MOD_TREM:    out = param == 0 ? DepthTarget{TRM_DEPTH, 100.0} : DepthTarget{TRM_RATE, 14.0}; return param < 2;
        case MOD_EQ: {    static const int dst[3] = {EQ_MID, EQ_LOW, EQ_HIGH}; out = DepthTarget{dst[param < 0 ? 0 : param % 3], 100.0}; return param >= 0 && param < 3; }
        case MOD_RING:    out = DepthTarget{SFT_FREQ, 20.0}; return param == 0;
        case MOD_PHASER:  out = param == 1 ? DepthTarget{PHS_RATE, 14.0} : (param == 2 ? DepthTarget{PHS_DEPTH, 100.0} : DepthTarget{PHS_FEEDBACK, 100.0}); return param >= 1 && param < 4;
        case MOD_FLANGER: out = param == 1 ? DepthTarget{FLG_RATE, 14.0} : (param == 2 ? DepthTarget{FLG_DEPTH, 100.0} : DepthTarget{FLG_FEEDBACK, 100.0}); return param >= 1 && param < 4;
        case MOD_COMP:    out = DepthTarget{CMP_THRESH, 100.0}; return param == 0;
        // the delay's Time: the engine's own per-sample modulation, +-DLY_TIME_MOD at full scale (its time, 200 ms at most: delay_params())
        case MOD_DELAY: case MOD_DELAY2: out = param == 1 ? DepthTarget{DLY_TIME, 100.0} : DepthTarget{DLY_FEEDBACK, 100.0}; return param == 1 || param == 2;
        case MOD_REVERB:  out = param == 1 ? DepthTarget{RVB_DECAY, 100.0} : (param == 2 ? DepthTarget{RVB_SIZE, 100.0} : DepthTarget{RVB_DAMP, -140.0}); return param >= 1 && param < 4;   // (Damp: the engine's cutoff, 75 of its 105 semitones the knob's range, the other way)
        case MOD_HADAMARD: out = param == 1 ? DepthTarget{HDM_DECAY, 100.0} : DepthTarget{HDM_DAMP, 100.0}; return param == 1 || param == 2;
        case MOD_SAT:     out = DepthTarget{SHP_DRIVE, 4.0}; return param == 0;
        // GrvEP-fusion: modulators as targets (see the modulator passes in rack_graph_build). Rate in octaves (the
        // LFO node's LFO_RATE_MOD is set to 8 octaves), Depth as a fraction of the modulator's own (its VCA's level).
        case MOD_LFO: case MOD_RAND: out = param == 0 ? DepthTarget{LFO_RATE, 8.0} : DepthTarget{VCA_LEVEL, 1.0}; return param < 2;   // (RAND: GrvEP-fusion)
        case MOD_ENV: case MOD_EG: out = DepthTarget{VCA_LEVEL, 1.0}; return param == 0;
        case MOD_GAIN:    out = DepthTarget{GAIN_LEVEL, 100.0}; return param == 0;
        case MOD_GLITCH:  out = DepthTarget{GLT_ACT, 100.0}; return param == 0;
        case MOD_EROSION: out = param == 0 ? DepthTarget{ERO_AMOUNT, 100.0} : (param == 2 ? DepthTarget{ERO_FREQ, 11.0} : DepthTarget{ERO_WIDTH, 100.0}); return param == 0 || param == 2 || param == 3;   // GrvEP-fusion
        case MOD_DGLITCH: out = param == 0 ? DepthTarget{DGL_DESTROY, 100.0} : DepthTarget{DGL_DENSITY, 100.0}; return param == 0 || param == 2;  // GrvEP-fusion
        default:          return false;
    }
}

// The running signal of a shared part (a branch after its Para point, row M): a list of cables per channel. Mono = both channels are the
// same signal, so a mono module (filter, saturator) is one node; after a stereo effect it is a pair (a node per channel).
struct Src { int node, port; q15 g; };
struct Run2 {
    Src L[kMaxFanIn], R[kMaxFanIn];
    int n = 0;
    bool mono = true;
    void set_mono(int node, int port) { L[0] = R[0] = Src{node, port, kUnity}; n = 1; mono = true; }
    void set_stereo(int l, int pl, int r, int pr) { L[0] = Src{l, pl, kUnity}; R[0] = Src{r, pr, kUnity}; n = 1; mono = false; }
};

int32_t fx_rate(double hz) { return static_cast<int32_t>(std::lround(12.0 * kSemi * std::log2(hz))); }   // the FX nodes' rate unit

void sat_params(NodeDesc *n, const rack_slot_t &s) {
    n->param[SHP_MODE] = static_cast<int>(s.v[MP_SA_MODE]) % SHPM_N;        // the rack's list is the engine's order
    n->param[SHP_DRIVE] = static_cast<int32_t>(std::lround(std::log2(s.v[MP_SA_DRIVE] < 1 ? 1 : s.v[MP_SA_DRIVE]) * kSemi));
    n->param[SHP_MIX] = q(s.v[MP_SA_MIX]);
    n->param[SHP_BITS] = 4;
    n->param[SHP_DRIVE_MOD] = 4 * 256;                                       // cable depth = octaves / 4
}

void filter_env_params(NodeDesc *e, const rack_slot_t &s) {
    e->param[ENV_ATTACK] = ms_i(s.v[MP_FL_A]); e->param[ENV_DECAY] = ms_i(s.v[MP_FL_D]);
    e->param[ENV_SUSTAIN] = q(s.v[MP_FL_S]); e->param[ENV_RELEASE] = ms_i(s.v[MP_FL_R]);
    e->param[ENV_A_CURVE] = q(s.v[MP_FL_ACV] / 100.0); e->param[ENV_D_CURVE] = q(s.v[MP_FL_DCV] / 100.0); e->param[ENV_R_CURVE] = q(s.v[MP_FL_RCV] / 100.0);
}

// The engine node of an FX module: the stereo global one, or the mono per-voice one of a cheap effect (-1: none, a heavy effect per voice).
int fx_type(int mod, bool voice) {
    switch (mod) {
        case MOD_TREM:     return voice ? T_TREMOLO_V : T_TREMOLO;
        case MOD_EQ:       return voice ? T_EQ3_V : T_EQ3;
        case MOD_RING:     return voice ? T_SHIFTER_V : T_SHIFTER;
        case MOD_PHASER:   return voice ? T_PHASER_V : T_PHASER;
        case MOD_FLANGER:  return voice ? T_FLANGER_V : T_FLANGER;
        case MOD_COMP:     return voice ? T_COMP_V : T_COMP;
        case MOD_DELAY:    return voice ? -1 : T_DELAY2;   // GrvEP-fusion (2026-12-15, the owner: "remplace delay par sa version optimisée"): the same sound, cheaper
        case MOD_REVERB:   return voice ? -1 : T_REVERB;
        case MOD_CHORUS:   return voice ? -1 : T_CHORUS;
        case MOD_SPECTRAL: return voice ? -1 : T_SPECTRAL;
        case MOD_CAB:      return voice ? -1 : T_CONV;
        case MOD_ENSEMBLE: return voice ? -1 : T_ENSEMBLE;
        case MOD_HADAMARD: return voice ? -1 : T_HADAMARD;
        case MOD_GAIN:     return voice ? T_GAIN_V : T_GAIN;
        case MOD_GLITCH:   return voice ? -1 : T_GLITCH;
        case MOD_EROSION:  return voice ? -1 : T_EROSION;   // GrvEP-fusion
        case MOD_DGLITCH:  return voice ? -1 : T_DGLITCH;   // GrvEP-fusion
        case MOD_DELAY2:   return voice ? -1 : T_DELAY;     // GrvEP-fusion: the original Delay, off the menu (test 82 compares them)
        case MOD_TAPE:     return voice ? -1 : 124;         // GrvEP-fusion (2026-12-19): the master's FX, GrvEP's modules (src/grv_master_fx.h's
        case MOD_SLICER:   return voice ? -1 : 125;         //   T_GRV_TAPE .. T_GRV_CRUSH, registered by audio_engine.cpp)
        case MOD_DUCK:     return voice ? -1 : 126;
        case MOD_CRUSH:    return voice ? -1 : 127;
        case MOD_DRIVE:    return voice ? -1 : 118;         // GrvEP-fusion (2026-12-23): src/grv_drive.h's T_GRV_DRIVE
        default:           return -1;
    }
}

// An FX module's values (the rack's units, rack.c) as its engine node's parameters (the same for the stereo and the per-voice version).
void fx_params(NodeDesc *n, const rack_slot_t &s) {
    const float *v = s.v;
    switch (s.type) {
        case MOD_CHORUS:
            n->param[CHR_MODE] = static_cast<int32_t>(v[MP_CH_MODE]); n->param[CHR_MIX] = q(v[MP_CH_MIX]);
            break;
        case MOD_PHASER:
            n->param[PHS_RATE] = fx_rate(v[MP_PH_RATE]); n->param[PHS_DEPTH] = q(v[MP_PH_DEPTH]); n->param[PHS_FEEDBACK] = q(v[MP_PH_FB] / 100.0); n->param[PHS_MIX] = q(v[MP_PH_MIX]);
            break;
        case MOD_FLANGER:
            n->param[FLG_RATE] = fx_rate(v[MP_PH_RATE]); n->param[FLG_DEPTH] = q(v[MP_PH_DEPTH]); n->param[FLG_FEEDBACK] = q(v[MP_PH_FB] / 100.0); n->param[FLG_MIX] = q(v[MP_PH_MIX]);
            break;
        case MOD_TREM:
            n->param[TRM_RATE] = fx_rate(v[MP_TR_RATE]); n->param[TRM_DEPTH] = q(v[MP_TR_DEPTH]);
            n->param[TRM_SHAPE] = static_cast<int32_t>(v[MP_TR_SHAPE]); n->param[TRM_MODE] = static_cast<int32_t>(v[MP_TR_MODE]);
            break;
        case MOD_COMP:
            n->param[CMP_THRESH] = static_cast<int32_t>(std::lround(v[MP_CP_THR])); n->param[CMP_RATIO] = static_cast<int32_t>(std::lround(v[MP_CP_RATIO] * 10.0));
            n->param[CMP_ATTACK] = 5; n->param[CMP_RELEASE] = static_cast<int32_t>(std::lround(v[MP_CP_REL]));
            n->param[CMP_MAKEUP] = static_cast<int32_t>(std::lround(v[MP_CP_GAIN]));
            break;
        case MOD_EQ:
            n->param[EQ_LOW] = static_cast<int32_t>(std::lround(v[MP_EQ_LOW] * 10.0)); n->param[EQ_MID] = static_cast<int32_t>(std::lround(v[MP_EQ_MID] * 10.0));
            n->param[EQ_MIDF] = hz_pitch(v[MP_EQ_MIDF]); n->param[EQ_HIGH] = static_cast<int32_t>(std::lround(v[MP_EQ_HIGH] * 10.0));
            break;
        case MOD_RING:
            n->param[SFT_MODE] = static_cast<int32_t>(v[MP_RG_MODE]); n->param[SFT_FREQ] = fx_rate(v[MP_RG_FREQ]); n->param[SFT_MIX] = q(v[MP_RG_MIX]);
            break;
        case MOD_DELAY: case MOD_DELAY2:   // (DELAY2: GrvEP-fusion, the same parameters)
            n->param[DLY_TIME] = static_cast<int32_t>(std::lround(v[MP_DL_TIME])) * 16;
            n->param[DLY_FEEDBACK] = static_cast<int32_t>(std::lround(std::fmax(0.0, std::fmin(1.5, (double)v[MP_DL_FB])) * 32767.0));   // GrvEP-fusion: up to 1.5 (was 31000; q() stops at 1.0)
            n->param[DLY_MIX] = q(v[MP_DL_MIX]);
            n->param[DLY_PINGPONG] = static_cast<int32_t>(v[MP_DL_PONG]);
            n->param[DLY_TIME_MOD] = static_cast<int32_t>(std::lround(std::fmin(200.0, (double)v[MP_DL_TIME]))) * 16;   // GrvEP-fusion: a Time cable's full scale (2026-12-15)
            n->param[DLY_SYNC] = rack_delay_sync_units(static_cast<int>(std::lround(v[MP_DL_SYNC])));   // GrvEP-fusion (2026-12-23): on the tempo
            n->param[DLY_DRY_KEEP] = 1;   // GrvEP-fusion: the dry always heard, Mix = the echoes' level (the owner, 2026-12-14)
            break;
        case MOD_REVERB:
            n->param[RVB_MIX] = q(v[MP_RV_MIX]);
            n->param[RVB_DECAY] = static_cast<int32_t>(std::lround(std::fmax(0.0, std::fmin(1.2, (double)v[MP_RV_DEC])) * 32767.0));   // GrvEP-fusion: up to 1.2 (was 32400)
            n->param[RVB_SIZE] = q(v[MP_RV_SIZE]);
            n->param[RVB_DAMP] = 130 * kSemi - static_cast<int32_t>(std::lround(v[MP_RV_DAMP] * 75.0 * kSemi));
            n->param[RVB_PREDELAY] = 20;
            n->param[RVB_QUALITY] = v[MP_RV_QUAL] > 0.5f ? 1 : 0;
            n->param[RVB_STEREO] = v[MP_RV_OUT] > 0.5f ? 1 : 0;
            break;
        case MOD_HADAMARD:
            n->param[HDM_MIX] = q(v[MP_HD_MIX]);
            n->param[HDM_DECAY] = static_cast<int32_t>(std::lround(v[MP_HD_DEC] * 1000.0));              // ms of T60
            n->param[HDM_SIZE] = q(v[MP_HD_SIZE]); n->param[HDM_DAMP] = q(v[MP_HD_DAMP]);
            n->param[HDM_DIFF] = q(v[MP_HD_DIFF]); n->param[HDM_MOD] = q(v[MP_HD_MOD]);
            break;
        case MOD_GAIN:
            n->param[GAIN_LEVEL] = q(v[MP_GN_LVL]); n->param[GAIN_TRIM] = static_cast<int32_t>(std::lround(v[MP_GN_GAIN] * 10.0));
            break;
        case MOD_GLITCH:
            n->param[GLT_MODE] = static_cast<int32_t>(v[MP_GL_MODE]);
            n->param[GLT_ACT] = 0;   // GrvEP-fusion: always Auto, Dens its chance a beat (a modulation on Dens adds to it)
            n->param[GLT_AUTO] = 1; n->param[GLT_PROB] = q(v[MP_GL_DENS] < 1.0f ? v[MP_GL_DENS] : 1.0f);   // (an older rack's Act On / Auto: every beat)
            n->param[GLT_DIV] = static_cast<int32_t>(v[MP_GL_DIV]); n->param[GLT_MIX] = q(v[MP_GL_MIX]); n->param[GLT_DECAY] = q(v[MP_GL_FADE]);
            break;
        case MOD_DGLITCH:                                                    // GrvEP-fusion
            n->param[DGL_TYPE] = static_cast<int32_t>(v[MP_GX_TYPE]); n->param[DGL_DENSITY] = q(v[MP_GX_DENS]);
            n->param[DGL_DESTROY] = q(v[MP_GX_DEST]); n->param[DGL_MIX] = q(v[MP_GX_MIX]);
            break;
        case MOD_TAPE:                                                       // GrvEP-fusion (2026-12-19): src/grv_master_fx.h's parameters
            n->param[0] = q(v[MP_TP_WOW]); n->param[1] = q(v[MP_TP_FLUT]); n->param[2] = q(v[MP_TP_AGE]); n->param[3] = q(v[MP_TP_MIX]);
            break;
        case MOD_SLICER:
            n->param[0] = static_cast<int32_t>(v[MP_SL_DIV]); n->param[1] = static_cast<int32_t>(v[MP_SL_PAT]);
            n->param[2] = q(v[MP_SL_DEPTH]); n->param[3] = q(v[MP_SL_LEN]);
            break;
        case MOD_DUCK:
            n->param[0] = static_cast<int32_t>(v[MP_DK_DIV]); n->param[1] = q(v[MP_DK_DEPTH]); n->param[2] = q(v[MP_DK_REL]);
            break;
        case MOD_CRUSH:
            n->param[0] = static_cast<int32_t>(std::lround(v[MP_CR_BITS])); n->param[1] = static_cast<int32_t>(std::lround(v[MP_CR_DOWN]));
            n->param[2] = q(v[MP_CR_MIX]);
            break;
        case MOD_DRIVE:                                                      // GrvEP-fusion (2026-12-23): src/grv_drive.h's parameters
            n->param[0] = static_cast<int32_t>(v[MP_DV_TYPE]); n->param[1] = q(v[MP_DV_DRIVE]);
            n->param[2] = static_cast<int32_t>(std::lround(v[MP_DV_TONE]));
            break;
        case MOD_EROSION:                                                    // GrvEP-fusion
            n->param[ERO_MODE] = static_cast<int32_t>(v[MP_ER_MODE]); n->param[ERO_FREQ] = fx_rate(v[MP_ER_FREQ]);
            n->param[ERO_WIDTH] = q(v[MP_ER_WIDTH]); n->param[ERO_AMOUNT] = q(v[MP_ER_AMT]); n->param[ERO_MIX] = q(v[MP_ER_MIX]);
            break;
        case MOD_ENSEMBLE:
            n->param[ENS_RATE] = static_cast<int32_t>(std::lround(v[MP_ES_RATE] * 100.0));   // hundredths of Hz
            n->param[ENS_DEPTH] = q(v[MP_ES_DEPTH]); n->param[ENS_SHIMMER] = q(v[MP_ES_SHIM]); n->param[ENS_MIX] = q(v[MP_ES_MIX]);
            break;
        case MOD_SPECTRAL: {                                              // mono STFT on (L + R) / 2, each channel keeps its dry
            auto note = [](double hz) { return std::max<int32_t>(0, std::min<int32_t>(135 * kSemi, hz_pitch(hz))); };
            n->param[SPX_MODE] = static_cast<int32_t>(v[MP_SP_MODE]); n->param[SPX_SHIFT] = static_cast<int32_t>(std::lround(v[MP_SP_SHIFT])) * kSemi;
            n->param[SPX_AMOUNT] = q(v[MP_SP_AMT]); n->param[SPX_MIX] = q(v[MP_SP_MIX]); n->param[SPX_FREEZE] = static_cast<int32_t>(v[MP_SP_HOLD]);
            n->param[SPX_LO] = note(v[MP_SP_LO]); n->param[SPX_HI] = note(v[MP_SP_HI]); n->param[SPX_STEREO] = 1;
        } break;
        case MOD_CAB:
            n->param[CNV_IR] = static_cast<int32_t>(v[MP_CB_IR]); n->param[CNV_LENGTH] = static_cast<int32_t>(std::lround(v[MP_CB_LEN]));
            n->param[CNV_MIX] = q(v[MP_CB_MIX]); n->param[CNV_LEVEL] = q(v[MP_CB_LEVEL]);
            break;
        default: break;
    }
}

}  // namespace

// GrvEP-fusion (2026-12-19, the FX library: F3's grid plays the rack's FX modules on GrvEP's master chain): an FX module's stereo engine
// type (-1: none) and its parameters written into `n` (only those the rack sets: the others keep what `n` held).
int rack_fx_node(const rack_slot_t &s, NodeDesc *n) {
    const int t = fx_type(s.type, false);
    if (t >= 0 && n) fx_params(n, s);
    return t;
}

// GrvEP-fusion (2026-12-23, F3's cells are RACK's modules): a mono module's engine type for ONE channel of GrvEP's master chain (two
// instances, L and R) and its parameters: FILTER (Off = an open low-pass), SAT, COMB (the resonator at C4 + Crs: no note there). -1: not one.
int rack_fx_node_mono(const rack_slot_t &s, NodeDesc *n) {
    switch (s.type) {
        case MOD_FILTER: {
            const int type = static_cast<int>(s.v[MP_FL_TYPE]);
            if (n) {
                if (type <= FILT_OFF || type >= FILT_COUNT) filter_params(n, FILT_LP, 20000.0, 0.7);
                else filter_params(n, type, s.v[MP_FL_CUT], s.v[MP_FL_RES]);
            }
            return T_FILTER_G;
        }
        case MOD_SAT:
            if (n) sat_params(n, s);
            return T_SHAPER_G;
        case MOD_COMB:
            if (n) {
                n->param[CMB_TUNE] = 60 * kSemi + static_cast<int32_t>(std::lround(s.v[MP_RS_TUNE] * kSemi));
                n->param[CMB_FEEDBACK] = std::max<int32_t>(-31000, std::min<int32_t>(31000, q(s.v[MP_RS_FB] / 100.0)));
                n->param[CMB_DAMP] = hz_pitch(s.v[MP_RS_DAMP]);
                n->param[CMB_INTERVAL] = static_cast<int32_t>(s.v[MP_RS_INT]);
                n->param[CMB_MIX] = q(s.v[MP_RS_MIX]);
            }
            return T_COMB;
        default:
            return -1;
    }
}

// The Pads section: Pads (buses Dry / A / B / C) -> the chains in the routing's order -> MasterOut. A chain is the rack's shared
// builder without its envelopes: a filter or a saturator is a node per channel, an effect its stereo node.
bool pads_graph_build(const rack_t &fx, const synth_config_t &cfg, const Registry &reg, RackGraph &out) {
    out.g = GraphDesc{};
    out.fm = false;
    out.ms_count = 0;
    out.dx_count = 0;   // GrvEP-fusion (DX modules)
    out.conv_count = 0;
    B b{out.g, reg};
    if (!b.add(RP_PADS, T_PADS)) return false;
    NodeDesc *ma = b.add(RP_MASTER, T_MASTER_OUT);
    if (!ma) return false;
    const bool boost = cfg.volume > 1.0f;                                    // (as the synth's master)
    ma->param[0] = q(boost ? cfg.volume * 0.5f : cfg.volume);
    ma->param[1] = boost ? 1 : 0;
    ma->param[2] = cfg.mono;
    struct Sig { Src L[kMaxFanIn], R[kMaxFanIn]; int n = 0; };              // a stereo signal as cables
    auto add = [](Sig &to, const Sig &from) { for (int k = 0; k < from.n && to.n < kMaxFanIn; k++) { to.L[to.n] = from.L[k]; to.R[to.n] = from.R[k]; to.n++; } };
    auto bus = [](int k) { Sig s; s.L[0] = Src{RP_PADS, 2 * k, kUnity}; s.R[0] = Src{RP_PADS, 2 * k + 1, kUnity}; s.n = 1; return s; };
    auto take = [&](const Src *src, int n, int dst, int port) { for (int k = 0; k < n; k++) b.cable(src[k].node, src[k].port, dst, Dst::In, port, src[k].g); };
    auto chain = [&](int row, Sig in) {                                      // the chain's modules on `in`: what comes out
        for (int i = 0; i < fx.count; i++) {
            const rack_slot_t &s = fx.slot[i];
            if (s.row != row || !in.n) continue;
            const int id = RP_MODULES + 2 * (s.id % 100);
            if (s.type == MOD_FILTER || s.type == MOD_SAT) {
                const bool flt = s.type == MOD_FILTER;
                const int type = flt ? static_cast<int>(s.v[MP_FL_TYPE]) : 0;
                if (flt && type == FILT_OFF) continue;
                const int nt = flt ? T_FILTER_G : T_SHAPER_G;
                NodeDesc *l = b.add(id, nt), *r = b.add(id + 1, nt);
                if (!l || !r) continue;
                for (NodeDesc *n : {l, r}) { if (flt) filter_params(n, type < FILT_COUNT ? type : FILT_LP, s.v[MP_FL_CUT], s.v[MP_FL_RES]); else sat_params(n, s); }
                take(in.L, in.n, id, 0);
                take(in.R, in.n, id + 1, 0);
                in.L[0] = Src{id, 0, kUnity}; in.R[0] = Src{id + 1, 0, kUnity}; in.n = 1;
                continue;
            }
            const int t = fx_type(s.type, false);
            NodeDesc *n = t >= 0 ? b.add(id, t) : nullptr;
            if (!n) continue;
            fx_params(n, s);
            if (s.type == MOD_CAB && out.conv_count < RackGraph::kMaxConv) {
                out.conv_node[out.conv_count] = id; out.conv_ir[out.conv_count] = n->param[CNV_IR]; out.conv_len[out.conv_count] = n->param[CNV_LENGTH];
                out.conv_count++;
            }
            take(in.L, in.n, id, 0);
            take(in.R, in.n, id, 1);
            in.L[0] = Src{id, 0, kUnity}; in.R[0] = Src{id, 1, kUnity}; in.n = 1;
        }
        return in;
    };
    Sig mix = bus(0);                                                        // the output: Dry and what the chains leave
    const Sig a = chain(0, bus(1));
    Sig in_b = bus(2), in_c = bus(3);
    switch (fx.fx_route) {
        default:                                                             // A / B / C: side by side
            add(mix, a); add(mix, chain(1, in_b)); add(mix, chain(2, in_c));
            break;
        case RACK_ROUTE_AB_C:                                                // A into B; C beside them
            add(in_b, a);
            add(mix, chain(1, in_b)); add(mix, chain(2, in_c));
            break;
        case RACK_ROUTE_ABC: {                                               // A into B into C
            add(in_b, a);
            add(in_c, chain(1, in_b));
            add(mix, chain(2, in_c));
        } break;
        case RACK_ROUTE_AC_AB:                                               // A, then C and B side by side
            add(in_b, a); add(in_c, a);
            add(mix, chain(1, in_b)); add(mix, chain(2, in_c));
            break;
    }
    take(mix.L, mix.n, RP_MASTER, 0);
    take(mix.R, mix.n, RP_MASTER, 1);
    return b.ok;
}

bool rack_graph_build(const rack_t &rack, const synth_params_t &params, const Registry &reg, RackGraph &out,
                      const int16_t *slot_of_file, int n_files) {
    out.g = GraphDesc{};
    out.fm = synth_type_is_fm(rack.cfg.type);
    out.ms_count = 0;
    out.dx_count = 0;   // GrvEP-fusion (DX modules)
    out.conv_count = 0;
    out.str = false;
    out.copies = StrCopies{};
    B b{out.g, reg};
    const synth_config_t &cfg = rack.cfg;
    struct BrOut { bool on; int node_l, port_l, node_r, port_r; };  // a rack branch's output into row M's MIX (Para, mono: the same node twice)
    BrOut bout[RACK_BRANCHES] = {};
    Target tgt[RACK_MAX];                                            // where a modulator aimed at slot i lands
    for (auto &t : tgt) t = Target{0, 0, false};
    bool mod_osc[RACK_MAX] = {};                                     // oscillators that modulate a target (and join the chain through a cable's gain)
    bool tgt_global[RACK_MAX] = {};                                  // the slot's node is global (a modulator aimed at it must be global too)
    int gate_of[RACK_MAX] = {};                                      // GateIn output that gates a global envelope aimed at the slot (its branch's PEnv)
    bool have_amp_env = false, have_gate_in = false;                 // shared by the branches: the per-voice amp envelope, the keyboard gate
    auto ensure_gate_in = [&]() { if (!have_gate_in) { b.add(RN_GATE_IN, T_GATE_IN); have_gate_in = true; } };
    auto amp_env_params = [&](NodeDesc *e) {
        e->param[ENV_ATTACK] = ms_i(params.amp_env.attack_ms); e->param[ENV_DECAY] = ms_i(params.amp_env.decay_ms);
        e->param[ENV_SUSTAIN] = q(params.amp_env.sustain); e->param[ENV_RELEASE] = ms_i(params.amp_env.release_ms);
        e->param[ENV_HOLD] = static_cast<int32_t>(params.amp_env.hold_ms);
        e->param[ENV_A_CURVE] = q(params.amp_env.a_curve / 100.0); e->param[ENV_D_CURVE] = q(params.amp_env.d_curve / 100.0); e->param[ENV_R_CURVE] = q(params.amp_env.r_curve / 100.0);
    };
    auto take = [&](const Src *src, int n, int dst, int port) { for (int k = 0; k < n; k++) b.cable(src[k].node, src[k].port, dst, Dst::In, port, src[k].g); };
    // The audio cables beyond the chains (rack_cable_t, wired once every module is built, below): each audio module's output (a node and port
    // per channel; voice or shared; a mono pair, an effect's stereo node), and how many cables its input has already.
    struct Out { bool built = false, shared = false, pair = false, fx = false; int l = 0, pl = 0, r = 0, pr = 0, in = 0; };
    Out outp[RACK_MAX];
    auto cable_in = [&](int i) {                                     // an audio cable comes into slot i (it is built even with no chain into it)
        for (int k = 0; k < rack.n_cables; k++) if (rack.cable[k].kind == CABLE_AUDIO && rack.cable[k].to == rack.slot[i].id) return true;
        return false;
    };
    auto cable_out = [&](int i) {
        for (int k = 0; k < rack.n_cables; k++) if (rack.cable[k].kind == CABLE_AUDIO && rack.cable[k].from == rack.slot[i].id) return true;
        return false;
    };
    auto chain_g = [&](int i) -> q15 { const double v = rack.slot[i].out_lvl; return v >= 1.0 ? kUnity : qd(v); };   // a processor's chain cable
    auto env_replaced = [&](int rack_id) {                           // an ENV module aimed at a filter's cutoff replaces the filter's own envelope
        for (int j = 0; j < rack.count; j++) if (rack.slot[j].type == MOD_ENV && rack.slot[j].tgt_id == rack_id && rack.slot[j].tgt_param == 0) return true;
        return false;
    };
    // One module of a shared part (a branch after its Para point, row M) on the running signal `r`, its envelopes gated by GateIn output
    // `gport`. Filter / saturator: one node (mono) or a pair (stereo, a channel each); an effect: its stereo node (the signal is stereo after it).
    int mode_buses = 0;                                              // GrvEP-fusion: the GrvEP modes' buses already taken in this build (DRUMS / MPC share one)
    auto shared = [&](int i, Run2 &r, int gport) {
        const rack_slot_t &s = rack.slot[i];
        const int id = node_of(s.id);
        if (s.type == MOD_FM1SRC || s.type == MOD_INPUT || rack_is_mode_module(s.type)) {   // GrvEP-fusion: FM1 (the host's block, GrvEP's ExtIn) / the audio input (Input) / a GrvEP mode (ModeIn) added to the running signal
            if (s.cut) return;
            const bool in = s.type == MOD_INPUT, md = rack_is_mode_module(s.type);
            NodeDesc *x = b.add(id, md ? kGrvModeIn : in ? kGrvInput : kGrvExtIn);
            if (!x) return;
            if (md) {                                                // its bus: 0 FM1, 1 DX7, 2 DRUMS (MPC too: the same bus, taken once), 3 SIREN
                const int bus = s.type == MOD_MFM1 ? 0 : s.type == MOD_MDX7 ? 1 : s.type == MOD_MSIREN ? 3 : 2;
                const bool taken = mode_buses & (1 << bus);
                mode_buses |= 1 << bus;
                x->param[0] = static_cast<int32_t>(std::lround(std::fmax(0.0, std::fmin(1.99, (double)s.v[MP_MD_LVL])) * 16384.0));
                x->param[1] = taken ? -1 : bus;
            } else
            x->param[0] = in ? static_cast<int32_t>(std::lround(std::fmax(0.0, std::fmin(1.99, (double)s.v[MP_IN_LVL])) * 16384.0)) : q(s.v[MP_F1_LVL]);
            outp[i] = Out{true, true, false, true, id, 0, id, 1, 0};
            if (r.n == 0) { r.set_stereo(id, 0, id, 1); return; }
            NodeDesc *sum = b.add(id + 1, T_GAIN);                   // the running signal + FM1 in one stereo node (the branch's end takes one)
            if (!sum) return;
            sum->param[GAIN_LEVEL] = kUnity; sum->param[GAIN_TRIM] = 0;
            take(r.L, r.n, id + 1, 0);
            take(r.mono ? r.L : r.R, r.n, id + 1, 1);
            b.cable(id, 0, id + 1, Dst::In, 0);
            b.cable(id, 1, id + 1, Dst::In, 1);
            r.set_stereo(id + 1, 0, id + 1, 1);
            return;
        }
        if (r.n == 0 && !cable_in(i)) return;
        tgt_global[i] = true;
        gate_of[i] = gport;
        if (s.type == MOD_FILTER || s.type == MOD_SAT) {
            const bool flt = s.type == MOD_FILTER;
            const int type = flt ? static_cast<int>(s.v[MP_FL_TYPE]) : 0;
            if (flt && type == FILT_OFF) return;
            const int nt = flt ? T_FILTER_G : T_SHAPER_G;
            NodeDesc *l = b.add(id, nt), *rr = r.mono ? l : b.add(id + 1, nt);
            if (!l || !rr) return;
            for (NodeDesc *n : {l, rr}) {
                if (flt) { filter_params(n, type < FILT_COUNT ? type : FILT_LP, s.v[MP_FL_CUT], s.v[MP_FL_RES]); n->param[FLT_CUT_MOD] = 96 * kSemi; n->param[FLT_FM_Q] = filter_fmq(s); }
                else sat_params(n, s);
            }
            take(r.L, r.n, id, 0);
            if (!r.mono) take(r.R, r.n, id + 1, 0);
            tgt[i] = Target{id, flt ? static_cast<int>(FLT_CUTOFF) : static_cast<int>(SHP_DRIVE), true, r.mono ? 0 : id + 1};
            if (flt && !env_replaced(s.id)) {                        // the filter's own envelope, gated by the keyboard as a whole (GateIn)
                const int env = r.mono ? id + 1 : RN_EXTRA + i;
                NodeDesc *e = b.add(env, T_ENV_G);
                if (e) {
                    filter_env_params(e, s);
                    ensure_gate_in();
                    b.cable(RN_GATE_IN, gport, env, Dst::In, 0);
                    const q15 amt = qd(std::fmax(0.0, s.v[MP_FL_ENVAMT]) / 8.0);
                    b.cable(env, 0, id, Dst::Param, FLT_CUTOFF, amt);
                    if (!r.mono) b.cable(env, 0, id + 1, Dst::Param, FLT_CUTOFF, amt);
                }
            }
            outp[i] = Out{true, true, !r.mono, false, id, 0, r.mono ? id : id + 1, 0, r.n};
            if (r.mono) r.set_mono(id, 0); else r.set_stereo(id, 0, id + 1, 0);
            if (s.cut) r.n = 0; else r.L[0].g = r.R[0].g = chain_g(i);     // its chain cable: cut, or at its level
            return;
        }
        const int t = fx_type(s.type, false);
        if (t < 0) return;
        NodeDesc *n = b.add(id, t);
        if (!n) return;
        fx_params(n, s);
        if (s.type == MOD_CAB && out.conv_count < RackGraph::kMaxConv) {                  // its taps go with set_blob (engine_synth.cpp)
            out.conv_node[out.conv_count] = id; out.conv_ir[out.conv_count] = n->param[CNV_IR]; out.conv_len[out.conv_count] = n->param[CNV_LENGTH];
            out.conv_count++;
        }
        take(r.L, r.n, id, 0);
        take(r.R, r.n, id, 1);
        tgt[i] = Target{id, 0, true};                                    // (its Mix: depth_target; one stereo node)
        outp[i] = Out{true, true, false, true, id, 0, id, 1, r.n};
        r.set_stereo(id, 0, id, 1);
        if (s.cut) r.n = 0; else r.L[0].g = r.R[0].g = chain_g(i);
    };

    /* ---- voice ---- */
    b.add(RN_NOTE, T_NOTE_IN);
    NodeDesc *vo = b.add(RN_VOICE_OUT, T_VOICE_OUT);
    vo->param[VO_LEVEL] = q(0.5);                                    // fixed: the master volume is applied by MasterOut, after the effects

    if (out.fm) {
        out.dx7_node = RN_DX7;
        NodeDesc *d = b.add(RN_DX7, T_DX7);
        d->param[DX7_GAIN] = static_cast<int32_t>(std::lround(fm_patch_gain[cfg.fm_patch & 127] * 8192.0));
        out.fm_patch = dx7_convert(cfg.fm);
        vo->param[VO_TAIL_MS] = static_cast<int32_t>(out.fm_patch.release_ms + 500);
        b.cable(RN_NOTE, 0, RN_DX7, Dst::In, 0);
        b.cable(RN_NOTE, 1, RN_DX7, Dst::In, 1);
        b.cable(RN_DX7, 0, RN_VOICE_OUT, Dst::In, 0);
    } else if (synth_type_is_strings(cfg.type)) {
        // ---- Strings (ADR-037): one module per voice; its envelope is the AMP ENV page (linear: the curves are not used)
        const str_params_t &sp = params.str;
        NodeDesc *s = b.add(RN_STR, T_STRINGS);
        if (s) {
            s->param[STR_WAVE] = sp.wave;
            s->param[STR_OSC] = sp.osc;
            s->param[STR_DETUNE] = static_cast<int32_t>(std::lround(sp.detune * kSemi / 100.0));
            s->param[STR_MIX] = q(sp.mix);
            s->param[STR_PW] = std::max<int32_t>(1638, std::min<int32_t>(31130, q(sp.pw)));
            s->param[STR_ATTACK] = ms_i(params.amp_env.attack_ms);
            s->param[STR_DECAY] = ms_i(params.amp_env.decay_ms);
            s->param[STR_SUSTAIN] = q(params.amp_env.sustain);
            s->param[STR_RELEASE] = ms_i(params.amp_env.release_ms);
            s->param[STR_LP_ON] = sp.lp_on;
            s->param[STR_LP_CUT] = std::max<int32_t>(24 * kSemi, std::min<int32_t>(135 * kSemi, hz_pitch(sp.lp_cut)));
            s->param[STR_LP_ENV] = static_cast<int32_t>(std::lround(sp.lp_env * 12.0 * kSemi));
            s->param[STR_LP_KEY] = q(sp.lp_key);
            s->param[STR_LEVEL] = q(sp.level);
            out.str = true;                                          // MULTI: the voices a key plays and each copy's offsets
            out.copies.n = static_cast<uint8_t>(std::max(1, std::min(kMaxCopies, static_cast<int>(std::lround(sp.voices)))));
            for (int k = 0; k < 3; k++) {
                out.copies.pitch[k + 1] = static_cast<int16_t>(std::lround(sp.cp_pit[k]) * kSemi);
                out.copies.detune[k + 1] = static_cast<int16_t>(std::lround(sp.cp_det[k] * kSemi / 100.0));
                out.copies.lp[k + 1] = static_cast<int16_t>(std::lround(sp.cp_lp[k] * 12.0 * kSemi));
            }
            b.cable(RN_NOTE, 0, RN_STR, Dst::In, 0);
            b.cable(RN_NOTE, 1, RN_STR, Dst::In, 1);
            b.cable(RN_STR, 0, RN_VOICE_OUT, Dst::In, 0);
            vo->param[VO_TAIL_MS] = ms_i(params.amp_env.release_ms) + 400;
        }
    } else {
        // ---- the branches (ADR-041): each its own chain, its own Para split and amp, on its own voice bus (VoiceOut input 1 / 2,
        //      BusIn bus 0 / 1). Their outputs meet in row M's MIX (below). A branch without a source is not built.
        auto voice_amp_env = [&]() -> bool {                         // the AMP ENV page per voice: one node for both branches (same settings, same gate)
            if (have_amp_env) return true;
            NodeDesc *ae = b.add(RN_AMP_ENV, T_ENV);
            if (!ae) return false;
            amp_env_params(ae);
            b.cable(RN_NOTE, 1, RN_AMP_ENV, Dst::In, 0);
            return have_amp_env = true;
        };
        static const int kAmpVca[2] = {RN_AMP_VCA, RN_AMP_VCA2}, kParaGate[2] = {RN_PARA_GATE, RN_PARA_GATE2}, kBus[2] = {RN_BUS, RN_BUS2},
                         kParaAmpEnv[2] = {RN_PARA_AMP_ENV, RN_PARA_AMP_ENV2}, kParaAmpVca[2] = {RN_PARA_AMP_VCA, RN_PARA_AMP_VCA2},
                         kParaAmpVcaR[2] = {RN_PARA_AMP_VCA_R, RN_PARA_AMP_VCA2_R};
        for (int br = 0; br < RACK_BRANCHES; br++) {
            int n_sources = 0;
            bool own_env = true;                                     // GrvEP-fusion: only DX / ST sources: no AMP ENV after them
            int own_tail = 0;                                        //   (the voice's tail: their release)
            bool fed = false;                                        // (a branch fed only by cables from the other one is built too)
            for (int i = 0; i < rack.count; i++) {
                if (rack.slot[i].row != br) continue;
                // GrvEP-fusion: an OSC on Mul after a source multiplies the sum (it adds no level of its own)
                if ((rack.slot[i].type == MOD_OSC && !(n_sources && rack.slot[i].v[MP_OC_COMB] > 0.5f)) || rack.slot[i].type == MOD_SAMPLER) { n_sources++; own_env = false; }
                else if (rack.slot[i].type == MOD_DX7 || rack.slot[i].type == MOD_STRSRC) n_sources++;   // GrvEP-fusion: their own envelopes
                else if (rack.slot[i].type == MOD_FM1SRC || rack.slot[i].type == MOD_INPUT || rack_is_mode_module(rack.slot[i].type)) fed = true;   // GrvEP-fusion: FM1 / IN / a mode alone builds the branch (its shared part)
                else if (rack_slot_is_audio(&rack, i) && cable_in(i)) fed = true;
            }
            if (n_sources == 0) own_env = false;
            // GrvEP-fusion (2026-12-12): a row of processors without a source plays too: GrvEP's exciter (src/grv_exciter.h, a burst of
            // noise at each key, then a steady noise while it is held) at its head; its filter follows the key (a pinged / self-resonant filter plays notes)
            bool excite = false;
            if (n_sources == 0 && !fed)
                for (int i = 0; i < rack.count && !excite; i++)
                    if (rack.slot[i].row == br && rack_slot_is_audio(&rack, i)) excite = true;
            if (n_sources == 0 && !fed && !excite) continue;
            const double lvl_scale = n_sources > 1 ? 1.0 / std::sqrt(static_cast<double>(n_sources)) : 1.0;
            // The per-voice running signal: the sum of these nodes' output 0, each through a cable of the given depth (none yet = empty). The
            // next module gets one cable per entry; the plan sums them in one MIX step (one pass, one saturation) instead of mixer nodes.
            struct RunSrc { int node; q15 depth; };
            RunSrc run[kMaxFanIn]; int n_run = 0;
            auto feed = [&](int dst, int port) { for (int k = 0; k < n_run; k++) b.cable(run[k].node, 0, dst, Dst::In, port, run[k].depth); };
            auto set_run = [&](int node) { run[0] = RunSrc{node, kUnity}; n_run = 1; };
            auto feed_into = [&](int i, int node) { outp[i] = Out{true, false, false, false, node, 0, node, 0, n_run}; feed(node, 0); };
            auto run_out = [&](int i, int node) {                    // a processor's chain cable: cut (nothing goes on down the row), or at its level
                if (rack.slot[i].cut) { n_run = 0; return; }
                run[0] = RunSrc{node, chain_g(i)}; n_run = 1;
            };
            auto add_source = [&](int node, q15 depth, int spare) -> bool {
                if (n_run == kMaxFanIn) {                            // more sources than cables into one input: fold the sum so far into a pass-through mixer
                    NodeDesc *m = b.add(spare, T_MIX4_V);
                    if (!m) return false;
                    m->param[0] = kUnity; m->param[1] = 0; m->param[2] = 0; m->param[3] = 0;
                    feed(spare, 0);
                    set_run(spare);
                }
                run[n_run++] = RunSrc{node, depth};
                return true;
            };
            // Para (ADR-036 stage 2, ADR-041): everything before the branch's shared start runs per voice; that module and what follows run
            // once, on the sum of the branch's voices (the shared builder, as row M). The rack rules keep the sources and the resonator before it.
            const int split_at = rack_shared_start(&rack, br);
            const bool para = split_at != RACK_NONE;
            const int penv = para ? rack.slot[split_at].penv : static_cast<int>(PARA_ENV_LEGATO);
            const int gate_port = penv == PARA_ENV_LEGATO ? 0 : 1;  // GateIn output that gates the shared envelopes (legato / every key)
            bool global = false;                                     // past the split
            Run2 sh;                                                 // the shared part's running signal (mono until a stereo effect)
            auto to_voice_out = [&](int node) {                      // the end of the branch's voice part: into its voice bus
                b.cable(node, 0, RN_VOICE_OUT, Dst::In, br);
                if (br == 1) vo->param[VO_IN2] = 1;
                vo->param[VO_TAIL_MS] = ms_i(params.amp_env.release_ms) + 400;
            };
            auto bus_in = [&]() {                                    // the sum of the branch's voices
                NodeDesc *bus = b.add(kBus[br], T_BUS_IN);
                if (bus) bus->param[BUS_SEL] = br;
            };
            // The end of the voice part: each voice is gated (or gets its own amp envelope), the voices are summed, the shared chain starts.
            auto split = [&]() {
                int tail = 0;
                if (penv == PARA_ENV_VOICE) {
                    NodeDesc *av = b.add(kAmpVca[br], T_VCA_V);
                    if (!voice_amp_env() || !av) return;
                    av->param[VCA_LEVEL] = 0;
                    feed(kAmpVca[br], 0);
                    b.cable(RN_AMP_ENV, 0, kAmpVca[br], Dst::Param, VCA_LEVEL);
                    tail = kAmpVca[br];
                } else {
                    if (!b.add(kParaGate[br], T_PARA_GATE)) return;
                    feed(kParaGate[br], 0);
                    tail = kParaGate[br];
                }
                to_voice_out(tail);                                  // the last chord sounds through the shared release
                bus_in();
                ensure_gate_in();
                sh.set_mono(kBus[br], 0);                            // its output 0 (left; the voices are centred, left = right)
                global = true;
            };

            if (excite) {                                            // GrvEP-fusion: the exciter as the row's source
                constexpr int kGrvExciter = 122;                     // (grv::T_GRV_EXCITER, registered by audio_engine.cpp)
                const int xid = br ? RN_EXCITE2 : RN_EXCITE;
                if (!b.add(xid, kGrvExciter)) continue;              // (its default params: a 12 ms burst, then noise at an OSC's level)
                b.cable(RN_NOTE, 1, xid, Dst::In, 0);
                set_run(xid);
            }
            int restore = -1;                                        // a loose module (outside the chain): the running signal put back after it
            int sync_master = -1;                                    // GrvEP-fusion: the row's first OSC (a Sync On OSC after it follows its periods)
            bool row_sync = false;                                   // (a Sync On classic OSC after it: the first runs at full level, Lvl after it)
            {
                int first = -1;
                for (int j = 0; j < rack.count; j++) {
                    const rack_slot_t &sj = rack.slot[j];
                    if (sj.row != br || sj.type != MOD_OSC) continue;
                    if (first < 0) { first = j; continue; }
                    if (sj.v[MP_OC_SYNC] > 0.5f && rack_wave_id(static_cast<int>(sj.v[MP_OC_WAVE])) < OC_FIRST_ENGINE) row_sync = true;
                }
            }
            for (int i = 0; i < rack.count; i++) {
                if (restore >= 0) { n_run = restore; restore = -1; }
                if (!rack_slot_is_audio(&rack, i)) continue;
                const rack_slot_t &s = rack.slot[i];
                if (s.row != br) continue;
                if (para && !global && i >= split_at && !s.loose) split();
                if (global && s.loose) {                             // past the split, loose: on what its cables bring alone
                    Run2 alone; alone.mono = sh.mono;
                    if (s.type != MOD_COMB && cable_in(i)) shared(i, alone, gate_port);
                    continue;
                }
                if (global) { if (s.type != MOD_COMB) shared(i, sh, gate_port); continue; }   // (the rules keep the resonator per voice)
                if (s.loose) { restore = n_run; n_run = 0; }        // (it neither takes the running signal nor gives it on)
                const int id = node_of(s.id), aux = id + 1;
                if (s.type == MOD_OSC) {
                    const int wave = rack_wave_id(static_cast<int>(s.v[MP_OC_WAVE]));      // the generator's number
                    const bool mi = wave >= OC_FIRST_MI, eng = !mi && wave >= OC_FIRST_ENGINE;
                    NodeDesc *o = b.add(id, mi ? T_MIOSC : (eng ? T_OSCX : T_OSC));
                    if (!o) break;
                    const int32_t tune = 60 * kSemi + static_cast<int32_t>(std::lround((s.v[MP_OC_COARSE] + s.v[MP_OC_FINE] / 100.0) * kSemi));
                    int lvl_idx;
                    if (mi) {
                        o->param[MI_MODEL] = wave - OC_FIRST_MI;
                        o->param[MI_PITCH] = tune;
                        o->param[MI_TIMBRE] = q(s.v[MP_OC_PW]);
                        o->param[MI_MORPH_P] = q(s.v[MP_OC_MORPH]);
                        o->param[MI_HARM] = q(s.v[MP_OC_HARM]);
                        o->param[MI_PITCH_MOD] = 96 * kSemi;
                        lvl_idx = MI_LEVEL;
                        b.cable(RN_NOTE, 1, id, Dst::In, 1);                 // the gate strikes the percussive models
                    } else if (eng) {
                        o->param[OSCX_ENGINE] = wave - OC_FIRST_ENGINE;
                        o->param[OSCX_PITCH] = tune;
                        o->param[OSCX_TIMBRE] = q(s.v[MP_OC_PW]);
                        o->param[OSCX_MORPH] = q(s.v[MP_OC_MORPH]);
                        o->param[OSCX_PITCH_MOD] = 96 * kSemi;
                        o->param[OSCX_QUAL] = static_cast<int32_t>(s.v[MP_OC_QUAL]);
                        lvl_idx = OSCX_LEVEL;
                        b.cable(RN_NOTE, 1, id, Dst::In, 1);                 // the gate strikes the string / modes
                    } else {
                        o->param[OSC_WAVE] = osc_wave(wave);
                        o->param[OSC_PITCH] = tune;
                        o->param[OSC_PW] = q(s.v[MP_OC_PW]);
                        o->param[OSC_PITCH_MOD] = 96 * kSemi;                // cable depth = semitones / 96
                        o->param[OSC_QUAL] = static_cast<int32_t>(s.v[MP_OC_QUAL]);
                        lvl_idx = OSC_LEVEL;
                    }
                    b.cable(RN_NOTE, 0, id, Dst::In, 0);
                    // GrvEP-fusion (2026-12-25, the owner: "un paramètre hard sync affin de forcer l'alignement de phase aux autres OSC"): a
                    // classic wave with Sync On restarts its phase at each period of the row's first OSC (engine Osc's in 1)
                    if (sync_master < 0) sync_master = id;
                    else if (!mi && !eng && s.v[MP_OC_SYNC] > 0.5f) b.cable(sync_master, 0, id, Dst::In, 1);
                    tgt[i] = Target{id, mi ? static_cast<int>(MI_PITCH) : (eng ? static_cast<int>(OSCX_PITCH) : static_cast<int>(OSC_PITCH)), true};
                    const bool modulating = rack_mod_targets(&rack, i) > 0;
                    outp[i] = Out{true, false, false, false, id, 0, id, 0, 0};
                    if (!modulating && !cable_out(i) && !s.cut && n_run > 0 && s.v[MP_OC_COMB] > 0.5f) {
                        // GrvEP-fusion: Mul: the running signal (the sources before it) times this oscillator, at its level (a ring
                        // modulator; the product goes on down the row as one source)
                        o->param[lvl_idx] = q(s.v[MP_OC_MUTE] > 0.5f ? 0.0 : s.v[MP_OC_LEVEL]);
                        if (!b.add(aux, T_MULT_V)) break;
                        feed(aux, 0);
                        b.cable(id, 0, aux, Dst::In, 1);
                        set_run(aux);
                    } else if (!modulating && !cable_out(i) && !s.cut && row_sync && id == sync_master) {
                        // GrvEP-fusion: the row's master of a hard sync: its periods must reach the others at any Lvl (0 included)
                        o->param[lvl_idx] = kUnity;
                        if (!add_source(id, qd(s.v[MP_OC_LEVEL] * lvl_scale), aux)) break;
                    } else if (!modulating && !cable_out(i) && !s.cut) {
                        o->param[lvl_idx] = q(s.v[MP_OC_LEVEL] * lvl_scale);
                        if (!add_source(id, kUnity, aux)) break;
                    } else {
                        // the oscillator runs at full level so the modulation signal (and its other audio cables) do not depend on Lvl or Mute;
                        // its cable into the chain applies Lvl (and Mute: depth 0). Never exactly unity, so a level change stays a live gain write.
                        o->param[lvl_idx] = kUnity;
                        const q15 g = s.v[MP_OC_MUTE] > 0.5f ? 0 : qd(s.v[MP_OC_LEVEL] * lvl_scale);
                        if (!s.cut && !add_source(id, g, aux)) break;
                        mod_osc[i] = modulating;
                    }
                } else if (s.type == MOD_DX7) {                              // GrvEP-fusion: FM DX7 as a source (its patch by set_blob)
                    if (out.dx_count >= RackGraph::kMaxDx) continue;
                    const int pi = std::max(0, std::min(127, static_cast<int>(std::lround(s.v[MP_DX_PATCH])) - 1));
                    NodeDesc *d = b.add(id, T_DX7);
                    if (!d) break;
                    d->param[DX7_GAIN] = static_cast<int32_t>(std::lround(fm_patch_gain[pi] * 8192.0 * 3.4 * s.v[MP_DX_LVL] * lvl_scale));   // x3.4: the FM type's make-up
                    dx7_patch_t p = dx7_factory[pi];
                    p.algorithm = static_cast<uint8_t>(std::max(1, std::min(32, static_cast<int>(std::lround(s.v[MP_DX_ALGO])))));
                    p.feedback = std::max(0.0f, std::min(1.0f, s.v[MP_DX_FB]));
                    out.dx_node[out.dx_count] = id;
                    out.dx_patch[out.dx_count] = dx7_convert(p);
                    own_tail = std::max<int>(own_tail, static_cast<int>(out.dx_patch[out.dx_count].release_ms) + 500);
                    out.dx_count++;
                    b.cable(RN_NOTE, 0, id, Dst::In, 0);
                    b.cable(RN_NOTE, 1, id, Dst::In, 1);
                    outp[i] = Out{true, false, false, false, id, 0, id, 0, 0};
                    if (!s.cut && !add_source(id, kUnity, aux)) break;
                } else if (s.type == MOD_STRSRC) {                           // GrvEP-fusion: a Strings voice as a source
                    NodeDesc *st = b.add(id, T_STRINGS);
                    if (!st) break;
                    st->param[STR_WAVE] = static_cast<int32_t>(s.v[MP_SS_WAVE]);
                    st->param[STR_OSC] = static_cast<int32_t>(s.v[MP_SS_OSC]);
                    st->param[STR_DETUNE] = static_cast<int32_t>(std::lround(s.v[MP_SS_DET] * kSemi / 100.0));
                    st->param[STR_MIX] = q(s.v[MP_SS_MIX]);
                    st->param[STR_PW] = std::max<int32_t>(1638, std::min<int32_t>(31130, q(s.v[MP_SS_PW])));
                    st->param[STR_ATTACK] = ms_i(s.v[MP_SS_A]); st->param[STR_DECAY] = ms_i(s.v[MP_SS_D]);
                    st->param[STR_SUSTAIN] = q(s.v[MP_SS_S]); st->param[STR_RELEASE] = ms_i(s.v[MP_SS_R]);
                    st->param[STR_LP_ON] = s.v[MP_SS_LP] > 0.5f ? 1 : 0;
                    st->param[STR_LP_CUT] = std::max<int32_t>(24 * kSemi, std::min<int32_t>(135 * kSemi, hz_pitch(s.v[MP_SS_LPCUT])));
                    st->param[STR_LP_ENV] = static_cast<int32_t>(std::lround(s.v[MP_SS_LPENV] * 12.0 * kSemi));
                    st->param[STR_LP_KEY] = q(s.v[MP_SS_LPKEY]);
                    st->param[STR_LEVEL] = q(s.v[MP_SS_LVL] * lvl_scale);
                    own_tail = std::max<int>(own_tail, ms_i(s.v[MP_SS_R]) + 400);
                    b.cable(RN_NOTE, 0, id, Dst::In, 0);
                    b.cable(RN_NOTE, 1, id, Dst::In, 1);
                    NodeDesc *mk = b.add(aux, T_GAIN_V);                    // the STRINGS type's make-up (x3.25, +10.2 dB) after it: its
                    if (!mk) break;                                         // own level is q15 and multiplied without saturation
                    mk->param[GAIN_LEVEL] = kUnity; mk->param[GAIN_TRIM] = 102;
                    b.cable(id, 0, aux, Dst::In, 0);
                    outp[i] = Out{true, false, false, false, aux, 0, aux, 0, 0};
                    if (!s.cut && !add_source(aux, kUnity, RN_EXTRA + i)) break;   // (aux is its gain)
                } else if (s.type == MOD_SAMPLER) {
                    // a sample player: a source like an oscillator. No file (or a file the bank could not take) = not in the chain.
                    const int f = static_cast<int>(s.v[MP_SM_FILE]) - 1;
                    if (f < 0 || f >= n_files || !slot_of_file || slot_of_file[f] < 0) continue;
                    NodeDesc *sp = b.add(id, T_SAMPLER);
                    if (!sp) break;
                    sp->param[SMPR_SAMPLE] = slot_of_file[f];
                    sp->param[SMPR_INSTRUMENT] = -1;
                    sp->param[SMPR_TUNE] = static_cast<int32_t>(std::lround((s.v[MP_SM_COARSE] + s.v[MP_SM_FINE] / 100.0) * kSemi));
                    sp->param[SMPR_ROOT] = -1;
                    sp->param[SMPR_LOOP] = static_cast<int32_t>(s.v[MP_SM_LOOP]) - 1;        // File (-1) / Off / Fwd / Ping
                    sp->param[SMPR_REVERSE] = s.v[MP_SM_REV] > 0.5f ? 1 : 0;
                    sp->param[SMPR_START] = static_cast<int32_t>(std::lround(s.v[MP_SM_START] * 16.0));
                    sp->param[SMPR_SLICE] = static_cast<int32_t>(s.v[MP_SM_SLICE]) - 1;      // 0 = whole sample -> -1
                    sp->param[SMPR_SLICE_MODE] = s.v[MP_SM_SMODE] > 0.5f ? 1 : 0;
                    const bool own = !cable_out(i) && !s.cut;               // (other cables: it plays at full level, its chain cable at Lvl)
                    sp->param[SMPR_GAIN] = own ? q(s.v[MP_SM_LEVEL] * lvl_scale) : kUnity;
                    sp->param[SMPR_INTERP] = 1;
                    sp->param[SMPR_TRACK] = s.v[MP_SM_TRACK] > 0.5f ? 0 : 1;
                    b.cable(RN_NOTE, 0, id, Dst::In, 0);
                    tgt[i] = Target{id, SMPR_TUNE, true};
                    outp[i] = Out{true, false, false, false, id, 0, id, 0, 0};
                    if (!s.cut && !add_source(id, own ? kUnity : qd(s.v[MP_SM_LEVEL] * lvl_scale), aux)) break;
                } else if (s.type == MOD_FILTER) {
                    const int type = static_cast<int>(s.v[MP_FL_TYPE]);
                    if ((n_run == 0 && !cable_in(i)) || type == FILT_OFF) continue;   // a filter with nothing into it (or switched off) does nothing
                    NodeDesc *f = b.add(id, T_FILTER_V);
                    if (!f) break;
                    filter_params(f, type < FILT_COUNT ? type : FILT_LP, s.v[MP_FL_CUT], s.v[MP_FL_RES]);
                    f->param[FLT_CUT_MOD] = 96 * kSemi;                   // full-scale modulation = 8 octaves
                    f->param[FLT_FM_Q] = filter_fmq(s);
                    feed_into(i, id);
                    tgt[i] = Target{id, FLT_CUTOFF, true};
                    if (excite) b.cable(RN_NOTE, 0, id, Dst::Param, FLT_CUTOFF, qd(72.0 / 96.0));   // GrvEP-fusion: the key (CV 1.0 = 72 semitones, the cutoff's mod 96)
                    // The filter's own envelope (an ENV module aimed at the cutoff replaces it). Always present (amount 0 = a cable with gain 0):
                    // creating it only above 0 made the amount knob change the graph's shape at 0.00, a full rebuild (a stall of 100+ ms).
                    if (!env_replaced(s.id)) {
                        NodeDesc *e = b.add(aux, T_ENV);
                        if (!e) break;
                        filter_env_params(e, s);
                        b.cable(RN_NOTE, 1, aux, Dst::In, 0);
                        b.cable(aux, 0, id, Dst::Param, FLT_CUTOFF, qd(std::fmax(0.0, s.v[MP_FL_ENVAMT]) / 8.0));
                    }
                    run_out(i, id);
                } else if (s.type == MOD_COMB) {
                    if (n_run == 0 && !cable_in(i)) continue;                // nothing into it
                    NodeDesc *c = b.add(id, T_COMB);
                    if (!c) break;
                    c->param[CMB_TUNE] = 60 * kSemi + static_cast<int32_t>(std::lround(s.v[MP_RS_TUNE] * kSemi));
                    c->param[CMB_FEEDBACK] = std::max<int32_t>(-31000, std::min<int32_t>(31000, q(s.v[MP_RS_FB] / 100.0)));
                    c->param[CMB_DAMP] = hz_pitch(s.v[MP_RS_DAMP]);
                    c->param[CMB_INTERVAL] = static_cast<int32_t>(s.v[MP_RS_INT]);
                    c->param[CMB_MIX] = q(s.v[MP_RS_MIX]);
                    feed_into(i, id);
                    tgt[i] = Target{id, CMB_MIX, true};
                    b.cable(RN_NOTE, 0, id, Dst::In, 1);                     // the pitch CV: the resonator follows the key
                    run_out(i, id);
                } else if (s.type == MOD_SAT) {
                    if (n_run == 0 && !cable_in(i)) continue;
                    NodeDesc *sh_node = b.add(id, T_SHAPER_V);
                    if (!sh_node) break;
                    sat_params(sh_node, s);
                    feed_into(i, id);
                    tgt[i] = Target{id, SHP_DRIVE, true};
                    run_out(i, id);
                } else if (rack_is_fx(static_cast<module_type_t>(s.type))) {
                    // a cheap effect before the Para point: its per-voice (mono) version (the heavy ones are always the split: never here)
                    const int t = fx_type(s.type, true);
                    if ((n_run == 0 && !cable_in(i)) || t < 0) continue;
                    NodeDesc *n = b.add(id, t);
                    if (!n) break;
                    fx_params(n, s);
                    feed_into(i, id);
                    tgt[i] = Target{id, 0, true};                               // (its Mix: depth_target)
                    run_out(i, id);
                }
            }

            if (restore >= 0) n_run = restore;
            if (para && !global) split();                            // no processor: the whole chain is per voice, only the amp is shared

            // GrvEP-fusion (2026-12-25, the owner: "si on place un module enveloppe, avant ou après les modules en Target none, ça module le
            // volume global des modules comme une enveloppe adsr"): an ENV with no target in the row is the row's amp envelope in place of
            // the AMP ENV page (its A D S R, hold, start, curves; its node, gated by the note), wherever it sits in the row
            int amp_slot = -1;
            for (int i = 0; i < rack.count && amp_slot < 0; i++)
                if (rack.slot[i].row == br && rack.slot[i].type == MOD_ENV && rack_mod_targets(&rack, i) == 0) amp_slot = i;
            auto row_env_params = [&](NodeDesc *e) {
                if (amp_slot < 0) { amp_env_params(e); return; }
                const rack_slot_t &es = rack.slot[amp_slot];
                e->param[ENV_ATTACK] = ms_i(es.v[MP_EN_A]); e->param[ENV_DECAY] = ms_i(es.v[MP_EN_D]);
                e->param[ENV_SUSTAIN] = q(es.v[MP_EN_S]); e->param[ENV_RELEASE] = ms_i(es.v[MP_EN_R]);
                e->param[ENV_HOLD] = static_cast<int32_t>(es.v[MP_EN_HOLD]); e->param[ENV_START] = q(es.v[MP_EN_START]);
                e->param[ENV_A_CURVE] = q(es.v[MP_EN_ACV] / 100.0); e->param[ENV_D_CURVE] = q(es.v[MP_EN_DCV] / 100.0);
                e->param[ENV_R_CURVE] = q(es.v[MP_EN_RCV] / 100.0);
            };
            int row_env = -1;                                        // the per-voice row envelope's node (the ENV module's own id)
            auto row_voice_env = [&]() -> bool {
                if (amp_slot < 0) { if (!voice_amp_env()) return false; row_env = RN_AMP_ENV; return true; }
                const int eid = node_of(rack.slot[amp_slot].id);
                NodeDesc *e = b.add(eid, T_ENV);
                if (!e) return false;
                row_env_params(e);
                b.cable(RN_NOTE, 1, eid, Dst::In, 0);
                row_env = eid;
                const int32_t tail = ms_i(rack.slot[amp_slot].v[MP_EN_R]) + 400;   // (the voice sounds on through its release)
                if (tail > vo->param[VO_TAIL_MS]) vo->param[VO_TAIL_MS] = tail;
                return true;
            };

            // the branch's amplitude (the AMP ENV page) and its output into the MIX: Para = one shared amp envelope (unless every voice has
            // its own) on the shared signal (mono, or a pair after a stereo effect); otherwise a per-voice amp, the branch's bus in stereo
            BrOut &o = bout[br];
            if (para) {
                if (penv == PARA_ENV_VOICE) {
                    o = BrOut{true, sh.L[0].node, sh.L[0].port, sh.R[0].node, sh.R[0].port};   // past the split: one node or a pair
                } else {
                    NodeDesc *ge = b.add(kParaAmpEnv[br], T_ENV_G), *gv = b.add(kParaAmpVca[br], T_VCA_G);
                    NodeDesc *gr = sh.mono ? gv : b.add(kParaAmpVcaR[br], T_VCA_G);
                    if (!ge || !gv || !gr) continue;
                    row_env_params(ge);
                    gv->param[VCA_LEVEL] = 0; gr->param[VCA_LEVEL] = 0;
                    b.cable(RN_GATE_IN, gate_port, kParaAmpEnv[br], Dst::In, 0);
                    take(sh.L, sh.n, kParaAmpVca[br], 0);
                    b.cable(kParaAmpEnv[br], 0, kParaAmpVca[br], Dst::Param, VCA_LEVEL);
                    if (sh.mono) {
                        o = BrOut{true, kParaAmpVca[br], 0, kParaAmpVca[br], 0};
                    } else {
                        take(sh.R, sh.n, kParaAmpVcaR[br], 0);
                        b.cable(kParaAmpEnv[br], 0, kParaAmpVcaR[br], Dst::Param, VCA_LEVEL);
                        o = BrOut{true, kParaAmpVca[br], 0, kParaAmpVcaR[br], 0};
                    }
                }
            } else if (own_env) {                                    // GrvEP-fusion: DX / ST alone: their own envelopes, no AMP ENV
                NodeDesc *av = b.add(kAmpVca[br], T_VCA_V);
                if (!av) continue;
                av->param[VCA_LEVEL] = qd(1.0);
                if (amp_slot >= 0 && row_voice_env()) {              // (a row ENV: on top of their own)
                    av->param[VCA_LEVEL] = 0;
                    b.cable(row_env, 0, kAmpVca[br], Dst::Param, VCA_LEVEL);
                }
                feed(kAmpVca[br], 0);
                to_voice_out(kAmpVca[br]);
                vo->param[VO_TAIL_MS] = std::max(vo->param[VO_TAIL_MS], static_cast<int32_t>(own_tail));
                bus_in();
                o = BrOut{true, kBus[br], 0, kBus[br], 1};
            } else {
                NodeDesc *av = b.add(kAmpVca[br], T_VCA_V);
                if (!row_voice_env() || !av) continue;
                av->param[VCA_LEVEL] = 0;
                feed(kAmpVca[br], 0);
                b.cable(row_env, 0, kAmpVca[br], Dst::Param, VCA_LEVEL);
                to_voice_out(kAmpVca[br]);
                bus_in();
                o = BrOut{true, kBus[br], 0, kBus[br], 1};
            }
        }
    }

    /* ---- row M (ADR-041): the MIX (each branch's output at its level and pan; FM / Strings: their voice bus) -> row M's modules in
     *      slot order (the shared builder: stereo) -> MasterOut. The running signal is a list of cables per channel, so the MIX costs
     *      no node of its own. ---- */
    Run2 m;
    m.mono = false;
    if (synth_type_is_rack(cfg.type)) {
        for (int br = 0; br < RACK_BRANCHES; br++) {
            if (!bout[br].on) continue;
            const double lvl = rack.br_lvl[br], pan = rack.br_pan[br] / 100.0;               // linear pan: the louder side stays at the level
            const double gl = pan > 0 ? 1.0 - pan : 1.0, gr = pan < 0 ? 1.0 + pan : 1.0;
            m.L[m.n] = Src{bout[br].node_l, bout[br].port_l, qd(lvl * gl)};                 // (never exactly unity: a level change stays live)
            m.R[m.n] = Src{bout[br].node_r, bout[br].port_r, qd(lvl * gr)};
            m.n++;
        }
    } else if (b.add(RN_BUS, T_BUS_IN)) {
        m.set_stereo(RN_BUS, 0, RN_BUS, 1);
    }
    NodeDesc *ma = b.add(RN_MASTER, T_MASTER_OUT);
    if (!ma) return false;
    // volume 0..2 = the gain: up to 1 the level itself, above 1 half of it doubled by the boost (min(vol, 1) here made every volume above 1 a gain of 2)
    const bool boost = cfg.volume > 1.0f;
    ma->param[0] = q(boost ? cfg.volume * 0.5f : cfg.volume);
    ma->param[1] = boost ? 1 : 0;
    ma->param[2] = cfg.mono;
    const str_params_t &sp = params.str;
    if (synth_type_is_strings(cfg.type) && sp.ftype != FILT_OFF && sp.ftype < FILT_COUNT) {
        // the Strings type's shared filter, before row M (one per channel; Off = not built, a change of that is a rebuild)
        NodeDesc *fl = b.add(RN_STR_FLT_L, T_FILTER_G), *fr = b.add(RN_STR_FLT_R, T_FILTER_G);
        if (fl && fr) {
            for (NodeDesc *f : {fl, fr}) filter_params(f, sp.ftype, sp.fcut, sp.fres);
            take(m.L, m.n, RN_STR_FLT_L, 0);
            take(m.R, m.n, RN_STR_FLT_R, 0);
            m.set_stereo(RN_STR_FLT_L, 0, RN_STR_FLT_R, 0);
        }
    }
    for (int i = 0; i < rack.count; i++)
        if (rack.slot[i].row == ROW_M && rack_slot_is_audio(&rack, i)) {
            if (rack.slot[i].loose) { Run2 alone; alone.mono = m.mono; if (cable_in(i)) shared(i, alone, 0); }   // (outside the chain)
            else if (m.n || cable_in(i) || rack.slot[i].type == MOD_FM1SRC || rack.slot[i].type == MOD_INPUT || rack_is_mode_module(rack.slot[i].type))
                shared(i, m, 0);                                     // (row M's envelopes: legato) (GrvEP-fusion: FM1 / IN / a GrvEP mode start row M alone)
        }
    take(m.L, m.n, RN_MASTER, 0);
    take(m.R, m.n, RN_MASTER, 1);

    // GrvEP-fusion: a modulator may aim at another one (an LFO's Rate or Depth, an ENV / EG's Depth: depth_target). chain_mod: one that
    // can be aimed at; mod_reaches(a, b): b is among the modulators a aims at, directly or down their own targets.
    auto chain_mod = [&](int i) {
        const int t = rack.slot[i].type;
        return (t == MOD_LFO || t == MOD_RAND || t == MOD_ENV || t == MOD_EG) && rack_slot_is_mod(&rack, i);   // (RAND: GrvEP-fusion)
    };
    auto mod_reaches = [&](int a, int bslot) {
        bool seen[RACK_MAX] = {};
        int stack[RACK_MAX], n = 0;
        stack[n++] = a; seen[a] = true;
        while (n) {
            const int x = stack[--n];
            if (x == bslot) return true;
            auto push = [&](int ti) { if (ti != RACK_NONE && !seen[ti] && chain_mod(ti)) { seen[ti] = true; stack[n++] = ti; } };
            if (rack.slot[x].tgt_id) push(rack_find(&rack, rack.slot[x].tgt_id));
            for (int k = 0; k < rack.n_cables; k++)
                if (rack.cable[k].kind == CABLE_MOD && rack.cable[k].from == rack.slot[x].id) push(rack_find(&rack, rack.cable[k].to));
        }
        return false;
    };
    // ---- a modulator's targets that can be realised: its first (tgt_id, tgt_param, its Dpth) and its cables (each its parameter and depth)
    struct ModT { int ti; DepthTarget dt; double depth; };
    auto mod_targets = [&](int i, ModT *tg) {
        const rack_slot_t &s = rack.slot[i];
        int nt = 0;
        auto want = [&](int ti, int param, double depth) {
            if (nt >= RACK_MOD_MAX || ti == RACK_NONE || ti == i) return;
            if (chain_mod(ti) && mod_reaches(ti, i)) return;                // GrvEP-fusion: a loop of modulators (the plan would refuse it)
            DepthTarget dt;
            if (!depth_target(rack.slot[ti], param, tgt[ti].supported, dt)) return;   // not realised (resonance, mix, a modulator, ...)
            tg[nt++] = ModT{ti, dt, depth};
        };
        const int di = rack_depth_index(static_cast<module_type_t>(s.type));
        if (s.tgt_id) want(rack_find(&rack, s.tgt_id), s.tgt_param, di >= 0 ? s.v[di] : 1.0);
        for (int k = 0; k < rack.n_cables; k++)
            if (rack.cable[k].kind == CABLE_MOD && rack.cable[k].from == s.id) want(rack_find(&rack, rack.cable[k].to), rack.cable[k].param, rack.cable[k].amt);
        return nt;
    };
    // GrvEP-fusion: the modulators aimed at become targets, from the ends of the chains up: one is realised once one of its own targets is
    // (an EG only on a voice target: no global EG), runs once when one of them is shared (its gate: that target's), and a modulated Depth
    // is a VCA after it (depth_mod: its helper node, id + 1, whose level the other modulator moves down from unity).
    bool depth_mod[RACK_MAX] = {};
    if (synth_type_is_rack(cfg.type)) {
        for (bool more = true; more;) {
            more = false;
            for (int i = 0; i < rack.count; i++) {
                if (!chain_mod(i) || tgt[i].supported) continue;
                ModT tg[RACK_MOD_MAX];
                const int nt = mod_targets(i, tg);
                int first_global = -1, voice = 0;
                for (int k = 0; k < nt; k++) {
                    if (!tgt_global[tg[k].ti]) voice++;
                    else if (first_global < 0) first_global = tg[k].ti;
                }
                if (!nt || (rack.slot[i].type == MOD_EG && !voice)) continue;
                tgt[i] = Target{node_of(rack.slot[i].id), LFO_RATE, true};
                tgt_global[i] = rack.slot[i].type != MOD_EG && first_global >= 0;
                if (tgt_global[i]) gate_of[i] = gate_of[first_global];
                more = true;
            }
        }
        for (int i = 0; i < rack.count; i++) {
            if (!rack_slot_is_mod(&rack, i)) continue;
            ModT tg[RACK_MOD_MAX];
            const int nt = mod_targets(i, tg);
            for (int k = 0; k < nt; k++) if (chain_mod(tg[k].ti) && tg[k].dt.dst == VCA_LEVEL) depth_mod[tg[k].ti] = true;
        }
    }

    // ---- the envelope followers (EF): built here, so the audio cables below wire what they listen to like any module's input. One runs once
    //      (global) when a source or a target of it is shared (its voice sources then come summed on a send bus), else per voice. Not built
    //      without a cable in or a target that can be realised (no CPU for a follower that does nothing).
    bool ef_global[RACK_MAX] = {};
    if (synth_type_is_rack(cfg.type))
        for (int i = 0; i < rack.count; i++) {
            const rack_slot_t &s = rack.slot[i];
            if (s.type != MOD_FOLLOW || !cable_in(i)) continue;
            ModT tg[RACK_MOD_MAX];
            const int nt = mod_targets(i, tg);
            if (!nt) continue;
            bool global = false, fed = false;
            for (int k = 0; k < nt; k++) global |= tgt_global[tg[k].ti];
            for (int k = 0; k < rack.n_cables; k++) {
                const int a = rack.cable[k].kind == CABLE_AUDIO && rack.cable[k].to == s.id ? rack_find(&rack, rack.cable[k].from) : RACK_NONE;
                if (a == RACK_NONE || !outp[a].built) continue;
                fed = true;
                global |= outp[a].shared;
            }
            if (!fed) continue;
            const int id = node_of(s.id);
            NodeDesc *f = b.add(id, global ? T_FOLLOW_G : T_FOLLOW_V);
            if (!f) break;
            f->param[FOL_ATTACK] = ms_i(s.v[MP_EF_ATK]);
            f->param[FOL_RELEASE] = ms_i(s.v[MP_EF_REL]);
            f->param[FOL_GAIN] = static_cast<int32_t>(std::lround(s.v[MP_EF_GAIN] * 256.0));
            ef_global[i] = global;
            outp[i] = Out{true, global, false, false, id, 0, id, 0, 0};
        }

    // ---- the audio cables beyond the chains (rack_cable_t): a voice module into a voice module (either branch), a shared one into a shared
    //      one, a voice module into a shared one through the voice's amp (the AMP ENV page) and a send bus (VoiceOut input 3 / 4, BusIn bus
    //      2 / 3: the voices summed; one bus per shared module, two of them); never into a module before it (a loop: the plan would refuse
    //      the whole graph), never more cables into an input than the plan takes.
    int send_to[kSendBuses] = {-1, -1};                              // a voice module into a shared one: the shared module each send bus feeds
    for (int k = 0; k < rack.n_cables; k++) {
        const rack_cable_t &c = rack.cable[k];
        if (c.kind != CABLE_AUDIO) continue;
        const int a = rack_find(&rack, c.from), d = rack_find(&rack, c.to);
        if (a == RACK_NONE || d == RACK_NONE || a == d || !outp[a].built || !outp[d].built) continue;
        if (!outp[a].shared && outp[d].shared) {                     // through the voice's amp into a send bus, summed over the voices
            int bus = -1;
            for (int s2 = 0; s2 < kSendBuses && bus < 0; s2++) if (send_to[s2] == d) bus = s2;
            for (int s2 = 0; s2 < kSendBuses && bus < 0; s2++) if (send_to[s2] < 0) bus = s2;
            if (bus < 0) continue;                                   // (more than the buses: rack_audio_can refuses them)
            const int vca = bus ? RN_SEND_VCA2 : RN_SEND_VCA, sb = bus ? RN_SEND_BUS2 : RN_SEND_BUS;
            if (send_to[bus] < 0) {
                if (outp[d].in >= kMaxFanIn - 1) continue;
                if (!have_amp_env) {                                 // (the AMP ENV page, as the branches' amp)
                    NodeDesc *ae = b.add(RN_AMP_ENV, T_ENV);
                    if (!ae) continue;
                    amp_env_params(ae);
                    b.cable(RN_NOTE, 1, RN_AMP_ENV, Dst::In, 0);
                    have_amp_env = true;
                }
                NodeDesc *v = b.add(vca, T_VCA_V), *bi = b.add(sb, T_BUS_IN);
                if (!v || !bi) continue;
                v->param[VCA_LEVEL] = 0;
                b.cable(RN_AMP_ENV, 0, vca, Dst::Param, VCA_LEVEL);
                b.cable(vca, 0, RN_VOICE_OUT, Dst::In, 2 + bus);
                vo->param[VO_IN3 + bus] = 1;
                vo->param[VO_TAIL_MS] = ms_i(params.amp_env.release_ms) + 400;
                bi->param[BUS_SEL] = 2 + bus;
                Out &t = outp[d];
                if (t.fx) { b.cable(sb, 0, t.l, Dst::In, 0); b.cable(sb, 1, t.l, Dst::In, 1); }
                else if (t.pair) { b.cable(sb, 0, t.l, Dst::In, 0); b.cable(sb, 1, t.r, Dst::In, 0); }
                else b.cable(sb, 0, t.l, Dst::In, 0);                // (the voices are centred: left = right)
                t.in++;
                send_to[bus] = d;
            }
            const bool muted = rack.slot[a].type == MOD_OSC && rack.slot[a].v[MP_OC_MUTE] > 0.5f;
            b.cable(outp[a].l, outp[a].pl, vca, Dst::In, 0, muted ? 0 : c.amt >= 1.0f ? kUnity : qd(c.amt));
            continue;
        }
        if (outp[a].shared != outp[d].shared) continue;
        if (rack_audio_reaches(&rack, d, a)) continue;
        Out &o = outp[a], &t = outp[d];
        if (t.in >= kMaxFanIn - (t.fx || t.pair ? 0 : 1)) continue;
        const bool muted = rack.slot[a].type == MOD_OSC && rack.slot[a].v[MP_OC_MUTE] > 0.5f;
        const q15 g = muted ? 0 : c.amt >= 1.0f ? kUnity : qd(c.amt);
        if (t.fx) { b.cable(o.l, o.pl, t.l, Dst::In, 0, g); b.cable(o.r, o.pr, t.l, Dst::In, 1, g); }
        else if (t.pair) { b.cable(o.l, o.pl, t.l, Dst::In, 0, g); b.cable(o.r, o.pr, t.r, Dst::In, 0, g); }
        else if (o.l != o.r || o.pl != o.pr) { const q15 h = static_cast<q15>(g / 2); b.cable(o.l, o.pl, t.l, Dst::In, 0, h); b.cable(o.r, o.pr, t.l, Dst::In, 0, h); t.in++; }
        else b.cable(o.l, o.pl, t.l, Dst::In, 0, g);
        t.in++;
    }

    if (synth_type_is_rack(cfg.type)) {
        // ---- modulators (of both branches and row M; a target that was not built is not supported), each with all its targets: its first
        //      (tgt_id, tgt_param, its Dpth) and its cables (each its parameter and depth). A target that runs once (shared) makes the
        //      modulator global, if it can be (an LFO, an envelope); a node that runs per voice cannot reach a shared target (skipped);
        //      a target that is a pair (a channel each) gets the cable twice.
        // GrvEP-fusion: two passes, every modulator node (and the VCA of a modulated Depth) before any cable, since a modulator may aim at
        // another one (see depth_mod above).
        bool mbuilt[RACK_MAX] = {}, mvoice[RACK_MAX] = {};
        for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < rack.count; i++) {
            const rack_slot_t &s = rack.slot[i];
            if (!rack_slot_is_mod(&rack, i)) continue;
            if (s.type == MOD_OSC && !mod_osc[i]) continue;          // (its targets are gone)
            if (pass == 1 && !mbuilt[i]) continue;
            ModT tg[RACK_MOD_MAX];
            const int nt = mod_targets(i, tg);
            if (!nt) continue;
            int first_global = -1;                                   // a shared target: the modulator runs once too (its gate: that target's)
            for (int k = 0; k < nt && first_global < 0; k++) if (tgt_global[tg[k].ti]) first_global = tg[k].ti;
            const bool to_global = first_global >= 0;
            const int id = node_of(s.id);
            if (pass == 0) {
            bool per_voice = !to_global;                             // the node runs per voice: no shared target
            if (s.type == MOD_VEL) { mbuilt[i] = true; continue; }   // no node of its own: its cables in pass 1
            bool reach = false;                                      // (a node only when some target can be reached from it)
            for (int k = 0; k < nt; k++) reach |= !tgt_global[tg[k].ti] || (s.type == MOD_LFO || s.type == MOD_RAND || s.type == MOD_ENV || s.type == MOD_FOLLOW);
            if (!reach) continue;
            if (s.type == MOD_LFO) {
                NodeDesc *l = b.add(id, to_global ? T_LFO_G : T_LFO_V);
                if (!l) break;
                l->param[LFO_SHAPE] = lfo_shape(static_cast<int>(s.v[MP_LF_SHAPE]));
                l->param[LFO_RATE] = static_cast<int32_t>(std::lround(12.0 * kSemi * std::log2(s.v[MP_LF_RATE])));
                l->param[LFO_RATE_MOD] = 8 * 12 * kSemi;             // GrvEP-fusion: what a modulator aimed at its Rate spans
            } else if (s.type == MOD_RAND) {                         // GrvEP-fusion: the LFO's S&H, smoothed
                NodeDesc *l = b.add(id, to_global ? T_LFO_G : T_LFO_V);
                if (!l) break;
                l->param[LFO_SHAPE] = LFOS_SH;
                l->param[LFO_RATE] = static_cast<int32_t>(std::lround(12.0 * kSemi * std::log2(s.v[MP_RD_RATE])));
                l->param[LFO_RATE_MOD] = 8 * 12 * kSemi;
                l->param[LFO_SMOOTH] = q(s.v[MP_RD_SMOOTH]);
            } else if (s.type == MOD_OSC) {
                per_voice = true;                                    // the node already exists: it is the chain's oscillator (a voice cannot reach the shared chain)
            } else if (s.type == MOD_ENV) {
                NodeDesc *e = b.add(id, to_global ? T_ENV_G : T_ENV);
                if (!e) break;
                e->param[ENV_ATTACK] = ms_i(s.v[MP_EN_A]); e->param[ENV_DECAY] = ms_i(s.v[MP_EN_D]);
                e->param[ENV_SUSTAIN] = q(s.v[MP_EN_S]); e->param[ENV_RELEASE] = ms_i(s.v[MP_EN_R]);
                e->param[ENV_HOLD] = static_cast<int32_t>(s.v[MP_EN_HOLD]); e->param[ENV_START] = q(s.v[MP_EN_START]);
                e->param[ENV_A_CURVE] = q(s.v[MP_EN_ACV] / 100.0); e->param[ENV_D_CURVE] = q(s.v[MP_EN_DCV] / 100.0); e->param[ENV_R_CURVE] = q(s.v[MP_EN_RCV] / 100.0);
                if (to_global) { ensure_gate_in(); b.cable(RN_GATE_IN, gate_of[first_global], id, Dst::In, 0); } else b.cable(RN_NOTE, 1, id, Dst::In, 0);
            } else if (s.type == MOD_EG) {
                per_voice = true;                                    // (no global EG yet: a shared target is not realised)
                NodeDesc *e = b.add(id, T_EG);
                if (!e) break;
                for (int pt = 0; pt < 4; pt++) {
                    e->param[EG_T1 + 3 * pt] = static_cast<int32_t>(s.v[3 * pt]);
                    e->param[EG_L1 + 3 * pt] = q(s.v[3 * pt + 1] / 100.0);
                    e->param[EG_C1 + 3 * pt] = q(s.v[3 * pt + 2] / 100.0);
                }
                e->param[EG_SUSTAIN] = static_cast<int32_t>(s.v[MP_EG_SUS]); e->param[EG_RELEASE] = ms_i(s.v[MP_EG_REL]);
                e->param[EG_RCURVE] = q(s.v[MP_EG_RCV] / 100.0); e->param[EG_ONESHOT] = s.v[MP_EG_ONE] > 0.5f ? 1 : 0;
                b.cable(RN_NOTE, 1, id, Dst::In, 0);
            } else if (s.type == MOD_FOLLOW) {
                if (!outp[i].built) continue;                        // (built above, with its inputs; nothing into it: no node)
                per_voice = !ef_global[i];
            } else {
                continue;                                            // MS: its lanes, below
            }
            if (depth_mod[i] && chain_mod(i)) {                      // GrvEP-fusion: its Depth is modulated -> a VCA after it
                NodeDesc *v = b.add(id + 1, to_global && s.type != MOD_EG ? T_VCA_G : T_VCA_V);
                if (!v) { depth_mod[i] = false; continue; }
                v->param[VCA_LEVEL] = kUnity;
                b.cable(id, 0, id + 1, Dst::In, 0);
            }
            mbuilt[i] = true;
            mvoice[i] = per_voice;
            continue;
            }
            // pass 1: the cables
            if (s.type == MOD_VEL) {                                 // the note's velocity: no node of its own, a cable from the note per target
                for (int k = 0; k < nt; k++) {                       // (a shared target: from the newest key, GateIn's "vel")
                    if (chain_mod(tg[k].ti) && !mbuilt[tg[k].ti]) continue;
                    const Target &tt = tgt[tg[k].ti];
                    const bool g = tgt_global[tg[k].ti];
                    const q15 dv = qd(tg[k].depth / tg[k].dt.range);
                    if (g) ensure_gate_in();
                    const int from = g ? RN_GATE_IN : RN_NOTE, port = g ? 3 : 2;
                    int dn = tt.node, dn2 = tt.node2;
                    if (chain_mod(tg[k].ti) && tg[k].dt.dst == VCA_LEVEL) { dn = node_of(rack.slot[tg[k].ti].id) + 1; dn2 = 0; }
                    b.cable(from, port, dn, Dst::Param, tg[k].dt.dst, dv);
                    if (dn2) b.cable(from, port, dn2, Dst::Param, tg[k].dt.dst, dv);
                }
                continue;
            }
            const bool per_voice = mvoice[i];
            // A follower's cable is one block late (a delayed cable) where it closes a loop: a target whose audio reaches what the follower
            // listens to (it follows itself: a compressor, an auto-wah on its own filter), or a voice target of a shared follower (which
            // reads the voices' sum). Elsewhere it is direct, so a slow target keeps its once-a-block reading.
            auto ef_late = [&](int ti) {
                if (s.type != MOD_FOLLOW) return false;
                if (ef_global[i] && !tgt_global[ti]) return true;
                for (int k = 0; k < rack.n_cables; k++) {
                    const int a = rack.cable[k].kind == CABLE_AUDIO && rack.cable[k].to == s.id ? rack_find(&rack, rack.cable[k].from) : RACK_NONE;
                    if (a != RACK_NONE && (a == ti || rack_audio_reaches(&rack, ti, a))) return true;
                }
                return false;
            };
            const int src = depth_mod[i] && chain_mod(i) ? id + 1 : id; // GrvEP-fusion: through its Depth's VCA
            for (int k = 0; k < nt; k++) {
                if (per_voice && tgt_global[tg[k].ti]) continue;
                if (chain_mod(tg[k].ti) && !mbuilt[tg[k].ti]) continue;   // GrvEP-fusion: (a modulator whose node is not there)
                const Target &tt = tgt[tg[k].ti];
                int dn = tt.node, dn2 = tt.node2;
                if (chain_mod(tg[k].ti) && tg[k].dt.dst == VCA_LEVEL) { // GrvEP-fusion: a modulator's Depth: its VCA
                    if (!depth_mod[tg[k].ti]) continue;
                    dn = node_of(rack.slot[tg[k].ti].id) + 1; dn2 = 0;
                }
                const q15 d = qd(tg[k].depth / tg[k].dt.range);      // Dpth is in the target's unit
                const bool late = ef_late(tg[k].ti);
                b.cable(src, 0, dn, Dst::Param, tg[k].dt.dst, d, late);
                if (dn2) b.cable(src, 0, dn2, Dst::Param, tg[k].dt.dst, d, late);
            }
        }

        // ---- motion sequencers: one engine node per MS module, one cable per lane that has a realisable target
        for (int i = 0; i < rack.count && out.ms_count < MS_POOL; i++) {
            if (rack.slot[i].type != MOD_MSEQ) continue;
            const ms_pattern_t &pat = *rack_ms_const(&rack, i);
            int wired[MS_LANES] = {};
            bool any = false;
            for (int l = 0; l < MS_LANES; l++) {
                const ms_lane_t &ln = pat.lane[l];
                const int ti = ln.tgt_id ? rack_find(&rack, ln.tgt_id) : RACK_NONE;
                if (ti == RACK_NONE || ti == i || !tgt[ti].supported || !rack_ms_target_ok(static_cast<module_type_t>(rack.slot[ti].type), ln.tgt_param)) continue;
                wired[l] = ti + 1;
                any = true;
            }
            if (!any) continue;
            const int id = node_of(rack.slot[i].id);
            if (!b.add(id, T_MSEQ)) break;
            for (int l = 0; l < MS_LANES; l++) {
                if (!wired[l]) continue;
                const ms_lane_t &ln = pat.lane[l];
                const int ti = wired[l] - 1;
                const rack_slot_t &t = rack.slot[ti];
                DepthTarget dt;
                if (!depth_target(t, ln.tgt_param, true, dt)) continue;
                b.cable(id, l, tgt[ti].node, Dst::Param, dt.dst, qd(ln.depth / dt.range));
                if (tgt[ti].node2) b.cable(id, l, tgt[ti].node2, Dst::Param, dt.dst, qd(ln.depth / dt.range));
            }
            MotionBlob &mb = out.ms_blob[out.ms_count];
            for (int l = 0; l < MS_LANES; l++) {
                for (int k = 0; k < MS_STEPS; k++) mb.val[l][k] = pat.lane[l].val[k];
                mb.active[l] = pat.lane[l].active;
                mb.linear[l] = pat.lane[l].linear;
                mb.bipolar[l] = pat.lane[l].bipolar;
            }
            out.ms_node[out.ms_count++] = id;
        }
    }
    return b.ok;
}

}  // namespace sc

// audio_out_web.c — the audio output of the HWV2 web build (web/grvmini/, 2026-12-08): the engine's HAL (engine/hal/hal_audio_out.h)
// on Emscripten's Wasm Audio Worklet. Not miniaudio's: that one must open its device on the browser's main thread and wait there for
// it (ASYNCIFY), but this build runs setup() on a pthread, as the desktop does. Here audio_out_start() only asks the main thread to
// create the AudioContext (always 44.1 kHz) and the worklet; the worklet's process() pulls 64-frame blocks from the app's render
// function at the engine's rate and resamples them to the context's (linear; ECO's 32 kHz switch is just a new ratio).
// The browsers start the sound only after a gesture: the page calls grvAudioResume() (Module._grvAudioResume) on a touch / key.
// The microphone (2026-12-25, the owner: "pour le site web accessible via téléphone/tablette, on puisse enregistrer et utiliser le
// micro"): the worklet node has one input; the page (web/grvmini/grv_micro.js) connects getUserMedia's stream to it (the node is
// Module.grvAudioNode) and calls grvMicSet(1). Each block's input, resampled to the engine's rate and scaled by the simulated PGA
// (+12 dB, MICRO's default = the phone's own level), goes to audioInputBlock() before the render, as the board's audio task does.
#include <emscripten.h>
#include <emscripten/webaudio.h>
#include <emscripten/threading.h>
#include <stdint.h>
#include <stdbool.h>
#include "engine/hal/hal_audio_out.h"

// What just played (sim_hwv2.cpp's VU meter reads it), as audio_out_miniaudio.c's
#define OUTPUT_RING_LENGTH 2048
int16_t  output_ring[OUTPUT_RING_LENGTH];
uint16_t ring_write_ptr = 0;

#define CTX_RATE 44100
#define SRC_BLOCK 64
static audio_render_fn s_render = 0;
static volatile int s_rate = CTX_RATE;      // the engine's rate (ECO: 32000)
static EMSCRIPTEN_WEBAUDIO_T s_ctx = 0;
static int s_started = 0;
static uint8_t s_stack[256 * 1024] __attribute__((aligned(16)));

// The resampler (the worklet's thread only)
static int16_t s_src[2 * SRC_BLOCK];
static int s_srcN = 0, s_srcPos = 0;
static float s_aL = 0, s_aR = 0, s_bL = 0, s_bR = 0;
static double s_phase = 0;

void audioInputBlock(const int16_t *stereo, int frames);
int simPgaDbGet(void);                    // (src/modes/micro.inc: the codec's PGA as the modes set it)
static volatile int s_micOn = 0;          // the page connected a microphone
EMSCRIPTEN_KEEPALIVE void grvMicSet(int on) { s_micOn = on ? 1 : 0; }
static volatile int s_micPeak = 0;        // the input's peak since the page last asked (Module._grvMicLevel(): the page's meter / diagnostic)
EMSCRIPTEN_KEEPALIVE int grvMicLevel(void) { const int p = s_micPeak; s_micPeak = 0; return p; }
// The input's ring at the context's rate (the worklet's thread only): the input of each quantum is pushed before its output is made,
// a render block takes its 64 frames from it at the engine's rate (linear), so the two stay together.
#define MIC_RING 4096
static float s_micL[MIC_RING], s_micR[MIC_RING];
static uint32_t s_micW = 0;               // frames written
static double s_micRd = 0;                // the read position (frames, context rate)
static int16_t s_micBlk[2 * SRC_BLOCK];
static void micPush(const AudioSampleFrame* in, int n) {
    const int ch = in->numberOfChannels;
    const float* L = in->data;
    const float* R = ch > 1 ? in->data + in->samplesPerChannel : L;
    for (int i = 0; i < n; i++) { s_micL[s_micW % MIC_RING] = L[i]; s_micR[s_micW % MIC_RING] = R[i]; s_micW++; }
}
static void micBlock(void) {
    const double step = (double)CTX_RATE / s_rate;
    if (s_micRd > (double)s_micW || (double)s_micW - s_micRd > MIC_RING / 2) s_micRd = (double)s_micW > 256 ? (double)s_micW - 256 : 0;  // (resync)
    int db = simPgaDbGet() - 12; if (db < -12) db = -12;
    float g = 32767.0f; for (int k = 0; k < db / 3; k++) g *= 1.41254f; for (int k = 0; k < -db / 3; k++) g /= 1.41254f;
    for (int i = 0; i < SRC_BLOCK; i++) {
        uint32_t p = (uint32_t)s_micRd; const float f = (float)(s_micRd - p);
        if (p + 1 >= s_micW) { p = s_micW > 1 ? s_micW - 2 : 0; }
        const float l = s_micL[p % MIC_RING] + (s_micL[(p + 1) % MIC_RING] - s_micL[p % MIC_RING]) * f;
        const float r = s_micR[p % MIC_RING] + (s_micR[(p + 1) % MIC_RING] - s_micR[p % MIC_RING]) * f;
        float vl = l * g, vr = r * g;
        vl = vl > 32767.0f ? 32767.0f : vl < -32768.0f ? -32768.0f : vl;
        vr = vr > 32767.0f ? 32767.0f : vr < -32768.0f ? -32768.0f : vr;
        s_micBlk[2 * i] = (int16_t)vl; s_micBlk[2 * i + 1] = (int16_t)vr;
        { const int m = (int)(vl < 0 ? -vl : vl); if (m > s_micPeak) s_micPeak = m; }
        s_micRd += step;
    }
    audioInputBlock(s_micBlk, SRC_BLOCK);
}

static volatile uint32_t s_blocks = 0;   // blocks rendered (Module._grvAudioBlocks(): the page's diagnostic)
EMSCRIPTEN_KEEPALIVE uint32_t grvAudioBlocks(void) { return s_blocks; }

static void nextFrame(float* l, float* r) {
    if (s_srcPos >= s_srcN) {
        if (s_micOn) micBlock();
        s_render(s_src, SRC_BLOCK);
        s_blocks++;
        for (int i = 0; i < 2 * SRC_BLOCK; i++) {
            output_ring[ring_write_ptr++] = s_src[i];
            if (ring_write_ptr == OUTPUT_RING_LENGTH) ring_write_ptr = 0;
        }
        s_srcN = SRC_BLOCK; s_srcPos = 0;
    }
    *l = s_src[2 * s_srcPos] * (1.0f / 32768.0f);
    *r = s_src[2 * s_srcPos + 1] * (1.0f / 32768.0f);
    s_srcPos++;
}

static bool process(int numInputs, const AudioSampleFrame* in, int numOutputs, AudioSampleFrame* out, int numParams,
                    const AudioParamFrame* params, void* user) {
    (void)numParams; (void)params; (void)user;
    if (numOutputs < 1 || !s_render) return true;
    const int n = out[0].samplesPerChannel, ch = out[0].numberOfChannels;
    if (s_micOn && numInputs > 0 && in[0].numberOfChannels > 0) micPush(&in[0], n);
    float* L = out[0].data;
    float* R = ch > 1 ? out[0].data + n : 0;
    const double step = (double)s_rate / CTX_RATE;
    for (int i = 0; i < n; i++) {
        if (step == 1.0) { nextFrame(&s_aL, &s_aR); L[i] = s_aL; if (R) R[i] = s_aR; continue; }
        L[i] = s_aL + (s_bL - s_aL) * (float)s_phase;
        if (R) R[i] = s_aR + (s_bR - s_aR) * (float)s_phase;
        s_phase += step;
        while (s_phase >= 1.0) { s_phase -= 1.0; s_aL = s_bL; s_aR = s_bR; nextFrame(&s_bL, &s_bR); }
    }
    return true;
}

static void nodeCreated(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user) {
    (void)user;
    if (!ok) { emscripten_err("audio: the worklet processor was refused (silent)"); return; }
    int outCh[1] = {2};
    EmscriptenAudioWorkletNodeCreateOptions o = {.numberOfInputs = 1, .numberOfOutputs = 1, .outputChannelCounts = outCh};
    EMSCRIPTEN_WEBAUDIO_T node = emscripten_create_wasm_audio_worklet_node(ctx, "grvmini", &o, process, 0);
    emscripten_audio_node_connect(node, ctx, 0, 0);
    // the page's microphone connects to this node (web/grvmini/grv_micro.js)
    EM_ASM({ Module.grvAudioNode = emscriptenGetAudioObject($0); Module.grvAudioCtx = emscriptenGetAudioObject($1); }, node, ctx);
    emscripten_out("audio: web audio worklet running (touch / press a key to hear it)");
}

static void threadStarted(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user) {
    (void)user;
    if (!ok) { emscripten_err("audio: no audio worklet in this browser (silent)"); return; }
    WebAudioWorkletProcessorCreateOptions o = {.name = "grvmini"};
    emscripten_create_wasm_audio_worklet_processor_async(ctx, &o, nodeCreated, 0);
}

static void startOnMain(void) {
    EmscriptenWebAudioCreateAttributes a = {.latencyHint = "interactive", .sampleRate = CTX_RATE};
    s_ctx = emscripten_create_audio_context(&a);
    emscripten_start_wasm_audio_worklet_thread_async(s_ctx, s_stack, sizeof s_stack, threadStarted, 0);
}

EMSCRIPTEN_KEEPALIVE void grvAudioResume(void) {
    if (s_ctx && emscripten_audio_context_state(s_ctx) != AUDIO_CONTEXT_STATE_RUNNING) emscripten_resume_audio_context_sync(s_ctx);
}

bool audio_out_start(audio_render_fn render, int sample_rate) {
    if (!render || sample_rate <= 0 || s_started) return false;
    s_render = render;
    s_rate = sample_rate;
    s_started = 1;
    emscripten_async_run_in_main_runtime_thread(EM_FUNC_SIG_V, startOnMain);
    return true;
}

void audio_out_stop(void) { s_render = 0; }

// GrvEP-fusion: ECO's rate changed at run time: only the resampler's ratio changes (the context stays at 44.1 kHz)
void audio_out_set_rate(int sample_rate) { if (sample_rate > 0) s_rate = sample_rate; }

void audio_out_set_report(audio_report_fn report) { (void)report; }

// audio_out_web.c — the audio output of the HWV2 web build (web/grvmini/, 2026-12-08): the engine's HAL (engine/hal/hal_audio_out.h)
// on Emscripten's Wasm Audio Worklet. Not miniaudio's: that one must open its device on the browser's main thread and wait there for
// it (ASYNCIFY), but this build runs setup() on a pthread, as the desktop does. Here audio_out_start() only asks the main thread to
// create the AudioContext (always 44.1 kHz) and the worklet; the worklet's process() pulls 64-frame blocks from the app's render
// function at the engine's rate and resamples them to the context's (linear; ECO's 32 kHz switch is just a new ratio).
// The browsers start the sound only after a gesture: the page calls grvAudioResume() (Module._grvAudioResume) on a touch / key.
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

static volatile uint32_t s_blocks = 0;   // blocks rendered (Module._grvAudioBlocks(): the page's diagnostic)
EMSCRIPTEN_KEEPALIVE uint32_t grvAudioBlocks(void) { return s_blocks; }

static void nextFrame(float* l, float* r) {
    if (s_srcPos >= s_srcN) {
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
    (void)numInputs; (void)in; (void)numParams; (void)params; (void)user;
    if (numOutputs < 1 || !s_render) return true;
    const int n = out[0].samplesPerChannel, ch = out[0].numberOfChannels;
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
    EmscriptenAudioWorkletNodeCreateOptions o = {.numberOfInputs = 0, .numberOfOutputs = 1, .outputChannelCounts = outCh};
    EMSCRIPTEN_WEBAUDIO_T node = emscripten_create_wasm_audio_worklet_node(ctx, "grvmini", &o, process, 0);
    emscripten_audio_node_connect(node, ctx, 0, 0);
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

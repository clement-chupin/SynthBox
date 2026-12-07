// The audio output of every non-ESP32 target — desktop simulator (Linux/Windows), Android,
// Web — implementing the engine's own HAL (engine/hal/hal_audio_out.h): miniaudio pulls
// stereo 16-bit blocks from the app's render function on its audio thread (on the Web,
// miniaudio's Web Audio backend; the AudioContext unlocks on the page's first gesture).
// Replaces AMY's libminiaudio-audio.c (structure/MIGRATION_PLAN.md, phase C). The ESP32's
// counterpart is src/audio_out_esp32.cpp (I2S).
// miniaudio (public domain / MIT-0, David Reid): simulator/third_party/miniaudio/.

#define MA_NO_FLAC
#define MA_NO_MP3
#define MA_NO_WAV
#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_NODE_GRAPH
#define MA_NO_ENGINE
#define MA_NO_GENERATION
#ifdef __APPLE__
#define MA_NO_RUNTIME_LINKING
#endif
#define MA_AUDIO_WORKLETS_THREAD_STACK_SIZE 131072
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdio.h>
#include <string.h>
#include "engine/hal/hal_audio_out.h"

// What just played, for the simulator's spectrogram / EQ windows (sim_spectrogram.cpp,
// sim_eq.cpp): interleaved stereo, OUTPUT_RING_LENGTH samples, ring_write_ptr = next write.
#define OUTPUT_RING_LENGTH 2048
int16_t  output_ring[OUTPUT_RING_LENGTH];
uint16_t ring_write_ptr = 0;

static ma_device       s_device;
static int             s_started = 0;
static audio_render_fn s_render = NULL;

static void data_callback(ma_device *dev, void *out, const void *in, ma_uint32 frames) {
    (void)dev; (void)in;
    int16_t *buf = (int16_t *)out;
    s_render(buf, (int)frames);
    for (ma_uint32 i = 0; i < frames * 2; i++) {
        output_ring[ring_write_ptr++] = buf[i];
        if (ring_write_ptr == OUTPUT_RING_LENGTH) ring_write_ptr = 0;
    }
}

bool audio_out_start(audio_render_fn render, int sample_rate) {
    if (!render || sample_rate <= 0 || s_started) return false;
    s_render = render;
    ma_device_config cfg = ma_device_config_init(ma_device_type_playback);
    cfg.playback.format   = ma_format_s16;
    cfg.playback.channels = 2;
    cfg.sampleRate        = (ma_uint32)sample_rate;
    cfg.periodSizeInFrames = 128;           // ~3 ms, the block size the app was tuned with under AMY
    cfg.dataCallback      = data_callback;
    if (ma_device_init(NULL, &cfg, &s_device) != MA_SUCCESS) {
        fprintf(stderr, "audio: failed to open the playback device (running silent)\n");
        return false;
    }
    if (ma_device_start(&s_device) != MA_SUCCESS) {
        fprintf(stderr, "audio: failed to start the playback device (running silent)\n");
        ma_device_uninit(&s_device);
        return false;
    }
    s_started = 1;
    return true;
}

void audio_out_stop(void) {
    if (!s_started) return;
    ma_device_uninit(&s_device);
    s_started = 0;
}

/* GrvEP-fusion: the rate changed at run time (ECO, 32 kHz): the device opened again at it */
void audio_out_set_rate(int sample_rate) {
    if (!s_started) return;
    audio_render_fn r = s_render;
    audio_out_stop();
    audio_out_start(r, sample_rate);
}

// No per-block statistics on these targets (the desktop has the headroom; see the ESP32 one).
void audio_out_set_report(audio_report_fn report) { (void)report; }

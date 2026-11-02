#pragma once
// GrvEP-fusion: NOT the friend's core/audio.h (his audio layer). What his ui_graphs.c (copied unchanged) uses from it:
// the sample info type (draw_sample_graph, unused by MODE_RACK) and the oscillator preview, implemented by
// src/audio_engine.cpp on the rack engine's modules (as his engine_synth_osc_preview).
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define AUDIO_NAME_MAX 48
#define AUDIO_PEAKS 64
typedef struct {
    char     name[AUDIO_NAME_MAX];
    uint32_t frames, rate;
    uint8_t  root, slices, loop_mode;
    uint32_t loop_start, loop_end;
    uint32_t slice[16];
    uint8_t  peaks[AUDIO_PEAKS];
    uint8_t  pending;
    uint8_t  kind;
} audio_sample_info_t;
int audio_osc_preview(int model, float timbre, float morph, float harm, int period, int16_t *out, int n);
#ifdef __cplusplus
}
#endif

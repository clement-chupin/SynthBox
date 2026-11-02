#pragma once
// GrvEP-fusion: NOT the friend's ui_internal.h (his whole UI). The few things his ui_graphs.c (copied unchanged)
// needs from it and from framework/ui/gui.h, so MODE_RACK can draw his module pictures with GrvEP's u8g2 display.
#include <stdbool.h>
#include <stdint.h>
#if __has_include("clib/u8g2.h")   // the board's U8g2 Arduino library keeps the C API under clib/
#include "clib/u8g2.h"
#else
#include "u8g2.h"                  // the simulator / Web / Android build the C sources directly
#endif
#include "core/rack.h"
#include "core/dx7.h"
#include "core/synth_params.h"
#include "core/audio.h"
#ifdef __cplusplus
extern "C" {
#endif
#define PI_F 3.14159265f
static inline int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
typedef struct { int x, y, w, h; } gui_rect_t;
static inline gui_rect_t gui_rect(int x, int y, int w, int h) { gui_rect_t r = {x, y, w, h}; return r; }
void gui_draw_text_centered(u8g2_t *g, gui_rect_t r, const char *s);   // defined in ui_graphs_glue.c
// ui_graphs.c's pictures
void draw_wave(u8g2_t *g, gui_rect_t box, int wave, float pulse_width, float cycles);
void draw_mi_preview(u8g2_t *g, gui_rect_t box, int model, float timbre, float morph, float harm, float cycles, const char *name);
void draw_engine_preview(u8g2_t *g, gui_rect_t box, int engine, float timbre, float morph, float cycles);
void draw_env(u8g2_t *g, gui_rect_t box, const env_params_t *e);
void draw_filter(u8g2_t *g, gui_rect_t box, int type, float cutoff_hz, float resonance);
void draw_sat(u8g2_t *g, gui_rect_t box, int mode, float drive, float mix);
void draw_comb(u8g2_t *g, gui_rect_t box, float fb_pct, float mix);
void draw_eg_graph(u8g2_t *g, gui_rect_t box, const rack_slot_t *s, int sel);
void draw_fx_module(u8g2_t *g, gui_rect_t box, const rack_slot_t *ms);
#ifdef __cplusplus
}
#endif

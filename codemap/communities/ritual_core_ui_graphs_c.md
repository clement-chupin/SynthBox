# ritual/core/ui_graphs.c

ritual/core/ui_graphs.c, lines 9-596, 23 functions (vendored: keep changes minimal and marked).

> The pictures that fill the graph box: each one only needs the display, a rectangle and the values to show.

Calls into: [ritual/core/ui_graphs_glue.c](./ritual_core_ui_graphs_glue_c.md) (2), [ritual/core/ui_internal.h](./ritual_core_ui_internal_h.md) (2), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1), [ritual/core/dx7.c](./ritual_core_dx7_c.md) (1), [ritual/core/rack.c](./ritual_core_rack_c.md) (1)

Called from: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (13), [ritual/core/ui_internal.h](./ritual_core_ui_internal_h.md) (9)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9 | `draw_wave(u8g2_t *g, gui_rect_t box, int wave, float pulse_width, f...)` | `cycles` periods of the selected waveform (the style's wave_cycles). |  |
| 33 | `draw_mi_preview(u8g2_t *g, gui_rect_t box, int model, float timbre, float...)` | The Mutable Instruments models (rack Wav >= OC_FIRST_MI): the model itself, rendered by the engine (audio_osc_preview) and kept until one of its values changes. | audio_osc_preview, gui_draw_text_centered |
| 65 | `draw_engine_preview(u8g2_t *g, gui_rect_t box, int engine, float timbre, floa...)` | A sketch of what an oscillator engine does with its two controls (timbre and morph in 0..1): not the real signal, but it moves the same way. |  |
| 174 | `curve_shape(float pct, float p)` | Progress 0..1 of a segment at phase p for a curve in percent (see engine/dsp/curve.h): + fast start / slow end, - the opposite. |  |
| 181 | `draw_curve_seg(u8g2_t *g, int x0, int y0, int x1, int y1, float pct)` | One curved segment drawn from (x0, y0) to (x1, y1); | curve_shape |
| 193 | `draw_env(u8g2_t *g, gui_rect_t box, const env_params_t *e)` | ADSR shape (attack, hold, decay, sustain, release, each with its curve) with a dotted marker where the note is released. | draw_curve_seg |
| 214 | `filter_gain(int type, float f, float fc, float q)` | Magnitude of a 2-pole filter at frequency f. |  |
| 239 | `draw_filter(u8g2_t *g, gui_rect_t box, int type, float cutoff_hz, flo...)` | Frequency response, 20 Hz..20 kHz (log) by -36..+18 dB, with 0 dB and cutoff markers. | clampi, filter_gain |
| 276 | `draw_sat(u8g2_t *g, gui_rect_t box, int mode, float drive, float mix)` | Transfer curve of the saturator (input -1..1 on x, output on y), blended with the dry line by mix. |  |
| 309 | `ms_value_at(const ms_lane_t *l, int steps, float pos)` | The lane value (0..100, or -1 = nothing) at a position in steps, by the same rule as the engine module (engine/modules/motion_seq.cpp): between ACTIVE steps,... |  |
| 326 | `draw_ms_curve(u8g2_t *g, gui_rect_t box, const ms_lane_t *l, int steps)` | The lane as a curve over the pattern (what the engine will output), bipolar lanes around a centre line. | ms_value_at |
| 341 | `draw_comb(u8g2_t *g, gui_rect_t box, float fb_pct, float mix)` | Comb response over 0 .. 8 harmonics of the tuned pitch: peaks at every harmonic (every other one for a negative feedback), sharper with Fb. |  |
| 359 | `draw_eg_graph(u8g2_t *g, gui_rect_t box, const rack_slot_t *s, int sel)` | The whole shape: points with their curves (square-root time scale so a 1 ms attack and a 300 ms decay both show), a flat sustain after the sustain point, the... | draw_curve_seg |
| 391 | `draw_sample_graph(u8g2_t *g, gui_rect_t box, const audio_sample_info_t *in,...)` | Amplitude overview (mirrored around the centre line) with optional slice ticks, a loop bracket and a start marker. |  |
| 426 | `draw_chorus_graph(u8g2_t *g, gui_rect_t box, int mode, int mix)` | Chorus: the LFO (its rate follows the mode). |  |
| 446 | `draw_delay_graph(u8g2_t *g, gui_rect_t box, int mix, int ms, int fb)` | Delay taps: spacing = time, heights = feedback. |  |
| 462 | `draw_reverb_graph(u8g2_t *g, gui_rect_t box, int mix, int decay, int size, ...)` | Reverb tail: pre-delay gap, then an exponential decay whose speed follows Decay; |  |
| 480 | `draw_comp_graph(u8g2_t *g, gui_rect_t box, int thr, int ratio, int gain)` | Compressor: input level (x) against output level (y), -60 .. |  |
| 498 | `draw_eq_graph(u8g2_t *g, gui_rect_t box, int low, int mid, int midf, in...)` | EQ: the combined response of the three bands, 20 Hz .. |  |
| 521 | `draw_follow_graph(u8g2_t *g, gui_rect_t box, float atk, float rel, float gain)` | An FX rack module's picture: its effect's sketch when it has one (the values converted to the sketches' units: %, MIDI note), else its name in a frame. |  |
| 540 | `draw_fx_module(u8g2_t *g, gui_rect_t box, const rack_slot_t *ms)` |  | draw_chorus_graph, draw_comp_graph, draw_delay_graph, draw_eq_graph, draw_follow_graph, draw_reverb_graph, gui_draw_text_centered, gui_rect +1 |
| 561 | `draw_algo(u8g2_t *g, gui_rect_t box, const dx7_patch_t *p, int sel_op)` | Algorithm diagram (generated sprite) with the selected operator inverted (sel_op < 0: none). |  |
| 576 | `draw_eg_editor(u8g2_t *g, gui_rect_t box, const dx7_op_t *o, int sel)` | Graphical envelope editor: the 4 stages as a polyline, the selected point drawn as a box. |  |

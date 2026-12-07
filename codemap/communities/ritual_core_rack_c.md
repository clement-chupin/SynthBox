# ritual/core/rack.c

ritual/core/rack.c, lines 240-743, 72 functions (vendored: keep changes minimal and marked).

Calls into: [ritual/core/fine_step.h](./ritual_core_fine_step_h.md) (4), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (3), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (26), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (20), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (13), [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (13), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (7), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (6), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 240 | `rack_type_code(module_type_t t)` |  |  |
| 241 | `rack_type_name(module_type_t t)` |  |  |
| 242 | `rack_is_audio(module_type_t t)` |  |  |
| 243 | `rack_is_modulator(module_type_t t)` |  |  |
| 244 | `rack_can_target(module_type_t t)` |  |  |
| 245 | `rack_param_count(module_type_t t)` |  |  |
| 246 | `rack_param_name(module_type_t t, int p)` |  |  |
| 247 | `rack_param_long(module_type_t t, int p)` |  |  |
| 249 | `rack_clear(rack_t *r)` |  | synth_config_init |
| 256 | `rack_init_fx(rack_t *r)` |  | rack_clear |
| 262 | `rack_route_name(int route)` |  |  |
| 269 | `rack_fx_load_pct(const rack_t *fx)` | Cycles per 32-frame engine block of each module in a chain (stereo), measured on the prototype 2026-10-11 (tools/padsfx_test.py, ESP32-S3 at 240 MHz, 48 kHz); |  |
| 280 | `rack_fx_param_count(module_type_t t)` |  | rack_mparam_count |
| 283 | `add_delay_reverb(rack_t *r)` | Row M of the demo and startup patches: delay 1000 ms at 40 % mix, reverb at 40 % mix. | rack_add_m |
| 290 | `rack_init(rack_t *r)` |  | add_delay_reverb, rack_clear, rack_insert |
| 304 | `rack_init_startup(rack_t *r)` | The startup patch: four oscillators, each a different engine (Karplus string, Modal, Supersaw, Additive), into one filter; | add_delay_reverb, rack_clear, rack_insert |
| 318 | `rack_init_sampler(rack_t *r, int file, int loop)` | Measurement patch for the sampler: nothing but a sampler and one filter (wide open), no effects, so what is measured or heard is the sampler path. | rack_clear, rack_insert |
| 326 | `ms_pattern_default(ms_pattern_t *p)` |  |  |
| 337 | `ms_pool_free(const rack_t *r)` |  |  |
| 346 | `rack_delete(rack_t *r, int pos)` |  |  |
| 359 | `rack_find(const rack_t *r, int id)` |  |  |
| 364 | `rack_instance(const rack_t *r, int slot)` |  |  |
| 370 | `rack_slot_is_mod(const rack_t *r, int slot)` |  |  |
| 375 | `rack_slot_is_audio(const rack_t *r, int slot)` |  |  |
| 380 | `rack_audio_prev(const rack_t *r, int slot)` | The chain helpers stay inside the slot's row. | rack_slot_is_audio |
| 385 | `rack_audio_next(const rack_t *r, int slot)` |  | rack_slot_is_audio |
| 392 | `is_source(module_type_t t)` |  |  |
| 393 | `rack_is_fx(module_type_t t)` |  |  |
| 394 | `rack_type_shared_only(module_type_t t)` |  |  |
| 395 | `rack_type_voice_only(module_type_t t)` |  | is_source |
| 396 | `rack_is_processor(module_type_t t)` |  | is_source |
| 399 | `starts_shared(const rack_slot_t *s)` | A slot that starts its branch's shared part: Para on (a processor that may carry it), or a heavy FX. | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 404 | `rack_shared_start(const rack_t *r, int row)` |  | starts_shared |
| 410 | `rack_slot_is_shared(const rack_t *r, int slot)` |  | rack_find, rack_shared_start |
| 422 | `rack_can_para(const rack_t *r, int slot)` |  | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 429 | `rows_ok(const rack_t *r)` | The one-way rule: no per-voice-only module in row M, nor after its branch's shared start. | rack_shared_start, rack_type_voice_only |
| 440 | `rack_set_para(rack_t *r, int slot, bool on)` |  | rack_can_para, rows_ok |
| 449 | `rack_can_insert(const rack_t *r, int pos, int row, module_type_t t)` |  | ms_pool_free, rack_is_processor, rack_type_shared_only, rack_type_voice_only, starts_shared, synth_type_is_rack |
| 467 | `insert_raw(rack_t *r, int pos, int row, module_type_t type)` |  | ms_pattern_default, ms_pool_free |
| 480 | `rack_insert(rack_t *r, int pos, module_type_t type)` |  | insert_raw |
| 482 | `rack_insert_row(rack_t *r, int pos, int row, module_type_t type)` |  | insert_raw, rack_can_insert |
| 486 | `rack_add_m(rack_t *r, module_type_t type)` |  | rack_insert_row |
| 488 | `rack_set_row(rack_t *r, int slot, int row)` |  | rows_ok, synth_type_is_rack |
| 507 | `rack_has_signal(const rack_t *r, int slot)` |  | synth_type_is_rack |
| 520 | `rack_cycle_target(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find |
| 534 | `rack_cycle_param(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find |
| 543 | `rack_slot_name(const rack_t *r, int slot, char *buf, int n)` |  | rack_instance |
| 547 | `rack_describe(const rack_t *r, int slot, char *buf, int n)` |  | rack_can_target, rack_find, rack_slot_name |
| 568 | `rack_depth_unit(module_type_t t, int param)` |  |  |
| 578 | `rack_depth_index(module_type_t t)` |  |  |
| 589 | `unit_of(const rack_t *r, int slot)` |  | rack_depth_unit, rack_find |
| 596 | `adjust_in(float *v, const depth_unit_t *u, int dir)` |  | fine_lin_step |
| 606 | `format_in(float v, const depth_unit_t *u, char *out, int n)` |  |  |
| 608 | `rack_depth_adjust(rack_t *r, int slot, int dir)` |  | adjust_in, rack_depth_index, unit_of |
| 613 | `rack_depth_format(const rack_t *r, int slot, char *out, int n)` |  | format_in, rack_depth_index, unit_of |
| 618 | `depth_reset(rack_t *r, int slot)` |  | rack_depth_index, unit_of |
| 623 | `rack_ms_depth_adjust(const rack_t *r, int slot, ms_lane_t *l, int dir)` |  | adjust_in, rack_depth_unit, rack_find |
| 630 | `rack_ms_depth_format(const rack_t *r, ms_lane_t *l, char *out, int n)` |  | format_in, rack_depth_unit, rack_find |
| 638 | `rack_ms(rack_t *r, int slot)` |  |  |
| 639 | `rack_ms_const(const rack_t *r, int slot)` |  |  |
| 642 | `rack_ms_target_ok(module_type_t t, int param)` | What the engine mapper can realise (keep in step with rack_graph.cpp): oscillator pitch / level / PW, filter cutoff, saturation drive. |  |
| 652 | `rack_ms_cycle_target(rack_t *r, int slot, int lane, int dir)` |  | rack_depth_unit, rack_find, rack_ms, rack_ms_target_ok |
| 676 | `rack_ms_target_name(const rack_t *r, const ms_lane_t *l, char *buf, int n)` |  | rack_find, rack_slot_name |
| 684 | `rack_ms_adjust_step(ms_lane_t *l, int step, int dir)` |  |  |
| 693 | `rack_ms_toggle_step(ms_lane_t *l, int step)` |  |  |
| 697 | `rack_mparam_count(module_type_t t)` |  |  |
| 698 | `rack_mparam_label(module_type_t t, int i)` |  |  |
| 700 | `rack_mparam_adjust(rack_slot_t *s, int i, int dir)` |  | fine_lin_step, fine_log_step |
| 713 | `rack_mparam_is_continuous(module_type_t t, int i)` |  |  |
| 715 | `rack_mparam_norm(const rack_slot_t *s, int i)` |  |  |
| 723 | `rack_mparam_set_norm(rack_slot_t *s, int i, float n)` |  |  |
| 735 | `rack_mparam_format(const rack_slot_t *s, int i, char *out, int n)` |  |  |

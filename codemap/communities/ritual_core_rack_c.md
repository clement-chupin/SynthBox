# ritual/core/rack.c

ritual/core/rack.c, lines 52-1084, 105 functions (vendored: keep changes minimal and marked).

> A module's own parameter: its descriptor (framework/control/param.h, the Ritual Machine's text style; def: what a new module starts with).

Calls into: [ritual/control/param.h](./ritual_control_param_h.md) (7), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (3), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (1), [ritual/core/fine_step.h](./ritual_core_fine_step_h.md) (1)

Called from: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (61), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (26), [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (24), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (20), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (12), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (6), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 52 | `rack_wave_id(int wav)` |  |  |
| 53 | `rack_wave_pos(int id)` |  |  |
| 54 | `rack_wave_class(int wav)` |  | depth_reset |
| 284 | `rack_type_code(module_type_t t)` |  |  |
| 285 | `rack_type_name(module_type_t t)` |  |  |
| 286 | `rack_is_audio(module_type_t t)` |  |  |
| 287 | `rack_is_modulator(module_type_t t)` |  |  |
| 288 | `rack_can_target(module_type_t t)` |  |  |
| 289 | `rack_param_count(module_type_t t)` |  |  |
| 291 | `rack_param_name(module_type_t t, int p)` | (an index past the type's parameters, a stale one: "?", never NULL, which a "%s" crashed on the board, 2026-11-19) |  |
| 292 | `rack_param_long(module_type_t t, int p)` |  |  |
| 294 | `rack_clear(rack_t *r)` |  | synth_config_init |
| 300 | `rack_init_fx(rack_t *r)` |  | rack_clear |
| 306 | `rack_route_name(int route)` |  |  |
| 313 | `rack_fx_load_pct(const rack_t *fx)` | Cycles per 32-frame engine block of each module in a chain (stereo), measured on the prototype 2026-10-11 (tools/padsfx_test.py, ESP32-S3 at 240 MHz, 48 kHz); |  |
| 326 | `rack_fx_param_count(module_type_t t)` |  | rack_mparam_count |
| 329 | `add_delay_reverb(rack_t *r)` | Row M of the demo and startup patches: delay 1000 ms at 40 % mix, reverb at 40 % mix. | rack_add_m |
| 336 | `rack_init(rack_t *r)` |  | add_delay_reverb, rack_clear, rack_insert |
| 350 | `rack_init_startup(rack_t *r)` | The startup patch: four oscillators, each a different engine (Karplus string, Modal, Supersaw, Additive), into one filter; | add_delay_reverb, rack_clear, rack_insert, rack_wave_pos |
| 364 | `rack_init_sampler(rack_t *r, int file, int loop)` | Measurement patch for the sampler: nothing but a sampler and one filter (wide open), no effects, so what is measured or heard is the sampler path. | rack_clear, rack_insert |
| 372 | `ms_pattern_default(ms_pattern_t *p)` |  |  |
| 383 | `ms_pool_free(const rack_t *r)` |  |  |
| 392 | `rack_delete(rack_t *r, int pos)` |  | rack_cable_remove |
| 406 | `rack_find(const rack_t *r, int id)` |  |  |
| 411 | `rack_slot_is_mod(const rack_t *r, int slot)` |  |  |
| 416 | `rack_slot_is_audio(const rack_t *r, int slot)` |  |  |
| 422 | `chained(const rack_t *r, int i)` | The chain helpers stay inside the slot's row. | rack_slot_is_audio |
| 424 | `rack_audio_prev(const rack_t *r, int slot)` |  | chained |
| 429 | `rack_audio_next(const rack_t *r, int slot)` |  | chained |
| 436 | `is_source(module_type_t t)` |  |  |
| 437 | `rack_is_fx(module_type_t t)` |  |  |
| 438 | `rack_type_shared_only(module_type_t t)` |  |  |
| 439 | `rack_type_voice_only(module_type_t t)` |  | is_source |
| 440 | `rack_is_processor(module_type_t t)` |  | is_source |
| 441 | `rack_takes_audio(module_type_t t)` |  | rack_is_processor |
| 444 | `starts_shared(const rack_slot_t *s)` | A slot that starts its branch's shared part: Para on (a processor that may carry it), or a heavy FX. | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 450 | `rack_shared_start(const rack_t *r, int row)` |  | starts_shared |
| 458 | `follower_shared(const rack_t *r, int slot, int extra)` | The follower runs once when what it listens to runs once (an audio cable from a shared module, or `extra`: one about to be made), or when one of its targets ... | rack_find, rack_slot_is_shared |
| 473 | `rack_slot_is_shared(const rack_t *r, int slot)` |  | follower_shared, rack_find, rack_shared_start |
| 486 | `rack_can_para(const rack_t *r, int slot)` |  | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 493 | `rows_ok(const rack_t *r)` | The one-way rule: no per-voice-only module in row M, nor after its branch's shared start. | rack_shared_start, rack_type_voice_only |
| 504 | `rack_set_para(rack_t *r, int slot, bool on)` |  | rack_can_para, rows_ok |
| 513 | `rack_can_insert(const rack_t *r, int pos, int row, module_type_t t)` |  | ms_pool_free, rack_is_processor, rack_type_shared_only, rack_type_voice_only, starts_shared, synth_type_is_rack |
| 531 | `insert_raw(rack_t *r, int pos, int row, module_type_t type)` |  | ms_pattern_default, ms_pool_free, rack_find |
| 545 | `rack_insert(rack_t *r, int pos, module_type_t type)` |  | insert_raw |
| 547 | `rack_insert_row(rack_t *r, int pos, int row, module_type_t type)` |  | insert_raw, rack_can_insert |
| 551 | `rack_add_m(rack_t *r, module_type_t type)` |  | rack_insert_row |
| 553 | `rack_set_row(rack_t *r, int slot, int row)` |  | rows_ok, synth_type_is_rack |
| 572 | `rack_has_signal(const rack_t *r, int slot)` |  | synth_type_is_rack |
| 585 | `rack_cycle_target(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find, rack_param_count |
| 599 | `rack_set_target(rack_t *r, int slot, int target, int param)` |  | depth_reset, rack_can_target |
| 609 | `rack_unlink(rack_t *r, int slot)` |  | rack_audio_prev, rack_cable_remove, rack_chain_to, rack_slot_is_audio |
| 633 | `rack_cycle_param(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find |
| 642 | `rack_slot_name(const rack_t *r, int slot, char *buf, int n)` |  |  |
| 646 | `rack_describe(const rack_t *r, int slot, char *buf, int n)` |  | rack_can_target, rack_find, rack_slot_name |
| 667 | `rack_mix_param(module_type_t t)` |  |  |
| 676 | `rack_depth_unit(module_type_t t, int param)` |  | rack_mix_param |
| 689 | `rack_depth_index(module_type_t t)` |  |  |
| 701 | `unit_of(const rack_t *r, int slot)` |  | rack_depth_unit, rack_find |
| 708 | `adjust_in(float *v, const depth_unit_t *u, int dir)` |  | fine_lin_step |
| 718 | `format_in(float v, const depth_unit_t *u, char *out, int n)` |  |  |
| 722 | `says(char *why, int n, const char *fmt, const char *name)` |  |  |
| 727 | `rack_chain_level(const rack_t *r, int slot)` |  |  |
| 732 | `rack_set_chain_level(rack_t *r, int slot, float v)` |  |  |
| 740 | `rack_chain_to(const rack_t *r, int slot)` |  | rack_audio_next, rack_slot_is_audio |
| 745 | `rack_audio_ins(const rack_t *r, int slot)` |  | rack_audio_prev, rack_slot_is_audio |
| 753 | `rack_audio_outs(const rack_t *r, int slot)` |  | rack_chain_to |
| 759 | `rack_mod_targets(const rack_t *r, int slot)` |  | rack_find |
| 767 | `rack_audio_reaches(const rack_t *r, int from, int to)` | The audio of `from` reaching `to`: along the chains (a branch's end into row M through the MIX) and the cables. | chained, rack_chain_to, rack_find |
| 790 | `send_bus_for(const rack_t *r, int to)` | A send bus for voice cables into shared module `to`: it has one already, or one of the RACK_SENDS is free. | rack_find, rack_slot_is_shared |
| 805 | `rack_audio_can(const rack_t *r, int from, int to, char *why, int n)` |  | follower_shared, rack_audio_ins, rack_audio_outs, rack_audio_reaches, rack_chain_to, rack_find, rack_slot_is_audio, rack_slot_is_shared +4 |
| 835 | `rack_add_loose(rack_t *r, int row, module_type_t type)` |  | rack_can_insert, rack_insert_row, rack_is_audio |
| 845 | `rack_audio_connect(rack_t *r, int from, int to)` |  | rack_audio_can |
| 851 | `rack_mod_can(const rack_t *r, int from, int to, char *why, int n)` |  | rack_can_target, rack_mod_targets, rack_param_count, rack_slot_is_shared, rack_slot_name, says, send_bus_for |
| 868 | `rack_mod_connect(rack_t *r, int from, int to, int param)` |  | rack_depth_unit, rack_find, rack_mod_can, rack_set_target |
| 877 | `rack_cable_remove(rack_t *r, int k)` |  |  |
| 883 | `rack_cable_cycle_param(rack_t *r, int k, int dir)` |  | rack_depth_unit, rack_find |
| 895 | `rack_target_remove(rack_t *r, int slot)` |  | rack_cable_remove, rack_depth_index |
| 912 | `cable_unit(const rack_t *r, const rack_cable_t *c)` |  | rack_depth_unit, rack_find |
| 919 | `rack_cable_adjust(rack_t *r, int k, int dir)` |  | adjust_in, cable_unit |
| 924 | `rack_cable_format(const rack_t *r, int k, char *out, int n)` |  | cable_unit, format_in |
| 931 | `rack_depth_adjust(rack_t *r, int slot, int dir)` |  | adjust_in, rack_depth_index, unit_of |
| 936 | `rack_depth_format(const rack_t *r, int slot, char *out, int n)` |  | format_in, rack_depth_index, unit_of |
| 941 | `rack_depth_norm(const rack_t *r, int slot)` |  | rack_depth_index, unit_of |
| 948 | `depth_reset(rack_t *r, int slot)` |  | rack_depth_index, unit_of |
| 953 | `rack_ms_depth_adjust(const rack_t *r, int slot, ms_lane_t *l, int dir)` |  | adjust_in, rack_depth_unit, rack_find |
| 960 | `rack_ms_depth_format(const rack_t *r, ms_lane_t *l, char *out, int n)` |  | format_in, rack_depth_unit, rack_find |
| 968 | `rack_ms(rack_t *r, int slot)` |  |  |
| 969 | `rack_ms_const(const rack_t *r, int slot)` |  |  |
| 972 | `rack_ms_target_ok(module_type_t t, int param)` | What the engine mapper can realise (keep in step with rack_graph.cpp): oscillator pitch / level / PW, filter cutoff, saturation drive. | rack_mix_param |
| 984 | `rack_ms_cycle_target(rack_t *r, int slot, int lane, int dir)` |  | rack_depth_unit, rack_find, rack_ms, rack_ms_target_ok |
| 1008 | `rack_ms_target_name(const rack_t *r, const ms_lane_t *l, char *buf, int n)` |  | rack_find, rack_slot_name |
| 1016 | `rack_ms_adjust_step(ms_lane_t *l, int step, int dir)` |  |  |
| 1025 | `rack_ms_toggle_step(ms_lane_t *l, int step)` |  |  |
| 1029 | `rack_mparam_count(module_type_t t)` |  |  |
| 1030 | `rack_mparam_label(module_type_t t, int i)` |  |  |
| 1032 | `rack_slot_mparam_label(const rack_slot_t *s, int i)` |  | rack_mparam_label, rack_wave_id |
| 1037 | `rack_mparam_adjust(rack_slot_t *s, int i, int dir)` |  | pdesc_step |
| 1044 | `rack_mparam_is_continuous(module_type_t t, int i)` |  | pdesc_is_continuous |
| 1046 | `rack_mparam_norm(const rack_slot_t *s, int i)` |  | pdesc_is_continuous, pdesc_to_norm |
| 1052 | `keeps_value(const rack_slot_t *s, int i)` | Back to the value a new module starts with (insert_raw). |  |
| 1054 | `rack_mparam_reset(rack_slot_t *s, int i)` |  | keeps_value |
| 1062 | `rack_slot_reset(rack_t *r, int slot)` |  | rack_mparam_reset |
| 1069 | `rack_mparam_set_norm(rack_slot_t *s, int i, float n)` |  | pdesc_from_norm, pdesc_is_continuous |
| 1078 | `rack_mparam_format(const rack_slot_t *s, int i, char *out, int n)` |  | pdesc_format |

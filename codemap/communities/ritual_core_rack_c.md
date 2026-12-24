# ritual/core/rack.c

ritual/core/rack.c, lines 52-1226, 106 functions (vendored: keep changes minimal and marked).

> A module's own parameter: its descriptor (framework/control/param.h, the Ritual Machine's text style; def: what a new module starts with).

Calls into: [ritual/control/param.h](./ritual_control_param_h.md) (7), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (3), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (1), [ritual/core/rack.h](./ritual_core_rack_h.md) (1), [ritual/core/fine_step.h](./ritual_core_fine_step_h.md) (1)

Called from: [ritual/core/rack.h](./ritual_core_rack_h.md) (89), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (68), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (26), [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (25), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (22), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (19), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (10), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (6), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (3), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/modes/fxlib.inc](./src_modes_fxlib_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 52 | `rack_wave_id(int wav)` |  |  |
| 53 | `rack_wave_pos(int id)` |  |  |
| 54 | `rack_wave_class(int wav)` |  |  |
| 132 | `rack_delay_sync_units(int idx)` |  | depth_reset |
| 410 | `rack_type_code(module_type_t t)` |  |  |
| 411 | `rack_type_name(module_type_t t)` |  |  |
| 412 | `rack_is_audio(module_type_t t)` |  |  |
| 413 | `rack_is_modulator(module_type_t t)` |  |  |
| 414 | `rack_can_target(module_type_t t)` |  |  |
| 415 | `rack_param_count(module_type_t t)` |  |  |
| 417 | `rack_param_name(module_type_t t, int p)` | (an index past the type's parameters, a stale one: "?", never NULL, which a "%s" crashed on the board, 2026-11-19) |  |
| 418 | `rack_param_long(module_type_t t, int p)` |  |  |
| 420 | `rack_clear(rack_t *r)` |  | synth_config_init |
| 426 | `rack_init_fx(rack_t *r)` |  | rack_clear |
| 432 | `rack_route_name(int route)` |  |  |
| 439 | `rack_fx_load_pct(const rack_t *fx)` | Cycles per 32-frame engine block of each module in a chain (stereo), measured on the prototype 2026-10-11 (tools/padsfx_test.py, ESP32-S3 at 240 MHz, 48 kHz); |  |
| 454 | `rack_fx_param_count(module_type_t t)` |  | rack_mparam_count |
| 457 | `add_delay_reverb(rack_t *r)` | Row M of the demo and startup patches: delay 1000 ms at 40 % mix, reverb at 40 % mix. | rack_add_m |
| 464 | `rack_init(rack_t *r)` |  | add_delay_reverb, rack_clear, rack_insert |
| 478 | `rack_init_startup(rack_t *r)` | The startup patch: four oscillators, each a different engine (Karplus string, Modal, Supersaw, Additive), into one filter; | add_delay_reverb, rack_clear, rack_insert, rack_wave_pos |
| 492 | `rack_init_sampler(rack_t *r, int file, int loop)` | Measurement patch for the sampler: nothing but a sampler and one filter (wide open), no effects, so what is measured or heard is the sampler path. | rack_clear, rack_insert |
| 500 | `ms_pattern_default(ms_pattern_t *p)` |  |  |
| 511 | `ms_pool_free(const rack_t *r)` |  |  |
| 520 | `rack_delete(rack_t *r, int pos)` |  | rack_cable_remove |
| 534 | `rack_find(const rack_t *r, int id)` |  |  |
| 539 | `rack_slot_is_mod(const rack_t *r, int slot)` |  |  |
| 544 | `rack_slot_is_audio(const rack_t *r, int slot)` |  |  |
| 550 | `chained(const rack_t *r, int i)` | The chain helpers stay inside the slot's row. | rack_slot_is_audio |
| 552 | `rack_audio_prev(const rack_t *r, int slot)` |  | chained |
| 557 | `rack_audio_next(const rack_t *r, int slot)` |  | chained |
| 564 | `is_source(module_type_t t)` | (DX, ST: GrvEP-fusion) |  |
| 565 | `rack_is_fx(module_type_t t)` |  |  |
| 566 | `rack_type_shared_only(module_type_t t)` | (F1: GrvEP-fusion) | rack_is_mode_module |
| 567 | `rack_type_voice_only(module_type_t t)` |  | is_source |
| 568 | `rack_is_processor(module_type_t t)` |  | is_source |
| 569 | `rack_takes_audio(module_type_t t)` |  | rack_is_processor |
| 572 | `starts_shared(const rack_slot_t *s)` | A slot that starts its branch's shared part: Para on (a processor that may carry it), or a heavy FX. | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 578 | `rack_shared_start(const rack_t *r, int row)` |  | starts_shared |
| 586 | `follower_shared(const rack_t *r, int slot, int extra)` | The follower runs once when what it listens to runs once (an audio cable from a shared module, or `extra`: one about to be made), or when one of its targets ... | rack_find, rack_slot_is_shared |
| 601 | `rack_slot_is_shared(const rack_t *r, int slot)` |  | follower_shared, rack_find, rack_shared_start |
| 614 | `rack_can_para(const rack_t *r, int slot)` |  | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 621 | `rows_ok(const rack_t *r)` | The one-way rule: no per-voice-only module in row M, nor after its branch's shared start. | rack_shared_start, rack_type_voice_only |
| 632 | `rack_set_para(rack_t *r, int slot, bool on)` |  | rack_can_para, rows_ok |
| 641 | `rack_can_insert(const rack_t *r, int pos, int row, module_type_t t)` |  | ms_pool_free, rack_is_processor, rack_type_shared_only, rack_type_voice_only, starts_shared, synth_type_is_rack |
| 659 | `insert_raw(rack_t *r, int pos, int row, module_type_t type)` |  | ms_pattern_default, ms_pool_free, rack_find |
| 673 | `rack_insert(rack_t *r, int pos, module_type_t type)` |  | insert_raw |
| 675 | `rack_insert_row(rack_t *r, int pos, int row, module_type_t type)` |  | insert_raw, rack_can_insert |
| 679 | `rack_add_m(rack_t *r, module_type_t type)` |  | rack_insert_row |
| 681 | `rack_set_row(rack_t *r, int slot, int row)` |  | rows_ok, synth_type_is_rack |
| 700 | `rack_has_signal(const rack_t *r, int slot)` |  | synth_type_is_rack |
| 713 | `rack_cycle_target(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find, rack_param_count |
| 727 | `rack_set_target(rack_t *r, int slot, int target, int param)` |  | depth_reset, rack_can_target |
| 737 | `rack_unlink(rack_t *r, int slot)` |  | rack_audio_prev, rack_cable_remove, rack_chain_to, rack_slot_is_audio |
| 761 | `rack_cycle_param(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find |
| 770 | `rack_slot_name(const rack_t *r, int slot, char *buf, int n)` |  |  |
| 774 | `rack_describe(const rack_t *r, int slot, char *buf, int n)` |  | rack_can_target, rack_find, rack_slot_name |
| 795 | `rack_mix_param(module_type_t t)` |  |  |
| 804 | `rack_depth_unit(module_type_t t, int param)` |  | rack_mix_param, rack_param_count |
| 828 | `rack_depth_index(module_type_t t)` |  |  |
| 841 | `unit_of(const rack_t *r, int slot)` |  | rack_depth_unit, rack_find |
| 848 | `adjust_in(float *v, const depth_unit_t *u, int dir)` |  | fine_lin_step |
| 858 | `format_in(float v, const depth_unit_t *u, char *out, int n)` |  |  |
| 862 | `says(char *why, int n, const char *fmt, const char *name)` |  |  |
| 867 | `rack_chain_level(const rack_t *r, int slot)` |  |  |
| 872 | `rack_set_chain_level(rack_t *r, int slot, float v)` |  |  |
| 880 | `rack_chain_to(const rack_t *r, int slot)` |  | rack_audio_next, rack_slot_is_audio |
| 885 | `rack_audio_ins(const rack_t *r, int slot)` |  | rack_audio_prev, rack_slot_is_audio |
| 893 | `rack_audio_outs(const rack_t *r, int slot)` |  | rack_chain_to |
| 899 | `rack_mod_targets(const rack_t *r, int slot)` |  | rack_find |
| 907 | `rack_audio_reaches(const rack_t *r, int from, int to)` | The audio of `from` reaching `to`: along the chains (a branch's end into row M through the MIX) and the cables. | chained, rack_chain_to, rack_find |
| 930 | `send_bus_for(const rack_t *r, int to)` | A send bus for voice cables into shared module `to`: it has one already, or one of the RACK_SENDS is free. | rack_find, rack_slot_is_shared |
| 945 | `rack_audio_can(const rack_t *r, int from, int to, char *why, int n)` |  | follower_shared, rack_audio_ins, rack_audio_outs, rack_audio_reaches, rack_chain_to, rack_find, rack_slot_is_audio, rack_slot_is_shared +4 |
| 975 | `rack_add_loose(rack_t *r, int row, module_type_t type)` |  | rack_can_insert, rack_insert_row, rack_is_audio |
| 985 | `rack_audio_connect(rack_t *r, int from, int to)` |  | rack_audio_can |
| 991 | `rack_mod_can(const rack_t *r, int from, int to, char *why, int n)` |  | rack_can_target, rack_mod_targets, rack_param_count, rack_slot_is_shared, rack_slot_name, says, send_bus_for |
| 1008 | `rack_mod_connect(rack_t *r, int from, int to, int param)` |  | rack_depth_unit, rack_find, rack_mod_can, rack_set_target |
| 1017 | `rack_cable_remove(rack_t *r, int k)` |  |  |
| 1023 | `rack_cable_cycle_param(rack_t *r, int k, int dir)` |  | rack_depth_unit, rack_find |
| 1035 | `rack_target_remove(rack_t *r, int slot)` |  | rack_cable_remove, rack_depth_index |
| 1052 | `cable_unit(const rack_t *r, const rack_cable_t *c)` |  | rack_depth_unit, rack_find |
| 1059 | `rack_cable_adjust(rack_t *r, int k, int dir)` |  | adjust_in, cable_unit |
| 1064 | `rack_cable_format(const rack_t *r, int k, char *out, int n)` |  | cable_unit, format_in |
| 1071 | `rack_depth_adjust(rack_t *r, int slot, int dir)` |  | adjust_in, rack_depth_index, unit_of |
| 1076 | `rack_depth_format(const rack_t *r, int slot, char *out, int n)` |  | format_in, rack_depth_index, unit_of |
| 1081 | `rack_depth_norm(const rack_t *r, int slot)` |  | rack_depth_index, unit_of |
| 1088 | `depth_reset(rack_t *r, int slot)` |  | rack_depth_index, unit_of |
| 1093 | `rack_ms_depth_adjust(const rack_t *r, int slot, ms_lane_t *l, int dir)` |  | adjust_in, rack_depth_unit, rack_find |
| 1100 | `rack_ms_depth_format(const rack_t *r, ms_lane_t *l, char *out, int n)` |  | format_in, rack_depth_unit, rack_find |
| 1108 | `rack_ms(rack_t *r, int slot)` |  |  |
| 1109 | `rack_ms_const(const rack_t *r, int slot)` |  |  |
| 1112 | `rack_ms_target_ok(module_type_t t, int param)` | What the engine mapper can realise (keep in step with rack_graph.cpp): oscillator pitch / level / PW, filter cutoff, saturation drive. | rack_mix_param |
| 1126 | `rack_ms_cycle_target(rack_t *r, int slot, int lane, int dir)` |  | rack_depth_unit, rack_find, rack_ms, rack_ms_target_ok |
| 1150 | `rack_ms_target_name(const rack_t *r, const ms_lane_t *l, char *buf, int n)` |  | rack_find, rack_slot_name |
| 1158 | `rack_ms_adjust_step(ms_lane_t *l, int step, int dir)` |  |  |
| 1167 | `rack_ms_toggle_step(ms_lane_t *l, int step)` |  |  |
| 1171 | `rack_mparam_count(module_type_t t)` |  |  |
| 1172 | `rack_mparam_label(module_type_t t, int i)` |  |  |
| 1174 | `rack_slot_mparam_label(const rack_slot_t *s, int i)` |  | rack_mparam_label, rack_wave_id |
| 1179 | `rack_mparam_adjust(rack_slot_t *s, int i, int dir)` |  | pdesc_step |
| 1186 | `rack_mparam_is_continuous(module_type_t t, int i)` |  | pdesc_is_continuous |
| 1188 | `rack_mparam_norm(const rack_slot_t *s, int i)` |  | pdesc_is_continuous, pdesc_to_norm |
| 1194 | `keeps_value(const rack_slot_t *s, int i)` | Back to the value a new module starts with (insert_raw). |  |
| 1196 | `rack_mparam_reset(rack_slot_t *s, int i)` |  | keeps_value |
| 1204 | `rack_slot_reset(rack_t *r, int slot)` |  | rack_mparam_reset |
| 1211 | `rack_mparam_set_norm(rack_slot_t *s, int i, float n)` |  | pdesc_from_norm, pdesc_is_continuous |
| 1220 | `rack_mparam_format(const rack_slot_t *s, int i, char *out, int n)` |  | pdesc_format |

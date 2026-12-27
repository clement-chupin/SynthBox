# ritual/core/rack.c

ritual/core/rack.c, lines 54-1227, 106 functions (vendored: keep changes minimal and marked).

> A module's own parameter: its descriptor (framework/control/param.h, the Ritual Machine's text style; def: what a new module starts with).

Calls into: [ritual/control/param.h](./ritual_control_param_h.md) (7), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (3), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (1), [ritual/core/rack.h](./ritual_core_rack_h.md) (1), [ritual/core/fine_step.h](./ritual_core_fine_step_h.md) (1)

Called from: [ritual/core/rack.h](./ritual_core_rack_h.md) (89), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (68), [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (27), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (26), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (24), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (20), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (10), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (10), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (6), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (3), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 54 | `rack_wave_id(int wav)` |  |  |
| 55 | `rack_wave_pos(int id)` |  |  |
| 56 | `rack_wave_class(int wav)` |  |  |
| 134 | `rack_delay_sync_units(int idx)` |  | depth_reset |
| 411 | `rack_type_code(module_type_t t)` |  |  |
| 412 | `rack_type_name(module_type_t t)` |  |  |
| 413 | `rack_is_audio(module_type_t t)` |  |  |
| 414 | `rack_is_modulator(module_type_t t)` |  |  |
| 415 | `rack_can_target(module_type_t t)` |  |  |
| 416 | `rack_param_count(module_type_t t)` |  |  |
| 418 | `rack_param_name(module_type_t t, int p)` | (an index past the type's parameters, a stale one: "?", never NULL, which a "%s" crashed on the board, 2026-11-19) |  |
| 419 | `rack_param_long(module_type_t t, int p)` |  |  |
| 421 | `rack_clear(rack_t *r)` |  | synth_config_init |
| 427 | `rack_init_fx(rack_t *r)` |  | rack_clear |
| 433 | `rack_route_name(int route)` |  |  |
| 440 | `rack_fx_load_pct(const rack_t *fx)` | Cycles per 32-frame engine block of each module in a chain (stereo), measured on the prototype 2026-10-11 (tools/padsfx_test.py, ESP32-S3 at 240 MHz, 48 kHz); |  |
| 455 | `rack_fx_param_count(module_type_t t)` |  | rack_mparam_count |
| 458 | `add_delay_reverb(rack_t *r)` | Row M of the demo and startup patches: delay 1000 ms at 40 % mix, reverb at 40 % mix. | rack_add_m |
| 465 | `rack_init(rack_t *r)` |  | add_delay_reverb, rack_clear, rack_insert |
| 479 | `rack_init_startup(rack_t *r)` | The startup patch: four oscillators, each a different engine (Karplus string, Modal, Supersaw, Additive), into one filter; | add_delay_reverb, rack_clear, rack_insert, rack_wave_pos |
| 493 | `rack_init_sampler(rack_t *r, int file, int loop)` | Measurement patch for the sampler: nothing but a sampler and one filter (wide open), no effects, so what is measured or heard is the sampler path. | rack_clear, rack_insert |
| 501 | `ms_pattern_default(ms_pattern_t *p)` |  |  |
| 512 | `ms_pool_free(const rack_t *r)` |  |  |
| 521 | `rack_delete(rack_t *r, int pos)` |  | rack_cable_remove |
| 535 | `rack_find(const rack_t *r, int id)` |  |  |
| 540 | `rack_slot_is_mod(const rack_t *r, int slot)` |  |  |
| 545 | `rack_slot_is_audio(const rack_t *r, int slot)` |  |  |
| 551 | `chained(const rack_t *r, int i)` | The chain helpers stay inside the slot's row. | rack_slot_is_audio |
| 553 | `rack_audio_prev(const rack_t *r, int slot)` |  | chained |
| 558 | `rack_audio_next(const rack_t *r, int slot)` |  | chained |
| 565 | `is_source(module_type_t t)` | (DX, ST: GrvEP-fusion) |  |
| 566 | `rack_is_fx(module_type_t t)` |  |  |
| 567 | `rack_type_shared_only(module_type_t t)` | (F1: GrvEP-fusion) | rack_is_mode_module |
| 568 | `rack_type_voice_only(module_type_t t)` |  | is_source |
| 569 | `rack_is_processor(module_type_t t)` |  | is_source |
| 570 | `rack_takes_audio(module_type_t t)` |  | rack_is_processor |
| 573 | `starts_shared(const rack_slot_t *s)` | A slot that starts its branch's shared part: Para on (a processor that may carry it), or a heavy FX. | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 579 | `rack_shared_start(const rack_t *r, int row)` |  | starts_shared |
| 587 | `follower_shared(const rack_t *r, int slot, int extra)` | The follower runs once when what it listens to runs once (an audio cable from a shared module, or `extra`: one about to be made), or when one of its targets ... | rack_find, rack_slot_is_shared |
| 602 | `rack_slot_is_shared(const rack_t *r, int slot)` |  | follower_shared, rack_find, rack_shared_start |
| 615 | `rack_can_para(const rack_t *r, int slot)` |  | rack_is_processor, rack_type_shared_only, rack_type_voice_only |
| 622 | `rows_ok(const rack_t *r)` | The one-way rule: no per-voice-only module in row M, nor after its branch's shared start. | rack_shared_start, rack_type_voice_only |
| 633 | `rack_set_para(rack_t *r, int slot, bool on)` |  | rack_can_para, rows_ok |
| 642 | `rack_can_insert(const rack_t *r, int pos, int row, module_type_t t)` |  | ms_pool_free, rack_is_processor, rack_type_shared_only, rack_type_voice_only, starts_shared, synth_type_is_rack |
| 660 | `insert_raw(rack_t *r, int pos, int row, module_type_t type)` |  | ms_pattern_default, ms_pool_free, rack_find |
| 674 | `rack_insert(rack_t *r, int pos, module_type_t type)` |  | insert_raw |
| 676 | `rack_insert_row(rack_t *r, int pos, int row, module_type_t type)` |  | insert_raw, rack_can_insert |
| 680 | `rack_add_m(rack_t *r, module_type_t type)` |  | rack_insert_row |
| 682 | `rack_set_row(rack_t *r, int slot, int row)` |  | rows_ok, synth_type_is_rack |
| 701 | `rack_has_signal(const rack_t *r, int slot)` |  | synth_type_is_rack |
| 714 | `rack_cycle_target(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find, rack_param_count |
| 728 | `rack_set_target(rack_t *r, int slot, int target, int param)` |  | depth_reset, rack_can_target |
| 738 | `rack_unlink(rack_t *r, int slot)` |  | rack_audio_prev, rack_cable_remove, rack_chain_to, rack_slot_is_audio |
| 762 | `rack_cycle_param(rack_t *r, int slot, int dir)` |  | depth_reset, rack_can_target, rack_find |
| 771 | `rack_slot_name(const rack_t *r, int slot, char *buf, int n)` |  |  |
| 775 | `rack_describe(const rack_t *r, int slot, char *buf, int n)` |  | rack_can_target, rack_find, rack_slot_name |
| 796 | `rack_mix_param(module_type_t t)` |  |  |
| 805 | `rack_depth_unit(module_type_t t, int param)` |  | rack_mix_param, rack_param_count |
| 829 | `rack_depth_index(module_type_t t)` |  |  |
| 842 | `unit_of(const rack_t *r, int slot)` |  | rack_depth_unit, rack_find |
| 849 | `adjust_in(float *v, const depth_unit_t *u, int dir)` |  | fine_lin_step |
| 859 | `format_in(float v, const depth_unit_t *u, char *out, int n)` |  |  |
| 863 | `says(char *why, int n, const char *fmt, const char *name)` |  |  |
| 868 | `rack_chain_level(const rack_t *r, int slot)` |  |  |
| 873 | `rack_set_chain_level(rack_t *r, int slot, float v)` |  |  |
| 881 | `rack_chain_to(const rack_t *r, int slot)` |  | rack_audio_next, rack_slot_is_audio |
| 886 | `rack_audio_ins(const rack_t *r, int slot)` |  | rack_audio_prev, rack_slot_is_audio |
| 894 | `rack_audio_outs(const rack_t *r, int slot)` |  | rack_chain_to |
| 900 | `rack_mod_targets(const rack_t *r, int slot)` |  | rack_find |
| 908 | `rack_audio_reaches(const rack_t *r, int from, int to)` | The audio of `from` reaching `to`: along the chains (a branch's end into row M through the MIX) and the cables. | chained, rack_chain_to, rack_find |
| 931 | `send_bus_for(const rack_t *r, int to)` | A send bus for voice cables into shared module `to`: it has one already, or one of the RACK_SENDS is free. | rack_find, rack_slot_is_shared |
| 946 | `rack_audio_can(const rack_t *r, int from, int to, char *why, int n)` |  | follower_shared, rack_audio_ins, rack_audio_outs, rack_audio_reaches, rack_chain_to, rack_find, rack_slot_is_audio, rack_slot_is_shared +4 |
| 976 | `rack_add_loose(rack_t *r, int row, module_type_t type)` |  | rack_can_insert, rack_insert_row, rack_is_audio |
| 986 | `rack_audio_connect(rack_t *r, int from, int to)` |  | rack_audio_can |
| 992 | `rack_mod_can(const rack_t *r, int from, int to, char *why, int n)` |  | rack_can_target, rack_mod_targets, rack_param_count, rack_slot_is_shared, rack_slot_name, says, send_bus_for |
| 1009 | `rack_mod_connect(rack_t *r, int from, int to, int param)` |  | rack_depth_unit, rack_find, rack_mod_can, rack_set_target |
| 1018 | `rack_cable_remove(rack_t *r, int k)` |  |  |
| 1024 | `rack_cable_cycle_param(rack_t *r, int k, int dir)` |  | rack_depth_unit, rack_find |
| 1036 | `rack_target_remove(rack_t *r, int slot)` |  | rack_cable_remove, rack_depth_index |
| 1053 | `cable_unit(const rack_t *r, const rack_cable_t *c)` |  | rack_depth_unit, rack_find |
| 1060 | `rack_cable_adjust(rack_t *r, int k, int dir)` |  | adjust_in, cable_unit |
| 1065 | `rack_cable_format(const rack_t *r, int k, char *out, int n)` |  | cable_unit, format_in |
| 1072 | `rack_depth_adjust(rack_t *r, int slot, int dir)` |  | adjust_in, rack_depth_index, unit_of |
| 1077 | `rack_depth_format(const rack_t *r, int slot, char *out, int n)` |  | format_in, rack_depth_index, unit_of |
| 1082 | `rack_depth_norm(const rack_t *r, int slot)` |  | rack_depth_index, unit_of |
| 1089 | `depth_reset(rack_t *r, int slot)` |  | rack_depth_index, unit_of |
| 1094 | `rack_ms_depth_adjust(const rack_t *r, int slot, ms_lane_t *l, int dir)` |  | adjust_in, rack_depth_unit, rack_find |
| 1101 | `rack_ms_depth_format(const rack_t *r, ms_lane_t *l, char *out, int n)` |  | format_in, rack_depth_unit, rack_find |
| 1109 | `rack_ms(rack_t *r, int slot)` |  |  |
| 1110 | `rack_ms_const(const rack_t *r, int slot)` |  |  |
| 1113 | `rack_ms_target_ok(module_type_t t, int param)` | What the engine mapper can realise (keep in step with rack_graph.cpp): oscillator pitch / level / PW, filter cutoff, saturation drive. | rack_mix_param |
| 1127 | `rack_ms_cycle_target(rack_t *r, int slot, int lane, int dir)` |  | rack_depth_unit, rack_find, rack_ms, rack_ms_target_ok |
| 1151 | `rack_ms_target_name(const rack_t *r, const ms_lane_t *l, char *buf, int n)` |  | rack_find, rack_slot_name |
| 1159 | `rack_ms_adjust_step(ms_lane_t *l, int step, int dir)` |  |  |
| 1168 | `rack_ms_toggle_step(ms_lane_t *l, int step)` |  |  |
| 1172 | `rack_mparam_count(module_type_t t)` |  |  |
| 1173 | `rack_mparam_label(module_type_t t, int i)` |  |  |
| 1175 | `rack_slot_mparam_label(const rack_slot_t *s, int i)` |  | rack_mparam_label, rack_wave_id |
| 1180 | `rack_mparam_adjust(rack_slot_t *s, int i, int dir)` |  | pdesc_step |
| 1187 | `rack_mparam_is_continuous(module_type_t t, int i)` |  | pdesc_is_continuous |
| 1189 | `rack_mparam_norm(const rack_slot_t *s, int i)` |  | pdesc_is_continuous, pdesc_to_norm |
| 1195 | `keeps_value(const rack_slot_t *s, int i)` | Back to the value a new module starts with (insert_raw). |  |
| 1197 | `rack_mparam_reset(rack_slot_t *s, int i)` |  | keeps_value |
| 1205 | `rack_slot_reset(rack_t *r, int slot)` |  | rack_mparam_reset |
| 1212 | `rack_mparam_set_norm(rack_slot_t *s, int i, float n)` |  | pdesc_from_norm, pdesc_is_continuous |
| 1221 | `rack_mparam_format(const rack_slot_t *s, int i, char *out, int n)` |  | pdesc_format |

# src/felucca_host.c

src/felucca_host.c, lines 83-510, 38 functions.

> GrvEP's host for the Felucca-Engines (felucca/, MIT, (C) 2026 Leo Kuroshita, Hügelton Instruments) and for MODE_BAUD's VA engine (baud_va.c). See felucca_host.h. The engines are built as one translation unit with their host, in the order felucca/src/felucca_engine.h asks for; their files are vendored unchanged (felucca/README.md). What a host provides and the engines leave to it, done here GrvEP's own way after Felucca's behaviour (its firmware is GPL-3.0 and is not copied): the voice allocator (poly: a free voice, else the oldest released, else the oldest; mono: one voice that slides to a new key while one is held or still ringing, back to the previous key on release), the ADSR (times 1 ms .. 10 s over 0..127 as Felucca's tables: attack linear, decay / release exponential to ~99 % in the time,

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (4), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (1), [engine/sampler/sample_bank.cpp](./engine_sampler_sample_bank_cpp.md) (1), [felucca/src/fe_tables.h](./felucca_src_fe_tables_h.md) (1), [felucca/src/fe_tables_16k.h](./felucca_src_fe_tables_16k_h.md) (1), [felucca/src/fe_tables_32k.h](./felucca_src_fe_tables_32k_h.md) (1)

Called from: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (28), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (21), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (19), [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](./src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) (13), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (9), [src/modes/gene.inc](./src_modes_gene_inc.md) (6), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (3), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (2), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 83 | `fe_engine_name(int e)` |  |  |
| 84 | `fe_inst_count(void)` |  |  |
| 85 | `fe_inst_gain(int i)` |  |  |
| 86 | `fe_inst_name(int i)` |  |  |
| 87 | `fe_inst_mono(int i)` |  |  |
| 95 | `fe_inst_cat(int i)` |  |  |
| 96 | `fe_inst_engine(int i)` |  |  |
| 97 | `fe_cat_count(void)` |  |  |
| 98 | `fe_cat_name(int c)` |  |  |
| 102 | `knob_label_of(int e, int idx)` |  |  |
| 107 | `fe_knob_label(int e, int k)` |  | knob_label_of |
| 113 | `fe_knob_range(int e, int k, int *mn, int *mx)` |  |  |
| 123 | `fe_alloc(size_t n)` |  | heap_caps_malloc |
| 138 | `fe_init(void)` |  | fe_alloc, fe_load_inst, free |
| 158 | `fe_part(int p)` |  |  |
| 160 | `voices_clear(void)` |  | load |
| 175 | `fe_load_inst_hold(int i, int hold)` |  | fe_load_inst |
| 182 | `fe_load_inst(int i)` |  | voices_clear |
| 215 | `fe_inst_knob(int i, int k)` |  |  |
| 242 | `fe_knob_get(int k)` |  |  |
| 256 | `fe_knob_set(int k, int v)` |  | fe_knob_range |
| 275 | `voice_start(voice_t *v, uint8_t note, uint8_t vel)` |  | note_on |
| 302 | `fe_note_on(uint8_t note, uint8_t vel)` |  | fe_voices_active, voice_start |
| 341 | `fe_voices_active(void)` |  |  |
| 348 | `fe_voice_cap(void)` |  |  |
| 349 | `fe_voice_cap_of(int p)` |  |  |
| 351 | `fe_set_voice_cap(int n)` |  | fe_voices_active |
| 366 | `voice_release(voice_t *v)` |  |  |
| 372 | `fe_note_off(uint8_t note)` |  | voice_release |
| 394 | `fe_all_off(void)` |  | voices_clear |
| 395 | `fe_set_joy(int bend16, int cut)` |  |  |
| 398 | `env_tick(track_t *t, voice_t *v)` |  | fe_render, fe_render_stopped, mulq16 |
| 423 | `fe_active_mask(void)` |  |  |
| 431 | `fe_render_begin(void)` |  |  |
| 436 | `fe_render_voices(int32_t *out, uint32_t mask, uint32_t *stopped)` |  | clamp, env_tick, mulq15, pitch_inc, render |
| 493 | `fe_render_stopped(uint32_t stopped)` |  |  |
| 494 | `fe_render_end(int32_t *out)` |  |  |
| 500 | `fe_render(int32_t *out)` |  | fe_render_begin, fe_render_end, fe_render_stopped, fe_render_voices |

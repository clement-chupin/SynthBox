# src/audio_engine.cpp § RACK (MODE_RACK)

src/audio_engine.cpp, lines 3284-3640, 24 functions.

> The RitualMachine's module rack (ritual/, proposition 18): rack_t is pure data that main.cpp edits with ritual/core/rack.h; rack_graph_build() compiles it into a GraphDesc for a fifth Engine instance, played from the keyboard. Same rebuild rules as the friend's engine_synth.cpp: a changed structure or voice count reloads the graph (Engine::load swaps it at the next block), otherwise only the moved values are posted (set_param / set_edge_depth / set_blob). Created on the first entry into the mode, never before (its heap and graphs are all PSRAM). No sample bank: the rack's sampler module (SM) is not offered in MODE_RACK.

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (6), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [engine/modules/fx2_modules.cpp](./engine_modules_fx2_modules_cpp.md) (3), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (3), [engine/core/plan.cpp](./engine_core_plan_cpp.md) (1), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [engine/modules/synth_modules.cpp](./engine_modules_synth_modules_cpp.md) (1), [engine/modules/fx_modules.cpp](./engine_modules_fx_modules_cpp.md) (1), [engine/modules/strings_modules.cpp](./engine_modules_strings_modules_cpp.md) (1), [engine/modules/para_modules.cpp](./engine_modules_para_modules_cpp.md) (1), [engine/modules/dx7_voice.cpp](./engine_modules_dx7_voice_cpp.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (17), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (13), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (12), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (4), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (4), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/project.inc](./src_project_inc.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3284 | `rackSameStructure(const GraphDesc &a, const GraphDesc &b)` |  |  |
| 3295 | `rackSendConv(const RackGraph &r, int k)` |  | conv_blobs, conv_builtin_ir, set_blob |
| 3304 | `rackSendVoiceMode()` |  | set_voice_mode, synth_config_glide_ms, synth_config_is_mono |
| 3312 | `rackLoad()` | Lock held. Loads g_rk->cur. | err_name, largest_free, load, rackSendConv, rackSendVoiceMode, rack_clear, set_blob, synth_config_voices |
| 3352 | `rackUpdateInPlace()` | Lock held. Posts what moved since the last graph; | rackSameStructure, rackSendConv, rackSendVoiceMode, set_blob, set_edge_depth, set_param, synth_config_voices |
| 3371 | `rackInit()` |  | alloc, arenaEngine, init, load, rackLoad, rack_clear, rack_insert, register_dx7_module +9 |
| 3416 | `audioRackEnter()` |  | load |
| 3420 | `audioHeapReport()` | Each engine heap's payload in use, its high water and its size: what the engine-management work sizes the shared memory from (structure/ENGINE_PLAN.md). |  |
| 3428 | `audioRackExit()` |  | audioRackAllNotesOff |
| 3430 | `audioRack()` |  |  |
| 3431 | `audioRackParams()` |  |  |
| 3433 | `audioRackApply()` |  | rackLoad, rackUpdateInPlace |
| 3441 | `audioRackTakeFull()` |  |  |
| 3444 | `audioArenaTestHold(size_t bytes)` | Test runner only: holds `bytes` of the arena (0 = gives them back), as other loaded instruments would. | alloc, free |
| 3453 | `audioRackTick()` |  | gc, rackLoad |
| 3463 | `audioRackNoteOn(uint8_t note, float vel)` |  | note_on |
| 3472 | `audioRackNoteOff(uint8_t note)` |  | millis, note_off |
| 3480 | `audioRackAllNotesOff()` |  | all_notes_off, millis |
| 3492 | `audio_osc_preview(int model, float timbre, float morph, float harm, int per...)` | The friend's engine_synth_osc_preview(), for his ui_graphs.c's draw_mi_preview() (ritual/core/audio.h): `n` samples of a Mutable Instruments model at a pitch... | mi_model_percussive, mi_render_preview |
| 3503 | `audioRackGraphStats(int *nodes, int *edges)` | The loaded rack graph's size (the test runner's "racknodes" / "rackedges"). | granAudioService |
| 3512 | `audioClockMs()` |  | load |
| 3516 | `t303DcBlock(q15 *L, q15 *R)` | The 303's DC blocker (~10 Hz high-pass): its pulse is not centred (a 93 % pulse averages 0.86 of full scale), so a narrow one (SQR's P2 at full, NAP, SQ2's P... |  |
| 3533 | `mixPeakKeep(int bus, int32_t pk)` | MODE_MASTER's mixer: a source's block scaled by its gain (Q12, 4096 = 0 dB; | load |
| 3538 | `mixBusScale(q15 *L, q15 *R, int bus, bool scale = true)` |  | load, mixPeakKeep |

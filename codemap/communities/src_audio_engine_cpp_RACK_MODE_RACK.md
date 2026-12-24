# src/audio_engine.cpp § RACK (MODE_RACK)

src/audio_engine.cpp, lines 3626-4054, 27 functions.

> The RitualMachine's module rack (ritual/, proposition 18): rack_t is pure data that main.cpp edits with ritual/core/rack.h; rack_graph_build() compiles it into a GraphDesc for a fifth Engine instance, played from the keyboard. Same rebuild rules as the friend's engine_synth.cpp: a changed structure or voice count reloads the graph (Engine::load swaps it at the next block), otherwise only the moved values are posted (set_param / set_edge_depth / set_blob). Created on the first entry into the mode, never before (its heap and graphs are all PSRAM). No sample bank: the rack's sampler module (SM) is not offered in MODE_RACK.

Calls into: [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (7), [ritual/core/rack.c](./ritual_core_rack_c.md) (6), [ritual/core/synth_config.c](./ritual_core_synth_config_c.md) (4), [src/felucca_host.c](./src_felucca_host_c.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [engine/modules/fx2_modules.cpp](./engine_modules_fx2_modules_cpp.md) (3), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (3), [engine/core/plan.cpp](./engine_core_plan_cpp.md) (1), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [engine/modules/synth_modules.cpp](./engine_modules_synth_modules_cpp.md) (1), [engine/modules/fx_modules.cpp](./engine_modules_fx_modules_cpp.md) (1), [engine/modules/strings_modules.cpp](./engine_modules_strings_modules_cpp.md) (1)

Called from: [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (35), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (34), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (14), [src/audio_engine.h](./src_audio_engine_h.md) (12), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (6), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (5), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (4), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (4), [src/project.inc](./src_project_inc.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/auto_rec.inc](./src_auto_rec_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3626 | `audioRackRoute()` | The GrvEP modes placed in the rack (2026-12-19, src/grv_mode_in.h): the buses taken out of the master mix into the rack's graph (bit 0 FM1, 1 DX7, 2 DRUMS, 3... | load |
| 3636 | `rackSameStructure(const GraphDesc &a, const GraphDesc &b)` |  |  |
| 3647 | `rackSendConv(const RackGraph &r, int k)` |  | conv_blobs, conv_builtin_ir, set_blob |
| 3656 | `rackSendVoiceMode()` |  | set_voice_mode, synth_config_glide_ms, synth_config_is_mono |
| 3664 | `rackLoad()` | Lock held. Loads g_rk->cur. | err_name, largest_free, load, rackSendConv, rackSendVoiceMode, rack_clear, set_blob, synth_config_voices |
| 3706 | `rackUpdateInPlace()` | Lock held. Posts what moved since the last graph; | rackSameStructure, rackSendConv, rackSendVoiceMode, set_blob, set_edge_depth, set_param, synth_config_voices |
| 3728 | `rackInit()` |  | alloc, arenaEngine, init, load, rackLoad, rack_clear, rack_insert, registerGrvDrive +15 |
| 3779 | `audioRackEnter()` |  | load |
| 3783 | `audioHeapReport()` | Each engine heap's payload in use, its high water and its size: what the engine-management work sizes the shared memory from (structure/ENGINE_PLAN.md). |  |
| 3791 | `audioRackExit()` |  | audioRackAllNotesOff |
| 3793 | `audioRack()` |  |  |
| 3794 | `audioRackParams()` |  |  |
| 3797 | `rackF1Sync()` | RACK's F1 (FM1 as a shared source, 2026-12-11): the first F1 module's instrument and knobs sent to the host's part 1 when they move. | audioFeAllOff, audioFeKnob, audioFeLoad, fe_inst_count, fe_inst_engine, fe_knob_range |
| 3819 | `audioRackApply()` |  | rackF1Sync, rackLoad, rackUpdateInPlace, rack_is_mode_module |
| 3845 | `audioRackTakeFull()` |  |  |
| 3848 | `audioArenaLargestFree()` | Test runner only: holds `bytes` of the arena (0 = gives them back), as other loaded instruments would. | largest_free |
| 3849 | `audioArenaTestHold(size_t bytes)` |  | alloc, free |
| 3858 | `audioRackTick()` |  | gc, rackLoad |
| 3868 | `audioRackNoteOn(uint8_t note, float vel)` |  | audioFeNoteOn, load, note_on |
| 3880 | `audioRackNoteOff(uint8_t note)` |  | audioFeNoteOff, load, millis, note_off |
| 3889 | `audioRackAllNotesOff()` |  | all_notes_off, audioFeAllOff, millis |
| 3902 | `audio_osc_preview(int model, float timbre, float morph, float harm, int per...)` | The friend's engine_synth_osc_preview(), for his ui_graphs.c's draw_mi_preview() (ritual/core/audio.h): `n` samples of a Mutable Instruments model at a pitch... | mi_model_percussive, mi_render_preview |
| 3913 | `audioRackGraphStats(int *nodes, int *edges)` | The loaded rack graph's size (the test runner's "racknodes" / "rackedges"). | granAudioService |
| 3922 | `audioClockMs()` |  | load |
| 3926 | `t303DcBlock(q15 *L, q15 *R)` | The 303's DC blocker (~10 Hz high-pass): its pulse is not centred (a 93 % pulse averages 0.86 of full scale), so a narrow one (SQR's P2 at full, NAP, SQ2's P... |  |
| 3945 | `mixPeakKeep(int bus, int32_t pk)` |  | load |
| 3951 | `mixBusScale(q15 *L, q15 *R, int bus, bool scale = true)` |  | load, mixPeakKeep |

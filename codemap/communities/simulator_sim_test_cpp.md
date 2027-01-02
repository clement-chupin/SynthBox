# simulator/sim_test.cpp

simulator/sim_test.cpp, lines 23-1854, 7 functions.

> Headless test runner: grvep_sim --test script.txt Runs the real firmware code (setup()/loop()) with no window and no sound card, on a virtual clock, and renders the audio itself through audioEngineRenderBlock() — the exact function the audio output (audio_out_miniaudio.c / audio_out_esp32.cpp) calls for every block it plays. Each script line is one command; see tests/sim/README.md. Exit code: 0 = every expect passed, 1 = at least one failed, 2 = script error.

Calls into: [src/modes/slicer.inc](./src_modes_slicer_inc.md) (71), [src/modes/micro.inc](./src_modes_micro_inc.md) (57), [src/modes/param.inc](./src_modes_param_inc.md) (47), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (46), [src/modes/photo.inc](./src_modes_photo_inc.md) (32), [src/modes/grain.inc](./src_modes_grain_inc.md) (30), [src/modes/gene.inc](./src_modes_gene_inc.md) (27), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (26), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (26), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (24), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (24), [src/modes/transfer.inc](./src_modes_transfer_inc.md) (23)

Called from: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (2), [felucca/src/eng_phase.c](./felucca_src_eng_phase_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 23 | `simMkdir(const char* p, int)` | (Windows: no mode) |  |
| 25 | `simMkdir(const char* p, int m)` |  | audioAcouCap, audioAcouSounding, audioArenaLargestFree, audioArenaTestHold, audioDualCoreSet, audioDxVoiceCap, audioDxVoicesActive, audioEngineRenderBlock +96 |
| 273 | `wavHeader(FILE* f, uint32_t frames)` |  |  |
| 283 | `wavStop()` |  | audioInputBlock, wavHeader |
| 314 | `filmFrame()` | "film DIR FPS" (2026-12-05, the presentation videos, tools/anim/): every 1/FPS s of virtual time, the screen in its colours (DIR/sNNNNN.ppm) and a line of DI... | colPixelRgb, hwv2ButtonHeld, hwv2EncPushHeld, hwv2EncTotal, hwv2FnHeld, hwv2KnobPos, hwv2PadHeld |
| 344 | `step()` |  | abs, audioAcouCap, audioAcouSounding, audioArenaLargestFree, audioArenaTestHold, audioDualCoreSet, audioDxVoiceCap, audioDxVoicesActive +116 |
| 1799 | `simTestMain(const char* path)` |  | audioHeapReport, audioOutEqTestOff, run, setup, wavStop |

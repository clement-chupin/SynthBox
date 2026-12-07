# simulator/sim_test.cpp

simulator/sim_test.cpp, lines 212-1245, 5 functions.

> Headless test runner: grvep_sim --test script.txt Runs the real firmware code (setup()/loop()) with no window and no sound card, on a virtual clock, and renders the audio itself through audioEngineRenderBlock() — the exact function the audio output (audio_out_miniaudio.c / audio_out_esp32.cpp) calls for every block it plays. Each script line is one command; see tests/sim/README.md. Exit code: 0 = every expect passed, 1 = at least one failed, 2 = script error.

Calls into: [src/modes/micro.inc](./src_modes_micro_inc.md) (35), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (25), [src/modes/param.inc](./src_modes_param_inc.md) (21), [src/modes/dj.inc](./src_modes_dj_inc.md) (19), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (18), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (18), [src/modes/duo.inc](./src_modes_duo_inc.md) (18), [src/modes/metal.inc](./src_modes_metal_inc.md) (10), [src/modes/loop.inc](./src_modes_loop_inc.md) (9), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (9), [src/project.inc](./src_project_inc.md) (8), [src/modes/machine.inc](./src_modes_machine_inc.md) (7)

Called from: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (2), [felucca/src/eng_phase.c](./felucca_src_eng_phase_c.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 212 | `wavHeader(FILE* f, uint32_t frames)` |  |  |
| 222 | `wavStop()` |  | audioInputBlock, wavHeader |
| 249 | `filmFrame()` | "film DIR FPS" (2026-12-05, the presentation videos, tools/anim/): every 1/FPS s of virtual time, the screen in its colours (DIR/sNNNNN.ppm) and a line of DI... | colPixel, hwv2ButtonHeld, hwv2EncPushHeld, hwv2EncTotal, hwv2FnHeld, hwv2KnobPos, hwv2PadHeld |
| 277 | `step()` |  | abs, audioArenaTestHold, audioDualCoreSet, audioEngineRenderBlock, audioFeGovernTestLoad, audioFeVoiceCap, audioInputBlock, audioKeysWhole +58 |
| 1192 | `simTestMain(const char* path)` |  | audioHeapReport, run, setup, wavStop |

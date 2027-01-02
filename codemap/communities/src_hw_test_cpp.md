# src/hw_test.cpp

src/hw_test.cpp, lines 191-1091, 7 functions.

> The USB test bridge (GRVEP_HW_TEST, the owner 2026-11-22: "fais en sorte de pouvoir tester par toi-même via l'usb le clavier ... un peu comme tester avec le simulateur, mais directement sur la plateforme hardware"). tools/hw_test.py plays a tests/sim script on the board: it sends one command a line on the serial port, "T> VERB ARGS", and reads one answer, "T< ok [VALUE]" or "T< err WHY" ("T> #N ..." is answered "T< #N ...": an answer is matched to its command; the rest of the port's output, the [AUDIO] lines..., is left alone). The verbs call the simulator runner's own entry points (main.cpp's simt*: the real code paths; a key goes through the keyboard task, kbdInject()), on loop()'s task where the physical inputs are handled. Timing (wait, tap, a slow turn) stays on the computer's side.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (57), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (37), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (33), [src/modes/photo.inc](./src_modes_photo_inc.md) (28), [src/modes/gene.inc](./src_modes_gene_inc.md) (26), [src/modes/micro.inc](./src_modes_micro_inc.md) (18), [src/modes/duo.inc](./src_modes_duo_inc.md) (18), [src/modes/dj.inc](./src_modes_dj_inc.md) (17), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (16), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (14), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (14), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (13)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (4), [include/img_fit.h](./include_img_fit_h.md) (3), [engine/core/engine.cpp](./engine_core_engine_cpp.md) (3), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (2), [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (2), [src/main.cpp § GLOBALS](./src_main_cpp_GLOBALS.md) (1), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 191 | `reply(const char* fmt, ...)` |  |  |
| 199 | `endSession()` |  | audioTestMute, hwv2InEncPush, hwv2InFn, hwv2InPad, hwv2TestKnob, simtFrzMode, simtMonoOut, simtUiKeep |
| 219 | `metric(const char* w, double& v)` | A metric by the runner's name; | audioAcouCap, audioAcouCostUs, audioAcouSounding, audioArenaLargestFree, audioCmdDrops, audioDualCore, audioDxVoiceCap, audioDxVoicesActive +56 |
| 621 | `split(char* s, char** a, int max)` |  |  |
| 626 | `run(char* line)` |  | audioDualCoreSet, audioFeSplitTake, audioProfTake, audioSSCloseFiles, audioSmpReadCost, audioSmpReads, audioSmpUnderruns, audioTestMeasure +52 |
| 1064 | `hwTestSession()` | (tracks.inc: nothing of the owner's written during a test) |  |
| 1067 | `hwTestPoll()` | Each loop() pass: the port's pending characters, one command a line (only the lines starting with "T> "). | endSession, millis, run |

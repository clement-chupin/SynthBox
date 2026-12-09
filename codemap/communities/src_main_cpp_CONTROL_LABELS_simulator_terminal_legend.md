# src/main.cpp § CONTROL LABELS (simulator/terminal legend)

src/main.cpp, lines 7419-7923, 17 functions.

> P1 (pots[0]) and P3 (pots[2]) are Volume and BPM for every mode without exception (see loop(): "Pot 0 = Volume (always)" / "Pot 2 (P3) = BPM (global, always)", both applied unconditionally before the per-mode switch even runs) — always printed as such below. Everything else is mode-specific and catalogued here per-mode instead of duplicating a separate label table in the simulator: the simulator has no font renderer to draw on-screen text with anyway, so this legend is meant to be read off the terminal/debug console it already prints to (see winOpenDebugConsole() on Windows) — one source of truth (this switch mirrors the actual pot/button dispatch

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (20), [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (13), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (13), [src/felucca_host.c](./src_felucca_host_c.md) (13), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (9), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (9), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (6), [include/grv_color.h](./include_grv_color_h.md) (6), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (5), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (4), [ritual/core/synth_config.h](./ritual_core_synth_config_h.md) (3)

Called from: [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (36), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (9), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (5), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (5), [src/modes/life.inc](./src_modes_life_inc.md) (5), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (5), [src/modes/machine.inc](./src_modes_machine_inc.md) (5), [src/modes/metal.inc](./src_modes_metal_inc.md) (5), [src/modes/siren.inc](./src_modes_siren_inc.md) (5), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (4), [src/modes/beat.inc](./src_modes_beat_inc.md) (4), [src/modes/dj.inc](./src_modes_dj_inc.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 7419 | `fxParamName(uint8_t p)` | Real parameter name of the currently-selected FX's slot p (0-3), matching exactly what the pot-dispatch code itself checks (fxList[fxSelected].paramNames[p])... |  |
| 7423 | `anyFxActive()` |  |  |
| 7430 | `rackDrawModule(const rack_t *r, int sel)` | MODE_RACK's lower half: the selected module's picture, drawn by the friend's ui_graphs.c (his dispatch, ui_draw.c's page graph), and its modulation. | draw_algo, draw_comb, draw_eg_graph, draw_engine_preview, draw_env, draw_filter, draw_fx_module, draw_mi_preview +12 |
| 7486 | `rackDrawSynth(const rack_t *r)` | The module menu (B3): the families as tabs (JX), the chosen family's modules as a list (JY). | audioRackParams, draw_algo, draw_env, gui_rect, synth_type_is_fm |
| 7498 | `rackDrawMenu(const rack_t *r)` |  | rackMenuFams, rackMenuItems, rack_type_code, rack_type_name |
| 7534 | `rackNormalizeParaEnv(rack_t *r)` | MODE_RACK helpers that need the pots (see RACK STATE above) A heavy FX (delay, reverb...) always runs once on the sum of a branch's voices. | rack_shared_start |
| 7540 | `rackPotsPickup()` |  |  |
| 7543 | `rackLoadPreset(int i)` | Replaces the whole rack with factory rack `i`, keeping the GENERAL settings (voices, volume...); | audioRack, audioRackAllNotesOff, audioRackApply, free, msgShow, rackNormalizeParaEnv, rackPotsPickup, smpBigAlloc |
| 7562 | `rackSetType(uint8_t type)` | The rack's synth type (SYNTH_FM / SYNTH_STRINGS / SYNTH_MODULAR, proposition 08): a reload; | audioRack, audioRackAllNotesOff, audioRackApply, msgShow, potPopupReset, qRackFmMax, qRackStrMax, rackPotsPickup +3 |
| 7577 | `rackInsertPicked()` |  | audioRack, audioRackApply, ctrlLabelsForLogical, mixPotName, msgShow, rackLoadPreset, rackNormalizeParaEnv, rackPotsPickup +6 |
| 7608 | `ctrlLabelsFor(AppMode m)` | The labels by physical button (btnMap()). | btnMap, ctrlLabelsForLogical |
| 7615 | `ctrlLabelsForLogical(AppMode m)` |  | anyFxActive, audioRack, fe_inst_engine, fe_knob_label, fm1IsKit, fm1Kit, fxParamName, mixPotName +7 |
| 7817 | `drumScreenColors(uint8_t sp, int curStep, bool rec)` | DRUMS / TRIG's screen colours: the 16 steps in the picked part's colour, the playing one white; | colRect |
| 7825 | `drawBtnRow(AppMode m, int y)` |  | ctrlLabelsFor |
| 7853 | `updateSimCtrlLabels(AppMode m)` | Same-process mirror for the simulator's on-screen pot/button labels (see sim_window.cpp) — reads this struct directly rather than re-parsing the terminal pri... | ctrlLabelsFor |
| 7863 | `printCtrlLabels(AppMode m)` |  | ctrlLabelsFor, updateSimCtrlLabels |
| 7886 | `ambApplyPreset(uint8_t idx)` | Pushes one of config.h's kAmbientPresets[] into the live amb* state + the audio engine — mirrors mod2AlgoApply()'s reset-then-push shape. | audioModularSetEnvelope, audioModularSetFilter, audioModularSetTable, audioModularSetWtPos, drawScreen, feluAlgoApply, mod2AlgoApply, presetApply |

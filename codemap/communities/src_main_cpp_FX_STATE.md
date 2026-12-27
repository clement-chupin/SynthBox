# src/main.cpp § FX STATE

src/main.cpp, lines 4682-4906, 22 functions.

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (10), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (5), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (4), [src/felucca_host.c](./src_felucca_host_c.md) (2), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/main.cpp](./src_main_cpp.md) (1)

Called from: [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (21), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (19), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/modes/fxlib.inc](./src_modes_fxlib_inc.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (5), [src/project.inc](./src_project_inc.md) (4), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (1), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4682 | `fxLibOf(int c)` | F3's 16 cells: a library index each (column-major as the keys: cell = (3 - row) + (7 - col) * 4), kept in the settings (g_set.fxGrid). |  |
| 4683 | `fxIsRand(int c)` |  | fxLibOf |
| 4685 | `fxCellParams(int c, uint8_t* out)` | The values a cell's pages show: the module's, in rack.c's order (a filter's envelope left out: no note on the master). | fxLibOf, rackMpOrder |
| 4697 | `fxCellPages(int c)` |  | fxCellParams |
| 4698 | `fxCellMp(int c, int k)` | the value at K1+k of the page shown: its index in s.v[], -1 none | fxCellParams |
| 4703 | `fxCellEnumN(int c, int k)` | an enum's count (0: continuous) | fxCellMp, rackEnumCount, rack_mparam_is_continuous |
| 4708 | `fxCellLoadPage(int c)` | fxList[c] <- the page's names and values | fxCellMp, rackParamNorm, rack_mparam_label |
| 4717 | `fxCellStore(int c)` | the page's values (fxList[c].params, 0..1) -> the module's | dlSyncEdited, fxCellEnumN, fxCellLoadPage, fxCellMp, rack_mparam_set_norm |
| 4735 | `fxCellSetLib(int c, int lib)` | a module of the library in cell c, at its factory values, page 1 (off: the caller) | fxCellLoadPage, rack_mparam_count, rack_mparam_reset |
| 4745 | `fxCellReset(int c)` | B3: the module's factory values, the page kept | fxCellLoadPage, rack_mparam_count, rack_mparam_reset |
| 4750 | `fxCellsInit()` | setup(), after the settings: each cell its module | fxCellSetLib |
| 4753 | `fxLibFormat(int c, int k, char* out, size_t n)` | the page's value K1+k as the rack writes it ("2.0kHz", "Stut") | fxCellEnumN, fxCellMp, rack_mparam_format, rack_mparam_set_norm |
| 4764 | `fxCellName(uint8_t c)` | The cell's label on the grid: its module's name (FILT shows its type: LP, HP...; | rack_mparam_format |
| 4775 | `fxCellOnOf(int lib)` | The first cell on holding that module of the library (-1: none) | fxLibOf |
| 4782 | `fxRandU()` | ---- RAND (the library's 16th, 2026-12-19, the owner: "un FX Rand, qui vient avec un paramètre de probabilité, et un paramêtre d'amplitude, modifier aléatoir... |  |
| 4785 | `fxRandSource(float& prob, float& ampl)` | RAND's values (2026-12-23: a cell of the grid or a RACK module, "aussi dans RACK"): the punch's RAND held, else the first RAND cell on, else the current rack... | audioRack, fxCellOnOf |
| 4795 | `fxRandRoll()` |  | fxRandSource, fxRandU |
| 4800 | `fxRandOff()` | -Ampl..+Ampl | fxRandU |
| 4801 | `fxRandHit(float& vel, float& semi, float& decMul)` |  | fxRandOff, fxRandRoll |
| 4810 | `fxRandFm(uint8_t t)` |  | audioDxKnobRange, audioFeKnobValue, audioFeKnobsPlay, fe_inst_engine, fe_knob_range, fxRandOff, fxRandRoll, fxRandSource +2 |
| 4832 | `fxMenuHasOctave()` | The RACK's octave (it has no button for it: B4 deletes a module) — JY while its FX menu is open (it used to be the grid's two spare cells, OCT- / OCT+, gone ... |  |
| 4863 | `fxIdx(const FxEffect &e, int p, int n)` |  |  |

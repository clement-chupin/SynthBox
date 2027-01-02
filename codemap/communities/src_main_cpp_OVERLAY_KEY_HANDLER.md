# src/main.cpp § OVERLAY KEY HANDLER

src/main.cpp, lines 8932-9301, 14 functions.

Calls into: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (17), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (9), [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](./src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) (7), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (5), [ritual/core/rack.c](./ritual_core_rack_c.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (3), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (3), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/modes/fxlib.inc](./src_modes_fxlib_inc.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8932 | `fxLoadMax()` |  | qFxLoadMax |
| 8938 | `fxMonoScale(uint8_t lib)` | MONO (PARAM's CANAUX, 2026-12-27): these compute one side then (a mono pair's left instance: FILTER / SAT / COMB; |  |
| 8943 | `overlayFxToggle(uint8_t opt)` | A cell of F3's grid on / off (its module made / freed by applyFxEffect()), refused past the CPU's budget. | applyFxEffect, audioLoad, fxLibOf, fxLoadMax, fxMonoScale, fxOrderAdd, fxOrderRemove, msgShow |
| 8961 | `fxSysToggle(uint8_t opt)` | A built-in FX on / off (R1-R3's macros): the same budget. | applyAllFx, audioFxBenchRun, audioFxBenchStartOutput, audioLoad, fxLoadMax, fxOrderAdd, fxOrderRemove, msgShow |
| 8984 | `fxBenchOne(const char *label)` | The FX benchmark (build flag GRVEP_FX_BENCH; | audioFxBenchRun |
| 8990 | `fxBenchSet(int i, bool on)` |  | applyFxSys, fxOrderAdd, fxOrderRemove |
| 8996 | `fxBenchRun()` |  | applyFxSys, audioFxBenchStartOutput, fxBenchOne, fxBenchSet |
| 9030 | `fxModFirstParam(uint8_t c)` | The FX grid's "long press" action: open the automation editor, activating the FX first if it wasn't already on — a long-press on an inactive slot is a single... | fxCellMp, fxCellParams, rack_mparam_is_continuous |
| 9039 | `fxModStepParam(uint8_t c, uint8_t cur, int d)` | The automation's next / previous continuous value of the cell's module (JX, K4 in FX > LFO). | fxCellParams, rack_mparam_is_continuous |
| 9048 | `overlayFxEnterAutomation(uint8_t opt)` |  | fxModFirstParam, modSlotFindFxParam, overlayFxToggle |
| 9063 | `overlayFxKeyRelease(uint8_t row, uint8_t col)` | Called on key RELEASE (not press) while OVERLAY_FX is open, from the key-event loop — performs the deferred short-click toggle if the long-press threshold wa... | millis, overlayFxToggle, resetFxLfo |
| 9085 | `overlayFxPunchKeyRelease(uint8_t row, uint8_t col)` | Called on key RELEASE while OVERLAY_FX_PUNCH is open — momentary, not deferred like OVERLAY_FX's own long-press/double-click handling above: the effect is al... | fxPunchRevert, overlayKeyPress |
| 9094 | `overlayKeyEvent(uint8_t row, uint8_t col, bool pressed)` | The key-event side of an open overlay (loop() and the test runner's "key"): bottom-row keys select options, other rows close it. | overlayFxKeyRelease, overlayFxPunchKeyRelease, overlayKeyPress |
| 9106 | `overlayKeyPress(uint8_t row, uint8_t col)` |  | audioAllNotesOff, audioClearAllKeys, audioLoadKey, audioSetEnvelope, audioSetShape, audioT303Params, audioT303PitchBend, fxPunchApply +9 |

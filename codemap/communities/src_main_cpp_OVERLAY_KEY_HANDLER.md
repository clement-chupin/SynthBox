# src/main.cpp § OVERLAY KEY HANDLER

src/main.cpp, lines 9402-9795, 9 functions.

Calls into: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (15), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (9), [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](./src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) (6), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (6), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (3), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (1), [src/main.cpp § DJ MODE](./src_main_cpp_DJ_MODE.md) (1), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1)

Called from: [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (5), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/modes/mod.inc](./src_modes_mod_inc.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9402 | `overlayFxToggle(uint8_t opt)` | In fxList[]'s order: measured on the board on 2026-11-17 (the audio load each FX added, one after the other, under a held FM1 chord, the DAC muted), +10 %; | applyAllFx, audioFxBenchRun, audioFxBenchStartOutput, audioLoad, fxOrderAdd, fxOrderRemove, msgShow, qFxLoadMax |
| 9438 | `fxBenchOne(const char *label)` | The FX benchmark (build flag GRVEP_FX_BENCH; | audioFxBenchRun |
| 9444 | `fxBenchSet(int i, bool on)` |  | applyFxEffect, fxOrderAdd, fxOrderRemove |
| 9450 | `fxBenchRun()` |  | applyFxEffect, audioFxBenchStartOutput, fxBenchOne, fxBenchSet |
| 9483 | `overlayFxEnterAutomation(uint8_t opt)` | The FX grid's "long press" action: open the automation editor, activating the FX first if it wasn't already on — a long-press on an inactive slot is a single... | modSlotFindFxParam, overlayFxToggle |
| 9498 | `overlayFxKeyRelease(uint8_t row, uint8_t col)` | Called on key RELEASE (not press) while OVERLAY_FX is open, from the key-event loop — performs the deferred short-click toggle if the long-press threshold wa... | millis, overlayFxToggle, resetFxLfo |
| 9520 | `overlayFxPunchKeyRelease(uint8_t row, uint8_t col)` | Called on key RELEASE while OVERLAY_FX_PUNCH is open — momentary, not deferred like OVERLAY_FX's own long-press/double-click handling above: the effect is al... | fxPunchRevert, overlayKeyPress |
| 9529 | `overlayKeyEvent(uint8_t row, uint8_t col, bool pressed)` | The key-event side of an open overlay (loop() and the test runner's "key"): bottom-row keys select options, other rows close it. | overlayFxKeyRelease, overlayFxPunchKeyRelease, overlayKeyPress |
| 9541 | `overlayKeyPress(uint8_t row, uint8_t col)` |  | applyAllFx, audioAllNotesOff, audioClearAllKeys, audioLoadKey, audioSetEnvelope, audioSetShape, audioT303Params, audioT303PitchBend +15 |

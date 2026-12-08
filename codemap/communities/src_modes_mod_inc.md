# src/modes/mod.inc

src/modes/mod.inc, lines 43-240, 19 functions.

> MODE_MOD: modulated FX on whatever plays (2026-12-01, the owner: "un mode MOD composé de FX modulant le son actuellement joué", from Overtone's modulation: LFOs, step modulators and random loops on any parameter). 16 recipes on the 4 x 4, each one of the master FX grid's FX (fxList[]) with an LFO on one of its parameters, synced to the tempo: a key switches its recipe on / off (4 at once: gModSlots[6..9], MOD's own, the FX automation keeps 0-3). Switching one on turns its FX on with the recipe's settings (refused like any FX when the CPU is short), off again when no recipe uses it. They keep running when the mode is left: the FX are the master's, on every mode's sound. K1 PROFONDEUR  K2 VITESSE (1/16 .. 4 bars)  K3 FORME (SINUS TRI CARRE HASARD DEJA VU)  K4 CENTRE (the parameter's base): the recipe touched last. B1 (HWV2) all off, B2 the LFOs back in phase (also at each bar's start wh...

Calls into: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (4), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (3), [include/grv_color.h](./include_grv_color_h.md) (3), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp](./src_main_cpp.md) (2), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/Leds.cpp](./src_Leds_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `moInit()` |  |  |
| 48 | `moActiveCount()` |  |  |
| 49 | `moSlotSync(int i)` | the recipe's state into its modulation slot |  |
| 56 | `moOff(int i)` |  | overlayFxToggle |
| 67 | `moOn(int i)` |  | moSlotSync, msgShow, overlayFxToggle |
| 90 | `moAllOff()` |  | moOff |
| 91 | `moResync()` |  |  |
| 94 | `moLabels()` |  | fxParamName |
| 99 | `moEnter(uint8_t prev)` |  | moInit |
| 100 | `moButton(uint8_t btn, bool pressed)` |  |  |
| 101 | `moModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (hwv2ModeBtn()) | moAllOff, moResync, msgShow |
| 106 | `moKey(uint8_t row, uint8_t col, bool pressed)` |  | millis, moInit, moOff, moOn |
| 114 | `moFmt(int k, char* o, size_t n, float* norm)` |  | fmtFloat, fxEnumName, potEnum |
| 129 | `moPotLive(int i, char* out, size_t n, float* norm)` |  | moFmt, moInit |
| 130 | `moPots()` |  | applyFxEffect, applyFxPots, grvClamp, moFmt, moInit, moSlotSync, potAcc, potPopupShow |
| 163 | `moTick()` |  | moInit, moResync, moSlotSync |
| 170 | `moDraw(char* buf, size_t bufN)` |  | colRect, moActiveCount, moFmt, moInit, modWaveformSample |
| 216 | `moLeds()` |  | crdToIdx, millis |
| 233 | `simtMod(int k)` | The runner's metrics (simtMod()): 0 recipes on, 1 the picked one (1-based), 2 its depth (%), 3 its speed index, 4 its shape, 5 its FX on | moActiveCount, moInit |

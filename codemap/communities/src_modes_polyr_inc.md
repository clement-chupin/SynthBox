# src/modes/polyr.inc

src/modes/polyr.inc, lines 61-584, 53 functions.

> MODE_POLYR ("POLY"): DRUMS2 with a length and a time base per drum (2026-12-09, the owner: "un système de drums multi tempo, que le kick soit sur 8 temps, le clap sur 7, un hihat sur 11 [...] un mode dédié, dérivé de DRUMS2, mais avec la possibilité d'avoir un nombre de tempo différents pour chaque éléments"). DRUMS's 16 drums as DRUMS2 had them (0-7 METAL's first eight on the METAL engine's pads 24..31, their own patches; 8-15 DRUMS's), its keys, alterations, steps' own settings, banks (F4), patterns (encoder B), REC. What is new: each drum of a pattern has - its LENGTH, 1..16 steps: it loops on it alone (polymeter: 8 against 7 against 11 meet again after 616 steps); - its BASE, a step's note value: 1/32 1/16 1/8 1/4 1/2, or 1 / 2 / 4 bars a step (the owner simplified the list on 2026-12-09);

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (17), [src/main.cpp](./src_main_cpp.md) (13), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (10), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (6), [include/grv_color.h](./include_grv_color_h.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (4), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (3), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (3), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (3), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (13), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (8), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/project.inc](./src_project_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 61 | `pyIsMetal(uint8_t pad)` |  |  |
| 62 | `pyOn(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 63 | `pyAlt(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 64 | `pySetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a)` |  |  |
| 65 | `pyLenOf(uint8_t pad)` |  |  |
| 66 | `pyLen()` |  | pyLenOf |
| 67 | `pyPages()` |  | pyLen |
| 68 | `pySendPad(uint8_t i)` |  | audioMetalSetPad |
| 69 | `pyResetIdx()` |  |  |
| 70 | `pyEucCount(uint8_t pat, uint8_t pad)` |  | pyOn |
| 72 | `pyEuclid(uint8_t pat, uint8_t pad, int k, int rot)` | k hits evenly over n steps, the first on step 1 (Bresenham), rotated by rot |  |
| 83 | `pyEnsure()` |  | audioModeMem, mtFactoryPatch, pyEuclid, pyResetIdx, pySendPad |
| 108 | `pyHasLock(uint8_t pat, uint8_t pad, uint8_t step)` |  |  |
| 112 | `pyLkVal(int k, const int8_t* l)` |  |  |
| 113 | `pyHit(uint8_t pad, float vel, float semi = 0.0f, float decMul =...)` |  | audioMetalHit, grvClamp, millis, playDrum, pyIsMetal |
| 123 | `pyStepMs(uint8_t pad)` | a step of this drum in ms (DBL's second hit, half of it, later) | bpmF, max, pyLenOf |
| 128 | `pyHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float de...)` |  | millis, pyHit, pyStepMs, random |
| 140 | `pyHitStep(uint8_t pad, uint8_t step)` |  | pyAlt, pyHitAlt, pyLkVal |
| 147 | `pyPos(uint32_t frac)` | The pattern's position in 1/1024ths of a 16th (frac: the 16th's part elapsed, 0..1023) -> a drum's step index since the start. |  |
| 148 | `pyIdx(uint8_t pad, int64_t pos)` |  | pyLenOf |
| 153 | `pyAdvance(uint32_t frac)` |  | max, pyHitStep, pyIdx, pyLenOf, pyOn, pyPos |
| 164 | `pyStepTick()` | the shared step block (loop()), at each new drum2Step | pyAdvance, pyPages, pyResetIdx |
| 174 | `pyLoopTick()` | loop(), every mode: the steps between the 16ths, DBL's 2nd hits | bpmF, grvClamp, millis, pyAdvance, pyHit |
| 186 | `pyQueue(uint8_t pat)` |  | bigPopupShow, pyPages, pyResetIdx |
| 192 | `pyPatStep(int d)` |  | pyEnsure, pyQueue |
| 193 | `pyCurPat()` |  |  |
| 194 | `pyPatClear()` |  | msgShow |
| 204 | `pyPageNext()` |  | bigPopupShow, pyPages |
| 210 | `pySndPages()` | B3: RYTHME, then the sound's pages (METAL's five / DRUMS's SON) | pyIsMetal |
| 211 | `pySndLabel()` |  | pyIsMetal |
| 212 | `pySndNext()` |  | potPopupShow, pySndLabel, pySndPages |
| 213 | `pyPick(uint8_t pad)` |  | pyPages, pySndPages |
| 214 | `pyBankFlip()` |  | bigPopupShow, pyIsMetal, pyPick |
| 218 | `pyAltPopup(uint8_t a, const char* what)` |  | bigPopupShow |
| 219 | `pyFirstHeld()` |  |  |
| 223 | `pyRotate(uint8_t pad, int m)` | a drum's steps (and their settings) rotated by m within its length | pyLenOf |
| 231 | `pyRyFmt(int k, char* o, size_t n, float* norm)` |  | potEnum, pyEucCount, pyLenOf |
| 240 | `pyRyEdit(int k, int m)` |  | grvClamp, min, pyEucCount, pyEuclid, pyIdx, pyLenOf, pyPages, pyPos +1 |
| 256 | `pyLabels()` |  | fxParamName, pyIsMetal |
| 265 | `pyEnter(uint8_t prev)` |  | pyEnsure, pyPick |
| 266 | `pyExit(uint8_t next)` |  |  |
| 267 | `pyButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank | msgShow, pyBankFlip |
| 277 | `pyModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the steps' page (hidden at 8 steps or less), the drums' 2nd function (the alterations), RYTHME / the sound's pages | hwv2Page, hwv2SetPage, pyPageNext, pyPages, pySndLabel, pySndNext |
| 290 | `pyKey(uint8_t row, uint8_t col, bool pressed)` |  | bigPopupShow, bpmF, grvClamp, millis, pyAlt, pyAltPopup, pyEnsure, pyFirstHeld +10 |
| 351 | `pyFmt(int k, char* o, size_t n, float* norm)` |  | mtFmtP, pyIsMetal, pyRyFmt |
| 362 | `pyLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` |  | pyLkVal |
| 368 | `pyPotLive(int i, char* out, size_t n, float* norm)` |  | pyFirstHeld, pyFmt, pyLkFmt |
| 379 | `pyPots()` | K1-K4's values are on the screen: no pop-up for them | applyFxPots, grvClamp, mtEditP, potAcc, pyEnsure, pyIsMetal, pyLen, pyLkVal +2 |
| 421 | `pyTick()` |  | fm1ClearAskOpen, joyUnderHold, pyPatStep |
| 438 | `pyDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, max, millis, min, pyEnsure, pyEucCount, pyFirstHeld +7 |
| 523 | `pyPadUsed(uint8_t pad)` |  | pyLenOf, pyOn |
| 527 | `pyLeds()` |  | crdToIdx, millis, pyAlt, pyHasLock, pyLen, pyOn, pyPadUsed |
| 565 | `simtPoly(int k)` | The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 its length, 4 its base (kPyRate's index), 5 its DECALAGE, 6 the... | pyEnsure, pyEucCount, pyLen |

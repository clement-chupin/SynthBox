# src/modes/drums2.inc

src/modes/drums2.inc, lines 51-527, 43 functions.

> MODE_DRUMS2: DRUMS and METAL in one drum machine (2026-12-08, the owner: "un mode DRUMS2, qui viendra fusionner les 2 modes DRUMS et METAL [...] Fusionne le plus naturellement possible les différents éléments des 2 modes"). 16 drums: 0-7 METAL's first eight (KICK RIM SNARE CLAP SNARE2 LOWTOM CL.HH FL.TOM, SOPHIE's FM percussion: their own patches on the METAL engine's pads 16..23, so METAL's kit stays its own), 8-15 DRUMS's eight (KK1 SN1 CHH OHH ZAP SWP BLP RIS, playDrum(): their pitch, decay, level). Two banks of 8 on the pad keys: F4 switches METAL <-> DRUMS (the same place in the other bank picked). The keys (FOLD): the top two rows = 8 steps of the picked drum's pattern, B1 the next 8 (a pattern of 8 / 16 / 32 / 64 steps: F2 held + JY up x2, down /2, as every sequencer); the bottom two = the bank's 8 drums (a key plays its drum with its armed alteration and picks it),

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (14), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (14), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp](./src_main_cpp.md) (5), [src/modes/metal.inc](./src_modes_metal_inc.md) (3), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (3), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (3), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (2), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (16), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (10), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [src/project.inc](./src_project_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 51 | `dxIsMetal(uint8_t pad)` |  |  |
| 52 | `dxOn(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 53 | `dxAlt(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 54 | `dxSetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a)` |  |  |
| 55 | `dxLen()` |  |  |
| 56 | `dxPages()` |  | dxLen |
| 57 | `dxSendPad(uint8_t i)` |  | audioMetalSetPad |
| 59 | `dxEnsure()` |  | dxSendPad, mtFactoryPatch, smpBigAlloc |
| 80 | `dxHasLock(uint8_t pat, uint8_t pad, uint8_t step)` |  |  |
| 84 | `dxLkVal(int k, const int8_t* l)` | (the drum's: +0, x1, 85 %) |  |
| 86 | `dxHit(uint8_t pad, float vel, float semi = 0.0f, float decMul =...)` | One hit: vel 0..1 (85 % = a step's own level unset), semi / decMul from the step (and the alterations), the joystick's on top. | audioMetalHit, dxIsMetal, millis, playDrum |
| 96 | `dxHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float de...)` | With its alteration (DRUMS's): 50% one time in two, RND a pitch +-12 at random, DBL a 2nd hit half a step later. | bpmF, dxHit, millis, random |
| 109 | `dxHitStep(uint8_t pad, uint8_t step)` |  | dxAlt, dxHitAlt, dxLkVal |
| 115 | `dxStepTick()` | the shared step block (loop()), at each new drum2Step | dxHitStep, dxLen, dxOn, dxPages |
| 126 | `dxLoopTick()` | loop(), every mode: DBL's 2nd hits; the bars from the transport's start | dxHit, millis |
| 133 | `dxQueue(uint8_t pat)` |  | bigPopupShow, dxPages |
| 139 | `dxPatStep(int d)` |  | dxEnsure, dxQueue |
| 140 | `dxCurPat()` |  |  |
| 141 | `dxPatClear()` |  | msgShow |
| 151 | `dxLenChange(bool twice)` | x2: every drum twice as long, the new half a copy of the first (unless it still holds what a /2 hid: it comes back); | bigPopupShow, dxEnsure, dxHasLock, dxLen, dxPages, seqLenPopup |
| 170 | `dxPageNext()` | B1: the next 8 steps on the keys | bigPopupShow, dxPages |
| 176 | `dxSndPages()` | B3: the sound's next page (a DRUMS drum has one) | dxIsMetal |
| 177 | `dxSndLabel()` |  | dxIsMetal |
| 178 | `dxSndNext()` |  | dxSndLabel, dxSndPages, potPopupShow |
| 179 | `dxBankFlip()` |  | bigPopupShow, dxIsMetal, dxSndPages |
| 184 | `dxAltPopup(uint8_t a, const char* what)` |  | bigPopupShow |
| 185 | `dxFirstHeld()` |  |  |
| 188 | `dxLabels()` |  | dxIsMetal, fxParamName |
| 196 | `dxEnter(uint8_t prev)` |  | dxEnsure, dxPages, dxSndPages |
| 197 | `dxExit(uint8_t next)` |  |  |
| 198 | `dxButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank | dxBankFlip, msgShow |
| 208 | `dxModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the steps' page (hidden at 8 steps), the drums' 2nd function (the alterations), the sound's page | dxPageNext, dxPages, dxSndLabel, dxSndNext, hwv2Page, hwv2SetPage |
| 221 | `dxKey(uint8_t row, uint8_t col, bool pressed)` |  | bigPopupShow, bpmF, dxAlt, dxAltPopup, dxEnsure, dxFirstHeld, dxHitAlt, dxLen +5 |
| 279 | `dxFmt(int k, char* o, size_t n, float* norm)` | The picked drum's value k on its sound page, as shown, and its place in its range. | dxIsMetal, mtFmtP |
| 289 | `dxLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` |  | dxLkVal |
| 295 | `dxPotLive(int i, char* out, size_t n, float* norm)` |  | dxFirstHeld, dxFmt, dxLkFmt |
| 305 | `dxPots()` |  | applyFxPots, dxEnsure, dxFirstHeld, dxFmt, dxIsMetal, dxLkFmt, dxLkVal, dxSendPad +4 |
| 347 | `dxTick()` |  | dxPatStep, fm1ClearAskOpen, joyUnderHold, seqLenJoy |
| 366 | `dxGridRows()` |  | dxPages |
| 368 | `dxDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, dxAlt, dxEnsure, dxFirstHeld, dxFmt, dxGridRows, dxHasLock +7 |
| 461 | `dxPadUsed(uint8_t pad)` |  | dxLen, dxOn |
| 466 | `dxLeds()` |  | crdToIdx, dxAlt, dxHasLock, dxLen, dxOn, dxPadUsed, millis |
| 505 | `simtDrums2(int k)` | The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 the length, 4 the keys' page (1-based), 5 the sound's page, 6 t... | dxAlt, dxEnsure, dxHasLock, dxIsMetal, dxLen, dxLkVal, dxOn |

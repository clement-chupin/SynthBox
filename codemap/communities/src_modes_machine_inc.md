# src/modes/machine.inc

src/modes/machine.inc, lines 33-317, 26 functions.

> MODE_MACHINE: drums synthesized from scratch, three families (analog, FM, physical models), after Overtone's MACHINEDRUM machine (2026-12-01, the owner: "je veux ajouter de OVERTONE un mode MACHINE"; its idea, none of its code). The sound is src/machine_dsp.inc (6 voices, the DRUMS bus); this mode is METAL's (src/modes/metal.inc) with the pads' MachinePatch: 16 pads (one model each at first: all 16), 16 steps, 8 patterns on the shared clock. Rows 0-1 the pads (B4 held + a pad of row 0: that pattern), rows 2-3 the picked pad's steps; B2 REC, B4 the next pattern; P2 (HWV2: B3) the page: SON (TUNE DECAY NIVEAU MODELE), TIMBRE (TON BRUIT PUNCH DRIVE). The joystick alone: JX the hits' pitch (+-12), JY their length.

Calls into: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (7), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/machine_dsp.inc](./src_machine_dsp_inc.md) (3), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (3), [src/main.cpp](./src_main_cpp.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (9), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (8), [src/hw_test.cpp](./src_hw_test_cpp.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [src/project.inc](./src_project_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 33 | `mcFactory()` | The factory kit: pad N = model N (all 16) |  |
| 52 | `mcSendPad(uint8_t p)` |  | audioMachineSetPad |
| 53 | `mcEnsure()` |  | mcFactory, mcSendPad, smpBigAlloc |
| 62 | `mcHit(uint8_t pad, float vel)` |  | audioMachineHit, millis |
| 69 | `mcLen()` |  |  |
| 70 | `mcLenChange(bool twice)` | x2 / /2 (8 <-> 16): the 2nd half a copy, or what a /2 hid | mcEnsure, mcLen, seqLenLimit, seqLenPopup |
| 82 | `mcStepTick()` | the shared step block (loop()), at each new drum2Step | mcHit, mcLen |
| 89 | `mcQueue(uint8_t pat)` |  | msgShow |
| 98 | `mcPatStep(int d)` |  | mcEnsure, mcQueue |
| 99 | `mcCurPat()` |  |  |
| 100 | `mcPatClear()` |  | msgShow |
| 106 | `mcPageLabel()` |  |  |
| 107 | `mcPageNext()` |  | potPopupShow |
| 110 | `mcLabels()` |  | fxParamName |
| 116 | `mcEnter(uint8_t prev)` |  | mcEnsure |
| 117 | `mcExit(uint8_t next)` |  |  |
| 118 | `mcButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the pattern | mcPatStep, msgShow |
| 127 | `mcKey(uint8_t row, uint8_t col, bool pressed)` |  | bpmF, mcEnsure, mcHit, mcLen, mcQueue, millis |
| 148 | `mcFmt(int k, char* o, size_t n, float* norm)` | The page's value k of the picked pad, as shown, and its place in its range (the pot popup's gauge). | potEnum |
| 161 | `mcPotLive(int i, char* out, size_t n, float* norm)` |  | mcFmt |
| 166 | `mcPots()` |  | applyFxPots, grvClamp, mcEnsure, mcFmt, mcSendPad, potAcc, potPopupShow |
| 197 | `mcTick()` |  | fm1ClearAskOpen, joyUnderHold, mcPatStep, seqLenJoy |
| 216 | `mcDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, mcEnsure, mcFmt, mcLen, millis |
| 273 | `mcPadUsed(uint8_t pad)` | the pad has a step on in the current pattern | mcLen |
| 277 | `mcLeds()` |  | crdToIdx, mcLen, mcPadUsed, millis |
| 305 | `simtMachine(int k)` | The runner's metrics (simtMachine()): 0 voices sounding, 1 the pattern (1-based), 2 the picked pad's steps on, 3 the page, 4 the picked pad (1-based), 5 REC,... | audioMachineSounding |

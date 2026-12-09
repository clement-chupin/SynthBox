# src/modes/metal.inc

src/modes/metal.inc, lines 51-464, 34 functions.

> MODE_METAL: SOPHIE's metallic FM percussion on 16 pads, played like SIREN / DRUMS (2026-12-01, the owner: "fais METAL", from Overtone's SOPHIE machine, itself Matt Estela's Sophie for Schwung, MIT). The sound is src/metal_sophie.inc (the port, 6 voices, on the DRUMS bus); here: the pads' patches (the original's factory kit), 8 patterns of 16 steps on the shared clock, the pages. Rows 0-1: the 16 pads (a key plays its pad and picks it; B4 held + a pad of row 0: that pattern); rows 2-3: the picked pad's 16 steps (row 3 = 1-8, as DRUMS). B2 REC (a pad played while playing is written on the nearest step), B4 the next pattern, FX as the other sequencers. P2 (HWV2: B3) = the page: SON (TUNE DECAY NIVEAU MODELE), FM (COULEUR METAL FEEDBACK SWEEP), GRAIN (CRUSH DRIVE M.DECAY FB MODE), FILTRE (CUTOFF RESO TYPE QUEUE), RING (TEMPS FEEDBACK MIX TON). The joystick alone: JX the hits' pitch (+-12),

Calls into: [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (8), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp](./src_main_cpp.md) (5), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (4), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (3), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (11), [src/hw_test.cpp](./src_hw_test_cpp.md) (10), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (9), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (3), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [src/auto_rec.inc](./src_auto_rec_inc.md) (1), [src/project.inc](./src_project_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 51 | `mtFactoryPatch(int i, MetalPatch& p)` | The original's factory kit (set_factory_kit(), GM order, its patch() defaults); |  |
| 77 | `mtFactory()` |  | mtFactoryPatch |
| 85 | `mtSendPad(uint8_t p)` |  | audioMetalSetPad |
| 86 | `mtEnsure()` |  | mtFactory, mtSendPad, smpBigAlloc |
| 96 | `mtHit(uint8_t pad, float vel, float tune = 0.0f, float decayMul...)` |  | audioMetalHit, millis |
| 101 | `mtHasLock(uint8_t pat, uint8_t pad, uint8_t step)` |  |  |
| 105 | `mtLkVal(int k, const int8_t* l)` | (the pad's: +0, x1, 85 %) |  |
| 106 | `mtLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` |  | mtLkVal |
| 112 | `mtLen()` |  |  |
| 113 | `mtLenChange(bool twice)` | x2 / /2 (8 <-> 16): the 2nd half a copy, or what a /2 hid | mtEnsure, mtHasLock, mtLen, seqLenLimit, seqLenPopup |
| 129 | `mtFirstHeld()` |  |  |
| 132 | `mtStepTick()` | the shared step block (loop()), at each new drum2Step | mtHit, mtLen, mtLkVal |
| 142 | `mtQueue(uint8_t pat)` |  | msgShow |
| 151 | `mtPatStep(int d)` |  | mtEnsure, mtQueue |
| 152 | `mtCurPat()` |  |  |
| 153 | `mtPatClear()` |  | msgShow |
| 160 | `mtPageLabel()` |  |  |
| 161 | `mtPageNext()` |  | potPopupShow |
| 164 | `mtLabels()` |  | fxParamName |
| 171 | `mtEnter(uint8_t prev)` |  | mtEnsure |
| 172 | `mtExit(uint8_t next)` |  |  |
| 173 | `mtButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the pattern | msgShow, mtPatStep |
| 182 | `mtKey(uint8_t row, uint8_t col, bool pressed)` |  | bpmF, millis, mtEnsure, mtHit, mtLen, mtQueue, stepKeptOnRelease |
| 222 | `mtFmtP(const MetalPatch& p, int slot, char* o, size_t n, float* ...)` | A patch's parameter (kMtSlot[]'s ids), as shown, and its place in its range (the pot popup's gauge). | potEnum |
| 247 | `mtEditP(MetalPatch& p, int slot, float d, float& acc)` | A patch's parameter moved by a knob's turn d (acc: the enumerations' leftover steps). | grvClamp |
| 273 | `mtFmt(int k, char* o, size_t n, float* norm)` | The page's value k of the picked pad | mtFmtP |
| 274 | `mtPotLive(int i, char* out, size_t n, float* norm)` |  | mtFirstHeld, mtFmt, mtLkFmt |
| 284 | `mtPots()` |  | applyFxPots, mtEditP, mtEnsure, mtFirstHeld, mtFmt, mtLkFmt, mtLkVal, mtSendPad +2 |
| 323 | `mtJoySet(float jx, float jy)` | the joystick alone: JX the hits' pitch (+-12), JY their length (up longer) |  |
| 328 | `mtTick()` |  | fm1ClearAskOpen, joyUnderHold, mtJoySet, mtPatStep, seqLenJoy |
| 346 | `mtDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, millis, mtEnsure, mtFirstHeld, mtFmt, mtHasLock, mtLen +1 |
| 415 | `mtPadUsed(uint8_t pad)` | the pad has a step on in the current pattern | mtLen |
| 419 | `mtLeds()` |  | crdToIdx, millis, mtHasLock, mtLen, mtPadUsed |
| 449 | `simtMetal(int k)` | The runner's metrics (simtMetal()): 0 voices sounding, 1 the pattern (1-based), 2 the picked pad's steps on, 3 the page, 4 the picked pad (1-based), 5 REC, 6... | audioMetalSounding, mtHasLock, mtLkVal |

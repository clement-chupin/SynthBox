# src/modes/drums2.inc § DRUMS: the hooks

src/modes/drums2.inc, lines 877-1528, 35 functions.

Calls into: [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (77), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (43), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (15), [src/main.cpp](./src_main_cpp.md) (13), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (11), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (11), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/modes/drums2.inc § DRUMS: the SAMPLE drums' random draw (ALEA's walk, 2026-11-21)](./src_modes_drums2_inc_DRUMS_the_SAMPLE_drums_random_draw_ALEA_s_walk_2026_11_21.md) (5)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (46), [src/hw_test.cpp](./src_hw_test_cpp.md) (37), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (5), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (3), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (3), [src/beat_menu.inc](./src_beat_menu_inc.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/auto_rec.inc](./src_auto_rec_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 877 | `dxLabels()` |  | dxParName, fxParamName |
| 884 | `dxEnter(uint8_t prev)` |  | dxEnsure, dxPages, dxSndPages |
| 885 | `dxExit(uint8_t next)` |  |  |
| 889 | `dxResetKit()` | F4 held 1 s: "KIT D'USINE ?" (the owner, 2026-12-10: "explorer pleins de choses [...] ne pas réussir à revenir aux drums originales"); | bigPopupShow, dxFactoryPad, dxSendPad, dxSmpAssign |
| 899 | `dxUsesFill()` |  | dxCond, dxLen, dxOn |
| 904 | `dxResetPoll()` | from dxTick (loop()) | bigPopupShow, dxUsesFill, millis |
| 916 | `dxButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank | dxBankFlip, dxResetKit, msgShow |
| 928 | `dxModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the steps' page (hidden at 8 steps), the drums' 2nd function (the alterations), the sound's page (a SAMPLE drum: a new sound; | bigPopupShow, dxPageNext, dxPages, dxPick, dxRecHit, dxSmpBack, dxSndLabel, dxSndNext +4 |
| 956 | `dxKey(uint8_t row, uint8_t col, bool pressed)` |  | bigPopupShow, dxAlt, dxAltPopup, dxEnsure, dxFirstHeld, dxHitAlt, dxLen, dxPadName +7 |
| 1024 | `dxRecHit(uint8_t pad)` | REC: a drum struck by hand written on its nearest step, with its armed alteration (dxKey(); | bpmF, dxLen, dxLenOf, dxPolyOn, dxPyIdx, dxPyPos, grvClamp, max +1 |
| 1039 | `dxFmtOf(uint8_t p, uint8_t dxSnd, int k, char* o, size_t n, float...)` | The picked drum's value k on its sound page, as shown, and its place in its range. | acFmtP, dxModelName, dxSmpLenMs, dxSrc, mcFmtP, mtFmtP, potEnum |
| 1060 | `dxRyFmt(int k, char* o, size_t n, float* norm)` | POLY's page RYTHME: the picked drum's value k as shown | dxLenOf, dxOn, potEnum |
| 1069 | `dxFmt(int k, char* o, size_t n, float* norm)` |  | dxFmtOf, dxRyFmt, dxRyPage, dxSndReal |
| 1070 | `dxLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` |  | dxLkVal |
| 1076 | `dxCondFmt(uint8_t c, char* o, size_t n, float* norm)` |  | potEnum |
| 1077 | `dxGrFmt(int k, char* o, size_t n, float* norm)` |  | potEnum |
| 1081 | `dxPotLive(int i, char* out, size_t n, float* norm)` |  | dxCond, dxCondFmt, dxFirstHeld, dxFmt, dxGrFmt, dxLkFmt |
| 1093 | `dxSndEdit(uint8_t p, uint8_t dxSnd, int k, float d, float& acc)` | Drum p's value k on its sound page snd moved by d (a knob's rawDelta; | acEditP, dxSendPad, dxSetModel, dxSrc, grvClamp, mcEditP, mtEditP |
| 1122 | `dxPyFill(uint8_t pad, int target)` | REMPLISSAGE: the drum's hits brought to `target` one at a time, the steps set by hand left where they are. | abs, dxLenOf, grvClamp, min |
| 1158 | `dxRyEdit(int k, int m)` |  | dxLenOf, dxOn, dxPages, dxPyFill, dxPyIdx, dxPyPos, dxSetAlt, grvClamp |
| 1175 | `dxPolyToggle()` | The BEAT panel's line POLY: the current pattern switched. | dxEnsure, dxPages, dxPyIdx, dxPyPos, min |
| 1189 | `dxPots()` |  | applyFxPots, dxCond, dxCondFmt, dxEnsure, dxFirstHeld, dxFmt, dxGrFmt, dxGrooveCycle +13 |
| 1254 | `dxJoySet(float jx, float jy)` | The joystick alone (the owner, 2026-12-09: "comme pour l'ancien mode DRUMS, un trigger qui répète le drums, en fréquence et en pitch"; |  |
| 1260 | `dxJoyBurst()` |  | bpmF, dxHit, millis |
| 1268 | `dxHeldSweep()` | a held step whose key has been up 0.5 s: dropped (its release lost), no tap effect | millis |
| 1282 | `dxTick()` |  | dxHeldSweep, dxJoyBurst, dxJoySet, dxPatStep, dxResetPoll, fm1ClearAskOpen, joyUnderHold, seqLenJoy |
| 1307 | `dxGridRows()` |  | dxPages |
| 1310 | `dxDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, dxAlt, dxCond, dxCondFmt, dxEnsure, dxFamilyName, dxFileName +17 |
| 1418 | `dxPadUsed(uint8_t pad)` |  | dxLenOf, dxOn |
| 1423 | `dxLeds()` |  | crdToIdx, dxAlt, dxCond, dxHasLock, dxLen, dxOn, dxPadUsed, dxPlayedOf +1 |
| 1459 | `dxAfterLoad()` | After a project's load: the sounds sent, the sample drums' keys and files again | dxSendPad, dxSmpAssign |
| 1472 | `simtDrums2(int k)` | The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 the length, 4 the keys' page (1-based), 5 the sound's page, 6 t... | dxAlt, dxCond, dxEnsure, dxHasLock, dxIsMetal, dxLen, dxLkVal, dxOn +2 |
| 1514 | `dxSeq16()` | The runner's seq16: DRUMS's patterns of 8 already made go to 16 (the tests written for 16 steps) |  |
| 1516 | `simtDrums2Model(int m, int drum)` | The runner's dxmodel / dxset: the picked drum's model (one list); | dxEnsure, dxSetModel |
| 1517 | `simtDrums2Sample(const char* path)` |  | dxEnsure, dxHistPush, dxPickEnsure, dxSetModel, dxSmpSet |

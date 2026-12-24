# src/modes/serum.inc

src/modes/serum.inc, lines 84-453, 30 functions.

Calls into: [src/serum_params.h](./src_serum_params_h.md) (14), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (14), [src/serum_dsp.inc](./src_serum_dsp_inc.md) (10), [src/main.cpp](./src_main_cpp.md) (7), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/scale_menu.inc](./src_scale_menu_inc.md) (6), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (8), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (5), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [src/scale_menu.inc](./src_scale_menu_inc.md) (3), [src/arp_menu.inc](./src_arp_menu_inc.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 84 | `seDefault(float* P)` | The values every preset starts from |  |
| 110 | `seSend()` |  | audioSerumSetPatch |
| 111 | `seLoadPreset(int i)` |  | seDefault, seSend |
| 117 | `seEnsureInit()` |  | seLoadPreset |
| 141 | `seEnumN(int p)` | How many values a parameter has (0: continuous) |  |
| 152 | `seBipolar(int p)` |  |  |
| 153 | `seFmtTime(char* o, size_t n, float s)` |  |  |
| 154 | `seFmt(int p, char* o, size_t n)` |  | seBipolar, seEnumOf, seFmtTime |
| 178 | `seSetParam(int p, float v)` |  | audioSerumSetParam |
| 179 | `sePageStep(int d)` |  | potPopupShow |
| 180 | `sePresetStep(int d)` |  | potPopupShow, seLoadPreset |
| 187 | `seLabels()` | ---- the hooks ---- | fxParamName |
| 193 | `seEnter(uint8_t)` |  | rkEnsure, seEnsureInit, seSend |
| 198 | `seExit(uint8_t)` |  | audioSerumAllOff, audioSerumJoy, seNoteOff |
| 204 | `sePlay()` |  | seqTransportToggle |
| 205 | `seButton(uint8_t btn, bool pressed)` | the logical buttons (kId): 1 REC (F2), 2 FX (F3), 3 the octave (F4) | nextOctave, potPopupShow, rkRecToggle |
| 214 | `seKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task) | arpKey, chordKeyHeld, chordKeyOff, chordKeyOn, chordOn, getMidiNote, grvClamp, rkRecordPress +5 |
| 237 | `sePotLive(int i, char* out, size_t n, float* norm)` |  | potEnum, seEnsureInit, seEnumN, seEnumNorm, seEnumOf, seFmt |
| 247 | `sePots()` |  | applyFxPots, grvClamp, potAcc, seEnsureInit, seEnumN, seEnumNorm, seEnumOf, seSetParam |
| 267 | `seJoyRep(int axis, float v)` | The joystick (2026-12-22, the owner: "je veux que le joystick facilite la navigation"): no key held, JX = the page, JY = the preset (down the next), a step a... | millis |
| 275 | `seJoySoundOff()` |  | audioSerumJoy |
| 276 | `seTick()` |  | audioSerumJoy, grvClamp, load, rkLen, rkStepJoy, rkStepKeysHeld, seEnsureInit, seJoyRep +4 |
| 307 | `seDrawWave(int x0, int y0, int w, int h)` | The operator 1's wave at its table position, over w pixels | grvClamp |
| 320 | `seDraw(char* buf, size_t bufN)` |  | abs, audioSerumSounding, colRect, min, rkEnsure, rkHeader, rkLen, seBipolar +6 |
| 425 | `seModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the previous / next pattern, the next page | rkPatStep, sePageStep |
| 432 | `seEnc(int eb, bool pushedTurn)` | Encoder B: turned = the preset, turned while pushed = the page (pushed alone: the clear popup, hwv2PatSi() 16) | sePageStep, sePresetStep |
| 439 | `simtSerum(int what)` | The runner / bridge: 0 the preset, 1 the page, 2 voices sounding, 3 a param x 1000 (what 100 + p) | audioSerumSounding, seEnsureInit |
| 450 | `simtSerumPreset(int i)` |  | seEnsureInit, seLoadPreset |
| 451 | `seNoteOn(uint8_t note, float vel)` |  | audioSerumNote, grvClamp |
| 452 | `seNoteOff(uint8_t note)` |  | audioSerumNote |

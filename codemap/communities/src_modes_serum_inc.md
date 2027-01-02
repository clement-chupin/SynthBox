# src/modes/serum.inc

src/modes/serum.inc, lines 90-649, 42 functions.

Calls into: [src/serum_params.h](./src_serum_params_h.md) (23), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (14), [src/main.cpp](./src_main_cpp.md) (11), [src/serum_dsp.inc](./src_serum_dsp_inc.md) (10), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (9), [include/grv_color.h](./include_grv_color_h.md) (9), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [src/scale_menu.inc](./src_scale_menu_inc.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (4), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (9), [src/hw_test.cpp](./src_hw_test_cpp.md) (5), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (5), [src/scale_menu.inc](./src_scale_menu_inc.md) (3), [src/arp_menu.inc](./src_arp_menu_inc.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/modes/jam.inc](./src_modes_jam_inc.md) (2), [src/modes/onde.inc](./src_modes_onde_inc.md) (2), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 90 | `seDefault(float* P)` | The values every preset starts from |  |
| 116 | `seSend()` |  | audioSerumSetPatch |
| 117 | `seLoadPreset(int i)` |  | seDefault, seSend |
| 123 | `seEnsureInit()` |  | seLoadPreset |
| 161 | `seFlatN()` | the flat index of (module, page) (sePage: the HWV1 board's pages, the runner) |  |
| 162 | `seFromFlat(int f)` |  | seFlatN |
| 166 | `seToFlat()` |  |  |
| 167 | `seParamAt(int k)` | K1..K4's value (-1: none) |  |
| 169 | `seModUsed(int m)` | a modulator with no route set: its cell drawn faint |  |
| 186 | `seEnumN(int p)` | How many values a parameter has (0: continuous) |  |
| 197 | `seBipolar(int p)` |  |  |
| 198 | `seFmtTime(char* o, size_t n, float s)` |  |  |
| 199 | `seFmt(int p, char* o, size_t n)` |  | seBipolar, seEnumOf, seFmtTime |
| 223 | `seSetParam(int p, float v)` |  | audioSerumSetParam |
| 224 | `sePageStep(int d)` | the module's next page (HWV1: the next of every module's pages) | potPopupShow, seFromFlat, seToFlat |
| 234 | `seCellMove(int dx, int dy)` | the module cursor (the joystick, encoder B turned while pushed): the grid wraps | seToFlat |
| 239 | `seCellStep(int d)` |  | seToFlat |
| 240 | `sePresetStep(int d)` |  | potPopupShow, seLoadPreset |
| 247 | `seLabels()` | ---- the hooks ---- | fxParamName, seParamAt |
| 254 | `seEnter(uint8_t)` |  | rkEnsure, seEnsureInit, seSend |
| 259 | `seExit(uint8_t)` |  | audioSerumAllOff, audioSerumJoy, seNoteOff |
| 265 | `sePlay()` |  | seqTransportToggle |
| 266 | `seButton(uint8_t btn, bool pressed)` | the logical buttons (kId): 1 REC (F2), 2 FX (F3), 3 the octave (F4) | octStepShow, rkRecToggle |
| 275 | `seKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task) | arpKey, chordKeyHeld, chordKeyOff, chordKeyOn, chordOn, getMidiNote, grvClamp, rkRecordPress +5 |
| 298 | `sePotLive(int i, char* out, size_t n, float* norm)` |  | potEnum, seEnsureInit, seEnumN, seEnumNorm, seEnumOf, seFmt, seParamAt |
| 311 | `sePots()` |  | applyFxPots, grvClamp, potAcc, seEnsureInit, seEnumN, seEnumNorm, seEnumOf, seParamAt +2 |
| 345 | `seJoyRep(int axis, float v)` | The joystick (2026-12-22, the owner: "je veux que le joystick facilite la navigation"): no key held, the module cursor (2026-12-25: it was JX the page, JY th... | millis |
| 353 | `seJoySoundOff()` |  | audioSerumJoy |
| 354 | `seTick()` |  | audioSerumJoy, grvClamp, load, rkLen, rkStepJoy, rkStepKeysHeld, seCellMove, seEnsureInit +3 |
| 386 | `seDrawWave(int x0, int y0, int w, int h)` | The operator 1's wave at its table position, over w pixels | grvClamp |
| 401 | `seDrawWaveAt(float pos, int x0, int y0, int w, int h)` | A wave of table position `pos` (0..7) over w x h | grvClamp |
| 415 | `seDrawAdsr(float a, float d, float su, float r, int x0, int y0, int ...)` | An ADSR (values 0..1 of their travels) over w x h |  |
| 422 | `seDrawLfo(int sh, int x0, int y0, int w, int h)` | An LFO's shape (0 SIN 1 TRI 2 DENT 3 CARRE 4 HASARD 5 LISSE), two cycles over w x h | abs, min |
| 442 | `seDrawFilt(int ft, float cut, float res, int x0, int y0, int w, int h)` | A filter's response: LP / BP / HP at the cutoff, its resonance a bump, OFF a flat line | grvClamp |
| 461 | `seDrawCell(int m, int x, int y, int w, int h, char* buf, size_t bufN)` | A module's cell: its name, a small picture of its state; | colRect, seDrawAdsr, seDrawFilt, seDrawLfo, seDrawWaveAt, seEnumOf, seModUsed |
| 502 | `seDraw(char* buf, size_t bufN)` |  | abs, audioSerumSounding, colRect, min, rkEnsure, rkHeader, rkLen, seBipolar +8 |
| 620 | `seModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the previous / next pattern, the next page | rkPatStep, sePageStep |
| 627 | `seEnc(int eb, bool pushedTurn)` | Encoder B: turned = the preset, turned while pushed = the next module (pushed alone: the clear popup, hwv2PatSi() 16) | seCellStep, sePresetStep |
| 634 | `simtSerum(int what)` | The runner / bridge: 0 the preset, 1 the page, 2 voices sounding, 3 a param x 1000 (what 100 + p) | audioSerumSounding, seEnsureInit |
| 646 | `simtSerumPreset(int i)` |  | seEnsureInit, seLoadPreset |
| 647 | `seNoteOn(uint8_t note, float vel)` |  | audioSerumNote, grvClamp |
| 648 | `seNoteOff(uint8_t note)` |  | audioSerumNote |

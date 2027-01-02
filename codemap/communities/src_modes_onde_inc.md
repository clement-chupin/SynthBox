# src/modes/onde.inc

src/modes/onde.inc, lines 35-430, 40 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (21), [src/onde_params.h](./src_onde_params_h.md) (20), [src/onde_dsp.inc](./src_onde_dsp_inc.md) (15), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (12), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (12), [include/grv_color.h](./include_grv_color_h.md) (12), [src/main.cpp](./src_main_cpp.md) (11), [src/scale_menu.inc](./src_scale_menu_inc.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/modes/serum.inc](./src_modes_serum_inc.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (13), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (8), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (7), [src/hw_test.cpp](./src_hw_test_cpp.md) (5), [src/scale_menu.inc](./src_scale_menu_inc.md) (3), [src/arp_menu.inc](./src_arp_menu_inc.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 35 | `odDefault(float* P)` |  |  |
| 56 | `odSend()` |  | audioOndeSetPatch |
| 57 | `odLoad(int i)` |  | odDefault, odSend |
| 64 | `odEnsure()` |  | odLoad |
| 65 | `odEnumN(int p)` |  |  |
| 68 | `odBip(int p)` |  |  |
| 69 | `odFmt(int p, char* o, size_t n)` |  | odBip, odEnumOf |
| 93 | `odSet(int p, float v)` |  | audioOndeSetParam, grvClamp |
| 94 | `odModStep(int d)` |  |  |
| 95 | `odPresetStep(int d)` |  | odLoad, potPopupShow |
| 96 | `odListOpen()` |  | odEnsure |
| 97 | `odListClose(bool keep)` |  | odSend |
| 102 | `odMutate()` | MUTER: a third of the values moved by up to +-15 %, the lists by chance; the level, the voices kept | grvClamp, msgShow, odEnumN, odEnumNorm, odSend, random |
| 122 | `odMutateBy(int pct)` | every value moved pct % of the way to a random one, a list drawn again with that chance; octave, voices, level kept | odEnumN, odEnumNorm, odSend, random |
| 140 | `odNormalize()` | A third of the way towards a plain subtractive sound, from what the sound is: its wave to the nearest of triangle / saw / square, its interval to the nearest... | abs, odEnumNorm, odEnumOf, odSend |
| 155 | `odBtnHold(int i, bool on)` |  |  |
| 160 | `odCompassTick(float jx, float jy)` |  | max, odMutateBy, odNormalize |
| 169 | `odLabels()` |  | fxParamName |
| 174 | `odEnter(uint8_t)` |  | odEnsure, odSend, rkEnsure |
| 175 | `odExit(uint8_t)` |  | audioOndeAllOff, audioOndeJoy, odNoteOff |
| 182 | `odPlay()` |  | seqTransportToggle |
| 183 | `odButton(uint8_t btn, bool pressed)` |  | octStepShow, rkRecToggle |
| 189 | `odKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task) | arpKey, chordKeyHeld, chordKeyOff, chordKeyOn, chordOn, getMidiNote, grvClamp, odChordRelease +5 |
| 212 | `odPotLive(int i, char* out, size_t n, float* norm)` |  | odEnsure, odEnumN, odEnumNorm, odEnumOf, odFmt, potEnum |
| 221 | `odPots()` |  | applyFxPots, grvClamp, odEnsure, odEnumN, odEnumNorm, odEnumOf, odSet, potAcc |
| 236 | `odTick()` |  | audioOndeJoy, grvClamp, load, odCompassTick, odEnsure, odLoad, odModStep, odPresetStep +5 |
| 268 | `odWaveAt(float p, const float v[4])` | The wave after the folder at phase p, with the values v[] = fold, bias, warp, width (the voice's own while it sounds) | odEnumOf, odFoldGain, odShape, odWarp |
| 279 | `odScopeDraw(int x0, int y0, int w, int h)` |  | audioOndeLive, audioOndeScope, audioOndeSounding, colBgBegin, colBgRect, grvClamp, max, min +1 |
| 309 | `odCompassDraw(char* buf, size_t bufN)` | under the scope: the wave is seen changing | colRect, grvClamp |
| 331 | `odDraw(char* buf, size_t bufN)` |  | abs, audioOndeSounding, colRect, min, odBip, odCompassDraw, odEnsure, odEnumN +7 |
| 394 | `odModeBtn(int i, char* lbl, size_t n, bool act)` |  | fm1ClearAskClose, odListClose, odListOpen, odModStep, odMutate |
| 407 | `odEnc(int eb, bool pushedTurn)` |  | odLoad, odModStep, rkPatStep |
| 414 | `odHoldBtn()` | (B3 in the list / the clear popup acts at its press) |  |
| 415 | `odPushB()` | B pushed: the list's OK | odListClose |
| 416 | `odPushA()` | A pushed: cancelled (not the menu) | odListClose |
| 417 | `odNoteOn(uint8_t note, float vel)` |  | audioOndeNote, grvClamp |
| 418 | `odNoteOff(uint8_t note)` |  | audioOndeNote |
| 420 | `simtOnde(int what)` | The runner / bridge: 6 the compass (1 + its mutations), 5 the list open, 0 the preset, 1 the module, 2 voices, 3 the presets' count, 4 the fold now x 1000, 1... | audioOndeLive, audioOndeSounding, odEnsure |
| 428 | `simtOndePreset(int i)` |  | odEnsure, odLoad |
| 429 | `simtOndeSet(int p, float v)` |  | odEnsure, odSet |

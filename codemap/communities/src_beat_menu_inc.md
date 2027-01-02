# src/beat_menu.inc

src/beat_menu.inc, lines 29-419, 36 functions.

Calls into: [src/main.cpp](./src_main_cpp.md) (10), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (6), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (5), [include/grv_color.h](./include_grv_color_h.md) (5), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (3), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (3), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (3), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (3), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (3), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (19), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (16), [src/hw_test.cpp](./src_hw_test_cpp.md) (9), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (9), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (8), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (5), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (2), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/arp_menu.inc](./src_arp_menu_inc.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/scale_menu.inc](./src_scale_menu_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 29 | `noteLedMode()` | The owner: "supprimer le mode 303S [...] mais garder le mécanisme de touche qui s'illumine, réglable dans le menu double clic de F2 [...] régler la couleur e... | fm1IsKit |
| 35 | `noteLedColour(uint8_t note, bool act)` |  |  |
| 44 | `noteKeyLeds()` |  | crdToIdx, fmLen, fmOct, fmPatOf, getMidiNote, noteLedColour, rkLen |
| 89 | `bmPolyLine()` | DRUMS: a 5th line POLY (2026-12-18: the pattern's drums each their own length and base, src/modes/drums2.inc) |  |
| 90 | `bmPolyOn()` |  | dxPolyOn |
| 91 | `bmPolyToggle()` |  | dxPolyToggle |
| 92 | `bmN()` | (+ TAP BPM + the METRONOME; the note modes + OCTAVE) | bmPolyLine, noteLedMode |
| 97 | `bmLineId(int i)` | a visible line's id: 0..6 as before (s_bmCur's numbers), the last line the METRONOME (2026-12-19, the owner: "Le réglage du métronome se fera dans le menu du... | bmN, noteLedMode |
| 113 | `bmTapLine()` |  | bmLineId |
| 114 | `bmTapIn(uint32_t t)` | (the keys' task: only the time) |  |
| 115 | `bmTapDo(uint32_t t)` |  | bmStepFactor, bpmToPot, extClockActive |
| 151 | `bmOctStep(int d)` |  | grvClamp, setOctave |
| 169 | `bmIsOpen()` |  |  |
| 170 | `bmClose()` |  |  |
| 172 | `bmOpen()` |  | arClose, smClose, smIsOpen |
| 176 | `bmMode(AppMode m)` | The modes that drive a sequencer: every one sets its length, groove, swing here (2026-12-18, the owner: "je veux un système unifié de séquenceur, que tous le... |  |
| 181 | `bmLenKind()` | The length's unit in the current mode: 1 steps, 2 bars, 0 none (POLY, GEST...) | seqCurLen |
| 187 | `bmLenGet()` | The current mode's pattern length (steps or bars; | fm1CurLen, mpEnsure, mpLp, seqCurLen |
| 195 | `bmLenMax()` |  |  |
| 207 | `bmLenMin()` | (DRUMS: 8 at least; the bars 1; the others 16) | bmLenKind |
| 211 | `bmLens()` |  | bmLenKind |
| 212 | `bmLenOk(int L)` |  | bmLenMax, bmLenMin |
| 213 | `bmLenStep(bool twice)` |  | fm1LenChange, seqLenChange |
| 214 | `bmLenSet(int target)` |  | bmLenGet, bmLenStep, mpLp |
| 223 | `bmChange(int d)` |  | bmLenGet, bmLenKind, bmLenOk, bmLenSet, bmLens, bmLineId, bmOctStep, bmPolyLine +6 |
| 253 | `bmEnc(int ea, int eb)` |  | bmChange, bmN, grvClamp |
| 257 | `bmPushB()` |  | bmChange, bmLenGet, bmLenKind, bmLenOk, bmLenSet, bmLens, bmLineId, bmPolyLine +3 |
| 278 | `bmTick()` | loop(): the joystick, Y the line, X the value (repeated while held); closed when the mode has no sequencer | bmChange, bmMode, bmN, bmTapDo, grvClamp, joyStepY, millis |
| 294 | `bmOffset(int s, float joySwing)` | Where 16th s falls (in 16ths, + = late): the groove x SWING, + HUMAIN's drift, + `joySwing` on the odd ones (the rhythm modes' joystick, as before) |  |
| 303 | `bmNewBar()` | The shared clock: how long 16th `step` lasts, x a straight 16th (main.cpp's shared tick; |  |
| 307 | `bmStepFactor(int step, float joySwing)` |  | bmOffset |
| 313 | `bmDraw()` | drawScreen(), over the mode | bmLenGet, bmLenKind, bmLineId, bmN, bmOffset, bmPolyLine, bmPolyOn, colRect +3 |
| 379 | `bmF2Undo(uint8_t lb)` | F2's double tap (handleButton(), HWV2): the first tap's job undone before the panel opens. | handleButtonLogical, jmVaryUndo |
| 385 | `bmF2Tick()` | F2's double tap (handleButton(), HWV2): the window closes by itself (s_bmF2At in the past) | millis |
| 388 | `simtBeatMenu(int what)` | Tests (the runner, the bridge): 0 open, 1 its line, 2 groove, 3 swing, 4 human, 5 the length, 6 a tap waiting, 7 the 1st 16th's length | bmLenGet, bmStepFactor, bmTapLine, noteLedMode |
| 414 | `bmMetroClick(bool one)` | the metronome (2026-12-19, the owner: "le réglage du métronome se fera dans le menu du F2 [...] avec un réglage de volume, à 0% = désactivé"): a click mixed ... | audioMetroClick |

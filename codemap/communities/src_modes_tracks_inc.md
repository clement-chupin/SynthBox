# src/modes/tracks.inc

src/modes/tracks.inc, lines 52-450, 61 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (11), [include/grv_color.h](./include_grv_color_h.md) (8), [src/main.cpp](./src_main_cpp.md) (7), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/modes/siren.inc](./src_modes_siren_inc.md) (2), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (2), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (2)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (20), [src/hw_test.cpp](./src_hw_test_cpp.md) (10), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (10), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (4), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (4), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/arp_menu.inc](./src_arp_menu_inc.md) (2), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (2), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 52 | `psInit()` | the flash's, once | begin |
| 62 | `psTouched()` |  | millis |
| 63 | `psName(int k)` |  |  |
| 64 | `psKindShown()` | the current mode's kind (-1: none) |  |
| 68 | `psSlotOf(int k)` |  |  |
| 71 | `psHas(int k)` | ---- what is heard: true = this sequencer keeps its place and asks for no note. |  |
| 72 | `psGated(uint8_t mode, uint8_t ed)` |  | audioRackRoute, psHas |
| 88 | `psUnitsGated()` | the units (src/freeze_ui.inc) that hold notes and are silent now | psGated |
| 95 | `psPatOf(int k)` | ---- each track's pattern | dxShownPat, fmSi, jmCur, srMixPat |
| 113 | `psPats(int k)` |  |  |
| 114 | `psPatGo(int k, int p)` | at the bar's end while playing | dxGestPick, fmQueueAny, mpPatStep, psPatOf, psPats, rkPatStep, seqPatSelect, slqPatStep +1 |
| 132 | `psRemember()` | the project left / looked at again: its patterns, its BPM | grvClamp, psPatOf, psTouched |
| 140 | `psShotAt(int i)` | ---- the screens |  |
| 141 | `psShotDefault(int i, int k)` | its picture of the flash | psShotAt |
| 151 | `psShotsFit()` |  | psShotDefault |
| 152 | `psCapture()` | the display task, a frame complete: a track's screen kept (every 1.2 s) | colPixel, millis, pjIsOpen, psKindShown, psShotAt, psSlotOf |
| 167 | `psCompose(float pos)` | The carousel into the photo layer: screens of 96 x 96 (4 pixels -> 3, averaged), 104 apart, the neighbours dimmed | max, min, modeAccent, psShotAt |
| 207 | `psTrack(int d)` | ---- moves |  |
| 208 | `psOpen()` |  | dispatchMenuItem, psRemember |
| 216 | `psProject(int p)` |  | potPopupShow, psPatGo, psRemember, psShotsFit, psTouched |
| 228 | `psStep()` | the shared step block, before the tracks: a bar's start, the project picked takes over |  |
| 233 | `psEditMove(int d)` | the next mode no other track has | psShotDefault, psSlotOf |
| 242 | `psEditEnd(bool ok)` |  | psShotsFit, psTouched |
| 247 | `psMuteFlip(int i)` |  |  |
| 248 | `psLeave()` |  | psEditEnd, psPatGo, psRemember, seqTransportToggle |
| 257 | `psMenuPicked(uint8_t item)` | A mode opened from the menu (dispatchMenuItem()): heard outside from now on |  |
| 263 | `psQuit()` | F4: the whole menu | psLeave |
| 268 | `psMenuCatch()` | The menu opened from another mode while PISTES is on: here instead (loop(), before anything draws) | switchMode |
| 274 | `psLabels()` |  | fxParamName |
| 279 | `psEnter(uint8_t prev)` |  | grvClamp, millis, psInit, psPatGo, psPatOf, psRemember, psShotsFit, smpBigAlloc |
| 297 | `psExit(uint8_t)` |  | colPhotoShow, psEditEnd |
| 298 | `psButton(uint8_t btn, bool pressed)` |  | psEditEnd |
| 304 | `psKey(uint8_t row, uint8_t col, bool pressed)` |  |  |
| 308 | `psBusOf(int i)` |  |  |
| 309 | `psPotLive(int i, char* out, size_t n, float* norm)` |  | psBusOf |
| 316 | `psPots()` |  | applyFxPots, mixGainApply, psBusOf |
| 323 | `psTick()` | the mode shown | grvClamp, potPopupShow, psEditEnd, psEditMove, psMuteFlip, psOpen, psPatGo, psPatOf +5 |
| 347 | `psLoopTick()` | loop(), every mode | begin, frzSilence, hwTestSession, millis, psUnitsGated |
| 362 | `psEnc(int eb)` |  | psEditMove, psTrack |
| 363 | `psPushB()` |  | psEditEnd, psOpen |
| 364 | `psModeBtn(int i, char* lbl, size_t n, bool act)` |  | psEditEnd, psEditMove, psMuteFlip, psProject |
| 372 | `psDraw(char* buf, size_t bufN)` |  | colPhotoShow, colRect, grvClamp, millis, modeAccent, psBusOf, psCompose, psName +1 |
| 403 | `psLeds()` |  | crdToIdx, modeAccent |
| 420 | `simtTracks(int what)` | The runner / bridge: 0 on, 1 the project (1-based), 2 the track (1-based), 3 its kind (PK_*), 4 the kinds silent (a bit each), 5 its screen captured, 6 the m... | psGated, psInit, psPatOf |
| 432 | `psGated(uint8_t, uint8_t)` |  |  |
| 433 | `psStep()` |  |  |
| 434 | `psLoopTick()` |  |  |
| 435 | `psMenuCatch()` |  |  |
| 436 | `psLeave()` |  |  |
| 437 | `psMenuPicked(uint8_t)` |  |  |
| 438 | `psPotLive(int, char*, size_t, float*)` |  |  |
| 439 | `psLabels()` |  |  |
| 440 | `psEnter(uint8_t)` |  |  |
| 441 | `psExit(uint8_t)` |  |  |
| 442 | `psButton(uint8_t, bool)` |  |  |
| 443 | `psKey(uint8_t, uint8_t, bool)` |  |  |
| 444 | `psPots()` |  |  |
| 445 | `psTick()` |  |  |
| 446 | `psDraw(char*, size_t)` |  |  |
| 447 | `psLeds()` |  |  |
| 448 | `simtTracks(int)` |  |  |

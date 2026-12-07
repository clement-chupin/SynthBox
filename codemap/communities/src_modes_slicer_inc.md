# src/modes/slicer.inc

src/modes/slicer.inc, lines 65-603, 46 functions.

> MODE_SLICER (2026-12-04, the owner: "un mode SLICER, qui prend un sample, détecte les éléments saillants, le découpe en 8, et map sur 8 boutons ces portions, et 8 boutons en mode reverse"). SAMPL tab. The sample sits on GRANU's engine, in a slot of its own (GRAN2_SLICER_IDX: GRANU keeps its 4): audioLoadGranular2Source(), then 8 equal slices at once (playable while the transients are looked for), then audioSlicerDetect(): the loader task reads the converted file once (an envelope every 256 frames, ~6 ms; the first kSlcMaxSec), takes the 7 strongest rises apart from each other as the cuts after the first sound, each refined to the sample (the first one above the attack's level, 0.7 ms before it), the last slice ending with the sound. Fewer than 8 rises: the longest slices halved. The cuts can then be moved: K4 all of them, encoder B the last slice played.

Calls into: [include/grv_color.h](./include_grv_color_h.md) (20), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (19), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (18), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (18), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (17), [src/main.cpp](./src_main_cpp.md) (16), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (14), [src/modes/browser.inc](./src_modes_browser_inc.md) (7), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4), [src/modes/micro.inc](./src_modes_micro_inc.md) (3), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (25), [src/hw_test.cpp](./src_hw_test_cpp.md) (18), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 65 | `slWins()` | the windows back on the cuts |  |
| 66 | `slEqual()` |  | slWins |
| 67 | `slStart(int i)` | slice i's start (fraction) |  |
| 68 | `slMinF()` | a window's shortest: 10 ms |  |
| 69 | `slApply()` | the windows to the engine | audioSetGranular2Windows |
| 73 | `slStopAll()` |  | audioStopGranular2 |
| 74 | `slLoad(const char* path, const char* name)` |  | audioLoadGranular2Source, msgShow, slEqual, slStopAll |
| 87 | `slBrowseOpen()` |  | djBrowse, djBrowseMove |
| 99 | `slBrowseMove(int d)` | the list, "ENREGISTRER L'ENTREE" above its first entry | djBrowseMove |
| 106 | `slRecPath(int n, char* o, size_t z)` | ---- the input recorded instead of a file ---- |  |
| 107 | `slRecDrain()` |  | audioRecTake, write |
| 121 | `slRecStart()` |  | abort, audioInputPeak, audioRecSource, audioRecStart, begin, micApply, micWavHeader, millis +3 |
| 140 | `slRecStop()` |  | abort, audioInputSetGate, audioRecStop, audioSampleRate, finish, grvClamp, micWavHeader, msgShow +3 |
| 156 | `slBrowsePick()` | the cursor's entry: the input recorded, a folder opened, a file loaded | djEntryPath, djOpen, slLoad, slRecStart |
| 163 | `slNextFile()` | B3: the next audio file of the folder (unused since 2026-12-07: B3 = the run; CLEANUP) | djEntryPath, msgShow, slBrowseOpen, slLoad |
| 176 | `slKeyOf(int slice, bool rev)` | the key showing a slice |  |
| 178 | `slPlay(int slice, bool rev, int key, uint32_t at = UINT32_MAX, i...)` | a slice played: osc -1 its own voice (a slice hit again restarts its own), at UINT32_MAX now, else on the audio clock (the run) | audioKeyPitchShift, audioPlayGranular2, audioStopGranular2, grvClamp, millis |
| 195 | `slStepMs()` | ---- the run (B3, F1) ---- |  |
| 196 | `slRunFrom(int slice)` | the next step after this slice |  |
| 203 | `slRunStep(uint32_t at)` |  | audioStopGranular2, random, slKeyOf, slPlay, slRunFrom, slStepMs |
| 220 | `slRunStart(bool on)` |  | audioClockMs, slStopAll |
| 227 | `slRunTick()` | loop(): the steps 15 ms ahead, on the audio clock (exact on the beat) | audioClockMs, slRunStep, slStepMs |
| 234 | `slLabels()` |  | fxParamName |
| 239 | `slEnter(uint8_t prev)` |  | audioGranular2SetBus, audioKeyPitchShift, slBrowseOpen |
| 245 | `slExit(uint8_t next)` |  | audioGranular2SetBus, audioKeyPitchShift, slRecStop, slStopAll |
| 250 | `slPlayBtn()` | F1: a run picked: started / stopped; else the whole sample, from slice 1 | audioKeyPitchShift, audioPlayGranular2, msgShow, slRecStop, slRunStart, slStopAll |
| 263 | `slCutsToggle()` | ---- F4: the options ---- | audioSlicerDetect, msgShow, slApply, slEqual, slWins |
| 272 | `slOptChange(int d)` |  | grvClamp, msgShow, slApply, slCutsToggle, slWins |
| 286 | `slOptValue(int i, char* o, size_t n)` |  |  |
| 297 | `slButton(uint8_t btn, bool pressed)` | the logical buttons: 1 the files, 3 the options (2 is the FX) | slBrowseOpen, slRecStop |
| 303 | `slKey(uint8_t row, uint8_t col, bool pressed)` |  | audioStopGranular2, slPlay, slRunFrom |
| 314 | `slFmt(int k, char* o, size_t n, float* norm)` | the last slice played's own values |  |
| 323 | `slPotLive(int i, char* out, size_t n, float* norm)` |  | slFmt |
| 324 | `slPots()` |  | applyFxPots, audioKeyPitchShift, grvClamp, potPopupShow, slApply, slFmt, slMinF |
| 343 | `slEnc(int ea, int eb)` | true: A taken (the options); else A stays the tempo | abs, grvClamp, millis, msgShow, slApply, slBrowseMove, slMinF, slOptChange |
| 361 | `slPush()` | encoder B pushed (the joystick's click on the first board) | slBrowseOpen, slBrowsePick, slOptChange, slRecStop |
| 366 | `slModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (acting at their release: held, slBtnHold()) | msgShow, slRecStop, slRunStart |
| 383 | `slBtnHold(int i, bool on)` | B1..B3 held: what it does (main.cpp's hwv2QuickTick()) |  |
| 384 | `slTick()` |  | audioComputeGranular2Slices, audioGranular2LoadInfo, audioGranular2SampleLenMs, audioGranular2SetBoost, audioGranular2ViewWave, audioInputPeak, audioIsGranular2Ready, audioSlicerDetect +10 |
| 421 | `slDrawBrowser(char* buf, size_t bufN)` |  | colRect |
| 451 | `slDraw(char* buf, size_t bufN)` |  | colBgBegin, colBgPx, colBgRect, colRect, fKeysDraw, grvClamp, keyCell, millis +6 |
| 554 | `slLeds()` |  | crdToIdx, millis |
| 570 | `simtSlicer(int k)` | The runner's metrics (simtSlicer()): 0 the state, 1..9 the cuts as played (ms; | slStart |
| 597 | `simtSlicerLoad(const char* path)` |  | slLoad |
| 601 | `simtSlicerEnc(int n)` |  | slEnc |
| 602 | `simtSlicerPush()` |  | slPush |

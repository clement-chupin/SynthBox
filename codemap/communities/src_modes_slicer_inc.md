# src/modes/slicer.inc

src/modes/slicer.inc, lines 91-862, 63 functions.

> MODE_SLICER (2026-12-04, the owner: "un mode SLICER, qui prend un sample, détecte les éléments saillants, le découpe en 8, et map sur 8 boutons ces portions, et 8 boutons en mode reverse"). SAMPL tab. The sample sits on GRANU's engine, in a slot of its own (GRAN2_SLICER_IDX: GRANU keeps its 4): audioLoadGranular2Source(), then 8 equal slices at once (playable while the transients are looked for), then audioSlicerDetect(): the loader task reads the converted file once (an envelope every 256 frames, ~6 ms; the first kSlcMaxSec), takes the 7 strongest rises apart from each other as the cuts after the first sound, each refined to the sample (the first one above the attack's level, 0.7 ms before it), the last slice ending with the sound. Fewer than 8 rises: the longest slices halved. The cuts can then be moved: K4 all of them, encoder B the last slice played.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (28), [src/main.cpp](./src_main_cpp.md) (24), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (22), [include/grv_color.h](./include_grv_color_h.md) (21), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (20), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (19), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (7), [src/modes/browser.inc](./src_modes_browser_inc.md) (7), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4), [src/modes/micro.inc](./src_modes_micro_inc.md) (3)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (41), [src/hw_test.cpp](./src_hw_test_cpp.md) (24), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 91 | `slWins()` | the windows back on the cuts |  |
| 92 | `slEqual()` |  | slWins |
| 93 | `slStart(int i)` | slice i's start (fraction) |  |
| 94 | `slMinF()` | a window's shortest: 10 ms |  |
| 95 | `slApply()` | the windows to the engine | audioSetGranular2Windows |
| 99 | `slStopAll()` |  | audioStopGranular2 |
| 100 | `slLoad(const char* path, const char* name)` |  | audioLoadGranular2Source, msgShow, slEqual, slStopAll |
| 113 | `slBrowseOpen()` |  | djBrowse, djBrowseMove |
| 125 | `slBrowseMove(int d)` | the list, "ENREGISTRER L'ENTREE" above its first entry | djBrowseMove |
| 132 | `slRecPath(int n, char* o, size_t z)` | ---- the input recorded instead of a file ---- |  |
| 133 | `slRecDrain()` |  | audioRecTake, write |
| 147 | `slRecStart()` |  | abort, audioInputPeak, audioRecSource, audioRecStart, begin, micApply, micWavHeader, millis +3 |
| 166 | `slRecStop()` |  | abort, audioInputSetGate, audioRecStop, audioSampleRate, finish, grvClamp, micWavHeader, msgShow +3 |
| 182 | `slBrowsePick()` | the cursor's entry: the input recorded, a folder opened, a file loaded | djEntryPath, djOpen, slLoad, slRecStart |
| 189 | `slNextFile()` | B3: the next audio file of the folder (B3 again since 2026-12-08) | djEntryPath, msgShow, slBrowseOpen, slLoad |
| 202 | `slKeyOf(int slice, bool rev)` | the key showing a slice |  |
| 203 | `slKeySlice(int key, int& slice, bool& rev)` | key 0 the top row's left: its slice |  |
| 209 | `slNoteOf(int slice)` |  | grvClamp |
| 215 | `slLiveSlice(int slice)` | a slice edited: the voices playing it | millis |
| 219 | `slLiveSend()` |  | audioGranular2Live, millis, slNoteOf |
| 232 | `slPlay(int slice, bool rev, int key, uint32_t at = UINT32_MAX, i...)` | a slice played: osc -1 its own voice (a slice hit again restarts its own), at UINT32_MAX now, else on the audio clock (the run) | audioKeyPitchShift, audioPlayGranular2, audioStopGranular2, millis, slNoteOf |
| 253 | `slBrkRand()` | ---- BREAK's generator ---- |  |
| 254 | `slBrkAnchorW(int slice)` | BB Gen's "Anchor" curve, over the slices (8 points, spread over 16) |  |
| 258 | `slBrkSelect(int beat)` | main.cpp's breakSelectNext() (BB Gen's brk_select_next), on slN slices | grvClamp, slBrkAnchorW, slBrkRand |
| 268 | `slBrkHeldSet(int slice, bool rev, bool on)` | the keys held: last pressed on top | slStepMsNow |
| 276 | `slBrkStep(uint32_t at)` |  | audioStopGranular2, slBrkRand, slBrkSelect, slKeyOf, slPlay, slStepMsNow |
| 300 | `slBrkSubTick(uint32_t now)` | the RETRIG's hits, on the audio clock | slKeyOf, slPlay |
| 313 | `slStepMs()` | ---- the run (F4's DEROULE or BREAK, F1) ---- |  |
| 314 | `slStepMsNow()` | BREAK's SYNC: the sample's length / the slices (each slice whole), 20 ms at least | slStepMs |
| 318 | `slRunFrom(int slice)` | the next step after this slice |  |
| 325 | `slRunStep(uint32_t at)` |  | audioStopGranular2, random, slKeyOf, slPlay, slRunFrom, slStepMs |
| 342 | `slRunStart(bool on)` |  | audioClockMs, slStopAll |
| 351 | `slRunTick()` | loop(): the steps 15 ms ahead, on the audio clock (exact on the beat) | audioClockMs, slBrkStep, slBrkSubTick, slRunStep, slStepMsNow |
| 363 | `slLabels()` |  | fxParamName |
| 369 | `slEnter(uint8_t prev)` |  | audioGranular2SetBus, audioKeyPitchShift, slBrowseOpen |
| 376 | `slExit(uint8_t next)` |  | audioGranular2SetBus, audioKeyPitchShift, slRecStop, slStopAll |
| 381 | `slPlayBtn()` | F1: a run picked: started / stopped; else the whole sample, from slice 1 | audioKeyPitchShift, audioPlayGranular2, msgShow, slRecStop, slRunStart, slStopAll |
| 395 | `slOptOnce(int i)` | a push / a toggle |  |
| 396 | `slCutsToggle()` |  | audioSlicerDetect, msgShow, slApply, slEqual, slWins |
| 405 | `slSetN(uint8_t n)` | B2: 8 slices (forward + reversed) or 16 (forward) | audioSlicerDetect, slApply, slEqual, slStopAll |
| 416 | `slOptChange(int d)` |  | grvClamp, micros, millis, msgShow, slApply, slCutsToggle, slRunStart, slWins |
| 442 | `slOptValue(int i, char* o, size_t n)` |  |  |
| 458 | `slButton(uint8_t btn, bool pressed)` | the logical buttons: 1 the files, 3 the options (2 is the FX) | slBrowseOpen, slRecStop |
| 464 | `slKey(uint8_t row, uint8_t col, bool pressed)` |  | audioStopGranular2, millis, slBrkHeldSet, slKeySlice, slPlay, slRunFrom, slStepMsNow |
| 481 | `slFmt(int k, char* o, size_t n, float* norm)` | the last slice played's own values |  |
| 490 | `slBrkParam(int k)` |  |  |
| 491 | `slBrkFmt(int k, char* o, size_t n, float* norm)` |  | slBrkParam |
| 492 | `slPotLive(int i, char* out, size_t n, float* norm)` |  | slBrkFmt, slFmt |
| 498 | `slPots()` |  | applyFxPots, audioKeyPitchShift, grvClamp, potPopupShow, slApply, slBrkFmt, slBrkParam, slFmt +2 |
| 529 | `slEnc(int ea, int eb)` | true: A taken (the options); else A stays the tempo | abs, grvClamp, millis, msgShow, slApply, slBrowseMove, slLiveSlice, slMinF +2 |
| 548 | `slPush()` | encoder B pushed (the joystick's click on the first board) | slBrowseOpen, slBrowsePick, slOptChange, slRecStop |
| 553 | `slModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (acting at their release: held, slBtnHold()) | msgShow, slRecStop, slRunStart, slSetN |
| 578 | `slJoy()` | The joystick (2026-12-08): X bends the sounding slices' speed (+-12 semitones, back at the centre), Y rolls the last slice played (up forward, down reversed; | audioClockMs, grvClamp, millis, slKeyOf, slPlay |
| 602 | `slBtnHold(int i, bool on)` | B1..B3 held: what it does (main.cpp's hwv2QuickTick()) |  |
| 603 | `slTick()` |  | audioComputeGranular2Slices, audioGranular2LoadInfo, audioGranular2SampleLenMs, audioGranular2SetBoost, audioGranular2ViewWave, audioInputPeak, audioIsGranular2Ready, audioSlicerDetect +15 |
| 654 | `slDrawBrowser(char* buf, size_t bufN)` |  | colRect |
| 683 | `slHue(int slice)` | (8: 0..196, as before; 16 the same span) |  |
| 684 | `slDraw(char* buf, size_t bufN)` |  | colBgBegin, colBgPx, colBgRect, colRect, fKeysDraw, grvClamp, keyCell, millis +8 |
| 799 | `slLeds()` |  | crdToIdx, millis, slHue, slKeySlice |
| 817 | `simtSlicer(int k)` | The runner's metrics (simtSlicer()): 30 the slices (8 / 16), 31 the joystick's bend, 32 the roll's hits, 100 + i slice i's start; | slStart, slStepMsNow |
| 856 | `simtSlicerLoad(const char* path)` |  | slLoad |
| 860 | `simtSlicerEnc(int n)` |  | slEnc |
| 861 | `simtSlicerPush()` |  | slPush |

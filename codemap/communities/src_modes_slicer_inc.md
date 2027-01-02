# src/modes/slicer.inc

src/modes/slicer.inc, lines 123-1681, 111 functions.

> MODE_SLICER (2026-12-04, the owner: "un mode SLICER, qui prend un sample, détecte les éléments saillants, le découpe en 8, et map sur 8 boutons ces portions, et 8 boutons en mode reverse"). SAMPL tab. The sample sits on GRANU's engine, in a slot of its own (GRAN2_SLICER_IDX: GRANU keeps its 4): audioLoadGranular2Source(), then 8 equal slices at once (playable while the transients are looked for), then audioSlicerDetect(): the loader task reads the converted file once (an envelope every 256 frames, ~6 ms; the first kSlcMaxSec), takes the 7 strongest rises apart from each other as the cuts after the first sound, each refined to the sample (the first one above the attack's level, 0.7 ms before it), the last slice ending with the sound. Fewer than 8 rises: the longest slices halved. The cuts can then be moved: K4 all of them, encoder B the last slice played.

Calls into: [src/main.cpp](./src_main_cpp.md) (60), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (48), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (43), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (26), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (25), [include/grv_color.h](./include_grv_color_h.md) (25), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (21), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (8), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/modes/browser.inc](./src_modes_browser_inc.md) (5), [src/smp_import.cpp](./src_smp_import_cpp.md) (5), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (71), [src/hw_test.cpp](./src_hw_test_cpp.md) (33), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/project.inc](./src_project_inc.md) (3), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1), [src/scale_menu.inc](./src_scale_menu_inc.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 123 | `slKeyForced(int& sl, bool& rev)` | the step's slice from the keyboard: a key held (last on top), else the last tap (once) | audioSampleRate |
| 166 | `slWins()` | the windows back on the cuts |  |
| 167 | `slEqual()` |  | slWins |
| 168 | `slStart(int i)` | slice i's start (fraction) |  |
| 169 | `slMinF()` | a window's shortest: 10 ms |  |
| 170 | `slApply()` | the windows to the engine | audioSetGranular2Windows |
| 176 | `slRecut()` | the slices in the window again: equal, or detected in it | audioSlicerDetect, slApply, slEqual, slgAllOff |
| 183 | `slStopAll()` |  | audioStopGranular2, slgAllOff |
| 184 | `slLoad(const char* path, const char* name)` |  | audioLoadGranular2Source, msgShow, slEqual, slStopAll |
| 200 | `slTakePath()` |  |  |
| 201 | `slTakeName(const char* p, char* o, size_t n)` | "P031/master" (the header shows 14 letters) |  |
| 209 | `slBrRows()` | the list's lines under the top ones | slTakePath |
| 210 | `slBrFit()` | (djBrowseMove() keeps the cursor within 12 lines) | slBrRows |
| 214 | `slBrowseOpen()` |  | djBrowse, djBrowseMove, slBrFit, slTakePath |
| 232 | `slBrowseMove(int d)` | the list; above its first entry the last take, then "ENREGISTRER L'ENTREE" | djBrowseMove, grvClamp, slBrFit, slTakePath |
| 244 | `slRecPath(int n, char* o, size_t z)` | ---- the input recorded instead of a file ---- |  |
| 245 | `slRecDrain()` |  | audioRecTake, write |
| 257 | `slRecStart()` |  | abort, audioInputPeak, audioRecSource, audioRecStart, micApply, millis, msgShow, recWavOpen +2 |
| 273 | `slRecStop()` |  | abort, audioInputSetGate, audioRecStop, audioSampleRate, finish, grvClamp, msgShow, remove +3 |
| 294 | `slBrowsePick()` | the cursor's entry: the input recorded, a folder opened, a file loaded | djEntryPath, djOpen, slLoad, slRecStart, slTakeName, slTakePath |
| 312 | `slKeyOf(int slice, bool rev)` | the key showing a slice |  |
| 313 | `slKeySlice(int key, int& slice, bool& rev)` | key 0 the top row's left: its slice |  |
| 319 | `slNoteOf(int slice)` | a slice's note (69: its own speed); SL_WIN the window's | grvClamp |
| 328 | `slLiveSlice(int slice)` | a slice edited: the voices playing it | millis |
| 332 | `slLiveSend()` |  | audioGranular2Live, grvClamp, millis, slNoteOf |
| 346 | `slPlay(int slice, bool rev, int key, uint32_t at = UINT32_MAX, i...)` | a slice played: osc -1 its own voice (a slice hit again restarts its own), at UINT32_MAX now, else on the audio clock (the run) | audioKeyPitchShift, audioPlayGranular2, audioStopGranular2, grvClamp, millis, slNoteOf |
| 391 | `slqEnsure()` |  | smpBigAlloc |
| 400 | `slqLen()` |  |  |
| 401 | `slqPos()` |  | seqAbsStep, slqLen |
| 402 | `slqAllOff()` |  | audioStopGranular2 |
| 405 | `slqFilled(int p)` |  |  |
| 410 | `slqPatClear()` |  | msgShow, slqAllOff, slqEnsure |
| 418 | `slqPatStep(int d)` |  | slqEnsure |
| 426 | `slqStepPlay()` | From the shared tick, at each new step. | audioStopGranular2, millis, psGated, seqAbsStep, slKeyOf, slPlay, slqPos |
| 453 | `slqPoll()` | Every slTick() / loop() pass: the transport stopped, the pattern's slices end; | seqAbsStep, slqAllOff |
| 460 | `slqRecToggle()` |  | msgShow, slqEnsure, slqLen |
| 466 | `slqLenChange(bool twice)` |  | bigPopupShow, seqLenPopup, slqEnsure, slqLen |
| 479 | `slqSlot(SlqStep& st, uint8_t ev)` |  |  |
| 485 | `slqRecordPress(int key, int slice, bool rev)` | A PORTIONS key under REC (the keys' task: memory only). | bpmF, millis, slqLen, slqSlot |
| 514 | `slqRecordRelease(int key)` |  | bpmF, grvClamp, millis, slqLen |
| 525 | `slqCount()` | the events of the pattern | slqLen |
| 531 | `slBrkRand()` | ---- BREAK's generator ---- |  |
| 532 | `slBrkAnchorW(int slice)` | BB Gen's "Anchor" curve, over the slices (8 points, spread over 16) |  |
| 536 | `slBrkSelect(int beat)` | main.cpp's breakSelectNext() (BB Gen's brk_select_next), on slN slices | grvClamp, slBrkAnchorW, slBrkRand |
| 546 | `slBrkHeldSet(int slice, bool rev, bool on)` | the keys held: last pressed on top | slStepMsNow |
| 554 | `slBrkStep(uint32_t at)` |  | audioStopGranular2, slBrkRand, slBrkSelect, slKeyForced, slKeyOf, slPlay, slStepMsNow |
| 579 | `slBrkSubTick(uint32_t now)` | the RETRIG's hits, on the audio clock | slKeyOf, slPlay |
| 592 | `slStepMs()` | ---- the run (F4's DEROULE or BREAK, F1) ---- |  |
| 593 | `slStepMsNow()` | BREAK's SYNC: the sample's length / the slices (each slice whole), 20 ms at least | slStepMs |
| 597 | `slRunFrom(int slice)` | the next step after this slice |  |
| 604 | `slRunStep(uint32_t at)` |  | audioStopGranular2, random, slKeyForced, slKeyOf, slPlay, slRunFrom, slStepMs |
| 630 | `slRunStart(bool on)` |  | audioClockMs, slStopAll |
| 639 | `slRunTick()` | loop(): the steps 15 ms ahead, on the audio clock (exact on the beat) | audioClockMs, slBrkStep, slBrkSubTick, slRunStep, slStepMsNow |
| 652 | `slgPosOf(float f)` | ---- GRANU (the algorithm 2): GRANU's engine on the window ---- | audioGrainFrom, audioGrainLen, audioGrainRate, grvClamp |
| 658 | `slgAllOff()` |  | audioGrainDroneParts, audioGrainNote |
| 668 | `slgCloud()` | The cloud (each pass and at each key): the drone voice (6) plays while the transport does or a key is held; | audioGrainDroneParts, audioGrainNote, slgPosOf |
| 683 | `slgFileOf(float bufF)` | a place of the buffer (fraction) -> the file's | audioGrainFrom, audioGrainLen, audioGrainRate |
| 688 | `slgSyncSpeed()` | SYNC: the window over N bars |  |
| 692 | `slgSpeedNow()` |  | slgSyncSpeed |
| 693 | `slgPlayheadToStart()` |  | audioGrainScanTo, slWinMoved, slgPosOf |
| 698 | `slgSync()` | GRANU's buffer holds ~2.6 s at 44.1 kHz (the board's arena). | audioGrainLoad, audioGrainOpen, slgAllOff |
| 707 | `slgParams()` | the settings to the engine (each pass: a sequence lock, cheap) | audioGrainFocus, millis, slgSpeedNow |
| 721 | `slgVoiceFor(int key)` | the key's voice, else a free one, else the oldest |  |
| 727 | `slgKey(int key, int semis, float pos, bool on)` | a grain voice (pos < 0: the position, the last slice's) | audioGrainNote, audioGrainNotePos, millis, slgVoiceFor |
| 744 | `lg2n(float v, float lo, float hi)` |  | grvClamp |
| 745 | `slgFmt(int k, char* o, size_t n, float* norm)` | the page's K1-K4 | lg2n, slgSpeedNow |
| 766 | `slgEdit(int k, float d)` | a knob's move (d: a whole travel = 1) | grvClamp |
| 787 | `slLabels()` |  | fxParamName |
| 794 | `slEnter(uint8_t prev)` |  | audioGranular2SetBus, audioKeyPitchShift, slBrowseOpen |
| 802 | `slExit(uint8_t next)` |  | audioGrainOpen, audioGranular2SetBus, audioKeyPitchShift, seqTransportToggle, slRecStop, slStopAll |
| 811 | `slPlayBtn()` | F1 (2026-12-22): PLAY = the shared clock (SLICER's pattern, every sequencer's with it); | seqTransportToggle, slRecStop, slqEnsure |
| 824 | `slOptList(uint8_t* ids)` | the lines of the algorithm picked (PITCH PLAY first in each, 2026-12-11: the owner did not find the |  |
| 834 | `slOptId()` |  | grvClamp, slOptList |
| 835 | `slOptCount()` |  | slOptList |
| 836 | `slOptOnce(int i)` | a push / a toggle |  |
| 837 | `slCutsToggle()` |  | msgShow, slRecut |
| 843 | `slSetN(uint8_t n)` | B2: 8 slices (forward + reversed) or 16 (forward) | slPitchSet, slRecut, slStopAll |
| 852 | `slOptChange(int d)` |  | audioGrainIsLong, audioGrainLong, grvClamp, micros, millis, msgShow, slApply, slCutsToggle +8 |
| 897 | `slOptValue(int i, char* o, size_t n)` |  | audioGrainIsLong, audioGrainRate, audioGrainState, millis, slqFilled |
| 937 | `slPitchOn()` | PITCH PLAY (F4 twice): the keys in fourths (the NOTES layout, main.cpp's hwv2LayoutFor()), the GAMME's notes |  |
| 938 | `slSemisOf(int note)` | (the tonic of C4 = the sample's own pitch; the |  |
| 941 | `slPitchSet(bool on)` |  | msgShow, slRunStart, slStopAll |
| 947 | `slButton(uint8_t btn, bool pressed)` | the logical buttons: 1 REC (the files: encoder B's push since 2026-12-22), 3 the options | grvClamp, millis, slOptCount, slPitchSet, slRecStop, slqRecToggle |
| 959 | `slPpHeldSet(uint8_t id, int semis, bool on)` | PITCH PLAY's keys held over a run: the last one transposes it | millis |
| 970 | `slPitchKey(uint8_t row, uint8_t col, bool pressed)` | PITCH PLAY: a key = F1 at its pitch, while held (2026-12-11, the owner: "le pitch play disponible pour Portion, Break et Granu, [...] comme si on faisait un ... | audioStopGranular2, getMidiNote, millis, slPlay, slPpHeldSet, slRunStart, slSemisOf, slgKey |
| 984 | `slKey(uint8_t row, uint8_t col, bool pressed)` |  | audioClockMs, audioGrainScanTo, audioStopGranular2, millis, slBrkHeldSet, slKeySlice, slPitchKey, slPlay +6 |
| 1031 | `slFmt(int k, char* o, size_t n, float* norm)` | the last slice played's own values |  |
| 1040 | `slBrkParam(int k)` |  |  |
| 1041 | `slBrkFmt(int k, char* o, size_t n, float* norm)` |  | slBrkParam |
| 1042 | `slPotLive(int i, char* out, size_t n, float* norm)` |  | slBrkFmt, slFmt, slgFmt |
| 1049 | `slPots()` |  | applyFxPots, audioKeyPitchShift, grvClamp, potPopupShow, slApply, slBrkFmt, slBrkParam, slFmt +4 |
| 1091 | `slView(float* v0, float* v1)` | The view (STONE's): the whole file, or 3 x the window around it when the window is short (0.5 s at least) |  |
| 1099 | `slWinMoved()` | the window moved: the window's voices follow at once, the cuts after the last detent | millis, slApply, slEqual, slLiveSlice |
| 1106 | `slEnc(int ea, int eb)` | true: A taken (the window's start; the options' value) | abs, grvClamp, millis, msgShow, slBrowseMove, slOptChange, slOptCount, slOptId +3 |
| 1128 | `slPush()` | encoder B pushed (the joystick's click on the first board) | slBrowseOpen, slBrowsePick, slOptChange, slRecStop |
| 1134 | `slModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (acting at their release: held, slBtnHold()) | msgShow, slRecStop, slRunStart, slSetN, slStopAll, slgCloud |
| 1172 | `slJoy()` | The joystick (2026-12-08): X bends the sounding slices' speed (+-12 semitones, back at the centre), Y rolls the last slice played (up forward, down reversed; | audioClockMs, grvClamp, millis, slKeyOf, slPlay |
| 1197 | `slBtnHold(int i, bool on)` | B1..B3 held: what it does (main.cpp's hwv2QuickTick()) |  |
| 1200 | `slGridOf(const char* path, uint32_t lenMs)` | boucle.txt beside a REC loop (project.inc's pjLoopInfoWrite(): "PAS 16 BPM 120.00 MS 2000"): its steps, when the file is that loop (its length within 2 %: a ... |  |
| 1216 | `slTakeFollow()` | a REC take picked while it recorded (audio.wav), closed as master.wav beside its tracks | slLoad, slTakeName |
| 1224 | `slTick()` |  | audioComputeGranular2Slices, audioGrainVis, audioGranular2LoadGen, audioGranular2LoadInfo, audioGranular2Peak, audioGranular2SampleLenMs, audioGranular2SetBoost, audioGranular2ViewWave +35 |
| 1321 | `slPjGather(SlSaved& o)` |  | audioGrainIsLong |
| 1335 | `slPjApply(SlSaved& o)` |  | audioGrainIsLong, audioGrainLong, grvClamp, slLoad |
| 1360 | `slDrawBrowser(char* buf, size_t bufN)` |  | colRect, slBrRows, slTakeName, slTakePath |
| 1400 | `slHue(int slice)` | (8: 0..196, as before; 16 the same span) |  |
| 1401 | `slDraw(char* buf, size_t bufN)` |  | audioGrainScan, audioGrainState, audioGranular2LoadStage, colBgBegin, colBgPx, colBgRect, colRect, fKeysDraw +20 |
| 1579 | `slLeds()` |  | crdToIdx, getMidiNote, millis, slHue, slKeySlice, slSemisOf |
| 1603 | `simtSlicer(int k)` | The runner's metrics (simtSlicer()): 30 the slices (8 / 16), 31 the joystick's bend, 32 the roll's hits, 100 + i slice i's start; | audioGrainScan, audioGrainState, max, slOptId, slStart, slStepMsNow, slgSpeedNow, slqCount +1 |
| 1675 | `simtSlicerLoad(const char* path)` |  | slLoad |
| 1679 | `simtSlicerEnc(int n)` |  | slEnc |
| 1680 | `simtSlicerPush()` |  | slPush |

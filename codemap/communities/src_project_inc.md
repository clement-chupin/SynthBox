# src/project.inc

src/project.inc, lines 137-1190, 68 functions.

> REC and LOAD (2026-12-04, the owner: "une fonctionnalité REC dans tous les modes, qui permet de choisir d'enregistrer sur la carte sd : l'audio, la config actuelle (l'instrument choisi, le pattern édité, les paramètres, les automations de paramètres...), un screenshot de l'écran actuel" + "un mode LOAD qui vient charger une config, et qui nous place dans le dernier mode sélectionné"; picked: B1 + B3 together open REC, a config is the whole project). REC (HWV2: B1 + B3 pressed together, hwv2QuickTick()): a panel over the mode, B1 the AUDIO (the output, mono 16-bit 44.1 kHz, as DJ's "mix to the card": started, stopped by B1 again from the panel), B2 the CONFIG, B3 the SCREEN (the next frame without the panel, a 24-bit BMP). A key, an F key or encoder A's push closes it. Everything a panel saves goes in one folder, /PROJETS/Pnnn/ (projet.grv,

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (25), [include/grv_color.h](./include_grv_color_h.md) (22), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (21), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (20), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (12), [src/modes/micro.inc](./src_modes_micro_inc.md) (9), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (8), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (7), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (5), [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (5), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (5), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (4)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (23), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (20), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (16), [src/hw_test.cpp](./src_hw_test_cpp.md) (13), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 137 | `pjGather()` | the values kept elsewhere into the table's variables | audioFeKnobValue, fxCellStore, seqPatStore, slPjGather |
| 151 | `psRandomName(char* out, size_t n)` |  | random |
| 152 | `psWriteName(int num, const char* name)` |  | write |
| 162 | `psReadName(int num, char* out, size_t n)` |  |  |
| 172 | `psWordIdx(const char* const* list, int n, const char* w, size_t l)` | a word's place in its list (-1: not there) |  |
| 179 | `pjNextNum()` | The next folder's number: past the highest one there (a preset deleted leaves its number unused, so the newest stays the highest) | max |
| 192 | `pjFolder(char* out, size_t n)` | the panel's folder, made at its first save | pjNextNum |
| 208 | `pjWriteConfig(const char* p, uint32_t& sum, uint32_t& size)` | One write of projet.grv; its bytes' checksum (FNV-1a) and size, to compare with a read back | put, write |
| 229 | `pjCheckConfig(const char* p, uint32_t sum, uint32_t size)` | The file read back whole: the same size and checksum |  |
| 244 | `pjSaveConfig()` |  | delay, pjCheckConfig, pjFolder, pjGather, pjWriteConfig, psRandomName, psReadName, psWriteName |
| 269 | `pjApply()` | The engines told what the variables now say, then the saved mode entered. | applyAllFx, audioClearAllKeys, audioFeKnob, audioFeLoad, audioLoadKey, audioRack, audioRackApply, audioRackExit +24 |
| 378 | `pjLoadFile(const char* path)` | A project file read: the known entries of the right size written in place (0: read; |  |
| 417 | `pjCaptureFrame()` | ---- the screen ---- | colPixel |
| 432 | `pjWriteShot()` |  | pjFolder, write, xSemaphoreGive, xSemaphoreTake |
| 479 | `pjStemPath(int bus, char* p, size_t n)` |  |  |
| 483 | `pjStemsPrepare()` | the task: a file per bus (those left out at the loop's start are removed at its end) | audioRecStemActive, bpmF, micWavHeader, pjStemPath, smpBigAlloc |
| 505 | `pjStemsClose(bool keep)` | loop(), locked: the heard tracks' headers, every other file removed | audioRecStemBus, audioRecStemPeak, audioRecStemsStop, free, micWavHeader, pjStemPath |
| 523 | `pjStemsStart()` | loop(), the loop's start: the buses heard while it waited (see s_pjStemF) | audioRecStemActive, audioRecStemsStart, audioRecStemsStop, bpmF |
| 536 | `pjFade(int16_t x, uint32_t pos)` | the sample at pos of the take, faded in (and out at a loop's end) |  |
| 541 | `pjWriterStep()` | the task's pass (locked): the ring's frames to the card | audioRecStemBus, audioRecTake, audioRecTakeStems, pjFade, pjStemsPrepare, write |
| 572 | `pjRecTask(void*)` |  | pjWriterStep, vTaskDelay |
| 579 | `pjWriterStart()` | the task and its buffer, at the first take | smpBigAlloc, vSemaphoreDelete, xSemaphoreCreateMutex |
| 594 | `pjLoopLen()` | the loop's length: the shown mode's pattern (FM1 / DX7, MPC's bars, BEAT's PAS elsewhere), 16 steps where there is none | fmLen, seqCurLen, simtMpc |
| 602 | `pjLoopPos()` | where the pattern is, 0..L-1 | fmPos |
| 606 | `pjLoopBegin()` | loop() (the step block), no card: 0/L, what the ring holds is from before it, dropped; the loop from now | audioRecStemPeakReset, audioRecTake, audioSampleRate, bpmF, millis, pjStemsStart |
| 616 | `pjLoopStep()` | the shared clock's step block (main.cpp), after the step's notes: the loop's start at the pattern's step 1 | pjLoopBegin, pjLoopPos |
| 617 | `pjRecFinish()` | loop(), locked: the take closed (its length in the WAV's header) | audioRecLost, audioRecStop, audioSampleRate, micWavHeader, msgShow, pjStemsClose |
| 639 | `pjRecToggle()` |  | audioRecSource, audioRecStart, djRecording, ldLoad, ldMove, ldScan, micWavHeader, millis +4 |
| 672 | `pjListOpen()` | ---- the panel ---- The panel's 4th choice (2026-12-05, the owner: "une 4ème option de load config, ce serait un accès beaucoup plus simple que le mode dédié... | ldScan |
| 673 | `pjEnc(int d)` |  | ldMove, pjListOpen |
| 674 | `pjPushB()` |  | ldLoad, pjListOpen |
| 680 | `pjFnKey(uint8_t f)` | F1..F4 (0..3) while the panel is open: F4 the list (again: back), the others close it | pjListOpen |
| 684 | `pjBtnLabel(int i, char* lbl, size_t n)` |  |  |
| 688 | `pjOpen()` |  |  |
| 695 | `pjClose()` |  |  |
| 696 | `pjIsOpen()` |  |  |
| 697 | `pjButton(int i)` | B1..B3 while the panel is open | audioRecStop, micWavHeader, millis, pjLoopBegin, pjLoopLen, pjLoopPos, pjPushB, pjRecToggle +2 |
| 723 | `pjTick()` | loop() | audioRecTake, drawScreen, free, joyStepY, millis, msgShow, pjEnc, pjLoopBegin +3 |
| 747 | `pjDraw()` | drawScreen(), over the mode | colRect, millis |
| 817 | `ldScan()` | The projects of /PROJETS (the folders holding a projet.grv, newest first), each its name (2026-12-08, the owner: "un mode de gestion des preset enregistrés, ... | ldReadPreview, psReadName |
| 863 | `ldLoad()` |  | msgShow, pjApply, pjLoadFile |
| 874 | `ldRescanAt(int num)` | the list read again, the cursor on that folder (or where it was) | ldScan, min |
| 881 | `ldDeleteNow()` | the picked folder: its files, then itself (never anything outside it) | ldRescanAt |
| 901 | `ldNameOpen()` |  | psWordIdx, random |
| 912 | `ldNameStep(int col, int d)` | a wheel turned (stops at its list's ends) | grvClamp |
| 917 | `ldNameRandom()` |  | random |
| 918 | `ldNameSaveNow()` |  | msgShow, psWriteName |
| 927 | `ldAskLoad()` | The three actions, from any hook (done by ldTick()) |  |
| 928 | `ldB1()` |  | ldAskLoad |
| 933 | `ldB2()` |  | ldNameOpen, ldNameRandom |
| 938 | `ldB3()` |  |  |
| 943 | `ldPushB()` |  | ldAskLoad |
| 944 | `ldMove(int d)` |  |  |
| 946 | `ldEnc(int ea, int eb)` | Encoders (HWV2, main.cpp): naming, A the noun and B the adjective (a fast turn x4); | abs, ldMove, ldNameStep, millis |
| 957 | `ldEnter(uint8_t prev)` |  | ldScan |
| 959 | `ldButton(uint8_t btn, bool pressed)` | The old buttons (HWV1's B1 / B2 / B4; | ldB1, ldB2, ldB3 |
| 963 | `ldModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | ldB1, ldB2, ldB3 |
| 969 | `ldKey(uint8_t row, uint8_t col, bool pressed)` | the 16 keys: the list's first 16 (the picked key again: loaded) | ldAskLoad |
| 977 | `ldPots()` |  |  |
| 978 | `ldTick()` |  | joyStepY, ldDeleteNow, ldLoad, ldMove, ldNameSaveNow, ldNameStep, ldReadPreview, msgShow +1 |
| 997 | `ldLabels()` |  |  |
| 1001 | `ldReadPreview()` | the picked project's screen, if any | smpBigAlloc |
| 1020 | `ldLeds()` |  | crdToIdx |
| 1030 | `ldDrawNaming()` | two wheels: the noun, the adjective; the picked words in the middle, boxed | colRect |
| 1074 | `ldDraw(char* buf, size_t bufN)` |  | colBgBegin, colBgRect, colRect, ldDrawNaming |
| 1138 | `simtProj(int what)` | The test runner's metrics (pjopen, pjcount, pjnum, pjcfg, pjshot, pjrec, pjaudios, pjknob1) | audioFeKnobValue, ldScan, psWordIdx |
| 1174 | `sdCardLost()` | ---- the card pulled out / put back while running (2026-12-05, the owner: "je veux pouvoir retirer et remettre la carte sd en cours d'utilisation"): loop()'s... | audioDJCloseFiles, audioDJPlayPause, audioRecStop, audioSSCloseFiles, audioStopAllSamples, duoTsLive, lpRecEnd, micRecStop +2 |
| 1187 | `sdCardBack()` |  | msgShow |

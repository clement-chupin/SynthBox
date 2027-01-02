# src/project.inc

src/project.inc, lines 160-1496, 83 functions.

> REC and LOAD (2026-12-04, the owner: "une fonctionnalité REC dans tous les modes, qui permet de choisir d'enregistrer sur la carte sd : l'audio, la config actuelle (l'instrument choisi, le pattern édité, les paramètres, les automations de paramètres...), un screenshot de l'écran actuel" + "un mode LOAD qui vient charger une config, et qui nous place dans le dernier mode sélectionné"; picked: B1 + B3 together open REC, a config is the whole project). THE OPEN PROJECT (2027-01-02, the owner: "un gestionnaire de projet un peu mieux [...] quand j'enregistre une config, ça me crée un dossier spécifique à cette config, ou si j'enregistre des samples, ces samples vont dans ce dossier [...] réutilisant ces samples pour d'autres modes [...] quand on enregistre une config, on enregistre aussi un screenshot"): one folder, /PROJETS/Pnnn/, stays open (g_prjNum,

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (28), [include/grv_color.h](./include_grv_color_h.md) (24), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (23), [src/smp_import.cpp](./src_smp_import_cpp.md) (21), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (21), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (13), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (10), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (9), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (8), [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (8), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (8), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (8)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (26), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (20), [src/hw_test.cpp](./src_hw_test_cpp.md) (16), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (16), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (1), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 160 | `pjGather()` | the values kept elsewhere into the table's variables | audioFeKnobValue, fxCellStore, lpPjGather, seqPatStore, slPjGather |
| 175 | `psRandomName(char* out, size_t n)` |  | random |
| 176 | `psWriteName(int num, const char* name)` |  | write |
| 186 | `psReadName(int num, char* out, size_t n)` |  |  |
| 196 | `psWordIdx(const char* const* list, int n, const char* w, size_t l)` | a word's place in its list (-1: not there) |  |
| 203 | `pjNextNum()` | The next folder's number: past the highest one there (a preset deleted leaves its number unused, so the newest stays the highest) | max |
| 217 | `prjSounds(int num)` | The open project changed (-1: none): the recorders' folder, its name, whether it holds sounds | isAudioFile, recBase |
| 226 | `prjSet(int num)` |  | prjSounds, psReadName |
| 232 | `pjFolder(char* out, size_t n)` | the open project's folder, made (with its name) when there is none | pjNextNum, prjSet, psRandomName, psWriteName |
| 257 | `pjRefs(F fn)` | ---- the sounds a config uses ---- Every path a mode holds, as it holds it (fn(path, its room)): SAMPL's keys, LOOP's layers, SLICER, GRANU, SAMPS's pads, DR... |  |
| 274 | `pjCopyFree()` |  | free |
| 278 | `pjCopying()` |  |  |
| 279 | `pjFileSize(const char* p)` |  |  |
| 280 | `pjCopyPlan(const char* dir)` |  | min, pjFileSize, pjRefs, recBase, recWavBusy, smpBigAlloc |
| 308 | `pjCopySwap(bool toDst, int only = -1)` | the modes' paths: the source <-> the copy | pjRefs |
| 320 | `pjFindMoved()` | after a load: a sound missing from its project's folder, still in /REC | pjRefs, recBase |
| 328 | `pjWriteInfos(const char* dir)` | infos.txt: what the folder is, read on a computer | bpmF, pjRefs, put, write |
| 347 | `pjWriteConfig(const char* p, uint32_t& sum, uint32_t& size)` | One write of projet.grv; its bytes' checksum (FNV-1a) and size, to compare with a read back | put, write |
| 368 | `pjCheckConfig(const char* p, uint32_t sum, uint32_t size)` | The file read back whole: the same size and checksum |  |
| 383 | `pjSaveConfig(bool again = false)` | again: after a copy that failed, with the paths as they are | delay, micMapLoad, micTakePath, pjCheckConfig, pjCopyFree, pjCopyPlan, pjCopySwap, pjFolder +6 |
| 423 | `pjCopyPart(char* o, size_t n)` |  |  |
| 424 | `pjCopyAbort()` | the card gone | pjCopyFree |
| 429 | `pjCopyTick()` | loop(), the write reserve held: a step of the copies | msgShow, next, pjCopyFree, pjCopyPart, pjCopySwap, pjFileSize, pjSaveConfig, recAnyOpen +3 |
| 478 | `pjApply()` | The engines told what the variables now say, then the saved mode entered. | applyAllFx, audioClearAllKeys, audioFeKnob, audioFeLoad, audioLoadKey, audioRack, audioRackApply, audioRackExit +29 |
| 602 | `pjLoadFile(const char* path)` | A project file read: the known entries of the right size written in place (0: read; |  |
| 641 | `pjCaptureFrame()` | ---- the screen ---- | colPixel |
| 656 | `pjWriteShot()` |  | pjFolder, write, xSemaphoreGive, xSemaphoreTake |
| 703 | `pjStemPath(int bus, char* p, size_t n)` |  |  |
| 707 | `pjStemsPrepare()` | the task: a file per bus (those left out at the loop's start are removed at its end) | abort, audioRecStemActive, bpmF, pjStemPath, recWavOpen, smpBigAlloc |
| 726 | `pjStemsClose(bool keep)` | loop(), locked: the heard tracks' headers, every other file removed | abort, audioRecStemBus, audioRecStemPeak, audioRecStemsStop, finish, free, remove |
| 743 | `pjStemsStart()` | loop(), the loop's start: the buses heard while it waited (see s_pjStemW) | audioRecStemActive, audioRecStemsStart, audioRecStemsStop, bpmF |
| 756 | `pjFade(int16_t x, uint32_t pos)` | the sample at pos of the take, faded in (and out at a loop's end) |  |
| 761 | `pjWriterStep()` | the task's pass (locked): the ring's frames to the card | audioRecChannels, audioRecStemBus, audioRecTake, audioRecTakeStems, pjFade, pjStemsPrepare, write |
| 793 | `pjRecTask(void*)` |  | pjWriterStep, vTaskDelay |
| 800 | `pjWriterStart()` | the task and its buffer, at the first take | smpBigAlloc, vSemaphoreDelete, xSemaphoreCreateMutex |
| 815 | `pjLoopLen()` | the loop's length: the shown mode's pattern (FM1 / DX7, MPC's bars, BEAT's PAS elsewhere), 16 steps where there is none | fmLen, seqCurLen, simtMpc |
| 823 | `pjLoopPos()` | where the pattern is, 0..L-1 | fmPos |
| 827 | `pjLoopBegin()` | loop() (the step block), no card: 0/L, what the ring holds is from before it, dropped; the loop from now | audioRecStemPeakReset, audioRecTake, audioSampleRate, bpmF, millis, pjStemsStart |
| 841 | `pjLoopStep()` |  | pjLoopBegin, pjLoopPos |
| 852 | `pjMasterPath(char* o, size_t n)` | The take for SLICER / SAMPL at once (2026-12-27, the owner: "ça bug un peu quand je fais FM1 et/ou DRUMS > record via B1 > utiliser de ce record dans le SLICER. |  |
| 856 | `pjLoopInfoWrite(uint32_t frames, uint32_t rate)` | loop(), the card's write reserve held: boucle.txt beside the loop | bpmF, write |
| 868 | `pjRecFinish()` | loop(), locked: the take closed (its length in the WAV's header) | audioRecLost, audioRecStop, audioSampleRate, finish, msgShow, pjLoopInfoWrite, pjMasterPath, pjStemsClose +3 |
| 905 | `pjRecToggle()` |  | abort, audioRecSource, audioRecStart, djRecording, ldLoad, ldMove, ldScan, max +7 |
| 941 | `pjListOpen()` | ---- the panel ---- The panel's 4th choice (2026-12-05, the owner: "une 4ème option de load config, ce serait un accès beaucoup plus simple que le mode dédié... | ldScan |
| 942 | `pjEnc(int d)` |  | ldMove, pjListOpen |
| 943 | `pjPushB()` |  | ldLoad, pjListOpen |
| 949 | `pjFnKey(uint8_t f)` | F1..F4 (0..3) while the panel is open: F4 the list (again: back), the others close it | pjListOpen |
| 953 | `pjBtnLabel(int i, char* lbl, size_t n)` |  |  |
| 957 | `pjOpen()` |  |  |
| 963 | `pjClose()` |  |  |
| 964 | `pjIsOpen()` |  |  |
| 965 | `pjButton(int i)` | B1..B3 while the panel is open | abort, audioRecStop, millis, pjCopying, pjLoopLen, pjMasterPath, pjPushB, pjRecToggle +5 |
| 1003 | `pjTick()` | loop() | audioRecTake, drawScreen, free, joyStepY, millis, pjCopyTick, pjEnc, pjRecFinish +2 |
| 1026 | `pjDraw()` | drawScreen(), over the mode | colRect, millis, min, pjCopying |
| 1103 | `ldScan()` | The projects of /PROJETS (the folders holding a projet.grv, newest first), each its name (2026-12-08, the owner: "un mode de gestion des preset enregistrés, ... | ldReadPreview, psReadName |
| 1147 | `ldLoad()` |  | msgShow, pjApply, pjCopying, pjLoadFile, prjSet |
| 1160 | `ldRescanAt(int num)` | the list read again, the cursor on that folder (or where it was) | ldScan, min |
| 1167 | `ldDeleteNow()` | the picked folder: its files, then itself (never anything outside it) | isAudioFile, ldRescanAt, pjCopying, prjSet, recAnyOpen, recBase, remove, smpCachePath |
| 1195 | `ldNameOpen()` |  | psWordIdx, random |
| 1206 | `ldNameStep(int col, int d)` | a wheel turned (stops at its list's ends) | grvClamp |
| 1211 | `ldNameRandom()` |  | random |
| 1212 | `ldNameSaveNow()` |  | msgShow, psWriteName |
| 1221 | `ldAskLoad()` | The three actions, from any hook (done by ldTick()) |  |
| 1222 | `ldB1()` |  | ldAskLoad |
| 1227 | `ldB2()` |  | ldNameOpen, ldNameRandom |
| 1232 | `ldB3()` |  |  |
| 1237 | `ldPushB()` |  | ldAskLoad |
| 1238 | `ldMove(int d)` |  |  |
| 1240 | `ldEnc(int ea, int eb)` | Encoders (HWV2, main.cpp): naming, A the noun and B the adjective (a fast turn x4); | abs, ldMove, ldNameStep, millis |
| 1251 | `ldEnter(uint8_t prev)` |  | ldScan |
| 1253 | `ldButton(uint8_t btn, bool pressed)` | The old buttons (HWV1's B1 / B2 / B4; | ldB1, ldB2, ldB3 |
| 1257 | `ldModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | ldB1, ldB2, ldB3 |
| 1263 | `ldKey(uint8_t row, uint8_t col, bool pressed)` | the 16 keys: the list's first 16 (the picked key again: loaded) | ldAskLoad |
| 1271 | `ldPots()` |  |  |
| 1272 | `ldTick()` |  | joyStepY, ldDeleteNow, ldLoad, ldMove, ldNameSaveNow, ldNameStep, ldReadPreview, msgShow +1 |
| 1291 | `ldLabels()` |  |  |
| 1296 | `ldReadPreview()` | the picked project's sounds and its screen, if any | prjSounds, smpBigAlloc |
| 1316 | `ldLeds()` |  | crdToIdx |
| 1326 | `ldDrawNaming()` | two wheels: the noun, the adjective; the picked words in the middle, boxed | colRect |
| 1370 | `ldDraw(char* buf, size_t bufN)` |  | colBgBegin, colBgRect, colRect, ldDrawNaming |
| 1435 | `simtProj(int what)` | The test runner's metrics (pjopen, pjcount, pjnum, pjcfg, pjshot, pjrec, pjaudios, pjknob1) | audioFeKnobValue, ldScan, pjCopying, pjRefs, prjSounds, psWordIdx, recDir |
| 1478 | `sdCardLost()` | ---- the card pulled out / put back while running (2026-12-05, the owner: "je veux pouvoir retirer et remettre la carte sd en cours d'utilisation"): loop()'s... | audioDJCloseFiles, audioDJPlayPause, audioRecStop, audioSSCloseFiles, audioStopAllSamples, duoTsLive, finish, lpRecEnd +5 |
| 1493 | `sdCardBack()` |  | msgShow |

# src/project.inc

src/project.inc, lines 88-822, 54 functions.

> REC and LOAD (2026-12-04, the owner: "une fonctionnalité REC dans tous les modes, qui permet de choisir d'enregistrer sur la carte sd : l'audio, la config actuelle (l'instrument choisi, le pattern édité, les paramètres, les automations de paramètres...), un screenshot de l'écran actuel" + "un mode LOAD qui vient charger une config, et qui nous place dans le dernier mode sélectionné"; picked: B1 + B3 together open REC, a config is the whole project). REC (HWV2: B1 + B3 pressed together, hwv2QuickTick()): a panel over the mode, B1 the AUDIO (the output, mono 16-bit 44.1 kHz, as DJ's "mix to the card": started, stopped by B1 again from the panel), B2 the CONFIG, B3 the SCREEN (the next frame without the panel, a 24-bit BMP). A key, an F key or encoder A's push closes it. Everything a panel saves goes in one folder, /PROJETS/Pnnn/ (projet.grv,

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (22), [include/grv_color.h](./include_grv_color_h.md) (22), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (21), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (10), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (6), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (6), [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](./src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) (4), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (3), [src/modes/micro.inc](./src_modes_micro_inc.md) (3), [src/main.cpp § GLOBALS](./src_main_cpp_GLOBALS.md) (3), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (2), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2)

Called from: [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (19), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (17), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (16), [src/hw_test.cpp](./src_hw_test_cpp.md) (8), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 88 | `pjGather()` | the values kept elsewhere into the table's variables | audioFeKnobValue, seqPatStore |
| 100 | `psRandomName(char* out, size_t n)` |  | random |
| 101 | `psWriteName(int num, const char* name)` |  | write |
| 110 | `psReadName(int num, char* out, size_t n)` |  |  |
| 120 | `psWordIdx(const char* const* list, int n, const char* w, size_t l)` | a word's place in its list (-1: not there) |  |
| 127 | `pjNextNum()` | The next folder's number: past the highest one there (a preset deleted leaves its number unused, so the newest stays the highest) | max |
| 140 | `pjFolder(char* out, size_t n)` | the panel's folder, made at its first save | pjNextNum |
| 155 | `pjSaveConfig()` |  | pjFolder, pjGather, psRandomName, psReadName, psWriteName, write |
| 180 | `pjApply()` | The engines told what the variables now say, then the saved mode entered. | applyAllFx, audioClearAllKeys, audioFeKnob, audioFeLoad, audioLoadKey, audioRack, audioRackApply, audioRackExit +11 |
| 232 | `pjLoadFile(const char* path)` | A project file read: the known entries of the right size written in place (0: read; |  |
| 257 | `pjCaptureFrame()` | ---- the screen ---- | colPixel |
| 272 | `pjWriteShot()` |  | pjFolder, write |
| 301 | `pjRecDrain()` | ---- the audio ---- | audioRecTake, write |
| 311 | `pjRecToggle()` |  | audioRecSource, audioRecStart, audioRecStop, audioSampleRate, djRecording, ldLoad, ldMove, ldScan +4 |
| 340 | `pjListOpen()` | ---- the panel ---- The panel's 4th choice (2026-12-05, the owner: "une 4ème option de load config, ce serait un accès beaucoup plus simple que le mode dédié... | ldScan |
| 341 | `pjEnc(int d)` |  | ldMove, pjListOpen |
| 342 | `pjPushB()` |  | ldLoad, pjListOpen |
| 348 | `pjFnKey(uint8_t f)` | F1..F4 (0..3) while the panel is open: F4 the list (again: back), the others close it | pjListOpen |
| 352 | `pjBtnLabel(int i, char* lbl, size_t n)` |  |  |
| 356 | `pjOpen()` |  |  |
| 363 | `pjClose()` |  |  |
| 364 | `pjIsOpen()` |  |  |
| 365 | `pjButton(int i)` | B1..B3 while the panel is open | pjPushB, pjRecToggle, pjSaveConfig, smpBigAlloc |
| 375 | `pjTick()` | loop() | drawScreen, free, joyStepY, millis, msgShow, pjEnc, pjRecDrain, pjWriteShot |
| 391 | `pjDraw()` | drawScreen(), over the mode | colRect, millis |
| 457 | `ldScan()` | The projects of /PROJETS (the folders holding a projet.grv, newest first), each its name (2026-12-08, the owner: "un mode de gestion des preset enregistrés, ... | ldReadPreview, psReadName |
| 502 | `ldLoad()` |  | msgShow, pjApply, pjLoadFile |
| 513 | `ldRescanAt(int num)` | the list read again, the cursor on that folder (or where it was) | ldScan, min |
| 519 | `ldDeleteNow()` | the picked folder: its files, then itself (never anything outside it) | ldRescanAt |
| 539 | `ldNameOpen()` |  | psWordIdx, random |
| 550 | `ldNameStep(int col, int d)` | a wheel turned (stops at its list's ends) | grvClamp |
| 555 | `ldNameRandom()` |  | random |
| 556 | `ldNameSaveNow()` |  | msgShow, psWriteName |
| 565 | `ldAskLoad()` | The three actions, from any hook (done by ldTick()) |  |
| 566 | `ldB1()` |  | ldAskLoad |
| 571 | `ldB2()` |  | ldNameOpen, ldNameRandom |
| 576 | `ldB3()` |  |  |
| 581 | `ldPushB()` |  | ldAskLoad |
| 582 | `ldMove(int d)` |  |  |
| 584 | `ldEnc(int ea, int eb)` | Encoders (HWV2, main.cpp): naming, A the noun and B the adjective (a fast turn x4); | abs, ldMove, ldNameStep, millis |
| 595 | `ldEnter(uint8_t prev)` |  | ldScan |
| 597 | `ldButton(uint8_t btn, bool pressed)` | The old buttons (HWV1's B1 / B2 / B4; | ldB1, ldB2, ldB3 |
| 601 | `ldModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | ldB1, ldB2, ldB3 |
| 607 | `ldKey(uint8_t row, uint8_t col, bool pressed)` | the 16 keys: the list's first 16 (the picked key again: loaded) | ldAskLoad |
| 615 | `ldPots()` |  |  |
| 616 | `ldTick()` |  | joyStepY, ldDeleteNow, ldLoad, ldMove, ldNameSaveNow, ldNameStep, ldReadPreview, msgShow +1 |
| 635 | `ldLabels()` |  |  |
| 639 | `ldReadPreview()` | the picked project's screen, if any | smpBigAlloc |
| 658 | `ldLeds()` |  | crdToIdx |
| 668 | `ldDrawNaming()` | two wheels: the noun, the adjective; the picked words in the middle, boxed | colRect |
| 712 | `ldDraw(char* buf, size_t bufN)` |  | colBgBegin, colBgRect, colRect, ldDrawNaming |
| 776 | `simtProj(int what)` | The test runner's metrics (pjopen, pjcount, pjnum, pjcfg, pjshot, pjrec, pjaudios, pjknob1) | audioFeKnobValue, ldScan, psWordIdx |
| 806 | `sdCardLost()` | ---- the card pulled out / put back while running (2026-12-05, the owner: "je veux pouvoir retirer et remettre la carte sd en cours d'utilisation"): loop()'s... | audioDJCloseFiles, audioDJPlayPause, audioRecStop, audioSSCloseFiles, audioStopAllSamples, duoTsLive, lpRecEnd, micRecStop +1 |
| 819 | `sdCardBack()` |  | msgShow |

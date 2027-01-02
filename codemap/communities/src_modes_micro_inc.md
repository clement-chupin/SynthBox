# src/modes/micro.inc

src/modes/micro.inc, lines 44-1361, 83 functions.

> MODE_MICRO — the device's audio input: listen, record, play (2026-11-30, the owner: "un mode micro permettant de lire, d'enregistrer et de jouer les entrées de l'appareil"; then "enregistrer et lire plusieurs samples via les touches [...] les raccourcir, les allonger, un peu comme le mode stone"). HWV2's ES8388 ADC (I2S full duplex, src/audio_out_esp32.cpp; codec_es8388_input()): the 16 keys   16 samples, one per key (the first board's sample keys 0..15, borrowed while in the mode: audioKeysBorrow()), held = it plays on its window (audioPlayKeyWin()); the last key touched is the one the knobs edit F1 / PLAY     ÉCOUTE: the input heard (through the master FX) F2            REC armed: the next key pressed records into it, while held (a tap: until the key or F2 again). An EMPTY key records at once, unarmed (2026-12-05, the owner: "pouvoir directement record sans devoir faire B2 à chaque ...

Calls into: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (51), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (28), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (26), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (17), [include/grv_color.h](./include_grv_color_h.md) (17), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (16), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (8), [src/main.cpp](./src_main_cpp.md) (7), [src/smp_import.cpp](./src_smp_import_cpp.md) (6), [src/modes/browser.inc](./src_modes_browser_inc.md) (5), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (57), [src/hw_test.cpp](./src_hw_test_cpp.md) (18), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (8), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/project.inc](./src_project_inc.md) (5), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/modes/grain.inc](./src_modes_grain_inc.md) (2), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (2), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 44 | `micNrStr(char* o, size_t n)` | the noise reduction (K3 on the page ENTREE, 2026-12-05, the owner: "pouvoir régler le gain et la réduction de bruit d'entrée"): 0 off, then the gate's thresh... |  |
| 76 | `micHas(int k)` |  |  |
| 77 | `micFilePath(int k)` |  | codec_es8388_input |
| 83 | `codec_es8388_input(int, int gainDb)` |  |  |
| 84 | `simPgaDbGet(void)` | (simulator/audio_out_web.c: the phone's microphone scaled by it) |  |
| 93 | `rackInputPoll()` |  | audioInputSetChannel, audioInputSetGain, audioInputSetGate, audioInputSetGateAuto, audioInputSetMonitor, codec_es8388_input, load |
| 107 | `micTakePath(int n, char* out, size_t sz)` |  |  |
| 108 | `micApply()` |  | audioInputNoiseScale, audioInputSetChannel, audioInputSetGain, audioInputSetGate, audioInputSetGateAuto, audioInputSetMonitor, audioInputSetTone, audioSampleLevel +1 |
| 130 | `micSlotOf(uint8_t row, uint8_t col)` | the key (row, col) -> its slot: the 4 x 4 from its top-left key (HWV2's COLS layout: the first board's columns 7..4); |  |
| 134 | `micWavHeader(File& f, uint32_t samples)` |  | audioSampleRate, write |
| 145 | `micMapSave()` | ---- the keys' map on the card ---- | micFilePath, write |
| 161 | `micMapLoad()` | once: the keys' map, the next take's number | micTakePath, smpBigAlloc |
| 191 | `micLoadSlot(int k)` |  | audioLoadKey, micFilePath, micTakePath |
| 198 | `micSlotName(int k, char* o, size_t n)` | the key's name on screen: the take (MIC012) or the file, without its extension | micFilePath, micTakePath |
| 209 | `micRecStart(int slot)` | ---- recording ---- | abort, audioRecSource, audioRecStart, audioStopKey, micMapLoad, millis, msgShow, recWavOpen |
| 225 | `micDrain()` | what the audio task recorded since the last pass, to the card | audioRecTake, write |
| 244 | `micRetryTick()` | A key whose load failed is asked again (2026-12-11, the owner: "suite à l'enregistrement successif de plusieurs cases, les premiers samples enregistrés ne se... | audioKeyError, audioKeyLoaded, audioKeySourced, micHas, micLoadSlot, millis |
| 262 | `micTakeFollow()` | A key on a REC take (2026-12-27): a file being recorded again is stopped (the loader reads it again once closed), and a take picked while it recorded (audio.... | audioKeyLoaded, audioStopKey, micLoadSlot, millis, recWavBusy |
| 284 | `micLoadDraw(int k)` | A full key not loaded yet (2026-12-24, the owner: "certains reste bloqué en LOADING..., je veux un affichage de chargement en pourcentage, et un affichage de... | audioKeyLoadStage, micFilePath, recWavBusy |
| 314 | `micTakeReady(uint8_t slot, const char* path, float boost)` | (a /REC take by its number, a project's by its path) | micLoadSlot, micMapSave |
| 323 | `micRecStop()` |  | audioRecLost, audioRecStop, finish, heap_caps_get_free_size, micDrain, micTakeReady, msgShow, remove |
| 352 | `micBrRows()` | ---- the files: the browser (an empty key, F4) ---- |  |
| 353 | `micBrMove(int d)` |  | micBrRows |
| 359 | `micBrSync()` | after a folder change: on its first entry | micBrMove |
| 362 | `micBrowseOpen(int k)` |  | djBrowse, micBrMove, micFilePath, micMapLoad, msgShow, prjBrowseSeed |
| 377 | `micSetFile(int k, const char* path)` | a card's file on key k (its settings back to the defaults) | audioRecReplayBoost, audioStopKey, micLoadSlot, recIsOutTake |
| 389 | `micBrowsePick()` |  | djBrowse, djBrowseUp, djEntryPath, micBrSync, micMapSave, micRecStart, micSetFile, msgShow |
| 422 | `micBrowseBack()` | the joystick left: the parent folder | djBrowseUp, micBrSync, micPlaySlot |
| 427 | `micWinMs(int k)` | ---- the play: SOLO, FILE (the queue) ---- | audioKeyLengthMs |
| 432 | `micQStart()` | the head plays, once (in its direction), to its window's end | audioKeyLoaded, micHas, micPlaySlot, micWinMs, millis |
| 442 | `micQClear()` |  | audioStopKey |
| 446 | `micQAdd(int k)` | a key joins the loop (the oldest overwritten when 16 are queued) | micQStart |
| 452 | `micQTick()` |  | micQStart, millis |
| 458 | `micLabels()` |  | fxParamName |
| 464 | `micEnter(uint8_t prev)` |  | audioClearAllKeys, audioKeysBorrow, audioKeysSetBus, micApply, micLoadSlot, micMapLoad, smqExit |
| 476 | `micExit(uint8_t next)` |  | audioInputSetGate, audioInputSetMonitor, audioKeyPitchShift, audioKeysReturn, audioKeysSetBus, audioStopAllSamples, micMapSave, micQClear +5 |
| 497 | `micPlay()` | F1 / PLAY: the pattern (2026-12-22, the owner: "je veux intégrer dans SAMPL la possibilité de play / rec un pattern"; | seqTransportToggle, smqEnsure |
| 498 | `micMonToggle()` |  | micApply |
| 499 | `micButton(uint8_t btn, bool pressed)` |  | smqRecToggle |
| 509 | `micPlaySlot(int k)` |  | audioKeyPitchShift, audioPlayKeyWin, audioStopKey |
| 538 | `smqEnsure()` |  | smpBigAlloc |
| 546 | `smqLen()` |  |  |
| 547 | `smqPos()` |  | seqAbsStep, smqLen |
| 548 | `smqAllOff()` |  | audioStopKey |
| 551 | `smqPatClear()` |  | msgShow, smqAllOff, smqEnsure |
| 559 | `smqPatStep(int d)` |  | smqEnsure |
| 567 | `smqStepPlay()` | From the shared tick, at each new step (SAMPL shown: its keys are borrowed only there). | audioStopKey, micHas, micPlaySlot, millis, seqAbsStep, smqPos |
| 587 | `smqPoll()` | Every loop() pass: the transport stopped, the pattern's keys end; | seqAbsStep, smqAllOff |
| 594 | `smqRecToggle()` |  | msgShow, smqEnsure, smqLen |
| 600 | `smqLenChange(bool twice)` |  | bigPopupShow, seqLenPopup, smqEnsure, smqLen |
| 613 | `smqSlot(SmqStep& st, uint8_t ev)` |  |  |
| 619 | `smqRecordPress(int key)` | A key played under REC (the keys' task: memory only). | bpmF, millis, smqLen, smqSlot |
| 648 | `smqRecordRelease(int key)` |  | bpmF, grvClamp, millis, smqLen |
| 659 | `smqExit()` | (SAMPL left: its keys go back) | smqAllOff |
| 660 | `smqCount()` |  | smqLen |
| 674 | `micOptPush(int i)` | (an action: B pushed only, not a turn) |  |
| 675 | `micAllBits(uint8_t bit)` | the full keys: 1 all have the bit, 0 none, -1 mixed (or none full) | micHas |
| 680 | `micOptChange(int d)` |  | grvClamp, micAllBits, micApply, micBrowseOpen, micHas, micMonToggle, micQClear, millis +3 |
| 712 | `micOptValue(int i, char* o, size_t n)` |  | micAllBits, micHas, micNrStr |
| 735 | `micView(const MicSlot& m, float* v0, float* v1)` |  | audioKeyLengthMs, audioKeyPlayFrac |
| 750 | `micEnc(int ea, int eb)` | A: the start, B: the end, a pixel of the view a detent (8 turned fast) | abs, audioKeyLengthMs, grvClamp, micBrMove, micHas, micOptChange, micOptPush, micPlaySlot +2 |
| 779 | `micPageToggle()` | encoder B's push (the files: the line picked) | micBrowsePick, micOptChange |
| 785 | `micDelete()` |  | audioUnloadKey, micHas, micMapSave, micTakePath, msgShow, remove |
| 796 | `micClearAll()` | B3 held, then B3 (2026-12-07, the owner: "retirer tous les samples assignés"): every key emptied, no file removed | audioStopAllSamples, audioUnloadKey, micHas, micMapSave, micQClear, msgShow |
| 805 | `micModeBtn(int i, char* lbl, size_t n, bool act)` | B1 loop, B2 reverse (the selected key), B3 delete (hwv2ModeBtn()) | micClearAll, micDelete, micHas |
| 823 | `micBtnHold(int i, bool on)` | B1..B3 held 0.5 s (main.cpp's hwv2QuickTick()): B3 asks to empty every key; B1 / B2 as pressed | micHas, micModeBtn, msgShow |
| 833 | `micKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: no card work here, see s_micReqStart) | audioStopKey, micHas, micPlaySlot, micQAdd, micSlotOf, millis, smqRecordPress, smqRecordRelease |
| 872 | `micPots()` |  | applyFxPots, grvClamp, micApply, potAcc |
| 924 | `micLiveSend()` | The selected key's settings to it while it sounds, at most every 30 ms and only once a change waits: its window, pitch and direction live (audioKeyWin(), tri... | audioKeyPitchShift, audioKeyPlayFrac, audioKeyWin, micHas, millis |
| 939 | `micVolFollow()` | The volume while keys sound (2026-12-07, the owner: "manque de synchronicité entre la lecture du sample et le volume master [...] changer le volume en même t... | audioKeyPlayFrac, audioKeyWin, audioSampleLevel, micApply, micHas, millis |
| 955 | `micToneStr(char* out, size_t n)` |  |  |
| 960 | `micPotLive(int i, char* out, size_t n, float* norm)` | K1..K4's values for the catch (potLive()) | micNrStr, micToneStr |
| 978 | `micTick()` |  | audioInputPeak, grvClamp, micBrMove, micBrowseBack, micBrowseOpen, micBrowsePick, micDrain, micLiveSend +11 |
| 1045 | `micScope(int y0, int h)` | The screen, no popup (the owner: "pas de pop up si l'information est déjà présente sur l'écran"): the input's meter, the selected key's waveform with its win... | audioInputScope, smpBigAlloc |
| 1066 | `micDraw(char* buf, size_t bufN)` |  | audioKeyLengthMs, audioKeyLoadStage, audioKeyPlayFrac, audioKeyViewWave, colRect, fKeysDraw, micBrRows, micHas +11 |
| 1288 | `micLeds()` |  | crdToIdx, micHas, micSlotOf |
| 1304 | `simtMicro(int k)` | the test runner | audioInputNoise, audioInputNoiseFloor, audioKeyLoadStage, audioKeyLoaded, micFilePath, micHas, recWavBusy, smqCount +1 |
| 1355 | `simtMicDir(const char* p)` | the runner's micdir PATH |  |
| 1356 | `simtMicNr(int pct)` | the runner's micnr PCT (the anti-noise) | grvClamp, micApply |
| 1357 | `simtMicZoom()` |  |  |
| 1358 | `simtMicPlay()` |  | audioKeyPlayFrac |
| 1359 | `simtMicArm()` | the runner's micarm (F2 until 2026-12-22) |  |
| 1360 | `simtMicMon()` | the runner's micmon (F1 until 2026-12-22) | micMonToggle |

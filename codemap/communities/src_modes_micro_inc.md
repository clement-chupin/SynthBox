# src/modes/micro.inc

src/modes/micro.inc, lines 44-1322, 81 functions.

> MODE_MICRO — the device's audio input: listen, record, play (2026-11-30, the owner: "un mode micro permettant de lire, d'enregistrer et de jouer les entrées de l'appareil"; then "enregistrer et lire plusieurs samples via les touches [...] les raccourcir, les allonger, un peu comme le mode stone"). HWV2's ES8388 ADC (I2S full duplex, src/audio_out_esp32.cpp; codec_es8388_input()): the 16 keys   16 samples, one per key (the first board's sample keys 0..15, borrowed while in the mode: audioKeysBorrow()), held = it plays on its window (audioPlayKeyWin()); the last key touched is the one the knobs edit F1 / PLAY     ÉCOUTE: the input heard (through the master FX) F2            REC armed: the next key pressed records into it, while held (a tap: until the key or F2 again). An EMPTY key records at once, unarmed (2026-12-05, the owner: "pouvoir directement record sans devoir faire B2 à chaque ...

Calls into: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (50), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (28), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (23), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (17), [include/grv_color.h](./include_grv_color_h.md) (17), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (15), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (8), [src/main.cpp](./src_main_cpp.md) (7), [src/modes/browser.inc](./src_modes_browser_inc.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/smp_import.cpp](./src_smp_import_cpp.md) (3), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (3)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (54), [src/hw_test.cpp](./src_hw_test_cpp.md) (17), [src/project.inc](./src_project_inc.md) (9), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (8), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (3), [src/modes/loop.inc](./src_modes_loop_inc.md) (3), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (3), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/modes/dj.inc](./src_modes_dj_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 44 | `micNrStr(char* o, size_t n)` | the noise reduction (K3 on the page ENTREE, 2026-12-05, the owner: "pouvoir régler le gain et la réduction de bruit d'entrée"): 0 off, then the gate's thresh... |  |
| 74 | `micHas(int k)` |  |  |
| 75 | `micFilePath(int k)` |  | codec_es8388_input |
| 81 | `codec_es8388_input(int, int gainDb)` |  |  |
| 90 | `rackInputPoll()` |  | audioInputSetChannel, audioInputSetGain, audioInputSetGate, audioInputSetGateAuto, audioInputSetMonitor, codec_es8388_input, load |
| 104 | `micTakePath(int n, char* out, size_t sz)` |  |  |
| 105 | `micApply()` |  | audioInputNoiseScale, audioInputSetChannel, audioInputSetGain, audioInputSetGate, audioInputSetGateAuto, audioInputSetMonitor, audioInputSetTone, audioSampleLevel +1 |
| 127 | `micSlotOf(uint8_t row, uint8_t col)` | the key (row, col) -> its slot: the 4 x 4 from its top-left key (HWV2's COLS layout: the first board's columns 7..4); |  |
| 131 | `micWavHeader(File& f, uint32_t samples)` |  | audioSampleRate, write |
| 142 | `micMapSave()` | ---- the keys' map on the card ---- | micFilePath, write |
| 157 | `micMapLoad()` | once: the keys' map, the next take's number | micTakePath, smpBigAlloc |
| 188 | `micLoadSlot(int k)` |  | audioLoadKey, micFilePath, micTakePath |
| 195 | `micSlotName(int k, char* o, size_t n)` | the key's name on screen: the take (MIC012) or the file, without its extension | micFilePath, micTakePath |
| 206 | `micRecStart(int slot)` | ---- recording ---- | audioRecSource, audioRecStart, audioStopKey, begin, micMapLoad, micTakePath, micWavHeader, millis +1 |
| 222 | `micDrain()` | what the audio task recorded since the last pass, to the card | audioRecTake, write |
| 242 | `micRetryTick()` | A key whose load failed is asked again (2026-12-11, the owner: "suite à l'enregistrement successif de plusieurs cases, les premiers samples enregistrés ne se... | audioKeyError, audioKeyLoaded, audioKeySourced, micHas, micLoadSlot, millis |
| 260 | `micLoadDraw(int k)` | A full key not loaded yet (2026-12-24, the owner: "certains reste bloqué en LOADING..., je veux un affichage de chargement en pourcentage, et un affichage de... | audioKeyLoadStage |
| 287 | `micTakeReady(uint8_t slot, int16_t take, float boost)` |  | micLoadSlot, micMapSave |
| 295 | `micRecStop()` |  | audioRecLost, audioRecStop, finish, micDrain, micTakeReady, micWavHeader |
| 317 | `micBrRows()` | ---- the files: the browser (an empty key, F4) ---- |  |
| 318 | `micBrMove(int d)` |  | micBrRows |
| 324 | `micBrSync()` | after a folder change: on its first entry | micBrMove |
| 327 | `micBrowseOpen(int k)` |  | djBrowse, micBrMove, micFilePath, micMapLoad, msgShow |
| 341 | `micSetFile(int k, const char* path)` | a card's file on key k (its settings back to the defaults) | audioRecReplayBoost, audioStopKey, micLoadSlot |
| 353 | `micBrowsePick()` |  | djBrowse, djBrowseUp, djEntryPath, micBrSync, micMapSave, micRecStart, micSetFile, msgShow |
| 386 | `micBrowseBack()` | the joystick left: the parent folder | djBrowseUp, micBrSync, micPlaySlot |
| 391 | `micWinMs(int k)` | ---- the play: SOLO, FILE (the queue) ---- | audioKeyLengthMs |
| 396 | `micQStart()` | the head plays, once (in its direction), to its window's end | audioKeyLoaded, micHas, micPlaySlot, micWinMs, millis |
| 406 | `micQClear()` |  | audioStopKey |
| 410 | `micQAdd(int k)` | a key joins the loop (the oldest overwritten when 16 are queued) | micQStart |
| 416 | `micQTick()` |  | micQStart, millis |
| 422 | `micLabels()` |  | fxParamName |
| 428 | `micEnter(uint8_t prev)` |  | audioClearAllKeys, audioKeysBorrow, audioKeysSetBus, micApply, micLoadSlot, micMapLoad, smqExit |
| 440 | `micExit(uint8_t next)` |  | audioInputSetGate, audioInputSetMonitor, audioKeyPitchShift, audioKeysReturn, audioKeysSetBus, audioStopAllSamples, micMapSave, micQClear +5 |
| 461 | `micPlay()` | F1 / PLAY: the pattern (2026-12-22, the owner: "je veux intégrer dans SAMPL la possibilité de play / rec un pattern"; | seqTransportToggle, smqEnsure |
| 462 | `micMonToggle()` |  | micApply |
| 463 | `micButton(uint8_t btn, bool pressed)` |  | smqRecToggle |
| 473 | `micPlaySlot(int k)` |  | audioKeyPitchShift, audioPlayKeyWin, audioStopKey |
| 502 | `smqEnsure()` |  | smpBigAlloc |
| 510 | `smqLen()` |  |  |
| 511 | `smqPos()` |  | seqAbsStep, smqLen |
| 512 | `smqAllOff()` |  | audioStopKey |
| 515 | `smqPatClear()` |  | msgShow, smqAllOff, smqEnsure |
| 524 | `smqPatStep(int d)` |  | smqEnsure |
| 532 | `smqStepPlay()` | From the shared tick, at each new step (SAMPL shown: its keys are borrowed only there). | audioStopKey, micHas, micPlaySlot, millis, seqAbsStep, smqPos |
| 552 | `smqPoll()` | Every loop() pass: the transport stopped, the pattern's keys end; | seqAbsStep, smqAllOff |
| 559 | `smqRecToggle()` |  | msgShow, smqEnsure, smqLen |
| 565 | `smqLenChange(bool twice)` |  | bigPopupShow, seqLenPopup, smqEnsure, smqLen |
| 578 | `smqSlot(SmqStep& st, uint8_t ev)` |  |  |
| 584 | `smqRecordPress(int key)` | A key played under REC (the keys' task: memory only). | bpmF, millis, smqLen, smqSlot |
| 613 | `smqRecordRelease(int key)` |  | bpmF, grvClamp, millis, smqLen |
| 624 | `smqExit()` | (SAMPL left: its keys go back) | smqAllOff |
| 625 | `smqCount()` |  | smqLen |
| 639 | `micOptPush(int i)` | (an action: B pushed only, not a turn) |  |
| 640 | `micAllBits(uint8_t bit)` | the full keys: 1 all have the bit, 0 none, -1 mixed (or none full) | micHas |
| 645 | `micOptChange(int d)` |  | grvClamp, micAllBits, micApply, micBrowseOpen, micHas, micMonToggle, micQClear, millis +3 |
| 677 | `micOptValue(int i, char* o, size_t n)` |  | micAllBits, micHas, micNrStr |
| 700 | `micView(const MicSlot& m, float* v0, float* v1)` |  | audioKeyLengthMs, audioKeyPlayFrac |
| 715 | `micEnc(int ea, int eb)` | A: the start, B: the end, a pixel of the view a detent (8 turned fast) | abs, audioKeyLengthMs, grvClamp, micBrMove, micHas, micOptChange, micOptPush, micPlaySlot +2 |
| 744 | `micPageToggle()` | encoder B's push (the files: the line picked) | micBrowsePick, micOptChange |
| 750 | `micDelete()` |  | audioUnloadKey, micHas, micMapSave, micTakePath, msgShow |
| 761 | `micClearAll()` | B3 held, then B3 (2026-12-07, the owner: "retirer tous les samples assignés"): every key emptied, no file removed | audioStopAllSamples, audioUnloadKey, micHas, micMapSave, micQClear, msgShow |
| 770 | `micModeBtn(int i, char* lbl, size_t n, bool act)` | B1 loop, B2 reverse (the selected key), B3 delete (hwv2ModeBtn()) | micClearAll, micDelete, micHas |
| 788 | `micBtnHold(int i, bool on)` | B1..B3 held 0.5 s (main.cpp's hwv2QuickTick()): B3 asks to empty every key; B1 / B2 as pressed | micHas, micModeBtn, msgShow |
| 798 | `micKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: no card work here, see s_micReqStart) | audioStopKey, micHas, micPlaySlot, micQAdd, micSlotOf, millis, smqRecordPress, smqRecordRelease |
| 837 | `micPots()` |  | applyFxPots, grvClamp, micApply, potAcc |
| 889 | `micLiveSend()` | The selected key's settings to it while it sounds, at most every 30 ms and only once a change waits: its window, pitch and direction live (audioKeyWin(), tri... | audioKeyPitchShift, audioKeyPlayFrac, audioKeyWin, micHas, millis |
| 904 | `micVolFollow()` | The volume while keys sound (2026-12-07, the owner: "manque de synchronicité entre la lecture du sample et le volume master [...] changer le volume en même t... | audioKeyPlayFrac, audioKeyWin, audioMasterVolume, audioSampleLevel, micApply, micHas, millis |
| 920 | `micToneStr(char* out, size_t n)` |  |  |
| 925 | `micPotLive(int i, char* out, size_t n, float* norm)` | K1..K4's values for the catch (potLive()) | micNrStr, micToneStr |
| 943 | `micTick()` |  | audioInputPeak, grvClamp, micBrMove, micBrowseBack, micBrowseOpen, micBrowsePick, micDrain, micLiveSend +10 |
| 1009 | `micScope(int y0, int h)` | The screen, no popup (the owner: "pas de pop up si l'information est déjà présente sur l'écran"): the input's meter, the selected key's waveform with its win... | audioInputScope, smpBigAlloc |
| 1030 | `micDraw(char* buf, size_t bufN)` |  | audioKeyLengthMs, audioKeyLoadStage, audioKeyPlayFrac, audioKeyViewWave, colRect, fKeysDraw, micBrRows, micHas +11 |
| 1252 | `micLeds()` |  | crdToIdx, micHas, micSlotOf |
| 1268 | `simtMicro(int k)` | the test runner | audioInputNoise, audioInputNoiseFloor, audioKeyLoadStage, audioKeyLoaded, micHas, smqCount, smqLen |
| 1316 | `simtMicDir(const char* p)` | the runner's micdir PATH |  |
| 1317 | `simtMicNr(int pct)` | the runner's micnr PCT (the anti-noise) | grvClamp, micApply |
| 1318 | `simtMicZoom()` |  |  |
| 1319 | `simtMicPlay()` |  | audioKeyPlayFrac |
| 1320 | `simtMicArm()` | the runner's micarm (F2 until 2026-12-22) |  |
| 1321 | `simtMicMon()` | the runner's micmon (F1 until 2026-12-22) | micMonToggle |

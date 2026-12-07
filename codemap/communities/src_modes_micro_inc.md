# src/modes/micro.inc

src/modes/micro.inc, lines 44-1028, 59 functions.

> MODE_MICRO — the device's audio input: listen, record, play (2026-11-30, the owner: "un mode micro permettant de lire, d'enregistrer et de jouer les entrées de l'appareil"; then "enregistrer et lire plusieurs samples via les touches [...] les raccourcir, les allonger, un peu comme le mode stone"). HWV2's ES8388 ADC (I2S full duplex, src/audio_out_esp32.cpp; codec_es8388_input()): the 16 keys   16 samples, one per key (the first board's sample keys 0..15, borrowed while in the mode: audioKeysBorrow()), held = it plays on its window (audioPlayKeyWin()); the last key touched is the one the knobs edit F1 / PLAY     ÉCOUTE: the input heard (through the master FX) F2            REC armed: the next key pressed records into it, while held (a tap: until the key or F2 again). An EMPTY key records at once, unarmed (2026-12-05, the owner: "pouvoir directement record sans devoir faire B2 à chaque ...

Calls into: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (39), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (23), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (17), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (17), [include/grv_color.h](./include_grv_color_h.md) (17), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (10), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (8), [src/main.cpp](./src_main_cpp.md) (6), [src/modes/browser.inc](./src_modes_browser_inc.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/smp_import.cpp](./src_smp_import_cpp.md) (2), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (35), [src/hw_test.cpp](./src_hw_test_cpp.md) (10), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/project.inc](./src_project_inc.md) (3), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (3), [src/modes/loop.inc](./src_modes_loop_inc.md) (3), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/modes/dj.inc](./src_modes_dj_inc.md) (2), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (2), [src/modes/duo.inc](./src_modes_duo_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 44 | `micNrStr(char* o, size_t n)` | the noise reduction (K3 on the page ENTREE, 2026-12-05, the owner: "pouvoir régler le gain et la réduction de bruit d'entrée"): 0 off, then the gate's thresh... |  |
| 74 | `micHas(int k)` |  |  |
| 75 | `micFilePath(int k)` |  | codec_es8388_input |
| 80 | `codec_es8388_input(int, int)` |  |  |
| 84 | `micTakePath(int n, char* out, size_t sz)` |  |  |
| 85 | `micApply()` |  | audioInputNoiseScale, audioInputSetChannel, audioInputSetGain, audioInputSetGate, audioInputSetGateAuto, audioInputSetMonitor, audioInputSetTone, audioSampleLevel +1 |
| 107 | `micSlotOf(uint8_t row, uint8_t col)` | the key (row, col) -> its slot: the 4 x 4 from its top-left key (HWV2's COLS layout: the first board's columns 7..4); |  |
| 111 | `micWavHeader(File& f, uint32_t samples)` |  | audioSampleRate, write |
| 122 | `micMapSave()` | ---- the keys' map on the card ---- | micFilePath, write |
| 137 | `micMapLoad()` | once: the keys' map, the next take's number | micTakePath, smpBigAlloc |
| 169 | `micLoadSlot(int k)` |  | audioLoadKey, micFilePath, micTakePath |
| 176 | `micSlotName(int k, char* o, size_t n)` | the key's name on screen: the take (MIC012) or the file, without its extension | micFilePath, micTakePath |
| 187 | `micRecStart(int slot)` | ---- recording ---- | audioRecSource, audioRecStart, audioStopKey, begin, micMapLoad, micTakePath, micWavHeader, millis +1 |
| 203 | `micDrain()` | what the audio task recorded since the last pass, to the card | audioRecTake, write |
| 215 | `micTakeReady(uint8_t slot, int16_t take, float boost)` |  | micLoadSlot, micMapSave |
| 223 | `micRecStop()` |  | audioRecLost, audioRecStop, finish, micDrain, micTakeReady, micWavHeader |
| 244 | `micBrRows()` | ---- the files: the browser (an empty key, F4) ---- |  |
| 245 | `micBrMove(int d)` |  | micBrRows |
| 251 | `micBrSync()` | after a folder change: on its first entry | micBrMove |
| 254 | `micBrowseOpen(int k)` |  | djBrowse, micBrMove, micFilePath, micMapLoad, msgShow |
| 268 | `micSetFile(int k, const char* path)` | a card's file on key k (its settings back to the defaults) | audioStopKey, micLoadSlot |
| 277 | `micBrowsePick()` |  | djBrowse, djBrowseUp, djEntryPath, micBrSync, micMapSave, micRecStart, micSetFile, msgShow |
| 310 | `micBrowseBack()` | the joystick left: the parent folder | djBrowseUp, micBrSync, micPlaySlot |
| 315 | `micWinMs(int k)` | ---- the play: SOLO, FILE (the queue) ---- | audioKeyLengthMs |
| 320 | `micQStart()` | the head plays, once (in its direction), to its window's end | audioKeyLoaded, micHas, micPlaySlot, micWinMs, millis |
| 330 | `micQClear()` |  | audioStopKey |
| 334 | `micQAdd(int k)` | a key joins the loop (the oldest overwritten when 16 are queued) | micQStart |
| 340 | `micQTick()` |  | micQStart, millis |
| 346 | `micLabels()` |  | fxParamName |
| 352 | `micEnter(uint8_t prev)` |  | audioClearAllKeys, audioKeysBorrow, audioKeysSetBus, micApply, micLoadSlot, micMapLoad |
| 363 | `micExit(uint8_t next)` |  | audioInputSetGate, audioInputSetMonitor, audioKeyPitchShift, audioKeysReturn, audioKeysSetBus, audioStopAllSamples, micMapSave, micQClear +1 |
| 378 | `micPlay()` | F1 / PLAY: the monitor, K1-K4 on the input (2026-12-07) | micApply |
| 379 | `micButton(uint8_t btn, bool pressed)` |  |  |
| 389 | `micPlaySlot(int k)` |  | audioKeyPitchShift, audioPlayKeyWin, audioStopKey |
| 404 | `micAllBits(uint8_t bit)` | ---- the encoders, B1-B3 (HWV2) ---- The view on the selected key: its window +-25 % (a shorter window, a deeper zoom), at least 20 ms wide, within the sample. | micHas |
| 409 | `micOptChange(int d)` |  | grvClamp, micAllBits, micApply, micBrowseOpen, micHas, micQClear |
| 426 | `micOptValue(int i, char* o, size_t n)` |  | micAllBits, micNrStr |
| 443 | `micView(const MicSlot& m, float* v0, float* v1)` |  | audioKeyLengthMs, audioKeyPlayFrac |
| 458 | `micEnc(int ea, int eb)` | A: the start, B: the end, a pixel of the view a detent (8 turned fast) | abs, audioKeyLengthMs, grvClamp, micBrMove, micHas, micOptChange, micPlaySlot, micView +1 |
| 487 | `micPageToggle()` | encoder B's push (the files: the line picked) | micBrowsePick, micOptChange |
| 493 | `micDelete()` |  | audioUnloadKey, micHas, micMapSave, micTakePath, msgShow |
| 504 | `micClearAll()` | B3 held, then B3 (2026-12-07, the owner: "retirer tous les samples assignés"): every key emptied, no file removed | audioStopAllSamples, audioUnloadKey, micHas, micMapSave, micQClear, msgShow |
| 513 | `micModeBtn(int i, char* lbl, size_t n, bool act)` | B1 loop, B2 reverse (the selected key), B3 delete (hwv2ModeBtn()) | micClearAll, micDelete, micHas |
| 531 | `micBtnHold(int i, bool on)` | B1..B3 held 0.5 s (main.cpp's hwv2QuickTick()): B3 asks to empty every key; B1 / B2 as pressed | micHas, micModeBtn, msgShow |
| 541 | `micKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: no card work here, see s_micReqStart) | audioStopKey, micHas, micPlaySlot, micQAdd, micSlotOf, millis |
| 578 | `micPots()` |  | applyFxPots, grvClamp, micApply, potAcc |
| 630 | `micLiveSend()` | The selected key's settings to it while it sounds, at most every 30 ms and only once a change waits: its window, pitch and direction live (audioKeyWin(), tri... | audioKeyPitchShift, audioKeyPlayFrac, audioKeyWin, micHas, millis |
| 645 | `micVolFollow()` | The volume while keys sound (2026-12-07, the owner: "manque de synchronicité entre la lecture du sample et le volume master [...] changer le volume en même t... | audioKeyPlayFrac, audioKeyWin, audioMasterVolume, audioSampleLevel, micApply, micHas, millis |
| 661 | `micToneStr(char* out, size_t n)` |  |  |
| 666 | `micPotLive(int i, char* out, size_t n, float* norm)` | K1..K4's values for the catch (potLive()) | micNrStr, micToneStr |
| 684 | `micTick()` |  | audioInputPeak, grvClamp, micBrMove, micBrowseBack, micBrowseOpen, micBrowsePick, micDrain, micLiveSend +7 |
| 748 | `micScope(int y0, int h)` | The screen, no popup (the owner: "pas de pop up si l'information est déjà présente sur l'écran"): the input's meter, the selected key's waveform with its win... | audioInputScope, smpBigAlloc |
| 769 | `micDraw(char* buf, size_t bufN)` |  | audioKeyLengthMs, audioKeyPlayFrac, audioKeyViewWave, colRect, fKeysDraw, micBrRows, micHas, micNrStr +7 |
| 974 | `micLeds()` |  | crdToIdx, micHas, micSlotOf |
| 990 | `simtMicro(int k)` | the test runner | audioInputNoise, audioInputNoiseFloor, audioKeyLoaded |
| 1024 | `simtMicDir(const char* p)` | the runner's micdir PATH |  |
| 1025 | `simtMicNr(int pct)` | the runner's micnr PCT (the anti-noise) | grvClamp, micApply |
| 1026 | `simtMicZoom()` |  |  |
| 1027 | `simtMicPlay()` |  | audioKeyPlayFrac |

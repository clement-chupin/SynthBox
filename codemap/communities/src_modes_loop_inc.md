# src/modes/loop.inc

src/modes/loop.inc, lines 49-456, 38 functions.

> MODE_LOOP — a looper for an instrument plugged in (2026-12-02, the owner: "que le mode LOOP soit plus proche de MICRO, avec la possibilité d'enregistrer / écouter l'entrée 1 ou 2, la possibilité d'enregistrer la taille qu'on veut, y appliquer des effets [...] brancher une guitare, de jouer des notes, de looper ce qu'on vient de jouer, d'ajuster la taille et la vitesse"). The first LOOP (a bar of the output cut into 16 slices on a step sequencer, 2026-12-01) is src/modes/loop_slices_old.inc, not built. The input as MICRO's (the codec's input 1 / 2, its PGA then a digital gain, heard through the master FX: the FX apply to it and to the loop), recorded to the card as MICRO's takes (its record ring, /REC/LOOPnnn.wav and its .smp written while it records: playable the moment it stops), the take on sample key 0 (the keys 0..3 borrowed in the mode) looped on its window (audioKeyWin(): the

Calls into: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (25), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (18), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (10), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (10), [include/grv_color.h](./include_grv_color_h.md) (10), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (9), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (6), [src/main.cpp](./src_main_cpp.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (1), [src/modes/micro.inc](./src_modes_micro_inc.md) (1), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (10), [src/hw_test.cpp](./src_hw_test_cpp.md) (9), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (5), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 49 | `lpRatio()` | the speed (x) |  |
| 50 | `lpRevNow()` |  |  |
| 51 | `lpPeriod()` | a turn, in output samples | lpRatio |
| 55 | `lpLayerSemis(int i)` |  | lpRatio |
| 56 | `lpLayerGain(int i)` |  |  |
| 58 | `lpApplyInput()` |  | audioInputSetChannel, audioInputSetGain, audioInputSetMonitor, audioInputSetTone, codec_es8388_input |
| 68 | `lpStartLayer(int i, float pos)` | ---- playing ---- | audioKeyLoaded, audioKeyWin, lpLayerGain, lpLayerSemis, lpRevNow |
| 74 | `lpStart(float pos)` | the take from pos (0..1 of its window), its layers with it | audioKeyLoaded, audioKeyWin, lpLayerGain, lpLayerSemis, lpRevNow, lpStartLayer |
| 82 | `lpStop()` |  | audioStopKey |
| 87 | `lpUpdate()` | speed, direction, levels, window: live on what sounds | audioKeyWin, lpLayerGain, lpLayerSemis, lpRevNow |
| 95 | `lpRecBegin(uint8_t state, uint32_t target)` | ---- recording ---- | abort, audioRecSource, audioRecStart, millis, msgShow, recWavOpen |
| 105 | `lpRecEnd(bool keep)` |  | abort, audioLoadKey, audioRecStop, finish, lpRatio, msgShow, remove |
| 131 | `lpDrain()` |  | audioRecTake, lpRecEnd, write |
| 143 | `lpRecPress()` | F2 | lpRecBegin, lpRecEnd, lpStart, msgShow |
| 158 | `lpTurn()` | the turn wrapped: the layers restart, an armed layer starts recording | lpPeriod, lpRecBegin |
| 162 | `lpUndo()` |  | audioStopKey, audioUnloadKey, lpRecPress, msgShow |
| 171 | `lpErase()` |  | audioUnloadKey, lpRecEnd, lpStop, msgShow |
| 181 | `lpStepTick()` | (the shared step block's call: the old LOOP's sequencer) |  |
| 182 | `lpLabels()` |  | fxParamName |
| 187 | `lpEnter(uint8_t prev)` |  | audioClearAllKeys, audioKeysBorrow, audioLoadKey, lpApplyInput |
| 195 | `lpExit(uint8_t next)` |  | audioInputSetMonitor, audioKeysReturn, audioStopAllSamples, lpRecEnd, lpStop |
| 207 | `lpPjGather(LpSaved& o)` | In projects (2027-01-02): the loop, its layers and their files. |  |
| 212 | `lpPjApply(const LpSaved& o)` |  | audioClearAllKeys, grvClamp, lpRecEnd, lpStop |
| 222 | `lpPlay()` |  | lpStart, lpStop |
| 223 | `lpButton(uint8_t btn, bool pressed)` | the logical buttons (MICRO's map): 1 REC, 3 the source (2 is the FX) | lpApplyInput, lpRecPress, msgShow |
| 232 | `lpKey(uint8_t row, uint8_t col, bool pressed)` |  | audioSampleRate, lpApplyInput, lpRatio, lpStart, lpUpdate, msgShow |
| 261 | `lpFmt(int k, char* o, size_t n, float* norm)` |  |  |
| 269 | `lpPotLive(int i, char* out, size_t n, float* norm)` |  | lpFmt |
| 270 | `lpPots()` |  | applyFxPots, lpApplyInput, lpFmt, lpUpdate, potPopupShow |
| 291 | `lpView(float* v0, float* v1)` | the view: the window +-25 % (as MICRO's) |  |
| 295 | `lpEnc(int ea, int eb)` | HWV2's encoders: the window's start / end | abs, audioSampleRate, lpUpdate, lpView, millis, msgShow |
| 308 | `lpPush()` | encoder B's push | lpApplyInput, msgShow |
| 309 | `lpModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | lpErase, lpUndo, lpUpdate, msgShow |
| 318 | `lpTick()` |  | audioInputPeak, audioKeyLoaded, audioKeyPlayFrac, lpDrain, lpRevNow, lpStart, lpStartLayer, lpTurn |
| 333 | `lpDraw(char* buf, size_t bufN)` |  | audioKeyViewWave, audioSampleRate, colBgBegin, colBgRect, colRect, fKeysDraw, keyCell, lpFmt +5 |
| 420 | `lpLeds()` |  | crdToIdx, millis |
| 441 | `simtLoop(int k)` | The runner's metrics (simtLoop()): 0 the state (0 empty, 1 recording the take, 2 playing, 3 a layer armed, 4 a layer recording, 5 stopped), 1 the layers, 2 t... | audioSampleRate, lpRatio |
| 455 | `simtLoopEnc(int e, int n)` | (the first board's runner: no encoders) | lpEnc |

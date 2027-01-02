# src/modes/duo.inc

src/modes/duo.inc, lines 35-538, 32 functions.

> MODE_DUO: the synth as a two-channel DJ mixer of two devices plugged into its inputs (2026-12-01, the owner: "un mode s'inspirant du teenage engineering ep 136 affin d'utiliser le synthé comme un mixeur audio de 2 pistes différentes"; the EP-136 K.O. Sidekick: two channels, a crossfader, kill EQ, FX; its design, none of its code). The sound is audio_engine.cpp's "DUO" section: channel A = input 1 (the codec's left ADC), B = input 2 (its right one), each mono, through its kill EQ, DJ filter and volume, then the crossfader. Drawn and played as DJ since 2026-12-02 (the owner: "la même interface que DJ, sauf qu'au lieu de sample stocké sur la carte sd, ce serait 2 lignes en entrée"): the two channels as DJ's decks, each its level scrolling in colour (the audio's history, the newest at the right), then F1-F4, the crossfader, the 16 keys' grid.

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (28), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (19), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (18), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (18), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (11), [include/grv_color.h](./include_grv_color_h.md) (10), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (6), [src/modes/dj.inc](./src_modes_dj_inc.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](./src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) (1), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (1), [src/modes/micro.inc](./src_modes_micro_inc.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (19), [src/hw_test.cpp](./src_hw_test_cpp.md) (18), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 35 | `codec_es8388_dual(int, int)` |  |  |
| 38 | `duoApply()` |  | audioDuoChannel, audioDuoSet, audioDuoXfade, codec_es8388_dual |
| 50 | `duoFiltStr(float f, char* o, size_t n)` |  | audioSampleRate |
| 74 | `duoEng(int c)` | the engine's channel of channel c |  |
| 75 | `duoTsPath(int c, char* o, size_t n)` |  |  |
| 76 | `duoTsPrepTick()` | the ring files, checked / written in the background (loop()) | duoTsPath, millis, min, write |
| 125 | `duoTsDelay(int c)` | how far behind the input it plays (samples) | audioDuoShiftFill, duoEng |
| 131 | `duoTsLive(int c)` | back to DIRECT: the recording closed (a WAV of what was recorded) | audioDuoShiftMode, duoEng |
| 139 | `duoTsPause(int c)` | PAUSE: from DIRECT, a new recording; delayed, the playback frozen (the recording goes on) | audioDuoShiftMode, audioDuoShiftSeek, duoEng, duoTsPath, millis, msgShow |
| 163 | `duoTsPlay(int c)` | PLAY after a pause: delayed (the recording from where it paused) | audioDuoShiftMode, duoEng |
| 169 | `duoTsToggle(int c)` |  | audioSampleRate, duoTsDelay, duoTsPause, duoTsPlay, msgShow |
| 175 | `duoTsJump(int c, int32_t samples)` | the playback moved (nudged to sit on the other channel) | audioDuoShiftFill, audioDuoShiftMode, audioDuoShiftSeek, audioSampleRate, duoEng |
| 190 | `duoTsDirect(int c, bool hold)` | the DIRECT key: tapped, live <-> delayed (its delay kept); held, the recording stopped | audioDuoShiftMode, audioDuoShiftSeek, audioSampleRate, duoEng, duoTsDelay, duoTsLive, msgShow |
| 209 | `duoTsPunch()` | The FX punch's looper kinds (LOOP, STUTTER, REVERSE, TAPESTOP, HALFSPD) replay what was heard: while one is held the channels pause (recording), at its relea... | duoTsPause, duoTsPlay, punchKindIsLooper |
| 220 | `duoTsReopen(int c, bool writer)` | a handle the card failed: opened again alone | duoTsPath, millis |
| 232 | `duoTsService()` | loop(): the rings to / from the card (the file is a ring of kDuoTsCap samples) | audioDuoShiftPut, audioDuoShiftRoom, audioDuoShiftTake, audioSampleRate, duoEng, duoTsReopen, flush, micros +3 |
| 279 | `duoLabels()` |  | fxParamName |
| 284 | `duoEnter(uint8_t prev)` |  | audioDuoShiftBegin, audioInputSetMonitor, duoApply |
| 285 | `duoExit(uint8_t next)` |  | audioDuoSet, audioDuoShiftEnd, codec_es8388_input, djRecToggle, djRecording, duoTsLive |
| 294 | `duoPlay()` |  | duoApply |
| 295 | `duoButton(uint8_t btn, bool pressed)` | (F2 is the FX: fxTriggerBtn()) | djRecToggle, duoApply, msgShow |
| 302 | `duoKey(uint8_t row, uint8_t col, bool pressed)` | the 4 x 4 from its top-left key (as MICRO's: the first board's columns 7..4) | audioSampleRate, duoApply, duoTsDirect, duoTsJump, duoTsToggle, millis, msgShow |
| 324 | `duoPotLive(int i, char* out, size_t n, float* norm)` |  | duoFiltStr |
| 330 | `duoPots()` |  | applyFxPots, duoApply, duoPotLive, potPopupShow |
| 345 | `duoEnc(int ea, int eb)` | HWV2's encoders (hwv2PotsToAccum()): A's / B's input gain, or its position while shifted | abs, audioSampleRate, duoApply, duoTsDelay, duoTsJump, millis, msgShow |
| 364 | `duoModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (2026-12-02, the owner: "B1-3 sont inutilisés dans DUO, on pourrait améliorer l'ergonomie en les utilisant"): B1 both channels paused / played ... | duoApply, duoTsDirect, duoTsPause, duoTsPlay, msgShow |
| 384 | `duoPush(int c)` | encoder A's / B's push: the channel paused / played (the time shift) | duoTsToggle |
| 385 | `duoTick()` |  | audioDuoPeak, djRecDrain, duoApply, duoTsPrepTick, duoTsPunch, duoTsService, millis, msgShow |
| 413 | `duoDeckDraw(int c, int y, bool hw, char* buf, size_t bufN)` | 40 px, as DJ's deck: the name, the level scrolling, the settings | audioDuoHist, audioSampleRate, colBgPx, colBgRect, colRect, duoFiltStr, duoTsDelay, waveMark |
| 460 | `duoDraw(char* buf, size_t bufN)` |  | colBgBegin, colRect, djRecording, duoDeckDraw, fKeysDraw, keyCell |
| 505 | `duoLeds()` |  | crdToIdx |
| 525 | `simtDuo(int k)` | The runner's metrics (simtDuo()): 0 on, 1 the crossfader (%), 2 A's kills, 3 B's kills, 4 the momentary, 5 the zoom, 6 A's gain, 7 B's gain, 8 A's filter (%)... | audioDuoShiftGaps, audioDuoShiftLost, audioSampleRate, duoTsDelay |

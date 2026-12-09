# src/modes/beat.inc

src/modes/beat.inc, lines 43-683, 47 functions.

> MODE_BEAT (2026-12-08, src/modes/beat.inc): finger drumming on SAMPL's 16 keys, recorded in real time. The owner: "j'ai trouvé le AKAI MPC SAMPLE, qui se rapproche beaucoup en terme de hardware de mon projet, analyse le akai, regarde les fonctionnalités et modes qui sont cool et qui manque, et implémente cela". What the MPC Sample does that GrvEP did not (its user guide and the reviews; design only, none of its code): a sequence recorded IN REAL TIME from the pads (every other sequencer here is a step grid), quantized or not, with a live swing; NOTE REPEAT; 16 LEVELS (one pad spread over the 16 keys: pitch, level, length, start); SEQ RECALL (what was played without REC recalled into a sequence: "the best take is the one you did not record"); FLEXBEAT (preset rhythmic FX patterns over the beat: repeats, scratches, tape stops, on the punch looper); a MUTE page of the pads; mute (choke) ...

Calls into: [src/modes/micro.inc](./src_modes_micro_inc.md) (16), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (16), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (15), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (11), [include/grv_color.h](./include_grv_color_h.md) (11), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (10), [src/main.cpp](./src_main_cpp.md) (10), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (9), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (7), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (36), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (8), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `btEnsure()` |  | audioModeMem |
| 76 | `btAbs(uint32_t ms)` | the clock: absolute ticks from an anchor (always running: the repeats use it stopped too); |  |
| 77 | `btLenT()` |  |  |
| 82 | `btPush(uint8_t op, uint8_t pad, uint8_t var, uint32_t ms)` |  |  |
| 96 | `btLevelOf(int key)` | ---- a pad played ---- |  |
| 97 | `btPlayPad(uint8_t pad, uint8_t var, float velMul = 1.0f)` |  | audioKeyPitchShift, audioPlayKeyWin, audioStopKey, micHas, millis |
| 118 | `btSnap()` | ---- the sequence ---- |  |
| 119 | `btUndo()` |  | msgShow |
| 124 | `btSwingOf(uint16_t t)` | the live swing: an odd 1/16 on the grid, late by (swing - 50) % of two 1/16 |  |
| 128 | `btInsert(uint16_t t, uint8_t pad, uint8_t var, bool skip)` |  | msgShow |
| 138 | `btQuant(double pos, uint32_t len, double* unwrapped)` | pos in [0, len): on the grid (Q), wrapped |  |
| 145 | `btRecordAbs(double abs, uint8_t pad, uint8_t var)` | a hit at that absolute tick, recorded (REC while playing) | btInsert, btLenT, btQuant, btSwingOf |
| 153 | `btErasePad(uint8_t pad, uint8_t var)` |  | msgShow |
| 160 | `btSeqStart()` |  | bpmF, btAbs, millis |
| 167 | `btSeqStop()` |  |  |
| 172 | `btMetroClick(uint32_t t)` |  | playDrum |
| 176 | `btAdvance(double now)` | the events between the last pass and now; the sequence's end: the next one | btLenT, btMetroClick, btPlayPad, btSwingOf |
| 200 | `btRecallPush(uint8_t pad, uint8_t var, uint32_t ms)` | ---- SEQ RECALL ---- |  |
| 204 | `btRecall()` |  | bpmF, btAbs, btInsert, btLenT, btQuant, btSeqStart, btSnap, hit +2 |
| 264 | `btFxSend()` |  | audioPunchCrush, audioPunchSet |
| 265 | `btFlexOff()` |  | btFxSend |
| 271 | `btFlexAct(char c)` |  | audioPunchSet, bpmF, btFxSend, millis, random |
| 296 | `btFlexTick(double now)` |  | audioPunchPrepare, btFlexAct, btFlexOff, btFxSend, millis, msgShow |
| 320 | `btLabels()` | ---- the hooks ---- | fxParamName |
| 325 | `btEnter(uint8_t prev)` |  | audioClearAllKeys, audioKeysBorrow, audioKeysSetBus, bpmF, btEnsure, micHas, micLoadSlot, micMapLoad +2 |
| 342 | `btExit(uint8_t next)` |  | audioKeyPitchShift, audioKeysReturn, audioKeysSetBus, audioStopAllSamples, btFlexOff, btSeqStop, micMapSave |
| 351 | `btPlayBtn()` | F1: play / stop (from the sequence's start) | btSeqStart, btSeqStop, msgShow |
| 357 | `btOptValue(int i, char* o, size_t n)` |  |  |
| 369 | `btOptChange(int d)` |  | btInsert, btSnap, grvClamp, msgShow |
| 390 | `btButton(uint8_t btn, bool pressed)` | the logical buttons: 1 REC (F2), 3 the options (F4) | btSeqStart, btSnap |
| 398 | `btKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: plays at once, the rest to loop() through btPush()) | btLevelOf, btPlayPad, btPush, micSlotOf, millis |
| 413 | `btKnobKey()` |  |  |
| 414 | `btFmt(int k, char* o, size_t n, float* norm)` |  |  |
| 423 | `btPotLive(int i, char* out, size_t n, float* norm)` |  | btFmt |
| 424 | `btPots()` |  | applyFxPots, btFmt, btKnobKey, grvClamp, potAcc, potPopupShow |
| 444 | `btEnc(int ea, int eb)` | true: A taken (the options); else A stays the tempo | btOptChange, grvClamp, msgShow |
| 459 | `btEncPush()` | encoder B pushed: the keys' page (the options open: the value) | btOptChange, msgShow |
| 469 | `btModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (at their release; held: btBtnHold()) | btRecall, btUndo, msgShow |
| 476 | `btBtnHold(int i, bool on)` | B3 held: ERASE (a key then erases its pad's events); B1 / B2: what they do | btSnap |
| 480 | `btTick()` |  | bpmF, btAbs, btAdvance, btErasePad, btFlexTick, btOptChange, btPlayPad, btRecallPush +3 |
| 524 | `btHue(int p)` |  |  |
| 525 | `btDraw(char* buf, size_t bufN)` |  | bpmF, btAbs, btFmt, btHue, btLenT, btLevelOf, btOptValue, btSwingOf +7 |
| 620 | `btLeds()` |  | btLevelOf, crdToIdx, micHas, millis |
| 638 | `simtBeat(int k)` | The runner's metrics (simtBeat()) | audioPunchMode, btAbs, btLenT, micHas, millis |
| 675 | `simtBeatKit(int k, const char* path)` | the runner's beatkit K PATH: that file on SAMPL's key k (BEAT's pad) | micMapLoad, micSetFile |
| 681 | `simtBeatEnc(int n)` |  | btEnc |
| 682 | `simtBeatPush()` |  | btEncPush |

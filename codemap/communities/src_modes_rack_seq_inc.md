# src/modes/rack_seq.inc

src/modes/rack_seq.inc, lines 35-221, 19 functions.

Calls into: [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (4), [src/main.cpp](./src_main_cpp.md) (4), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (2), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (2), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/arp_menu.inc](./src_arp_menu_inc.md) (1), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (49), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (22), [src/modes/serum.inc](./src_modes_serum_inc.md) (14), [src/modes/onde.inc](./src_modes_onde_inc.md) (12), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (9), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (9), [src/hw_test.cpp](./src_hw_test_cpp.md) (7), [src/arp_menu.inc](./src_arp_menu_inc.md) (6), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/beat_menu.inc](./src_beat_menu_inc.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 35 | `rkEnsure()` |  | smpBigAlloc |
| 43 | `rkCurPat()` |  |  |
| 44 | `rkLen()` |  |  |
| 45 | `rkPos()` |  | rkLen, seqAbsStep |
| 46 | `rkAllOff()` |  |  |
| 50 | `rkPatClear()` | The shown pattern emptied (its length kept since 2026-12-27: BEAT's settings stay), confirmed by encoder B's popup (fm1ClearAskClose(), fm1ClearSi 12). | msgShow, rkAllOff, rkEnsure |
| 58 | `rkStepPlay()` | From the shared tick, at each new step: the notes whose length ran out end, the step's own start. | arSeqTake, frzMuted, grvClamp, millis, psGated, rkPos, seqAbsStep |
| 78 | `rkFrz(uint32_t& h)` | The cache (src/freeze_ui.inc): the playing pattern into its signature, its length (0: no note); | frzHash, rkLen |
| 86 | `rkChase()` |  | grvClamp, rkLen, rkPos |
| 99 | `rkSeqPoll()` | Every loop() pass: the transport stopped, the sequence's notes end. | rkAllOff, seqAbsStep |
| 106 | `rkPatStep(int d)` |  | msgShow, rkEnsure |
| 115 | `rkRecToggle()` |  | msgShow, rkEnsure, rkLen |
| 122 | `rkLenChange(bool twice)` | F2 held + JY: x2 (the new half a copy, unless it holds notes: they come back) / /2 (the notes past the end kept, hidden). | bigPopupShow, rkEnsure, rkLen, seqLenPopup |
| 136 | `rkRecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel)` | A key in RACK (note: without the octave). | bpmF, millis, rkLen, seqStepPut, seqStepRemapKeys, seqStepRemapMask |
| 167 | `rkRecordRelease(uint8_t row, uint8_t col)` |  | bpmF, grvClamp, millis, rkLen |
| 180 | `rkStepKeysHeld()` | REC stopped, keys held (2026-12-22, FM1's fm1StepJoy()): JX right = the notes this press wrote one step longer, the cursor after them, left = one shorter. |  |
| 181 | `rkStepJoy(float jx)` |  | grvClamp, max, rkLen, rkStepKeysHeld, stepJoyRepeat |
| 193 | `rkHeader(char* o, size_t n)` | The header's left part: "RACK P1 05/16 REC". | rkLen |
| 200 | `simtRackSeq(int what)` | The runner's metrics: 0 pattern, 1 length, 2 notes in the pattern, 3 REC, 4 the cursor, 5 the step playing, 6 notes sounding, 7 queued + 1 | max, rkEnsure, rkLen |

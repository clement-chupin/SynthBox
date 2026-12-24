# src/modes/rack_seq.inc

src/modes/rack_seq.inc, lines 34-202, 18 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (4), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (3), [src/main.cpp](./src_main_cpp.md) (3), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/arp_menu.inc](./src_arp_menu_inc.md) (1), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (32), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (18), [src/modes/serum.inc](./src_modes_serum_inc.md) (14), [src/hw_test.cpp](./src_hw_test_cpp.md) (7), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/arp_menu.inc](./src_arp_menu_inc.md) (4), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (4), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (3), [src/beat_menu.inc](./src_beat_menu_inc.md) (2), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 34 | `rkEnsure()` |  | smpBigAlloc |
| 42 | `rkCurPat()` |  |  |
| 43 | `rkLen()` |  |  |
| 44 | `rkPos()` |  | rkLen, seqAbsStep |
| 45 | `rkAllOff()` |  |  |
| 49 | `rkPatClear()` | The shown pattern emptied (its length back to 16), confirmed by encoder B's popup (fm1ClearAskClose(), fm1ClearSi 12). | msgShow, rkAllOff, rkEnsure |
| 58 | `rkStepPlay()` | From the shared tick, at each new step: the notes whose length ran out end, the step's own start. | arSeqTake, grvClamp, millis, rkPos, seqAbsStep |
| 77 | `rkSeqPoll()` | Every loop() pass: the transport stopped, the sequence's notes end. | rkAllOff, seqAbsStep |
| 84 | `rkPatStep(int d)` |  | msgShow, rkEnsure |
| 93 | `rkRecToggle()` |  | msgShow, rkEnsure, rkLen |
| 100 | `rkLenChange(bool twice)` | F2 held + JY: x2 (the new half a copy, unless it holds notes: they come back) / /2 (the notes past the end kept, hidden). | bigPopupShow, rkEnsure, rkLen, seqLenPopup |
| 113 | `rkFreeSlot(RkStep& st, uint8_t note)` |  |  |
| 119 | `rkRecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel)` | A key in RACK (note: without the octave). | bpmF, millis, rkFreeSlot, rkLen |
| 149 | `rkRecordRelease(uint8_t row, uint8_t col)` |  | bpmF, grvClamp, millis, rkLen |
| 162 | `rkStepKeysHeld()` | REC stopped, keys held (2026-12-22, FM1's fm1StepJoy()): JX right = the notes this press wrote one step longer, the cursor after them, left = one shorter. |  |
| 163 | `rkStepJoy(float jx)` |  | grvClamp, max, rkLen, rkStepKeysHeld, stepJoyRepeat |
| 175 | `rkHeader(char* o, size_t n)` | The header's left part: "RACK P1 05/16 REC". | rkLen |
| 182 | `simtRackSeq(int what)` | The runner's metrics: 0 pattern, 1 length, 2 notes in the pattern, 3 REC, 4 the cursor, 5 the step playing, 6 notes sounding, 7 queued + 1 | max, rkEnsure, rkLen |

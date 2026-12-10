# src/modes/rack_seq.inc

src/modes/rack_seq.inc, lines 24-165, 15 functions.

Calls into: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (3), [src/main.cpp](./src_main_cpp.md) (2), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (10), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (9), [src/hw_test.cpp](./src_hw_test_cpp.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 24 | `rkEnsure()` |  | smpBigAlloc |
| 32 | `rkLen()` |  |  |
| 33 | `rkPos()` |  | rkLen, seqAbsStep |
| 34 | `rkPatFilled(uint8_t p)` |  |  |
| 39 | `rkAllOff()` |  | audioRackNoteOff |
| 43 | `rkStepPlay()` | From the shared tick, at each new step: the notes whose length ran out end, the step's own start. | audioRackNoteOff, audioRackNoteOn, grvClamp, millis, rkPos, seqAbsStep |
| 61 | `rkSeqPoll()` | Every loop() pass: the transport stopped, the sequence's notes end. | rkAllOff, seqAbsStep |
| 68 | `rkPatStep(int d)` |  | msgShow, rkEnsure |
| 77 | `rkRecToggle()` |  | msgShow, rkEnsure, rkLen |
| 84 | `rkLenChange(bool twice)` | F2 held + JY: x2 (the new half a copy, unless it holds notes: they come back) / /2 (the notes past the end kept, hidden). | bigPopupShow, rkEnsure, rkLen, seqLenPopup |
| 97 | `rkFreeSlot(RkStep& st, uint8_t note)` |  |  |
| 103 | `rkRecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel)` | A key in RACK (note: without the octave). | bpmF, millis, rkFreeSlot, rkLen |
| 131 | `rkRecordRelease(uint8_t row, uint8_t col)` |  | bpmF, grvClamp, millis, rkLen |
| 143 | `rkHeader(char* o, size_t n)` | The header's left part: "RACK P1 05/16 REC". | rkLen |
| 150 | `simtRackSeq(int what)` | The runner's metrics: 0 pattern, 1 length, 2 notes in the pattern, 3 REC, 4 the cursor, 5 the step playing, 6 notes sounding, 7 queued + 1 | rkEnsure, rkLen |

# src/main.cpp § MIDI CLOCK (proposition 07)

src/main.cpp, lines 310-482, 6 functions.

> In: the computer's clock (0xF8, 24 per quarter note). While it runs (a tick in the last 300 ms) it is the master: bpmF() is its tempo, smoothed over the last ticks (bpm, the integer the UI shows and P3 sets, follows it), and the 16th-note sequencers step once per 6 ticks (seqStepDue()), counted, not timed, so they cannot drift from the host; Start / Stop (0xFA / 0xFC) run the current mode's transport. Out: with no host clock, while B1 plays a sequencer, GrvEP sends its own from bpmF() (midiClockOutService()), framed by the Start / Stop B1 sends.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (23), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (9), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (5), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (3), [src/modes/dj.inc](./src_modes_dj_inc.md) (3), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2), [src/skin_indus.inc](./src_skin_indus_inc.md) (2), [src/auto_rec.inc](./src_auto_rec_inc.md) (1), [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](./src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) (1), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (1), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 310 | `extClockActive()` |  | micros |
| 312 | `bpmF()` | The tempo every timing uses: the host's (not rounded to the integer bpm) or GrvEP's own. | extClockActive |
| 313 | `midiClockTick()` |  | bpmF, extClockActive, micros |
| 324 | `seqStepDue(unsigned long &lastMs, unsigned long waitMs, uint32_t &se...)` | A 16th-note sequencer's "next step now?": its own timer (as before) or, under the host's clock, one step per host 16th (`seen16`: the count the caller last s... | extClockActive, millis |
| 367 | `checkDoubleClick(uint32_t &lastMs, uint32_t windowMs=350)` | Shared double-click detection, replacing ~6 previously independently-duplicated `static uint32_t lastMs; | millis |
| 373 | `checkDoubleClickId(uint32_t &lastMs, uint8_t &lastA, uint8_t &lastB, uint8_t...)` |  | millis |

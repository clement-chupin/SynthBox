# src/main.cpp § MIDI CLOCK (proposition 07)

src/main.cpp, lines 183-334, 5 functions.

> In: the computer's clock (0xF8, 24 per quarter note). While it runs (a tick in the last 300 ms) it is the master: bpmF() is its tempo, smoothed over the last ticks (bpm, the integer the UI shows and P3 sets, follows it), and the 16th-note sequencers step once per 6 ticks (seqStepDue()), counted, not timed, so they cannot drift from the host; Start / Stop (0xFA / 0xFC) run the current mode's transport. Out: with no host clock, while B1 plays a sequencer, GrvEP sends its own from bpmF() (midiClockOutService()), framed by the Start / Stop B1 sends.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (20), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (5), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (4), [src/project.inc](./src_project_inc.md) (4), [src/beat_menu.inc](./src_beat_menu_inc.md) (3), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (3), [src/modes/dj.inc](./src_modes_dj_inc.md) (3), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (3), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (2), [src/skin_indus.inc](./src_skin_indus_inc.md) (2), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 183 | `extClockActive()` |  | micros |
| 185 | `bpmF()` | The tempo every timing uses: the host's (not rounded to the integer bpm) or GrvEP's own. | extClockActive |
| 186 | `midiClockTick()` |  | bpmF, extClockActive, micros |
| 200 | `seqStepDue(unsigned long &lastMs, unsigned long waitMs, uint32_t &se...)` |  | extClockActive, millis |
| 247 | `checkDoubleClick(uint32_t &lastMs, uint32_t windowMs=350)` | Shared double-click detection, replacing ~6 previously independently-duplicated `static uint32_t lastMs; | millis |

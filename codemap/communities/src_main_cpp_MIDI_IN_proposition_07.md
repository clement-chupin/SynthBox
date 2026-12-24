# src/main.cpp § MIDI IN (proposition 07)

src/main.cpp, lines 16170-16317, 9 functions.

> Notes from the computer (FL Studio...) over USB MIDI, on any channel, play the current mode's sound directly with their own pitch and velocity (not through the 4x8 grid's scale): each mode's engine, as its keys reach it in handleNoteKeyAudio(). MODE_MIDI keeps its LaunchPad-style LED protocol instead. The test runner feeds the same parser ("midi" command, simtMidi()).

Calls into: [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (6), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (5), [src/midi_usb.cpp](./src_midi_usb_cpp.md) (4), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (3), [simulator/hal/freertos/semphr.h](./simulator_hal_freertos_semphr_h.md) (3), [simulator/sim_midi.cpp](./simulator_sim_midi_cpp.md) (3), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (2), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [src/modes/serum.inc](./src_modes_serum_inc.md) (2), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2)

Called from: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16170 | `midiInRouteFor(AppMode m)` |  |  |
| 16185 | `midiInPlay(MidiInRoute rt, uint8_t note, float vel, bool on)` | Sound only: never playNoteOn()/playI303On(), which also send the note back out over MIDI. | audioFeNoteOff, audioFeNoteOn, audioModularNoteOff, audioModularNoteOn, audioNoteOff, audioNoteOn, audioStoneNoteOff, audioStoneNoteOn +6 |
| 16203 | `midiInReleaseAll()` |  | midiInPlay |
| 16210 | `midiInMessage(uint8_t status, uint8_t d1, uint8_t d2)` | One USB MIDI message (status, data 1, data 2). | audioSetPitchBend, midiClockTick, midiInPlay, midiInReleaseAll, midiInRouteFor, seqIsPlaying, seqSetPlaying, xSemaphoreGive |
| 16250 | `midiClockOutRestart()` | GrvEP's own clock out (24 per quarter at bpmF()), only while one of its sequencers plays (B1, between the Start and Stop it sends) and no computer clock runs... |  |
| 16251 | `midiClockOutService()` |  | bpmF, extClockActive, micros, midiRealtime, seqIsPlaying |
| 16264 | `midiService()` | Every loop() pass: the computer's MIDI (notes and its clock, whose ticks are timed here) and our clock out. | midiClockOutService, midiDinRead, midiInMessage, midiReadPacket |
| 16285 | `midiClockTask(void *)` | The board's clock out: loop() passes can take 60-70 ms (measured 2026-11-01: ticks went out in bursts, gaps up to 76 ms), far too uneven for a computer follo... | midiClockOutService, vTaskDelay |
| 16290 | `audioHandlerTask(void*)` |  | audioNoteOff, audioNoteOn, handleNoteKeyAudio, ulTaskNotifyTake, xQueueReceive |

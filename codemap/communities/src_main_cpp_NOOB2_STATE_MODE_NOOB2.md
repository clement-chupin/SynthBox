# src/main.cpp § NOOB2 STATE (MODE_NOOB2)

src/main.cpp, lines 2298-2402, 6 functions.

> NOOB's exact generative engine (event stream, scale picker, rhythm/density/shape/ variation), sounding through MODE_AMBIENT's dual-wavetable engine (audioModularNoteOn/NoteOff on MOD3_OSCA_CH/MOD3_OSCB_CH) instead of SYNTH_CH — P2 selects an AmbientPresetDef (config.h's kAmbientPresets[]) instead of a SynthShape, since NOOB2's own pots are all busy with density/rhythm/shape/variation. Reuses NOOB's own NOO_*/kNoo* constants and scale tables (pure tuning constants/lookup tables, not per-mode state) — only the event/voice/scale STATE and the sound-output calls differ.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (9), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/main.cpp § MERGED TWIN MODES (NOOB, OMNI, X0X)](./src_main_cpp_MERGED_TWIN_MODES_NOOB_OMNI_X0X.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2298 | `noo2ApplyPreset()` |  | ambApplyPreset |
| 2302 | `noo2MidiNoteForDegree(int idx)` |  |  |
| 2310 | `noo2AllNotesOff()` |  | audioModularNoteOff |
| 2317 | `noo2TriggerVoice(uint8_t note, uint32_t offAtMs, uint8_t chordSize = 1)` |  | audioModularNoteOff, audioModularNoteOn |
| 2343 | `noo2GenerateEvent(NooEvent& e)` |  | random |
| 2360 | `noo2Reseed()` |  | millis, noo2GenerateEvent |

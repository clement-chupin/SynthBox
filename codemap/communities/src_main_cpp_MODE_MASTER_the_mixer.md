# src/main.cpp § MODE_MASTER: the mixer

src/main.cpp, lines 8086-8918, 23 functions.

> Each sound source's own gain (audioSetBusGain(), audio_engine.h's MixBus: SYNTH, DRUMS, SAMPL, 303, FM1, RACK) from -36 dB (off) to +12 dB, to even out the sources playing together (the owner, 2026-11-16: "régler l'amplification de chacun des nodes activés qui jouent actuellement du son"), and each sequencer's pattern (the owner, 2026-11-18: "le but du mode est à la fois de gérer les volumes et les patterns"). A track is selected (mixSel) with the joystick up / down or P2; the joystick left / right picks its pattern (DRUMS, SAMPL = SAMPS, 303, FM1: GEST's 8); P1 is its gain; P3 the BPM as everywhere; P4-P7 shortcuts to the gains of the first 4 tracks playing (mixPotTrack(), in track order, then the silent ones; the mapping holds while they are turned). A turn = 24 dB; a key column mutes one (the first 6 columns, in the same order); B4 puts the selected one back to 0 dB; B1 plays / sto...

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (51), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (17), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (13), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (12), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (11), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (10), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](./src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) (5), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (4), [src/modes/siren.inc](./src_modes_siren_inc.md) (4)

Called from: [src/main.cpp § MENU](./src_main_cpp_MENU.md) (56), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (9), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp § GLOBAL / LOCAL VOLUME](./src_main_cpp_GLOBAL_LOCAL_VOLUME.md) (4), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § MERGED TWIN MODES (NOOB, OMNI, X0X)](./src_main_cpp_MERGED_TWIN_MODES_NOOB_OMNI_X0X.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (1), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8086 | `mixIsOff(int b)` |  |  |
| 8087 | `mixGain(int b)` |  | mixIsOff |
| 8088 | `mixActive(int b)` |  | millis |
| 8089 | `mixTouch(int b)` |  | millis |
| 8091 | `mixLoad()` |  | begin |
| 8117 | `mixSave()` |  | begin |
| 8130 | `mixerTick()` | From loop(), every pass: the saved gains once the engine is up, a change posted at most every 40 ms (a DRUMS one re-sends the 16 drum blobs: no bursts), the ... | audioBusPeak, audioSetBusGain, millis, mixGain, mixLoad, mixSave |
| 8161 | `trPatFilled(uint8_t pat)` | A track's pattern (its sequencer's, GEST's 8 slots): d = -1 / +1. |  |
| 8167 | `mixPatStep(int b, int d)` |  | fmQueueAny, msgShow, seqPatSelect, srMixStep, trEnsure, trQueue |
| 8189 | `mixSelect(int b)` |  |  |
| 8194 | `mixPotTrack()` | P4-P7: the first 4 tracks playing (sounded in the last 1.5 s, or a sequencer with its pattern filled while the clock runs), in track order, then the others; | millis, mixActive, srMixPat, srPatFilled, trPatFilled |
| 8207 | `mixPotName(int k)` |  |  |
| 8208 | `mixGainApply(int b, float d)` | (no popup: P1 in a mode shows it in the volume banner, drawVolPopup()) | mixTouch |
| 8212 | `mixBusBanner(int b, char* lab, size_t labSz, char* val, size_t valSz)` |  |  |
| 8219 | `mixGainStep(int b, float d)` |  | mixGainApply, potPopupShow |
| 8228 | `mixerPots()` | MODE_MASTER's pots (relative: endless encoders): P1 the selected track's gain, P2 the track (one a 1/12 turn), P4-P7 the first 4 tracks playing. | millis, mixGainStep, mixPatStep, mixPotTrack, mixSelect |
| 8250 | `mixerKey(uint8_t row, uint8_t col, bool pressed)` | audioHandlerTask: the column's source muted / back | mixTouch |
| 8258 | `mixerResetSel()` | B4 | mixTouch |
| 8266 | `drawSs2Slots(int y)` | SAMPS: the 8 pads as the keys that pick them (a column each, the left one = pad 1), each with the start of its file's name; |  |
| 8284 | `drawMixer(char *buf, size_t bufSz)` | The screen: per source its pot, name (inverted while it sounds), gain and a level meter (the 0 dBFS end on the right; | drawBtnRow, mixActive, mixIsOff, srMixPat |
| 8323 | `i303ApplyLength()` |  | audioI303SetAmpEnv, hwv2LayoutFor, midiInReleaseAll, switchMode |
| 8343 | `fmOpen(uint8_t t)` | FM1 / FM2 (2026-11-27): the same mode on one of the two tracks; | switchMode |
| 8348 | `switchMode(AppMode newMode)` |  | alFillEmpty, ambApplyPreset, applyAllFx, applyFxEffect, audioAllNotesOff, audioDJIsStuttering, audioDJScratchEnd, audioDJSetGrainAmount +84 |

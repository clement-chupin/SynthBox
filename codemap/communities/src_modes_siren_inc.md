# src/modes/siren.inc

src/modes/siren.inc, lines 50-423, 30 functions.

> MODE_SIREN: a dub siren played like DRUMS (2026-11-27, the owner: "un SIREN, qui serait comme un drums, mais avec des FX avec delay et reverb, le but est d'avoir une siren de dub"). A mode of src/modes/ (proposition 05): its state and its hooks (kModes[], mode_table.inc); the sound is audio_engine.cpp's "SIREN" section (4 voices, the bus's own delay and reverb, MIX_SIREN). 16 pads (rows 0-1, 2026-11-27: the mutes' row became 8 more sirens, the owner: "retirer la ligne de mute pour rajouter 8 autres sirènes"; held = the siren sounds, released = its release and its pitch drop), rows 2-3 the picked pad's 16 steps (row 3 = 1-8, as DRUMS); a step triggers its pad for the pad's LONG (steps). 8 patterns on the shared

Calls into: [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (10), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (1), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (10), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (7), [src/hw_test.cpp](./src_hw_test_cpp.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/project.inc](./src_project_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 50 | `srFactory()` | The factory sirens: the classic sounds of the dub sirens (a rising whoop, a wail, a two-tone alarm, a laser, a riser, a falling bomb, bubbles, a slow space w... |  |
| 83 | `srEnsure()` |  | smpBigAlloc, srFactory |
| 91 | `srMixPat()` | MASTER's line | srQueue |
| 93 | `srMixStep(int d)` |  | srEnsure, srMixPat, srQueue |
| 94 | `srPatFilled(uint8_t pat)` |  |  |
| 100 | `srLen()` |  |  |
| 101 | `srLenChange(bool twice)` | x2 / /2 (8 <-> 16): the 2nd half a copy, or what a /2 hid | seqLenLimit, seqLenPopup, srEnsure, srLen |
| 115 | `srVoiceOf(uint8_t pad)` |  |  |
| 116 | `srSendFx()` |  | audioSirenFx |
| 117 | `srPadOn(uint8_t pad)` |  | audioSirenSet, millis, srVoiceOf |
| 128 | `srPadOff(uint8_t pad)` |  | audioSirenSet, srVoiceOf |
| 132 | `srPadLive(uint8_t pad)` | its parameters moved: the sounding voice follows, no retrigger | audioSirenSet, srVoiceOf |
| 136 | `srAllOff()` |  | srPadOff |
| 143 | `srStepTick()` | From the shared step block (loop()), at each new drum2Step: the sequenced gates' countdown, the queued pattern at the bar's start, then the step's pads. | srLen, srPadOff, srPadOn |
| 156 | `srLoopTick()` | loop(): the transport stopped, the sequenced gates end | srPadOff |
| 161 | `srQueue(uint8_t pat)` |  | msgShow |
| 170 | `srCurPat()` |  |  |
| 171 | `srPatClear()` |  | msgShow |
| 179 | `srLabels()` |  | fxParamName |
| 185 | `srEnter(uint8_t prev)` |  | srEnsure, srSendFx |
| 190 | `srExit(uint8_t next)` |  | audioSirenJoy, srPadOff |
| 196 | `srButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the pattern | msgShow, srMixPat, srQueue |
| 205 | `srKey(uint8_t row, uint8_t col, bool pressed)` |  | bpmF, millis, srEnsure, srLen, srPadOff, srPadOn, srQueue |
| 231 | `srFmt(int k, char* o, size_t n, float* norm)` | The page's value k of the picked pad (DUB: the bus's), as shown, and its place in its range (the pot popup's gauge). | potEnum |
| 254 | `srPotLive(int i, char* out, size_t n, float* norm)` |  | srFmt |
| 259 | `srPots()` |  | applyFxPots, potPopupShow, srEnsure, srFmt, srPadLive, srSendFx |
| 300 | `srTick()` |  | audioSirenJoy, fm1ClearAskOpen, joyUnderHold, seqLenJoy, srQueue |
| 320 | `srDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, srEnsure, srFmt, srLen, srVoiceOf |
| 384 | `srLeds()` |  | crdToIdx, millis, srLen, srVoiceOf |
| 412 | `simtSiren(int k)` | The runner's metrics (simtSiren()): 0 voices sounding, 1 the pattern (1-based), 2 the picked pad's steps on, 3 the page, 4 the picked pad (1-based), 5 REC. | audioSirenSounding |

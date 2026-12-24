# src/modes/siren.inc

src/modes/siren.inc, lines 50-440, 31 functions.

> MODE_SIREN: a dub siren played like DRUMS (2026-11-27, the owner: "un SIREN, qui serait comme un drums, mais avec des FX avec delay et reverb, le but est d'avoir une siren de dub"). A mode of src/modes/ (proposition 05): its state and its hooks (kModes[], mode_table.inc); the sound is audio_engine.cpp's "SIREN" section (4 voices, the bus's own delay and reverb, MIX_SIREN). 16 pads (rows 0-1, 2026-11-27: the mutes' row became 8 more sirens, the owner: "retirer la ligne de mute pour rajouter 8 autres sirènes"; held = the siren sounds, released = its release and its pitch drop), rows 2-3 the picked pad's 16 steps (row 3 = 1-8, as DRUMS); a step triggers its pad for the pad's LONG (steps). 8 patterns on the shared

Calls into: [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (10), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (6), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (1)

Called from: [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (10), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (8), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (7), [src/hw_test.cpp](./src_hw_test_cpp.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (3), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/project.inc](./src_project_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 50 | `srFactory()` | The factory sirens: the classic sounds of the dub sirens (a rising whoop, a wail, a two-tone alarm, a laser, a riser, a falling bomb, bubbles, a slow space w... |  |
| 83 | `srEnsure()` |  | audioModeMem, srFactory |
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
| 140 | `srStepTick()` | From the shared step block (loop()), at each new drum2Step: the sequenced gates' countdown, the queued pattern at the bar's start, then the step's pads. | srLen, srPadOff, srPadOn |
| 153 | `srLoopTick()` | loop(): the transport stopped, the sequenced gates end | srPadOff |
| 158 | `srQueue(uint8_t pat)` |  | msgShow |
| 167 | `srCurPat()` |  |  |
| 168 | `srPatClear()` |  | msgShow |
| 176 | `srLabels()` |  | fxParamName, hwv2Page |
| 187 | `srEnter(uint8_t prev)` |  | srEnsure, srSendFx |
| 192 | `srExit(uint8_t next)` |  | audioSirenJoy, srPadOff |
| 198 | `srButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the pattern | hwv2Page, hwv2SetPage, msgShow, srMixPat, srQueue |
| 212 | `srPadPress(uint8_t pad, bool pressed)` | A pad pressed / released: its gate, and under REC its nearest step (srKey(); | bpmF, millis, srLen, srPadOff, srPadOn |
| 226 | `srKey(uint8_t row, uint8_t col, bool pressed)` |  | srEnsure, srLen, srPadPress, srQueue |
| 242 | `srFmt(int k, char* o, size_t n, float* norm)` | The page's value k of the picked pad (DUB: the bus's), as shown, and its place in its range (the pot popup's gauge). | potEnum |
| 265 | `srPotLive(int i, char* out, size_t n, float* norm)` |  | srEdit, srFmt |
| 271 | `srPots()` |  | applyFxPots, potPopupShow, srEdit, srEnsure, srFmt |
| 291 | `srEdit(uint8_t pg, int k, float d)` | The picked pad's value k of page pg (DUB: the bus's) moved by d (a knob's turn), the sound following (srPots(); | srPadLive, srSendFx |
| 318 | `srTick()` |  | audioSirenJoy, fm1ClearAskOpen, joyUnderHold, seqLenJoy, srQueue |
| 338 | `srDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, srEnsure, srFmt, srLen, srVoiceOf |
| 401 | `srLeds()` |  | crdToIdx, millis, srLen, srVoiceOf |
| 429 | `simtSiren(int k)` | The runner's metrics (simtSiren()): 0 voices sounding, 1 the pattern (1-based), 2 the picked pad's steps on, 3 the page, 4 the picked pad (1-based), 5 REC. | audioSirenSounding |

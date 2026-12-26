# src/modes/inrec.inc

src/modes/inrec.inc, lines 21-131, 13 functions.

> RECORD INPUT in the sample browsers (2026-12-06, the owner: "je veux que la possibilité RECORD INPUT soit disponible dans tous les navigateurs de fichiers permettant de sélectionner un sample, dans BREAK, STONE, GRANU..."). HWV2 only (the first board has no input). The shared browser (sdListDir(), main.cpp) gets a line "* ENREGISTRER L'ENTREE" right after ".." in STONE, GRANU, BREAK and SAMPS (irBrowserMode()); DJ's own browser has it too (dj.inc). Picked: the input is recorded with MICRO's settings (input, channel, gain, noise reduction: micApply(), no monitor) to /REC/INnnn.wav + its live .smp (playable at once), 60 s at most, a box over the mode's screen; a key, the joystick's click or an encoder's push stops it (irStopReq(), any task: the card's work is done here, in loop(): irTick()). The browser then shows /REC on the new file and picks it as a click would (s_irPulse: the click ...

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/modes/browser.inc](./src_modes_browser_inc.md) (2), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1), [src/modes/micro.inc](./src_modes_micro_inc.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1), [src/main.cpp](./src_main_cpp.md) (1), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (1)

Called from: [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (6), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 21 | `irPath(int n, char* o, size_t z)` |  |  |
| 22 | `irActive()` |  |  |
| 23 | `irStopReq()` |  |  |
| 24 | `irClickPulse()` |  |  |
| 25 | `irBrowserLineSel()` | the shared browser's cursor on the line (its mode shows the list) | hwv2SdBrowserLines |
| 32 | `irDrain()` |  | audioRecTake, write |
| 43 | `irStart(uint8_t deck)` |  | abort, audioInputPeak, audioRecSource, audioRecStart, irPath, micApply, millis, msgShow +1 |
| 60 | `irDeliver(const char* path)` | the take into the mode that asked for it, through its browser | djBrowse, djBrowseMove, djLoad, sdListDir, stoneRebuildAudioIdx |
| 75 | `irStop()` |  | abort, audioInputSetGate, audioRecStop, audioSampleRate, finish, irDeliver, irDrain, irPath +2 |
| 94 | `irTick()` | loop(), every pass | audioInputPeak, irDrain, irStop |
| 101 | `irDraw()` | over the mode's screen while it records | colRect, grvClamp, millis |
| 118 | `simtInRec(int k)` | runner: on, length (1/100 s), takes |  |
| 120 | `simtIrLoaded()` | runner: the current mode's file is a take of RECORD INPUT (/REC/INnnn.wav) |  |

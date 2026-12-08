# src/modes/inrec.inc

src/modes/inrec.inc, lines 20-131, 13 functions.

> RECORD INPUT in the sample browsers (2026-12-06, the owner: "je veux que la possibilité RECORD INPUT soit disponible dans tous les navigateurs de fichiers permettant de sélectionner un sample, dans BREAK, STONE, GRANU..."). HWV2 only (the first board has no input). The shared browser (sdListDir(), main.cpp) gets a line "* ENREGISTRER L'ENTREE" right after ".." in STONE, GRANU, BREAK and SAMPS (irBrowserMode()); DJ's own browser has it too (dj.inc). Picked: the input is recorded with MICRO's settings (input, channel, gain, noise reduction: micApply(), no monitor) to /REC/INnnn.wav + its live .smp (playable at once), 60 s at most, a box over the mode's screen; a key, the joystick's click or an encoder's push stops it (irStopReq(), any task: the card's work is done here, in loop(): irTick()). The browser then shows /REC on the new file and picks it as a click would (s_irPulse: the click ...

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (4), [src/modes/micro.inc](./src_modes_micro_inc.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/modes/browser.inc](./src_modes_browser_inc.md) (2), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1), [src/main.cpp](./src_main_cpp.md) (1), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (1), [include/grv_color.h](./include_grv_color_h.md) (1)

Called from: [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (6), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (6), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 20 | `irPath(int n, char* o, size_t z)` |  |  |
| 21 | `irActive()` |  |  |
| 22 | `irStopReq()` |  |  |
| 23 | `irClickPulse()` |  |  |
| 24 | `irBrowserLineSel()` | the shared browser's cursor on the line (its mode shows the list) | hwv2SdBrowserLines |
| 31 | `irDrain()` |  | audioRecTake, write |
| 44 | `irStart(uint8_t deck)` |  | abort, audioInputPeak, audioRecSource, audioRecStart, begin, irPath, micApply, micWavHeader +2 |
| 64 | `irDeliver(const char* path)` | the take into the mode that asked for it, through its browser | djBrowse, djBrowseMove, djLoad, sdListDir, stoneRebuildAudioIdx |
| 79 | `irStop()` |  | abort, audioInputSetGate, audioRecStop, audioSampleRate, finish, irDeliver, irDrain, irPath +2 |
| 94 | `irTick()` | loop(), every pass | audioInputPeak, irDrain, irStop |
| 101 | `irDraw()` | over the mode's screen while it records | colRect, grvClamp, millis |
| 118 | `simtInRec(int k)` | runner: on, length (1/100 s), takes |  |
| 120 | `simtIrLoaded()` | runner: the current mode's file is a take of RECORD INPUT (/REC/INnnn.wav) |  |

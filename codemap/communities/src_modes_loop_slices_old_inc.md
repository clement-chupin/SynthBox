# src/modes/loop_slices_old.inc

src/modes/loop_slices_old.inc, lines 34-269, 20 functions.

> UNREACHABLE since 2026-12-02 (not #included): MODE_LOOP became a guitar looper (src/modes/loop.inc). Kept for the final clean-up (structure/CLEANUP.md): the bar captured on the clock, its 16 slices, the 16-step slice sequencer. MODE_LOOP: a bar of the output (or of the input) captured on the clock, cut into 16 slices played by a 16-step sequencer (2026-12-01, the owner: "fais LOOP", after Overtone's LOOP machine; design only, its code is AGPL). The PSRAM has no room for an always-recording buffer of seconds (39 KB free on the board), so the take goes to the card as MICRO's do (its 32 KB record ring, audioRecSource(1) = the output after the FX and the limiter; /REC/LOOPnnn.wav and its .smp written while it records: playable at once, raised to -1 dBFS at playback), then plays from the card on the first sample key (borrowed while in the mode, as MICRO; the pattern plays only here), its 1...

Calls into: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (10), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (8), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (5), [include/grv_color.h](./include_grv_color_h.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/modes/micro.inc](./src_modes_micro_inc.md) (2), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (1), [src/Leds.cpp](./src_Leds_cpp.md) (1), [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (10), [src/hw_test.cpp](./src_hw_test_cpp.md) (9), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 34 | `lpPath(int n, char* out, size_t sz)` |  |  |
| 35 | `lpReady()` |  | audioKeyLoaded |
| 36 | `lpPlaySlice(uint8_t s)` |  | audioKeySliceMarks, audioPlayKeyWin, lpReady, millis |
| 45 | `lpTakeLoaded(int take)` | ---- the capture ---- | audioLoadKey, lpPath |
| 51 | `lpRecStart()` |  | audioRecSource, audioRecStart, begin, bpmF, lpPath, micWavHeader, msgShow |
| 68 | `lpRecStop(bool keep)` |  | abort, audioRecLost, audioRecStop, finish, lpTakeLoaded, micWavHeader, msgShow |
| 83 | `lpDrain()` | the ring to the card, up to one bar | audioRecTake, lpRecStop, write |
| 99 | `lpStepTick()` | the shared step block (loop()), at each new drum2Step | lpPlaySlice, lpRecStart |
| 107 | `lpLabels()` |  | fxParamName |
| 112 | `lpEnter(uint8_t prev)` |  | audioClearAllKeys, audioKeysBorrow, lpTakeLoaded |
| 118 | `lpExit(uint8_t next)` |  | audioKeysReturn, audioStopAllSamples, lpRecStop |
| 125 | `lpButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the source | lpRecStart, lpRecStop, msgShow |
| 139 | `lpKey(uint8_t row, uint8_t col, bool pressed)` |  | lpPlaySlice |
| 151 | `lpFmt(int k, char* o, size_t n, float* norm)` |  |  |
| 159 | `lpPotLive(int i, char* out, size_t n, float* norm)` |  | lpFmt |
| 160 | `lpPots()` |  | applyFxPots, lpFmt, potPopupShow |
| 177 | `lpTick()` |  | lpDrain |
| 180 | `lpDraw(char* buf, size_t bufN)` |  | audioKeyLoaded, audioKeyViewWave, colRect, drawBtnRow, lpFmt, lpReady |
| 230 | `lpLeds()` |  | crdToIdx, lpReady, millis |
| 258 | `simtLoop(int k)` | The runner's metrics (simtLoop()): 0 the state (0 idle, 1 armed, 2 recording, 3 preparing, 4 ready), 1 the take (1-based, 0 none), 2 the steps with a slice, ... | lpReady |

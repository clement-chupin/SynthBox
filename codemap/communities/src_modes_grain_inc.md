# src/modes/grain.inc

src/modes/grain.inc, lines 36-441, 34 functions.

> MODE_GRAIN, the menu's GRANU since 2026-12-08 (src/modes/grain.inc): a granular sampler on ONE sample, on one page. The owner: "je veux repenser le mode GRANU : manipulation d'un seul sample, le tout sur une même page, un vrai sampler granulaire, tu peux t'inspirer du EVIL PET". The Evil Pet (Endorphin.es; design only): a buffer filled from a file or the input (once, or LIVE: always recording, an effect on what comes in, overdubbed), grains read from POSITION + a moving scan, their SIZE, the DENSITY, PITCH, SPRAY (the position's randomness), then SPREAD (stereo), DETUNE, SHAPE (the window: smooth to percussive), a share REVERSED; played polyphonically from the keys or as a drone; the screen shows the buffer and the grains moving in it. The old GRANU (4 samples cut in slices, MODE_GRANULAR2) stays in the tree, off the menu (structure/CLEANUP.md); the runner's "mode GRANU" still finds i...

Calls into: [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (47), [src/main.cpp](./src_main_cpp.md) (23), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (17), [include/grv_color.h](./include_grv_color_h.md) (16), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (14), [src/modes/browser.inc](./src_modes_browser_inc.md) (6), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4), [src/modes/micro.inc](./src_modes_micro_inc.md) (2), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (1), [src/Leds.cpp](./src_Leds_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (30), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/hw_test.cpp](./src_hw_test_cpp.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 36 | `grSend()` |  |  |
| 40 | `grKeySemis(int key)` | fourths, as HWV2's note layout |  |
| 41 | `grVoiceOf(int key)` |  |  |
| 42 | `grNoteOn(int key)` |  | audioGrainNote, grKeySemis, grVoiceOf, millis |
| 49 | `grNoteOff(int key)` |  | audioGrainNote, grVoiceOf |
| 57 | `grHoldSet(bool on)` |  | audioGrainNote |
| 61 | `grLoad(const char* path, const char* name)` |  | audioGrainLoad, msgShow |
| 69 | `grBrowseOpen()` |  | djBrowse, djBrowseMove |
| 79 | `grBrowsePick()` |  | djEntryPath, djOpen, grLoad |
| 85 | `grRecToggle()` |  | audioGrainRec, audioGrainRecMode, audioGrainState, micApply, msgShow |
| 95 | `grSaveStart()` |  | audioGrainLen, audioGrainRate, msgShow, write |
| 114 | `grSaveTick()` |  | audioGrainCopy, msgShow, write |
| 125 | `grLabels()` | ---- the hooks ---- | fxParamName |
| 131 | `grEnter(uint8_t prev)` |  | audioGrainLoad, audioGrainNote, audioGrainOpen, grBrowseOpen, grSend |
| 141 | `grExit(uint8_t next)` |  | audioGrainOpen |
| 147 | `grPlay()` | F1: the drone (the cloud at the root, no key) | audioGrainNote, msgShow |
| 154 | `grOptValue(int i, char* o, size_t n)` |  | audioGrainCap, audioGrainIsLong |
| 166 | `grOptChange(int d)` |  | audioGrainIsLong, audioGrainLoad, audioGrainLong, audioGrainNote, grSaveStart, grSend, grvClamp, msgShow |
| 179 | `grButton(uint8_t btn, bool pressed)` | the logical buttons: 1 the files (F2), 3 the options (F4) | grBrowseOpen |
| 184 | `grKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: notes only) | grNoteOff, grNoteOn, micSlotOf |
| 191 | `grFmt(int layer, int k, char* o, size_t n, float* norm)` | the knobs: [layer][k] -> the value, its text, its norm (the catch) |  |
| 205 | `grPotLive(int i, char* out, size_t n, float* norm)` |  | grFmt |
| 206 | `grPots()` |  | applyFxPots, grFmt, grSend, grvClamp, potAcc, potPopupShow |
| 230 | `grEnc(int ea, int eb)` | A the position, B the scan's speed | abs, djBrowseMove, grOptChange, grSend, grvClamp, millis, msgShow |
| 252 | `grPush()` | encoder B pushed: FREEZE (the scan stopped / back); the files: open / pick | grBrowsePick, grOptChange, grSend, msgShow |
| 259 | `grModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | audioGrainRecMode, grHoldSet, grRecToggle, msgShow |
| 265 | `grTick()` |  | audioGrainWave, djBrowseMove, grOptChange, grSaveTick, grSend, grvClamp, millis |
| 284 | `grDrawBrowser(char* buf, size_t bufN)` |  | colRect |
| 306 | `grDraw(char* buf, size_t bufN)` |  | audioGrainCap, audioGrainLen, audioGrainLoadFrac, audioGrainRate, audioGrainRecMode, audioGrainScan, audioGrainState, audioGrainVis +12 |
| 396 | `grLeds()` |  | crdToIdx, grKeySemis, grVoiceOf |
| 410 | `simtGrain(int k)` | The runner's metrics (simtGrain()) | audioGrainCap, audioGrainLen, audioGrainLoadFrac, audioGrainMaxGrains, audioGrainRecMode, audioGrainScan, audioGrainSpawned, audioGrainState |
| 438 | `simtGrainLoad(const char* path)` |  | grLoad |
| 439 | `simtGrainPush()` |  | grPush |
| 440 | `simtGrainOpt(int line, int d)` |  | grOptChange, grvClamp |

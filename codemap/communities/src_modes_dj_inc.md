# src/modes/dj.inc

src/modes/dj.inc, lines 28-525, 34 functions.

> MODE_DJ: two decks, A and B, to mix two sounds and make transitions (2026-12-01, the owner: "le but de ce mode DJ est de mixer deux sons ensemble, ainsi que de faire des transitions [...] deux pistes, une piste A et B, pilotées par les potentiomètres A et B"). The sound is audio_engine.cpp's DJ decks (deck A on pad 57, B on 58: each its track, speed, direction, loop, level and DJ filter: audioDJ*(..., deck)). It replaces the one-deck MODE_DJ of main.cpp, whose code stays (kDjOld, structure/CLEANUP.md). The controls (2026-12-02, the owner: "un simple F dédié [...] F1 : play / pause, F2 : FX, F3 : file select, et F4 : rec [...] ce qui laisse de la place sur le clavier principal pour les autres fonctionnalités de DJ"; "un zoom et un défilement dynamique"; "une pseudo détection des tempo / bpm affin de plus facilement sync les 2 morceaux"; "les encodeurs A et B servent à défiler les 2 pis...

Calls into: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (61), [include/grv_color.h](./include_grv_color_h.md) (21), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (18), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (15), [src/modes/browser.inc](./src_modes_browser_inc.md) (11), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (11), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (7), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (3), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (3), [src/smp_import.cpp](./src_smp_import_cpp.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (22), [src/hw_test.cpp](./src_hw_test_cpp.md) (17), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/modes/duo.inc](./src_modes_duo_inc.md) (5), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 28 | `djBrMove(int d)` | the list's cursor, the input's line above its first entry | djBrowseMove |
| 54 | `djApply(int d)` | the deck's level (its volume x the crossfader, full at the centre) and filter, at once | audioDJSetFilter, audioDJSetGain |
| 62 | `djApplyAll()` |  | djApply |
| 64 | `djLoad(int d)` | the file under the cursor into deck d (a folder: opened) | audioDJSetReverse, audioDJSetSpeed, audioLoadDJTrack, djApply, djBrowse, djBrowseUp, djEntryPath, msgShow |
| 85 | `djPlayToggle(int d)` | ---- the decks' playing ---- | audioDJIsLoaded, audioDJIsPlaying, audioDJPlayPause, djApply, msgShow |
| 90 | `djLoopSet(int d)` |  | audioDJLoop, bpmF, msgShow |
| 96 | `djStutter(int d)` |  | audioDJLoop, bpmF, msgShow |
| 102 | `djCue(int d, int k, bool longPress)` |  | audioDJGetLengthSeconds, audioDJIsLoaded, audioDJPosFrames, audioDJRate, audioDJSeek, djRecDrain, msgShow |
| 112 | `djRecToggle()` | ---- the mix to the card ---- | abort, audioRecSource, audioRecStart, audioRecStop, audioSampleRate, djRecDrain, finish, millis +4 |
| 130 | `djRecording()` |  |  |
| 131 | `djRecDrain()` |  | audioRecTake, write |
| 143 | `djDetect(int d)` | ---- the tempo ---- | audioDJPeaks, audioDJRate, smpBigAlloc |
| 189 | `djBpmNow(int d)` | as played |  |
| 190 | `djSync(int d)` | deck d's tempo and beat onto the other's | audioDJGetLengthSeconds, audioDJIsLoaded, audioDJPosFrames, audioDJRate, audioDJSeek, audioDJSetSpeed, djBpmNow, msgShow |
| 210 | `djScroll(int d, int det)` | an encoder: the deck's playhead, a beat a detent (a bar turned fast; 2026-12-02, the | abs, audioDJGetLengthSeconds, audioDJIsLoaded, audioDJPosFrames, audioDJRate, audioDJSeek, bpmF, millis |
| 223 | `djLabels()` |  | fxParamName |
| 228 | `djEnter(uint8_t prev)` |  | djApplyAll, djBrowse |
| 234 | `djExit(uint8_t next)` | (the decks keep playing in the background) | djApplyAll |
| 235 | `djPlay()` | F1 / PLAY | djPlayToggle |
| 236 | `djButton(uint8_t btn, bool pressed)` | (F2 is the FX: fxTriggerBtn()) | djBrowse, djBrowseFirst, djRecToggle, prjBrowseSeed |
| 244 | `djModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the picked deck's playing | audioDJSetReverse, djLoopSet, djStutter |
| 254 | `djKey(uint8_t row, uint8_t col, bool pressed)` |  | audioDJIsLoaded, audioDJSeek, djApplyAll, djCue, djPlayToggle, djSync, millis, msgShow |
| 273 | `djEnc(int ea, int eb)` | HWV2's encoders (hwv2PotsToAccum()): scroll deck A / B, or the files | djBrMove, djScroll |
| 277 | `djPush(int d)` | encoder A's (0) / B's (1) push | djLoad, djPlayToggle, irStart |
| 282 | `djPotLive(int i, char* out, size_t n, float* norm)` |  |  |
| 289 | `djPots()` |  | applyFxPots, audioDJSetSpeed, djApply, djBpmNow, djEnc, djPotLive, potPopupShow |
| 311 | `djTick()` |  | audioDJGetLoadGen, audioDJIsLoaded, audioDJPeaks, djApplyAll, djBrMove, djBrowseUp, djDetect, djOpen +3 |
| 346 | `djDeckDraw(int d, int y, char* buf, size_t bufN)` | 40 px: the name and tempo, a 24 px scrolling waveform, the settings | audioDJGetDecodedFrames, audioDJGetLengthSeconds, audioDJGetPosFrac, audioDJIsLoaded, audioDJIsPlaying, audioDJLoadError, audioDJPosFrames, audioDJRate +5 |
| 406 | `djDrawBrowser(char* buf, size_t bufN)` | FICHIERS: the folder, 12 entries | colRect |
| 442 | `djDraw(char* buf, size_t bufN)` |  | audioDJIsPlaying, colBgBegin, colRect, djDeckDraw, djDrawBrowser, fKeysDraw, keyCell |
| 482 | `djLeds()` |  | audioDJIsPlaying, crdToIdx, millis |
| 504 | `simtDj(int k)` | The runner's metrics (simtDj()): 0 A playing, 1 B playing, 2 A loaded, 3 B loaded, 4 the zoom, 5 the crossfader (%), 6 the picked deck, 7 the browser's entri... | audioDJIsLoaded, audioDJIsPlaying, audioDJPosFrames, audioDJRate, djBpmNow |
| 513 | `simtDjDir(const char* p)` | the runner's djdir PATH: the browser in that folder | djBrowse |
| 516 | `simtDjAct(const char* act, int d, int arg)` | The runner's / the board bridge's "dj ACTION D [ARG]" (the board has no injection for HWV2's encoders and F keys): load D N (entry N of the browser into deck... | audioDJIsLoaded, audioDJSeek, djLoad, djPlayToggle, djScroll, djSync |

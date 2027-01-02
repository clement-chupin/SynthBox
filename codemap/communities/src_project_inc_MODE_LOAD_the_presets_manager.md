# src/project.inc § MODE_LOAD: the presets' manager

src/project.inc, lines 1145-1538, 29 functions.

> The projects of /PROJETS (the folders holding a projet.grv, newest first), each its name (2026-12-08, the owner: "un mode de gestion des preset enregistrés, permettant de les charger / supprimer / renommer [...] via une combinaison de 2 mots parmi une grande liste"). The list: encoder B / the joystick's Y / the keys pick one (the picked key again: loaded), B pushed or B1 / F1 load it (its mode entered), B2 / F2 NOMMER, B3 / F4 SUPPRIMER (B3 again: the folder removed; anything else cancels). Naming: two wheels, encoder A the noun, B the adjective (the joystick: X the wheel, Y its word), B1 / B pushed OK, B2 HASARD (both drawn), B3 ANNULER. The card's work (load, nom.txt, the removal) is done by ldTick() (loop()): the keys' hook only asks (it runs on the keys' task).

Calls into: [src/project.inc](./src_project_inc.md) (19), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (13), [include/grv_color.h](./include_grv_color_h.md) (13), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (12), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (9), [src/smp_import.cpp](./src_smp_import_cpp.md) (5), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (4), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (2), [src/main.cpp § GLOBALS](./src_main_cpp_GLOBALS.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2), [src/modes/duo.inc](./src_modes_duo_inc.md) (2), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (26), [src/hw_test.cpp](./src_hw_test_cpp.md) (16), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (6), [src/project.inc](./src_project_inc.md) (6), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1145 | `ldScan()` | The projects of /PROJETS (the folders holding a projet.grv, newest first), each its name (2026-12-08, the owner: "un mode de gestion des preset enregistrés, ... | ldReadPreview, psReadName |
| 1189 | `ldLoad()` |  | msgShow, pjApply, pjCopying, pjLoadFile, prjSet |
| 1202 | `ldRescanAt(int num)` | the list read again, the cursor on that folder (or where it was) | ldScan, min |
| 1209 | `ldDeleteNow()` | the picked folder: its files, then itself (never anything outside it) | isAudioFile, ldRescanAt, pjCopying, prjSet, recAnyOpen, recBase, remove, smpCachePath |
| 1237 | `ldNameOpen()` |  | psWordIdx, random |
| 1248 | `ldNameStep(int col, int d)` | a wheel turned (stops at its list's ends) | grvClamp |
| 1253 | `ldNameRandom()` |  | random |
| 1254 | `ldNameSaveNow()` |  | msgShow, psWriteName |
| 1263 | `ldAskLoad()` | The three actions, from any hook (done by ldTick()) |  |
| 1264 | `ldB1()` |  | ldAskLoad |
| 1269 | `ldB2()` |  | ldNameOpen, ldNameRandom |
| 1274 | `ldB3()` |  |  |
| 1279 | `ldPushB()` |  | ldAskLoad |
| 1280 | `ldMove(int d)` |  |  |
| 1282 | `ldEnc(int ea, int eb)` | Encoders (HWV2, main.cpp): naming, A the noun and B the adjective (a fast turn x4); | abs, ldMove, ldNameStep, millis |
| 1293 | `ldEnter(uint8_t prev)` |  | ldScan |
| 1295 | `ldButton(uint8_t btn, bool pressed)` | The old buttons (HWV1's B1 / B2 / B4; | ldB1, ldB2, ldB3 |
| 1299 | `ldModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | ldB1, ldB2, ldB3 |
| 1305 | `ldKey(uint8_t row, uint8_t col, bool pressed)` | the 16 keys: the list's first 16 (the picked key again: loaded) | ldAskLoad |
| 1313 | `ldPots()` |  |  |
| 1314 | `ldTick()` |  | joyStepY, ldDeleteNow, ldLoad, ldMove, ldNameSaveNow, ldNameStep, ldReadPreview, msgShow +1 |
| 1333 | `ldLabels()` |  |  |
| 1338 | `ldReadPreview()` | the picked project's sounds and its screen, if any | prjSounds, smpBigAlloc |
| 1358 | `ldLeds()` |  | crdToIdx |
| 1368 | `ldDrawNaming()` | two wheels: the noun, the adjective; the picked words in the middle, boxed | colRect |
| 1412 | `ldDraw(char* buf, size_t bufN)` |  | colBgBegin, colBgRect, colRect, ldDrawNaming |
| 1477 | `simtProj(int what)` | The test runner's metrics (pjopen, pjcount, pjnum, pjcfg, pjshot, pjrec, pjaudios, pjknob1) | audioFeKnobValue, ldScan, pjCopying, pjRefs, prjSounds, psWordIdx, recDir |
| 1520 | `sdCardLost()` | ---- the card pulled out / put back while running (2026-12-05, the owner: "je veux pouvoir retirer et remettre la carte sd en cours d'utilisation"): loop()'s... | audioDJCloseFiles, audioDJPlayPause, audioRecStop, audioSSCloseFiles, audioStopAllSamples, duoTsLive, finish, lpRecEnd +5 |
| 1535 | `sdCardBack()` |  | msgShow |

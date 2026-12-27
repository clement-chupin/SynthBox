# src/modes/gene.inc

src/modes/gene.inc, lines 99-901, 68 functions.

> MODE_GENE ("GENE"): an automatic genetic music generator (2026-12-18, the owner: "je veux fusionner les modes NOOB et GEN, utilisé au mieux les B1-3, utiliser les instruments de FM1 / DX7. Le but de ce nouveau mode serait un générateur de musique génétique automatique. Supprime le mode MOD"). It takes MOD's place (the enum, the GENER tab); NOOB and GEN are off the menu (their code kept: CLEANUP 3a17). A genome = a 4-bar phrase: a chord progression (a scale degree a bar), drums (kick / snare / closed / open hat as 16-step masks, the 4th bar its own fill), a bass (a chord tone a step), a melody (two 16-step motifs A / B and a form: A B A' rest... A' = A moved with the chord), chord stabs (a rhythm, a length, a voicing), the instruments (an FM1 synth for the bass, a DX7 patch for the melody and chords). The notes are degrees of the GAMME / TONIQUE (FX twice; the chromatic scale: the natu...

Calls into: [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (19), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (19), [src/main.cpp](./src_main_cpp.md) (16), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (15), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/felucca_host.c](./src_felucca_host_c.md) (6), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (4), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/NoteMap.cpp](./src_NoteMap_cpp.md) (3), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (27), [src/hw_test.cpp](./src_hw_test_cpp.md) (26), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 99 | `geRng()` |  |  |
| 100 | `geRand(int n)` |  | geRng |
| 101 | `geChance(int pct)` |  | geRand |
| 102 | `geBits(uint16_t m)` |  |  |
| 105 | `geScale()` |  |  |
| 106 | `geNote(int deg, int oct)` | a scale degree (may be negative or past the octave) at octave oct (4 = middle C's) | geScale, grvClamp, scaleInterval, scaleSizeOf |
| 113 | `geSize()` |  | geScale, scaleSizeOf |
| 114 | `geChordTone(int root, int t, uint8_t voicing)` | chord tone t (0 root, 1 third, 2 fifth, 3 the 4th note) in scale degrees |  |
| 120 | `geFmCount()` |  | fe_inst_count |
| 121 | `geRandomFm()` | a synth of FM1's bank, a bass's when the bank has a bass category | fe_cat_name, fe_inst_cat, geFmCount, geRand |
| 131 | `geRandomDx()` |  | audioDxCount, geRand |
| 132 | `geRandMask(int hits, int bias)` | hits spread over 16, on the 8ths more often unless bias (syncopation %) | geBits, geChance, geRand |
| 141 | `geRandDrums(GeGene& g)` |  | geChance, geRand, geRandMask |
| 152 | `geRandBass(GeGene& g)` |  | geChance, geRand |
| 164 | `geRandMotif(int8_t* m)` |  | geChance, geRand, grvClamp |
| 179 | `geRandMelody(GeGene& g)` |  | geRand, geRandMotif |
| 184 | `geRandChords(GeGene& g)` |  | geChance, geRand, geRandMask |
| 193 | `geRandLane(GeGene& g, int lane)` |  | geRandBass, geRandChords, geRandDrums, geRandMelody |
| 203 | `geClose(int v, int target, int span)` | 0..100 | abs |
| 204 | `geEval(GeGene& g)` |  | abs, geBits, geClose, geSize, grvClamp, max, min |
| 256 | `geRandomGene(GeGene& g)` |  | geEval, geRandBass, geRandLane, geRandomDx, geRandomFm |
| 264 | `geMutate(GeGene& g, int rate)` | rate 0..100 | geChance, geRand, geRandomDx, geRandomFm, grvClamp |
| 288 | `geTournament(int k, int avoid)` |  | geRand |
| 297 | `geBest()` |  |  |
| 298 | `geChild(GeGene& c, int rate)` | c (a slot) = a child of the current or the fittest, and another | geChance, geEval, geMutate, geTournament |
| 316 | `geWorst()` | the least fit, never the current nor the best | geBest |
| 322 | `geAllOff()` |  |  |
| 326 | `geLoadSounds()` | The CPU (board, 2026-12-18): the DX7's 6 voices held by overlapping chords and their tails took ~600 us of the 1451, the drums' open hats ~500: each lane is ... | audioDxCount, audioFeAllOff, audioFeKnob, audioFeLoad, geFmCount |
| 334 | `geFmStore(int midi, uint8_t t)` | a synth's pattern notes are stored without the track's octave (fmStepPlay()) |  |
| 340 | `geFmPut(Fm1Step* P, int step, uint8_t note, int len, int vel)` |  | grvClamp |
| 347 | `geWrite(int col)` | column col's genome (colG) into its patterns, the muted lanes left out | dxGestClear, geChordTone, geFmPut, geFmStore, geNote, grvClamp, hit, min |
| 411 | `geUndoDrop(int col)` | the mutations kept for column col forgotten (another genome written there) |  |
| 418 | `geAssign(int col)` | the current genome into column col (written) | geUndoDrop, geWrite |
| 425 | `geWriteAll()` |  | geWrite |
| 426 | `geRowPat(int r)` | the pattern a row plays (or will, queued) | dxShownPat, fmSi |
| 431 | `geRowCol(int r)` |  | geRowPat |
| 432 | `geRowSet(int r, int col, bool realign = false)` | the row plays column col (queued at the bar while playing) | dxGestPick, dxGestQueueNow, fmQueueAny |
| 439 | `geFollowAll()` |  | geRowSet |
| 440 | `geSetCur(int i)` |  | geAssign, geLoadSounds |
| 446 | `geEvolve(int rate)` | a child born, written into the write column, played next | geChild, geSetCur, geWorst |
| 451 | `geNewPop()` |  | bigPopupShow, geBest, geRandomGene, geSetCur |
| 458 | `geEnsure()` |  | audioModeMem, dxEnsure, geBest, geRandomGene, millis |
| 472 | `geBarStart()` |  | geEvolve, geFollowAll, geSetCur |
| 481 | `geStepPlay()` | the shared clock's step block (main.cpp, before the tracks play), every mode: it evolves only in GENE | geBarStart |
| 485 | `geLoopTick()` | loop(), every mode |  |
| 491 | `geEnter(uint8_t prev)` |  | audioDxCount, audioDxVoiceMax, audioFeVoiceMax, fm1IsKit, geAssign, geEnsure, geFmCount, geLoadSounds +2 |
| 514 | `geExit(uint8_t next)` |  | audioDxVoiceMax, audioFeJoy, audioFeVoiceMax |
| 521 | `geLabels()` |  | fxParamName |
| 527 | `geButton(uint8_t btn, bool pressed)` | the logical buttons (kId): 1 GEL (F2), 2 FX (F3), 3 the page (F4) | msgShow, potPopupShow |
| 536 | `geSelKept()` |  |  |
| 537 | `geKeep()` | B1 GARDER: the write column kept, GENE on the next free one (the rows following it: there at the phrase) | bigPopupShow, geAssign, geEval, geRowSet, min |
| 553 | `geModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: GARDER / LIBERER, SUIVANT (a vote down, the next child at the bar), BOND (a child mutated hard, at the bar) | bigPopupShow, geChild, geEval, geEvolve, geKeep, geSelKept, geSetCur, geWorst +2 |
| 583 | `geSlotOf(uint8_t row, uint8_t col)` | the 4 x 4 from its top-left key; -1 = none |  |
| 587 | `gePickCol(int r, int c)` | a grid cell: row r plays column c (the write column: it follows GENE again) | geRowSet |
| 595 | `geLaneCol(int l)` | The 16 keys: a column a lane (DRM BAS MEL ACC), from the top MUTE / MUTATION / ANNULER / SUIVANT. | geRowCol |
| 596 | `geCopyLane(GeGene& d, const GeGene& s, int l)` |  |  |
| 604 | `geLaneSet(int col, int l, const GeGene& src)` | lane l of column col from src, written (the current genome too there) | geCopyLane, geEval, geWrite |
| 610 | `geLaneAct(int a, int l)` | a: 0 MUTE, 1 MUTATION, 2 ANNULER | geCopyLane, geLaneCol, geLaneSet, geMutate, geWriteAll, max, potPopupShow |
| 644 | `geKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: no card work) | geLaneCol, gePickCol, geSlotOf, millis, potPopupShow |
| 668 | `geFmt(int k, char* o, size_t n, float* norm)` |  | audioDxCount, audioDxName, fe_inst_name, geFmCount, max, potEnum |
| 693 | `gePotLive(int i, char* out, size_t n, float* norm)` |  | geFmt |
| 698 | `gePots()` |  | applyFxPots, audioDxCount, geEnsure, geEval, geFmCount, geFmt, geLoadSounds, grvClamp +3 |
| 730 | `geTick()` |  | audioFeJoy, geLaneAct, geWriteAll, millis |
| 739 | `gePatStep(int d)` | encoder B (main.cpp's hwv2PatStep / the clear popup, fm1ClearSi 14): every row to the next column | bigPopupShow, gePickCol |
| 746 | `geCurPat()` |  |  |
| 748 | `geDraw(char* buf, size_t bufN)` |  | audioDxName, colRect, fe_inst_name, geEnsure, geFmt, geLaneCol, geRowCol, min |
| 841 | `geLeds()` |  | crdToIdx, geLaneCol, geSlotOf |
| 864 | `simtGene(int k)` | The runner's metrics: 0 the generation, 1 the current (1-based), 2 its fitness, 3 the DX7 notes of the write column's pattern, 4 its DRUMS hits, 5 GEL, 6 the... | geBest, geEnsure |

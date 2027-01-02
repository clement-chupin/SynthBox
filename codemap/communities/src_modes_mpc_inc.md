# src/modes/mpc.inc

src/modes/mpc.inc, lines 107-836, 69 functions.

> MODE_MPC ("MPC"): finger drumming, drum and bass (2026-12-16, the owner: "un mode MPC. Prenant entièrement utilisation du côté finger drumming de l'objet [...] tapoter afin de générer des rythmes et des FX en mode drum and bass [...] des touches où à l'appui et au relâchement, un son est produit permettant de multiplier les sons joués et la réactivité"; picked: a mode of its own, DRUMS's kit, a sound on the press and one on the release set per key, a row of FX held). 2026-12-18 (the owner: "retire la ligne de FX, je veux du charley, c'est à dire une cymbal qui s'ouvre et qui se ferme selon l'appui de la touche"): the top row = 4 CHARLEY pads (13..16, `mpIsHat()`): the press opens the hat (it rings while held: a long DUREE), the release closes it (its sound choked over JEU's K2 FERMETURE ms, `dxChoke()`, then the release's chick if it has one); recorded and played

Calls into: [src/main.cpp](./src_main_cpp.md) (15), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (13), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (12), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (9), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (8), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (8), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (5), [include/grv_color.h](./include_grv_color_h.md) (5), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (4), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (4), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (3), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (3)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (26), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (16), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (15), [src/hw_test.cpp](./src_hw_test_cpp.md) (13), [src/beat_menu.inc](./src_beat_menu_inc.md) (6), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 107 | `mpLp()` |  |  |
| 108 | `mpLen()` |  | mpLp |
| 109 | `mpSlotOf(uint8_t row, uint8_t col)` | the 4 x 4 from its top-left key; -1 = none |  |
| 114 | `mpPadOfSlot(int s)` | slot 4..15 -> pad 0..11 (pad 0 bottom-left, a row up +4) |  |
| 115 | `mpIsHat(int p)` |  |  |
| 116 | `mpSlotOfPad(int p)` |  |  |
| 127 | `mpCyShared(int k)` | MPC's own cymbals (2026-12-18, the owner: "les cymbals dans MPC font trop cheap": the charleys played DRUMS's OHH, the old cooked sample): SOPHIE's metallic ... |  |
| 128 | `mpCyHolds(int k)` | an open hat: held while its key is |  |
| 129 | `mpIsCy(int d)` |  |  |
| 132 | `mpBankOf(int b)` | F4's bank: a DRUMS drum played as the other half of the 16 (1-8 <-> 9-16); |  |
| 133 | `mpMap(int d, int b = -1)` |  | mpBankOf |
| 135 | `mpDrumOf(int p, int d, int b = -1)` | pad p's drum d as played: MPC2's charleys (12..15) take their own drums (their second set is F4's), the pads F4's half | mpMap |
| 138 | `mpH2Factory()` |  |  |
| 150 | `mpH2Ensure()` |  | audioModeMem, mpH2Factory |
| 156 | `mpSndAt(int p, int side, int b = -1)` | pad p's sound (side 0 the press, 1 the release): a charley in F4's bank B takes its second set | mpBankOf, mpH2Ensure, mpIsHat |
| 160 | `mpSndName(int d)` |  | dxPadName, mpIsCy |
| 161 | `mpCyFactory(int i, MetalPatch& p)` |  | mtFactoryPatch |
| 182 | `mpCyEnsure()` | Each cymbal's own sound, edited as a METAL drum (2026-12-18, the owner: "dans MPC > Cymbal, j'aimerais pouvoir régler beaucoup plus le son, un peu comme le k... | audioModeMem, mpCyFactory |
| 187 | `mpCyPatch(int i, MetalPatch& p)` |  | mpCyEnsure, mpCyFactory |
| 198 | `mpCyMuteEng(int m)` |  |  |
| 199 | `mpCyMutePatch(int m, MetalPatch& p)` |  | grvClamp, mpCyPatch |
| 215 | `mpEngNote(int e)` |  |  |
| 217 | `mpCyEng(int h, int role, int k, float* tune)` | the engine pad for charley h's role (0 press, 1 release, 2 damped) of kind k (a cymbal; | audioMetalSetPad, audioMetalSetPadHold, mpCyHolds, mpCyMuteEng, mpCyMutePatch, mpCyPatch, mpCyShared, mpEngNote |
| 233 | `mpCySend()` |  | audioMetalSetPad, mpCyMuteEng, mpCyMutePatch, mpCyPatch, mpCyShared |
| 239 | `mpDrumEd()` | B3's drum: the picked pad's press drum, or its release's (came from RELACHE); | mpDrumOf, mpSndAt |
| 246 | `mpEdPages(int d)` | B3's sound editing, a DRUMS drum (DRUMS's own pages) or an MPC cymbal (METAL's 5 pages on its own patch) | dxSndPagesOf, mpIsCy |
| 247 | `mpEdLabel(int d, int pg)` |  | dxSndLabelOf, mpIsCy |
| 248 | `mpEdName(int d)` |  | mpSndName |
| 249 | `mpEdPar(int d, int pg, int k)` |  | dxParNameOf, mpIsCy |
| 250 | `mpEdFmt(int d, int pg, int k, char* o, size_t n, float* norm)` |  | dxFmtOf, mpCyPatch, mpIsCy, mtFmtP |
| 254 | `mpEdEdit(int d, int pg, int k, float dl, float& acc)` |  | dxSndEdit, mpCyEnsure, mpCySend, mpIsCy, mtEditP |
| 268 | `mpFactoryKit()` |  |  |
| 294 | `mpEnsure()` |  | audioModeMem, dxEnsure, mpFactoryKit |
| 311 | `mpResetKit()` | F4 held 1 s, then F4 (main.cpp's rsPoll(), 2026-12-26): the pads' sounds, the charleys' second set, the cymbals and the kit B3's pages edit (DRUMS's, MPC2 DR... | dxResetKit, mpCyEnsure, mpCyFactory, mpCySend, mpEnsure, mpFactoryKit, mpH2Ensure, mpH2Factory |
| 326 | `mpPlaySnd(const MpSnd& s, float velMul, int pad = -1, bool rel = fa...)` | pad: a charley's, its own engine pads | audioMetalHit, dxHit, fxRandHit, grvClamp, mpCyEng, mpCyShared, mpDrumOf, mpIsCy +1 |
| 340 | `mpCyDamp(uint8_t pad, float velMul, int bank = -1)` | the damping of charley `pad`'s open cymbal, at its release: its level = the press's x what still rings (the cymbal's decay since the press) | audioMetalHit, grvClamp, millis, mpCyEng, mpCyHolds, mpCyPatch, mpSndAt |
| 357 | `mpHit(uint8_t pad, bool rel, float velMul = 1.0f, int bank = -1)` | bank: the one the hit was played in (-1 F4's) | audioMetalChoke, dxChoke, millis, mpBankOf, mpCyDamp, mpDrumOf, mpIsCy, mpIsHat +2 |
| 373 | `mpQPush(uint8_t f)` |  | millis |
| 381 | `mpS16()` |  | bpmF |
| 383 | `mpPosAt(uint32_t ms)` | the shared clock's position in ticks from mpOrg's bar, at the time ms | grvClamp, mpS16 |
| 388 | `mpMod(int64_t a, int64_t m)` |  |  |
| 389 | `mpRecord(uint8_t f, int64_t raw, bool fromRoll)` |  | grvClamp, mpLen, mpLp, mpMod, msgShow |
| 411 | `mpAdvance(int64_t pos)` | plays the events in (mpLastPos, pos] | frzMuted, mpHit, mpLen, mpLp, mpMod, psGated |
| 427 | `mpFrz(uint32_t& h)` | the cache (src/freeze_ui.inc): the loop and its kit into the signature, its steps (0: empty) | frzHash, mpLp, psGated |
| 436 | `mpStartRun()` |  |  |
| 437 | `mpQueue(uint8_t l)` |  | bigPopupShow, millis, mpPosAt |
| 443 | `mpPatStep(int d)` |  | mpEnsure, mpQueue |
| 444 | `mpCurPat()` |  |  |
| 445 | `mpPatClear()` |  | mpLp, msgShow |
| 446 | `mpUndo()` |  | max, mpLp, msgShow |
| 458 | `mpFxSet(uint8_t k, bool on)` | the FX keys (loop()): on at the press, back at the release | fxPunchApply, fxPunchRevert, millis |
| 469 | `mpFxSync(uint8_t want)` |  | mpFxSet |
| 475 | `mpRollTicks()` |  | max |
| 480 | `mpRollTick(uint32_t now)` |  | mpHit, mpPosAt, mpRecord, mpRollTicks, mpS16 |
| 497 | `mpLoopTick()` | loop(), every mode: the queued hits recorded, the FX, the loop played on the shared clock | applyFxSys, audioMetalChoke, dxChoke, grvClamp, millis, mpAdvance, mpDrumOf, mpFxSync +7 |
| 544 | `mpLabels()` |  | fxParamName, mpDrumEd, mpEdPar |
| 555 | `mpEnter(uint8_t prev)` | (MPC2: no METAL cymbals) | audioPunchPrepare, mpCySend, mpEnsure |
| 556 | `mpExit(uint8_t next)` |  | mpFxSync |
| 561 | `mpButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank | msgShow |
| 570 | `mpDrumBtn()` |  | bigPopupShow, mpDrumEd, mpEdLabel, mpEdName, mpEdPages, mpLp, potPopupShow |
| 589 | `mpModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the page, undo the last pass, the loop's length | mpDrumBtn, mpDrumEd, mpEdLabel, mpUndo |
| 605 | `mpKey(uint8_t row, uint8_t col, bool pressed)` | (the keys' task: plays, queues; loop() records) | mpHit, mpIsHat, mpPadOfSlot, mpQPush, mpSlotOf, mpSndAt |
| 617 | `mpFmt(int k, char* o, size_t n, float* norm)` |  | mpDrumEd, mpDrumOf, mpEdFmt, mpLp, mpSndAt, mpSndName, potEnum |
| 641 | `mpPotLive(int i, char* out, size_t n, float* norm)` |  | mpFmt |
| 646 | `mpPots()` |  | applyFxPots, grvClamp, mpDrumEd, mpEdEdit, mpEdFmt, mpEdPar, mpEnsure, mpLp +4 |
| 690 | `mpTick()` |  |  |
| 696 | `mpDraw(char* buf, size_t bufN)` |  | colRect, millis, mpDrumEd, mpDrumOf, mpEdLabel, mpEdName, mpEdPar, mpEnsure +8 |
| 776 | `mpLeds()` |  | crdToIdx, millis, mpIsHat, mpPadOfSlot, mpSlotOf, mpSndAt |
| 799 | `simtMpc(int k)` | The runner's metrics: 0 the loop (1-based), 1 its events, 2 hits since boot, 3 the picked pad (1-based), 4 the page, 5 REC, 6 QUANT, 7 the loop's bars, 8 ROL... | audioMetalPadAmp, mpDrumEd, mpEnsure, mpLp, mpSndAt |

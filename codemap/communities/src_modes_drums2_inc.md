# src/modes/drums2.inc

src/modes/drums2.inc, lines 62-1495, 128 functions.

> MODE_DRUMS2, named "DRUMS": every drum machine of GrvEP in one (2026-12-08: DRUMS and METAL merged, the owner: "un mode DRUMS2, qui viendra fusionner les 2 modes DRUMS et METAL"; 2026-12-09: "rationnaliser les modes de drums [...] renommer DRUMS2 en DRUMS, et supprimer définitivement les anciens METAL et DRUMS [...] ALEA, TRIG et MACHINE [...] intégrés leurs fonctionnalités / sons clés dans DRUMS"; their modes are gone, git 507a577 has them). 16 drums, each its MODELE from one list (K4 on the sound's first page): DRUMS's eight cooked sounds (KK1 SN1 CHH OHH ZAP SWP BLP RIS, playDrum()), METAL's seven models (SOPHIE's FM percussion, src/metal_sophie.inc, the METAL engine's pads 0..15), MACHINE's sixteen (drums synthesized from scratch, src/machine_dsp.inc, its pads 0..15) and SAMPLE: a short file of the card drawn at random (ALEA's walk,

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (49), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (23), [src/main.cpp](./src_main_cpp.md) (16), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (15), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (13), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (7), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (5), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (46), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (43), [src/hw_test.cpp](./src_hw_test_cpp.md) (37), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (11), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (10), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (10), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (5), [src/modes/gene.inc](./src_modes_gene_inc.md) (5), [src/beat_menu.inc](./src_beat_menu_inc.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (4), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 62 | `dxSrcOf(uint8_t m)` |  |  |
| 154 | `dxPolyOf(uint8_t pat)` |  |  |
| 155 | `dxPolyOn()` |  | dxPolyOf |
| 156 | `dxPyReset()` |  |  |
| 170 | `dxSrc(uint8_t pad)` |  | dxSrcOf |
| 171 | `dxIsMetal(uint8_t pad)` |  | dxSrc |
| 172 | `dxOn(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 173 | `dxAlt(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 174 | `dxSetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a)` |  |  |
| 175 | `dxCond(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 176 | `dxSetCond(uint8_t pat, uint8_t pad, uint8_t s, uint8_t c)` |  |  |
| 177 | `dxLenOf(uint8_t pad)` |  | dxPolyOn, grvClamp |
| 178 | `dxLen()` | (POLY: the picked drum's) | dxLenOf |
| 179 | `dxPages()` |  | dxLen |
| 180 | `dxFactoryModel(uint8_t pad)` | the factory kit's model of this drum | acKitPatch, mtFactoryPatch |
| 187 | `dxModelName(uint8_t m)` |  |  |
| 194 | `dxFamilyName(uint8_t m)` |  | dxSrcOf |
| 195 | `dxFileName(uint8_t pad)` |  |  |
| 200 | `dxPadName(uint8_t pad)` | The drum's name: the factory kit's own (KICK, RIM...) while it has its factory model, else its model's (a sample: its file) | dxFactoryModel, dxFileName, dxModelName |
| 206 | `dxSendPad(uint8_t i)` |  | audioAcouSetPad, audioMachineSetPad, audioMetalSetPad, dxSrc |
| 212 | `dxSmpLoad(uint8_t pad)` | a SAMPLE drum's file into its key | audioLoadKey |
| 218 | `dxSmpAssign(bool load)` | The SAMPLE drums' keys: each keeps its own, the others get the free ones (8 at most); | audioStopKey, dxSmpLoad |
| 231 | `dxSmpCount(int except)` |  |  |
| 233 | `dxFactoryPad(uint8_t i)` | a drum's factory sound (its steps untouched) | acKitPatch, dxFactoryModel, mcFactoryPatch, mtFactoryPatch |
| 244 | `dxEnsure()` |  | audioModeMem, dxFactoryPad, dxPyReset, dxSendPad |
| 298 | `dxPickEnsure()` |  | audioModeMem |
| 304 | `dxPick(uint8_t pad, bool quiet)` |  | dxPickEnsure |
| 309 | `dxpInDir(const char* path, const char* dir)` |  |  |
| 315 | `dxpDirUses(const char* dir)` |  | dxpInDir |
| 320 | `dxpPathUsed(const char* path, uint8_t pad)` |  |  |
| 325 | `dxpDirLearn(const char* dir)` |  | random |
| 330 | `dxpDirPick()` | a learned folder (the least used by the drums, ties drawn), or one of its parents | dxpDirUses, random |
| 348 | `dxpDead(const char* path)` |  |  |
| 349 | `dxpDeadLearn(const char* path)` |  | dxpDead, random |
| 354 | `dxpEligible(const char* n, bool isDir)` |  | isAudioFile |
| 359 | `dxpOpen()` |  |  |
| 365 | `dxpRestart()` |  | dxpOpen |
| 366 | `dxpFail()` | this try found nothing: from the root again (or a learned folder), or give up | bigPopupShow, dxpDirPick, dxpOpen, dxpRestart |
| 377 | `dxHistPush(uint8_t pad, const char* path)` |  |  |
| 382 | `dxSmpSet(uint8_t pad, const char* path, bool play)` |  | dxSmpLoad |
| 387 | `dxpDone(uint8_t pad, const String& full)` |  | dxHistPush, dxSmpSet |
| 395 | `dxpTick()` |  | alAudioSeconds, dxpDead, dxpDeadLearn, dxpDirLearn, dxpDirUses, dxpDone, dxpEligible, dxpFail +4 |
| 450 | `dxSmpBack(uint8_t pad)` | the sound before | dxSmpSet |
| 458 | `dxHasLock(uint8_t pat, uint8_t pad, uint8_t step)` |  |  |
| 462 | `dxLkVal(int k, const int8_t* l)` | (the drum's: +0, x1, 85 %) |  |
| 466 | `dxStreamOn(uint8_t q)` | At most 3 sample drums streamed from the card at once (ALEA's: ~70 card reads a second, ~3 streams): a new streamed hit past it stops the oldest. | audioKeySounding, audioKeyStreamed, millis |
| 471 | `dxStreamRoom(uint8_t pad)` |  | audioKeyStreamed, audioStopKey, dxStreamOn |
| 485 | `dxSmpLenMs(int dec)` | (0: the whole sound) |  |
| 487 | `dxHit(uint8_t pad, float vel, float semi = 0.0f, float decMul =...)` | One hit: vel 0..1 (85 % = a step's own level unset), semi / decMul from the step (and the alterations, the joystick's burst). | audioAcouHit, audioKeyLoaded, audioMachineHit, audioMetalHit, audioPlayKeyEx, dxSmpLenMs, dxSrcOf, dxStreamRoom +3 |
| 517 | `dxChoke(uint8_t pad, uint8_t fadeMs)` | The drum's sound cut over fadeMs, whatever its engine (MPC's charley: the hat closed at the key's release, 2026-12-18) | audioAcouChoke, audioDrum2Choke, audioMachineChoke, audioMetalChoke, audioStopKey, dxSrcOf |
| 529 | `dxHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float de...)` | With its alteration: 50% one time in two, RND a pitch +-12 at random, DBL a 2nd hit half a step later. | bpmF, dxHit, millis, random |
| 542 | `dxHitStep(uint8_t pat, uint8_t pad, uint8_t step)` |  | dxAlt, dxHitAlt, dxLkVal |
| 548 | `dxFill()` | F4 held |  |
| 549 | `dxCondOk(uint8_t p, uint8_t c)` |  | dxFill, random |
| 572 | `dxFire(uint8_t pat, uint8_t st)` |  | dxCond, dxCondOk, dxHitStep, dxOn, dxPolyOf |
| 584 | `dxPyPos(uint32_t frac)` | POLY: the pattern's position in 1/1024ths of a 16th (frac: the 16th's part elapsed) -> each drum's step index since the start |  |
| 585 | `dxPyIdx(uint8_t pad, int64_t pos)` |  |  |
| 589 | `dxPyAdvance(uint32_t frac)` |  | dxCond, dxCondOk, dxHitStep, dxLenOf, dxOn, dxPyIdx, dxPyPos, dxSndPages +1 |
| 605 | `dxPlayedOf(uint8_t pad)` |  | dxPolyOn |
| 607 | `dxGr()` | The groove: the cycle's weights again (the drift moves each one by up to +-25 % x DRIFT), then a step's offset from the straight grid |  |
| 608 | `dxGrooveCycle()` |  | dxGr, random |
| 612 | `dxOffsetMs(uint8_t cs, unsigned long stepMs)` | cs: the shared clock's step (0..15) | dxGr |
| 622 | `dxPendHas(int32_t n)` |  |  |
| 623 | `dxSchedule(int32_t n, uint8_t pat, uint8_t st, uint32_t at)` |  | dxFire |
| 628 | `dxStepTick()` | the shared step block (loop()), at each new drum2Step | bmStepFactor, bpmF, dxFire, dxGr, dxGrooveCycle, dxLen, dxOffsetMs, dxPages +8 |
| 658 | `dxLoopTick()` | loop(), every mode: the draws, the samples' load state, the groove's steps, DBL's 2nd hits | audioKeyError, audioKeyLengthMs, audioKeyLoaded, audioStopKey, bpmF, dxFire, dxHit, dxPick +6 |
| 693 | `dxQueue(uint8_t pat)` |  | bigPopupShow, dxPages |
| 701 | `dxGestPick(uint8_t pat)` | GEST's DRUMS row (2026-12-17, the owner: "dans GEST > DRUM, je n'accède pas réellement au menu DRUMS"): the row shows and picks DRUMS's own patterns (no long... | dxEnsure, dxPages |
| 708 | `dxGestSetNow(uint8_t pat)` | GEST's SONG: at the transport's start, or stopped (from its step 1) | dxEnsure, dxPages |
| 714 | `dxGestQueueNow(uint8_t pat)` | (at a bar's start, before dxStepTick()) |  |
| 715 | `dxPyClearPat(uint8_t pat)` | POLY off, every drum 16 steps of 1/16 |  |
| 719 | `dxGestClear(uint8_t pat)` |  | dxEnsure, dxPyClearPat |
| 730 | `dxGestCopy(uint8_t src, uint8_t dst)` |  | dxEnsure |
| 741 | `dxGestLiveNext(int gn)` | GEST LIVE, at a bar's start (before dxStepTick(), which applies the queue at once): the next filled pattern of the grid's gn | dxPatFilled |
| 745 | `dxPatStep(int d)` |  | dxEnsure, dxQueue |
| 746 | `dxCurPat()` |  |  |
| 747 | `dxShownPat()` | (the pattern queued, else the one playing) |  |
| 748 | `dxPatFilled(uint8_t pat)` | (MASTER's DRUMS track) |  |
| 753 | `dxPatClear()` |  | dxPyClearPat, msgShow |
| 765 | `dxLenChange(bool twice)` | x2: every drum twice as long, the new half a copy of the first (unless it still holds what a /2 hid: it comes back); | bigPopupShow, dxEnsure, dxHasLock, dxLen, dxPages, dxPolyOn, seqLenPopup |
| 785 | `dxPageNext()` | B1: the next 8 steps on the keys | bigPopupShow, dxPages |
| 792 | `dxSndPagesOf(uint8_t p)` | B3: the sound's next page (METAL 5, MACHINE 2, DRUMS / SAMPLE 1) (by drum and page: MPC's B3 edits its pads' drums with them, 2026-12-18) | dxSrc |
| 796 | `dxSndLabelOf(uint8_t p, uint8_t snd)` |  | dxSrc |
| 800 | `dxParNameOf(uint8_t p, uint8_t snd, int k)` |  | dxSrc |
| 810 | `dxRyPage()` | (POLY: the page RYTHME first, then the sound's: dxSnd 0 is RYTHME, dxSndReal() the sound's page) | dxPolyOn |
| 811 | `dxSndReal()` |  | dxPolyOn |
| 812 | `dxSndPages()` |  | dxPolyOn, dxSndPagesOf |
| 813 | `dxSndLabel()` |  | dxRyPage, dxSndLabelOf, dxSndReal |
| 814 | `dxSndNext()` |  | dxSndLabel, dxSndPages, potPopupShow |
| 815 | `dxParName(int k)` |  | dxParNameOf, dxRyPage, dxSndReal |
| 816 | `dxBankFlip()` |  | bigPopupShow, dxPages, dxSndPages |
| 822 | `dxAltPopup(uint8_t a, const char* what)` |  | bigPopupShow |
| 823 | `dxFirstHeld()` |  |  |
| 826 | `dxSetModel(uint8_t pad, int m)` | A drum's model changed (K4 on the first page): its sound from the new family's factory values (a METAL / MACHINE drum moved within its family keeps its setti... | acModelPatch, bigPopupShow, dxPick, dxSendPad, dxSmpAssign, dxSmpCount, dxSndPages, dxSrcOf +3 |
| 869 | `dxLabels()` |  | dxParName, fxParamName |
| 876 | `dxEnter(uint8_t prev)` |  | dxEnsure, dxPages, dxSndPages |
| 877 | `dxExit(uint8_t next)` |  |  |
| 881 | `dxResetKit()` | F4 held 1 s: "KIT D'USINE ?" (the owner, 2026-12-10: "explorer pleins de choses [...] ne pas réussir à revenir aux drums originales"); | bigPopupShow, dxFactoryPad, dxSendPad, dxSmpAssign |
| 891 | `dxUsesFill()` |  | dxCond, dxLen, dxOn |
| 896 | `dxResetPoll()` | from dxTick (loop()) | bigPopupShow, dxUsesFill, millis |
| 908 | `dxButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank | dxBankFlip, dxResetKit, msgShow |
| 920 | `dxModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the steps' page (hidden at 8 steps), the drums' 2nd function (the alterations), the sound's page (a SAMPLE drum: a new sound; | bigPopupShow, dxPageNext, dxPages, dxPick, dxRecHit, dxSmpBack, dxSndLabel, dxSndNext +4 |
| 948 | `dxKey(uint8_t row, uint8_t col, bool pressed)` |  | bigPopupShow, dxAlt, dxAltPopup, dxEnsure, dxFirstHeld, dxHitAlt, dxLen, dxPadName +7 |
| 1006 | `dxRecHit(uint8_t pad)` | REC: a drum struck by hand written on its nearest step, with its armed alteration (dxKey(); | bpmF, dxLen, dxLenOf, dxPolyOn, dxPyIdx, dxPyPos, grvClamp, max +1 |
| 1021 | `dxFmtOf(uint8_t p, uint8_t dxSnd, int k, char* o, size_t n, float...)` | The picked drum's value k on its sound page, as shown, and its place in its range. | acFmtP, dxModelName, dxSmpLenMs, dxSrc, mcFmtP, mtFmtP, potEnum |
| 1042 | `dxRyFmt(int k, char* o, size_t n, float* norm)` | POLY's page RYTHME: the picked drum's value k as shown | dxLenOf, dxOn, potEnum |
| 1051 | `dxFmt(int k, char* o, size_t n, float* norm)` |  | dxFmtOf, dxRyFmt, dxRyPage, dxSndReal |
| 1052 | `dxLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` |  | dxLkVal |
| 1058 | `dxCondFmt(uint8_t c, char* o, size_t n, float* norm)` |  | potEnum |
| 1059 | `dxGrFmt(int k, char* o, size_t n, float* norm)` |  | potEnum |
| 1063 | `dxPotLive(int i, char* out, size_t n, float* norm)` |  | dxCond, dxCondFmt, dxFirstHeld, dxFmt, dxGrFmt, dxLkFmt |
| 1075 | `dxSndEdit(uint8_t p, uint8_t dxSnd, int k, float d, float& acc)` | Drum p's value k on its sound page snd moved by d (a knob's rawDelta; | acEditP, dxSendPad, dxSetModel, dxSrc, grvClamp, mcEditP, mtEditP |
| 1104 | `dxPyFill(uint8_t pad, int target)` | REMPLISSAGE: the drum's hits brought to `target` one at a time, the steps set by hand left where they are. | abs, dxLenOf, grvClamp, min |
| 1140 | `dxRyEdit(int k, int m)` |  | dxLenOf, dxOn, dxPages, dxPyFill, dxPyIdx, dxPyPos, dxSetAlt, grvClamp |
| 1157 | `dxPolyToggle()` | The BEAT panel's line POLY: the current pattern switched. | dxEnsure, dxPages, dxPyIdx, dxPyPos, min |
| 1171 | `dxPots()` |  | applyFxPots, dxCond, dxCondFmt, dxEnsure, dxFirstHeld, dxFmt, dxGrFmt, dxGrooveCycle +13 |
| 1236 | `dxJoySet(float jx, float jy)` | The joystick alone (the owner, 2026-12-09: "comme pour l'ancien mode DRUMS, un trigger qui répète le drums, en fréquence et en pitch"; |  |
| 1242 | `dxJoyBurst()` |  | bpmF, dxHit, millis |
| 1250 | `dxTick()` |  | dxJoyBurst, dxJoySet, dxPatStep, dxResetPoll, fm1ClearAskOpen, joyUnderHold, seqLenJoy |
| 1274 | `dxGridRows()` |  | dxPages |
| 1277 | `dxDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, dxAlt, dxCond, dxCondFmt, dxEnsure, dxFamilyName, dxFileName +17 |
| 1385 | `dxPadUsed(uint8_t pad)` |  | dxLenOf, dxOn |
| 1390 | `dxLeds()` |  | crdToIdx, dxAlt, dxCond, dxHasLock, dxLen, dxOn, dxPadUsed, dxPlayedOf +1 |
| 1426 | `dxAfterLoad()` | After a project's load: the sounds sent, the sample drums' keys and files again | dxSendPad, dxSmpAssign |
| 1439 | `simtDrums2(int k)` | The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 the length, 4 the keys' page (1-based), 5 the sound's page, 6 t... | dxAlt, dxCond, dxEnsure, dxHasLock, dxIsMetal, dxLen, dxLkVal, dxOn +2 |
| 1481 | `dxSeq16()` | The runner's seq16: DRUMS's patterns of 8 already made go to 16 (the tests written for 16 steps) |  |
| 1483 | `simtDrums2Model(int m, int drum)` | The runner's dxmodel / dxset: the picked drum's model (one list); | dxEnsure, dxSetModel |
| 1484 | `simtDrums2Sample(const char* path)` |  | dxEnsure, dxHistPush, dxPickEnsure, dxSetModel, dxSmpSet |

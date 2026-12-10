# src/modes/drums2.inc

src/modes/drums2.inc, lines 39-1182, 100 functions.

> MODE_DRUMS2, named "DRUMS": every drum machine of GrvEP in one (2026-12-08: DRUMS and METAL merged, the owner: "un mode DRUMS2, qui viendra fusionner les 2 modes DRUMS et METAL"; 2026-12-09: "rationnaliser les modes de drums [...] renommer DRUMS2 en DRUMS, et supprimer définitivement les anciens METAL et DRUMS [...] ALEA, TRIG et MACHINE [...] intégrés leurs fonctionnalités / sons clés dans DRUMS"; their modes are gone, git 507a577 has them). 16 drums, each its MODELE from one list (K4 on the sound's first page): DRUMS's eight cooked sounds (KK1 SN1 CHH OHH ZAP SWP BLP RIS, playDrum()), METAL's seven models (SOPHIE's FM percussion, src/metal_sophie.inc, the METAL engine's pads 0..15), MACHINE's sixteen (drums synthesized from scratch, src/machine_dsp.inc, its pads 0..15) and SAMPLE: a short file of the card drawn at random (ALEA's walk,

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (43), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (21), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (12), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (10), [src/main.cpp](./src_main_cpp.md) (9), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (5), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (5), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (4), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (34), [src/hw_test.cpp](./src_hw_test_cpp.md) (31), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (14), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/auto_rec.inc](./src_auto_rec_inc.md) (1), [src/project.inc](./src_project_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 39 | `dxSrcOf(uint8_t m)` | The models, one list: DRUMS's 8, METAL's 7, MACHINE's 16, SAMPLE |  |
| 117 | `dxSrc(uint8_t pad)` |  | dxSrcOf |
| 118 | `dxIsMetal(uint8_t pad)` |  | dxSrc |
| 119 | `dxOn(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 120 | `dxAlt(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 121 | `dxSetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a)` |  |  |
| 122 | `dxCond(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 123 | `dxSetCond(uint8_t pat, uint8_t pad, uint8_t s, uint8_t c)` |  |  |
| 124 | `dxLen()` |  |  |
| 125 | `dxPages()` |  | dxLen |
| 126 | `dxFactoryModel(uint8_t pad)` | the factory kit's model of this drum | mtFactoryPatch |
| 130 | `dxModelName(uint8_t m)` |  |  |
| 136 | `dxFamilyName(uint8_t m)` |  | dxSrcOf |
| 137 | `dxFileName(uint8_t pad)` |  |  |
| 142 | `dxPadName(uint8_t pad)` | The drum's name: the factory kit's own (KICK, RIM...) while it has its factory model, else its model's (a sample: its file) | dxFactoryModel, dxFileName, dxModelName |
| 148 | `dxSendPad(uint8_t i)` |  | audioMachineSetPad, audioMetalSetPad, dxSrc |
| 153 | `dxSmpLoad(uint8_t pad)` | a SAMPLE drum's file into its key | audioLoadKey |
| 159 | `dxSmpAssign(bool load)` | The SAMPLE drums' keys: each keeps its own, the others get the free ones (8 at most); | audioStopKey, dxSmpLoad |
| 172 | `dxSmpCount(int except)` |  |  |
| 174 | `dxFactoryPad(uint8_t i)` | a drum's factory sound (its steps untouched) | dxFactoryModel, mcFactoryPatch, mtFactoryPatch |
| 181 | `dxEnsure()` |  | audioModeMem, dxFactoryPad, dxSendPad |
| 216 | `dxPickEnsure()` |  | audioModeMem |
| 222 | `dxPick(uint8_t pad, bool quiet)` |  | dxPickEnsure |
| 227 | `dxpInDir(const char* path, const char* dir)` |  |  |
| 233 | `dxpDirUses(const char* dir)` |  | dxpInDir |
| 238 | `dxpPathUsed(const char* path, uint8_t pad)` |  |  |
| 243 | `dxpDirLearn(const char* dir)` |  | random |
| 248 | `dxpDirPick()` | a learned folder (the least used by the drums, ties drawn), or one of its parents | dxpDirUses, random |
| 266 | `dxpDead(const char* path)` |  |  |
| 267 | `dxpDeadLearn(const char* path)` |  | dxpDead, random |
| 272 | `dxpEligible(const char* n, bool isDir)` |  | isAudioFile |
| 277 | `dxpOpen()` |  |  |
| 283 | `dxpRestart()` |  | dxpOpen |
| 284 | `dxpFail()` | this try found nothing: from the root again (or a learned folder), or give up | bigPopupShow, dxpDirPick, dxpOpen, dxpRestart |
| 295 | `dxHistPush(uint8_t pad, const char* path)` |  |  |
| 300 | `dxSmpSet(uint8_t pad, const char* path, bool play)` |  | dxSmpLoad |
| 305 | `dxpDone(uint8_t pad, const String& full)` |  | dxHistPush, dxSmpSet |
| 313 | `dxpTick()` |  | alAudioSeconds, dxpDead, dxpDeadLearn, dxpDirLearn, dxpDirUses, dxpDone, dxpEligible, dxpFail +4 |
| 368 | `dxSmpBack(uint8_t pad)` | the sound before | dxSmpSet |
| 376 | `dxHasLock(uint8_t pat, uint8_t pad, uint8_t step)` |  |  |
| 380 | `dxLkVal(int k, const int8_t* l)` | (the drum's: +0, x1, 85 %) |  |
| 384 | `dxStreamOn(uint8_t q)` | At most 3 sample drums streamed from the card at once (ALEA's: ~70 card reads a second, ~3 streams): a new streamed hit past it stops the oldest. | audioKeySounding, audioKeyStreamed, millis |
| 389 | `dxStreamRoom(uint8_t pad)` |  | audioKeyStreamed, audioStopKey, dxStreamOn |
| 403 | `dxSmpLenMs(int dec)` | (0: the whole sound) |  |
| 405 | `dxHit(uint8_t pad, float vel, float semi = 0.0f, float decMul =...)` | One hit: vel 0..1 (85 % = a step's own level unset), semi / decMul from the step (and the alterations, the joystick's burst). | audioKeyLoaded, audioMachineHit, audioMetalHit, audioPlayKeyEx, dxSmpLenMs, dxSrcOf, dxStreamRoom, millis +1 |
| 433 | `dxHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float de...)` | With its alteration: 50% one time in two, RND a pitch +-12 at random, DBL a 2nd hit half a step later. | bpmF, dxHit, millis, random |
| 446 | `dxHitStep(uint8_t pat, uint8_t pad, uint8_t step)` |  | dxAlt, dxHitAlt, dxLkVal |
| 452 | `dxFill()` | F4 held |  |
| 453 | `dxCondOk(uint8_t p, uint8_t c)` |  | dxFill, random |
| 476 | `dxFire(uint8_t pat, uint8_t st)` |  | dxCond, dxCondOk, dxHitStep, dxOn |
| 487 | `dxGr()` | The groove: the cycle's weights again (the drift moves each one by up to +-25 % x DRIFT), then a step's offset from the straight grid |  |
| 488 | `dxGrooveCycle()` |  | dxGr, random |
| 492 | `dxOffsetMs(uint8_t cs, unsigned long stepMs)` | cs: the shared clock's step (0..15) | dxGr |
| 502 | `dxPendHas(int32_t n)` |  |  |
| 503 | `dxSchedule(int32_t n, uint8_t pat, uint8_t st, uint32_t at)` |  | dxFire |
| 508 | `dxStepTick()` | the shared step block (loop()), at each new drum2Step | bpmF, dxFire, dxGr, dxGrooveCycle, dxLen, dxOffsetMs, dxPages, dxPendHas +2 |
| 531 | `dxLoopTick()` | loop(), every mode: the draws, the samples' load state, the groove's steps, DBL's 2nd hits | audioKeyError, audioKeyLengthMs, audioKeyLoaded, audioStopKey, dxFire, dxHit, dxPick, dxpTick +1 |
| 560 | `dxQueue(uint8_t pat)` |  | bigPopupShow, dxPages |
| 566 | `dxPatStep(int d)` |  | dxEnsure, dxQueue |
| 567 | `dxCurPat()` |  |  |
| 568 | `dxShownPat()` | (the pattern queued, else the one playing) |  |
| 569 | `dxPatFilled(uint8_t pat)` | (MASTER's DRUMS track) |  |
| 574 | `dxPatClear()` |  | msgShow |
| 585 | `dxLenChange(bool twice)` | x2: every drum twice as long, the new half a copy of the first (unless it still holds what a /2 hid: it comes back); | bigPopupShow, dxEnsure, dxHasLock, dxLen, dxPages, seqLenPopup |
| 604 | `dxPageNext()` | B1: the next 8 steps on the keys | bigPopupShow, dxPages |
| 610 | `dxSndPages()` | B3: the sound's next page (METAL 5, MACHINE 2, DRUMS / SAMPLE 1) | dxSrc |
| 614 | `dxSndLabel()` |  | dxSrc |
| 618 | `dxSndNext()` |  | dxSndLabel, dxSndPages, potPopupShow |
| 619 | `dxParName(int k)` |  | dxSrc |
| 627 | `dxBankFlip()` |  | bigPopupShow, dxSndPages |
| 632 | `dxAltPopup(uint8_t a, const char* what)` |  | bigPopupShow |
| 633 | `dxFirstHeld()` |  |  |
| 636 | `dxSetModel(uint8_t pad, int m)` | A drum's model changed (K4 on the first page): its sound from the new family's factory values (a METAL / MACHINE drum moved within its family keeps its setti... | bigPopupShow, dxPick, dxSendPad, dxSmpAssign, dxSmpCount, dxSndPages, dxSrcOf, grvClamp +2 |
| 673 | `dxLabels()` |  | dxParName, fxParamName |
| 680 | `dxEnter(uint8_t prev)` |  | dxEnsure, dxPages, dxSndPages |
| 681 | `dxExit(uint8_t next)` |  |  |
| 685 | `dxResetKit()` | F4 held 1 s: "KIT D'USINE ?" (the owner, 2026-12-10: "explorer pleins de choses [...] ne pas réussir à revenir aux drums originales"); | bigPopupShow, dxFactoryPad, dxSendPad, dxSmpAssign |
| 695 | `dxUsesFill()` |  | dxCond, dxLen, dxOn |
| 700 | `dxResetPoll()` | from dxTick (loop()) | bigPopupShow, dxUsesFill, millis |
| 712 | `dxButton(uint8_t btn, bool pressed)` | the logical buttons (btnMap kB2Fx): 1 FX, 2 REC, 3 the bank | dxBankFlip, dxResetKit, msgShow |
| 724 | `dxModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3: the steps' page (hidden at 8 steps), the drums' 2nd function (the alterations), the sound's page (a SAMPLE drum: a new sound; | bigPopupShow, dxPageNext, dxPages, dxPick, dxSmpBack, dxSndLabel, dxSndNext, dxSrc +3 |
| 751 | `dxKey(uint8_t row, uint8_t col, bool pressed)` |  | bigPopupShow, bpmF, dxAlt, dxAltPopup, dxEnsure, dxFirstHeld, dxHitAlt, dxLen +6 |
| 814 | `dxFmt(int k, char* o, size_t n, float* norm)` | The picked drum's value k on its sound page, as shown, and its place in its range. | dxModelName, dxSmpLenMs, dxSrc, mcFmtP, mtFmtP, potEnum |
| 833 | `dxLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` |  | dxLkVal |
| 839 | `dxCondFmt(uint8_t c, char* o, size_t n, float* norm)` |  | potEnum |
| 840 | `dxGrFmt(int k, char* o, size_t n, float* norm)` |  | potEnum |
| 844 | `dxPotLive(int i, char* out, size_t n, float* norm)` |  | dxCond, dxCondFmt, dxFirstHeld, dxFmt, dxGrFmt, dxLkFmt |
| 855 | `dxPots()` |  | applyFxPots, dxCond, dxCondFmt, dxEnsure, dxFirstHeld, dxFmt, dxGrFmt, dxGrooveCycle +12 |
| 929 | `dxJoySet(float jx, float jy)` | The joystick alone (the owner, 2026-12-09: "comme pour l'ancien mode DRUMS, un trigger qui répète le drums, en fréquence et en pitch"; |  |
| 935 | `dxJoyBurst()` |  | bpmF, dxHit, millis |
| 943 | `dxTick()` |  | dxJoyBurst, dxJoySet, dxPatStep, dxResetPoll, fm1ClearAskOpen, joyUnderHold, seqLenJoy |
| 967 | `dxGridRows()` |  | dxPages |
| 970 | `dxDraw(char* buf, size_t bufN)` |  | colRect, drawBtnRow, dxAlt, dxCond, dxCondFmt, dxEnsure, dxFamilyName, dxFileName +15 |
| 1077 | `dxPadUsed(uint8_t pad)` |  | dxLen, dxOn |
| 1082 | `dxLeds()` |  | crdToIdx, dxAlt, dxCond, dxHasLock, dxLen, dxOn, dxPadUsed, millis |
| 1118 | `dxAfterLoad()` | After a project's load: the sounds sent, the sample drums' keys and files again | dxSendPad, dxSmpAssign |
| 1131 | `simtDrums2(int k)` | The runner's metrics: 0 the pattern (1-based), 1 the picked drum (1-based), 2 its steps on, 3 the length, 4 the keys' page (1-based), 5 the sound's page, 6 t... | dxAlt, dxCond, dxEnsure, dxHasLock, dxIsMetal, dxLen, dxLkVal, dxOn |
| 1168 | `dxSeq16()` | The runner's seq16: DRUMS's patterns of 8 already made go to 16 (the tests written for 16 steps) |  |
| 1170 | `simtDrums2Model(int m)` | The runner's dxmodel / dxset: the picked drum's model (one list); | dxEnsure, dxSetModel |
| 1171 | `simtDrums2Sample(const char* path)` |  | dxEnsure, dxHistPush, dxPickEnsure, dxSetModel, dxSmpSet |

# src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)

src/main.cpp, lines 6099-6736, 44 functions.

> « tu peux faire ce que tu veux pour le electribe dans un mode à part, tant que tu ne touches pas aux autres modes » (propositions/19-idees-electribe.md). DRUMS's 8 sounds as 8 parts, 8 patterns of 16 steps on the shared clock, and: - a pattern change waits for the end of the bar (E1), picked by B4 held + a part key = pattern 1-8 (E8); - a last step per part (E3: polymeter; the steps past it kept, silent); - the 2nd row mutes a part, B4 held + it solos (E6); - B2 held + a part key erases that part as the playhead passes (E4); B2 held + step keys loops those steps (E9); - a part key held while playing rolls (E5: P7 = 1-4 hits a step; written on the steps with REC); - motion sequence (E2): with REC on and playing, P4-P6 (pitch, decay, level) are kept per step and replayed on each hit

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (22), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (17), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (3), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (3), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/modes/metal.inc](./src_modes_metal_inc.md) (2), [src/modes/machine.inc](./src_modes_machine_inc.md) (2), [src/modes/siren.inc](./src_modes_siren_inc.md) (2), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (2), [src/main.cpp § ALEA — DRUMS with random SD samples (the owner, 2026-11-21)](./src_main_cpp_ALEA_DRUMS_with_random_SD_samples_the_owner_2026_11_21.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (30), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (15), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (12), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (7), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (6), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/modes/metal.inc](./src_modes_metal_inc.md) (4), [src/modes/machine.inc](./src_modes_machine_inc.md) (3), [src/modes/siren.inc](./src_modes_siren_inc.md) (3), [src/main.cpp § ALEA — DRUMS with random SD samples (the owner, 2026-11-21)](./src_main_cpp_ALEA_DRUMS_with_random_SD_samples_the_owner_2026_11_21.md) (2), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6099 | `stepKeptOnRelease(uint32_t pressMs, uint32_t pressMoves)` | A lit step pressed again and released: off only after a short tap untouched (2026-12-05, the owner: "quand je modifie un élément spécifique dans DRUMS ou MET... | millis |
| 6101 | `trHeldClear()` |  |  |
| 6116 | `trEnsure()` |  | smpBigAlloc |
| 6140 | `trAudible(uint8_t p)` |  |  |
| 6145 | `trSfxOn()` |  |  |
| 6150 | `trPatPagesUsed()` | Long patterns (2026-11-25): the bar the playing pattern started at (a new one starts at its step 1), the page of 16 shown on the step keys (-1: the one the p... | max |
| 6156 | `trMaxLast()` | the longest part's length | max |
| 6161 | `trGridRows()` | the screen's rows of 8: 1, 2, 4, 8 (8, 16, 32, 64 steps) | trMaxLast |
| 6165 | `trPagesNav()` | one more: to go longer | min, trPatPagesUsed, trPos |
| 6167 | `trShownPage()` |  | trPagesNav, trPos |
| 6173 | `trMapStep(uint8_t p, uint32_t sub)` | Part p's step at sub-step `sub` (the clock's steps since the start, x2 under X2, /2 under /2), through the sequence FX. | random |
| 6187 | `trPos(uint8_t p, int ahead)` | the part's step now (ahead 1: the next one) | trMapStep, trSfxOn |
| 6193 | `trSnap()` | Undo (E13): a copy of the current pattern before an edit; |  |
| 6197 | `trRecSnap()` |  | trSnap |
| 6198 | `trUndo()` |  | bigPopupShow |
| 6205 | `trSfxKey(uint8_t i)` | B2 held + a 2nd-row key: a sequence FX on / off (one per group: direction, speed, odd / even). | bigPopupShow |
| 6221 | `trHit(uint8_t p, int step, float velMul, int semi = 0)` | One hit: the step's motion values where it has some, the part's own values elsewhere. | millis, playDrum |
| 6239 | `trHitAlt(uint8_t p, int step, uint8_t alt, unsigned long stepMs)` |  | millis, random, trHit |
| 6247 | `trQueue(uint8_t pat)` |  | bigPopupShow |
| 6253 | `trPatClear()` |  | msgShow, trSnap |
| 6264 | `trCurPat()` |  |  |
| 6266 | `trPageNext()` | B2 held + JX right: the next page (SUIVI -> 1 -> 2 ... | bigPopupShow, trPagesNav |
| 6277 | `seqLenPopup(const char* mode, int len, bool twice, bool back)` |  | bigPopupShow |
| 6282 | `seqLenLimit(const char* mode, bool twice)` |  | bigPopupShow |
| 6286 | `dr2Played()` |  |  |
| 6287 | `ss2LenChange(bool twice)` | SAMPS: x2 / /2 (8 <-> 16), as the others | seqLenLimit, seqLenPopup |
| 6297 | `dr2LenChange(bool twice)` | DRUM2: x2 / /2 (8 <-> 16), as the others | seqLenLimit, seqLenPopup |
| 6312 | `seqCurLen()` |  | alPatLen, mcLen, mtLen, srLen, tgLen |
| 6324 | `seqLenChange(bool twice)` |  | alLenChange, dr2LenChange, mcLenChange, mtLenChange, srLenChange, ss2LenChange, tgLenChange |
| 6336 | `seqLenJoy()` |  | joyUnderHold, seqCurLen, seqLenChange |
| 6345 | `trLenChange(bool twice)` | x2: every part twice as long, its new half a copy of the first (unless it still holds what a /2 hid: it comes back); | bigPopupShow, max, trPagesNav, trSnap |
| 6376 | `trLoopRange(uint8_t& lo, uint8_t& hi)` | B2 held + step keys: the steps held (the lowest / highest), or false. | max, min, trShownPage |
| 6386 | `trPlaySub(uint32_t sub, unsigned long subMs)` | One sub-step (a clock step, or X2's half-step): each part's step through the sequence FX, the hits, the live erase, the roll. | millis, trAudible, trHit, trHitAlt, trMapStep, trRecSnap |
| 6407 | `trStepTick(unsigned long stepMs)` | The shared clock's step (called after drum2Step moved on): the bar's end, the loop, then the sub-steps (sequence FX speed). | millis, trLoopRange, trPlaySub |
| 6426 | `trLoopTick()` | Each loop() pass: the rolls' hits between the steps; | anyFxActive, millis, trAudible, trHit, trPlaySub, trPos |
| 6467 | `trXyTarget()` |  |  |
| 6472 | `trXyNorm(uint8_t fx, uint8_t p, float v)` |  |  |
| 6479 | `trXyDenorm(uint8_t fx, uint8_t p, float n)` |  |  |
| 6485 | `trXyRestore()` | Back to the values the XY found (those a pot changed meanwhile are kept). | applyFxEffect |
| 6495 | `trXyTick()` |  | applyFxEffect, fmtFloat, fxCellName, fxEnumName, potPopupShow, trXyDenorm, trXyNorm, trXyRestore +1 |
| 6530 | `trXyClick()` | The joystick click in TRIBE: HOLD on (the values stay) / off (back). | bigPopupShow, trXyRestore, trXyTarget |
| 6549 | `drumJoyTick()` |  | bpmF, millis, playDrum, trEnsure, trHit |
| 6576 | `q2(const char* k)` | The screen's lower part (y 90-127): what the keys do now, from what is held (the owner, 2026-11-24: "le texte d'explication n'est pas clair, affiche en temps... |  |
| 6577 | `trDrawHelp(uint8_t sp)` |  | colRect, fxCellName, hwv2Page, q2, stepKeptOnRelease, trShownPage, trXyTarget |

# src/modes/drums2.inc § DRUMS: the sequencer

src/modes/drums2.inc, lines 556-876, 42 functions.

Calls into: [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (40), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (13), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (11), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (5), [src/modes/drums2.inc § DRUMS: the SAMPLE drums' random draw (ALEA's walk, 2026-11-21)](./src_modes_drums2_inc_DRUMS_the_SAMPLE_drums_random_draw_ALEA_s_walk_2026_11_21.md) (4), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (4), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (4), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (2), [src/main.cpp](./src_main_cpp.md) (2), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (2), [src/beat_menu.inc](./src_beat_menu_inc.md) (1), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1)

Called from: [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (43), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (32), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/modes/gene.inc](./src_modes_gene_inc.md) (4), [src/modes/gest_song.inc](./src_modes_gest_song_inc.md) (3), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (3), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (3), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/main.cpp § GLOBAL / LOCAL VOLUME](./src_main_cpp_GLOBAL_LOCAL_VOLUME.md) (2), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 556 | `dxFill()` | F4 held |  |
| 557 | `dxCondOk(uint8_t p, uint8_t c)` |  | dxFill, random |
| 580 | `dxFire(uint8_t pat, uint8_t st)` |  | dxCond, dxCondOk, dxHitStep, dxOn, dxPolyOf |
| 592 | `dxPyPos(uint32_t frac)` | POLY: the pattern's position in 1/1024ths of a 16th (frac: the 16th's part elapsed) -> each drum's step index since the start |  |
| 593 | `dxPyIdx(uint8_t pad, int64_t pos)` |  |  |
| 597 | `dxPyAdvance(uint32_t frac)` |  | dxCond, dxCondOk, dxHitStep, dxLenOf, dxOn, dxPyIdx, dxPyPos, dxSndPages +1 |
| 613 | `dxPlayedOf(uint8_t pad)` |  | dxPolyOn |
| 615 | `dxGr()` | The groove: the cycle's weights again (the drift moves each one by up to +-25 % x DRIFT), then a step's offset from the straight grid |  |
| 616 | `dxGrooveCycle()` |  | dxGr, random |
| 620 | `dxOffsetMs(uint8_t cs, unsigned long stepMs)` | cs: the shared clock's step (0..15) | dxGr |
| 630 | `dxPendHas(int32_t n)` |  |  |
| 631 | `dxSchedule(int32_t n, uint8_t pat, uint8_t st, uint32_t at)` |  | dxFire |
| 636 | `dxStepTick()` | the shared step block (loop()), at each new drum2Step | bmStepFactor, bpmF, dxFire, dxGr, dxGrooveCycle, dxLen, dxOffsetMs, dxPages +8 |
| 666 | `dxLoopTick()` | loop(), every mode: the draws, the samples' load state, the groove's steps, DBL's 2nd hits | audioKeyError, audioKeyLengthMs, audioKeyLoaded, audioStopKey, bpmF, dxFire, dxHit, dxPick +6 |
| 701 | `dxQueue(uint8_t pat)` |  | bigPopupShow, dxPages |
| 709 | `dxGestPick(uint8_t pat)` | GEST's DRUMS row (2026-12-17, the owner: "dans GEST > DRUM, je n'accède pas réellement au menu DRUMS"): the row shows and picks DRUMS's own patterns (no long... | dxEnsure, dxPages |
| 716 | `dxGestSetNow(uint8_t pat)` | GEST's SONG: at the transport's start, or stopped (from its step 1) | dxEnsure, dxPages |
| 722 | `dxGestQueueNow(uint8_t pat)` | (at a bar's start, before dxStepTick()) |  |
| 723 | `dxPyClearPat(uint8_t pat)` | POLY off, every drum 16 steps of 1/16 |  |
| 727 | `dxGestClear(uint8_t pat)` |  | dxEnsure, dxPyClearPat |
| 738 | `dxGestCopy(uint8_t src, uint8_t dst)` |  | dxEnsure |
| 749 | `dxGestLiveNext(int gn)` | GEST LIVE, at a bar's start (before dxStepTick(), which applies the queue at once): the next filled pattern of the grid's gn | dxPatFilled |
| 753 | `dxPatStep(int d)` |  | dxEnsure, dxQueue |
| 754 | `dxCurPat()` |  |  |
| 755 | `dxShownPat()` | (the pattern queued, else the one playing) |  |
| 756 | `dxPatFilled(uint8_t pat)` | (MASTER's DRUMS track) |  |
| 761 | `dxPatClear()` |  | dxPyClearPat, msgShow |
| 773 | `dxLenChange(bool twice)` | x2: every drum twice as long, the new half a copy of the first (unless it still holds what a /2 hid: it comes back); | bigPopupShow, dxEnsure, dxHasLock, dxLen, dxPages, dxPolyOn, seqLenPopup |
| 793 | `dxPageNext()` | B1: the next 8 steps on the keys | bigPopupShow, dxPages |
| 800 | `dxSndPagesOf(uint8_t p)` | B3: the sound's next page (METAL 5, MACHINE 2, DRUMS / SAMPLE 1) (by drum and page: MPC's B3 edits its pads' drums with them, 2026-12-18) | dxSrc |
| 804 | `dxSndLabelOf(uint8_t p, uint8_t snd)` |  | dxSrc |
| 808 | `dxParNameOf(uint8_t p, uint8_t snd, int k)` |  | dxSrc |
| 818 | `dxRyPage()` | (POLY: the page RYTHME first, then the sound's: dxSnd 0 is RYTHME, dxSndReal() the sound's page) | dxPolyOn |
| 819 | `dxSndReal()` |  | dxPolyOn |
| 820 | `dxSndPages()` |  | dxPolyOn, dxSndPagesOf |
| 821 | `dxSndLabel()` |  | dxRyPage, dxSndLabelOf, dxSndReal |
| 822 | `dxSndNext()` |  | dxSndLabel, dxSndPages, potPopupShow |
| 823 | `dxParName(int k)` |  | dxParNameOf, dxRyPage, dxSndReal |
| 824 | `dxBankFlip()` |  | bigPopupShow, dxPages, dxSndPages |
| 830 | `dxAltPopup(uint8_t a, const char* what)` |  | bigPopupShow |
| 831 | `dxFirstHeld()` |  |  |
| 834 | `dxSetModel(uint8_t pad, int m)` | A drum's model changed (K4 on the first page): its sound from the new family's factory values (a METAL / MACHINE drum moved within its family keeps its setti... | acModelPatch, bigPopupShow, dxPick, dxSendPad, dxSmpAssign, dxSmpCount, dxSndPages, dxSrcOf +3 |

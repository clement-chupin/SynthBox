# src/modes/drums2.inc § DRUMS: the sequencer

src/modes/drums2.inc, lines 557-913, 43 functions.

Calls into: [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (45), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (15), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (13), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (11), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (5), [src/modes/drums2.inc § DRUMS: the SAMPLE drums' random draw (ALEA's walk, 2026-11-21)](./src_modes_drums2_inc_DRUMS_the_SAMPLE_drums_random_draw_ALEA_s_walk_2026_11_21.md) (4), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (4), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (4), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (2), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (2), [src/main.cpp](./src_main_cpp.md) (2), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (2)

Called from: [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (43), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (31), [src/modes/jam.inc](./src_modes_jam_inc.md) (12), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (6), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (5), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/modes/gene.inc](./src_modes_gene_inc.md) (3), [src/modes/gest_song.inc](./src_modes_gest_song_inc.md) (3), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (3), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (3), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (2), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 557 | `dxFill()` | F4 held |  |
| 558 | `dxCondOk(uint8_t p, uint8_t c)` |  | dxFill, random |
| 581 | `dxFire(uint8_t pat, uint8_t st)` |  | dxCond, dxCondOk, dxHitStep, dxOn, dxPolyOf |
| 593 | `dxPyPos(uint32_t frac)` | POLY: the pattern's position in 1/1024ths of a 16th (frac: the 16th's part elapsed) -> each drum's step index since the start |  |
| 594 | `dxPyIdx(uint8_t pad, int64_t pos)` |  |  |
| 598 | `dxPyAdvance(uint32_t frac)` |  | dxCond, dxCondOk, dxHitStep, dxLenOf, dxOn, dxPyIdx, dxPyPos, dxSndPages +1 |
| 614 | `dxPlayedOf(uint8_t pad)` |  | dxPolyOn |
| 616 | `dxGr()` | The groove: the cycle's weights again (the drift moves each one by up to +-25 % x DRIFT), then a step's offset from the straight grid |  |
| 617 | `dxGrooveCycle()` |  | dxGr, random |
| 621 | `dxOffsetMs(uint8_t cs, unsigned long stepMs)` | cs: the shared clock's step (0..15) | dxGr |
| 631 | `dxPendHas(int32_t n)` |  |  |
| 632 | `dxSchedule(int32_t n, uint8_t pat, uint8_t st, uint32_t at)` |  | dxFire |
| 638 | `dxFrz(uint32_t& h)` | The cache (src/freeze_ui.inc): the pattern and its kit into the signature; | dxCond, dxLenOf, dxOn, dxPolyOn, frzHash, frzLcm, psGated |
| 668 | `dxStepTick()` | the shared step block (loop()), at each new drum2Step | bmStepFactor, bpmF, dxFire, dxGr, dxGrooveCycle, dxLen, dxOffsetMs, dxPages +8 |
| 698 | `dxLoopTick()` | loop(), every mode: the draws, the samples' load state, the groove's steps, DBL's 2nd hits | audioKeyError, audioKeyLengthMs, audioKeyLoaded, audioStopKey, bpmF, dxFire, dxHit, dxPick +6 |
| 733 | `dxQueue(uint8_t pat)` |  | bigPopupShow, dxPages |
| 741 | `dxGestPick(uint8_t pat)` | GEST's DRUMS row (2026-12-17, the owner: "dans GEST > DRUM, je n'accède pas réellement au menu DRUMS"): the row shows and picks DRUMS's own patterns (no long... | dxEnsure, dxPages |
| 748 | `dxGestSetNow(uint8_t pat)` | GEST's SONG: at the transport's start, or stopped (from its step 1) | dxEnsure, dxPages |
| 754 | `dxGestQueueNow(uint8_t pat)` | (at a bar's start, before dxStepTick()) |  |
| 755 | `dxPyClearPat(uint8_t pat)` | POLY off, every drum 16 steps of 1/16 |  |
| 761 | `dxPatEmpty(uint8_t pat)` | A pattern emptied by the user: its steps and their settings only; | dxEnsure, dxPyClearPat |
| 779 | `dxGestCopy(uint8_t src, uint8_t dst)` |  | dxEnsure |
| 790 | `dxGestLiveNext(int gn)` | GEST LIVE, at a bar's start (before dxStepTick(), which applies the queue at once): the next filled pattern of the grid's gn | dxPatFilled |
| 794 | `dxPatStep(int d)` |  | dxEnsure, dxQueue |
| 795 | `dxCurPat()` |  |  |
| 796 | `dxShownPat()` | (the pattern queued, else the one playing) |  |
| 797 | `dxPatFilled(uint8_t pat)` | (MASTER's DRUMS track) |  |
| 802 | `dxPatClear()` |  | dxPatEmpty, msgShow |
| 810 | `dxLenChange(bool twice)` | x2: every drum twice as long, the new half a copy of the first (unless it still holds what a /2 hid: it comes back); | bigPopupShow, dxEnsure, dxHasLock, dxLen, dxPages, dxPolyOn, seqLenPopup |
| 830 | `dxPageNext()` | B1: the next 8 steps on the keys | bigPopupShow, dxPages |
| 837 | `dxSndPagesOf(uint8_t p)` | B3: the sound's next page (METAL 5, MACHINE 2, DRUMS / SAMPLE 1) (by drum and page: MPC's B3 edits its pads' drums with them, 2026-12-18) | dxSrc |
| 841 | `dxSndLabelOf(uint8_t p, uint8_t snd)` |  | dxSrc |
| 845 | `dxParNameOf(uint8_t p, uint8_t snd, int k)` |  | dxSrc |
| 855 | `dxRyPage()` | (POLY: the page RYTHME first, then the sound's: dxSnd 0 is RYTHME, dxSndReal() the sound's page) | dxPolyOn |
| 856 | `dxSndReal()` |  | dxPolyOn |
| 857 | `dxSndPages()` |  | dxPolyOn, dxSndPagesOf |
| 858 | `dxSndLabel()` |  | dxRyPage, dxSndLabelOf, dxSndReal |
| 859 | `dxSndNext()` |  | dxSndLabel, dxSndPages, potPopupShow |
| 860 | `dxParName(int k)` |  | dxParNameOf, dxRyPage, dxSndReal |
| 861 | `dxBankFlip()` |  | bigPopupShow, dxPages, dxSndPages |
| 867 | `dxAltPopup(uint8_t a, const char* what)` |  | bigPopupShow |
| 868 | `dxFirstHeld()` |  |  |
| 871 | `dxSetModel(uint8_t pad, int m)` | A drum's model changed (K4 on the first page): its sound from the new family's factory values (a METAL / MACHINE drum moved within its family keeps its setti... | acModelPatch, bigPopupShow, dxPick, dxSendPad, dxSmpAssign, dxSmpCount, dxSndPages, dxSrcOf +3 |

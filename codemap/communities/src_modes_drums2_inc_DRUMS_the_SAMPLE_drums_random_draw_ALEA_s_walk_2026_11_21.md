# src/modes/drums2.inc § DRUMS: the SAMPLE drums' random draw (ALEA's walk, 2026-11-21)

src/modes/drums2.inc, lines 306-465, 18 functions.

> A random pick walks the card from its root (a random entry per folder, folders and short audio files alike) a few entries per loop() pass: never a long stall, never a listing of the whole card. "Short": under DX_SMP_MAX_SEC from the file's header (alAudioSeconds()), checked again once loaded. One try in two starts from a folder a short sound came from (or a parent of it); a folder without any is not entered again; a sound already on a drum or in its history is drawn again.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (14), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (1), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (1)

Called from: [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (5), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 306 | `dxPickEnsure()` |  | audioModeMem |
| 312 | `dxPick(uint8_t pad, bool quiet)` |  | dxPickEnsure |
| 317 | `dxpInDir(const char* path, const char* dir)` |  |  |
| 323 | `dxpDirUses(const char* dir)` |  | dxpInDir |
| 328 | `dxpPathUsed(const char* path, uint8_t pad)` |  |  |
| 333 | `dxpDirLearn(const char* dir)` |  | random |
| 338 | `dxpDirPick()` | a learned folder (the least used by the drums, ties drawn), or one of its parents | dxpDirUses, random |
| 356 | `dxpDead(const char* path)` |  |  |
| 357 | `dxpDeadLearn(const char* path)` |  | dxpDead, random |
| 362 | `dxpEligible(const char* n, bool isDir)` |  | isAudioFile |
| 367 | `dxpOpen()` |  |  |
| 373 | `dxpRestart()` |  | dxpOpen |
| 374 | `dxpFail()` | this try found nothing: from the root again (or a learned folder), or give up | bigPopupShow, dxpDirPick, dxpOpen, dxpRestart |
| 385 | `dxHistPush(uint8_t pad, const char* path)` |  |  |
| 390 | `dxSmpSet(uint8_t pad, const char* path, bool play)` |  | dxSmpLoad |
| 395 | `dxpDone(uint8_t pad, const String& full)` |  | dxHistPush, dxSmpSet |
| 403 | `dxpTick()` |  | alAudioSeconds, dxpDead, dxpDeadLearn, dxpDirLearn, dxpDirUses, dxpDone, dxpEligible, dxpFail +4 |
| 458 | `dxSmpBack(uint8_t pad)` | the sound before | dxSmpSet |

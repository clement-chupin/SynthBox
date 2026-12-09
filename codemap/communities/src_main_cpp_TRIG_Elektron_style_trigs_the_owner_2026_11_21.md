# src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)

src/main.cpp, lines 6749-7355, 34 functions.

> « intéresse-toi aux firmwares custom créés pour le Digitone 2 [...] si la contribution est normale, fais-la dans un mode dédié » (propositions/20-idees-digitone.md). DRUMS's 8 sounds as 8 parts (as TRIBE), with what the Elektron sequencers and the Digitone II custom firmwares (Overtone: AGPL, a design reference only, no code taken) bring: - parameter locks: a step key held + P4-P6 = that step's own pitch / decay / level (the Elektron gesture), P7 its trig condition; a lit step pressed and released without a turn goes off; - trig conditions: probability, A:B (the pattern's loops since play), FILL / !FILL (B2 held), PRE / !PRE (the part's last conditional trig played or not), 1ST / !1ST; - GROOVE (Overtone's): a weight per step over a cycle (24 = straight), presets on P2, DRIFT on P7 moving the weights at

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (21), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (11), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (9), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (5), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (3), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (39), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (10), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (8), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (8), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (8), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (5), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (2), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6749 | `tgEnsure()` |  | smpBigAlloc |
| 6765 | `tgCurPat()` |  |  |
| 6766 | `tgLen()` |  |  |
| 6767 | `tgPlayed()` | the step playing (the shared clock's, in the pattern) | tgLen |
| 6768 | `tgLenChange(bool twice)` | x2 / /2 (8 <-> 16): the 2nd half a copy, or what a /2 hid | seqLenLimit, seqLenPopup, tgEnsure, tgLen |
| 6786 | `tgPatClear()` |  | msgShow |
| 6794 | `tgQueue(uint8_t pat)` |  | bigPopupShow |
| 6800 | `tgFill()` |  |  |
| 6801 | `tgCondOk(uint8_t p, uint8_t c)` |  | random, tgFill |
| 6824 | `tgLockOr(const TgPat& P, uint8_t l, uint8_t p, int8_t s, int8_t dflt)` |  |  |
| 6827 | `tgHit(uint8_t p, int8_t step, float velMul)` |  | millis, playDrum, tgLockOr |
| 6842 | `tgGrooveCycle()` | The groove: the cycle's weights again (the drift moves each one by up to +-25 % x DRIFT), then a step's offset from the straight grid, ms. | random |
| 6847 | `tgOffsetMs(uint8_t s, unsigned long stepMs)` |  |  |
| 6857 | `tgFire(uint8_t cs)` | cs: the shared clock's step (the groove's cycle), its step in the pattern below | tgCondOk, tgGrooveCycle, tgHit, tgLen |
| 6871 | `tgSchedule(uint8_t s, unsigned long at)` | Two slots: a step scheduled late (+ offset) is still waiting when the next one is scheduled. | tgFire |
| 6876 | `tgKnown(uint8_t s)` |  |  |
| 6882 | `tgStepTick(unsigned long stepMs)` | The shared clock's step (drum2Step just moved on): this step plays now unless it was scheduled at the last one; | millis, tgFire, tgKnown, tgOffsetMs, tgSchedule |
| 6890 | `tgLoopTick()` |  | millis, tgFire |
| 6913 | `isImgFile(const char* name)` | Plain photos browsable alongside .bvid in MODE_VID / DRUM2-anim — auto-converted on first use by loadOrConvertBvid(). |  |
| 6923 | `isGifFile(const char* name)` | Animated GIF — auto-converted like isImgFile() above, but on the simulator/Android target only (see imgDecodeGifFrames(): no on-device decoder on ESP32 yet, ... |  |
| 6927 | `isVidOrImgFile(const char* name)` |  | isGifFile, isImgFile, isVidFile |
| 6931 | `isMediaFile(const char* name)` | MEDIA mode's own browser filter — everything MODE_VID can open (.bvid/.png/.jpg/.jpeg plus .wav/.mp3). | isAudioFile, isVidOrImgFile |
| 6938 | `bvidEncodeFromGray(const uint8_t* gray, int srcW, int srcH, uint8_t* outFram...)` | Floyd-Steinberg-dithers `gray` (srcW x srcH, 1 byte/pixel) into a centered, letterboxed 128x128 1bpp frame (MSB-first per byte, row-major) — a C++ port of to... | free, ps_malloc |
| 6992 | `loadOrConvertBvid(const String& path, uint8_t* outFrame2048)` | Cache-or-convert entry point for a still image path: `path` may be a native .bvid (read directly) or a .jpg/.jpeg/.png (decoded via imgDecodeGray() + encoded... | bvidEncodeFromGray, free, isGifFile, isImgFile, isVidFile, ps_malloc, write |
| 7098 | `convertGifAnimToBvid(const String& path)` | Convert an animated GIF to a proper multi-frame .bvid, cached alongside the source as `<path>.anim.bvid` (+ `.anim.bvid.meta` for the same srcSize-based stal... | bvidEncodeFromGray, free, ps_malloc, write |
| 7173 | `draniLoadFolder(const String& folderPath)` |  | isVidOrImgFile, loadOrConvertBvid |
| 7210 | `simtRecLine(bool on)` |  |  |
| 7211 | `irBrowserMode(int m)` |  |  |
| 7213 | `sdListDir(const String &path, bool(*filter)(const char*) = nullptr)` |  | irBrowserMode |
| 7264 | `usbMscBeginEnter()` | NON-blocking: this used to sit in a delay() loop (and be retried from loop()), which froze the UI — B1 was never read — whenever something stayed busy. | audioDJForceQuiesce, audioDJPlayPause, audioSSForceQuiesce, audioStopAllSamples, millis |
| 7273 | `usbMscPoll()` |  | audioDJCloseFiles, audioDJJobBusy, audioIsStreamingDone, audioSSCloseFiles, audioSSJobBusy, begin, grvSdBegin, millis |
| 7311 | `usbMscExit()` | Hides the card from the USB host again, then forces a fresh SD remount so the app's own FatFs view picks up whatever the PC changed (new/deleted/renamed file... | delay, grvSdBegin, sdListDir |
| 7326 | `buildSdFilePath()` |  |  |
| 7336 | `stoneRebuildAudioIdx()` | Rebuild the STONE P2 cycle list: indices into sdFiles[] that are (non-".." ) audio files. |  |

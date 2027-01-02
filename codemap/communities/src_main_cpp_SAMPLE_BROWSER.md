# src/main.cpp § SAMPLE BROWSER

src/main.cpp, lines 5746-6356, 32 functions.

Calls into: [engine/core/heap.cpp](./engine_core_heap_cpp.md) (11), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (10), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (9), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (6), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (4), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (3), [src/modes/siren.inc](./src_modes_siren_inc.md) (2), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (2), [src/modes/micro.inc](./src_modes_micro_inc.md) (2), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (51), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (10), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (9), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (9), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (5), [src/modes/photo.inc](./src_modes_photo_inc.md) (5), [src/beat_menu.inc](./src_beat_menu_inc.md) (3), [src/modes/siren.inc](./src_modes_siren_inc.md) (3), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/modes/drums2.inc § DRUMS: the SAMPLE drums' random draw (ALEA's walk, 2026-11-21)](./src_modes_drums2_inc_DRUMS_the_SAMPLE_drums_random_draw_ALEA_s_walk_2026_11_21.md) (2), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5746 | `grvSdBegin()` |  | begin |
| 5764 | `isAudioFile(const char* name)` |  |  |
| 5769 | `isWavFile(const char* name)` |  |  |
| 5773 | `isVidFile(const char* name)` |  |  |
| 5780 | `alLe32(const uint8_t* b)` | A WAV's / MP3's length in seconds from its header, or -1 when it cannot be read. |  |
| 5781 | `alBe32(const uint8_t* b)` |  |  |
| 5782 | `alAudioSeconds(File& f, bool mp3)` |  | alBe32, alLe32, smpBigAlloc |
| 5835 | `stepKeptOnRelease(uint32_t pressMs, uint32_t pressMoves)` | A lit step pressed again and released: off only after a short tap untouched (2026-12-05, the owner: "quand je modifie un élément spécifique dans DRUMS ou MET... | millis |
| 5836 | `seqLenPopup(const char* mode, int len, bool twice, bool back)` |  | bigPopupShow |
| 5841 | `seqLenLimit(const char* mode, bool twice)` |  | bigPopupShow |
| 5845 | `dr2Played()` |  |  |
| 5846 | `ss2LenChange(bool twice)` | SAMPS: x2 / /2 (8 <-> 16), as the others | seqLenLimit, seqLenPopup |
| 5856 | `dr2LenChange(bool twice)` | DRUM2: x2 / /2 (8 <-> 16), as the others | seqLenLimit, seqLenPopup |
| 5871 | `seqCurLen()` |  | dxLen, dxPolyOn, rkLen, slqLen, smqLen, srLen |
| 5886 | `seqLenChange(bool twice)` |  | dr2LenChange, dxLenChange, rkLenChange, slqLenChange, smqLenChange, srLenChange, ss2LenChange |
| 5901 | `seqLenJoy()` |  | joyUnderHold, seqCurLen, seqLenChange |
| 5919 | `drumJoyTick()` |  | bpmF, millis, playDrum |
| 5945 | `isImgFile(const char* name)` | Plain photos browsable alongside .bvid in MODE_VID / DRUM2-anim — auto-converted on first use by loadOrConvertBvid(). |  |
| 5955 | `isGifFile(const char* name)` | Animated GIF — auto-converted like isImgFile() above, but on the simulator/Android target only (see imgDecodeGifFrames(): no on-device decoder on ESP32 yet, ... |  |
| 5959 | `isVidOrImgFile(const char* name)` |  | isGifFile, isImgFile, isVidFile |
| 5963 | `isMediaFile(const char* name)` | MEDIA mode's own browser filter — everything MODE_VID can open (.bvid/.png/.jpg/.jpeg plus .wav/.mp3). | isAudioFile, isVidOrImgFile |
| 5970 | `bvidEncodeFromGray(const uint8_t* gray, int srcW, int srcH, uint8_t* outFram...)` | Floyd-Steinberg-dithers `gray` (srcW x srcH, 1 byte/pixel) into a centered, letterboxed 128x128 1bpp frame (MSB-first per byte, row-major) — a C++ port of to... | free, ps_malloc |
| 6024 | `loadOrConvertBvid(const String& path, uint8_t* outFrame2048)` | Cache-or-convert entry point for a still image path: `path` may be a native .bvid (read directly) or a .jpg/.jpeg/.png (decoded via imgDecodeGray() + encoded... | bvidEncodeFromGray, free, isGifFile, isImgFile, isVidFile, ps_malloc, write |
| 6130 | `convertGifAnimToBvid(const String& path)` | Convert an animated GIF to a proper multi-frame .bvid, cached alongside the source as `<path>.anim.bvid` (+ `.anim.bvid.meta` for the same srcSize-based stal... | bvidEncodeFromGray, free, ps_malloc, write |
| 6210 | `simtRecLine(bool on)` |  |  |
| 6211 | `irBrowserMode(int m)` |  |  |
| 6213 | `sdListDir(const String &path, bool(*filter)(const char*) = nullptr)` |  | irBrowserMode |
| 6264 | `usbMscBeginEnter()` | NON-blocking: this used to sit in a delay() loop (and be retried from loop()), which froze the UI — B1 was never read — whenever something stayed busy. | audioDJForceQuiesce, audioDJPlayPause, audioSSForceQuiesce, audioStopAllSamples, millis |
| 6273 | `usbMscPoll()` |  | audioDJCloseFiles, audioDJJobBusy, audioIsStreamingDone, audioSSCloseFiles, audioSSJobBusy, begin, grvSdBegin, millis |
| 6311 | `usbMscExit()` | Hides the card from the USB host again, then forces a fresh SD remount so the app's own FatFs view picks up whatever the PC changed (new/deleted/renamed file... | delay, grvSdBegin, sdListDir |
| 6327 | `buildSdFilePath()` |  |  |
| 6337 | `stoneRebuildAudioIdx()` | Rebuild the STONE P2 cycle list: indices into sdFiles[] that are (non-".." ) audio files. |  |

# src/main.cpp § SAMPLE BROWSER

src/main.cpp, lines 5604-6212, 32 functions.

Calls into: [engine/core/heap.cpp](./engine_core_heap_cpp.md) (11), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (10), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (9), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (6), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (4), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (3), [src/modes/siren.inc](./src_modes_siren_inc.md) (2), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (2), [src/modes/micro.inc](./src_modes_micro_inc.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (51), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (10), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (9), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (9), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (5), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (5), [src/modes/photo.inc](./src_modes_photo_inc.md) (5), [src/beat_menu.inc](./src_beat_menu_inc.md) (3), [src/modes/siren.inc](./src_modes_siren_inc.md) (3), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5604 | `grvSdBegin()` |  | begin |
| 5622 | `isAudioFile(const char* name)` |  |  |
| 5627 | `isWavFile(const char* name)` |  |  |
| 5631 | `isVidFile(const char* name)` |  |  |
| 5638 | `alLe32(const uint8_t* b)` | A WAV's / MP3's length in seconds from its header, or -1 when it cannot be read. |  |
| 5639 | `alBe32(const uint8_t* b)` |  |  |
| 5640 | `alAudioSeconds(File& f, bool mp3)` |  | alBe32, alLe32, smpBigAlloc |
| 5693 | `stepKeptOnRelease(uint32_t pressMs, uint32_t pressMoves)` | A lit step pressed again and released: off only after a short tap untouched (2026-12-05, the owner: "quand je modifie un élément spécifique dans DRUMS ou MET... | millis |
| 5694 | `seqLenPopup(const char* mode, int len, bool twice, bool back)` |  | bigPopupShow |
| 5699 | `seqLenLimit(const char* mode, bool twice)` |  | bigPopupShow |
| 5703 | `dr2Played()` |  |  |
| 5704 | `ss2LenChange(bool twice)` | SAMPS: x2 / /2 (8 <-> 16), as the others | seqLenLimit, seqLenPopup |
| 5714 | `dr2LenChange(bool twice)` | DRUM2: x2 / /2 (8 <-> 16), as the others | seqLenLimit, seqLenPopup |
| 5729 | `seqCurLen()` |  | dxLen, dxPolyOn, rkLen, slqLen, smqLen, srLen |
| 5743 | `seqLenChange(bool twice)` |  | dr2LenChange, dxLenChange, rkLenChange, slqLenChange, smqLenChange, srLenChange, ss2LenChange |
| 5757 | `seqLenJoy()` |  | joyUnderHold, seqCurLen, seqLenChange |
| 5775 | `drumJoyTick()` |  | bpmF, millis, playDrum |
| 5801 | `isImgFile(const char* name)` | Plain photos browsable alongside .bvid in MODE_VID / DRUM2-anim — auto-converted on first use by loadOrConvertBvid(). |  |
| 5811 | `isGifFile(const char* name)` | Animated GIF — auto-converted like isImgFile() above, but on the simulator/Android target only (see imgDecodeGifFrames(): no on-device decoder on ESP32 yet, ... |  |
| 5815 | `isVidOrImgFile(const char* name)` |  | isGifFile, isImgFile, isVidFile |
| 5819 | `isMediaFile(const char* name)` | MEDIA mode's own browser filter — everything MODE_VID can open (.bvid/.png/.jpg/.jpeg plus .wav/.mp3). | isAudioFile, isVidOrImgFile |
| 5826 | `bvidEncodeFromGray(const uint8_t* gray, int srcW, int srcH, uint8_t* outFram...)` | Floyd-Steinberg-dithers `gray` (srcW x srcH, 1 byte/pixel) into a centered, letterboxed 128x128 1bpp frame (MSB-first per byte, row-major) — a C++ port of to... | free, ps_malloc |
| 5880 | `loadOrConvertBvid(const String& path, uint8_t* outFrame2048)` | Cache-or-convert entry point for a still image path: `path` may be a native .bvid (read directly) or a .jpg/.jpeg/.png (decoded via imgDecodeGray() + encoded... | bvidEncodeFromGray, free, isGifFile, isImgFile, isVidFile, ps_malloc, write |
| 5986 | `convertGifAnimToBvid(const String& path)` | Convert an animated GIF to a proper multi-frame .bvid, cached alongside the source as `<path>.anim.bvid` (+ `.anim.bvid.meta` for the same srcSize-based stal... | bvidEncodeFromGray, free, ps_malloc, write |
| 6066 | `simtRecLine(bool on)` |  |  |
| 6067 | `irBrowserMode(int m)` |  |  |
| 6069 | `sdListDir(const String &path, bool(*filter)(const char*) = nullptr)` |  | irBrowserMode |
| 6120 | `usbMscBeginEnter()` | NON-blocking: this used to sit in a delay() loop (and be retried from loop()), which froze the UI — B1 was never read — whenever something stayed busy. | audioDJForceQuiesce, audioDJPlayPause, audioSSForceQuiesce, audioStopAllSamples, millis |
| 6129 | `usbMscPoll()` |  | audioDJCloseFiles, audioDJJobBusy, audioIsStreamingDone, audioSSCloseFiles, audioSSJobBusy, begin, grvSdBegin, millis |
| 6167 | `usbMscExit()` | Hides the card from the USB host again, then forces a fresh SD remount so the app's own FatFs view picks up whatever the PC changed (new/deleted/renamed file... | delay, grvSdBegin, sdListDir |
| 6183 | `buildSdFilePath()` |  |  |
| 6193 | `stoneRebuildAudioIdx()` | Rebuild the STONE P2 cycle list: indices into sdFiles[] that are (non-".." ) audio files. |  |

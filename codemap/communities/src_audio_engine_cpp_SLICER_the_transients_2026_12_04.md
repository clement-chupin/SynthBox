# src/audio_engine.cpp § SLICER: the transients (2026-12-04)

src/audio_engine.cpp, lines 6990-7712, 97 functions.

> MODE_SLICER's sample: the loader task reads its converted file once (slicerStep(), beside djPeaksStep()): the mean |x| of every kSlcHop frames over its first kSlcMaxSec, then the 7 strongest rises after the first sound, apart from each other, each refined on its frames (the first one past the attack's level, 32 frames before it). The UI asks (audioSlicerDetect()) and polls (audioSlicerResult()).

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (81), [src/smp_import.cpp](./src_smp_import_cpp.md) (16), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (12), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (4), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (1)

Called from: [src/audio_engine.h](./src_audio_engine_h.md) (66), [src/modes/dj.inc](./src_modes_dj_inc.md) (60), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (44), [src/modes/micro.inc](./src_modes_micro_inc.md) (39), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (22), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (21), [src/modes/loop.inc](./src_modes_loop_inc.md) (19), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (18), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (16), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (12), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (12), [src/modes/beat.inc](./src_modes_beat_inc.md) (10)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6990 | `audioSlicerDetect(uint8_t sampleIdx, int nCuts)` |  |  |
| 6996 | `audioSlicerResult(float* cuts)` |  | load |
| 7003 | `slcAnalyse(const uint16_t* env, uint32_t H, uint32_t frames, File& f...)` | The cuts from the envelope (hops of kSlcHop frames); |  |
| 7073 | `slicerStep()` |  | finish, free, load, micros, slcAnalyse, smpBigAlloc, src1 |
| 7129 | `audioPlayGranular2(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool...)` |  | audioClockMs, granPush |
| 7138 | `audioGranular2Live(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool...)` |  | audioClockMs, granPush |
| 7145 | `audioGranular2SetBus(uint8_t bus)` |  |  |
| 7147 | `audioPlayGranular2Ful(uint8_t oscIdx, uint8_t sampleIdx, bool reverse, float ve...)` |  | audioClockMs, granPush |
| 7154 | `audioGranular2SetBoost(uint8_t sampleIdx, float boost)` |  |  |
| 7157 | `audioStopGranular2(uint8_t oscIdx, uint32_t atMs)` |  | audioClockMs, granPush |
| 7163 | `audioGranular2HasReverse(uint8_t sampleIdx)` | no separate reversed copy any more | audioIsGranular2Ready |
| 7165 | `audioGranular2SampleLenMs(uint8_t sampleIdx)` |  | audioIsGranular2Ready, src1 |
| 7171 | `audioUnloadGranular2Slot(uint8_t sampleIdx)` |  | smpRelease |
| 7177 | `audioUnloadGranular2()` |  | audioUnloadGranular2Slot |
| 7179 | `audioStreamWorkersInit()` |  | free, smpBigAlloc |
| 7213 | `smpKeysInUse()` | The 32 sample keys hold something: their heads take the Pads heap, ALEA's pads keep to their own heads then (whole samples only when the 32 keys are empty: t... |  |
| 7217 | `audioLoadKey(const char* path, uint8_t keyIdx)` |  | smpAcquire, smpKeysInUse, smpRelease, smpStopPad |
| 7228 | `audioPlayKey(uint8_t keyIdx, float vel)` |  | smpPlayKey |
| 7229 | `audioPlayKeyRev(uint8_t keyIdx, float vel)` |  | smpPlayKey |
| 7230 | `audioPlayKeyEx(uint8_t keyIdx, float vel, bool rev, float semis, float d...)` |  | smpPlayKey |
| 7233 | `audioStopKey(uint8_t keyIdx)` |  | smpStopPad |
| 7234 | `audioUnloadKey(uint8_t k)` | MICRO's delete: the key empty | smpRelease, smpStopPad |
| 7245 | `audioPlayKeyWin(uint8_t k, float vel, float f0, float f1, bool loop, bool...)` | MICRO's keys (2026-11-30, the owner: "enregistrer et lire plusieurs samples via les touches [...] les raccourcir, les allonger, un peu comme le mode stone"):... | audioKeyWin |
| 7253 | `audioKeyPitchShift(float semis)` | LOOP's looper (2026-12-02): a key's window played from `from` (a fraction of the sample inside the window, -1: its start; | set_param |
| 7260 | `audioKeysSetBus(uint8_t first, uint8_t n, uint8_t bus)` |  |  |
| 7263 | `audioKeyWin(uint8_t k, float vel, float f0, float f1, float from, boo...)` |  | load, padsSetBlob, smpGain, smpLoopXfade, smpPadEvent, smpSetMarks, src1 |
| 7305 | `audioKeySliceMarks(uint8_t k, int n)` | LOOP: n equal slices' starts stay in memory | load, smpSetMarks, src1 |
| 7315 | `audioKeyPlayFrac(uint8_t k)` | Where a sounding key / STONE plays, as a fraction of its sample (-1: silent): the scrolling views of MICRO and STONE (2026-12-02) | padSounding, src1 |
| 7323 | `audioStonePlayFrac()` | the first sounding voice | padSounding, src1 |
| 7334 | `audioKeyViewWave(uint8_t k, float f0, float f1, uint8_t* out128)` |  | smpViewWave |
| 7338 | `audioSampleLevel()` |  |  |
| 7339 | `audioMasterVolume()` |  |  |
| 7340 | `audioSetSampleVolume(float v)` |  | smpRefreshGains |
| 7347 | `audioSetBusGain(int bus, float gain)` | MODE_MASTER's mixer (audio_engine.h). | setupPadBlobs, smpRefreshGains |
| 7358 | `audioBusPeak(int bus)` | DRUMS / SAMPLES: the pads' output, counted for whichever of the two has a pad sounding (pads 0..15 are the drums). |  |
| 7370 | `audioKeyLoaded(uint8_t keyIdx)` |  | srcReady |
| 7372 | `audioKeyError(uint8_t keyIdx)` |  | load, src1 |
| 7379 | `audioKeyStreamed(uint8_t keyIdx)` | A key whose sample streams from the card (not held whole), and a key sounding now: ALEA keeps its streamed sounds at what the card can feed (AL_MAX_STREAMS i... | load, src1 |
| 7385 | `audioKeySounding(uint8_t keyIdx)` |  | padSounding |
| 7386 | `audioKeyLengthMs(uint8_t keyIdx)` |  | load, src1 |
| 7392 | `audioClearAllKeys()` |  | smpRelease, smpStopPad |
| 7406 | `audioKeysBorrow()` | FM1's SD kits borrow the 32 sample keys: the files SAMPL / SAMPS had on them are noted (PSRAM, once until the return) and loaded again when FM1 gives the key... | smpBigAlloc, src1 |
| 7415 | `audioKeysReturn()` |  | audioClearAllKeys, audioLoadKey |
| 7422 | `audioStopAllSamples()` |  | smpStopPad |
| 7429 | `audioKeyStreamStillPlaying(uint8_t keyIdx)` | Every key streams now (see this section's header): no separate large-file path. | padSounding |
| 7431 | `audioSSTick()` |  | smpServiceMain |
| 7433 | `audioSSStreamActive()` |  |  |
| 7437 | `audioSSJobBusy()` |  | smpLoaderBusy |
| 7438 | `audioSSCloseFiles()` |  | smpCloseFiles |
| 7439 | `audioSSForceQuiesce()` |  | smpLoaderBusy |
| 7443 | `audioLoadAndPlay(const char* path, uint16_t preset, float vel)` |  | smpAcquire, smpRelease, smpServiceMain, smpStopPad |
| 7454 | `audioLoadFromSD(const char* path, uint16_t preset)` |  | audioLoadAndPlay |
| 7455 | `audioLoadWavFromSD(const char* path, uint16_t preset)` |  | audioLoadFromSD |
| 7456 | `audioLoadMp3FromSD(const char* path, uint16_t preset)` |  | audioLoadFromSD |
| 7458 | `audioPlaySamplePreset(uint16_t preset, float vel)` |  | smpPlayPreview, srcReady |
| 7465 | `audioStopSamplePreset(uint16_t preset)` |  | smpStopPad |
| 7471 | `audioIsStreamingDone()` |  | smpAnyLoadPending |
| 7475 | `audioLoadDJTrack(const char* path, int deck)` |  | smpAcquire, smpRelease, smpServiceMain, smpStopPad |
| 7489 | `audioDJIsLoaded(int deck)` |  |  |
| 7490 | `audioDJCanPlayYet(int deck)` |  |  |
| 7492 | `audioDJLoadError(int deck)` |  | load, src1 |
| 7499 | `audioDJGetDecodedFrames(int deck)` | main.cpp shows this divided by 20000 as "seconds decoded" (GrvEP's own DJ playback rate): report the converted frames in those units so the readout stays rig... | load, src1 |
| 7505 | `audioDJGetLoadGen(int deck)` |  |  |
| 7508 | `audioDJGetChunkGen(int deck)` | One "chunk" = the whole track: its waveform changes when a load starts (none to show) and when it completes. |  |
| 7510 | `audioDJPlayPause(bool playing, int deck)` |  | djPos, djStart, smpStopPad |
| 7524 | `audioDJIsPlaying(int deck)` |  |  |
| 7525 | `audioDJTick()` |  | smpServiceMain |
| 7527 | `audioDJSeek(float posFrac, int deck)` |  | djStart |
| 7535 | `audioDJGetPosFrac(int deck)` |  | djPos |
| 7538 | `audioDJGetChunkProgressFrac(int deck)` | The cursor over the waveform, in "reading order": main.cpp mirrors it back when reversed (chronoFrac = 1 - t). | audioDJGetPosFrac |
| 7543 | `audioDJSetSpeed(float speed, int deck)` | 1.0 = normal, pitch follows (a turntable's fader). | djSendBlob |
| 7547 | `audioDJGetSpeed(int deck)` |  |  |
| 7550 | `audioDJSetReverse(bool reverse, int deck)` | Continues backwards from where it is (the voice's direction flips in place; | djPos, djSendBlob |
| 7554 | `audioDJGetReverse(int deck)` |  |  |
| 7555 | `audioDJIsReverseReady(int deck)` |  |  |
| 7557 | `audioDJComputeWaveform(uint8_t* waveform128, int deck)` |  | src1 |
| 7568 | `audioDJViewWave(int32_t a, int32_t b, uint8_t* out, int bins, int deck)` | A deck's waveform over its frames [a, b) (a < 0 or b past the end: those columns 0), for MODE_DJ's scrolling view (2026-12-01, the owner: "un zoom et un défi... | load, src1 |
| 7592 | `audioDJPeaks(uint32_t* n, uint32_t* framesPerPeak, int deck)` | Its block peaks (the tempo's detection, main.cpp): nullptr while none (a cache without them: the 128 bins of the whole) | load, src1 |
| 7601 | `audioDJGetLengthSeconds(int deck)` |  |  |
| 7606 | `audioDJScratchNudge(float jx, int deck)` | A real scratch: the joystick sets the deck's speed and direction on the sounding voice (GrvEP had to re-trigger 150 ms windows, AMY having no live playhead). | djSendBlob, djTune |
| 7621 | `audioDJScratchEnd(int deck)` |  | djPos, djSendBlob |
| 7627 | `audioDJSetGrainAmount(float amount01, int deck)` |  |  |
| 7628 | `audioDJGetGrainAmount(int deck)` |  |  |
| 7631 | `djStutterFrames(float sec)` | A stutter length in frames, clamped to config.h's DJ_STUTTER_* range. |  |
| 7637 | `audioDJSetStutterParams(float lengthSec, float smooth01, float rate, bool reverse...)` |  | djSendBlob, djStart, djStutterFrames |
| 7659 | `audioDJStutterStart(float bpmForSync, int deck)` | Loops a short BPM-synced window at the playhead (the pad's region loop) until released; | djPos, djStart, djStutterFrames |
| 7673 | `audioDJStutterEnd(int deck)` |  | djStart |
| 7680 | `audioDJIsStuttering(int deck)` |  |  |
| 7684 | `audioDJSetGain(float gain, int deck)` | 2026-12-01: each deck's level (its volume x the crossfader, 0..1.5) and its DJ filter (-1 low-pass .. | djSendBlob |
| 7685 | `audioDJSetFilter(float pos, int deck)` |  | djSendBlob |
| 7686 | `audioDJLoop(float beats, float bpmNow, int deck)` |  | djPos, djStart |
| 7697 | `audioDJPosFrames(int deck)` |  | djPos |
| 7698 | `audioDJRate(int deck)` |  |  |
| 7700 | `audioDJStreamActive()` | MODE_USB support (see audio_engine.h): the loader task is the only background SD user left. |  |
| 7701 | `audioDJJobBusy()` |  | smpLoaderBusy |
| 7702 | `audioDJCloseFiles()` |  | smpCloseFiles |
| 7703 | `audioDJForceQuiesce()` |  | metalRate, smpLoaderBusy |

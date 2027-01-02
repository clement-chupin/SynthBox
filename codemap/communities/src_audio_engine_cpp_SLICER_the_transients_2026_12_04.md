# src/audio_engine.cpp § SLICER: the transients (2026-12-04)

src/audio_engine.cpp, lines 8614-9515, 111 functions.

> MODE_SLICER's sample: the loader task reads its converted file once (slicerStep(), beside djPeaksStep()): the mean |x| of every kSlcHop frames over its first kSlcMaxSec, then the 7 strongest rises after the first sound, apart from each other, each refined on its frames (the first one past the attack's level, 32 frames before it). The UI asks (audioSlicerDetect()) and polls (audioSlicerResult()).

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (82), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (21), [src/smp_import.cpp](./src_smp_import_cpp.md) (20), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (13), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (7), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (6), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (6), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (2), [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](./src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) (2), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (2), [engine/dsp/config.cpp](./engine_dsp_config_cpp.md) (1), [engine/mi/plaits/resources.cpp](./engine_mi_plaits_resources_cpp.md) (1)

Called from: [src/audio_engine.h](./src_audio_engine_h.md) (69), [src/modes/dj.inc](./src_modes_dj_inc.md) (61), [src/modes/micro.inc](./src_modes_micro_inc.md) (51), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (46), [src/modes/loop.inc](./src_modes_loop_inc.md) (25), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (25), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (21), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (18), [src/modes/duo.inc](./src_modes_duo_inc.md) (18), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (16), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (12), [src/modes/loop_slices_old.inc](./src_modes_loop_slices_old_inc.md) (10)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8614 | `audioSlicerDetect(uint8_t sampleIdx, int nCuts, float f0, float f1, int gri...)` |  |  |
| 8623 | `audioSlicerResult(float* cuts)` |  | load |
| 8630 | `slcAnalyse(const uint16_t* env, uint32_t H, uint32_t frames, File& f...)` | The cuts from the envelope (hops of kSlcHop frames); |  |
| 8704 | `slcGridCuts(const uint16_t* env, uint32_t H, uint32_t frames, float* ...)` | A loop of the REC panel (2026-12-27, the owner: "FM1 et/ou DRUMS > record via B1 > utiliser de ce record dans le SLICER"): the file is `grid` steps long, so ... |  |
| 8756 | `slicerStep()` |  | finish, free, load, micros, slcAnalyse, slcGridCuts, smpBigAlloc, src1 |
| 8818 | `audioPlayGranular2(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool...)` |  | audioClockMs, granPush |
| 8827 | `audioGranular2Live(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool...)` |  | audioClockMs, granPush |
| 8834 | `audioGranular2SetBus(uint8_t bus)` |  |  |
| 8836 | `audioPlayGranular2Ful(uint8_t oscIdx, uint8_t sampleIdx, bool reverse, float ve...)` |  | audioClockMs, granPush |
| 8843 | `audioGranular2SetBoost(uint8_t sampleIdx, float boost)` |  |  |
| 8846 | `audioStopGranular2(uint8_t oscIdx, uint32_t atMs)` |  | audioClockMs, granPush |
| 8852 | `audioGranular2HasReverse(uint8_t sampleIdx)` | no separate reversed copy any more | audioIsGranular2Ready |
| 8854 | `audioGranular2SampleLenMs(uint8_t sampleIdx)` |  | audioIsGranular2Ready, src1 |
| 8860 | `audioUnloadGranular2Slot(uint8_t sampleIdx)` |  | smpRelease |
| 8866 | `audioUnloadGranular2()` |  | audioUnloadGranular2Slot |
| 8868 | `audioStreamWorkersInit()` |  | free, smpBigAlloc |
| 8902 | `smpKeysInUse()` | The 32 sample keys hold something: their heads take the Pads heap, ALEA's pads keep to their own heads then (whole samples only when the 32 keys are empty: t... |  |
| 8909 | `smpIsTake(const char* path)` | A recorded take (REC's /PROJETS/, the modes' /REC/): never normalised by the conversion, whoever loads it first (2026-12-27: SAMPL kept a /PROJETS/ take's le... |  |
| 8910 | `audioLoadKey(const char* path, uint8_t keyIdx)` |  | smpAcquire, smpIsTake, smpKeysInUse, smpRelease, smpStopPad |
| 8922 | `audioPlayKey(uint8_t keyIdx, float vel)` |  | smpPlayKey |
| 8923 | `audioPlayKeyRev(uint8_t keyIdx, float vel)` |  | smpPlayKey |
| 8924 | `audioPlayKeyEx(uint8_t keyIdx, float vel, bool rev, float semis, float d...)` |  | smpPlayKey |
| 8927 | `audioStopKey(uint8_t keyIdx)` |  | smpStopPad |
| 8928 | `audioUnloadKey(uint8_t k)` | MICRO's delete: the key empty | smpRelease, smpStopPad |
| 8939 | `audioPlayKeyWin(uint8_t k, float vel, float f0, float f1, bool loop, bool...)` | MICRO's keys (2026-11-30, the owner: "enregistrer et lire plusieurs samples via les touches [...] les raccourcir, les allonger, un peu comme le mode stone"):... | audioKeyWin |
| 8947 | `audioKeyPitchShift(float semis)` | LOOP's looper (2026-12-02): a key's window played from `from` (a fraction of the sample inside the window, -1: its start; | set_param |
| 8954 | `audioKeysSetBus(uint8_t first, uint8_t n, uint8_t bus)` |  |  |
| 8957 | `audioKeyWin(uint8_t k, float vel, float f0, float f1, float from, boo...)` |  | load, padsSetBlob, smpGain, smpIsLoopTake, smpLoopXfade, smpPadEvent, smpSetMarks, src1 |
| 9000 | `audioKeySliceMarks(uint8_t k, int n)` | LOOP: n equal slices' starts stay in memory | load, smpSetMarks, src1 |
| 9010 | `audioKeyPlayFrac(uint8_t k)` | Where a sounding key / STONE plays, as a fraction of its sample (-1: silent): the scrolling views of MICRO and STONE (2026-12-02) | padSounding, src1 |
| 9018 | `audioStonePlayFrac()` | the first sounding voice | padSounding, src1 |
| 9029 | `audioKeyViewWave(uint8_t k, float f0, float f1, uint8_t* out128)` |  | smpViewWave |
| 9033 | `audioSampleLevel()` |  |  |
| 9037 | `audioRecReplayBoost()` | the key boost that plays an output take (REC, not normalised: audioLoadKey()) back at the level it was heard: the take holds the output's gain at volume 100 ... |  |
| 9038 | `audioMasterVolume()` |  | load |
| 9039 | `audioSetSampleVolume(float v)` |  | smpRefreshGains |
| 9046 | `audioSetBusGain(int bus, float gain)` | MODE_MASTER's mixer (audio_engine.h). | setupPadBlobs, smpRefreshGains |
| 9057 | `audioBusPeak(int bus)` | DRUMS / SAMPLES: the pads' output, counted for whichever of the two has a pad sounding (pads 0..15 are the drums). |  |
| 9069 | `audioKeyLoaded(uint8_t keyIdx)` |  | srcReady |
| 9071 | `audioTestLoadFail(int n)` |  |  |
| 9072 | `audioTestReadFail(int n, int skip)` |  |  |
| 9073 | `audioKeySourced(uint8_t keyIdx)` |  |  |
| 9077 | `audioKeyLoadStage(uint8_t keyIdx, uint8_t *pct, uint8_t *err)` | Where a key's load is (2026-12-24, the owner: "dans SAMPL, certains reste bloqué en LOADING..., je veux un affichage de chargement en pourcentage, et un affi... | srcLoadStage |
| 9080 | `srcLoadStage(uint8_t s1, uint8_t *pct, uint8_t *err)` |  | load, src1 |
| 9095 | `audioKeyError(uint8_t keyIdx)` |  | load, src1 |
| 9102 | `audioKeyStreamed(uint8_t keyIdx)` | A key whose sample streams from the card (not held whole), and a key sounding now: ALEA keeps its streamed sounds at what the card can feed (AL_MAX_STREAMS i... | load, src1 |
| 9108 | `audioKeySounding(uint8_t keyIdx)` |  | padSounding |
| 9109 | `audioKeyLengthMs(uint8_t keyIdx)` |  | load, src1 |
| 9115 | `audioClearAllKeys()` |  | smpRelease, smpStopPad |
| 9129 | `audioKeysBorrow()` | FM1's SD kits borrow the 32 sample keys: the files SAMPL / SAMPS had on them are noted (PSRAM, once until the return) and loaded again when FM1 gives the key... | smpBigAlloc, src1 |
| 9138 | `audioKeysReturn()` |  | audioClearAllKeys, audioLoadKey |
| 9145 | `audioStopAllSamples()` |  | smpStopPad |
| 9152 | `audioKeyStreamStillPlaying(uint8_t keyIdx)` | Every key streams now (see this section's header): no separate large-file path. | padSounding |
| 9154 | `audioSSTick()` |  | smpServiceMain |
| 9156 | `audioSSStreamActive()` |  |  |
| 9160 | `audioSSJobBusy()` |  | smpLoaderBusy |
| 9161 | `audioSSCloseFiles()` |  | smpCloseFiles |
| 9162 | `audioSSForceQuiesce()` |  | smpLoaderBusy |
| 9166 | `audioLoadAndPlay(const char* path, uint16_t preset, float vel)` |  | smpAcquire, smpRelease, smpServiceMain, smpStopPad |
| 9177 | `audioLoadFromSD(const char* path, uint16_t preset)` |  | audioLoadAndPlay |
| 9178 | `audioLoadWavFromSD(const char* path, uint16_t preset)` |  | audioLoadFromSD |
| 9179 | `audioLoadMp3FromSD(const char* path, uint16_t preset)` |  | audioLoadFromSD |
| 9181 | `audioPlaySamplePreset(uint16_t preset, float vel)` |  | smpPlayPreview, srcReady |
| 9188 | `audioStopSamplePreset(uint16_t preset)` |  | smpStopPad |
| 9194 | `audioIsStreamingDone()` |  | smpAnyLoadPending |
| 9198 | `audioLoadDJTrack(const char* path, int deck)` |  | smpAcquire, smpRelease, smpServiceMain, smpStopPad |
| 9212 | `audioDJIsLoaded(int deck)` |  |  |
| 9213 | `audioDJCanPlayYet(int deck)` |  |  |
| 9215 | `audioDJLoadError(int deck)` |  | load, src1 |
| 9222 | `audioDJGetDecodedFrames(int deck)` | main.cpp shows this divided by 20000 as "seconds decoded" (GrvEP's own DJ playback rate): report the converted frames in those units so the readout stays rig... | load, src1 |
| 9228 | `audioDJGetLoadGen(int deck)` |  |  |
| 9231 | `audioDJGetChunkGen(int deck)` | One "chunk" = the whole track: its waveform changes when a load starts (none to show) and when it completes. |  |
| 9233 | `audioDJPlayPause(bool playing, int deck)` |  | djPos, djStart, smpStopPad |
| 9247 | `audioDJIsPlaying(int deck)` |  |  |
| 9248 | `audioDJTick()` |  | smpServiceMain |
| 9250 | `audioDJSeek(float posFrac, int deck)` |  | djStart |
| 9258 | `audioDJGetPosFrac(int deck)` |  | djPos |
| 9261 | `audioDJGetChunkProgressFrac(int deck)` | The cursor over the waveform, in "reading order": main.cpp mirrors it back when reversed (chronoFrac = 1 - t). | audioDJGetPosFrac |
| 9266 | `audioDJSetSpeed(float speed, int deck)` | 1.0 = normal, pitch follows (a turntable's fader). | djSendBlob |
| 9270 | `audioDJGetSpeed(int deck)` |  |  |
| 9273 | `audioDJSetReverse(bool reverse, int deck)` | Continues backwards from where it is (the voice's direction flips in place; | djPos, djSendBlob |
| 9277 | `audioDJGetReverse(int deck)` |  |  |
| 9278 | `audioDJIsReverseReady(int deck)` |  |  |
| 9280 | `audioDJComputeWaveform(uint8_t* waveform128, int deck)` |  | src1 |
| 9291 | `audioDJViewWave(int32_t a, int32_t b, uint8_t* out, int bins, int deck)` | A deck's waveform over its frames [a, b) (a < 0 or b past the end: those columns 0), for MODE_DJ's scrolling view (2026-12-01, the owner: "un zoom et un défi... | load, src1 |
| 9315 | `audioDJPeaks(uint32_t* n, uint32_t* framesPerPeak, int deck)` | Its block peaks (the tempo's detection, main.cpp): nullptr while none (a cache without them: the 128 bins of the whole) | load, src1 |
| 9324 | `audioDJGetLengthSeconds(int deck)` |  |  |
| 9329 | `audioDJScratchNudge(float jx, int deck)` | A real scratch: the joystick sets the deck's speed and direction on the sounding voice (GrvEP had to re-trigger 150 ms windows, AMY having no live playhead). | djSendBlob, djTune |
| 9344 | `audioDJScratchEnd(int deck)` |  | djPos, djSendBlob |
| 9350 | `audioDJSetGrainAmount(float amount01, int deck)` |  |  |
| 9351 | `audioDJGetGrainAmount(int deck)` |  |  |
| 9354 | `djStutterFrames(float sec)` | A stutter length in frames, clamped to config.h's DJ_STUTTER_* range. |  |
| 9360 | `audioDJSetStutterParams(float lengthSec, float smooth01, float rate, bool reverse...)` |  | djSendBlob, djStart, djStutterFrames |
| 9382 | `audioDJStutterStart(float bpmForSync, int deck)` | Loops a short BPM-synced window at the playhead (the pad's region loop) until released; | djPos, djStart, djStutterFrames |
| 9396 | `audioDJStutterEnd(int deck)` |  | djStart |
| 9403 | `audioDJIsStuttering(int deck)` |  |  |
| 9407 | `audioDJSetGain(float gain, int deck)` | 2026-12-01: each deck's level (its volume x the crossfader, 0..1.5) and its DJ filter (-1 low-pass .. | djSendBlob |
| 9408 | `audioDJSetFilter(float pos, int deck)` |  | djSendBlob |
| 9409 | `audioDJLoop(float beats, float bpmNow, int deck)` |  | djPos, djStart |
| 9420 | `audioDJPosFrames(int deck)` |  | djPos |
| 9421 | `audioDJRate(int deck)` |  |  |
| 9423 | `audioDJStreamActive()` | MODE_USB support (see audio_engine.h): the loader task is the only background SD user left. |  |
| 9424 | `audioDJJobBusy()` |  | smpLoaderBusy |
| 9425 | `audioDJCloseFiles()` |  | smpCloseFiles |
| 9426 | `audioDJForceQuiesce()` |  | metalRate, smpLoaderBusy |
| 9436 | `audioRateCoeffs()` | The owner: "je ne veux pas 2 versions [...] mais régler le mode eco dans les paramètres audio quality". | metalRate, sr44, srK, srPole |
| 9461 | `audioSampleRate()` |  | feRateSwitch, rackLoad |
| 9465 | `rateRestart(Engine &e, int nv)` | An engine shut down for a rate change, started again on the arena: its shutdown() gives its command ring back to the heap (the engine's change of 2026-12-09)... | init, shutdown |
| 9466 | `rateOk(bool &ok, bool part, const char *name)` |  |  |
| 9467 | `audioSetSampleRate(int sr)` |  | audioRateCoeffs, audio_out_set_rate, buildDxGraph, buildMainGraph, buildModularGraph, buildT303Graph, delay, destroy_module +9 |
| 9514 | `audioCmdDrops()` | (proposition 13; g_cmdDrops: beside padsSetBlob()) | load |

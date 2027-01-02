# src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)

src/audio_engine.cpp, lines 7734-8613, 74 functions.

> The owner: "je veux repenser le mode GRANU : manipulation d'un seul sample, le tout sur une même page, un vrai sampler granulaire, tu peux t'inspirer du EVIL PET" (Endorphin.es's granular box: design only). One buffer of mono 16-bit frames in the Pads heap (the PSRAM has no room left; the Pads heap neither: its voices' rings take ~614 of its 768 KB): from the shared arena (~480 KB free with RACK's default rack), what it gives past kGrnArenaKeep (RACK's reloads), up to kGrnMaxSec: ~3 s at 44.1 kHz, ~6 s in LONG (the frames averaged by pairs: 22.05 kHz), filled from a card's file (its .smp cache, read by the loader task) or from the input (audioInputBlock(): once from the start, or LIVE: a ring always recording, the grains reading behind the write head, with an overdub feedback: Evil Pet as an effect). Grains: kGrnGrains at most, each a window (attack / decay split by SHAPE over a sin^2...

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (46), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (1), [src/freeze.inc](./src_freeze_inc.md) (1), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

Called from: [src/audio_engine.h](./src_audio_engine_h.md) (48), [src/modes/grain.inc](./src_modes_grain_inc.md) (47), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (43), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (14), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (13), [src/hw_test.cpp](./src_hw_test_cpp.md) (13), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (13), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (12), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (3), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 7734 | `grnRand()` | 0..1 |  |
| 7735 | `grnTables()` |  |  |
| 7740 | `grnRecBlock(const int16_t* in, int n)` | the audio task: the input's block into the buffer (REC), before the render | load |
| 7772 | `grnRender(q15* L, q15* R, int n)` | the audio task (or audio2): the grains, false when silent | grnRand, load |
| 7939 | `grnService()` | the loader task: the buffer taken / given back, a file's .smp read into it | alloc, free, largest_free, load, smpAcquire, smpRelease, src1, vTaskDelay |
| 8048 | `audioGrainOpen(bool on)` | ---- the UI's side ---- | audioFrzGiveBack, grnTables |
| 8055 | `audioGrainLong(bool on)` |  |  |
| 8056 | `audioGrainIsLong()` |  | load |
| 8057 | `audioGrainLoad(const char* path, float from, float to, bool fit)` |  |  |
| 8063 | `audioGrainFrom()` | the buffer's start, fraction of the file (the part's start rounded down to its block) | load |
| 8067 | `audioGrainDroneParts(const float* a, const float* b, int n)` |  |  |
| 8074 | `audioGrainFocus(float mix, uint8_t mode)` |  |  |
| 8078 | `audioGrainScanTo(float frac)` |  |  |
| 8079 | `audioGrainNotePos(int voice, int semis, float pos)` |  | audioGrainNote |
| 8090 | `audioGrainNote(int voice, int semis)` |  |  |
| 8091 | `audioGrainRec(uint8_t mode)` | 0 stop, 1 once from the start, 2 LIVE | load |
| 8096 | `audioGrainRecMode()` |  | load |
| 8097 | `audioGrainState()` |  | load |
| 8098 | `audioGrainLen()` |  | load |
| 8099 | `audioGrainCap()` |  |  |
| 8100 | `audioGrainRate()` |  | load |
| 8101 | `audioGrainDiv()` |  | load |
| 8102 | `audioGrainWrite()` |  | load |
| 8103 | `audioGrainScan()` |  | load |
| 8104 | `audioGrainLoadFrac()` |  | load |
| 8105 | `audioGrainSpawned()` |  | load |
| 8106 | `audioGrainMaxGrains(bool reset)` |  | load |
| 8107 | `audioGrainVis(uint16_t* pos, uint8_t* amp, int max)` | the sounding grains' places (x 65534) and levels: the screen's dots | load |
| 8113 | `audioGrainWave(uint8_t* out, int cols)` | the buffer's waveform: 128 columns' peaks of [0, len) (0..255), from the frames (a stride of them: cheap) | load |
| 8125 | `audioGrainCopy(uint32_t from, int16_t* dst, uint32_t n)` | the buffer to a WAV (SAUVER): copies 4 KB at a time into `dst` (loop() writes them): returns the frames copied, 0 at the end | load |
| 8133 | `audioSmpUnderruns()` | The sampler's underruns so far (the test runner's "underruns"). | load |
| 8134 | `audioSmpConversions()` |  | load |
| 8135 | `audioSmpRetries()` |  | load |
| 8136 | `audioSmpReadCost(uint32_t *n, uint32_t *us, uint32_t *maxUs, bool resetMax)` | the stream reads' count and time since boot | load |
| 8140 | `audioSmpReads()` | the streams' card reads | load |
| 8142 | `audioPadsHeapFree()` | The test runner's "keyheads": how many of the keys [from, from + n) have their start in memory (a hit starts at once). | largest_free |
| 8144 | `audioKeysWhole(uint8_t from, uint8_t n)` | The keys whose sample is held whole (resident: never read from the card while it plays). | load, src1 |
| 8154 | `audioKeysWithHeads(uint8_t from, uint8_t n)` |  | load, src1 |
| 8166 | `smpAnyLoadPending()` |  | load |
| 8175 | `smpCloseFiles()` |  |  |
| 8183 | `smpRefreshGains()` | Forward-declared near g_masterVolume: audioSetVolume()/audioSetSampleVolume() changed the pads' gain. | djSendBlob |
| 8218 | `stoneWindowFrames(const SmpSource &s, int32_t &st, int32_t &en)` | The window in frames, as a voice plays it. |  |
| 8228 | `smpIsLoopTake(const char *path)` | A loop recorded by REC (BOUCLEnnn.wav, its tracks BOUCLEnnn_DRUMS.wav...; |  |
| 8235 | `smpLoopXfade(const SmpSource &s, int32_t st, int32_t en, bool rev, Pad...)` | The loop crossfade of a window loop [st, en) played forward (rev: backwards), in the source's frames: 10 ms, at most a quarter of the loop. | smpIsLoopTake |
| 8249 | `stoneSendBlob(int v, const SmpSource &s, uint8_t note, bool live)` | Sends voice v's blob (start/end/loop/tune/gain) when it changed; | padsSetBlob, smpGain, smpIsLoopTake, smpLoopXfade, stoneWindowFrames |
| 8273 | `stoneReleaseVoice(int v)` |  | padSounding, smpPadEvent |
| 8279 | `audioStoneInit()` |  |  |
| 8285 | `audioLoadStone(const char* path)` |  | audioStoneAllNotesOff, smpAcquire, smpRelease |
| 8293 | `audioIsStoneReady()` |  | srcReady |
| 8294 | `audioStoneLoadInfo(float* decodedSec, uint8_t* err)` |  | smpLoadInfo |
| 8295 | `audioStoneViewWave(float f0, float f1, uint8_t* out128)` |  | smpViewWave |
| 8296 | `audioStoneLengthMs()` |  | load, src1 |
| 8301 | `audioStoneNoteOn(uint8_t note, float velocity)` |  | load, padSounding, smpPadEvent, src1, stoneSendBlob |
| 8313 | `audioStoneNoteOff(uint8_t note)` |  | stoneReleaseVoice |
| 8317 | `audioStoneAllNotesOff()` |  | stoneReleaseVoice |
| 8322 | `audioComputeStoneWaveform(uint8_t* waveform128)` | The release fade is the pad's own tail now (kStoneRelease) — nothing to step by hand. | load, src1 |
| 8330 | `audioStoneApplyWindow(float startFrac, float endFrac, bool loopMode)` | Held notes follow at once (the window is heard while it is edited); | load, padSounding, smpSetMarks, src1, stoneSendBlob, stoneWindowFrames |
| 8341 | `audioStoneSetLoopMode(bool loop)` |  | audioStoneApplyWindow |
| 8342 | `audioStoneGetLoopMode()` |  |  |
| 8390 | `granPush(const GranCmd &c)` |  | load |
| 8403 | `granPadFor(uint8_t osc)` |  | padSounding |
| 8418 | `granExec(const GranCmd &c)` |  | granPadFor, load, padSounding, padsSetBlob, smpGain, smpIsLoopTake, smpLoopXfade, smpPadEvent +1 |
| 8483 | `granAudioService()` | Audio thread, once per block: runs every command that is due, in the order they were issued. | audioClockMs, granExec, load |
| 8500 | `audioLoadGranular2Source(const char* path, uint8_t sampleIdx)` |  | smpAcquire, smpIsTake, smpRelease |
| 8508 | `audioIsGranular2Ready(uint8_t sampleIdx)` |  | srcLoadStage, srcReady |
| 8510 | `audioGranular2LoadStage(uint8_t sampleIdx, uint8_t *pct, uint8_t *err)` | KLS_* (SLICER's "CONVERSION 42%", 2026-12-27) | srcLoadStage |
| 8513 | `audioGranular2LoadGen(uint8_t sampleIdx)` | +1 at each time its source is ready (0: none) | load, src1 |
| 8517 | `audioGranular2Peak(uint8_t sampleIdx)` | the loaded sample's peak (its overview: 128 steps of 1 / 256), 0 none | load, src1 |
| 8524 | `audioGranular2LoadInfo(uint8_t sampleIdx, float* decodedSec, uint8_t* err)` |  | smpLoadInfo |
| 8527 | `audioGranular2ViewWave(uint8_t sampleIdx, float f0, float f1, uint8_t* out128, u...)` |  | smpViewWave |
| 8532 | `granMarks(GranSample &g)` | The slice edges of sample i stay in memory (a slice starts there forward, the previous one backwards). | smpSetMarks, src1 |
| 8545 | `audioComputeGranular2Slices(uint8_t sampleIdx, uint8_t nSlices, uint8_t* waveform128)` | Equal slices (4 or 8) until audioApplyGranular2Splits() moves them; | audioIsGranular2Ready, granMarks, src1 |
| 8563 | `audioApplyGranular2Splits(uint8_t sampleIdx, float* splits, int N, bool lopMode)` | splits: N+1 fractions, slice i = [splits[i], splits[i+1]]. | audioIsGranular2Ready, granMarks, src1 |
| 8582 | `audioSetGranular2Windows(uint8_t sampleIdx, const float* f0, const float* f1, int n)` | Any 8 windows (MODE_SLICER: its slices shortened, its cuts moved), fractions of the sample. | audioIsGranular2Ready, granMarks, src1 |

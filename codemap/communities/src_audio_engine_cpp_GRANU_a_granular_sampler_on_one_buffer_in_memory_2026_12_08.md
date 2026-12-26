# src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)

src/audio_engine.cpp, lines 7324-8174, 68 functions.

> The owner: "je veux repenser le mode GRANU : manipulation d'un seul sample, le tout sur une même page, un vrai sampler granulaire, tu peux t'inspirer du EVIL PET" (Endorphin.es's granular box: design only). One buffer of mono 16-bit frames in the Pads heap (the PSRAM has no room left; the Pads heap neither: its voices' rings take ~614 of its 768 KB): from the shared arena (~480 KB free with RACK's default rack), what it gives past kGrnArenaKeep (RACK's reloads), up to kGrnMaxSec: ~3 s at 44.1 kHz, ~6 s in LONG (the frames averaged by pairs: 22.05 kHz), filled from a card's file (its .smp cache, read by the loader task) or from the input (audioInputBlock(): once from the start, or LIVE: a ring always recording, the grains reading behind the write head, with an overdub feedback: Evil Pet as an effect). Grains: kGrnGrains at most, each a window (attack / decay split by SHAPE over a sin^2...

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (44), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (1), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

Called from: [src/modes/grain.inc](./src_modes_grain_inc.md) (47), [src/audio_engine.h](./src_audio_engine_h.md) (45), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (39), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (13), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (12), [src/hw_test.cpp](./src_hw_test_cpp.md) (12), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (12), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (10), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (3), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 7324 | `grnRand()` | 0..1 |  |
| 7325 | `grnTables()` |  |  |
| 7330 | `grnRecBlock(const int16_t* in, int n)` | the audio task: the input's block into the buffer (REC), before the render | load |
| 7362 | `grnRender(q15* L, q15* R, int n)` | the audio task (or audio2): the grains, false when silent | grnRand, load |
| 7529 | `grnService()` | the loader task: the buffer taken / given back, a file's .smp read into it | alloc, free, largest_free, load, smpAcquire, smpRelease, src1, vTaskDelay |
| 7638 | `audioGrainOpen(bool on)` | ---- the UI's side ---- | grnTables |
| 7644 | `audioGrainLong(bool on)` |  |  |
| 7645 | `audioGrainIsLong()` |  | load |
| 7646 | `audioGrainLoad(const char* path, float from, float to, bool fit)` |  |  |
| 7652 | `audioGrainFrom()` | the buffer's start, fraction of the file (the part's start rounded down to its block) | load |
| 7656 | `audioGrainDroneParts(const float* a, const float* b, int n)` |  |  |
| 7663 | `audioGrainFocus(float mix, uint8_t mode)` |  |  |
| 7667 | `audioGrainScanTo(float frac)` |  |  |
| 7668 | `audioGrainNotePos(int voice, int semis, float pos)` |  | audioGrainNote |
| 7679 | `audioGrainNote(int voice, int semis)` |  |  |
| 7680 | `audioGrainRec(uint8_t mode)` | 0 stop, 1 once from the start, 2 LIVE | load |
| 7685 | `audioGrainRecMode()` |  | load |
| 7686 | `audioGrainState()` |  | load |
| 7687 | `audioGrainLen()` |  | load |
| 7688 | `audioGrainCap()` |  |  |
| 7689 | `audioGrainRate()` |  | load |
| 7690 | `audioGrainDiv()` |  | load |
| 7691 | `audioGrainWrite()` |  | load |
| 7692 | `audioGrainScan()` |  | load |
| 7693 | `audioGrainLoadFrac()` |  | load |
| 7694 | `audioGrainSpawned()` |  | load |
| 7695 | `audioGrainMaxGrains(bool reset)` |  | load |
| 7696 | `audioGrainVis(uint16_t* pos, uint8_t* amp, int max)` | the sounding grains' places (x 65534) and levels: the screen's dots | load |
| 7702 | `audioGrainWave(uint8_t* out, int cols)` | the buffer's waveform: 128 columns' peaks of [0, len) (0..255), from the frames (a stride of them: cheap) | load |
| 7714 | `audioGrainCopy(uint32_t from, int16_t* dst, uint32_t n)` | the buffer to a WAV (SAUVER): copies 4 KB at a time into `dst` (loop() writes them): returns the frames copied, 0 at the end | load |
| 7722 | `audioSmpUnderruns()` | The sampler's underruns so far (the test runner's "underruns"). | load |
| 7723 | `audioSmpReadCost(uint32_t *n, uint32_t *us, uint32_t *maxUs, bool resetMax)` | the stream reads' count and time since boot | load |
| 7727 | `audioSmpReads()` | the streams' card reads | load |
| 7729 | `audioPadsHeapFree()` | The test runner's "keyheads": how many of the keys [from, from + n) have their start in memory (a hit starts at once). | largest_free |
| 7731 | `audioKeysWhole(uint8_t from, uint8_t n)` | The keys whose sample is held whole (resident: never read from the card while it plays). | load, src1 |
| 7741 | `audioKeysWithHeads(uint8_t from, uint8_t n)` |  | load, src1 |
| 7753 | `smpAnyLoadPending()` |  | load |
| 7762 | `smpCloseFiles()` |  |  |
| 7770 | `smpRefreshGains()` | Forward-declared near g_masterVolume: audioSetVolume()/audioSetSampleVolume() changed the pads' gain. | djSendBlob |
| 7805 | `stoneWindowFrames(const SmpSource &s, int32_t &st, int32_t &en)` | The window in frames, as a voice plays it. |  |
| 7817 | `smpLoopXfade(const SmpSource &s, int32_t st, int32_t en, bool rev, Pad...)` | The loop crossfade of a window loop [st, en) played forward (rev: backwards), in the source's frames: 10 ms, at most a quarter of the loop. |  |
| 7828 | `stoneSendBlob(int v, const SmpSource &s, uint8_t note, bool live)` | Sends voice v's blob (start/end/loop/tune/gain) when it changed; | padsSetBlob, smpGain, smpLoopXfade, stoneWindowFrames |
| 7851 | `stoneReleaseVoice(int v)` |  | padSounding, smpPadEvent |
| 7857 | `audioStoneInit()` |  |  |
| 7863 | `audioLoadStone(const char* path)` |  | audioStoneAllNotesOff, smpAcquire, smpRelease |
| 7871 | `audioIsStoneReady()` |  | srcReady |
| 7872 | `audioStoneLoadInfo(float* decodedSec, uint8_t* err)` |  | smpLoadInfo |
| 7873 | `audioStoneViewWave(float f0, float f1, uint8_t* out128)` |  | smpViewWave |
| 7874 | `audioStoneLengthMs()` |  | load, src1 |
| 7879 | `audioStoneNoteOn(uint8_t note, float velocity)` |  | load, padSounding, smpPadEvent, src1, stoneSendBlob |
| 7891 | `audioStoneNoteOff(uint8_t note)` |  | stoneReleaseVoice |
| 7895 | `audioStoneAllNotesOff()` |  | stoneReleaseVoice |
| 7900 | `audioComputeStoneWaveform(uint8_t* waveform128)` | The release fade is the pad's own tail now (kStoneRelease) — nothing to step by hand. | load, src1 |
| 7908 | `audioStoneApplyWindow(float startFrac, float endFrac, bool loopMode)` | Held notes follow at once (the window is heard while it is edited); | load, padSounding, smpSetMarks, src1, stoneSendBlob, stoneWindowFrames |
| 7919 | `audioStoneSetLoopMode(bool loop)` |  | audioStoneApplyWindow |
| 7920 | `audioStoneGetLoopMode()` |  |  |
| 7968 | `granPush(const GranCmd &c)` |  | load |
| 7981 | `granPadFor(uint8_t osc)` |  | padSounding |
| 7996 | `granExec(const GranCmd &c)` |  | granPadFor, load, padSounding, padsSetBlob, smpGain, smpLoopXfade, smpPadEvent, src1 |
| 8060 | `granAudioService()` | Audio thread, once per block: runs every command that is due, in the order they were issued. | audioClockMs, granExec, load |
| 8077 | `audioLoadGranular2Source(const char* path, uint8_t sampleIdx)` |  | smpAcquire, smpRelease |
| 8085 | `audioIsGranular2Ready(uint8_t sampleIdx)` |  | srcReady |
| 8086 | `audioGranular2LoadInfo(uint8_t sampleIdx, float* decodedSec, uint8_t* err)` |  | smpLoadInfo |
| 8089 | `audioGranular2ViewWave(uint8_t sampleIdx, float f0, float f1, uint8_t* out128, u...)` |  | smpViewWave |
| 8094 | `granMarks(GranSample &g)` | The slice edges of sample i stay in memory (a slice starts there forward, the previous one backwards). | smpSetMarks, src1 |
| 8107 | `audioComputeGranular2Slices(uint8_t sampleIdx, uint8_t nSlices, uint8_t* waveform128)` | Equal slices (4 or 8) until audioApplyGranular2Splits() moves them; | audioIsGranular2Ready, granMarks, src1 |
| 8125 | `audioApplyGranular2Splits(uint8_t sampleIdx, float* splits, int N, bool lopMode)` | splits: N+1 fractions, slice i = [splits[i], splits[i+1]]. | audioIsGranular2Ready, granMarks, src1 |
| 8144 | `audioSetGranular2Windows(uint8_t sampleIdx, const float* f0, const float* f1, int n)` | Any 8 windows (MODE_SLICER: its slices shortened, its cuts moved), fractions of the sample. | audioIsGranular2Ready, granMarks, src1 |

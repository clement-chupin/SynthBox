# src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)

src/audio_engine.cpp, lines 4061-7323, 239 functions.

> The owner: "un mode s'inspirant du teenage engineering ep 136 affin d'utiliser le synthé comme un mixeur audio de 2 pistes différentes" (the EP-136 K.O. Sidekick: two channels, a crossfader, FX), with two devices plugged in: the codec's left ADC on input 1, its right on input 2 (codec_es8388_dual()), each a mono channel: its 3-band kill EQ (two-pole splits at 250 Hz / 2.5 kHz, ramped), its DJ filter (a Chamberlin SVF: low-pass left of the centre, high-pass right, off at the centre), its volume; then a constant-power crossfader (a momentary cut from the joystick / the keys overrides it). Mixed before the master FX, as MICRO's monitor (the master volume too).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (49), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (33), [src/felucca_host.c](./src_felucca_host_c.md) (28), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (14), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (8), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (7), [src/serum_dsp.inc](./src_serum_dsp_inc.md) (7), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (7), [src/acoustic_dsp.inc](./src_acoustic_dsp_inc.md) (7), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (5), [src/smp_import.cpp](./src_smp_import_cpp.md) (5), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (3)

Called from: [src/audio_engine.h](./src_audio_engine_h.md) (110), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (82), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (54), [src/modes/hpcal.inc](./src_modes_hpcal_inc.md) (52), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (44), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (44), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (29), [src/modes/duo.inc](./src_modes_duo_inc.md) (28), [src/modes/micro.inc](./src_modes_micro_inc.md) (28), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (27), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (24), [src/project.inc](./src_project_inc.md) (21)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4061 | `duoBlock(const int16_t *in, int frames)` |  | load |
| 4160 | `audioDuoShiftBegin()` | ---- the time shift's UI side (src/modes/duo.inc) ---- | heap_caps_malloc |
| 4176 | `audioDuoShiftEnd()` | DUO's exit: off, then (a block later on the board) the rings back to the heap | free, vTaskDelay |
| 4184 | `audioDuoShiftMode(int c, uint8_t mode)` |  | load |
| 4185 | `audioDuoShiftTake(int c, int16_t *out, int n)` | the recorded input, to the card | load |
| 4194 | `audioDuoShiftRoom(int c)` | the read ring's room (0 while a seek is pending) | load |
| 4199 | `audioDuoShiftFill(int c)` | the samples read back, not played yet (a seek pending: none) | load |
| 4204 | `audioDuoShiftPut(int c, const int16_t *s, int n)` |  | load |
| 4211 | `audioDuoShiftSeek(int c)` | the read ring emptied |  |
| 4212 | `audioDuoShiftGaps(int c)` |  | load |
| 4213 | `audioDuoShiftLost(int c)` | (the recording's share of the gaps) | load |
| 4214 | `audioDuoSet(bool on)` |  |  |
| 4215 | `audioDuoChannel(int c, float vol, float filt, uint8_t kills)` |  |  |
| 4219 | `audioDuoXfade(float pos, int8_t momentary)` |  |  |
| 4220 | `audioDuoHist(int c, float seconds, uint8_t* out, int bins)` | the last `seconds` of channel c, oldest first, `bins` columns | load |
| 4240 | `audioDuoPeak(int c)` |  | grnRecBlock |
| 4267 | `audioOutEqTestOff(bool off)` |  |  |
| 4280 | `audioSpkEqBandHz(int b)` |  |  |
| 4281 | `spkBqMake(float db, float hz, float fs)` |  |  |
| 4291 | `spkBqPeak(float db, float hz, float Q, float fs)` | a peaking band of its own Q |  |
| 4301 | `spkBqShelf(float db, float hz, bool high, float fs)` | RBJ's shelves, S = 1 |  |
| 4318 | `spkBqHp(float hz, float Q, float fs)` | RBJ's high-pass |  |
| 4326 | `outEqMake(const AudioOutEq& e, int k, float fs)` | stage k of an output's EQ (off: an identity marked off) | spkBqHp, spkBqPeak, spkBqShelf |
| 4337 | `audioOutEqSet(int which, const AudioOutEq& e)` | (the UI's thread; the audio task makes the coefficients at the next block) |  |
| 4341 | `audioOutEqAB(bool bypass)` |  |  |
| 4342 | `audioOutEqABOn()` |  | load |
| 4343 | `audioOutEqLive()` | which output's EQ plays now: 0 the speaker's, 1 the jack's | load |
| 4346 | `audioSpkCalBypass(bool on)` |  |  |
| 4347 | `audioSpkProtHpHz()` |  |  |
| 4348 | `spkBqDb(const SpkBq& q, float c1, float s1, float c2, float s2)` |  |  |
| 4353 | `audioOutEqResponseDb(int which, float hz)` | an output's own EQ at hz | outEqMake, spkBqDb |
| 4360 | `audioSpkProtResponseDb(float hz)` | the speaker's own EQ (MODE_HPCAL's fit counts it) | audioOutEqResponseDb |
| 4361 | `audioSpkEqResponseDb(const float* db, float hz)` | the speaker's whole EQ at hz (the UI's fit and its curve), the same filters | audioSpkEqBandHz, audioSpkProtResponseDb, spkBqDb, spkBqMake |
| 4371 | `audioSpkEqSet(const float* db, bool on)` |  |  |
| 4376 | `audioSpkEqSpeaker(bool speakerOn)` |  |  |
| 4382 | `eqRun(int16_t *stereo, int frames, SpkBq* bq, float (*z)[2][2],...)` | the stages n0..nst-1 that are on |  |
| 4412 | `applySpeakerEq(int16_t *stereo, int frames)` |  | audioSpkEqBandHz, eqRun, load, outEqMake, put, spkBqMake |
| 4441 | `audioMetroClick(float level, bool one)` |  |  |
| 4445 | `applyMetro(int16_t *stereo, int frames)` |  |  |
| 4466 | `audioCalTone(int kind, float hz, float dbfs)` |  |  |
| 4471 | `applyCalTone(int16_t *stereo, int frames)` |  | load |
| 4516 | `audioCalMeasurePeakDb()` |  |  |
| 4517 | `audioCalMeasureHarm(float *h2Db, float *h3Db, float *restDb)` |  |  |
| 4518 | `audioCalMeasureStart(float hz, int settleMs)` |  |  |
| 4524 | `audioCalMeasureGet(float *toneDb, float *rmsDb)` |  | load |
| 4529 | `calMeasureBlock(const int16_t *in, int frames)` | from audioInputBlock() | load |
| 4578 | `audioInputUse(bool on)` | The input processed only while something uses it (2026-12-18, measured in GENE with the bridge's "prof": ~75 us of every 1451 us block, in every mode): the U... |  |
| 4579 | `audioInputBlock(const int16_t *in, int frames)` |  | calMeasureBlock, duoBlock, grnRecBlock, grvInputPush, load, prNow |
| 4694 | `audioInputSetMonitor(float gain)` |  |  |
| 4695 | `audioInputSetGain(float g)` |  |  |
| 4696 | `audioInputSetTone(float hz)` |  |  |
| 4699 | `audioInputSetGate(float thr, float floorGain)` |  |  |
| 4703 | `audioInputSetGateAuto(float mult)` |  |  |
| 4706 | `audioInputNoiseScale(float k)` | a gain raised: the estimate raised with it; | load |
| 4707 | `audioInputNoiseFloor()` |  |  |
| 4708 | `audioInputNoise(bool gated)` |  | load |
| 4709 | `audioInputSetChannel(uint8_t ch)` |  |  |
| 4710 | `audioInputScope(int16_t *out, int n)` | the last n samples of the input, oldest first (n <= 2048) | load |
| 4716 | `audioInputPeak()` |  |  |
| 4717 | `recAlloc()` | audioInit(), before the arena (HWV2: the device's input) | heap_caps_malloc, psramMark, smpBigAlloc |
| 4729 | `audioRecStart(uint8_t ch)` |  | free, heap_caps_malloc, load |
| 4756 | `audioRecStop()` |  |  |
| 4757 | `audioRecChannels()` |  | load |
| 4758 | `audioRecSource(uint8_t src)` |  |  |
| 4779 | `recGain()` | The output recorded (REC, DJ's F4, LOOP's output; |  |
| 4783 | `stemBuild(const q15* const (&src)[MIX_COUNT][3][2])` |  | load, recGain |
| 4800 | `audioRecStemActive(uint32_t withinMs)` | the buses heard in the last withinMs | load, millis |
| 4806 | `stemWaitCall()` | until the audio task has started a render call after a change (100 ms at most) | delay, load |
| 4813 | `audioRecStemsStop()` |  | free, load, stemWaitCall |
| 4820 | `audioRecStemsStart(uint8_t mask)` | loop(): the tracks of mask written with the master from now; the tracks' count (0: none) | audioRecStemsStop, free, heap_caps_malloc, stemWaitCall |
| 4849 | `audioRecStemPeakReset()` | (the loop's start: what came before it is dropped) |  |
| 4850 | `audioRecStemBus(int i)` |  |  |
| 4851 | `audioRecStemPeak(int i)` |  | load |
| 4854 | `recOutput(const int16_t *stereo, int frames, uint32_t h, int fit)` | LOOP's source "SORTIE": the output, mono, after the master FX and the limiter (before the volume's OFF gate). | load, recGain, svf_out_f |
| 4870 | `audioRecLost()` |  | load |
| 4871 | `audioRecTakeStems(int16_t *out, int16_t *stems, int max)` | loop(): as audioRecTake(), and the tracks' samples ([frame][track]) when on | load |
| 4887 | `audioRecTake(int16_t *out, int max)` | loop(): the samples recorded since the last call (max at most) | audioRecTakeStems, grnRender |
| 4920 | `renderSerum()` | SERUM (2026-12-22, the owner: "en qualité normal, SERUM + DRUMS ou DRUMS2 saccade, alors qu'en qualité ECO ça marche"): rendered on the audio task's core alw... | mixBusScale, prNow, serumRender |
| 4930 | `renderOthers(bool serum)` |  | acousticRender, grnRender, load, machineRender, metalRender, mixBusScale, prNow, renderSerum +1 |
| 4952 | `sideRunJob()` | audio2 (the simulator: the audio task itself, at once). (felucca_host.c's part is per thread: no race) | fe_part, fe_render_voices, renderOthers |
| 4965 | `audioSideStackFree()` |  | uxTaskGetStackHighWaterMark |
| 4966 | `sideTask(void *)` |  | cpuProbeStart, load, sideRunJob, ulTaskNotifyTake |
| 4979 | `sideStart()` |  | cpuProbeStart |
| 4985 | `sideReady()` |  | load |
| 4986 | `sideKick()` |  | xTaskNotifyGive |
| 4991 | `audioSideStackFree()` |  |  |
| 4992 | `sideStart()` |  |  |
| 4993 | `sideReady()` |  | load |
| 4994 | `sideKick()` | (at once: the same steps, in turn) | sideRunJob |
| 4996 | `sideWait()` |  | load |
| 5000 | `audioFeSplitTake(char *o, int n)` | The bridge's "fesplit": the three counts since the last call, "notready busy split" |  |
| 5018 | `sideBalance(uint32_t waitCyc)` | OFF (2026-12-07, measured on HWV2 with FM1's HOWL, 8 voices): a voice costs 0.045 of a block on core 1 alone, 0.069 on core 0 alone (core 1 waiting) and 0.16... |  |
| 5026 | `audioSideVoices()` |  |  |
| 5027 | `feStart()` |  | feService, fe_active_mask, fe_part, fe_render_begin, fe_set_joy, load, sideKick, sideReady |
| 5052 | `feFinish(bool side)` |  | fe_part, fe_render_end, fe_render_stopped, fe_render_voices, load, mixBusScale, prNow, sideBalance +1 |
| 5099 | `audioFeGovernTestLoad(int pm)` | FM1 / FM2's voices under load (2026-12-07, the owner: "certains instruments de FM1 crash quand on joue plusieurs notes en même temps"; |  |
| 5103 | `audioFeVoiceMax(int part, int n)` | A part's most voices, whatever the load (GENE, 2026-12-18: FM1's bass mono, its release tail no longer a 2nd voice next to the DX7's; |  |
| 5104 | `feCapMax(int pt)` |  | load |
| 5105 | `feVoiceGovern(uint32_t us, int frames)` |  | active_voices, audioAcouCap, audioAcouMaxVoices, audioAcouSetCap, audioAcouSounding, audioMetalSounding, audioSerumCap, audioSerumMaxVoices +13 |
| 5154 | `audioFeVoiceCap(int part)` |  | fe_voice_cap_of |
| 5155 | `audioDualCoreSet(bool on)` |  |  |
| 5156 | `audioDualCore()` |  | load |
| 5157 | `audioSideActive()` | the side render is on (the load asked for it) |  |
| 5159 | `audioSideLoadTake(int *avgPm, int *maxPm)` | The second core's render, per mille of the block budget (as audioLoad() x 1000): its average and worst since the last call. |  |
| 5180 | `audioEngineRenderBlock(int16_t *stereo, int frames)` |  | abs, applyCalTone, applyMasterFx, applyMasterLimiter, applyMetro, applyOutputGate, applyPunch, applySpeakerEq +17 |
| 5375 | `punchAlloc()` | At boot (audioInit()), before the shared arena takes what's left; | heap_caps_malloc, psramMark |
| 5395 | `audioPunchPrepare()` |  |  |
| 5399 | `audioSetOutputOpen(bool open)` |  |  |
| 5400 | `audioSetOutBoostDb(float db)` |  |  |
| 5403 | `audioSetJackBoostDb(float db)` | PARAM's BOOST JACK (2026-12-02, the owner: "la sortie jack est faible par rapport à la sortie haut parleur"): more digital gain before the limiter, on top of... | audioSetOutBoostDb |
| 5404 | `audioPunchFilt(bool on)` |  |  |
| 5405 | `audioPunchSet(float loopSec, float rate, float tapeStopSec)` |  |  |
| 5409 | `audioPunchMode()` | tests: 0 off, 1 loop, 2 rate (the live history) |  |
| 5410 | `audioPunchRate()` |  |  |
| 5411 | `audioPunchLoopFrames()` |  |  |
| 5412 | `audioPunchLoopStart(float seconds)` |  | audioPunchSet |
| 5413 | `audioPunchReverseStart()` |  | audioPunchSet |
| 5414 | `audioPunchHalfSpeedStart()` |  | audioPunchSet |
| 5416 | `audioPunchTapeStopStart(float seconds)` | Multiplicative per-frame decay: the rate reaches ~1% after `seconds` ("motor spinning down"). | audioPunchSet |
| 5417 | `audioPunchStop()` |  | audioPunchSet |
| 5419 | `audioPunchCrush(int bits, int hold)` |  |  |
| 5457 | `usbAudioCardOnEvent(void *arg, esp_event_base_t base, int32_t id, void *data)` |  |  |
| 5467 | `usbAudioCardBegin()` |  | begin |
| 5472 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  | write |
| 5480 | `usbAudioCardBegin()` | Only called from i2s.c/main.cpp, both ESP32-only (i2s.c isn't part of the simulator's own build at all — see simulator/CMakeLists.txt's AMY_SOURCES) — these ... |  |
| 5481 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  |  |
| 5494 | `audioRestoreShapeFilter(SynthShape shape)` | ========================================================================== No-op stubs for the rest of audio_engine.h's surface, filled in per structure/MIGR... | set_param |
| 5505 | `audioSetFilter(float cutoffHz, float resonance)` | Live filter of the main graph (MOD2/FELU/PRESETS macros, EXP/GEN/POKEMON pots...). | audioRestoreShapeFilter, audioSetFilterFreq, set_param |
| 5512 | `audioSetAllFilters(float cutoffHz, float resonance)` | Legacy AMY-era "every synth channel" variants: the fusion engine has one main graph. | audioSetFilter |
| 5513 | `audioSetAllFiltersT(float cutoffHz, float resonance, uint8_t filterType)` |  | audioSetFilter |
| 5525 | `audioSetFilterFreq(float cutoffHz, float resonance)` | Generic, live cutoff/resonance control for the CURRENT SYNTH shape — was a pure no-op stub, confirmed as the reason "SYNTH > SAWFM: je n'arrive pas à changer... | hzToPitchUnits, set_param |
| 5557 | `audioSetFmParams(float depth, float cutoffHz, float resonance)` | SAW_FM's own DEPTH+CUTOFF pots — cutoff/resonance go through the same generic audioSetFilterFreq() path. | audioSetFilterFreq, set_param |
| 5566 | `audioSetFmDepth(float depth)` |  | set_param |
| 5578 | `audioSetReverb(float level, float liveness, float damping, float xover_hz)` | level 0..1.5 (fxList's own declared range; | set_param |
| 5592 | `audioSetChorus(float level, float lfo_freq, float depth)` | Chorus's LFO rate/depth are fixed internally (no native per-param control) — lfo_freq has no mapping; | set_param |
| 5615 | `audioSetFlangerFb(float fb)` |  |  |
| 5616 | `audioSetFlanger(float level, float lfo_freq, float depth, float max_delay...)` |  | set_param |
| 5633 | `setDelayModule(Module *m, bool &onFlag, float level, float delay_ms, flo...)` | Shared by DELAY (fxList slot 5) and RES (slot 13, audioSetResDelay() below) — same signature/units, different Module instance each, per fxList's own "the two... | set_param |
| 5644 | `audioSetDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 5647 | `audioSetResDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 5659 | `audioSetResoEcho(float level, float feedback, float damp, float wild, floa...)` | Own Delay instance (NOT TunedComb — tried first, measured directly as nearly inaudible: TunedComb's CMB_TUNE is a musical-pitch delay length, ~ms-scale at most; | set_param |
| 5690 | `audioSetDrive(float drive, float tone, float level, uint8_t type, bool on)` | type (0=Overdrive,1=Distort,2=Fuzz,3=Destrukt) only varies the pre-gain curve here — a coarser approximation than the old 4 genuinely distinct AMY algorithms... | setSvfCutoffRes |
| 5709 | `audioFxClock(float bpm)` | ---- The 4x4 grid's new FX (2026-11-16, see "Master FX chain, part 3") ---- | set_transport |
| 5717 | `audioFxStepSync(int step)` |  | set_transport |
| 5729 | `audioSetDelayType(float level, float delay_ms, float feedback, uint8_t type...)` | DELAY's types: 0 CLEAN (bright), 1 TAPE (dark, its time wobbling), 2 RESO (feedback pushed near self-oscillation, bright: RESECHO's sound). | set_param |
| 5749 | `audioSetCrush(float bits, float down, float mix, bool on)` |  |  |
| 5755 | `audioSetTape(float wow, float flutter, float age, float mix, bool on)` |  |  |
| 5760 | `audioSetTremolo(float periodSteps, float depth, uint8_t shape, uint8_t mo...)` |  |  |
| 5766 | `audioSetSlicer(float sliceSteps, uint8_t pattern, float depth, float len...)` |  |  |
| 5771 | `audioSetDuck(float periodSteps, float depth, float release, bool on)` |  |  |
| 5776 | `audioSetPhaser(float mix, float rateHz, float depth, float feedback, boo...)` |  | set_param |
| 5789 | `audioLibFxSet(int k, int rackType, const float *v, int nv, bool on)` | The FX library (main.cpp's fxList[] past RAND, 2026-12-19): rack FX module k (rack.h's MOD_*), the rack's values v[0..nv) (rack.c's units, the module's own d... | conv_blobs, conv_builtin_ir, delay, destroy_module, get, heap_caps_free, heap_caps_malloc, largest_free +5 |
| 5847 | `audioSetReso(float note, float feedback, float damp, float mix, bool on)` | RESO: a tuned resonator (the engine's TunedComb, one a channel) on the whole mix — drums and pads ring at `note`. | set_param |
| 5862 | `audioSetEqMidF(float hz)` | low/mid/high (0..4, 1.0=flat — this FX's own existing convention) converted to the module's dB-tenths units (20*log10(gain), clamped to its own declared ±15d... | set_param |
| 5865 | `audioSetEq(float low, float mid, float high)` |  | set_param |
| 5887 | `shaperDriveFromGain(float gain)` | Shared by REP and BITCRS (fxList slots 8-9) — both always called through this one function already (see their own comment in main.cpp: BITCRS is "wavefold at... |  |
| 5893 | `audioSetWavefold(float gain)` |  | set_param, shaperDriveFromGain |
| 5905 | `audioSetLadderFilter(float cutoffHz, float resonance, bool on)` |  | setSvfCutoffRes |
| 5910 | `audioSetFiltBus(float cutoffHz, float resonance, uint8_t type, bool on)` |  | setSvfCutoffRes |
| 5921 | `audioSetRingMode(uint8_t mode)` |  |  |
| 5922 | `audioSetRingmod(float freqHz, float mix, bool on)` |  | set_param |
| 5937 | `audioSetCompExtra(float releaseMs, float makeupDb)` | threshold (0.05..1, a linear fraction-of-peak) -> CMP_THRESH dB via 20*log10(). |  |
| 5938 | `audioSetCompressor(float threshold, float ratio, bool on)` |  | set_param |
| 5954 | `audioPlayDrumPad(uint8_t col, float vel)` |  | triggerPadTuned |
| 5967 | `t303WaveFromAmy(uint8_t amyWave)` | amyWave carries AMY's own wave-type ids (SINE=0, PULSE=1, SAW_DOWN=2, SAW_UP=3, TRIANGLE=4, NOISE=5, see src/amy_ids.h) — t303AmyWave() in main.cpp still ret... |  |
| 5981 | `t303ApplyParams(float cutoff, float reso, float envMod)` |  | hzToPitchUnits, set_edge_depth, set_param, t303WaveReset |
| 5998 | `audioT303Init(float cutoff, float reso, float envMod, float decay, uint...)` |  | set_param, t303ApplyParams, t303WaveFromAmy, t303WaveReset |
| 6006 | `audioT303NoteOn(uint8_t midiNote, float vel)` |  | load, millis, note_on |
| 6020 | `audioT303NoteOff(uint8_t midiNote)` |  | load, millis, note_off |
| 6029 | `audioT303AllNotesOffEngine()` | Every voice of the T303 engine off (mode switches): forgets the held count, keeps the release tail. | all_notes_off, millis |
| 6038 | `t303SetRelease(float relMs)` | The T303 envelope's release (ms) also sets how long a released voice stays allocated (VO_TAIL_MS) and how long the engine keeps rendering after the last note... | set_param |
| 6045 | `audioT303Params(float cutoff, float reso, float envMod, float decay)` |  | set_param, t303ApplyParams |
| 6051 | `audioT303SetAmpEnv(float atkMs, float sus, float relMs)` |  | set_param, t303SetRelease |
| 6059 | `audioT303SetSustain(float sustain)` |  | set_param |
| 6069 | `audioT303Joy(float x, float y)` | Same technique as audioSetPitchBend() (SYNTH's own joystick bend): ratio is a frequency multiplier (2^(semitones/12)), added live to OSC_PITCH's otherwise-un... | hzToPitchUnits, set_param |
| 6086 | `audioT303PitchBend(float ratio)` |  | set_param |
| 6097 | `t303WaveReset()` | A new wave starts from a plain one: 50 % pulse width and no PWM (the UI then applies its P2, main.cpp's t303ApplyP2()). | set_param |
| 6101 | `audioT303Wave(uint8_t amyWave)` |  | set_param, t303WaveFromAmy, t303WaveReset |
| 6108 | `audioT303Pwm(float depth)` | SQ2's P2: the PWM depth, 0 .. | set_param |
| 6115 | `audioT303Duty(float duty)` |  | set_param |
| 6158 | `audioT303SetDisto(bool on, float drv, float mix)` | Pushes the override (or reverts to depth=0's clean passthrough) into T3_SHAPE immediately, not just the flag — several of the ~15 Wavefold/WavefoldAsym call ... | set_param, shaperDriveFromGain |
| 6174 | `audioT303Wavefold(float depth)` |  | set_param, shaperDriveFromGain |
| 6199 | `audioT303WavefoldAsym(float depth)` | Genuine asymmetric distortion for TRI2/SAW2's own P2 mapping, not a relabeled symmetric fold. | set_param, shaperDriveFromGain |
| 6213 | `audioT303SetFilterType(uint8_t filterType)` |  | set_param |
| 6228 | `audioSW2Init(float cutoff, float reso, float decay, uint8_t numVoices,...)` | ---- SW2: the 303's sub-octave layers (SWF / SQF / SNF waves) ---- Two extra oscillators in the 303's own voice (T3_SUB1 = -12, T3_SUB2 = -24 semitones, buil... | set_param, t303WaveFromAmy |
| 6238 | `audioSW2Deactivate()` |  | set_param |
| 6246 | `audioSW2SetBlend(float p2)` | P2 0 -> 0.5: f-1 fades in (a = P2 * 2); | set_param |
| 6258 | `audioDrum2Hit(uint8_t padIdx, float vel, uint8_t midiNote, float decayMs)` | The sub-octaves are part of the 303's voice: its own note on/off drives them. | triggerPadTuned |
| 6263 | `audioDrum2Choke(uint8_t padIdx, uint8_t fadeMs)` | The pad's sound cut over fadeMs (MPC's charley: the hat closed at the key's release, 2026-12-18) | padsSetBlob |
| 6281 | `audioDrumLegacyNeutral(uint8_t oldPad)` |  |  |
| 6282 | `audioDrumLegacyHit(uint8_t oldPad, float vel, uint8_t note, float decayMs)` |  | triggerPadTuned |
| 6290 | `audioDrumSynthHit(uint8_t kit, uint8_t pad, float vel, uint8_t pitch, float...)` |  | triggerPadTuned |
| 6296 | `audioDrumSynthAllOff(uint8_t kit)` |  | padsSetParam |
| 6306 | `audioModularOscInit(uint8_t ch, uint8_t tableIdx)` |  | set_param |
| 6314 | `audioModularSetTable(uint8_t ch, uint8_t tableIdx)` | Same underlying param as audioModularOscInit — two names survive from the original AMY-era API (OscInit at mode-entry/preset-load, SetTable for a live mid-no... | audioModularOscInit |
| 6318 | `audioModularSetWtPos(uint8_t ch, float pos01)` |  | set_param |
| 6324 | `modRetunePitch()` |  | set_param |
| 6333 | `audioModularNoteOn(uint8_t note, float vel, float detuneSemisB)` | detuneSemisB is unused now (no osc B to detune) — kept in the signature since main.cpp's extensive existing call sites all pass it (osc B's detune amount fro... | note_on |
| 6342 | `audioModularNoteOff(uint8_t note)` |  | millis, note_off |
| 6349 | `audioModularAllNotesOff()` |  | all_notes_off, millis |
| 6356 | `audioModularSetFilter(float cutoffHz, float resonance)` |  | hzToPitchUnits, set_param |
| 6364 | `audioModularSetEnvelope(const EnvParams &env)` |  | set_param |
| 6373 | `audioModularSetPitchBend(float ratio)` |  | grnService, modRetunePitch |
| 6492 | `src1(uint8_t s1)` |  |  |
| 6493 | `srcReady(uint8_t s1)` |  | load, src1 |
| 6494 | `padSounding(int pad)` |  |  |
| 6496 | `dropBlockPeaks(SmpSource &s)` |  | free |
| 6498 | `smpAcquire(const char *path, bool normalize, int headMs, uint32_t sp...)` |  | dropBlockPeaks, load, smpCachePath |
| 6533 | `smpSetMarks(SmpSource &s, const int32_t *frames, int n)` | The frames where a source's users start playing (see SmpSource::markWant): replaces the whole set (n 0: none). | millis |
| 6546 | `syncMarks()` | Loader task: hands the changed mark sets to the bank (retried each pass while the bank defers one). | load, millis, set_marks |
| 6560 | `smpRelease(uint8_t s1)` |  | millis |
| 6569 | `nowUs()` | micros() wraps after ~71 min; SampleBank::pump() compares deadlines in 64 bits | micros |
| 6579 | `srcCacheValid(SmpSource &s)` | smpCacheValid() for a source: also keeps the file's block peaks. | dropBlockPeaks |
| 6589 | `startBankLoad(SmpSource &s)` |  | load |
| 6604 | `scanSources()` | One pass over the table: finished head loads become READY, released sources are unloaded, and the next waiting file is claimed (its cache checked, else its c... | can_unload, dropBlockPeaks, largest_free, load, millis, unload |
| 6654 | `convertStep()` | One conversion step. Drops the conversion when its source was released or MODE_USB asked for quiet. | abort, djPeaksStep, fineViewStep, load, percent, slicerStep, srcCacheValid, startBankLoad +1 |
| 6697 | `smpLoaderTask(void *)` | Card reads a pump at the raised priority when they run inline on the loader (the simulator; | begin, convertStep, djPeaksStep, fineViewStep, grnService, millis, nowUs, pump +6 |
| 6734 | `smpGain(float mul)` |  | padsSetBlob |
| 6760 | `smpPadEvent(int pad, float vel, bool release)` |  | padsSetBlob |
| 6772 | `smpSoundEnd(const SmpSource &s)` | Where a reversed key starts: the end of its sound, not of its file (the owner, 2026-11-19: "les altérations reverse ne s'entendent pas, peut-être parce que l... |  |
| 6784 | `smpPlayKey(uint8_t k, float vel, bool rev, float semis = 0.0f, float...)` | semis: the pitch (SAMPS's pads, 2026-11-19), decayMs > 0: an exponential decay (-60 dB then), gainMul: the pad's own gain | load, smpGain, smpPadEvent, smpSetMarks, smpSoundEnd, src1 |
| 6804 | `smpStopPad(int pad)` |  | padSounding, smpPadEvent |
| 6806 | `smpPlayPreview()` |  | load, smpGain, smpPadEvent, src1 |
| 6837 | `djTune(float speed)` | pitch units (1/256 semitone) |  |
| 6841 | `djSendBlob()` | The deck's PadBlob for its current state. | djTune, load, padsSetBlob, setSvfCutoffRes, smpGain, src1 |
| 6874 | `djStart()` | (Re)starts the deck's pad from g_dj.pos (or the stutter window). | djSendBlob, millis, smpPadEvent |
| 6886 | `djPos()` | The playhead: the Pads module publishes where each pad's sound is in its file once per block. | millis |
| 6894 | `djSpawnGrain()` |  | djPos, djTune, millis, random, smpGain, smpPadEvent, src1 |
| 6915 | `djService()` |  | djPos, djSpawnGrain, load, millis, padSounding, src1 |
| 6942 | `smpServiceMain()` |  | djService, load, smpPlayPreview, src1 |
| 6952 | `smpLoadInfo(uint8_t s1, float *decodedSec, uint8_t *err)` |  | load, src1 |
| 7015 | `fineRemap(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | The max of a finished view's columns over frames [c0, c1), or -1 when the view does not cover them. |  |
| 7026 | `fineRemapAvg(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | The same for the mean levels: their mean over [c0, c1) |  |
| 7036 | `fineAvgs(FineView &v)` | The columns' mean levels from their sums (a column past the file's end: what it holds) |  |
| 7042 | `finePublish(FineView &v, const uint8_t *cols, const uint8_t *avgs)` |  | load |
| 7051 | `fineViewStep()` |  | fineAvgs, finePublish, fineRemap, fineRemapAvg, load, micros, millis, src1 |
| 7151 | `djPeaksStep()` | MODE_DJ's decks whose cache has no block peaks (made before them): read them from its frames, only while no pad sounds (on the board, read during playback th... | load, micros, smpBigAlloc, src1, write |
| 7202 | `smpViewWave(uint8_t s1, float f0, float f1, uint8_t *out, int bins, u...)` | avg (2026-12-22, the owner on SLICER: "ça l'affiche comme un gros pâté"): each column's body level too, or null. | fineRemap, fineRemapAvg, load, millis, src1 |
| 7255 | `smpLoaderBusy()` |  |  |

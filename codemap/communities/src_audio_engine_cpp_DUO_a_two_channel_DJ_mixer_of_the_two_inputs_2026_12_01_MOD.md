# src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)

src/audio_engine.cpp, lines 4147-7710, 249 functions.

> The owner: "un mode s'inspirant du teenage engineering ep 136 affin d'utiliser le synthé comme un mixeur audio de 2 pistes différentes" (the EP-136 K.O. Sidekick: two channels, a crossfader, FX), with two devices plugged in: the codec's left ADC on input 1, its right on input 2 (codec_es8388_dual()), each a mono channel: its 3-band kill EQ (two-pole splits at 250 Hz / 2.5 kHz, ramped), its DJ filter (a Chamberlin SVF: low-pass left of the centre, high-pass right, off at the centre), its volume; then a constant-power crossfader (a momentary cut from the joystick / the keys overrides it). Mixed before the master FX, as MICRO's monitor (the master volume too).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (51), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (33), [src/felucca_host.c](./src_felucca_host_c.md) (28), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (15), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (8), [src/freeze.inc](./src_freeze_inc.md) (8), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (7), [src/smp_import.cpp](./src_smp_import_cpp.md) (7), [src/serum_dsp.inc](./src_serum_dsp_inc.md) (7), [src/onde_dsp.inc](./src_onde_dsp_inc.md) (7), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (7), [src/acoustic_dsp.inc](./src_acoustic_dsp_inc.md) (7)

Called from: [src/audio_engine.h](./src_audio_engine_h.md) (115), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (82), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (54), [src/modes/hpcal.inc](./src_modes_hpcal_inc.md) (52), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (46), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (44), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (29), [src/modes/duo.inc](./src_modes_duo_inc.md) (28), [src/modes/micro.inc](./src_modes_micro_inc.md) (28), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (27), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (24), [src/project.inc](./src_project_inc.md) (21)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4147 | `duoBlock(const int16_t *in, int frames)` |  | load |
| 4246 | `audioDuoShiftBegin()` | ---- the time shift's UI side (src/modes/duo.inc) ---- | heap_caps_malloc |
| 4262 | `audioDuoShiftEnd()` | DUO's exit: off, then (a block later on the board) the rings back to the heap | free, vTaskDelay |
| 4270 | `audioDuoShiftMode(int c, uint8_t mode)` |  | load |
| 4271 | `audioDuoShiftTake(int c, int16_t *out, int n)` | the recorded input, to the card | load |
| 4280 | `audioDuoShiftRoom(int c)` | the read ring's room (0 while a seek is pending) | load |
| 4285 | `audioDuoShiftFill(int c)` | the samples read back, not played yet (a seek pending: none) | load |
| 4290 | `audioDuoShiftPut(int c, const int16_t *s, int n)` |  | load |
| 4297 | `audioDuoShiftSeek(int c)` | the read ring emptied |  |
| 4298 | `audioDuoShiftGaps(int c)` |  | load |
| 4299 | `audioDuoShiftLost(int c)` | (the recording's share of the gaps) | load |
| 4300 | `audioDuoSet(bool on)` |  |  |
| 4301 | `audioDuoChannel(int c, float vol, float filt, uint8_t kills)` |  |  |
| 4305 | `audioDuoXfade(float pos, int8_t momentary)` |  |  |
| 4306 | `audioDuoHist(int c, float seconds, uint8_t* out, int bins)` | the last `seconds` of channel c, oldest first, `bins` columns | load |
| 4326 | `audioDuoPeak(int c)` |  |  |
| 4348 | `lnBlock(const int16_t *in, int frames)` |  | load, process |
| 4440 | `audioLinesSet(bool on)` |  |  |
| 4453 | `audioLinesLine(int c, float gainLin, float vol, float pan, bool mute)` | line c's digital gain (linear), its level (0..2) and balance (-1 left .. |  |
| 4461 | `audioLinesPeak(int c, bool out)` | the input after its gain (out false) or the line's output (true), since the last read |  |
| 4465 | `audioLinesClip()` | bit per line, since the last read |  |
| 4466 | `audioLinesStereo()` |  | grnRecBlock, load |
| 4493 | `audioOutEqTestOff(bool off)` |  |  |
| 4506 | `audioSpkEqBandHz(int b)` |  |  |
| 4507 | `spkBqMake(float db, float hz, float fs)` |  |  |
| 4517 | `spkBqPeak(float db, float hz, float Q, float fs)` | a peaking band of its own Q |  |
| 4527 | `spkBqShelf(float db, float hz, bool high, float fs)` | RBJ's shelves, S = 1 |  |
| 4544 | `spkBqHp(float hz, float Q, float fs)` | RBJ's high-pass |  |
| 4552 | `outEqMake(const AudioOutEq& e, int k, float fs)` | stage k of an output's EQ (off: an identity marked off) | spkBqHp, spkBqPeak, spkBqShelf |
| 4563 | `audioOutEqSet(int which, const AudioOutEq& e)` | (the UI's thread; the audio task makes the coefficients at the next block) |  |
| 4567 | `audioOutEqAB(bool bypass)` |  |  |
| 4568 | `audioOutEqABOn()` |  | load |
| 4569 | `audioOutEqLive()` | which output's EQ plays now: 0 the speaker's, 1 the jack's | load |
| 4572 | `audioSpkCalBypass(bool on)` |  |  |
| 4573 | `audioSpkProtHpHz()` |  |  |
| 4574 | `spkBqDb(const SpkBq& q, float c1, float s1, float c2, float s2)` |  |  |
| 4579 | `audioOutEqResponseDb(int which, float hz)` | an output's own EQ at hz | outEqMake, spkBqDb |
| 4586 | `audioSpkProtResponseDb(float hz)` | the speaker's own EQ (MODE_HPCAL's fit counts it) | audioOutEqResponseDb |
| 4587 | `audioSpkEqResponseDb(const float* db, float hz)` | the speaker's whole EQ at hz (the UI's fit and its curve), the same filters | audioSpkEqBandHz, audioSpkProtResponseDb, spkBqDb, spkBqMake |
| 4597 | `audioSpkEqSet(const float* db, bool on)` |  |  |
| 4602 | `audioSpkEqSpeaker(bool speakerOn)` |  |  |
| 4608 | `eqRun(int16_t *stereo, int frames, SpkBq* bq, float (*z)[2][2],...)` | the stages n0..nst-1 that are on |  |
| 4642 | `eqRunMono(int16_t *stereo, int frames, SpkBq* bq, float (*z)[2][2],...)` |  |  |
| 4668 | `applySpeakerEq(int16_t *stereo, int frames)` |  | audioSpkEqBandHz, load, outEqMake, put, run, spkBqMake |
| 4706 | `audioMetroClick(float level, bool one)` |  |  |
| 4710 | `applyMetro(int16_t *stereo, int frames)` |  | load |
| 4731 | `audioCalTone(int kind, float hz, float dbfs)` |  |  |
| 4736 | `applyCalTone(int16_t *stereo, int frames)` |  | load |
| 4781 | `audioCalMeasurePeakDb()` |  |  |
| 4782 | `audioCalMeasureHarm(float *h2Db, float *h3Db, float *restDb)` |  |  |
| 4783 | `audioCalMeasureStart(float hz, int settleMs)` |  |  |
| 4789 | `audioCalMeasureGet(float *toneDb, float *rmsDb)` |  | load |
| 4794 | `calMeasureBlock(const int16_t *in, int frames)` | from audioInputBlock() | load |
| 4843 | `audioInputUse(bool on)` | The input processed only while something uses it (2026-12-18, measured in GENE with the bridge's "prof": ~75 us of every 1451 us block, in every mode): the U... |  |
| 4844 | `audioInputBlock(const int16_t *in, int frames)` |  | calMeasureBlock, duoBlock, grnRecBlock, grvInputPush, lnBlock, load, prNow |
| 4960 | `audioInputSetMonitor(float gain)` |  |  |
| 4961 | `audioInputSetGain(float g)` |  |  |
| 4962 | `audioInputSetTone(float hz)` |  |  |
| 4965 | `audioInputSetGate(float thr, float floorGain)` |  |  |
| 4969 | `audioInputSetGateAuto(float mult)` |  |  |
| 4972 | `audioInputNoiseScale(float k)` | a gain raised: the estimate raised with it; | load |
| 4973 | `audioInputNoiseFloor()` |  |  |
| 4974 | `audioInputNoise(bool gated)` |  | load |
| 4975 | `audioInputSetChannel(uint8_t ch)` |  |  |
| 4976 | `audioInputScope(int16_t *out, int n)` | the last n samples of the input, oldest first (n <= 2048) | load |
| 4982 | `audioInputPeak()` |  |  |
| 4983 | `recAlloc()` | audioInit(), before the arena (HWV2: the device's input) | heap_caps_malloc, psramMark, smpBigAlloc |
| 4995 | `audioRecStart(uint8_t ch)` |  | free, heap_caps_malloc, load |
| 5022 | `audioRecStop()` |  |  |
| 5023 | `audioRecChannels()` |  | load |
| 5024 | `audioRecSource(uint8_t src)` |  |  |
| 5045 | `recGain()` | The output recorded (REC, DJ's F4, LOOP's output; | load |
| 5050 | `stemBuild(const q15* const (&src)[MIX_COUNT][3][2])` |  | load |
| 5067 | `audioRecStemActive(uint32_t withinMs)` | the buses heard in the last withinMs | load, millis |
| 5073 | `stemWaitCall()` | until the audio task has started a render call after a change (100 ms at most) | delay, load |
| 5080 | `audioRecStemsStop()` |  | free, load, stemWaitCall |
| 5087 | `audioRecStemsStart(uint8_t mask)` | loop(): the tracks of mask written with the master from now; the tracks' count (0: none) | audioRecStemsStop, free, heap_caps_malloc, stemWaitCall |
| 5116 | `audioRecStemPeakReset()` | (the loop's start: what came before it is dropped) |  |
| 5117 | `audioRecStemBus(int i)` |  |  |
| 5118 | `audioRecStemPeak(int i)` |  | load |
| 5121 | `recOutput(const int16_t *stereo, int frames, uint32_t h, int fit)` | LOOP's source "SORTIE": the output, mono, after the master FX and the limiter (before the volume's OFF gate). | load, recGain, svf_out_f |
| 5137 | `audioRecLost()` |  | load |
| 5138 | `audioRecTakeStems(int16_t *out, int16_t *stems, int max)` | loop(): as audioRecTake(), and the tracks' samples ([frame][track]) when on | load |
| 5154 | `audioRecTake(int16_t *out, int max)` | loop(): the samples recorded since the last call (max at most) | audioRecTakeStems, grnRender |
| 5188 | `renderSerum()` | SERUM (2026-12-22, the owner: "en qualité normal, SERUM + DRUMS ou DRUMS2 saccade, alors qu'en qualité ECO ça marche"): rendered on the audio task's core alw... | mixBusScale, ondeRender, prNow, serumRender |
| 5200 | `renderOthers(bool serum)` |  | acousticRender, grnRender, load, machineRender, metalRender, mixBusScale, prNow, renderSerum +1 |
| 5222 | `sideRunJob()` | audio2 (the simulator: the audio task itself, at once). (felucca_host.c's part is per thread: no race) | fe_part, fe_render_voices, renderOthers |
| 5235 | `audioSideStackFree()` |  | uxTaskGetStackHighWaterMark |
| 5236 | `sideTask(void *)` |  | cpuProbeStart, load, sideRunJob, ulTaskNotifyTake |
| 5249 | `sideStart()` |  | cpuProbeStart |
| 5255 | `sideReady()` |  | load |
| 5256 | `sideKick()` |  | xTaskNotifyGive |
| 5261 | `audioSideStackFree()` |  |  |
| 5262 | `sideStart()` |  |  |
| 5263 | `sideReady()` |  | load |
| 5264 | `sideKick()` | (at once: the same steps, in turn) | sideRunJob |
| 5266 | `sideWait()` |  | load |
| 5270 | `audioFeSplitTake(char *o, int n)` | The bridge's "fesplit": the three counts since the last call, "notready busy split" |  |
| 5288 | `sideBalance(uint32_t waitCyc)` | OFF (2026-12-07, measured on HWV2 with FM1's HOWL, 8 voices): a voice costs 0.045 of a block on core 1 alone, 0.069 on core 0 alone (core 1 waiting) and 0.16... |  |
| 5296 | `audioSideVoices()` |  |  |
| 5297 | `feStart()` |  | feService, fe_active_mask, fe_part, fe_render_begin, fe_set_joy, load, sideKick, sideReady |
| 5322 | `feFinish(bool side)` |  | fe_part, fe_render_end, fe_render_stopped, fe_render_voices, load, mixBusScale, prNow, sideBalance +1 |
| 5370 | `audioLoadFast()` | FM1 / FM2's voices under load (2026-12-07, the owner: "certains instruments de FM1 crash quand on joue plusieurs notes en même temps"; | load |
| 5371 | `audioFeGovernTestLoad(int pm)` |  |  |
| 5375 | `audioFeVoiceMax(int part, int n)` | A part's most voices, whatever the load (GENE, 2026-12-18: FM1's bass mono, its release tail no longer a 2nd voice next to the DX7's; |  |
| 5376 | `feCapMax(int pt)` |  | load |
| 5377 | `feVoiceGovern(uint32_t us, int frames)` |  | active_voices, audioAcouCap, audioAcouMaxVoices, audioAcouSetCap, audioAcouSounding, audioMetalSounding, audioOndeCap, audioOndeMaxVoices +17 |
| 5430 | `audioFeVoiceCap(int part)` |  | fe_voice_cap_of |
| 5431 | `audioDualCoreSet(bool on)` |  |  |
| 5432 | `audioDualCore()` |  | load |
| 5433 | `audioSideActive()` | the side render is on (the load asked for it) |  |
| 5435 | `audioSideLoadTake(int *avgPm, int *maxPm)` | The second core's render, per mille of the block budget (as audioLoad() x 1000): its average and worst since the last call. |  |
| 5468 | `mixAll(const q15 *const (*src)[2], int n)` |  |  |
| 5475 | `mixOut(int16_t *out, const int32_t *ml, const int32_t *mr, int n...)` |  |  |
| 5492 | `audioEngineRenderBlock(int16_t *stereo, int frames)` |  | abs, applyCalTone, applyMasterFx, applyMasterLimiter, applyMetro, applyOutputGate, applyPunch, applySpeakerEq +20 |
| 5706 | `punchAlloc()` | At boot (audioInit()), before the shared arena takes what's left; | heap_caps_malloc, psramMark |
| 5726 | `audioPunchPrepare()` |  |  |
| 5730 | `audioSetOutputOpen(bool open)` |  |  |
| 5731 | `audioSetOutBoostDb(float db)` |  |  |
| 5734 | `audioSetJackBoostDb(float db)` | PARAM's BOOST JACK (2026-12-02, the owner: "la sortie jack est faible par rapport à la sortie haut parleur"): more digital gain before the limiter, on top of... | audioSetOutBoostDb |
| 5735 | `audioPunchFilt(bool on)` |  |  |
| 5736 | `audioPunchSet(float loopSec, float rate, float tapeStopSec)` |  |  |
| 5740 | `audioPunchMode()` | tests: 0 off, 1 loop, 2 rate (the live history) |  |
| 5741 | `audioPunchRate()` |  |  |
| 5742 | `audioPunchLoopFrames()` |  |  |
| 5743 | `audioPunchLoopStart(float seconds)` |  | audioPunchSet |
| 5744 | `audioPunchReverseStart()` |  | audioPunchSet |
| 5745 | `audioPunchHalfSpeedStart()` |  | audioPunchSet |
| 5747 | `audioPunchTapeStopStart(float seconds)` | Multiplicative per-frame decay: the rate reaches ~1% after `seconds` ("motor spinning down"). | audioPunchSet |
| 5748 | `audioPunchStop()` |  | audioPunchSet |
| 5750 | `audioPunchCrush(int bits, int hold)` |  |  |
| 5788 | `usbAudioCardOnEvent(void *arg, esp_event_base_t base, int32_t id, void *data)` |  |  |
| 5798 | `usbAudioCardBegin()` |  | begin |
| 5803 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  | write |
| 5811 | `usbAudioCardBegin()` | Only called from i2s.c/main.cpp, both ESP32-only (i2s.c isn't part of the simulator's own build at all — see simulator/CMakeLists.txt's AMY_SOURCES) — these ... |  |
| 5812 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  |  |
| 5825 | `audioRestoreShapeFilter(SynthShape shape)` | ========================================================================== No-op stubs for the rest of audio_engine.h's surface, filled in per structure/MIGR... | set_param |
| 5836 | `audioSetFilter(float cutoffHz, float resonance)` | Live filter of the main graph (MOD2/FELU/PRESETS macros, EXP/GEN/POKEMON pots...). | audioRestoreShapeFilter, audioSetFilterFreq, set_param |
| 5843 | `audioSetAllFilters(float cutoffHz, float resonance)` | Legacy AMY-era "every synth channel" variants: the fusion engine has one main graph. | audioSetFilter |
| 5844 | `audioSetAllFiltersT(float cutoffHz, float resonance, uint8_t filterType)` |  | audioSetFilter |
| 5856 | `audioSetFilterFreq(float cutoffHz, float resonance)` | Generic, live cutoff/resonance control for the CURRENT SYNTH shape — was a pure no-op stub, confirmed as the reason "SYNTH > SAWFM: je n'arrive pas à changer... | hzToPitchUnits, set_param |
| 5888 | `audioSetFmParams(float depth, float cutoffHz, float resonance)` | SAW_FM's own DEPTH+CUTOFF pots — cutoff/resonance go through the same generic audioSetFilterFreq() path. | audioSetFilterFreq, set_param |
| 5897 | `audioSetFmDepth(float depth)` |  | set_param |
| 5909 | `audioSetReverb(float level, float liveness, float damping, float xover_hz)` | level 0..1.5 (fxList's own declared range; | set_param |
| 5923 | `audioSetChorus(float level, float lfo_freq, float depth)` | Chorus's LFO rate/depth are fixed internally (no native per-param control) — lfo_freq has no mapping; | set_param |
| 5946 | `audioSetFlangerFb(float fb)` |  |  |
| 5947 | `audioSetFlanger(float level, float lfo_freq, float depth, float max_delay...)` |  | set_param |
| 5964 | `setDelayModule(Module *m, bool &onFlag, float level, float delay_ms, flo...)` | Shared by DELAY (fxList slot 5) and RES (slot 13, audioSetResDelay() below) — same signature/units, different Module instance each, per fxList's own "the two... | set_param |
| 5975 | `audioSetDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 5978 | `audioSetResDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 5990 | `audioSetResoEcho(float level, float feedback, float damp, float wild, floa...)` | Own Delay instance (NOT TunedComb — tried first, measured directly as nearly inaudible: TunedComb's CMB_TUNE is a musical-pitch delay length, ~ms-scale at most; | set_param |
| 6021 | `audioSetDrive(float drive, float tone, float level, uint8_t type, bool on)` | type (0=Overdrive,1=Distort,2=Fuzz,3=Destrukt) only varies the pre-gain curve here — a coarser approximation than the old 4 genuinely distinct AMY algorithms... | setSvfCutoffRes |
| 6040 | `audioFxClock(float bpm)` | ---- The 4x4 grid's new FX (2026-11-16, see "Master FX chain, part 3") ---- | set_transport |
| 6048 | `audioFxStepSync(int step)` |  | set_transport |
| 6060 | `audioSetDelayType(float level, float delay_ms, float feedback, uint8_t type...)` | DELAY's types: 0 CLEAN (bright), 1 TAPE (dark, its time wobbling), 2 RESO (feedback pushed near self-oscillation, bright: RESECHO's sound). | set_param |
| 6080 | `audioSetCrush(float bits, float down, float mix, bool on)` |  |  |
| 6086 | `audioSetTape(float wow, float flutter, float age, float mix, bool on)` |  |  |
| 6091 | `audioSetTremolo(float periodSteps, float depth, uint8_t shape, uint8_t mo...)` |  |  |
| 6097 | `audioSetSlicer(float sliceSteps, uint8_t pattern, float depth, float len...)` |  |  |
| 6102 | `audioSetDuck(float periodSteps, float depth, float release, bool on)` |  |  |
| 6107 | `audioSetPhaser(float mix, float rateHz, float depth, float feedback, boo...)` |  | set_param |
| 6120 | `audioLibFxSet(int k, int rackType, const float *v, int nv, bool on)` | The FX library (main.cpp's fxList[] past RAND, 2026-12-19): rack FX module k (rack.h's MOD_*), the rack's values v[0..nv) (rack.c's units, the module's own d... | audioFrzGiveBack, conv_blobs, conv_builtin_ir, delay, destroy_module, get, heap_caps_free, heap_caps_malloc +6 |
| 6180 | `audioSetReso(float note, float feedback, float damp, float mix, bool on)` | RESO: a tuned resonator (the engine's TunedComb, one a channel) on the whole mix — drums and pads ring at `note`. | set_param |
| 6195 | `audioSetEqMidF(float hz)` | low/mid/high (0..4, 1.0=flat — this FX's own existing convention) converted to the module's dB-tenths units (20*log10(gain), clamped to its own declared ±15d... | set_param |
| 6198 | `audioSetEq(float low, float mid, float high)` |  | set_param |
| 6220 | `shaperDriveFromGain(float gain)` | Shared by REP and BITCRS (fxList slots 8-9) — both always called through this one function already (see their own comment in main.cpp: BITCRS is "wavefold at... |  |
| 6226 | `audioSetWavefold(float gain)` |  | set_param, shaperDriveFromGain |
| 6238 | `audioSetLadderFilter(float cutoffHz, float resonance, bool on)` |  | setSvfCutoffRes |
| 6243 | `audioSetFiltBus(float cutoffHz, float resonance, uint8_t type, bool on)` |  | setSvfCutoffRes |
| 6254 | `audioSetRingMode(uint8_t mode)` |  |  |
| 6255 | `audioSetRingmod(float freqHz, float mix, bool on)` |  | set_param |
| 6270 | `audioSetCompExtra(float releaseMs, float makeupDb)` | threshold (0.05..1, a linear fraction-of-peak) -> CMP_THRESH dB via 20*log10(). |  |
| 6271 | `audioSetCompressor(float threshold, float ratio, bool on)` |  | set_param |
| 6287 | `audioPlayDrumPad(uint8_t col, float vel)` |  | triggerPadTuned |
| 6300 | `t303WaveFromAmy(uint8_t amyWave)` | amyWave carries AMY's own wave-type ids (SINE=0, PULSE=1, SAW_DOWN=2, SAW_UP=3, TRIANGLE=4, NOISE=5, see src/amy_ids.h) — t303AmyWave() in main.cpp still ret... |  |
| 6314 | `t303ApplyParams(float cutoff, float reso, float envMod)` |  | hzToPitchUnits, set_edge_depth, set_param, t303WaveReset |
| 6331 | `audioT303Init(float cutoff, float reso, float envMod, float decay, uint...)` |  | set_param, t303ApplyParams, t303WaveFromAmy, t303WaveReset |
| 6339 | `audioT303NoteOn(uint8_t midiNote, float vel)` |  | load, millis, note_on |
| 6353 | `audioT303NoteOff(uint8_t midiNote)` |  | load, millis, note_off |
| 6362 | `audioT303AllNotesOffEngine()` | Every voice of the T303 engine off (mode switches): forgets the held count, keeps the release tail. | all_notes_off, millis |
| 6371 | `t303SetRelease(float relMs)` | The T303 envelope's release (ms) also sets how long a released voice stays allocated (VO_TAIL_MS) and how long the engine keeps rendering after the last note... | set_param |
| 6378 | `audioT303Params(float cutoff, float reso, float envMod, float decay)` |  | set_param, t303ApplyParams |
| 6384 | `audioT303SetAmpEnv(float atkMs, float sus, float relMs)` |  | set_param, t303SetRelease |
| 6392 | `audioT303SetSustain(float sustain)` |  | set_param |
| 6402 | `audioT303Joy(float x, float y)` | Same technique as audioSetPitchBend() (SYNTH's own joystick bend): ratio is a frequency multiplier (2^(semitones/12)), added live to OSC_PITCH's otherwise-un... | hzToPitchUnits, set_param |
| 6419 | `audioT303PitchBend(float ratio)` |  | set_param |
| 6430 | `t303WaveReset()` | A new wave starts from a plain one: 50 % pulse width and no PWM (the UI then applies its P2, main.cpp's t303ApplyP2()). | set_param |
| 6434 | `audioT303Wave(uint8_t amyWave)` |  | set_param, t303WaveFromAmy, t303WaveReset |
| 6441 | `audioT303Pwm(float depth)` | SQ2's P2: the PWM depth, 0 .. | set_param |
| 6448 | `audioT303Duty(float duty)` |  | set_param |
| 6491 | `audioT303SetDisto(bool on, float drv, float mix)` | Pushes the override (or reverts to depth=0's clean passthrough) into T3_SHAPE immediately, not just the flag — several of the ~15 Wavefold/WavefoldAsym call ... | set_param, shaperDriveFromGain |
| 6507 | `audioT303Wavefold(float depth)` |  | set_param, shaperDriveFromGain |
| 6532 | `audioT303WavefoldAsym(float depth)` | Genuine asymmetric distortion for TRI2/SAW2's own P2 mapping, not a relabeled symmetric fold. | set_param, shaperDriveFromGain |
| 6546 | `audioT303SetFilterType(uint8_t filterType)` |  | set_param |
| 6561 | `audioSW2Init(float cutoff, float reso, float decay, uint8_t numVoices,...)` | ---- SW2: the 303's sub-octave layers (SWF / SQF / SNF waves) ---- Two extra oscillators in the 303's own voice (T3_SUB1 = -12, T3_SUB2 = -24 semitones, buil... | set_param, t303WaveFromAmy |
| 6571 | `audioSW2Deactivate()` |  | set_param |
| 6579 | `audioSW2SetBlend(float p2)` | P2 0 -> 0.5: f-1 fades in (a = P2 * 2); | set_param |
| 6591 | `audioDrum2Hit(uint8_t padIdx, float vel, uint8_t midiNote, float decayMs)` | The sub-octaves are part of the 303's voice: its own note on/off drives them. | triggerPadTuned |
| 6596 | `audioDrum2Choke(uint8_t padIdx, uint8_t fadeMs)` | The pad's sound cut over fadeMs (MPC's charley: the hat closed at the key's release, 2026-12-18) | padsSetBlob |
| 6614 | `audioDrumLegacyNeutral(uint8_t oldPad)` |  |  |
| 6615 | `audioDrumLegacyHit(uint8_t oldPad, float vel, uint8_t note, float decayMs)` |  | triggerPadTuned |
| 6623 | `audioDrumSynthHit(uint8_t kit, uint8_t pad, float vel, uint8_t pitch, float...)` |  | triggerPadTuned |
| 6629 | `audioDrumSynthAllOff(uint8_t kit)` |  | padsSetParam |
| 6639 | `audioModularOscInit(uint8_t ch, uint8_t tableIdx)` |  | set_param |
| 6647 | `audioModularSetTable(uint8_t ch, uint8_t tableIdx)` | Same underlying param as audioModularOscInit — two names survive from the original AMY-era API (OscInit at mode-entry/preset-load, SetTable for a live mid-no... | audioModularOscInit |
| 6651 | `audioModularSetWtPos(uint8_t ch, float pos01)` |  | set_param |
| 6657 | `modRetunePitch()` |  | set_param |
| 6666 | `audioModularNoteOn(uint8_t note, float vel, float detuneSemisB)` | detuneSemisB is unused now (no osc B to detune) — kept in the signature since main.cpp's extensive existing call sites all pass it (osc B's detune amount fro... | note_on |
| 6675 | `audioModularNoteOff(uint8_t note)` |  | millis, note_off |
| 6682 | `audioModularAllNotesOff()` |  | all_notes_off, millis |
| 6689 | `audioModularSetFilter(float cutoffHz, float resonance)` |  | hzToPitchUnits, set_param |
| 6697 | `audioModularSetEnvelope(const EnvParams &env)` |  | set_param |
| 6706 | `audioModularSetPitchBend(float ratio)` |  | grnService, modRetunePitch |
| 6831 | `src1(uint8_t s1)` |  |  |
| 6832 | `srcReady(uint8_t s1)` |  | load, src1 |
| 6833 | `padSounding(int pad)` |  |  |
| 6835 | `dropBlockPeaks(SmpSource &s)` |  | free |
| 6837 | `smpAcquire(const char *path, bool normalize, int headMs, uint32_t sp...)` |  | dropBlockPeaks, load, millis, smpCachePath |
| 6877 | `smpSetMarks(SmpSource &s, const int32_t *frames, int n)` | The frames where a source's users start playing (see SmpSource::markWant): replaces the whole set (n 0: none). | millis |
| 6890 | `syncMarks()` | Loader task: hands the changed mark sets to the bank (retried each pass while the bank defers one). | load, millis, set_marks |
| 6904 | `smpRelease(uint8_t s1)` |  | millis |
| 6913 | `nowUs()` | micros() wraps after ~71 min; SampleBank::pump() compares deadlines in 64 bits | micros |
| 6923 | `srcCacheValid(SmpSource &s)` | smpCacheValid() for a source: also keeps the file's block peaks. | dropBlockPeaks |
| 6933 | `startBankLoad(SmpSource &s)` |  | load |
| 6952 | `scanSources()` | One pass over the table: finished head loads become READY, released sources are unloaded, and the next waiting file is claimed (its cache checked, else its c... | can_unload, dropBlockPeaks, largest_free, load, millis, recWavBusy, unload |
| 7037 | `convertStep()` | One conversion step. Drops the conversion when its source was released or MODE_USB asked for quiet. | abort, djPeaksStep, fineViewStep, load, percent, recWavBusy, slicerStep, srcCacheValid +2 |
| 7083 | `smpLoaderTask(void *)` |  | begin, convertStep, djPeaksStep, fineViewStep, grnService, millis, nowUs, pump +6 |
| 7121 | `smpGain(float mul)` |  | padsSetBlob |
| 7147 | `smpPadEvent(int pad, float vel, bool release)` |  | padsSetBlob |
| 7159 | `smpSoundEnd(const SmpSource &s)` | Where a reversed key starts: the end of its sound, not of its file (the owner, 2026-11-19: "les altérations reverse ne s'entendent pas, peut-être parce que l... |  |
| 7171 | `smpPlayKey(uint8_t k, float vel, bool rev, float semis = 0.0f, float...)` | semis: the pitch (SAMPS's pads, 2026-11-19), decayMs > 0: an exponential decay (-60 dB then), gainMul: the pad's own gain | load, smpGain, smpPadEvent, smpSetMarks, smpSoundEnd, src1 |
| 7191 | `smpStopPad(int pad)` |  | padSounding, smpPadEvent |
| 7193 | `smpPlayPreview()` |  | load, smpGain, smpPadEvent, src1 |
| 7224 | `djTune(float speed)` | pitch units (1/256 semitone) |  |
| 7228 | `djSendBlob()` | The deck's PadBlob for its current state. | djTune, load, padsSetBlob, setSvfCutoffRes, smpGain, src1 |
| 7261 | `djStart()` | (Re)starts the deck's pad from g_dj.pos (or the stutter window). | djSendBlob, millis, smpPadEvent |
| 7273 | `djPos()` | The playhead: the Pads module publishes where each pad's sound is in its file once per block. | millis |
| 7281 | `djSpawnGrain()` |  | djPos, djTune, millis, random, smpGain, smpPadEvent, src1 |
| 7302 | `djService()` |  | djPos, djSpawnGrain, load, millis, padSounding, src1 |
| 7329 | `smpServiceMain()` |  | djService, load, smpPlayPreview, src1 |
| 7339 | `smpLoadInfo(uint8_t s1, float *decodedSec, uint8_t *err)` |  | load, src1 |
| 7402 | `fineRemap(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | The max of a finished view's columns over frames [c0, c1), or -1 when the view does not cover them. |  |
| 7413 | `fineRemapAvg(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | The same for the mean levels: their mean over [c0, c1) |  |
| 7423 | `fineAvgs(FineView &v)` | The columns' mean levels from their sums (a column past the file's end: what it holds) |  |
| 7429 | `finePublish(FineView &v, const uint8_t *cols, const uint8_t *avgs)` |  | load |
| 7438 | `fineViewStep()` |  | fineAvgs, finePublish, fineRemap, fineRemapAvg, load, micros, millis, src1 |
| 7538 | `djPeaksStep()` | MODE_DJ's decks whose cache has no block peaks (made before them): read them from its frames, only while no pad sounds (on the board, read during playback th... | load, micros, smpBigAlloc, src1, write |
| 7589 | `smpViewWave(uint8_t s1, float f0, float f1, uint8_t *out, int bins, u...)` | avg (2026-12-22, the owner on SLICER: "ça l'affiche comme un gros pâté"): each column's body level too, or null. | fineRemap, fineRemapAvg, load, millis, src1 |
| 7642 | `smpLoaderBusy()` |  |  |

# src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)

src/audio_engine.cpp, lines 3641-6176, 193 functions.

> The owner: "un mode s'inspirant du teenage engineering ep 136 affin d'utiliser le synthé comme un mixeur audio de 2 pistes différentes" (the EP-136 K.O. Sidekick: two channels, a crossfader, FX), with two devices plugged in: the codec's left ADC on input 1, its right on input 2 (codec_es8388_dual()), each a mono channel: its 3-band kill EQ (two-pole splits at 250 Hz / 2.5 kHz, ramped), its DJ filter (a Chamberlin SVF: low-pass left of the centre, high-pass right, off at the centre), its volume; then a constant-power crossfader (a momentary cut from the joystick / the keys overrides it). Mixed before the master FX, as MICRO's monitor (the master volume too).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (39), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (30), [src/felucca_host.c](./src_felucca_host_c.md) (24), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (12), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (7), [engine/modules/sampler_modules.cpp](./engine_modules_sampler_modules_cpp.md) (6), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (5), [src/smp_import.cpp](./src_smp_import_cpp.md) (5), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (4), [src/cpu_probe.cpp](./src_cpu_probe_cpp.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (1)

Called from: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (81), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (55), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (54), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (48), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (44), [src/modes/duo.inc](./src_modes_duo_inc.md) (28), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (26), [src/modes/micro.inc](./src_modes_micro_inc.md) (23), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (21), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (20), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (18), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (12)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3641 | `duoBlock(const int16_t *in, int frames)` |  | load |
| 3740 | `audioDuoShiftBegin()` | ---- the time shift's UI side (src/modes/duo.inc) ---- | heap_caps_malloc |
| 3756 | `audioDuoShiftEnd()` | DUO's exit: off, then (a block later on the board) the rings back to the heap | free, vTaskDelay |
| 3764 | `audioDuoShiftMode(int c, uint8_t mode)` |  | load |
| 3765 | `audioDuoShiftTake(int c, int16_t *out, int n)` | the recorded input, to the card | load |
| 3774 | `audioDuoShiftRoom(int c)` | the read ring's room (0 while a seek is pending) | load |
| 3779 | `audioDuoShiftFill(int c)` | the samples read back, not played yet (a seek pending: none) | load |
| 3784 | `audioDuoShiftPut(int c, const int16_t *s, int n)` |  | load |
| 3791 | `audioDuoShiftSeek(int c)` | the read ring emptied |  |
| 3792 | `audioDuoShiftGaps(int c)` |  | load |
| 3793 | `audioDuoShiftLost(int c)` | (the recording's share of the gaps) | load |
| 3794 | `audioDuoSet(bool on)` |  |  |
| 3795 | `audioDuoChannel(int c, float vol, float filt, uint8_t kills)` |  |  |
| 3799 | `audioDuoXfade(float pos, int8_t momentary)` |  |  |
| 3800 | `audioDuoHist(int c, float seconds, uint8_t* out, int bins)` | the last `seconds` of channel c, oldest first, `bins` columns | load |
| 3820 | `audioDuoPeak(int c)` |  | grnRecBlock |
| 3823 | `audioInputBlock(const int16_t *in, int frames)` |  | duoBlock, grnRecBlock, load, prNow |
| 3907 | `audioInputSetMonitor(float gain)` |  |  |
| 3908 | `audioInputSetGain(float g)` |  |  |
| 3909 | `audioInputSetTone(float hz)` |  |  |
| 3912 | `audioInputSetGate(float thr, float floorGain)` |  |  |
| 3916 | `audioInputSetGateAuto(float mult)` |  |  |
| 3919 | `audioInputNoiseScale(float k)` | a gain raised: the estimate raised with it; | load |
| 3920 | `audioInputNoiseFloor()` |  |  |
| 3921 | `audioInputNoise(bool gated)` |  | load |
| 3922 | `audioInputSetChannel(uint8_t ch)` |  |  |
| 3923 | `audioInputScope(int16_t *out, int n)` | the last n samples of the input, oldest first (n <= 2048) | load |
| 3929 | `audioInputPeak()` |  |  |
| 3930 | `recAlloc()` | audioInit(), before the arena (HWV2: the device's input) | heap_caps_malloc, psramMark, smpBigAlloc |
| 3942 | `audioRecStart()` |  | heap_caps_malloc, load |
| 3955 | `audioRecStop()` |  |  |
| 3956 | `audioRecSource(uint8_t src)` |  |  |
| 3958 | `recOutput(const int16_t *stereo, int frames)` | LOOP's source "SORTIE": the output, mono, after the master FX and the limiter (before the volume's OFF gate) | load |
| 3969 | `audioRecLost()` |  | load |
| 3970 | `audioRecTake(int16_t *out, int max)` | loop(): the samples recorded since the last call (max at most) | grnRender, load |
| 4007 | `renderOthers()` |  | grnRender, machineRender, metalRender, mixBusScale, sirenRender |
| 4021 | `sideRunJob()` | audio2 (the simulator: the audio task itself, at once). (felucca_host.c's part is per thread: no race) | fe_part, fe_render_voices, renderOthers |
| 4034 | `audioSideStackFree()` |  | uxTaskGetStackHighWaterMark |
| 4035 | `sideTask(void *)` |  | cpuProbeStart, load, sideRunJob, ulTaskNotifyTake |
| 4048 | `sideStart()` |  | cpuProbeStart |
| 4054 | `sideReady()` |  | load |
| 4055 | `sideKick()` |  | xTaskNotifyGive |
| 4060 | `audioSideStackFree()` |  |  |
| 4061 | `sideStart()` |  |  |
| 4062 | `sideReady()` |  | load |
| 4063 | `sideKick()` | (at once: the same steps, in turn) | sideRunJob |
| 4065 | `sideWait()` |  | load |
| 4069 | `audioFeSplitTake(char *o, int n)` | The bridge's "fesplit": the three counts since the last call, "notready busy split" |  |
| 4087 | `sideBalance(uint32_t waitCyc)` | OFF (2026-12-07, measured on HWV2 with FM1's HOWL, 8 voices): a voice costs 0.045 of a block on core 1 alone, 0.069 on core 0 alone (core 1 waiting) and 0.16... |  |
| 4095 | `audioSideVoices()` |  |  |
| 4096 | `feStart()` |  | feService, fe_active_mask, fe_part, fe_render_begin, fe_set_joy, load, sideKick, sideReady |
| 4121 | `feFinish(bool side)` |  | fe_part, fe_render_end, fe_render_stopped, fe_render_voices, load, mixBusScale, prNow, sideBalance +1 |
| 4173 | `audioFeGovernTestLoad(int pm)` | FM1 / FM2's voices under load (2026-12-07, the owner: "certains instruments de FM1 crash quand on joue plusieurs notes en même temps"; |  |
| 4174 | `feVoiceGovern(uint32_t us, int frames)` |  | fe_part, fe_set_voice_cap, fe_voice_cap, fe_voices_active, load, millis |
| 4204 | `audioFeVoiceCap(int part)` |  | fe_voice_cap_of |
| 4205 | `audioDualCoreSet(bool on)` |  |  |
| 4206 | `audioDualCore()` |  | load |
| 4207 | `audioSideActive()` | the side render is on (the load asked for it) |  |
| 4209 | `audioSideLoadTake(int *avgPm, int *maxPm)` | The second core's render, per mille of the block budget (as audioLoad() x 1000): its average and worst since the last call. |  |
| 4227 | `strumAnyOn()` |  |  |
| 4231 | `audioEngineRenderBlock(int16_t *stereo, int frames)` |  | abs, applyMasterFx, applyMasterLimiter, applyOutputGate, applyPunch, feFinish, feStart, feVoiceGovern +16 |
| 4357 | `punchAlloc()` | At boot (audioInit()), before the shared arena takes what's left; | heap_caps_malloc, psramMark |
| 4377 | `audioPunchPrepare()` |  |  |
| 4381 | `audioSetOutputOpen(bool open)` |  |  |
| 4382 | `audioSetOutBoostDb(float db)` |  |  |
| 4385 | `audioSetJackBoostDb(float db)` | PARAM's BOOST JACK (2026-12-02, the owner: "la sortie jack est faible par rapport à la sortie haut parleur"): more digital gain before the limiter, on top of... | audioSetOutBoostDb |
| 4386 | `audioPunchFilt(bool on)` |  |  |
| 4387 | `audioPunchSet(float loopSec, float rate, float tapeStopSec)` |  |  |
| 4391 | `audioPunchMode()` | tests: 0 off, 1 loop, 2 rate (the live history) |  |
| 4392 | `audioPunchRate()` |  |  |
| 4393 | `audioPunchLoopFrames()` |  |  |
| 4394 | `audioPunchLoopStart(float seconds)` |  | audioPunchSet |
| 4395 | `audioPunchReverseStart()` |  | audioPunchSet |
| 4396 | `audioPunchHalfSpeedStart()` |  | audioPunchSet |
| 4398 | `audioPunchTapeStopStart(float seconds)` | Multiplicative per-frame decay: the rate reaches ~1% after `seconds` ("motor spinning down"). | audioPunchSet |
| 4399 | `audioPunchStop()` |  | audioPunchSet |
| 4401 | `audioPunchCrush(int bits, int hold)` |  |  |
| 4439 | `usbAudioCardOnEvent(void *arg, esp_event_base_t base, int32_t id, void *data)` |  |  |
| 4449 | `usbAudioCardBegin()` |  | begin |
| 4454 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  | write |
| 4462 | `usbAudioCardBegin()` | Only called from i2s.c/main.cpp, both ESP32-only (i2s.c isn't part of the simulator's own build at all — see simulator/CMakeLists.txt's AMY_SOURCES) — these ... |  |
| 4463 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  |  |
| 4476 | `audioRestoreShapeFilter(SynthShape shape)` | ========================================================================== No-op stubs for the rest of audio_engine.h's surface, filled in per structure/MIGR... | set_param |
| 4487 | `audioSetFilter(float cutoffHz, float resonance)` | Live filter of the main graph (MOD2/FELU/PRESETS macros, EXP/GEN/POKEMON pots...). | audioRestoreShapeFilter, audioSetFilterFreq, set_param |
| 4494 | `audioSetAllFilters(float cutoffHz, float resonance)` | Legacy AMY-era "every synth channel" variants: the fusion engine has one main graph. | audioSetFilter |
| 4495 | `audioSetAllFiltersT(float cutoffHz, float resonance, uint8_t filterType)` |  | audioSetFilter |
| 4507 | `audioSetFilterFreq(float cutoffHz, float resonance)` | Generic, live cutoff/resonance control for the CURRENT SYNTH shape — was a pure no-op stub, confirmed as the reason "SYNTH > SAWFM: je n'arrive pas à changer... | hzToPitchUnits, set_param |
| 4539 | `audioSetFmParams(float depth, float cutoffHz, float resonance)` | SAW_FM's own DEPTH+CUTOFF pots — cutoff/resonance go through the same generic audioSetFilterFreq() path. | audioSetFilterFreq, set_param |
| 4548 | `audioSetFmDepth(float depth)` |  | set_param |
| 4560 | `audioSetReverb(float level, float liveness, float damping, float xover_hz)` | level 0..1.5 (fxList's own declared range; | set_param |
| 4574 | `audioSetChorus(float level, float lfo_freq, float depth)` | Chorus's LFO rate/depth are fixed internally (no native per-param control) — lfo_freq has no mapping; | set_param |
| 4597 | `audioSetFlangerFb(float fb)` |  |  |
| 4598 | `audioSetFlanger(float level, float lfo_freq, float depth, float max_delay...)` |  | set_param |
| 4615 | `setDelayModule(Module *m, bool &onFlag, float level, float delay_ms, flo...)` | Shared by DELAY (fxList slot 5) and RES (slot 13, audioSetResDelay() below) — same signature/units, different Module instance each, per fxList's own "the two... | set_param |
| 4626 | `audioSetDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 4629 | `audioSetResDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 4641 | `audioSetResoEcho(float level, float feedback, float damp, float wild, floa...)` | Own Delay instance (NOT TunedComb — tried first, measured directly as nearly inaudible: TunedComb's CMB_TUNE is a musical-pitch delay length, ~ms-scale at most; | set_param |
| 4672 | `audioSetDrive(float drive, float tone, float level, uint8_t type, bool on)` | type (0=Overdrive,1=Distort,2=Fuzz,3=Destrukt) only varies the pre-gain curve here — a coarser approximation than the old 4 genuinely distinct AMY algorithms... | setSvfCutoffRes |
| 4687 | `audioFxClock(float bpm)` |  |  |
| 4688 | `audioFxStepSync(int step)` |  |  |
| 4692 | `audioSetDelayType(float level, float delay_ms, float feedback, uint8_t type...)` | DELAY's types: 0 CLEAN (bright), 1 TAPE (dark, its time wobbling), 2 RESO (feedback pushed near self-oscillation, bright: RESECHO's sound). | set_param |
| 4707 | `audioSetCrush(float bits, float down, float mix, bool on)` |  |  |
| 4713 | `audioSetTape(float wow, float flutter, float age, float mix, bool on)` |  |  |
| 4718 | `audioSetTremolo(float periodSteps, float depth, uint8_t shape, uint8_t mo...)` |  |  |
| 4724 | `audioSetSlicer(float sliceSteps, uint8_t pattern, float depth, float len...)` |  |  |
| 4729 | `audioSetDuck(float periodSteps, float depth, float release, bool on)` |  |  |
| 4734 | `audioSetPhaser(float mix, float rateHz, float depth, float feedback, boo...)` |  | set_param |
| 4745 | `audioSetReso(float note, float feedback, float damp, float mix, bool on)` | RESO: a tuned resonator (the engine's TunedComb, one a channel) on the whole mix — drums and pads ring at `note`. | set_param |
| 4760 | `audioSetEqMidF(float hz)` | low/mid/high (0..4, 1.0=flat — this FX's own existing convention) converted to the module's dB-tenths units (20*log10(gain), clamped to its own declared ±15d... | set_param |
| 4763 | `audioSetEq(float low, float mid, float high)` |  | set_param |
| 4785 | `shaperDriveFromGain(float gain)` | Shared by REP and BITCRS (fxList slots 8-9) — both always called through this one function already (see their own comment in main.cpp: BITCRS is "wavefold at... |  |
| 4791 | `audioSetWavefold(float gain)` |  | set_param, shaperDriveFromGain |
| 4803 | `audioSetLadderFilter(float cutoffHz, float resonance, bool on)` |  | setSvfCutoffRes |
| 4808 | `audioSetFiltBus(float cutoffHz, float resonance, uint8_t type, bool on)` |  | setSvfCutoffRes |
| 4819 | `audioSetRingMode(uint8_t mode)` |  |  |
| 4820 | `audioSetRingmod(float freqHz, float mix, bool on)` |  | set_param |
| 4835 | `audioSetCompExtra(float releaseMs, float makeupDb)` | threshold (0.05..1, a linear fraction-of-peak) -> CMP_THRESH dB via 20*log10(). |  |
| 4836 | `audioSetCompressor(float threshold, float ratio, bool on)` |  | set_param |
| 4852 | `audioPlayDrumPad(uint8_t col, float vel)` |  | triggerPadTuned |
| 4865 | `t303WaveFromAmy(uint8_t amyWave)` | amyWave carries AMY's own wave-type ids (SINE=0, PULSE=1, SAW_DOWN=2, SAW_UP=3, TRIANGLE=4, NOISE=5, see src/amy_ids.h) — t303AmyWave() in main.cpp still ret... |  |
| 4879 | `t303ApplyParams(float cutoff, float reso, float envMod)` |  | hzToPitchUnits, set_edge_depth, set_param, t303WaveReset |
| 4896 | `audioT303Init(float cutoff, float reso, float envMod, float decay, uint...)` |  | set_param, t303ApplyParams, t303WaveFromAmy, t303WaveReset |
| 4904 | `audioT303NoteOn(uint8_t midiNote, float vel)` |  | load, millis, note_on |
| 4918 | `audioT303NoteOff(uint8_t midiNote)` |  | load, millis, note_off |
| 4927 | `audioT303AllNotesOffEngine()` | Every voice of the T303 engine off (mode switches): forgets the held count, keeps the release tail. | all_notes_off, millis |
| 4936 | `t303SetRelease(float relMs)` | The T303 envelope's release (ms) also sets how long a released voice stays allocated (VO_TAIL_MS) and how long the engine keeps rendering after the last note... | set_param |
| 4943 | `audioT303Params(float cutoff, float reso, float envMod, float decay)` |  | set_param, t303ApplyParams |
| 4949 | `audioT303SetAmpEnv(float atkMs, float sus, float relMs)` |  | set_param, t303SetRelease |
| 4958 | `audioI303SetAmpEnv(float atkMs, float sus, float decMs, float relMs)` | I303 shares this same T303 voice (see its own comment) rather than a dedicated 6-voice graph — decMs folded into ENV_DECAY, same as audioT303Params. | set_param, t303SetRelease |
| 4966 | `audioT303SetSustain(float sustain)` |  | set_param |
| 4976 | `audioT303Joy(float x, float y)` | Same technique as audioSetPitchBend() (SYNTH's own joystick bend): ratio is a frequency multiplier (2^(semitones/12)), added live to OSC_PITCH's otherwise-un... | hzToPitchUnits, set_param |
| 4993 | `audioT303PitchBend(float ratio)` |  | set_param |
| 5004 | `t303WaveReset()` | A new wave starts from a plain one: 50 % pulse width and no PWM (the UI then applies its P2, main.cpp's t303ApplyP2()). | set_param |
| 5008 | `audioT303Wave(uint8_t amyWave)` |  | set_param, t303WaveFromAmy, t303WaveReset |
| 5015 | `audioT303Pwm(float depth)` | SQ2's P2: the PWM depth, 0 .. | set_param |
| 5026 | `audioI303Init(float cutoff, float reso, float envMod, float decay, uint...)` | Poly 6-voice I303 is not implemented — this engine's own T303 voice is kT303Voices=2, shared with 303S/303S2/SS2/GEST/GROOVE/DRUM2's T303 lane; | audioT303Init |
| 5030 | `audioT303Duty(float duty)` |  | set_param |
| 5073 | `audioT303SetDisto(bool on, float drv, float mix)` | Pushes the override (or reverts to depth=0's clean passthrough) into T3_SHAPE immediately, not just the flag — several of the ~15 Wavefold/WavefoldAsym call ... | set_param, shaperDriveFromGain |
| 5089 | `audioT303Wavefold(float depth)` |  | set_param, shaperDriveFromGain |
| 5114 | `audioT303WavefoldAsym(float depth)` | Genuine asymmetric distortion for TRI2/SAW2's own P2 mapping, not a relabeled symmetric fold. | set_param, shaperDriveFromGain |
| 5128 | `audioT303SetFilterType(uint8_t filterType)` |  | set_param |
| 5143 | `audioSW2Init(float cutoff, float reso, float decay, uint8_t numVoices,...)` | ---- SW2: the 303's sub-octave layers (SWF / SQF / SNF waves) ---- Two extra oscillators in the 303's own voice (T3_SUB1 = -12, T3_SUB2 = -24 semitones, buil... | set_param, t303WaveFromAmy |
| 5153 | `audioSW2Deactivate()` |  | set_param |
| 5161 | `audioSW2SetBlend(float p2)` | P2 0 -> 0.5: f-1 fades in (a = P2 * 2); | set_param |
| 5173 | `audioDrum2Hit(uint8_t padIdx, float vel, uint8_t midiNote, float decayMs)` | The sub-octaves are part of the 303's voice: its own note on/off drives them. | triggerPadTuned |
| 5190 | `audioDrumLegacyNeutral(uint8_t oldPad)` |  |  |
| 5191 | `audioDrumLegacyHit(uint8_t oldPad, float vel, uint8_t note, float decayMs)` |  | triggerPadTuned |
| 5199 | `audioDrumSynthHit(uint8_t kit, uint8_t pad, float vel, uint8_t pitch, float...)` |  | triggerPadTuned |
| 5205 | `audioDrumSynthAllOff(uint8_t kit)` |  | padsSetParam |
| 5215 | `audioModularOscInit(uint8_t ch, uint8_t tableIdx)` |  | set_param |
| 5223 | `audioModularSetTable(uint8_t ch, uint8_t tableIdx)` | Same underlying param as audioModularOscInit — two names survive from the original AMY-era API (OscInit at mode-entry/preset-load, SetTable for a live mid-no... | audioModularOscInit |
| 5227 | `audioModularSetWtPos(uint8_t ch, float pos01)` |  | set_param |
| 5233 | `modRetunePitch()` |  | set_param |
| 5242 | `audioModularNoteOn(uint8_t note, float vel, float detuneSemisB)` | detuneSemisB is unused now (no osc B to detune) — kept in the signature since main.cpp's extensive existing call sites all pass it (osc B's detune amount fro... | note_on |
| 5251 | `audioModularNoteOff(uint8_t note)` |  | millis, note_off |
| 5258 | `audioModularAllNotesOff()` |  | all_notes_off, millis |
| 5265 | `audioModularSetFilter(float cutoffHz, float resonance)` |  | hzToPitchUnits, set_param |
| 5273 | `audioModularSetEnvelope(const EnvParams &env)` |  | set_param |
| 5282 | `audioModularSetPitchBend(float ratio)` |  | grnService, modRetunePitch |
| 5400 | `src1(uint8_t s1)` |  |  |
| 5401 | `srcReady(uint8_t s1)` |  | load, src1 |
| 5402 | `padSounding(int pad)` |  | pads_playing |
| 5404 | `dropBlockPeaks(SmpSource &s)` |  | free |
| 5406 | `smpAcquire(const char *path, bool normalize, int headMs, uint32_t sp...)` |  | dropBlockPeaks, load, smpCachePath |
| 5441 | `smpSetMarks(SmpSource &s, const int32_t *frames, int n)` | The frames where a source's users start playing (see SmpSource::markWant): replaces the whole set (n 0: none). | millis |
| 5454 | `syncMarks()` | Loader task: hands the changed mark sets to the bank (retried each pass while the bank defers one). | load, millis, set_marks |
| 5468 | `smpRelease(uint8_t s1)` |  | millis |
| 5477 | `nowUs()` | micros() wraps after ~71 min; SampleBank::pump() compares deadlines in 64 bits | micros |
| 5487 | `srcCacheValid(SmpSource &s)` | smpCacheValid() for a source: also keeps the file's block peaks. | dropBlockPeaks |
| 5496 | `startBankLoad(SmpSource &s)` |  | load |
| 5511 | `scanSources()` | One pass over the table: finished head loads become READY, released sources are unloaded, and the next waiting file is claimed (its cache checked, else its c... | can_unload, dropBlockPeaks, largest_free, load, millis, unload |
| 5561 | `convertStep()` | One conversion step. Drops the conversion when its source was released or MODE_USB asked for quiet. | abort, djPeaksStep, fineViewStep, load, slicerStep, srcCacheValid, startBankLoad, step |
| 5603 | `smpLoaderTask(void *)` | Card reads a pump at the raised priority when they run inline on the loader (the simulator; | begin, convertStep, djPeaksStep, fineViewStep, grnService, millis, nowUs, pads_playing +7 |
| 5640 | `smpGain(float mul)` |  | padsSetBlob |
| 5666 | `smpPadEvent(int pad, float vel, bool release)` |  | padsSetBlob |
| 5678 | `smpSoundEnd(const SmpSource &s)` | Where a reversed key starts: the end of its sound, not of its file (the owner, 2026-11-19: "les altérations reverse ne s'entendent pas, peut-être parce que l... |  |
| 5690 | `smpPlayKey(uint8_t k, float vel, bool rev, float semis = 0.0f, float...)` | semis: the pitch (SAMPS's pads, 2026-11-19), decayMs > 0: an exponential decay (-60 dB then), gainMul: the pad's own gain | load, smpGain, smpPadEvent, smpSetMarks, smpSoundEnd, src1 |
| 5710 | `smpStopPad(int pad)` |  | padSounding, smpPadEvent |
| 5712 | `smpPlayPreview()` |  | load, smpGain, smpPadEvent, src1 |
| 5743 | `djTune(float speed)` | pitch units (1/256 semitone) |  |
| 5747 | `djSendBlob()` | The deck's PadBlob for its current state. | djTune, load, padsSetBlob, setSvfCutoffRes, smpGain, src1 |
| 5780 | `djStart()` | (Re)starts the deck's pad from g_dj.pos (or the stutter window). | djSendBlob, millis, smpPadEvent |
| 5792 | `djPos()` | The playhead: the Pads module publishes where each pad's sound is in its file once per block. | millis, pads_position |
| 5800 | `djSpawnGrain()` |  | djPos, djTune, millis, random, smpGain, smpPadEvent, src1 |
| 5821 | `djService()` |  | djPos, djSpawnGrain, load, millis, padSounding, src1 |
| 5848 | `smpServiceMain()` |  | djService, load, smpPlayPreview, src1 |
| 5858 | `smpLoadInfo(uint8_t s1, float *decodedSec, uint8_t *err)` |  | load, src1 |
| 5918 | `fineRemap(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | The max of a finished view's columns over frames [c0, c1), or -1 when the view does not cover them. |  |
| 5928 | `finePublish(FineView &v, const uint8_t *cols)` |  | load |
| 5936 | `fineViewStep()` |  | finePublish, fineRemap, load, micros, millis, pads_playing, src1 |
| 6030 | `djPeaksStep()` | MODE_DJ's decks whose cache has no block peaks (made before them): read them from its frames, only while no pad sounds (on the board, read during playback th... | load, micros, pads_playing, smpBigAlloc, src1, write |
| 6077 | `smpViewWave(uint8_t s1, float f0, float f1, uint8_t *out, int bins)` |  | fineRemap, load, millis, src1 |
| 6127 | `smpLoaderBusy()` |  |  |

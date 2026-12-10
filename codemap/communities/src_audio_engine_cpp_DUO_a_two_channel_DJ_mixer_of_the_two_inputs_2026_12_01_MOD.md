# src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)

src/audio_engine.cpp, lines 3682-6223, 193 functions.

> The owner: "un mode s'inspirant du teenage engineering ep 136 affin d'utiliser le synthé comme un mixeur audio de 2 pistes différentes" (the EP-136 K.O. Sidekick: two channels, a crossfader, FX), with two devices plugged in: the codec's left ADC on input 1, its right on input 2 (codec_es8388_dual()), each a mono channel: its 3-band kill EQ (two-pole splits at 250 Hz / 2.5 kHz, ramped), its DJ filter (a Chamberlin SVF: low-pass left of the centre, high-pass right, off at the centre), its volume; then a constant-power crossfader (a momentary cut from the joystick / the keys overrides it). Mixed before the master FX, as MICRO's monitor (the master volume too).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (39), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (30), [src/felucca_host.c](./src_felucca_host_c.md) (24), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (12), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (7), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (5), [src/smp_import.cpp](./src_smp_import_cpp.md) (5), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (4), [src/cpu_probe.cpp](./src_cpu_probe_cpp.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (1), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (1)

Called from: [src/audio_engine.h](./src_audio_engine_h.md) (84), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (81), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (55), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (54), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (48), [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](./src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) (44), [src/modes/duo.inc](./src_modes_duo_inc.md) (28), [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (26), [src/modes/micro.inc](./src_modes_micro_inc.md) (23), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (21), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (20), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (18)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3682 | `duoBlock(const int16_t *in, int frames)` |  | load |
| 3781 | `audioDuoShiftBegin()` | ---- the time shift's UI side (src/modes/duo.inc) ---- | heap_caps_malloc |
| 3797 | `audioDuoShiftEnd()` | DUO's exit: off, then (a block later on the board) the rings back to the heap | free, vTaskDelay |
| 3805 | `audioDuoShiftMode(int c, uint8_t mode)` |  | load |
| 3806 | `audioDuoShiftTake(int c, int16_t *out, int n)` | the recorded input, to the card | load |
| 3815 | `audioDuoShiftRoom(int c)` | the read ring's room (0 while a seek is pending) | load |
| 3820 | `audioDuoShiftFill(int c)` | the samples read back, not played yet (a seek pending: none) | load |
| 3825 | `audioDuoShiftPut(int c, const int16_t *s, int n)` |  | load |
| 3832 | `audioDuoShiftSeek(int c)` | the read ring emptied |  |
| 3833 | `audioDuoShiftGaps(int c)` |  | load |
| 3834 | `audioDuoShiftLost(int c)` | (the recording's share of the gaps) | load |
| 3835 | `audioDuoSet(bool on)` |  |  |
| 3836 | `audioDuoChannel(int c, float vol, float filt, uint8_t kills)` |  |  |
| 3840 | `audioDuoXfade(float pos, int8_t momentary)` |  |  |
| 3841 | `audioDuoHist(int c, float seconds, uint8_t* out, int bins)` | the last `seconds` of channel c, oldest first, `bins` columns | load |
| 3861 | `audioDuoPeak(int c)` |  | grnRecBlock |
| 3864 | `audioInputBlock(const int16_t *in, int frames)` |  | duoBlock, grnRecBlock, load, prNow |
| 3948 | `audioInputSetMonitor(float gain)` |  |  |
| 3949 | `audioInputSetGain(float g)` |  |  |
| 3950 | `audioInputSetTone(float hz)` |  |  |
| 3953 | `audioInputSetGate(float thr, float floorGain)` |  |  |
| 3957 | `audioInputSetGateAuto(float mult)` |  |  |
| 3960 | `audioInputNoiseScale(float k)` | a gain raised: the estimate raised with it; | load |
| 3961 | `audioInputNoiseFloor()` |  |  |
| 3962 | `audioInputNoise(bool gated)` |  | load |
| 3963 | `audioInputSetChannel(uint8_t ch)` |  |  |
| 3964 | `audioInputScope(int16_t *out, int n)` | the last n samples of the input, oldest first (n <= 2048) | load |
| 3970 | `audioInputPeak()` |  |  |
| 3971 | `recAlloc()` | audioInit(), before the arena (HWV2: the device's input) | heap_caps_malloc, psramMark, smpBigAlloc |
| 3983 | `audioRecStart()` |  | heap_caps_malloc, load |
| 3996 | `audioRecStop()` |  |  |
| 3997 | `audioRecSource(uint8_t src)` |  |  |
| 3999 | `recOutput(const int16_t *stereo, int frames)` | LOOP's source "SORTIE": the output, mono, after the master FX and the limiter (before the volume's OFF gate) | load |
| 4010 | `audioRecLost()` |  | load |
| 4011 | `audioRecTake(int16_t *out, int max)` | loop(): the samples recorded since the last call (max at most) | grnRender, load |
| 4048 | `renderOthers()` |  | grnRender, load, machineRender, metalRender, mixBusScale, sirenRender |
| 4063 | `sideRunJob()` | audio2 (the simulator: the audio task itself, at once). (felucca_host.c's part is per thread: no race) | fe_part, fe_render_voices, renderOthers |
| 4076 | `audioSideStackFree()` |  | uxTaskGetStackHighWaterMark |
| 4077 | `sideTask(void *)` |  | cpuProbeStart, load, sideRunJob, ulTaskNotifyTake |
| 4090 | `sideStart()` |  | cpuProbeStart |
| 4096 | `sideReady()` |  | load |
| 4097 | `sideKick()` |  | xTaskNotifyGive |
| 4102 | `audioSideStackFree()` |  |  |
| 4103 | `sideStart()` |  |  |
| 4104 | `sideReady()` |  | load |
| 4105 | `sideKick()` | (at once: the same steps, in turn) | sideRunJob |
| 4107 | `sideWait()` |  | load |
| 4111 | `audioFeSplitTake(char *o, int n)` | The bridge's "fesplit": the three counts since the last call, "notready busy split" |  |
| 4129 | `sideBalance(uint32_t waitCyc)` | OFF (2026-12-07, measured on HWV2 with FM1's HOWL, 8 voices): a voice costs 0.045 of a block on core 1 alone, 0.069 on core 0 alone (core 1 waiting) and 0.16... |  |
| 4137 | `audioSideVoices()` |  |  |
| 4138 | `feStart()` |  | feService, fe_active_mask, fe_part, fe_render_begin, fe_set_joy, load, sideKick, sideReady |
| 4163 | `feFinish(bool side)` |  | fe_part, fe_render_end, fe_render_stopped, fe_render_voices, load, mixBusScale, prNow, sideBalance +1 |
| 4215 | `audioFeGovernTestLoad(int pm)` | FM1 / FM2's voices under load (2026-12-07, the owner: "certains instruments de FM1 crash quand on joue plusieurs notes en même temps"; |  |
| 4216 | `feVoiceGovern(uint32_t us, int frames)` |  | fe_part, fe_set_voice_cap, fe_voice_cap, fe_voices_active, load, millis |
| 4246 | `audioFeVoiceCap(int part)` |  | fe_voice_cap_of |
| 4247 | `audioDualCoreSet(bool on)` |  |  |
| 4248 | `audioDualCore()` |  | load |
| 4249 | `audioSideActive()` | the side render is on (the load asked for it) |  |
| 4251 | `audioSideLoadTake(int *avgPm, int *maxPm)` | The second core's render, per mille of the block budget (as audioLoad() x 1000): its average and worst since the last call. |  |
| 4269 | `strumAnyOn()` |  |  |
| 4273 | `audioEngineRenderBlock(int16_t *stereo, int frames)` |  | abs, applyMasterFx, applyMasterLimiter, applyOutputGate, applyPunch, feFinish, feStart, feVoiceGovern +15 |
| 4399 | `punchAlloc()` | At boot (audioInit()), before the shared arena takes what's left; | heap_caps_malloc, psramMark |
| 4419 | `audioPunchPrepare()` |  |  |
| 4423 | `audioSetOutputOpen(bool open)` |  |  |
| 4424 | `audioSetOutBoostDb(float db)` |  |  |
| 4427 | `audioSetJackBoostDb(float db)` | PARAM's BOOST JACK (2026-12-02, the owner: "la sortie jack est faible par rapport à la sortie haut parleur"): more digital gain before the limiter, on top of... | audioSetOutBoostDb |
| 4428 | `audioPunchFilt(bool on)` |  |  |
| 4429 | `audioPunchSet(float loopSec, float rate, float tapeStopSec)` |  |  |
| 4433 | `audioPunchMode()` | tests: 0 off, 1 loop, 2 rate (the live history) |  |
| 4434 | `audioPunchRate()` |  |  |
| 4435 | `audioPunchLoopFrames()` |  |  |
| 4436 | `audioPunchLoopStart(float seconds)` |  | audioPunchSet |
| 4437 | `audioPunchReverseStart()` |  | audioPunchSet |
| 4438 | `audioPunchHalfSpeedStart()` |  | audioPunchSet |
| 4440 | `audioPunchTapeStopStart(float seconds)` | Multiplicative per-frame decay: the rate reaches ~1% after `seconds` ("motor spinning down"). | audioPunchSet |
| 4441 | `audioPunchStop()` |  | audioPunchSet |
| 4443 | `audioPunchCrush(int bits, int hold)` |  |  |
| 4481 | `usbAudioCardOnEvent(void *arg, esp_event_base_t base, int32_t id, void *data)` |  |  |
| 4491 | `usbAudioCardBegin()` |  | begin |
| 4496 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  | write |
| 4504 | `usbAudioCardBegin()` | Only called from i2s.c/main.cpp, both ESP32-only (i2s.c isn't part of the simulator's own build at all — see simulator/CMakeLists.txt's AMY_SOURCES) — these ... |  |
| 4505 | `usbAudioCardTick(const int16_t *stereoBlock, int frames)` |  |  |
| 4518 | `audioRestoreShapeFilter(SynthShape shape)` | ========================================================================== No-op stubs for the rest of audio_engine.h's surface, filled in per structure/MIGR... | set_param |
| 4529 | `audioSetFilter(float cutoffHz, float resonance)` | Live filter of the main graph (MOD2/FELU/PRESETS macros, EXP/GEN/POKEMON pots...). | audioRestoreShapeFilter, audioSetFilterFreq, set_param |
| 4536 | `audioSetAllFilters(float cutoffHz, float resonance)` | Legacy AMY-era "every synth channel" variants: the fusion engine has one main graph. | audioSetFilter |
| 4537 | `audioSetAllFiltersT(float cutoffHz, float resonance, uint8_t filterType)` |  | audioSetFilter |
| 4549 | `audioSetFilterFreq(float cutoffHz, float resonance)` | Generic, live cutoff/resonance control for the CURRENT SYNTH shape — was a pure no-op stub, confirmed as the reason "SYNTH > SAWFM: je n'arrive pas à changer... | hzToPitchUnits, set_param |
| 4581 | `audioSetFmParams(float depth, float cutoffHz, float resonance)` | SAW_FM's own DEPTH+CUTOFF pots — cutoff/resonance go through the same generic audioSetFilterFreq() path. | audioSetFilterFreq, set_param |
| 4590 | `audioSetFmDepth(float depth)` |  | set_param |
| 4602 | `audioSetReverb(float level, float liveness, float damping, float xover_hz)` | level 0..1.5 (fxList's own declared range; | set_param |
| 4616 | `audioSetChorus(float level, float lfo_freq, float depth)` | Chorus's LFO rate/depth are fixed internally (no native per-param control) — lfo_freq has no mapping; | set_param |
| 4639 | `audioSetFlangerFb(float fb)` |  |  |
| 4640 | `audioSetFlanger(float level, float lfo_freq, float depth, float max_delay...)` |  | set_param |
| 4657 | `setDelayModule(Module *m, bool &onFlag, float level, float delay_ms, flo...)` | Shared by DELAY (fxList slot 5) and RES (slot 13, audioSetResDelay() below) — same signature/units, different Module instance each, per fxList's own "the two... | set_param |
| 4668 | `audioSetDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 4671 | `audioSetResDelay(float level, float delay_ms, float feedback, float filter...)` |  | setDelayModule |
| 4683 | `audioSetResoEcho(float level, float feedback, float damp, float wild, floa...)` | Own Delay instance (NOT TunedComb — tried first, measured directly as nearly inaudible: TunedComb's CMB_TUNE is a musical-pitch delay length, ~ms-scale at most; | set_param |
| 4714 | `audioSetDrive(float drive, float tone, float level, uint8_t type, bool on)` | type (0=Overdrive,1=Distort,2=Fuzz,3=Destrukt) only varies the pre-gain curve here — a coarser approximation than the old 4 genuinely distinct AMY algorithms... | setSvfCutoffRes |
| 4729 | `audioFxClock(float bpm)` |  |  |
| 4730 | `audioFxStepSync(int step)` |  |  |
| 4734 | `audioSetDelayType(float level, float delay_ms, float feedback, uint8_t type...)` | DELAY's types: 0 CLEAN (bright), 1 TAPE (dark, its time wobbling), 2 RESO (feedback pushed near self-oscillation, bright: RESECHO's sound). | set_param |
| 4754 | `audioSetCrush(float bits, float down, float mix, bool on)` |  |  |
| 4760 | `audioSetTape(float wow, float flutter, float age, float mix, bool on)` |  |  |
| 4765 | `audioSetTremolo(float periodSteps, float depth, uint8_t shape, uint8_t mo...)` |  |  |
| 4771 | `audioSetSlicer(float sliceSteps, uint8_t pattern, float depth, float len...)` |  |  |
| 4776 | `audioSetDuck(float periodSteps, float depth, float release, bool on)` |  |  |
| 4781 | `audioSetPhaser(float mix, float rateHz, float depth, float feedback, boo...)` |  | set_param |
| 4792 | `audioSetReso(float note, float feedback, float damp, float mix, bool on)` | RESO: a tuned resonator (the engine's TunedComb, one a channel) on the whole mix — drums and pads ring at `note`. | set_param |
| 4807 | `audioSetEqMidF(float hz)` | low/mid/high (0..4, 1.0=flat — this FX's own existing convention) converted to the module's dB-tenths units (20*log10(gain), clamped to its own declared ±15d... | set_param |
| 4810 | `audioSetEq(float low, float mid, float high)` |  | set_param |
| 4832 | `shaperDriveFromGain(float gain)` | Shared by REP and BITCRS (fxList slots 8-9) — both always called through this one function already (see their own comment in main.cpp: BITCRS is "wavefold at... |  |
| 4838 | `audioSetWavefold(float gain)` |  | set_param, shaperDriveFromGain |
| 4850 | `audioSetLadderFilter(float cutoffHz, float resonance, bool on)` |  | setSvfCutoffRes |
| 4855 | `audioSetFiltBus(float cutoffHz, float resonance, uint8_t type, bool on)` |  | setSvfCutoffRes |
| 4866 | `audioSetRingMode(uint8_t mode)` |  |  |
| 4867 | `audioSetRingmod(float freqHz, float mix, bool on)` |  | set_param |
| 4882 | `audioSetCompExtra(float releaseMs, float makeupDb)` | threshold (0.05..1, a linear fraction-of-peak) -> CMP_THRESH dB via 20*log10(). |  |
| 4883 | `audioSetCompressor(float threshold, float ratio, bool on)` |  | set_param |
| 4899 | `audioPlayDrumPad(uint8_t col, float vel)` |  | triggerPadTuned |
| 4912 | `t303WaveFromAmy(uint8_t amyWave)` | amyWave carries AMY's own wave-type ids (SINE=0, PULSE=1, SAW_DOWN=2, SAW_UP=3, TRIANGLE=4, NOISE=5, see src/amy_ids.h) — t303AmyWave() in main.cpp still ret... |  |
| 4926 | `t303ApplyParams(float cutoff, float reso, float envMod)` |  | hzToPitchUnits, set_edge_depth, set_param, t303WaveReset |
| 4943 | `audioT303Init(float cutoff, float reso, float envMod, float decay, uint...)` |  | set_param, t303ApplyParams, t303WaveFromAmy, t303WaveReset |
| 4951 | `audioT303NoteOn(uint8_t midiNote, float vel)` |  | load, millis, note_on |
| 4965 | `audioT303NoteOff(uint8_t midiNote)` |  | load, millis, note_off |
| 4974 | `audioT303AllNotesOffEngine()` | Every voice of the T303 engine off (mode switches): forgets the held count, keeps the release tail. | all_notes_off, millis |
| 4983 | `t303SetRelease(float relMs)` | The T303 envelope's release (ms) also sets how long a released voice stays allocated (VO_TAIL_MS) and how long the engine keeps rendering after the last note... | set_param |
| 4990 | `audioT303Params(float cutoff, float reso, float envMod, float decay)` |  | set_param, t303ApplyParams |
| 4996 | `audioT303SetAmpEnv(float atkMs, float sus, float relMs)` |  | set_param, t303SetRelease |
| 5005 | `audioI303SetAmpEnv(float atkMs, float sus, float decMs, float relMs)` | I303 shares this same T303 voice (see its own comment) rather than a dedicated 6-voice graph — decMs folded into ENV_DECAY, same as audioT303Params. | set_param, t303SetRelease |
| 5013 | `audioT303SetSustain(float sustain)` |  | set_param |
| 5023 | `audioT303Joy(float x, float y)` | Same technique as audioSetPitchBend() (SYNTH's own joystick bend): ratio is a frequency multiplier (2^(semitones/12)), added live to OSC_PITCH's otherwise-un... | hzToPitchUnits, set_param |
| 5040 | `audioT303PitchBend(float ratio)` |  | set_param |
| 5051 | `t303WaveReset()` | A new wave starts from a plain one: 50 % pulse width and no PWM (the UI then applies its P2, main.cpp's t303ApplyP2()). | set_param |
| 5055 | `audioT303Wave(uint8_t amyWave)` |  | set_param, t303WaveFromAmy, t303WaveReset |
| 5062 | `audioT303Pwm(float depth)` | SQ2's P2: the PWM depth, 0 .. | set_param |
| 5073 | `audioI303Init(float cutoff, float reso, float envMod, float decay, uint...)` | Poly 6-voice I303 is not implemented — this engine's own T303 voice is kT303Voices=2, shared with 303S/303S2/SS2/GEST/GROOVE/DRUM2's T303 lane; | audioT303Init |
| 5077 | `audioT303Duty(float duty)` |  | set_param |
| 5120 | `audioT303SetDisto(bool on, float drv, float mix)` | Pushes the override (or reverts to depth=0's clean passthrough) into T3_SHAPE immediately, not just the flag — several of the ~15 Wavefold/WavefoldAsym call ... | set_param, shaperDriveFromGain |
| 5136 | `audioT303Wavefold(float depth)` |  | set_param, shaperDriveFromGain |
| 5161 | `audioT303WavefoldAsym(float depth)` | Genuine asymmetric distortion for TRI2/SAW2's own P2 mapping, not a relabeled symmetric fold. | set_param, shaperDriveFromGain |
| 5175 | `audioT303SetFilterType(uint8_t filterType)` |  | set_param |
| 5190 | `audioSW2Init(float cutoff, float reso, float decay, uint8_t numVoices,...)` | ---- SW2: the 303's sub-octave layers (SWF / SQF / SNF waves) ---- Two extra oscillators in the 303's own voice (T3_SUB1 = -12, T3_SUB2 = -24 semitones, buil... | set_param, t303WaveFromAmy |
| 5200 | `audioSW2Deactivate()` |  | set_param |
| 5208 | `audioSW2SetBlend(float p2)` | P2 0 -> 0.5: f-1 fades in (a = P2 * 2); | set_param |
| 5220 | `audioDrum2Hit(uint8_t padIdx, float vel, uint8_t midiNote, float decayMs)` | The sub-octaves are part of the 303's voice: its own note on/off drives them. | triggerPadTuned |
| 5237 | `audioDrumLegacyNeutral(uint8_t oldPad)` |  |  |
| 5238 | `audioDrumLegacyHit(uint8_t oldPad, float vel, uint8_t note, float decayMs)` |  | triggerPadTuned |
| 5246 | `audioDrumSynthHit(uint8_t kit, uint8_t pad, float vel, uint8_t pitch, float...)` |  | triggerPadTuned |
| 5252 | `audioDrumSynthAllOff(uint8_t kit)` |  | padsSetParam |
| 5262 | `audioModularOscInit(uint8_t ch, uint8_t tableIdx)` |  | set_param |
| 5270 | `audioModularSetTable(uint8_t ch, uint8_t tableIdx)` | Same underlying param as audioModularOscInit — two names survive from the original AMY-era API (OscInit at mode-entry/preset-load, SetTable for a live mid-no... | audioModularOscInit |
| 5274 | `audioModularSetWtPos(uint8_t ch, float pos01)` |  | set_param |
| 5280 | `modRetunePitch()` |  | set_param |
| 5289 | `audioModularNoteOn(uint8_t note, float vel, float detuneSemisB)` | detuneSemisB is unused now (no osc B to detune) — kept in the signature since main.cpp's extensive existing call sites all pass it (osc B's detune amount fro... | note_on |
| 5298 | `audioModularNoteOff(uint8_t note)` |  | millis, note_off |
| 5305 | `audioModularAllNotesOff()` |  | all_notes_off, millis |
| 5312 | `audioModularSetFilter(float cutoffHz, float resonance)` |  | hzToPitchUnits, set_param |
| 5320 | `audioModularSetEnvelope(const EnvParams &env)` |  | set_param |
| 5329 | `audioModularSetPitchBend(float ratio)` |  | grnService, modRetunePitch |
| 5447 | `src1(uint8_t s1)` |  |  |
| 5448 | `srcReady(uint8_t s1)` |  | load, src1 |
| 5449 | `padSounding(int pad)` |  |  |
| 5451 | `dropBlockPeaks(SmpSource &s)` |  | free |
| 5453 | `smpAcquire(const char *path, bool normalize, int headMs, uint32_t sp...)` |  | dropBlockPeaks, load, smpCachePath |
| 5488 | `smpSetMarks(SmpSource &s, const int32_t *frames, int n)` | The frames where a source's users start playing (see SmpSource::markWant): replaces the whole set (n 0: none). | millis |
| 5501 | `syncMarks()` | Loader task: hands the changed mark sets to the bank (retried each pass while the bank defers one). | load, millis, set_marks |
| 5515 | `smpRelease(uint8_t s1)` |  | millis |
| 5524 | `nowUs()` | micros() wraps after ~71 min; SampleBank::pump() compares deadlines in 64 bits | micros |
| 5534 | `srcCacheValid(SmpSource &s)` | smpCacheValid() for a source: also keeps the file's block peaks. | dropBlockPeaks |
| 5543 | `startBankLoad(SmpSource &s)` |  | load |
| 5558 | `scanSources()` | One pass over the table: finished head loads become READY, released sources are unloaded, and the next waiting file is claimed (its cache checked, else its c... | can_unload, dropBlockPeaks, largest_free, load, millis, unload |
| 5608 | `convertStep()` | One conversion step. Drops the conversion when its source was released or MODE_USB asked for quiet. | abort, djPeaksStep, fineViewStep, load, slicerStep, srcCacheValid, startBankLoad, step |
| 5650 | `smpLoaderTask(void *)` | Card reads a pump at the raised priority when they run inline on the loader (the simulator; | begin, convertStep, djPeaksStep, fineViewStep, grnService, millis, nowUs, pump +6 |
| 5687 | `smpGain(float mul)` |  | padsSetBlob |
| 5713 | `smpPadEvent(int pad, float vel, bool release)` |  | padsSetBlob |
| 5725 | `smpSoundEnd(const SmpSource &s)` | Where a reversed key starts: the end of its sound, not of its file (the owner, 2026-11-19: "les altérations reverse ne s'entendent pas, peut-être parce que l... |  |
| 5737 | `smpPlayKey(uint8_t k, float vel, bool rev, float semis = 0.0f, float...)` | semis: the pitch (SAMPS's pads, 2026-11-19), decayMs > 0: an exponential decay (-60 dB then), gainMul: the pad's own gain | load, smpGain, smpPadEvent, smpSetMarks, smpSoundEnd, src1 |
| 5757 | `smpStopPad(int pad)` |  | padSounding, smpPadEvent |
| 5759 | `smpPlayPreview()` |  | load, smpGain, smpPadEvent, src1 |
| 5790 | `djTune(float speed)` | pitch units (1/256 semitone) |  |
| 5794 | `djSendBlob()` | The deck's PadBlob for its current state. | djTune, load, padsSetBlob, setSvfCutoffRes, smpGain, src1 |
| 5827 | `djStart()` | (Re)starts the deck's pad from g_dj.pos (or the stutter window). | djSendBlob, millis, smpPadEvent |
| 5839 | `djPos()` | The playhead: the Pads module publishes where each pad's sound is in its file once per block. | millis |
| 5847 | `djSpawnGrain()` |  | djPos, djTune, millis, random, smpGain, smpPadEvent, src1 |
| 5868 | `djService()` |  | djPos, djSpawnGrain, load, millis, padSounding, src1 |
| 5895 | `smpServiceMain()` |  | djService, load, smpPlayPreview, src1 |
| 5905 | `smpLoadInfo(uint8_t s1, float *decodedSec, uint8_t *err)` |  | load, src1 |
| 5965 | `fineRemap(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | The max of a finished view's columns over frames [c0, c1), or -1 when the view does not cover them. |  |
| 5975 | `finePublish(FineView &v, const uint8_t *cols)` |  | load |
| 5983 | `fineViewStep()` |  | finePublish, fineRemap, load, micros, millis, src1 |
| 6077 | `djPeaksStep()` | MODE_DJ's decks whose cache has no block peaks (made before them): read them from its frames, only while no pad sounds (on the board, read during playback th... | load, micros, smpBigAlloc, src1, write |
| 6124 | `smpViewWave(uint8_t s1, float f0, float f1, uint8_t *out, int bins)` |  | fineRemap, load, millis, src1 |
| 6174 | `smpLoaderBusy()` |  |  |

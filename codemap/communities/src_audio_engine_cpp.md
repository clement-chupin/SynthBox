# src/audio_engine.cpp

src/audio_engine.cpp, lines 175-3147, 95 functions.

> audio_engine.cpp — GrvEP-fusion facade over SevenistSynth_RitualMachine's graph-based engine (engine/core/engine.h), replacing the old AMY-backed implementation. Engine roles today: the main graph (SYNTH and friends), T303, "mod" (wavetable modes), one shared Pads instance (drums + SD sample streaming). Functions still empty are listed by tools/amy_report.py and scheduled in structure/MIGRATION_PLAN.md (goal: remove AMY). Do not add new engine slots/instances ad hoc outside that plan — each one has a real RAM/CPU cost.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (29), [engine/dsp/svf.h](./engine_dsp_svf_h.md) (13), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (12), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (8), [simulator/hal/freertos/queue.h](./simulator_hal_freertos_queue_h.md) (6), [simulator/hal/esp_partition.h](./simulator_hal_esp_partition_h.md) (6), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (5), [src/smp_import.cpp](./src_smp_import_cpp.md) (4), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (4), [engine/modules/synth_modules.cpp](./engine_modules_synth_modules_cpp.md) (3), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (2), [src/audio_out_esp32.cpp](./src_audio_out_esp32_cpp.md) (2)

Called from: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (33), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (21), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (21), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (17), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (9), [src/hw_test.cpp](./src_hw_test_cpp.md) (8), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (8), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (7), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (5), [src/audio_engine.h](./src_audio_engine_h.md) (5), [src/main.cpp § NOOB STATE (MODE_NOOB)](./src_main_cpp_NOOB_STATE_MODE_NOOB.md) (5), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (5)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 175 | `bootErr(const char *what)` | The first part that failed at boot, for the screen (main.cpp's DIAG and its boot popup): the serial line alone left a silent board with no other sign (propos... |  |
| 190 | `modePoolInit()` |  | bootErr, heap_caps_malloc |
| 199 | `audioModeMem(size_t n)` |  | audioFrzGiveBack, heap_caps_malloc |
| 212 | `audioModeMemUsed()` |  |  |
| 215 | `arenaInit()` |  | heap_caps_get_largest_free_block, heap_caps_malloc, init, smpStaticBytes |
| 233 | `arenaEngine()` | A part's Engine object, in the arena too (lock held). | alloc, smpRefreshGains |
| 330 | `buildMainGraph(GraphDesc &g)` |  |  |
| 386 | `hzToPitchUnits(float hz)` | Hz -> this engine's pitch units (semitone*256, MIDI note * 256, A4=69*256 at 440Hz) — used wherever a facade function takes a plain Hz float (T303's cutoff) ... |  |
| 422 | `t303Volume()` | the 303's own level against the master volume (applied at the mix): kVolRef when they are the same | load |
| 433 | `buildT303Graph(GraphDesc &g, const Registry &reg)` |  | hzToPitchUnits, t303Volume |
| 549 | `buildModularGraph(GraphDesc &g, const Registry &reg)` |  | hzToPitchUnits |
| 612 | `buildKickGraph(GraphDesc &g, const Registry &reg)` |  |  |
| 650 | `buildTomGraph(GraphDesc &g, const Registry &reg)` | Tom: same shape as the kick but a much smaller pitch drop and a resonant low-pass for a more "boingy" tonal character — reused for DRUM2's BNG and DRUMS2/3's... |  |
| 686 | `buildSnareGraph(GraphDesc &g, const Registry &reg)` | Snare: a short tonal "pop" (tone) mixed with filtered noise (the "hiss"/"rattle") — each half has its own envelope, mixed post-VCA via Mix4 so one doesn't bl... |  |
| 726 | `buildClapGraph(GraphDesc &g, const Registry &reg)` | Clap: filtered noise burst, brighter and shorter than the snare's noise half — a single burst (no flam/multi-hit detail, a known simplification). |  |
| 760 | `buildHatGraph(GraphDesc &g, const Registry &reg, bool open)` | Hihat closed/open share this same shape (bright high-passed noise), only decay/release differ — built by one function parameterized on role, called twice. |  |
| 785 | `buildHatClosedGraph(GraphDesc &g, const Registry &reg)` |  | buildHatGraph |
| 786 | `buildHatOpenGraph(GraphDesc &g, const Registry &reg)` |  | buildHatGraph |
| 792 | `buildZapGraph(GraphDesc &g, const Registry &reg)` | The FX drums (2026-11-25, the owner: "supprime 2 drums batterie afin d'avoir des drums FX à la place"): DRUM2's pads 2 (HHC, the same closed hat as CHH) and ... |  |
| 824 | `buildSweepGraph(GraphDesc &g, const Registry &reg)` | Sweep: noise through a resonant low-pass falling ~5 octaves (8 kHz -> 260 Hz) in ~180 ms (a whoosh down), then its low rumble held (loop). |  |
| 856 | `buildBlipGraph(GraphDesc &g, const Registry &reg)` | Blip (2026-11-25, the FX drums are 4): a pulse chirping UP two octaves to its note in ~40 ms, short. |  |
| 887 | `buildRiseGraph(GraphDesc &g, const Registry &reg)` | Rise: noise swelling through a resonant low-pass that opens ~5 octaves (260 Hz -> 8 kHz) in ~200 ms (a riser), then its bright hiss held (loop). |  |
| 927 | `scratchGraph()` | The graph being built (a GraphDesc is ~6KB). | arenaEngine, heap_caps_malloc, init, load, micros, pending, register_synth_modules, smpBigAlloc +3 |
| 1218 | `buildPadsGraph(GraphDesc &g, const Registry &reg)` |  |  |
| 1248 | `cookDrumSample(std::vector<uint8_t> &out, bool (*build)(GraphDesc &, con...)` | half: stored at 22.05 kHz (pairs averaged; | free, gc, heap_caps_free, heap_caps_malloc, note_on, render, shutdown, smp_build |
| 1326 | `sr44(int32_t f44)` | A frame count at 44.1 kHz in this image's frames (ECO's image runs at 32 kHz, src/eco_image.cpp) |  |
| 1330 | `srPole(float p44)` | A one-pole's pole / coefficient given at 44.1 kHz, the same time constant at this image's rate |  |
| 1331 | `srK(float k44)` |  | srPole |
| 1370 | `drumFnv(const uint8_t *p, size_t n)` |  |  |
| 1375 | `drumKeepCopy(const std::vector<uint8_t> &f)` | the fallback: the file in PSRAM, kept | heap_caps_malloc |
| 1386 | `cookAndLoadDrumSamples()` |  | clear, cookDrumSample, drumFnv, drumKeepCopy, esp_partition_erase_range, esp_partition_find_first, esp_partition_read, esp_partition_write +2 |
| 1460 | `initPadsEngine()` |  | buildPadsGraph, err_name, heap_caps_get_free_size, heap_caps_get_largest_free_block, heap_caps_malloc, init, load, registerGrvModules +1 |
| 1541 | `padsSetBlob(const void *data, size_t bytes)` | The commands a full queue dropped (2026-12-17, proposition 13: the Pads' posts and FM's queue): DIAG shows them, the bridge's "cmddrops"; | set_blob |
| 1547 | `padsSetParam(int idx, int32_t v)` |  | set_param |
| 1559 | `triggerPad(int pad, float vel)` | pad: 0..15 — 0..7 is DRUM2's own convention (KK1/SN1/HHC/CLP/BNG/OHH/CHH/RDE), 8..15 is DRUMS2/3's (BD/SD/LT/HT/RS/CP/CH/OH) — see setupPadBlobs()'s own tabl... | padsSetBlob |
| 1618 | `sendDrumBlob(int padBlobIdx, int32_t tuneOffsetSemis, float decayMs, f...)` | The pad's blob for one hit: tune offset by (midiPitch - the pad's neutral pitch) and the decay above. | padsSetBlob |
| 1646 | `triggerPadTuned(int padBlobIdx, float vel, int32_t tuneOffsetSemis, float...)` |  | sendDrumBlob, triggerPad |
| 1653 | `setupPadBlobs()` |  | get, sendDrumBlob |
| 1709 | `fxModulesInit()` |  | alloc, registerGrvDrive, registerGrvMasterFx, register_fx2_modules, register_fx_modules, register_strings_modules, register_synth_modules |
| 1787 | `fxSinApprox(float ph)` | sin(2 pi ph), ph 0..1: a parabola pair, ~0.1 % off |  |
| 1793 | `fxTanhR(float x)` | tanh's rational approximation (exact slope at 0) |  |
| 1798 | `fxFloor(float x)` | The FX's per-sample helpers without a division or a libm call (the board's FX benchmark, GRVEP_FX_BENCH, 2026-11-17: a float division and floorf() a sample w... |  |
| 1799 | `fxSin01(float x)` | fxSinApprox() for x already in 0..1 |  |
| 1841 | `fxTanhT(float x)` |  |  |
| 1872 | `drvClamp(float x, float m)` |  |  |
| 1874 | `driveShape(uint8_t type, int ch, float x, float pre, float invPk)` | One sample of channel ch through the type's voicing; | drvClamp, fxFloor, fxTanhT |
| 1964 | `fxOrderStage(uint8_t fx)` | An order entry: 0..16 the built-in FX above (the punch, R1-R3's macros, EXP), 32 + c F3's cell c (2026-12-23). |  |
| 1991 | `libFxOn(int k)` |  | load |
| 1992 | `fxStageOn(uint8_t st)` |  | libFxOn |
| 2018 | `fxOrderPublish(const uint8_t *fxIdx, uint8_t count)` |  | load |
| 2043 | `filtChunk(q15 *l, q15 *r, int n)` |  | svf_out_f, svf_tick_f |
| 2076 | `applyMasterFx(int16_t *stereo, int frames)` |  | abs, driveShape, filtChunk, fxFloor, fxOrderStage, fxSin01, fxSinApprox, fxStageOn +5 |
| 2398 | `applyOutputGate(int16_t *stereo, int frames)` | The master volume at OFF silences the output itself (2026-11-30, the owner: "si je règle le volume du master sur off, le synthé continue à faire du son"): th... | load |
| 2413 | `applyMasterLimiter(int16_t *stereo, int frames)` |  | svf_out_f |
| 2473 | `punchReadInterp(float pos, int ch)` |  |  |
| 2482 | `punchApplyReq(const PunchReq& q)` | The audio task's side of a request (applyPunch(), at a block's start). |  |
| 2512 | `applyPunchCrush(int16_t *stereo, int frames)` |  |  |
| 2534 | `applyPunchLoop(int16_t *stereo, int frames)` |  | load, punchApplyReq, punchReadInterp |
| 2590 | `applyPunch(int16_t *stereo, int frames)` | The crusher after the looper (2026-11-26, the owner: "je n'arrive pas à activer Loop 1/8 en même temps que bitcrush"): before it, a held loop replaced the cr... | applyPunchCrush, applyPunchLoop, filtChunk |
| 2604 | `setSvfCutoffRes(SvfCoefF *coef, float cutoffHz, float resonance)` |  |  |
| 2618 | `audioSetFxOrder(const uint8_t *fxIdx, uint8_t count)` |  | fxOrderPublish, usbAudioCardTick |
| 2638 | `audioTestMute(bool on)` |  |  |
| 2639 | `audioTestMuted()` |  | load |
| 2640 | `audioTestMeasure()` |  |  |
| 2641 | `audioTestStatsGet(AudioTestStats* out)` |  | taskENTER_CRITICAL, taskEXIT_CRITICAL |
| 2646 | `audioTestTap(int16_t *stereo, int frames)` |  | load, taskENTER_CRITICAL, taskEXIT_CRITICAL |
| 2685 | `prNow()` |  |  |
| 2691 | `prNow()` | (the simulators, 2026-12-27: nanoseconds x 0.24, as the board's 240 MHz cycles; |  |
| 2695 | `prNow()` |  |  |
| 2700 | `audioProfTake(char *o, int n)` | "in 12 main 80 ..." in us per call of 64 frames (the budget 1451) |  |
| 2706 | `audioOutRender(int16_t *stereo, int frames)` |  | audioEngineRenderBlock, audioTestTap, load, prNow, usbAudioCardTick |
| 2725 | `audioLoad()` | The output's once-a-second statistics (the ESP32 one measures; | load |
| 2731 | `reportPost(int i, const char *fmt, ...)` | The report's lines are written here, on the audio task, and printed by loop() (audioReportFlush()): a Serial.printf on the audio task blocked it ~15 ms at 11... | load |
| 2736 | `audioReportFlush()` |  | load |
| 2741 | `audioSideLoad()` |  | load, sideStart |
| 2743 | `audioOutReport(const audio_out_stats_t *s)` |  | audioFeVoiceCap, audioSideLoadTake, load, reportPost |
| 2772 | `audioOutStart()` |  | audio_out_set_report, audio_out_start, sideStart |
| 2785 | `audioFxBenchRun(int blocks, uint32_t *avgUs, uint32_t *worstUs)` | The FX benchmark (build flag GRVEP_FX_BENCH, main.cpp's fxBenchRun()): applyMasterFx() timed alone on a synthetic signal (a three-saw chord at about -12 dBFS... | applyMasterFx, micros, vTaskDelay |
| 2805 | `audioFxBenchStartOutput()` |  | audioOutStart |
| 2810 | `psramMark(const char *stage)` | The PSRAM left after a stage of the start (and the largest block, what a big heap can still get): the memory map the engine-management work starts from (the ... | feHostInit, heap_caps_get_free_size, heap_caps_get_largest_free_block, rackInit |
| 2823 | `audioBootError()` |  | audioMetalSounding, audioRateCoeffs, dxEngineInit, metalAlloc, metalCap, metalMaxVoices, metalSetCap, metalSetHalfRate +4 |
| 2835 | `audioInit()` |  | arenaEngine, arenaInit, audioOutStart, audioRateCoeffs, bootErr, buildMainGraph, cookAndLoadDrumSamples, dxEngineInit +17 |
| 2921 | `oscxShapeVoiceCap(SynthShape s)` |  |  |
| 2927 | `audioAllNotesOff()` |  | all_notes_off |
| 2932 | `audioNoteOn(uint8_t note, float velocity)` |  | note_off, note_on, oscxShapeVoiceCap |
| 2952 | `audioNoteOff(uint8_t note)` |  | note_off |
| 2963 | `audioSetEnvelope(const EnvParams &env)` |  | set_param |
| 2972 | `audioSetT303Volume(float vol)` |  | set_param, t303Volume |
| 2977 | `audioSetMonoOut(bool on)` | (PARAM's CANAUX AUDIO: MONO, above applyMasterFx()) |  |
| 2978 | `audioMonoOut()` |  | load |
| 2979 | `audioSetVolume(float vol)` |  | set_param, t303Volume |
| 3029 | `audioSetShape(SynthShape shape)` |  | set_param |
| 3060 | `audioGetShapeDefaults(SynthShape shape, float *cutoffHz, float *resonance, floa...)` | Inverse of this file's own hzToPitchUnits()/resoQ conventions, and the two hardcoded OSCX_TIMBRE literals audioSetShape() uses for SAW_FM/SUPERSAW above (200... |  |
| 3079 | `audioSetPitchBend(float ratio)` |  | set_param |
| 3099 | `polyBlep(float t, float dt)` |  |  |

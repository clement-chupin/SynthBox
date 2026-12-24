# SYMBOLS — every function, alphabetical (generated)

`grep -i 'name' codemap/SYMBOLS.md`: its file:line, its community.

| Function | Where | Community |
|---|---|---|
| `_m_prefetch(void *__P)` | simulator/sdl2_local/usr/include/SDL2/SDL_cpuinfo.h:44 | [simulator/sdl2_local/usr/include/SDL2/SDL_cpuinfo.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_cpuinfo_h.md) |
| `_m_prefetch(void *__P)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:40 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SmpImporter::abort()` | src/smp_import.cpp:524 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `SmpLiveWriter::abort()` | src/smp_import.cpp:612 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `abs(T v)` | simulator/hal/Arduino.h:125 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `abs15(q15 a)` | engine/dsp/q.h:88 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `acAddMode(AcVoice *v, float hz, float a, float sec)` | src/acoustic_dsp.inc:91 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acBlock(AcVoice &v, float *sl, float *sr, float *rin, int n)` | src/acoustic_dsp.inc:407 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acBlockT(AcVoice &g, float *sl, float *sr, float *rin, int n)` | src/acoustic_dsp.inc:391 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acCymbal(uint8_t model)` | src/acoustic_dsp.inc:98 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acDecayMul(float sec)` | src/acoustic_dsp.inc:67 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acEditP(MachinePatch& p, int k, float d, float& acc)` | src/modes/drum_voices.inc:192 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `acFmtP(const MachinePatch& p, int k, char* o, size_t n, float* norm)` | src/modes/drum_voices.inc:188 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `acKitPatch(int pad, MachinePatch& p)` | src/modes/drum_voices.inc:176 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `acModelPatch(int i, MachinePatch& p)` | src/modes/drum_voices.inc:164 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `acNoise(uint32_t &s)` | src/acoustic_dsp.inc:64 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acousticRender(q15 *L, q15 *R, int n)` | src/acoustic_dsp.inc:437 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acPan(int model, float tune)` | src/acoustic_dsp.inc:77 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acPrepare(AcVoice *v, uint8_t pad, float vel, float tuneOfs, float ...)` | src/acoustic_dsp.inc:135 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acRand(uint32_t &s)` | src/acoustic_dsp.inc:65 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acRoomEnsure()` | src/acoustic_dsp.inc:424 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acSin(float ph)` | src/acoustic_dsp.inc:66 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acSoft(float x, float b)` | src/acoustic_dsp.inc:296 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acSvf(float &L, float &B, float f, float q, float x, int out)` | src/acoustic_dsp.inc:69 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `acSvfF(float fc)` | src/acoustic_dsp.inc:68 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `Engine::active_voices()` | engine/core/engine.cpp:470 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `acTrigger(const AcVoice &nv)` | src/acoustic_dsp.inc:103 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `add15(q15 a, q15 b)` | engine/dsp/q.h:27 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `add31(q31 a, q31 b)` | engine/dsp/q.h:45 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `add_delay_reverb(rack_t *r)` | ritual/core/rack.c:457 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `SampleBank::add_instrument()` | engine/sampler/sample_bank.cpp:266 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `SampleBank::add_stream(Stream *s)` | engine/sampler/sample_bank.cpp:286 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `SampleBank::add_zone(int inst, const Zone &z)` | engine/sampler/sample_bank.cpp:270 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `adjust_in(float *v, const depth_unit_t *u, int dir)` | ritual/core/rack.c:848 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `Sequencer::advance(const Transport &tr, int frames, SeqEvent *out, int max)` | engine/core/sequencer.cpp:255 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::advance(const Transport &tr, int frames, PadSeqEvent *out, int max)` | engine/core/sequencer.cpp:353 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `alAudioSeconds(File& f, bool mp3)` | src/main.cpp:5640 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `alBe32(const uint8_t* b)` | src/main.cpp:5639 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `Engine::all_notes_off()` | engine/core/engine.cpp:205 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `alLe32(const uint8_t* b)` | src/main.cpp:5638 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `Heap::alloc(size_t bytes)` | engine/core/heap.cpp:29 | [engine/core/heap.cpp](communities/engine_core_heap_cpp.md) |
| `SampleBank::alloc_job()` | engine/sampler/sample_bank.cpp:79 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `Engine::alloc_voice(int note, int copy)` | engine/core/engine.cpp:234 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `ambApplyPreset(uint8_t idx)` | src/main.cpp:7398 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `amp_at(const vmod_t *m, uint32_t i)` | felucca/src/dsp.c:181 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `amPath(int fi)` | src/main.cpp:9253 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `analog_desc(const track_t *t, uint32_t k)` | felucca/src/eng_analog.c:35 | [felucca/src/eng_analog.c](communities/felucca_src_eng_analog_c.md) |
| `analog_note_on(track_t *t, voice_t *v)` | felucca/src/eng_analog.c:44 | [felucca/src/eng_analog.c](communities/felucca_src_eng_analog_c.md) |
| `analog_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` | felucca/src/eng_analog.c:192 | [felucca/src/eng_analog.c](communities/felucca_src_eng_analog_c.md) |
| `analog_tap(const tsvf_t *c, int32_t k, int32_t in, int32_t *ic1, int...)` | felucca/src/eng_analog.c:22 | [felucca/src/eng_analog.c](communities/felucca_src_eng_analog_c.md) |
| `analogRead(uint8_t pin)` | simulator/hal/Arduino.h:154 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `analogReadResolution(uint8_t)` | simulator/hal/Arduino.h:163 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `analogSetAttenuation(int)` | simulator/hal/Arduino.h:164 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `androidPickFolder()` | src/main.cpp:1356 | [src/main.cpp § IMPORT STATE (MODE_IMPORT, Android only)](communities/src_main_cpp_IMPORT_STATE_MODE_IMPORT_Android_only.md) |
| `anyFxActive()` | src/main.cpp:6280 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `Engine::apply(const Command &c)` | engine/core/engine.cpp:417 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `applyAllFx()` | src/main.cpp:5523 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `applyCalTone(int16_t *stereo, int frames)` | src/audio_engine.cpp:4465 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `applyFxEffect(uint8_t c, bool silent = false)` | src/main.cpp:5052 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `applyFxPots(uint8_t fx)` | src/main.cpp:5576 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `applyFxSys(uint8_t fx, bool silent = false)` | src/main.cpp:5058 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `applyInjected()` | src/hwv2/board_hwv2.cpp:163 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `applyInjected(uint32_t now)` | src/keyboard.cpp:220 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `applyMasterFx(int16_t *stereo, int frames)` | src/audio_engine.cpp:2046 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `applyMasterLimiter(int16_t *stereo, int frames)` | src/audio_engine.cpp:2356 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `applyMetro(int16_t *stereo, int frames)` | src/audio_engine.cpp:4439 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `applyOutputGate(int16_t *stereo, int frames)` | src/audio_engine.cpp:2344 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `applyPunch(int16_t *stereo, int frames)` | src/audio_engine.cpp:2519 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `applyPunchCrush(int16_t *stereo, int frames)` | src/audio_engine.cpp:2441 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `applyPunchLoop(int16_t *stereo, int frames)` | src/audio_engine.cpp:2463 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `applySpeakerEq(int16_t *stereo, int frames)` | src/audio_engine.cpp:4406 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `applyTcaConfig()` | src/keyboard.cpp:74 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `arAllOff()` | src/arp_menu.inc:180 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arChange(int d)` | src/arp_menu.inc:66 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arClose()` | src/arp_menu.inc:63 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arDraw()` | src/arp_menu.inc:333 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arduinoThread(void*)` | simulator/sim_capi.cpp:32 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `arduinoThread(void*)` | simulator/sim_main.cpp:55 | [simulator/sim_main.cpp](communities/simulator_sim_main_cpp.md) |
| `arenaEngine()` | src/audio_engine.cpp:232 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `arenaInit()` | src/audio_engine.cpp:214 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `arEnc(int ea, int eb)` | src/arp_menu.inc:84 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `argPath(httpd_req_t* r, char* out, size_t n)` | src/hwv2/wifi_xfer.cpp:87 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `arIsOpen()` | src/arp_menu.inc:62 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `CaptureTap::arm(q15 threshold, bool at_bar, uint32_t limit)` | engine/sampler/capture.cpp:10 | [engine/sampler/capture.cpp](communities/engine_sampler_capture_cpp.md) |
| `CaptureTap::arm_seq(q15 tail_threshold, uint32_t tail_quiet, uint32_t tail_max)` | engine/sampler/capture.cpp:22 | [engine/sampler/capture.cpp](communities/engine_sampler_capture_cpp.md) |
| `arOpen()` | src/arp_menu.inc:64 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arPick(const ArNote* h, int n, uint8_t* out)` | src/arp_menu.inc:203 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arpKey(uint8_t row, uint8_t col, bool pressed)` | src/arp_menu.inc:95 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arpModeOk(AppMode m)` | src/arp_menu.inc:43 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arpOn()` | src/arp_menu.inc:49 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arpTick()` | src/arp_menu.inc:237 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arPushB()` | src/arp_menu.inc:88 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arRand()` | src/arp_menu.inc:201 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arSeqTake(AppMode m, uint8_t t, uint8_t note, uint8_t lenSteps)` | src/arp_menu.inc:194 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arSound(uint8_t note, bool on)` | src/arp_menu.inc:174 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arStop()` | src/arp_menu.inc:184 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arTgtOk()` | src/arp_menu.inc:55 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `arTick()` | src/arp_menu.inc:321 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `asFile(void* p)` | src/smp_import.cpp:37 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `audio_osc_preview(int model, float timbre, float morph, float harm, int per...)` | src/audio_engine.cpp:3902 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audio_out_peak()` | simulator/sim_hwv2.cpp:29 | [simulator/sim_hwv2.cpp](communities/simulator_sim_hwv2_cpp.md) |
| `audio_out_peak()` | src/audio_out_esp32.cpp:97 | [src/audio_out_esp32.cpp](communities/src_audio_out_esp32_cpp.md) |
| `audio_out_set_rate(int sample_rate)` | simulator/audio_out_miniaudio.c:117 | [simulator/audio_out_miniaudio.c](communities/simulator_audio_out_miniaudio_c.md) |
| `audio_out_set_rate(int sample_rate)` | simulator/audio_out_web.c:108 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `audio_out_set_rate(int sample_rate)` | src/audio_out_esp32.cpp:146 | [src/audio_out_esp32.cpp](communities/src_audio_out_esp32_cpp.md) |
| `audio_out_set_report(audio_report_fn report)` | simulator/audio_out_miniaudio.c:125 | [simulator/audio_out_miniaudio.c](communities/simulator_audio_out_miniaudio_c.md) |
| `audio_out_set_report(audio_report_fn report)` | simulator/audio_out_web.c:110 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `audio_out_set_report(audio_report_fn report)` | src/audio_out_esp32.cpp:99 | [src/audio_out_esp32.cpp](communities/src_audio_out_esp32_cpp.md) |
| `audio_out_start(audio_render_fn render, int sample_rate)` | simulator/audio_out_miniaudio.c:73 | [simulator/audio_out_miniaudio.c](communities/simulator_audio_out_miniaudio_c.md) |
| `audio_out_start(audio_render_fn render, int sample_rate)` | simulator/audio_out_web.c:96 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `audio_out_start(audio_render_fn render, int sample_rate)` | src/audio_out_esp32.cpp:101 | [src/audio_out_esp32.cpp](communities/src_audio_out_esp32_cpp.md) |
| `audio_out_stop(void)` | simulator/audio_out_miniaudio.c:110 | [simulator/audio_out_miniaudio.c](communities/simulator_audio_out_miniaudio_c.md) |
| `audio_out_stop(void)` | simulator/audio_out_web.c:105 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `audio_out_stop(void)` | src/audio_out_esp32.cpp:152 | [src/audio_out_esp32.cpp](communities/src_audio_out_esp32_cpp.md) |
| `audio_task_main(void *)` | src/audio_out_esp32.cpp:40 | [src/audio_out_esp32.cpp](communities/src_audio_out_esp32_cpp.md) |
| `audioAcouCap()` | src/acoustic_dsp.inc:584 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `audioAcouChoke(uint8_t pad, float fadeMs)` | src/acoustic_dsp.inc:576 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `audioAcouCostUs()` | src/audio_engine.cpp:3284 | [src/audio_engine.cpp § MACHINE (MODE_MACHINE)](communities/src_audio_engine_cpp_MACHINE_MODE_MACHINE.md) |
| `audioAcouHit(uint8_t pad, float velocity, float tuneOfs, float decayMul)` | src/acoustic_dsp.inc:567 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `audioAcouMaxVoices()` | src/acoustic_dsp.inc:585 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `audioAcouSetCap(int n)` | src/acoustic_dsp.inc:583 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `audioAcouSetPad(uint8_t pad, const MachinePatch &p)` | src/acoustic_dsp.inc:543 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `audioAcouSounding()` | src/acoustic_dsp.inc:586 | [src/acoustic_dsp.inc](communities/src_acoustic_dsp_inc.md) |
| `audioAllNotesOff()` | src/audio_engine.cpp:2848 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioApplyGranular2Splits(uint8_t sampleIdx, float* splits, int N, bool lopMode)` | src/audio_engine.cpp:8047 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioArenaLargestFree()` | src/audio_engine.cpp:3848 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioArenaTestHold(size_t bytes)` | src/audio_engine.cpp:3849 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioBootError()` | src/audio_engine.cpp:2744 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioBusPeak(int bus)` | src/audio_engine.cpp:8477 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioCalMeasureGet(float *toneDb, float *rmsDb)` | src/audio_engine.cpp:4518 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioCalMeasureHarm(float *h2Db, float *h3Db, float *restDb)` | src/audio_engine.cpp:4511 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioCalMeasurePeakDb()` | src/audio_engine.cpp:4510 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioCalMeasureStart(float hz, int settleMs)` | src/audio_engine.cpp:4512 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioCalTone(int kind, float hz, float dbfs)` | src/audio_engine.cpp:4460 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioClearAllKeys()` | src/audio_engine.cpp:8531 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioClockMs()` | src/audio_engine.cpp:3922 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioCmdDrops()` | src/audio_engine.cpp:8930 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioComputeGranular2Slices(uint8_t sampleIdx, uint8_t nSlices, uint8_t* waveform128)` | src/audio_engine.cpp:8029 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioComputeStoneWaveform(uint8_t* waveform128)` | src/audio_engine.cpp:7822 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioDJCanPlayYet(int deck)` | src/audio_engine.cpp:8629 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJCloseFiles()` | src/audio_engine.cpp:8841 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJComputeWaveform(uint8_t* waveform128, int deck)` | src/audio_engine.cpp:8696 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJForceQuiesce()` | src/audio_engine.cpp:8842 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetChunkGen(int deck)` | src/audio_engine.cpp:8647 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetChunkProgressFrac(int deck)` | src/audio_engine.cpp:8677 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetDecodedFrames(int deck)` | src/audio_engine.cpp:8638 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetGrainAmount(int deck)` | src/audio_engine.cpp:8767 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetLengthSeconds(int deck)` | src/audio_engine.cpp:8740 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetLoadGen(int deck)` | src/audio_engine.cpp:8644 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetPosFrac(int deck)` | src/audio_engine.cpp:8674 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetReverse(int deck)` | src/audio_engine.cpp:8693 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJGetSpeed(int deck)` | src/audio_engine.cpp:8686 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJIsLoaded(int deck)` | src/audio_engine.cpp:8628 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJIsPlaying(int deck)` | src/audio_engine.cpp:8663 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJIsReverseReady(int deck)` | src/audio_engine.cpp:8694 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJIsStuttering(int deck)` | src/audio_engine.cpp:8819 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJJobBusy()` | src/audio_engine.cpp:8840 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJLoadError(int deck)` | src/audio_engine.cpp:8631 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJLoop(float beats, float bpmNow, int deck)` | src/audio_engine.cpp:8825 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJPeaks(uint32_t* n, uint32_t* framesPerPeak, int deck)` | src/audio_engine.cpp:8731 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJPlayPause(bool playing, int deck)` | src/audio_engine.cpp:8649 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJPosFrames(int deck)` | src/audio_engine.cpp:8836 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJRate(int deck)` | src/audio_engine.cpp:8837 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJScratchEnd(int deck)` | src/audio_engine.cpp:8760 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJScratchNudge(float jx, int deck)` | src/audio_engine.cpp:8745 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJSeek(float posFrac, int deck)` | src/audio_engine.cpp:8666 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJSetFilter(float pos, int deck)` | src/audio_engine.cpp:8824 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJSetGain(float gain, int deck)` | src/audio_engine.cpp:8823 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJSetGrainAmount(float amount01, int deck)` | src/audio_engine.cpp:8766 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJSetReverse(bool reverse, int deck)` | src/audio_engine.cpp:8689 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJSetSpeed(float speed, int deck)` | src/audio_engine.cpp:8682 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJSetStutterParams(float lengthSec, float smooth01, float rate, bool reverse...)` | src/audio_engine.cpp:8776 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJStreamActive()` | src/audio_engine.cpp:8839 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJStutterEnd(int deck)` | src/audio_engine.cpp:8812 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJStutterStart(float bpmForSync, int deck)` | src/audio_engine.cpp:8798 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJTick()` | src/audio_engine.cpp:8664 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDJViewWave(int32_t a, int32_t b, uint8_t* out, int bins, int deck)` | src/audio_engine.cpp:8707 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioDrum2Choke(uint8_t padIdx, uint8_t fadeMs)` | src/audio_engine.cpp:6222 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDrum2Hit(uint8_t padIdx, float vel, uint8_t midiNote, float decayMs)` | src/audio_engine.cpp:6217 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDrumLegacyHit(uint8_t oldPad, float vel, uint8_t note, float decayMs)` | src/audio_engine.cpp:6241 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDrumLegacyNeutral(uint8_t oldPad)` | src/audio_engine.cpp:6240 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDrumSynthAllOff(uint8_t kit)` | src/audio_engine.cpp:6255 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDrumSynthHit(uint8_t kit, uint8_t pad, float vel, uint8_t pitch, float...)` | src/audio_engine.cpp:6249 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDualCore()` | src/audio_engine.cpp:5115 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDualCoreSet(bool on)` | src/audio_engine.cpp:5114 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoChannel(int c, float vol, float filt, uint8_t kills)` | src/audio_engine.cpp:4209 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoHist(int c, float seconds, uint8_t* out, int bins)` | src/audio_engine.cpp:4214 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoPeak(int c)` | src/audio_engine.cpp:4234 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoSet(bool on)` | src/audio_engine.cpp:4208 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftBegin()` | src/audio_engine.cpp:4154 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftEnd()` | src/audio_engine.cpp:4170 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftFill(int c)` | src/audio_engine.cpp:4193 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftGaps(int c)` | src/audio_engine.cpp:4206 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftLost(int c)` | src/audio_engine.cpp:4207 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftMode(int c, uint8_t mode)` | src/audio_engine.cpp:4178 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftPut(int c, const int16_t *s, int n)` | src/audio_engine.cpp:4198 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftRoom(int c)` | src/audio_engine.cpp:4188 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftSeek(int c)` | src/audio_engine.cpp:4205 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoShiftTake(int c, int16_t *out, int n)` | src/audio_engine.cpp:4179 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDuoXfade(float pos, int8_t momentary)` | src/audio_engine.cpp:4213 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioDxAlgo(int i)` | src/audio_engine.cpp:3484 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxCount()` | src/audio_engine.cpp:3482 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxFind(const char *name)` | src/audio_engine.cpp:3498 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxKnobLabel(int k)` | src/audio_engine.cpp:3485 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxKnobRange(int k, int *mn, int *mx)` | src/audio_engine.cpp:3497 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxName(int i)` | src/audio_engine.cpp:3483 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxVoiceCap()` | src/audio_engine.cpp:3496 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxVoiceMax(int n)` | src/audio_engine.cpp:3488 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioDxVoicesActive()` | src/audio_engine.cpp:3495 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioEngineRenderBlock(int16_t *stereo, int frames)` | src/audio_engine.cpp:5139 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioFeAllOff(int part)` | src/audio_engine.cpp:3524 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeGovernTestLoad(int pm)` | src/audio_engine.cpp:5058 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioFeJoy(float x, float y, int part)` | src/audio_engine.cpp:3558 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeKnob(int k, int value, int part)` | src/audio_engine.cpp:3532 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeKnobsPlay(const int v[4], bool on, int part)` | src/audio_engine.cpp:3540 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeKnobValue(int k, int part)` | src/audio_engine.cpp:3552 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeLoad(int inst, bool hold, int part)` | src/audio_engine.cpp:3510 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeNoteOff(uint8_t note, int part)` | src/audio_engine.cpp:3523 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeNoteOn(uint8_t note, float vel, int part)` | src/audio_engine.cpp:3518 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeOpen(bool open)` | src/audio_engine.cpp:3503 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `audioFeSplitTake(char *o, int n)` | src/audio_engine.cpp:4959 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioFeVoiceCap(int part)` | src/audio_engine.cpp:5113 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioFeVoiceMax(int part, int n)` | src/audio_engine.cpp:5062 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioFxBenchRun(int blocks, uint32_t *avgUs, uint32_t *worstUs)` | src/audio_engine.cpp:2706 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioFxBenchStartOutput()` | src/audio_engine.cpp:2726 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioFxClock(float bpm)` | src/audio_engine.cpp:5668 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioFxStepSync(int step)` | src/audio_engine.cpp:5676 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioGetShapeDefaults(SynthShape shape, float *cutoffHz, float *resonance, floa...)` | src/audio_engine.cpp:2986 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioGrainCap()` | src/audio_engine.cpp:7610 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainCopy(uint32_t from, int16_t* dst, uint32_t n)` | src/audio_engine.cpp:7636 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainDiv()` | src/audio_engine.cpp:7612 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainDroneParts(const float* a, const float* b, int n)` | src/audio_engine.cpp:7583 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainFrom()` | src/audio_engine.cpp:7579 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainIsLong()` | src/audio_engine.cpp:7572 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainLen()` | src/audio_engine.cpp:7609 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainLoad(const char* path, float from, float to, bool fit)` | src/audio_engine.cpp:7573 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainLoadFrac()` | src/audio_engine.cpp:7615 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainLong(bool on)` | src/audio_engine.cpp:7571 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainMaxGrains(bool reset)` | src/audio_engine.cpp:7617 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainNote(int voice, int semis)` | src/audio_engine.cpp:7601 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainNotePos(int voice, int semis, float pos)` | src/audio_engine.cpp:7590 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainOpen(bool on)` | src/audio_engine.cpp:7565 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainRate()` | src/audio_engine.cpp:7611 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainRec(uint8_t mode)` | src/audio_engine.cpp:7602 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainRecMode()` | src/audio_engine.cpp:7607 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainScan()` | src/audio_engine.cpp:7614 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainSpawned()` | src/audio_engine.cpp:7616 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainState()` | src/audio_engine.cpp:7608 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainVis(uint16_t* pos, uint8_t* amp, int max)` | src/audio_engine.cpp:7618 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainWave(uint8_t* out, int cols)` | src/audio_engine.cpp:7624 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGrainWrite()` | src/audio_engine.cpp:7613 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGranular2HasReverse(uint8_t sampleIdx)` | src/audio_engine.cpp:8277 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioGranular2Live(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool...)` | src/audio_engine.cpp:8252 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioGranular2LoadInfo(uint8_t sampleIdx, float* decodedSec, uint8_t* err)` | src/audio_engine.cpp:8008 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioGranular2SampleLenMs(uint8_t sampleIdx)` | src/audio_engine.cpp:8279 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioGranular2SetBoost(uint8_t sampleIdx, float boost)` | src/audio_engine.cpp:8268 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioGranular2SetBus(uint8_t bus)` | src/audio_engine.cpp:8259 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioGranular2ViewWave(uint8_t sampleIdx, float f0, float f1, uint8_t* out128, u...)` | src/audio_engine.cpp:8011 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioHandlerTask(void*)` | src/main.cpp:16290 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `audioHeapReport()` | src/audio_engine.cpp:3783 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioInit()` | src/audio_engine.cpp:2756 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioInputBlock(const int16_t *in, int frames)` | src/audio_engine.cpp:4573 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputNoise(bool gated)` | src/audio_engine.cpp:4686 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputNoiseFloor()` | src/audio_engine.cpp:4685 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputNoiseScale(float k)` | src/audio_engine.cpp:4684 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputPeak()` | src/audio_engine.cpp:4694 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputScope(int16_t *out, int n)` | src/audio_engine.cpp:4688 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputSetChannel(uint8_t ch)` | src/audio_engine.cpp:4687 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputSetGain(float g)` | src/audio_engine.cpp:4673 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputSetGate(float thr, float floorGain)` | src/audio_engine.cpp:4677 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputSetGateAuto(float mult)` | src/audio_engine.cpp:4681 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputSetMonitor(float gain)` | src/audio_engine.cpp:4672 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputSetTone(float hz)` | src/audio_engine.cpp:4674 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioInputUse(bool on)` | src/audio_engine.cpp:4572 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioIsGranular2Ready(uint8_t sampleIdx)` | src/audio_engine.cpp:8007 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioIsStoneReady()` | src/audio_engine.cpp:7793 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioIsStreamingDone()` | src/audio_engine.cpp:8610 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyError(uint8_t keyIdx)` | src/audio_engine.cpp:8511 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyLengthMs(uint8_t keyIdx)` | src/audio_engine.cpp:8525 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyLoaded(uint8_t keyIdx)` | src/audio_engine.cpp:8489 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyLoadStage(uint8_t keyIdx, uint8_t *pct, uint8_t *err)` | src/audio_engine.cpp:8496 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyPitchShift(float semis)` | src/audio_engine.cpp:8368 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyPlayFrac(uint8_t k)` | src/audio_engine.cpp:8430 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeysBorrow()` | src/audio_engine.cpp:8545 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeySliceMarks(uint8_t k, int n)` | src/audio_engine.cpp:8420 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeySounding(uint8_t keyIdx)` | src/audio_engine.cpp:8524 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeySourced(uint8_t keyIdx)` | src/audio_engine.cpp:8492 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeysReturn()` | src/audio_engine.cpp:8554 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeysSetBus(uint8_t first, uint8_t n, uint8_t bus)` | src/audio_engine.cpp:8375 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyStreamed(uint8_t keyIdx)` | src/audio_engine.cpp:8518 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyStreamStillPlaying(uint8_t keyIdx)` | src/audio_engine.cpp:8568 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeysWhole(uint8_t from, uint8_t n)` | src/audio_engine.cpp:7653 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioKeysWithHeads(uint8_t from, uint8_t n)` | src/audio_engine.cpp:7663 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioKeyViewWave(uint8_t k, float f0, float f1, uint8_t* out128)` | src/audio_engine.cpp:8449 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioKeyWin(uint8_t k, float vel, float f0, float f1, float from, boo...)` | src/audio_engine.cpp:8378 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioLibFxSet(int k, int rackType, const float *v, int nv, bool on)` | src/audio_engine.cpp:5748 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioLoad()` | src/audio_engine.cpp:2646 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioLoadAndPlay(const char* path, uint16_t preset, float vel)` | src/audio_engine.cpp:8582 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioLoadDJTrack(const char* path, int deck)` | src/audio_engine.cpp:8614 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioLoadFromSD(const char* path, uint16_t preset)` | src/audio_engine.cpp:8593 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioLoadGranular2Source(const char* path, uint8_t sampleIdx)` | src/audio_engine.cpp:7999 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioLoadKey(const char* path, uint8_t keyIdx)` | src/audio_engine.cpp:8331 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioLoadMp3FromSD(const char* path, uint16_t preset)` | src/audio_engine.cpp:8595 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioLoadStone(const char* path)` | src/audio_engine.cpp:7785 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioLoadWavFromSD(const char* path, uint16_t preset)` | src/audio_engine.cpp:8594 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioMachineChoke(uint8_t pad, float fadeMs)` | src/machine_dsp.inc:257 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `audioMachineHit(uint8_t pad, float velocity, float tuneOfs, float decayMul)` | src/machine_dsp.inc:250 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `audioMachineSetPad(uint8_t pad, const MachinePatch &p)` | src/machine_dsp.inc:249 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `audioMachineSounding()` | src/machine_dsp.inc:264 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `audioMasterVolume()` | src/audio_engine.cpp:8458 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioMetalChoke(uint8_t pad, float fadeMs)` | src/metal_sophie.inc:500 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `audioMetalHit(uint8_t pad, float velocity, float tuneOfs, float decayMul)` | src/metal_sophie.inc:493 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `audioMetalPadAmp(uint8_t pad)` | src/metal_sophie.inc:513 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `audioMetalSetPad(uint8_t pad, const MetalPatch &p)` | src/metal_sophie.inc:483 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `audioMetalSetPadHold(uint8_t pad, float sus, float sec, bool keep)` | src/metal_sophie.inc:487 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `audioMetalSounding()` | src/metal_sophie.inc:512 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `audioMetroClick(float level, bool one)` | src/audio_engine.cpp:4435 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModeMem(size_t n)` | src/audio_engine.cpp:199 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioModeMemUsed()` | src/audio_engine.cpp:211 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioModularAllNotesOff()` | src/audio_engine.cpp:6308 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularNoteOff(uint8_t note)` | src/audio_engine.cpp:6301 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularNoteOn(uint8_t note, float vel, float detuneSemisB)` | src/audio_engine.cpp:6292 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularOscInit(uint8_t ch, uint8_t tableIdx)` | src/audio_engine.cpp:6265 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularSetEnvelope(const EnvParams &env)` | src/audio_engine.cpp:6323 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularSetFilter(float cutoffHz, float resonance)` | src/audio_engine.cpp:6315 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularSetPitchBend(float ratio)` | src/audio_engine.cpp:6332 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularSetTable(uint8_t ch, uint8_t tableIdx)` | src/audio_engine.cpp:6273 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioModularSetWtPos(uint8_t ch, float pos01)` | src/audio_engine.cpp:6277 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioNoteOff(uint8_t note)` | src/audio_engine.cpp:2873 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioNoteOn(uint8_t note, float velocity)` | src/audio_engine.cpp:2853 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioOutEqAB(bool bypass)` | src/audio_engine.cpp:4335 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioOutEqABOn()` | src/audio_engine.cpp:4336 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioOutEqLive()` | src/audio_engine.cpp:4337 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioOutEqResponseDb(int which, float hz)` | src/audio_engine.cpp:4347 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioOutEqSet(int which, const AudioOutEq& e)` | src/audio_engine.cpp:4331 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioOutEqTestOff(bool off)` | src/audio_engine.cpp:4261 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioOutRender(int16_t *stereo, int frames)` | src/audio_engine.cpp:2627 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioOutReport(const audio_out_stats_t *s)` | src/audio_engine.cpp:2664 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioOutStart()` | src/audio_engine.cpp:2693 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioPadsHeapFree()` | src/audio_engine.cpp:7651 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioPlayDrumPad(uint8_t col, float vel)` | src/audio_engine.cpp:5913 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPlayGranular2(uint8_t oscIdx, uint8_t sampleIdx, uint8_t sliceIdx, bool...)` | src/audio_engine.cpp:8243 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioPlayGranular2Ful(uint8_t oscIdx, uint8_t sampleIdx, bool reverse, float ve...)` | src/audio_engine.cpp:8261 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioPlayKey(uint8_t keyIdx, float vel)` | src/audio_engine.cpp:8343 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioPlayKeyEx(uint8_t keyIdx, float vel, bool rev, float semis, float d...)` | src/audio_engine.cpp:8345 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioPlayKeyRev(uint8_t keyIdx, float vel)` | src/audio_engine.cpp:8344 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioPlayKeyWin(uint8_t k, float vel, float f0, float f1, bool loop, bool...)` | src/audio_engine.cpp:8360 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioPlaySamplePreset(uint16_t preset, float vel)` | src/audio_engine.cpp:8597 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioPostNote(uint8_t note, float vel)` | src/main.cpp:15190 | [src/main.cpp § AUDIO EVENT BRIDGE](communities/src_main_cpp_AUDIO_EVENT_BRIDGE.md) |
| `audioProfTake(char *o, int n)` | src/audio_engine.cpp:2621 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioPunchCrush(int bits, int hold)` | src/audio_engine.cpp:5378 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchFilt(bool on)` | src/audio_engine.cpp:5363 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchHalfSpeedStart()` | src/audio_engine.cpp:5373 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchLoopFrames()` | src/audio_engine.cpp:5370 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchLoopStart(float seconds)` | src/audio_engine.cpp:5371 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchMode()` | src/audio_engine.cpp:5368 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchPrepare()` | src/audio_engine.cpp:5354 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchRate()` | src/audio_engine.cpp:5369 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchReverseStart()` | src/audio_engine.cpp:5372 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchSet(float loopSec, float rate, float tapeStopSec)` | src/audio_engine.cpp:5364 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchStop()` | src/audio_engine.cpp:5376 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioPunchTapeStopStart(float seconds)` | src/audio_engine.cpp:5375 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRack()` | src/audio_engine.cpp:3793 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackAllNotesOff()` | src/audio_engine.cpp:3889 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackApply()` | src/audio_engine.cpp:3819 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackEnter()` | src/audio_engine.cpp:3779 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackExit()` | src/audio_engine.cpp:3791 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackGraphStats(int *nodes, int *edges)` | src/audio_engine.cpp:3913 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackNoteOff(uint8_t note)` | src/audio_engine.cpp:3880 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackNoteOn(uint8_t note, float vel)` | src/audio_engine.cpp:3868 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackParams()` | src/audio_engine.cpp:3794 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackRoute()` | src/audio_engine.cpp:3626 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackTakeFull()` | src/audio_engine.cpp:3845 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRackTick()` | src/audio_engine.cpp:3858 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `audioRateCoeffs()` | src/audio_engine.cpp:8852 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioRecLost()` | src/audio_engine.cpp:4831 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecReplayBoost()` | src/audio_engine.cpp:8457 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioRecSource(uint8_t src)` | src/audio_engine.cpp:4721 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStart()` | src/audio_engine.cpp:4707 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStemActive(uint32_t withinMs)` | src/audio_engine.cpp:4763 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStemBus(int i)` | src/audio_engine.cpp:4813 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStemPeak(int i)` | src/audio_engine.cpp:4814 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStemPeakReset()` | src/audio_engine.cpp:4812 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStemsStart(uint8_t mask)` | src/audio_engine.cpp:4783 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStemsStop()` | src/audio_engine.cpp:4776 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecStop()` | src/audio_engine.cpp:4720 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecTake(int16_t *out, int max)` | src/audio_engine.cpp:4846 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioRecTakeStems(int16_t *out, int16_t *stems, int max)` | src/audio_engine.cpp:4832 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioReportFlush()` | src/audio_engine.cpp:2657 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioRestoreShapeFilter(SynthShape shape)` | src/audio_engine.cpp:5453 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSampleLevel()` | src/audio_engine.cpp:8453 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSampleRate()` | src/audio_engine.cpp:8877 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSerumAllOff()` | src/serum_dsp.inc:310 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumCap()` | src/serum_dsp.inc:321 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumCostUs()` | src/audio_engine.cpp:3285 | [src/audio_engine.cpp § MACHINE (MODE_MACHINE)](communities/src_audio_engine_cpp_MACHINE_MODE_MACHINE.md) |
| `audioSerumJoy(float bendSemis, float wheel)` | src/serum_dsp.inc:318 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumMaxVoices()` | src/serum_dsp.inc:322 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumNote(uint8_t note, uint8_t vel, bool on)` | src/serum_dsp.inc:304 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumSetCap(int n)` | src/serum_dsp.inc:320 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumSetParam(int i, float v)` | src/serum_dsp.inc:317 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumSetPatch(const float *p)` | src/serum_dsp.inc:316 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSerumSounding()` | src/serum_dsp.inc:319 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `audioSetAllFilters(float cutoffHz, float resonance)` | src/audio_engine.cpp:5471 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetAllFiltersT(float cutoffHz, float resonance, uint8_t filterType)` | src/audio_engine.cpp:5472 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetBusGain(int bus, float gain)` | src/audio_engine.cpp:8466 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSetChorus(float level, float lfo_freq, float depth)` | src/audio_engine.cpp:5551 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetCompExtra(float releaseMs, float makeupDb)` | src/audio_engine.cpp:5896 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetCompressor(float threshold, float ratio, bool on)` | src/audio_engine.cpp:5897 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetCrush(float bits, float down, float mix, bool on)` | src/audio_engine.cpp:5708 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetDelay(float level, float delay_ms, float feedback, float filter...)` | src/audio_engine.cpp:5603 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetDelayType(float level, float delay_ms, float feedback, uint8_t type...)` | src/audio_engine.cpp:5688 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetDrive(float drive, float tone, float level, uint8_t type, bool on)` | src/audio_engine.cpp:5649 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetDuck(float periodSteps, float depth, float release, bool on)` | src/audio_engine.cpp:5730 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetEnvelope(const EnvParams &env)` | src/audio_engine.cpp:2884 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioSetEq(float low, float mid, float high)` | src/audio_engine.cpp:5824 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetEqMidF(float hz)` | src/audio_engine.cpp:5821 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFiltBus(float cutoffHz, float resonance, uint8_t type, bool on)` | src/audio_engine.cpp:5869 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFilter(float cutoffHz, float resonance)` | src/audio_engine.cpp:5464 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFilterFreq(float cutoffHz, float resonance)` | src/audio_engine.cpp:5484 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFlanger(float level, float lfo_freq, float depth, float max_delay...)` | src/audio_engine.cpp:5575 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFlangerFb(float fb)` | src/audio_engine.cpp:5574 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFmDepth(float depth)` | src/audio_engine.cpp:5525 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFmParams(float depth, float cutoffHz, float resonance)` | src/audio_engine.cpp:5516 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetFxOrder(const uint8_t *fxIdx, uint8_t count)` | src/audio_engine.cpp:2547 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioSetGranular2Windows(uint8_t sampleIdx, const float* f0, const float* f1, int n)` | src/audio_engine.cpp:8066 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioSetJackBoostDb(float db)` | src/audio_engine.cpp:5362 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetLadderFilter(float cutoffHz, float resonance, bool on)` | src/audio_engine.cpp:5864 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetOutBoostDb(float db)` | src/audio_engine.cpp:5359 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetOutputOpen(bool open)` | src/audio_engine.cpp:5358 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetPhaser(float mix, float rateHz, float depth, float feedback, boo...)` | src/audio_engine.cpp:5735 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetPitchBend(float ratio)` | src/audio_engine.cpp:3005 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioSetQuality(uint8_t q)` | src/audio_engine.cpp:3270 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `audioSetResDelay(float level, float delay_ms, float feedback, float filter...)` | src/audio_engine.cpp:5606 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetReso(float note, float feedback, float damp, float mix, bool on)` | src/audio_engine.cpp:5806 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetResoEcho(float level, float feedback, float damp, float wild, floa...)` | src/audio_engine.cpp:5618 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetReverb(float level, float liveness, float damping, float xover_hz)` | src/audio_engine.cpp:5537 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetRingmod(float freqHz, float mix, bool on)` | src/audio_engine.cpp:5881 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetRingMode(uint8_t mode)` | src/audio_engine.cpp:5880 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetSampleRate(int sr)` | src/audio_engine.cpp:8883 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSetSampleVolume(float v)` | src/audio_engine.cpp:8459 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSetShape(SynthShape shape)` | src/audio_engine.cpp:2955 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioSetSlicer(float sliceSteps, uint8_t pattern, float depth, float len...)` | src/audio_engine.cpp:5725 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetT303Volume(float vol)` | src/audio_engine.cpp:2893 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioSetTape(float wow, float flutter, float age, float mix, bool on)` | src/audio_engine.cpp:5714 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetTremolo(float periodSteps, float depth, uint8_t shape, uint8_t mo...)` | src/audio_engine.cpp:5719 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSetVolume(float vol)` | src/audio_engine.cpp:2898 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioSetWavefold(float gain)` | src/audio_engine.cpp:5852 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSideActive()` | src/audio_engine.cpp:5116 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSideLoad()` | src/audio_engine.cpp:2662 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioSideLoadTake(int *avgPm, int *maxPm)` | src/audio_engine.cpp:5118 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSideStackFree()` | src/audio_engine.cpp:4924 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSideStackFree()` | src/audio_engine.cpp:4950 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSideVoices()` | src/audio_engine.cpp:4985 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSirenFx(float delayMs, float feedback, float tone, float reverb)` | src/audio_engine.cpp:3264 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `audioSirenJoy(float bendSemis, float lfoMul)` | src/audio_engine.cpp:3260 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `audioSirenSet(uint8_t voice, const SirenParams &p, bool gate, bool trigger)` | src/audio_engine.cpp:3252 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `audioSirenSounding()` | src/audio_engine.cpp:3271 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `audioSlicerDetect(uint8_t sampleIdx, int nCuts, float f0, float f1)` | src/audio_engine.cpp:8097 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSlicerResult(float* cuts)` | src/audio_engine.cpp:8105 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSmpReadCost(uint32_t *n, uint32_t *us, uint32_t *maxUs, bool resetMax)` | src/audio_engine.cpp:7645 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioSmpReads()` | src/audio_engine.cpp:7649 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioSmpUnderruns()` | src/audio_engine.cpp:7644 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioSpkCalBypass(bool on)` | src/audio_engine.cpp:4340 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSpkEqBandHz(int b)` | src/audio_engine.cpp:4274 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSpkEqResponseDb(const float* db, float hz)` | src/audio_engine.cpp:4355 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSpkEqSet(const float* db, bool on)` | src/audio_engine.cpp:4365 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSpkEqSpeaker(bool speakerOn)` | src/audio_engine.cpp:4370 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSpkProtHpHz()` | src/audio_engine.cpp:4341 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSpkProtResponseDb(float hz)` | src/audio_engine.cpp:4354 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSSCloseFiles()` | src/audio_engine.cpp:8577 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSSForceQuiesce()` | src/audio_engine.cpp:8578 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSSJobBusy()` | src/audio_engine.cpp:8576 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSSStreamActive()` | src/audio_engine.cpp:8572 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSSTick()` | src/audio_engine.cpp:8570 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioStoneAllNotesOff()` | src/audio_engine.cpp:7817 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneApplyWindow(float startFrac, float endFrac, bool loopMode)` | src/audio_engine.cpp:7830 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneGetLoopMode()` | src/audio_engine.cpp:7842 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneInit()` | src/audio_engine.cpp:7779 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneLengthMs()` | src/audio_engine.cpp:7796 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneLoadInfo(float* decodedSec, uint8_t* err)` | src/audio_engine.cpp:7794 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneNoteOff(uint8_t note)` | src/audio_engine.cpp:7813 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneNoteOn(uint8_t note, float velocity)` | src/audio_engine.cpp:7801 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStonePlayFrac()` | src/audio_engine.cpp:8438 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioStoneSetLoopMode(bool loop)` | src/audio_engine.cpp:7841 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStoneViewWave(float f0, float f1, uint8_t* out128)` | src/audio_engine.cpp:7795 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `audioStopAllSamples()` | src/audio_engine.cpp:8561 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioStopGranular2(uint8_t oscIdx, uint32_t atMs)` | src/audio_engine.cpp:8271 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioStopKey(uint8_t keyIdx)` | src/audio_engine.cpp:8348 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioStopSamplePreset(uint16_t preset)` | src/audio_engine.cpp:8604 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioStreamWorkersInit()` | src/audio_engine.cpp:8293 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioSW2Deactivate()` | src/audio_engine.cpp:6197 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSW2Init(float cutoff, float reso, float decay, uint8_t numVoices,...)` | src/audio_engine.cpp:6187 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioSW2SetBlend(float p2)` | src/audio_engine.cpp:6205 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303AllNotesOffEngine()` | src/audio_engine.cpp:5988 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303Duty(float duty)` | src/audio_engine.cpp:6074 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303Init(float cutoff, float reso, float envMod, float decay, uint...)` | src/audio_engine.cpp:5957 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303Joy(float x, float y)` | src/audio_engine.cpp:6028 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303NoteOff(uint8_t midiNote)` | src/audio_engine.cpp:5979 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303NoteOn(uint8_t midiNote, float vel)` | src/audio_engine.cpp:5965 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303Params(float cutoff, float reso, float envMod, float decay)` | src/audio_engine.cpp:6004 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303PitchBend(float ratio)` | src/audio_engine.cpp:6045 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303Pwm(float depth)` | src/audio_engine.cpp:6067 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303SetAmpEnv(float atkMs, float sus, float relMs)` | src/audio_engine.cpp:6010 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303SetDisto(bool on, float drv, float mix)` | src/audio_engine.cpp:6117 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303SetFilterType(uint8_t filterType)` | src/audio_engine.cpp:6172 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303SetSustain(float sustain)` | src/audio_engine.cpp:6018 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303Wave(uint8_t amyWave)` | src/audio_engine.cpp:6060 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303Wavefold(float depth)` | src/audio_engine.cpp:6133 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioT303WavefoldAsym(float depth)` | src/audio_engine.cpp:6158 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `audioTestLoadFail(int n)` | src/audio_engine.cpp:8491 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioTestMeasure()` | src/audio_engine.cpp:2569 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioTestMute(bool on)` | src/audio_engine.cpp:2567 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioTestMuted()` | src/audio_engine.cpp:2568 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioTestStatsGet(AudioTestStats* out)` | src/audio_engine.cpp:2570 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioTestTap(int16_t *stereo, int frames)` | src/audio_engine.cpp:2575 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `audioUnloadGranular2()` | src/audio_engine.cpp:8291 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioUnloadGranular2Slot(uint8_t sampleIdx)` | src/audio_engine.cpp:8285 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `audioUnloadKey(uint8_t k)` | src/audio_engine.cpp:8349 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `autoApply(const AutoLane& L, float delta, bool steer)` | src/auto_rec.inc:200 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoCount()` | src/auto_rec.inc:91 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoCtxGet(AutoCtx& c)` | src/auto_rec.inc:43 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoCtxSame(const AutoCtx& a, const AutoCtx& b)` | src/auto_rec.inc:70 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoCtxSet(const AutoCtx& c)` | src/auto_rec.inc:52 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoNorm(int k)` | src/auto_rec.inc:86 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoRecJoy()` | src/auto_rec.inc:172 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoRecKnob(int k, float delta)` | src/auto_rec.inc:143 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoRecStart()` | src/auto_rec.inc:111 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoRecStop()` | src/auto_rec.inc:117 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoRemoveNewest()` | src/auto_rec.inc:103 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `autoTick()` | src/auto_rec.inc:233 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `battDraw(char* buf, size_t bufN)` | src/modes/diag.inc:4 | [src/modes/diag.inc](communities/src_modes_diag_inc.md) |
| `Processor::begin(const SmpHeader &in, ProcOp op, int32_t amount, int32_t a...)` | engine/offline/process.cpp:377 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `SmpImporter::begin(const char* src, const char* cache, bool normalize)` | src/smp_import.cpp:136 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `SmpLiveWriter::begin(const char* src)` | src/smp_import.cpp:534 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `bgSum(int tx, int ty)` | src/hwv2/display_hwv2.cpp:27 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `bigPopupShow(const char* top, const char* val, const char* sub)` | src/main.cpp:4147 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `blamp_q15(uint32_t t, uint32_t dt)` | engine/dsp/osc.h:43 | [engine/dsp/osc.h](communities/engine_dsp_osc_h.md) |
| `blep(uint32_t ph, uint32_t inc)` | felucca/src/dsp.c:87 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `blep_q15(uint32_t t, uint32_t dt)` | engine/dsp/osc.h:14 | [engine/dsp/osc.h](communities/engine_dsp_osc_h.md) |
| `block_acc(q15 *dst, const q15 *src, int n = kBlock)` | engine/dsp/block.h:31 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_add(q15 *dst, const q15 *a, const q15 *b, int n = kBlock)` | engine/dsp/block.h:27 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_clear(q15 *dst, int n = kBlock)` | engine/dsp/block.h:24 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_copy(q15 *dst, const q15 *src, int n = kBlock)` | engine/dsp/block.h:25 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_copy_f(float *dst, const float *src, int n = kBlock)` | engine/dsp/block.h:109 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_f_to_q15(q15 *dst, const float *src, int n = kBlock)` | engine/dsp/block.h:85 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_f_to_q15(q15 *dst, const float *src, int n = kBlock)` | engine/dsp/block.h:107 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_fill(q15 *dst, q15 v, int n = kBlock)` | engine/dsp/block.h:15 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_gain(q15 *dst, const q15 *src, q15 g, int n = kBlock)` | engine/dsp/block.h:34 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_mac(q15 *dst, const q15 *src, q15 g, int n = kBlock)` | engine/dsp/block.h:37 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_mul(q15 *dst, const q15 *a, const q15 *b, int n = kBlock)` | engine/dsp/block.h:28 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_peak(const q15 *src, int n = kBlock)` | engine/dsp/block.h:112 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_q15_to_f(float *dst, const q15 *src, int n = kBlock)` | engine/dsp/block.h:71 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `block_q15_to_f(float *dst, const q15 *src, int n = kBlock)` | engine/dsp/block.h:106 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `bmChange(int d)` | src/beat_menu.inc:162 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmClose()` | src/beat_menu.inc:110 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmDraw()` | src/beat_menu.inc:246 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmEnc(int ea, int eb)` | src/beat_menu.inc:188 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmF2Tick()` | src/beat_menu.inc:313 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmF2Undo(uint8_t lb)` | src/beat_menu.inc:308 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmIsOpen()` | src/beat_menu.inc:109 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLenGet()` | src/beat_menu.inc:127 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLenKind()` | src/beat_menu.inc:121 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLenMax()` | src/beat_menu.inc:135 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLenMin()` | src/beat_menu.inc:146 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLenOk(int L)` | src/beat_menu.inc:151 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLens()` | src/beat_menu.inc:150 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLenSet(int target)` | src/beat_menu.inc:153 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLenStep(bool twice)` | src/beat_menu.inc:152 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmLineId(int i)` | src/beat_menu.inc:90 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmMetroClick(bool one)` | src/beat_menu.inc:339 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmMode(AppMode m)` | src/beat_menu.inc:116 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmN()` | src/beat_menu.inc:85 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmNewBar()` | src/beat_menu.inc:236 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmOctStep(int d)` | src/beat_menu.inc:91 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmOffset(int s, float joySwing)` | src/beat_menu.inc:227 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmOpen()` | src/beat_menu.inc:112 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmPolyLine()` | src/beat_menu.inc:82 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmPolyOn()` | src/beat_menu.inc:83 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmPolyToggle()` | src/beat_menu.inc:84 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmPushB()` | src/beat_menu.inc:192 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmStepFactor(int step, float joySwing)` | src/beat_menu.inc:240 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bmTick()` | src/beat_menu.inc:212 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `bootErr(const char *what)` | src/audio_engine.cpp:175 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `bootError()` | src/main.cpp:98 | [src/main.cpp § BOOT CHECKS (proposition 06)](communities/src_main_cpp_BOOT_CHECKS_proposition_06.md) |
| `bootTaskCheck(BaseType_t r, const char* name)` | src/main.cpp:93 | [src/main.cpp § BOOT CHECKS (proposition 06)](communities/src_main_cpp_BOOT_CHECKS_proposition_06.md) |
| `bpmF()` | src/main.cpp:185 | [src/main.cpp § MIDI CLOCK (proposition 07)](communities/src_main_cpp_MIDI_CLOCK_proposition_07.md) |
| `bpmToPot(int b)` | src/main.cpp:3167 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `braids_set_rate(int sr)` | engine/mi/braids/resources_sr.cpp:3629 | [engine/mi/braids/resources_sr.cpp](communities/engine_mi_braids_resources_sr_cpp.md) |
| `breakAnchorWeight(uint8_t slice)` | src/main.cpp:916 | [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](communities/src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) |
| `breakHeldPush(int8_t slice, uint8_t variant)` | src/main.cpp:941 | [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](communities/src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) |
| `breakHeldRelease(int8_t slice)` | src/main.cpp:954 | [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](communities/src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) |
| `breakHeldTop(int8_t &slice, uint8_t &variant)` | src/main.cpp:963 | [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](communities/src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) |
| `breakRandf()` | src/main.cpp:912 | [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](communities/src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) |
| `breakRandNext()` | src/main.cpp:907 | [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](communities/src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) |
| `breakSelectNext(uint8_t beatPos)` | src/main.cpp:924 | [src/main.cpp § BREAK STATE (probabilistic breakbeat generator)](communities/src_main_cpp_BREAK_STATE_probabilistic_breakbeat_generator.md) |
| `btnMap(AppMode m)` | src/main.cpp:4199 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `buildBlipGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:843 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildClapGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:713 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildDxGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:3394 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `buildHatClosedGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:772 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildHatGraph(GraphDesc &g, const Registry &reg, bool open)` | src/audio_engine.cpp:747 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildHatOpenGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:773 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildKickGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:599 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildMainGraph(GraphDesc &g)` | src/audio_engine.cpp:320 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `NoteMap::buildMap()` | src/NoteMap.cpp:66 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `buildModularGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:536 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildPadsGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:1205 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildRiseGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:874 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildSdFilePath()` | src/main.cpp:6183 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `buildSnareGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:673 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildSweepGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:811 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildT303Graph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:420 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildTomGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:637 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `buildZapGraph(GraphDesc &g, const Registry &reg)` | src/audio_engine.cpp:779 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `bvidEncodeFromGray(const uint8_t* gray, int srcW, int srcH, uint8_t* outFram...)` | src/main.cpp:5826 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `cable_unit(const rack_t *r, const rack_cable_t *c)` | ritual/core/rack.c:1052 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `calMeasureBlock(const int16_t *in, int frames)` | src/audio_engine.cpp:4523 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `SampleBank::can_unload(int id)` | engine/sampler/sample_bank.cpp:131 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `capture_tap()` | engine/sampler/capture.cpp:5 | [engine/sampler/capture.cpp](communities/engine_sampler_capture_cpp.md) |
| `cents_inc(int32_t pitch16, int32_t ct, int32_t fine)` | felucca/src/dsp.c:206 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `chained(const rack_t *r, int i)` | ritual/core/rack.c:550 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `Heap::check()` | engine/core/heap.cpp:76 | [engine/core/heap.cpp](communities/engine_core_heap_cpp.md) |
| `checkDoubleClick(uint32_t &lastMs, uint32_t windowMs=350)` | src/main.cpp:246 | [src/main.cpp § MIDI CLOCK (proposition 07)](communities/src_main_cpp_MIDI_CLOCK_proposition_07.md) |
| `chOf(uint8_t ch)` | simulator/sim_midi.cpp:13 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `chOf(uint8_t ch)` | src/midi_usb.cpp:77 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `chordKeyHeld(uint8_t row, uint8_t col)` | src/scale_menu.inc:276 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chordKeyOff(uint8_t row, uint8_t col)` | src/scale_menu.inc:269 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chordKeyOn(uint8_t row, uint8_t col, uint8_t note, uint8_t vel, uint...)` | src/scale_menu.inc:246 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chordNameOf(const uint8_t* n, int k, char* out, size_t sz)` | src/scale_menu.inc:160 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chordNotes(uint8_t note, uint8_t* out)` | src/scale_menu.inc:213 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chordOn(AppMode m)` | src/scale_menu.inc:208 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chordTick()` | src/scale_menu.inc:277 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chPlay(uint8_t mode, uint8_t t, uint8_t note, uint8_t vel, bool on)` | src/scale_menu.inc:230 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `chRecHas(uint8_t row, uint8_t col, int n, uint8_t note)` | src/scale_menu.inc:312 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `Sequencer::chunk(const SeqChunk &c)` | engine/core/sequencer.cpp:168 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::chunk(const PadHitChunk &c)` | engine/core/sequencer.cpp:272 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `clamp(int32_t v, int32_t lo, int32_t hi)` | felucca/src/dsp.c:70 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `clamp_i32(int32_t x, int32_t lo, int32_t hi)` | engine/dsp/q.h:87 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `clampf(float x)` | ritual/core/dx7.c:159 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `clampi(int v, int lo, int hi)` | ritual/core/dx7.c:16 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `clampi(int v, int lo, int hi)` | ritual/core/ui_internal.h:19 | [ritual/core/ui_internal.h](communities/ritual_core_ui_internal_h.md) |
| `Sequencer::clear()` | engine/core/sequencer.cpp:160 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::clear()` | engine/core/sequencer.cpp:263 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `SmpImporter::closeFiles()` | src/smp_import.cpp:517 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `codec_es8388_dual(int gainADb, int gainBDb)` | src/hwv2/codec_es8388.cpp:155 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `codec_es8388_dual(int, int)` | src/modes/duo.inc:35 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `codec_es8388_input(int sel, int gainDb)` | src/hwv2/codec_es8388.cpp:147 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `codec_es8388_input(int, int gainDb)` | src/modes/micro.inc:81 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `codec_es8388_mute(bool mute)` | src/hwv2/codec_es8388.cpp:141 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `codec_es8388_outputs(bool jack)` | src/hwv2/codec_es8388.cpp:137 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `codec_es8388_start(int sample_rate)` | src/hwv2/codec_es8388.cpp:72 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `colAttr(int x, int y)` | include/grv_color.h:47 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgBegin()` | include/grv_color.h:124 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgBegin()` | src/hwv2/color_hwv2.cpp:70 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colBgDisc(int, int, int, uint8_t)` | include/grv_color.h:127 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgDisc(int cx, int cy, int r, uint8_t c)` | src/hwv2/color_hwv2.cpp:87 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colBgDither(int, int, int, int, uint8_t, int)` | include/grv_color.h:129 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgDither(int x, int y, int w, int h, uint8_t c, int level)` | src/hwv2/color_hwv2.cpp:98 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colBgGet(int x, int y)` | include/grv_color.h:79 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgPx(int x, int y, uint8_t c)` | include/grv_color.h:74 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgPx(int, int, uint8_t)` | include/grv_color.h:125 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgRect(int, int, int, int, uint8_t)` | include/grv_color.h:126 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgRect(int x, int y, int w, int h, uint8_t c)` | src/hwv2/color_hwv2.cpp:83 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colBgRRect(int, int, int, int, int, uint8_t)` | include/grv_color.h:128 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgRRect(int x, int y, int w, int h, int r, uint8_t c)` | src/hwv2/color_hwv2.cpp:91 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colBgSprite(int, int, const char* const*, int, const uint8_t*)` | include/grv_color.h:131 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgSprite(int x, int y, const char* const* rows, int n, const uint8...)` | src/hwv2/color_hwv2.cpp:114 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colBgVGrad(int, int, int, int, uint8_t, uint8_t)` | include/grv_color.h:130 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colBgVGrad(int x, int y, int w, int h, uint8_t top, uint8_t bot)` | src/hwv2/color_hwv2.cpp:103 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colClear()` | include/grv_color.h:121 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colClear()` | src/hwv2/color_hwv2.cpp:50 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colFillUnset(int, int, uint8_t, uint8_t)` | include/grv_color.h:123 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colFillUnset(int y0, int y1, uint8_t fg, uint8_t bg)` | src/hwv2/color_hwv2.cpp:137 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colPhotoShow(const uint16_t* rgb565, uint32_t gen)` | include/grv_color.h:99 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colPhotoShow(const uint16_t*, uint32_t)` | include/grv_color.h:132 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colPixel(int x, int y, bool on)` | include/grv_color.h:101 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colPixelRgb(int x, int y, bool on)` | include/grv_color.h:116 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colRect(int, int, int, int, uint8_t, uint8_t = GC_UNSET)` | include/grv_color.h:122 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colRect(int x, int y, int w, int h, uint8_t fg, uint8_t bg)` | src/hwv2/color_hwv2.cpp:120 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `colRgb565To888(uint16_t p)` | include/grv_color.h:111 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `colTileSum(int tx, int ty)` | src/hwv2/color_hwv2.cpp:63 | [src/hwv2/color_hwv2.cpp](communities/src_hwv2_color_hwv2_cpp.md) |
| `command(uint8_t c, const uint8_t* data = nullptr, size_t bytes = 0)` | src/hwv2/display_hwv2.cpp:46 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `compile_plan(const GraphDesc &g, const Registry &reg, Heap &heap, int ...)` | engine/core/plan.cpp:438 | [engine/core/plan.cpp](communities/engine_core_plan_cpp.md) |
| `SampleBank::complete(const IoDone &d)` | engine/sampler/sample_bank.cpp:301 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `DigitalOscillator::ComputeDelay(int16_t midi_pitch)` | engine/mi/braids/digital_oscillator.cpp:76 | [engine/mi/braids/digital_oscillator.cpp](communities/engine_mi_braids_digital_oscillator_cpp.md) |
| `VirtualAnalogEngine::ComputeDetuning(float detune)` | engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp:65 | [engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp](communities/engine_mi_plaits_dsp_engine_virtual_analog_engine_cpp.md) |
| `AnalogOscillator::ComputePhaseIncrement(int16_t midi_pitch)` | engine/mi/braids/analog_oscillator.cpp:46 | [engine/mi/braids/analog_oscillator.cpp](communities/engine_mi_braids_analog_oscillator_cpp.md) |
| `DigitalOscillator::ComputePhaseIncrement(int16_t midi_pitch)` | engine/mi/braids/digital_oscillator.cpp:52 | [engine/mi/braids/digital_oscillator.cpp](communities/engine_mi_braids_digital_oscillator_cpp.md) |
| `conv_blobs(const int16_t *taps, int n, ConvBlob *out)` | engine/modules/fx2_modules.cpp:1218 | [engine/modules/fx2_modules.cpp](communities/engine_modules_fx2_modules_cpp.md) |
| `conv_builtin_ir(int which, int len, int16_t *out)` | engine/modules/fx2_modules.cpp:1216 | [engine/modules/fx2_modules.cpp](communities/engine_modules_fx2_modules_cpp.md) |
| `convertGifAnimToBvid(const String& path)` | src/main.cpp:5986 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `convertStep()` | src/audio_engine.cpp:6613 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `cookAndLoadDrumSamples()` | src/audio_engine.cpp:1373 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `cookDrumSample(std::vector<uint8_t> &out, bool (*build)(GraphDesc &, con...)` | src/audio_engine.cpp:1235 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `cordic_bins_scratch()` | engine/dsp/cordic.h:37 | [engine/dsp/cordic.h](communities/engine_dsp_cordic_h.md) |
| `cordic_polar(int32_t x, int32_t y, uint32_t &phase, uint32_t &mag)` | engine/dsp/cordic.h:16 | [engine/dsp/cordic.h](communities/engine_dsp_cordic_h.md) |
| `cordic_polar_bins(const int16_t *re, const int16_t *im, int n, Fn &&fn)` | engine/dsp/cordic.h:39 | [engine/dsp/cordic.h](communities/engine_dsp_cordic_h.md) |
| `cpuProbeStart()` | src/cpu_probe.cpp:32 | [src/cpu_probe.cpp](communities/src_cpu_probe_cpp.md) |
| `cpuProbeTake(char* out, size_t n, int* idlePct, bool reset)` | src/cpu_probe.cpp:39 | [src/cpu_probe.cpp](communities/src_cpu_probe_cpp.md) |
| `crashLastLine()` | src/crash_log.inc:79 | [src/crash_log.inc](communities/src_crash_log_inc.md) |
| `crashLogBoot()` | src/crash_log.inc:37 | [src/crash_log.inc](communities/src_crash_log_inc.md) |
| `crashReasonName(int r)` | src/crash_log.inc:16 | [src/crash_log.inc](communities/src_crash_log_inc.md) |
| `crashTestAbort()` | src/crash_log.inc:29 | [src/crash_log.inc](communities/src_crash_log_inc.md) |
| `crdToIdx(int x, int y)` | simulator/sim_leds.cpp:42 | [simulator/sim_leds.cpp](communities/simulator_sim_leds_cpp.md) |
| `crdToIdx(int x, int y)` | src/Leds.cpp:51 | [src/Leds.cpp](communities/src_Leds_cpp.md) |
| `crdToIdx(int x, int y)` | src/hwv2/leds_hwv2.cpp:19 | [src/hwv2/leds_hwv2.cpp](communities/src_hwv2_leds_hwv2_cpp.md) |
| `create_module(Memory &mem)` | engine/core/module.h:254 | [engine/core/module.h](communities/engine_core_module_h.md) |
| `ctrlLabelsFor(AppMode m)` | src/main.cpp:7158 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `ctrlLabelsForLogical(AppMode m)` | src/main.cpp:7165 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `curve_shape(float pct, float p)` | ritual/core/ui_graphs.c:174 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `data_callback(ma_device *dev, void *out, const void *in, ma_uint32 frames)` | simulator/audio_out_miniaudio.c:56 | [simulator/audio_out_miniaudio.c](communities/simulator_audio_out_miniaudio_c.md) |
| `dbAtFreq(float hz)` | simulator/sim_eq.cpp:142 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `SmpImporter::decodeMp3Frame()` | src/smp_import.cpp:325 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `degrees(float r)` | simulator/hal/Arduino.h:332 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `delay(uint32_t ms)` | simulator/hal/Arduino.h:115 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `delayMicroseconds(uint32_t us)` | simulator/hal/Arduino.h:119 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `depth_reset(rack_t *r, int slot)` | ritual/core/rack.c:1088 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `SampleBank::desired_blocks(const StreamSnap &sn, int64_t blk[], int64_t until[])` | engine/sampler/sample_bank.cpp:448 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `destroy_module(Heap &h, Module *m)` | engine/core/module.h:260 | [engine/core/module.h](communities/engine_core_module_h.md) |
| `Engine::destroy_rec(Rec &r)` | engine/core/engine.cpp:79 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `diagDraw(char* buf, size_t bufN)` | src/modes/diag.inc:36 | [src/modes/diag.inc](communities/src_modes_diag_inc.md) |
| `digitalRead(uint8_t pin)` | simulator/hal/Arduino.h:144 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `digitalWrite(uint8_t, uint8_t)` | simulator/hal/Arduino.h:143 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `dinWrite(const uint8_t* b, int n)` | src/midi_usb.cpp:21 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `dinWrite(const uint8_t*, int)` | src/midi_usb.cpp:61 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `dispatchMenuItem(MenuItem item)` | src/main.cpp:8360 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `displayCb(u8x8_t* u8x8, uint8_t msg, uint8_t, void*)` | src/hwv2/display_hwv2.cpp:92 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `displayTask(void*)` | src/main.cpp:14277 | [src/main.cpp § DISPLAY TASK](communities/src_main_cpp_DISPLAY_TASK.md) |
| `djApply(int d)` | src/modes/dj.inc:53 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djApplyAll()` | src/modes/dj.inc:61 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djBpmNow(int d)` | src/modes/dj.inc:192 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djBrMove(int d)` | src/modes/dj.inc:28 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djBrowse(const char* path)` | src/modes/browser.inc:11 | [src/modes/browser.inc](communities/src_modes_browser_inc.md) |
| `djBrowseMove(int d)` | src/modes/browser.inc:47 | [src/modes/browser.inc](communities/src_modes_browser_inc.md) |
| `djBrowseUp()` | src/modes/browser.inc:36 | [src/modes/browser.inc](communities/src_modes_browser_inc.md) |
| `djButton(uint8_t btn, bool pressed)` | src/modes/dj.inc:239 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djCue(int d, int k, bool longPress)` | src/modes/dj.inc:101 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djDeckDraw(int d, int y, char* buf, size_t bufN)` | src/modes/dj.inc:346 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djDetect(int d)` | src/modes/dj.inc:146 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djDraw(char* buf, size_t bufN)` | src/modes/dj.inc:442 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djDrawBrowser(char* buf, size_t bufN)` | src/modes/dj.inc:406 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djEnc(int ea, int eb)` | src/modes/dj.inc:273 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djEnter(uint8_t prev)` | src/modes/dj.inc:231 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djEntryPath(char* out, size_t n)` | src/modes/browser.inc:53 | [src/modes/browser.inc](communities/src_modes_browser_inc.md) |
| `djExit(uint8_t next)` | src/modes/dj.inc:237 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djGateMode()` | src/main.cpp:1424 | [src/main.cpp § DJ MODE](communities/src_main_cpp_DJ_MODE.md) |
| `djGateService()` | src/main.cpp:16620 | [src/main.cpp § SETUP](communities/src_main_cpp_SETUP.md) |
| `djKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/dj.inc:254 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djLabels()` | src/modes/dj.inc:226 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djLeds()` | src/modes/dj.inc:482 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djLoad(int d)` | src/modes/dj.inc:63 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djLoopSet(int d)` | src/modes/dj.inc:89 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/dj.inc:244 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djOpen()` | src/modes/browser.inc:58 | [src/modes/browser.inc](communities/src_modes_browser_inc.md) |
| `djPeaksStep()` | src/audio_engine.cpp:7110 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `djPlay()` | src/modes/dj.inc:238 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djPlayToggle(int d)` | src/modes/dj.inc:84 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djPos()` | src/audio_engine.cpp:6845 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `djPotLive(int i, char* out, size_t n, float* norm)` | src/modes/dj.inc:282 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djPots()` | src/modes/dj.inc:289 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djPush(int d)` | src/modes/dj.inc:277 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djRecDrain()` | src/modes/dj.inc:134 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djRecording()` | src/modes/dj.inc:133 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djRecToggle()` | src/modes/dj.inc:110 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djScroll(int d, int det)` | src/modes/dj.inc:213 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djSendBlob()` | src/audio_engine.cpp:6800 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `djService()` | src/audio_engine.cpp:6874 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `djSpawnGrain()` | src/audio_engine.cpp:6853 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `djStart()` | src/audio_engine.cpp:6833 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `djStutter(int d)` | src/modes/dj.inc:95 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djStutterFrames(float sec)` | src/audio_engine.cpp:8770 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `djSync(int d)` | src/modes/dj.inc:193 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djTick()` | src/modes/dj.inc:311 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `djTune(float speed)` | src/audio_engine.cpp:6796 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `dlSyncEdited(rack_slot_t *s, int i)` | src/main.cpp:3624 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `dlSyncPin(rack_slot_t *s)` | src/main.cpp:3615 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `dma_underrun_cb(i2s_chan_handle_t, i2s_event_data_t *, void *)` | src/audio_out_esp32.cpp:38 | [src/audio_out_esp32.cpp](communities/src_audio_out_esp32_cpp.md) |
| `Engine::do_note_off(int note)` | engine/core/engine.cpp:301 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::do_note_on(int note, int velocity127)` | engine/core/engine.cpp:277 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `dr2DecFromCode(uint8_t c)` | src/main.cpp:606 | [src/main.cpp § DRUM2 STATE](communities/src_main_cpp_DRUM2_STATE.md) |
| `dr2DecFromPot(float v)` | src/main.cpp:605 | [src/main.cpp § DRUM2 STATE](communities/src_main_cpp_DRUM2_STATE.md) |
| `dr2DecToPot(float ms)` | src/main.cpp:609 | [src/main.cpp § DRUM2 STATE](communities/src_main_cpp_DRUM2_STATE.md) |
| `dr2LenChange(bool twice)` | src/main.cpp:5714 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `dr2Played()` | src/main.cpp:5703 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `dr2RecomputeActivePatFilled()` | src/main.cpp:760 | [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](communities/src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) |
| `dr2RecordNearestSlot(uint8_t* outBeat, uint8_t* outStep, uint8_t* outMicro)` | src/main.cpp:770 | [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](communities/src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) |
| `dr2T303ClearOtherNotes(uint8_t beat, uint8_t step, uint8_t micro, uint8_t except...)` | src/main.cpp:707 | [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](communities/src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) |
| `dr2TriggerSynth(uint8_t noteIdx, float vel)` | src/main.cpp:739 | [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](communities/src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) |
| `dr2TriggerT303(uint8_t noteIdx, float vel)` | src/main.cpp:745 | [src/main.cpp § DR2 STATE (hierarchical 4.4.4 drum sequencer)](communities/src_main_cpp_DR2_STATE_hierarchical_4_4_4_drum_sequencer.md) |
| `draw_algo(u8g2_t *g, gui_rect_t box, const dx7_patch_t *p, int sel_op)` | ritual/core/ui_graphs.c:561 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_chorus_graph(u8g2_t *g, gui_rect_t box, int mode, int mix)` | ritual/core/ui_graphs.c:426 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_comb(u8g2_t *g, gui_rect_t box, float fb_pct, float mix)` | ritual/core/ui_graphs.c:341 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_comp_graph(u8g2_t *g, gui_rect_t box, int thr, int ratio, int gain)` | ritual/core/ui_graphs.c:480 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_curve_seg(u8g2_t *g, int x0, int y0, int x1, int y1, float pct)` | ritual/core/ui_graphs.c:181 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_delay_graph(u8g2_t *g, gui_rect_t box, int mix, int ms, int fb)` | ritual/core/ui_graphs.c:446 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_eg_editor(u8g2_t *g, gui_rect_t box, const dx7_op_t *o, int sel)` | ritual/core/ui_graphs.c:576 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_eg_graph(u8g2_t *g, gui_rect_t box, const rack_slot_t *s, int sel)` | ritual/core/ui_graphs.c:359 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_engine_preview(u8g2_t *g, gui_rect_t box, int engine, float timbre, floa...)` | ritual/core/ui_graphs.c:65 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_env(u8g2_t *g, gui_rect_t box, const env_params_t *e)` | ritual/core/ui_graphs.c:193 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_eq_graph(u8g2_t *g, gui_rect_t box, int low, int mid, int midf, in...)` | ritual/core/ui_graphs.c:498 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_filter(u8g2_t *g, gui_rect_t box, int type, float cutoff_hz, flo...)` | ritual/core/ui_graphs.c:239 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_follow_graph(u8g2_t *g, gui_rect_t box, float atk, float rel, float gain)` | ritual/core/ui_graphs.c:521 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_fx_module(u8g2_t *g, gui_rect_t box, const rack_slot_t *ms)` | ritual/core/ui_graphs.c:540 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_mi_preview(u8g2_t *g, gui_rect_t box, int model, float timbre, float...)` | ritual/core/ui_graphs.c:33 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_ms_curve(u8g2_t *g, gui_rect_t box, const ms_lane_t *l, int steps)` | ritual/core/ui_graphs.c:326 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_reverb_graph(u8g2_t *g, gui_rect_t box, int mix, int decay, int size, ...)` | ritual/core/ui_graphs.c:462 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_sample_graph(u8g2_t *g, gui_rect_t box, const audio_sample_info_t *in,...)` | ritual/core/ui_graphs.c:391 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_sat(u8g2_t *g, gui_rect_t box, int mode, float drive, float mix)` | ritual/core/ui_graphs.c:276 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `draw_wave(u8g2_t *g, gui_rect_t box, int wave, float pulse_width, f...)` | ritual/core/ui_graphs.c:9 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `drawBigPopup()` | src/main.cpp:11116 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `drawBtnRow(AppMode m, int y)` | src/main.cpp:7336 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `drawClearAsk()` | src/main.cpp:11083 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `drawKey(const Key& k, bool held)` | simulator/sim_window_hwv2.cpp:294 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `drawLabel(int x, int y, const char* text, SDL_Color col)` | simulator/sim_window.cpp:336 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `drawLed(const Led& d)` | simulator/sim_window_hwv2.cpp:302 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `drawMixer(char *buf, size_t bufSz)` | src/main.cpp:7847 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `drawMsg()` | src/main.cpp:11130 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `drawOled()` | simulator/sim_window.cpp:257 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `drawPotPopup()` | src/main.cpp:11359 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `drawSampleWin(const uint8_t* wave, float v0, float v1, float st, float ...)` | src/main.cpp:4428 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `drawScreen(bool blockWait)` | src/main.cpp:11498 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `drawSs2Slots(int y)` | src/main.cpp:7799 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `drawVolPopup()` | src/main.cpp:7548 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `Multiplexer::dRead(uint8_t addr)` | simulator/sim_mux.cpp:71 | [simulator/sim_mux.cpp](communities/simulator_sim_mux_cpp.md) |
| `Multiplexer::dRead(uint8_t addr)` | src/mux.cpp:28 | [src/mux.cpp](communities/src_mux_cpp.md) |
| `driveShape(uint8_t type, int ch, float x, float pre, float invPk)` | src/audio_engine.cpp:1861 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `dropBlockPeaks(SmpSource &s)` | src/audio_engine.cpp:6455 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `drum2AltPopup(uint8_t pad, uint8_t mod)` | src/main.cpp:15260 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `drum2PlayMod(uint8_t pi, uint8_t mod, float vel, uint8_t pitch, float ...)` | src/main.cpp:15237 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `drumFnv(const uint8_t *p, size_t n)` | src/audio_engine.cpp:1357 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `drumJoyTick()` | src/main.cpp:5775 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `drumKeepCopy(const std::vector<uint8_t> &f)` | src/audio_engine.cpp:1362 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `drumVolFromPot(float p)` | src/main.cpp:567 | [src/main.cpp § DRUM2 STATE](communities/src_main_cpp_DRUM2_STATE.md) |
| `drumVolStr(char* buf, size_t n, float v)` | src/main.cpp:570 | [src/main.cpp § DRUM2 STATE](communities/src_main_cpp_DRUM2_STATE.md) |
| `drvClamp(float x, float m)` | src/audio_engine.cpp:1859 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `drw_level(const int16_t *p, uint32_t k)` | felucca/src/eng_wheel.c:123 | [felucca/src/eng_wheel.c](communities/felucca_src_eng_wheel_c.md) |
| `drw_part(const track_t *t)` | felucca/src/eng_wheel.c:120 | [felucca/src/eng_wheel.c](communities/felucca_src_eng_wheel_c.md) |
| `drw_ratio(uint32_t k, uint32_t x)` | felucca/src/eng_wheel.c:73 | [felucca/src/eng_wheel.c](communities/felucca_src_eng_wheel_c.md) |
| `duoApply()` | src/modes/duo.inc:38 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoBlock(const int16_t *in, int frames)` | src/audio_engine.cpp:4055 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `duoButton(uint8_t btn, bool pressed)` | src/modes/duo.inc:295 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoDeckDraw(int c, int y, bool hw, char* buf, size_t bufN)` | src/modes/duo.inc:413 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoDraw(char* buf, size_t bufN)` | src/modes/duo.inc:460 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoEnc(int ea, int eb)` | src/modes/duo.inc:345 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoEng(int c)` | src/modes/duo.inc:74 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoEnter(uint8_t prev)` | src/modes/duo.inc:284 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoExit(uint8_t next)` | src/modes/duo.inc:285 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoFiltStr(float f, char* o, size_t n)` | src/modes/duo.inc:50 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/duo.inc:302 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoLabels()` | src/modes/duo.inc:279 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoLeds()` | src/modes/duo.inc:505 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/duo.inc:364 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoPlay()` | src/modes/duo.inc:294 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoPotLive(int i, char* out, size_t n, float* norm)` | src/modes/duo.inc:324 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoPots()` | src/modes/duo.inc:330 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoPush(int c)` | src/modes/duo.inc:384 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTick()` | src/modes/duo.inc:385 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsDelay(int c)` | src/modes/duo.inc:125 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsDirect(int c, bool hold)` | src/modes/duo.inc:190 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsJump(int c, int32_t samples)` | src/modes/duo.inc:175 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsLive(int c)` | src/modes/duo.inc:131 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsPath(int c, char* o, size_t n)` | src/modes/duo.inc:75 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsPause(int c)` | src/modes/duo.inc:139 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsPlay(int c)` | src/modes/duo.inc:163 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsPrepTick()` | src/modes/duo.inc:76 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsPunch()` | src/modes/duo.inc:209 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsReopen(int c, bool writer)` | src/modes/duo.inc:220 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsService()` | src/modes/duo.inc:232 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `duoTsToggle(int c)` | src/modes/duo.inc:169 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `dx7_algorithm_adjust(dx7_patch_t *p, int dir)` | ritual/core/dx7.c:107 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_amp(int level)` | ritual/core/dx7.c:11 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_carrier_mask(int algorithm)` | engine/modules/dx7_voice.cpp:188 | [engine/modules/dx7_voice.cpp](communities/engine_modules_dx7_voice_cpp.md) |
| `dx7_convert(const dx7_patch_t &p)` | ritual/platform/engine/dx7_convert.cpp:7 | [ritual/platform/engine/dx7_convert.cpp](communities/ritual_platform_engine_dx7_convert_cpp.md) |
| `dx7_eg_adjust(dx7_patch_t *p, int op, int point, dx7_eg_field_t field, ...)` | ritual/core/dx7.c:80 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_eg_format(const dx7_patch_t *p, int op, int point, dx7_eg_field_t f...)` | ritual/core/dx7.c:98 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_env_value(int level)` | ritual/core/dx7.c:12 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_feedback_adjust(dx7_patch_t *p, int dir)` | ritual/core/dx7.c:114 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_feedback_format(const dx7_patch_t *p, char *out, size_t n)` | ritual/core/dx7.c:124 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_load_factory(dx7_patch_t *p, int index)` | ritual/core/dx7.c:6 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_op_adjust(dx7_patch_t *p, int op, dx7_op_param_t id, int dir)` | ritual/core/dx7.c:18 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_op_format(const dx7_patch_t *p, int op, dx7_op_param_t id, char *ou...)` | ritual/core/dx7.c:63 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_op_label(dx7_op_param_t id)` | ritual/core/dx7.c:58 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_ratio(const dx7_op_t *o)` | ritual/core/dx7.h:42 | [ritual/core/dx7.h](communities/ritual_core_dx7_h.md) |
| `dx7_value_adjust(dx7_patch_t *p, int op, int v, int dir)` | ritual/core/dx7.c:136 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_value_format(const dx7_patch_t *p, int op, int v, char *out, size_t n)` | ritual/core/dx7.c:144 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_value_get(const dx7_patch_t *p, int op, int v)` | ritual/core/dx7.c:175 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_value_label(int op, int v)` | ritual/core/dx7.c:152 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_value_set(dx7_patch_t *p, int op, int v, float x)` | ritual/core/dx7.c:190 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_value_steps(int op, int v)` | ritual/core/dx7.c:211 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dx7_value_valid(int op, int v)` | ritual/core/dx7.c:131 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `dxAfterLoad()` | src/modes/drums2.inc:1426 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxAllOff()` | src/audio_engine.cpp:3466 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxAlt(uint8_t pat, uint8_t pad, uint8_t s)` | src/modes/drums2.inc:173 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxAltPopup(uint8_t a, const char* what)` | src/modes/drums2.inc:822 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxBankFlip()` | src/modes/drums2.inc:816 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxButton(uint8_t btn, bool pressed)` | src/modes/drums2.inc:908 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxChoke(uint8_t pad, uint8_t fadeMs)` | src/modes/drums2.inc:517 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxCond(uint8_t pat, uint8_t pad, uint8_t s)` | src/modes/drums2.inc:175 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxCondFmt(uint8_t c, char* o, size_t n, float* norm)` | src/modes/drums2.inc:1058 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxCondOk(uint8_t p, uint8_t c)` | src/modes/drums2.inc:549 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxCurPat()` | src/modes/drums2.inc:746 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxDraw(char* buf, size_t bufN)` | src/modes/drums2.inc:1277 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxEngineInit()` | src/audio_engine.cpp:3392 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxEnsure()` | src/modes/drums2.inc:244 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxEnter(uint8_t prev)` | src/modes/drums2.inc:876 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxExit(uint8_t next)` | src/modes/drums2.inc:877 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFactoryModel(uint8_t pad)` | src/modes/drums2.inc:180 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFactoryPad(uint8_t i)` | src/modes/drums2.inc:233 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFamilyName(uint8_t m)` | src/modes/drums2.inc:194 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFileName(uint8_t pad)` | src/modes/drums2.inc:195 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFill()` | src/modes/drums2.inc:548 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFire(uint8_t pat, uint8_t st)` | src/modes/drums2.inc:572 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFirstHeld()` | src/modes/drums2.inc:823 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFmt(int k, char* o, size_t n, float* norm)` | src/modes/drums2.inc:1051 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxFmtOf(uint8_t p, uint8_t dxSnd, int k, char* o, size_t n, float...)` | src/modes/drums2.inc:1021 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGestClear(uint8_t pat)` | src/modes/drums2.inc:719 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGestCopy(uint8_t src, uint8_t dst)` | src/modes/drums2.inc:730 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGestLiveNext(int gn)` | src/modes/drums2.inc:741 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGestPick(uint8_t pat)` | src/modes/drums2.inc:701 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGestQueueNow(uint8_t pat)` | src/modes/drums2.inc:714 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGestSetNow(uint8_t pat)` | src/modes/drums2.inc:708 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGr()` | src/modes/drums2.inc:607 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGrFmt(int k, char* o, size_t n, float* norm)` | src/modes/drums2.inc:1059 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGridRows()` | src/modes/drums2.inc:1274 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxGrooveCycle()` | src/modes/drums2.inc:608 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxHasLock(uint8_t pat, uint8_t pad, uint8_t step)` | src/modes/drums2.inc:458 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxHistPush(uint8_t pad, const char* path)` | src/modes/drums2.inc:377 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxHit(uint8_t pad, float vel, float semi = 0.0f, float decMul =...)` | src/modes/drums2.inc:487 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float de...)` | src/modes/drums2.inc:529 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxHitStep(uint8_t pat, uint8_t pad, uint8_t step)` | src/modes/drums2.inc:542 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxIsMetal(uint8_t pad)` | src/modes/drums2.inc:171 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxJoy(float x)` | src/audio_engine.cpp:3473 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxJoyBurst()` | src/modes/drums2.inc:1242 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxJoySet(float jx, float jy)` | src/modes/drums2.inc:1236 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/drums2.inc:948 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxKnob(int k, int v)` | src/audio_engine.cpp:3444 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxLabels()` | src/modes/drums2.inc:869 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxLeds()` | src/modes/drums2.inc:1390 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxLen()` | src/modes/drums2.inc:178 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxLenChange(bool twice)` | src/modes/drums2.inc:765 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxLenOf(uint8_t pad)` | src/modes/drums2.inc:177 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` | src/modes/drums2.inc:1052 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxLkVal(int k, const int8_t* l)` | src/modes/drums2.inc:462 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxLoad(int inst)` | src/audio_engine.cpp:3433 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxLoopTick()` | src/modes/drums2.inc:658 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/drums2.inc:920 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxModelName(uint8_t m)` | src/modes/drums2.inc:187 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxNoteOff(uint8_t note)` | src/audio_engine.cpp:3458 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxNoteOn(uint8_t note, int vel)` | src/audio_engine.cpp:3452 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxOffsetMs(uint8_t cs, unsigned long stepMs)` | src/modes/drums2.inc:612 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxOn(uint8_t pat, uint8_t pad, uint8_t s)` | src/modes/drums2.inc:172 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPadName(uint8_t pad)` | src/modes/drums2.inc:200 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPadUsed(uint8_t pad)` | src/modes/drums2.inc:1385 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPageNext()` | src/modes/drums2.inc:785 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPages()` | src/modes/drums2.inc:179 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxParName(int k)` | src/modes/drums2.inc:815 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxParNameOf(uint8_t p, uint8_t snd, int k)` | src/modes/drums2.inc:800 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPatClear()` | src/modes/drums2.inc:753 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPatFilled(uint8_t pat)` | src/modes/drums2.inc:748 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPatStep(int d)` | src/modes/drums2.inc:745 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpDead(const char* path)` | src/modes/drums2.inc:348 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpDeadLearn(const char* path)` | src/modes/drums2.inc:349 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpDirLearn(const char* dir)` | src/modes/drums2.inc:325 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpDirPick()` | src/modes/drums2.inc:330 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpDirUses(const char* dir)` | src/modes/drums2.inc:315 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpDone(uint8_t pad, const String& full)` | src/modes/drums2.inc:387 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpEligible(const char* n, bool isDir)` | src/modes/drums2.inc:354 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPendHas(int32_t n)` | src/modes/drums2.inc:622 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpFail()` | src/modes/drums2.inc:366 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPick(uint8_t pad, bool quiet)` | src/modes/drums2.inc:304 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPickEnsure()` | src/modes/drums2.inc:298 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpInDir(const char* path, const char* dir)` | src/modes/drums2.inc:309 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPlayedOf(uint8_t pad)` | src/modes/drums2.inc:605 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPolyOf(uint8_t pat)` | src/modes/drums2.inc:154 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPolyOn()` | src/modes/drums2.inc:155 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPolyToggle()` | src/modes/drums2.inc:1157 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpOpen()` | src/modes/drums2.inc:359 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPotLive(int i, char* out, size_t n, float* norm)` | src/modes/drums2.inc:1063 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPots()` | src/modes/drums2.inc:1171 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpPathUsed(const char* path, uint8_t pad)` | src/modes/drums2.inc:320 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpRestart()` | src/modes/drums2.inc:365 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxpTick()` | src/modes/drums2.inc:395 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPyAdvance(uint32_t frac)` | src/modes/drums2.inc:589 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPyClearPat(uint8_t pat)` | src/modes/drums2.inc:715 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPyFill(uint8_t pad, int target)` | src/modes/drums2.inc:1104 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPyIdx(uint8_t pad, int64_t pos)` | src/modes/drums2.inc:585 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPyPos(uint32_t frac)` | src/modes/drums2.inc:584 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxPyReset()` | src/modes/drums2.inc:156 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxQueue(uint8_t pat)` | src/modes/drums2.inc:693 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxRecHit(uint8_t pad)` | src/modes/drums2.inc:1006 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxResetKit()` | src/modes/drums2.inc:881 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxResetPoll()` | src/modes/drums2.inc:896 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxRyEdit(int k, int m)` | src/modes/drums2.inc:1140 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxRyFmt(int k, char* o, size_t n, float* norm)` | src/modes/drums2.inc:1042 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxRyPage()` | src/modes/drums2.inc:810 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSchedule(int32_t n, uint8_t pat, uint8_t st, uint32_t at)` | src/modes/drums2.inc:623 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSendPad(uint8_t i)` | src/modes/drums2.inc:206 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSendPatch()` | src/audio_engine.cpp:3413 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `dxSeq16()` | src/modes/drums2.inc:1481 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a)` | src/modes/drums2.inc:174 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSetCond(uint8_t pat, uint8_t pad, uint8_t s, uint8_t c)` | src/modes/drums2.inc:176 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSetModel(uint8_t pad, int m)` | src/modes/drums2.inc:826 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxShownPat()` | src/modes/drums2.inc:747 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSmpAssign(bool load)` | src/modes/drums2.inc:218 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSmpBack(uint8_t pad)` | src/modes/drums2.inc:450 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSmpCount(int except)` | src/modes/drums2.inc:231 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSmpLenMs(int dec)` | src/modes/drums2.inc:485 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSmpLoad(uint8_t pad)` | src/modes/drums2.inc:212 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSmpSet(uint8_t pad, const char* path, bool play)` | src/modes/drums2.inc:382 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSndEdit(uint8_t p, uint8_t dxSnd, int k, float d, float& acc)` | src/modes/drums2.inc:1075 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSndLabel()` | src/modes/drums2.inc:813 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSndLabelOf(uint8_t p, uint8_t snd)` | src/modes/drums2.inc:796 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSndNext()` | src/modes/drums2.inc:814 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSndPages()` | src/modes/drums2.inc:812 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSndPagesOf(uint8_t p)` | src/modes/drums2.inc:792 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSndReal()` | src/modes/drums2.inc:811 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSrc(uint8_t pad)` | src/modes/drums2.inc:170 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxSrcOf(uint8_t m)` | src/modes/drums2.inc:62 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxStepTick()` | src/modes/drums2.inc:628 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxStreamOn(uint8_t q)` | src/modes/drums2.inc:466 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxStreamRoom(uint8_t pad)` | src/modes/drums2.inc:471 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxTick()` | src/modes/drums2.inc:1250 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `dxUsesFill()` | src/modes/drums2.inc:891 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `Sequencer::emit(bool on, int note, int vel)` | engine/core/sequencer.cpp:175 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::emit(int pad, int level, bool release)` | engine/core/sequencer.cpp:283 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `encDetents(int e, int d)` | simulator/sim_window_hwv2.cpp:187 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `endSession()` | src/hw_test.cpp:192 | [src/hw_test.cpp](communities/src_hw_test_cpp.md) |
| `endsWithNoCase(const char* s, const char* ext)` | src/smp_import.cpp:45 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `enqueue(uint8_t r, uint8_t c, bool down)` | src/hwv2/hwv2_map.cpp:23 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `enqueueEvent(uint8_t row, uint8_t col, bool pressed)` | src/keyboard.cpp:65 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `ensureLabelFont()` | simulator/sim_window.cpp:319 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `ensureMpg123()` | simulator/sim_mp3dec.cpp:133 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `env_tick(track_t *t, voice_t *v)` | src/felucca_host.c:398 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `eqRun(int16_t *stereo, int frames, SpkBq* bq, float (*z)[2][2],...)` | src/audio_engine.cpp:4376 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `err_name(Err e)` | engine/core/plan.cpp:5 | [engine/core/plan.cpp](communities/engine_core_plan_cpp.md) |
| `esc(s)` | src/hwv2/wifi_xfer.cpp:51 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `esp_get_free_heap_size()` | simulator/hal/Arduino.h:328 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `esp_get_minimum_free_heap_size()` | simulator/hal/Arduino.h:329 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `esp_partition_erase_range(const esp_partition_t*, size_t, size_t)` | simulator/hal/esp_partition.h:39 | [simulator/hal/esp_partition.h](communities/simulator_hal_esp_partition_h.md) |
| `esp_partition_find_first(int, int, const char*)` | simulator/hal/esp_partition.h:30 | [simulator/hal/esp_partition.h](communities/simulator_hal_esp_partition_h.md) |
| `esp_partition_munmap(esp_partition_mmap_handle_t)` | simulator/hal/esp_partition.h:46 | [simulator/hal/esp_partition.h](communities/simulator_hal_esp_partition_h.md) |
| `esp_partition_read(const esp_partition_t*, size_t, void*, size_t)` | simulator/hal/esp_partition.h:33 | [simulator/hal/esp_partition.h](communities/simulator_hal_esp_partition_h.md) |
| `esp_partition_write(const esp_partition_t*, size_t, const void*, size_t)` | simulator/hal/esp_partition.h:36 | [simulator/hal/esp_partition.h](communities/simulator_hal_esp_partition_h.md) |
| `exp2_scale(uint32_t base, int32_t x)` | engine/dsp/phase.h:29 | [engine/dsp/phase.h](communities/engine_dsp_phase_h.md) |
| `expApplyFx()` | src/main.cpp:2008 | [src/main.cpp § GRANULAR2 STATE](communities/src_main_cpp_GRANULAR2_STATE.md) |
| `expComputeNote(float joyY)` | src/main.cpp:1985 | [src/main.cpp § GRANULAR2 STATE](communities/src_main_cpp_GRANULAR2_STATE.md) |
| `extClockActive()` | src/main.cpp:183 | [src/main.cpp § MIDI CLOCK (proposition 07)](communities/src_main_cpp_MIDI_CLOCK_proposition_07.md) |
| `f_to_q15(float x)` | engine/dsp/block.h:63 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `f_to_q15(float x)` | engine/dsp/block.h:105 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `f_to_q15_c(float x)` | engine/dsp/block.h:47 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `SmpImporter::fail(uint8_t err)` | src/smp_import.cpp:512 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `Processor::fast_bytes(ProcOp op)` | engine/offline/process.cpp:103 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `fe_active_mask(void)` | src/felucca_host.c:423 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_all_off(void)` | src/felucca_host.c:394 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_alloc(size_t n)` | src/felucca_host.c:123 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_cat_count(void)` | src/felucca_host.c:97 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_cat_name(int c)` | src/felucca_host.c:98 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_engine_name(int e)` | src/felucca_host.c:83 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_init(void)` | src/felucca_host.c:138 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_inst_cat(int i)` | src/felucca_host.c:95 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_inst_count(void)` | src/felucca_host.c:84 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_inst_engine(int i)` | src/felucca_host.c:96 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_inst_gain(int i)` | src/felucca_host.c:85 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_inst_knob(int i, int k)` | src/felucca_host.c:215 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_inst_mono(int i)` | src/felucca_host.c:87 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_inst_name(int i)` | src/felucca_host.c:86 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_knob_get(int k)` | src/felucca_host.c:242 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_knob_label(int e, int k)` | src/felucca_host.c:107 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_knob_range(int e, int k, int *mn, int *mx)` | src/felucca_host.c:113 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_knob_set(int k, int v)` | src/felucca_host.c:256 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_load_inst(int i)` | src/felucca_host.c:182 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_load_inst_hold(int i, int hold)` | src/felucca_host.c:175 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_note_off(uint8_t note)` | src/felucca_host.c:372 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_note_on(uint8_t note, uint8_t vel)` | src/felucca_host.c:302 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_part(int p)` | src/felucca_host.c:158 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_render(int32_t *out)` | src/felucca_host.c:500 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_render_begin(void)` | src/felucca_host.c:431 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_render_end(int32_t *out)` | src/felucca_host.c:494 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_render_stopped(uint32_t stopped)` | src/felucca_host.c:493 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_render_voices(int32_t *out, uint32_t mask, uint32_t *stopped)` | src/felucca_host.c:436 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_set_joy(int bend16, int cut)` | src/felucca_host.c:395 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_set_voice_cap(int n)` | src/felucca_host.c:351 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_voice_cap(void)` | src/felucca_host.c:348 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_voice_cap_of(int p)` | src/felucca_host.c:349 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `fe_voices_active(void)` | src/felucca_host.c:341 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `feApplySound()` | src/main.cpp:2311 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `feCapMax(int pt)` | src/audio_engine.cpp:5063 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `CaptureTap::feed(const q15 *l, const q15 *r, int n, const Transport *t, co...)` | engine/sampler/capture.cpp:47 | [engine/sampler/capture.cpp](communities/engine_sampler_capture_cpp.md) |
| `feFinish(bool side)` | src/audio_engine.cpp:5011 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `feHostInit()` | src/audio_engine.cpp:3327 | [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](communities/src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) |
| `feluApplyP4P7()` | src/main.cpp:8609 | [src/main.cpp § MOD2 HELPERS](communities/src_main_cpp_MOD2_HELPERS.md) |
| `feluParamVal(uint8_t pi)` | src/main.cpp:8604 | [src/main.cpp § MOD2 HELPERS](communities/src_main_cpp_MOD2_HELPERS.md) |
| `fePart(int part)` | src/audio_engine.cpp:3509 | [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](communities/src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) |
| `fePush(FeCmd c)` | src/audio_engine.cpp:3312 | [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](communities/src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) |
| `feRateSwitch(bool toEco)` | src/audio_engine.cpp:3332 | [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](communities/src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) |
| `feService()` | src/audio_engine.cpp:3344 | [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](communities/src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) |
| `feStart()` | src/audio_engine.cpp:4986 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `Processor::fetch(FrameReader &r, int64_t start, uint32_t n, q15 *dst)` | engine/offline/process.cpp:107 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `feVoiceGovern(uint32_t us, int frames)` | src/audio_engine.cpp:5064 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `fft(float* re, float* im, int n)` | simulator/sim_eq.cpp:49 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `fft(float* re, float* im, int n)` | simulator/sim_spectrogram.cpp:68 | [simulator/sim_spectrogram.cpp](communities/simulator_sim_spectrogram_cpp.md) |
| `fft_q15(int16_t *re, int16_t *im)` | engine/dsp/fft.cpp:151 | [engine/dsp/fft.cpp](communities/engine_dsp_fft_cpp.md) |
| `fft_q15(int16_t *re, int16_t *im)` | engine/dsp/fft.cpp:154 | [engine/dsp/fft.cpp](communities/engine_dsp_fft_cpp.md) |
| `fft_q15_c(int16_t *re, int16_t *im)` | engine/dsp/fft.cpp:147 | [engine/dsp/fft.cpp](communities/engine_dsp_fft_cpp.md) |
| `fft_q15_ref(int16_t *re, int16_t *im)` | engine/dsp/fft_ref.h:9 | [engine/dsp/fft_ref.h](communities/engine_dsp_fft_ref_h.md) |
| `fftInitWindow()` | simulator/sim_eq.cpp:43 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `fftInitWindow()` | simulator/sim_spectrogram.cpp:62 | [simulator/sim_spectrogram.cpp](communities/simulator_sim_spectrogram_cpp.md) |
| `SmpImporter::fillMp3()` | src/smp_import.cpp:376 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `SmpImporter::fillWav()` | src/smp_import.cpp:272 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `filmFrame()` | simulator/sim_test.cpp:297 | [simulator/sim_test.cpp](communities/simulator_sim_test_cpp.md) |
| `filtChunk(q15 *l, q15 *r, int n)` | src/audio_engine.cpp:2015 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `filter_gain(int type, float f, float fc, float q)` | ritual/core/ui_graphs.c:214 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `filtResonances(float res, float paramMin, float paramMax, float &nativeR...)` | src/main.cpp:5035 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `Engine::find_rec(int id, int type, int nv)` | engine/core/engine.cpp:89 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `fine_int_step(int step)` | ritual/core/fine_step.h:20 | [ritual/core/fine_step.h](communities/ritual_core_fine_step_h.md) |
| `fine_lin_step(float step, int decimals)` | ritual/core/fine_step.h:18 | [ritual/core/fine_step.h](communities/ritual_core_fine_step_h.md) |
| `fine_log_step(float factor)` | ritual/core/fine_step.h:19 | [ritual/core/fine_step.h](communities/ritual_core_fine_step_h.md) |
| `fineAvgs(FineView &v)` | src/audio_engine.cpp:6995 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `finePublish(FineView &v, const uint8_t *cols, const uint8_t *avgs)` | src/audio_engine.cpp:7001 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `fineRemap(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | src/audio_engine.cpp:6974 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `fineRemapAvg(const uint8_t *old, uint32_t pa, uint32_t pb, uint32_t c0...)` | src/audio_engine.cpp:6985 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `fineViewStep()` | src/audio_engine.cpp:7010 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `fingerAlloc(SDL_FingerID id)` | simulator/sim_window.cpp:218 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `fingerFind(SDL_FingerID id)` | simulator/sim_window.cpp:212 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `fingerToLogical(SDL_TouchFingerEvent const& tf, int* lx, int* ly)` | simulator/sim_window.cpp:244 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `SmpImporter::finish()` | src/smp_import.cpp:479 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `SmpLiveWriter::finish(uint32_t srcSize, int32_t* peak)` | src/smp_import.cpp:581 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `SampleBank::finish_slot_heads(SampleSlot &s)` | engine/sampler/sample_bank.cpp:296 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `Sequencer::fire()` | engine/core/sequencer.cpp:239 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::fire()` | engine/core/sequencer.cpp:338 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `fKeysDraw(int y, const char* const txt[4], const bool on[4])` | src/main.cpp:11201 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `flB1()` | src/modes/fxlib.inc:37 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flB2()` | src/modes/fxlib.inc:44 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flB3()` | src/modes/fxlib.inc:45 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flButton(uint8_t btn, bool pressed)` | src/modes/fxlib.inc:46 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flCellMoveX(int d)` | src/modes/fxlib.inc:29 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flCellStep(int d)` | src/modes/fxlib.inc:26 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flDraw(char* buf, size_t bufN)` | src/modes/fxlib.inc:89 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flEnc(int ea, int eb)` | src/modes/fxlib.inc:60 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flEnter(uint8_t prev)` | src/modes/fxlib.inc:36 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/fxlib.inc:55 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flLabels()` | src/modes/fxlib.inc:71 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flLeds()` | src/modes/fxlib.inc:78 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/fxlib.inc:50 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flPots()` | src/modes/fxlib.inc:61 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flSet(int cell, int fx)` | src/modes/fxlib.inc:13 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flStep(int d)` | src/modes/fxlib.inc:20 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `flTick()` | src/modes/fxlib.inc:62 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `SmpLiveWriter::flush()` | src/smp_import.cpp:555 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `SmpImporter::flushBlock()` | src/smp_import.cpp:384 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `fm1BrowseEnter()` | src/main.cpp:2257 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1BrowseOpen()` | src/main.cpp:2241 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1BrowsePick()` | src/main.cpp:2271 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1CatName(int i)` | src/main.cpp:2166 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1ChordRec(uint8_t row, uint8_t col, int n)` | src/scale_menu.inc:304 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `fm1ChordRelease(uint8_t row, uint8_t col)` | src/scale_menu.inc:316 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `fm1ClearAskClose(bool validate)` | src/main.cpp:2463 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1ClearAskOpen(uint8_t si = 2)` | src/main.cpp:2346 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1Count()` | src/main.cpp:2155 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1CurLen()` | src/main.cpp:1109 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `fm1CursorMove(int d)` | src/main.cpp:2523 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1InitPatterns()` | src/main.cpp:2569 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1InstStep(int d)` | src/main.cpp:10274 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `fm1IsKit(int i)` | src/main.cpp:2156 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1KeySlot(uint8_t row, uint8_t col)` | src/main.cpp:2170 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1Kit(int i)` | src/main.cpp:2157 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1KitsRelease()` | src/main.cpp:2291 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1LenChange(bool twice)` | src/main.cpp:2533 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1Name(int i)` | src/main.cpp:2158 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1NextCategory()` | src/main.cpp:2556 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1NoFiles(const char *)` | src/main.cpp:2240 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1Pages()` | src/main.cpp:2503 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1PageStep(int d)` | src/main.cpp:2509 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1PatSelect(int p)` | src/main.cpp:2481 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1PosNow()` | src/main.cpp:1112 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `fm1RecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel)` | src/main.cpp:2680 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1RecordRelease(uint8_t row, uint8_t col)` | src/main.cpp:2696 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1ScanDir(const String &path, int depth)` | src/main.cpp:2174 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1ScanKits()` | src/main.cpp:2201 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1SdKitLoad(int k)` | src/main.cpp:2212 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1SeqClear()` | src/main.cpp:2327 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1ShownPage()` | src/main.cpp:2504 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1StepExtend(int d)` | src/main.cpp:2664 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1StepHasNote(const Fm1Step& x)` | src/main.cpp:2530 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1StepJoy(float jx)` | src/main.cpp:2676 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fm1StepRecord(uint8_t note, uint8_t vel)` | src/main.cpp:2624 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmDrawSeqRoll()` | src/main.cpp:10980 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `fmFindInst(const char* name, int dflt)` | src/main.cpp:2099 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmKnobLabel(int k)` | src/main.cpp:2168 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmKnobRange(int k, int *mn, int *mx)` | src/main.cpp:2169 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmLen(uint8_t t)` | src/main.cpp:1107 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `fmNoteOff(uint8_t t, uint8_t note)` | src/main.cpp:2308 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmNoteOn(uint8_t t, uint8_t note, uint8_t vel)` | src/main.cpp:2296 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmOct(uint8_t t)` | src/main.cpp:2111 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmOpen(uint8_t t)` | src/main.cpp:7894 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `fmPatOf(uint8_t t)` | src/main.cpp:1089 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `fmPatternRelease(uint8_t t)` | src/main.cpp:2323 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmPos(uint8_t t)` | src/main.cpp:1108 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `fmQueueAny(uint8_t t, uint8_t p)` | src/main.cpp:2488 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmQueueApply(uint8_t t)` | src/main.cpp:2495 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmSi(uint8_t t)` | src/main.cpp:1088 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `fmStepPlay(uint8_t t)` | src/main.cpp:2599 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fmtFloat(char* dst, size_t sz, float v)` | src/main.cpp:5533 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fmTracksInit()` | src/main.cpp:2100 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `fnv1a(const char* s)` | src/smp_import.cpp:39 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `follower_shared(const rack_t *r, int slot, int extra)` | ritual/core/rack.c:586 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `format_in(float v, const depth_unit_t *u, char *out, int n)` | ritual/core/rack.c:858 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `Heap::free(void *p)` | engine/core/heap.cpp:55 | [engine/core/heap.cpp](communities/engine_core_heap_cpp.md) |
| `SampleBank::free_heads(SampleSlot &s)` | engine/sampler/sample_bank.cpp:67 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `free_plan(Plan *p)` | engine/core/plan.cpp:449 | [engine/core/plan.cpp](communities/engine_core_plan_cpp.md) |
| `Engine::free_retired()` | engine/core/engine.cpp:160 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `freqForCol(int x)` | simulator/sim_eq.cpp:126 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `freqToT(float hz)` | simulator/sim_eq.cpp:121 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `fxBenchOne(const char *label)` | src/main.cpp:8776 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `fxBenchRun()` | src/main.cpp:8788 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `fxBenchSet(int i, bool on)` | src/main.cpp:8782 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `fxCellEnumN(int c, int k)` | src/main.cpp:4616 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellLoadPage(int c)` | src/main.cpp:4621 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellMp(int c, int k)` | src/main.cpp:4611 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellName(uint8_t c)` | src/main.cpp:4677 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellOnOf(int lib)` | src/main.cpp:4688 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellPages(int c)` | src/main.cpp:4610 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellParams(int c, uint8_t* out)` | src/main.cpp:4598 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellPost(int c)` | src/main.cpp:5044 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxCellReset(int c)` | src/main.cpp:4658 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellSetLib(int c, int lib)` | src/main.cpp:4648 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellsInit()` | src/main.cpp:4663 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxCellStore(int c)` | src/main.cpp:4630 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxFloor(float x)` | src/audio_engine.cpp:1785 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxIdx(const FxEffect &e, int p, int n)` | src/main.cpp:4776 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxIsRand(int c)` | src/main.cpp:4596 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxLibFormat(int c, int k, char* out, size_t n)` | src/main.cpp:4666 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxLibOf(int c)` | src/main.cpp:4595 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxLoadMax()` | src/main.cpp:8730 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `fxMenuHasOctave()` | src/main.cpp:4745 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxModEnsureSlot()` | src/main.cpp:4986 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxModFirstParam(uint8_t c)` | src/main.cpp:8822 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `fxModStepParam(uint8_t c, uint8_t cur, int d)` | src/main.cpp:8831 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `fxModulesInit()` | src/audio_engine.cpp:1696 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxOrderAdd(uint8_t fx)` | src/main.cpp:4861 | [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](communities/src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) |
| `fxOrderPublish(const uint8_t *fxIdx, uint8_t count)` | src/audio_engine.cpp:2001 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxOrderRemove(uint8_t fx)` | src/main.cpp:4866 | [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](communities/src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) |
| `fxOrderStage(uint8_t fx)` | src/audio_engine.cpp:1951 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxParamName(uint8_t p)` | src/main.cpp:6276 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `fxPotDeltaApply(uint8_t fx, uint8_t p)` | src/main.cpp:5547 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchApply(uint8_t opt)` | src/main.cpp:5315 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchCrushUpdate()` | src/main.cpp:5228 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchEnter()` | src/main.cpp:5220 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchExit()` | src/main.cpp:5396 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchLooperUpdate()` | src/main.cpp:5242 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchNewestOnSlot(uint8_t idx)` | src/main.cpp:5207 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchRevert(uint8_t opt)` | src/main.cpp:5352 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxPunchSetKind(PunchKind kind)` | src/main.cpp:5267 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `fxRandFm(uint8_t t)` | src/main.cpp:4723 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxRandHit(float& vel, float& semi, float& decMul)` | src/main.cpp:4714 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxRandOff()` | src/main.cpp:4713 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxRandRoll()` | src/main.cpp:4708 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxRandSource(float& prob, float& ampl)` | src/main.cpp:4698 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxRandU()` | src/main.cpp:4695 | [src/main.cpp § FX STATE](communities/src_main_cpp_FX_STATE.md) |
| `fxSin01(float x)` | src/audio_engine.cpp:1786 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxSinApprox(float ph)` | src/audio_engine.cpp:1774 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxStageOn(uint8_t st)` | src/audio_engine.cpp:1975 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxSysToggle(uint8_t opt)` | src/main.cpp:8753 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `fxTanhR(float x)` | src/audio_engine.cpp:1780 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxTanhT(float x)` | src/audio_engine.cpp:1828 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `fxTriggerBtn(AppMode m)` | src/main.cpp:5407 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `Engine::gc()` | engine/core/engine.cpp:169 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `gdBanner(const char* txt, uint8_t bg)` | src/menu_games.inc:9 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdBoardLine(unsigned long t)` | src/menu_games.inc:358 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdBoardMap(unsigned long t)` | src/menu_games.inc:324 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdChest(int cx, int by, bool open, unsigned long t)` | src/menu_games.inc:88 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdCloud(int x, int y)` | src/menu_games.inc:142 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdDie(int x, int y, int v, unsigned long t)` | src/menu_games.inc:317 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdDraw(unsigned long t)` | src/menu_games.inc:416 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdDungeonMap(unsigned long t)` | src/menu_games.inc:57 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdDungeonRoom(unsigned long t)` | src/menu_games.inc:101 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdEase(float cur, float target, unsigned long now, unsigned long...)` | src/menu_games.inc:48 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdHash(uint32_t x)` | src/menu_games.inc:37 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdIcon(MenuItem it, int cx, int cy, uint8_t fg, unsigned long t)` | src/menu_games.inc:27 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdLabel(int cx, int base, const char* s, uint8_t fg, bool plate)` | src/menu_games.inc:16 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdLogo(int tab, int cx, int cy, uint8_t fg, unsigned long t)` | src/menu_games.inc:32 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdMoonPos(int i, int n, float rot, int& x, int& y, float& depth)` | src/menu_games.inc:269 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdPawn(int x, int y, unsigned long t)` | src/menu_games.inc:310 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdPipe(int x, int top, int ground, bool sel)` | src/menu_games.inc:176 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdPlanet(int x, int y, int r, uint8_t c, bool ring)` | src/menu_games.inc:228 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdPlatLevel(unsigned long t)` | src/menu_games.inc:184 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdPlatMap(unsigned long t)` | src/menu_games.inc:146 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdShip(int x, int y, bool left, bool moving, unsigned long t)` | src/menu_games.inc:220 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdSky(int y0, int y1)` | src/menu_games.inc:141 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdSpaceMap(unsigned long t)` | src/menu_games.inc:239 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdSpacePlanet(unsigned long t)` | src/menu_games.inc:274 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdStars(unsigned long t, int y0, int y1)` | src/menu_games.inc:38 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdTabTitle(char* b, size_t n)` | src/menu_games.inc:23 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdTarget(float& tx, float& ty)` | src/menu_games.inc:390 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `gdTrain(int x, int y, unsigned long t)` | src/menu_games.inc:351 | [src/menu_games.inc](communities/src_menu_games_inc.md) |
| `geAllOff()` | src/modes/gene.inc:322 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geAssign(int col)` | src/modes/gene.inc:418 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geBarStart()` | src/modes/gene.inc:472 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geBest()` | src/modes/gene.inc:297 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geBits(uint16_t m)` | src/modes/gene.inc:102 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geButton(uint8_t btn, bool pressed)` | src/modes/gene.inc:527 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geChance(int pct)` | src/modes/gene.inc:101 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geChild(GeGene& c, int rate)` | src/modes/gene.inc:298 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geChordTone(int root, int t, uint8_t voicing)` | src/modes/gene.inc:114 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geClose(int v, int target, int span)` | src/modes/gene.inc:203 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geCopyLane(GeGene& d, const GeGene& s, int l)` | src/modes/gene.inc:596 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geCurPat()` | src/modes/gene.inc:746 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geDraw(char* buf, size_t bufN)` | src/modes/gene.inc:748 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geEnsure()` | src/modes/gene.inc:458 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geEnter(uint8_t prev)` | src/modes/gene.inc:491 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geEval(GeGene& g)` | src/modes/gene.inc:204 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geEvolve(int rate)` | src/modes/gene.inc:446 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geExit(uint8_t next)` | src/modes/gene.inc:514 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geFmCount()` | src/modes/gene.inc:120 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geFmPut(Fm1Step* P, int step, uint8_t note, int len, int vel)` | src/modes/gene.inc:340 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geFmStore(int midi, uint8_t t)` | src/modes/gene.inc:334 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geFmt(int k, char* o, size_t n, float* norm)` | src/modes/gene.inc:668 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geFollowAll()` | src/modes/gene.inc:439 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geKeep()` | src/modes/gene.inc:537 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/gene.inc:644 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geLabels()` | src/modes/gene.inc:521 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geLaneAct(int a, int l)` | src/modes/gene.inc:610 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geLaneCol(int l)` | src/modes/gene.inc:595 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geLaneSet(int col, int l, const GeGene& src)` | src/modes/gene.inc:604 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geLeds()` | src/modes/gene.inc:841 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geLoadSounds()` | src/modes/gene.inc:326 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geLoopTick()` | src/modes/gene.inc:485 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/gene.inc:553 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geMutate(GeGene& g, int rate)` | src/modes/gene.inc:264 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `genApplyVoice()` | src/main.cpp:2025 | [src/main.cpp § GEN HELPERS](communities/src_main_cpp_GEN_HELPERS.md) |
| `genComputeNote(uint8_t col, uint8_t octave)` | src/main.cpp:2020 | [src/main.cpp § GEN HELPERS](communities/src_main_cpp_GEN_HELPERS.md) |
| `geNewPop()` | src/modes/gene.inc:451 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geNote(int deg, int oct)` | src/modes/gene.inc:106 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `genRebuildEuclid()` | src/main.cpp:2036 | [src/main.cpp § GEN HELPERS](communities/src_main_cpp_GEN_HELPERS.md) |
| `genStep()` | src/main.cpp:2050 | [src/main.cpp § GEN HELPERS](communities/src_main_cpp_GEN_HELPERS.md) |
| `gePatStep(int d)` | src/modes/gene.inc:739 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `gePickCol(int r, int c)` | src/modes/gene.inc:587 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `gePotLive(int i, char* out, size_t n, float* norm)` | src/modes/gene.inc:693 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `gePots()` | src/modes/gene.inc:698 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRand(int n)` | src/modes/gene.inc:100 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandBass(GeGene& g)` | src/modes/gene.inc:152 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandChords(GeGene& g)` | src/modes/gene.inc:184 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandDrums(GeGene& g)` | src/modes/gene.inc:141 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandLane(GeGene& g, int lane)` | src/modes/gene.inc:193 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandMask(int hits, int bias)` | src/modes/gene.inc:132 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandMelody(GeGene& g)` | src/modes/gene.inc:179 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandMotif(int8_t* m)` | src/modes/gene.inc:164 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandomDx()` | src/modes/gene.inc:131 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandomFm()` | src/modes/gene.inc:121 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRandomGene(GeGene& g)` | src/modes/gene.inc:256 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRng()` | src/modes/gene.inc:99 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRowCol(int r)` | src/modes/gene.inc:431 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRowPat(int r)` | src/modes/gene.inc:426 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geRowSet(int r, int col, bool realign = false)` | src/modes/gene.inc:432 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geScale()` | src/modes/gene.inc:105 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geSelKept()` | src/modes/gene.inc:536 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geSetCur(int i)` | src/modes/gene.inc:440 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geSize()` | src/modes/gene.inc:113 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geSlotOf(uint8_t row, uint8_t col)` | src/modes/gene.inc:583 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `gestActive(uint8_t si)` | src/main.cpp:7439 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `gestCols()` | src/main.cpp:7442 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `gestDrillSeq()` | src/main.cpp:7454 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `geStepPlay()` | src/modes/gene.inc:481 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `gestFilled(uint8_t si, uint8_t p)` | src/main.cpp:7438 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `gestRowOfSi(uint8_t si)` | src/main.cpp:7441 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `gestSetPat(uint8_t si, uint8_t p, bool atBar)` | src/modes/gest_song.inc:24 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongApply(uint8_t idx, bool atBar)` | src/modes/gest_song.inc:34 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongBar()` | src/modes/gest_song.inc:44 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongCursor(int d)` | src/modes/gest_song.inc:70 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongDraw(int y0, int lines)` | src/modes/gest_song.inc:118 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongEnc(int eb)` | src/modes/gest_song.inc:75 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongKey(uint8_t gr, uint8_t pat)` | src/modes/gest_song.inc:65 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongLoopTick()` | src/modes/gest_song.inc:53 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/gest_song.inc:80 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongOn()` | src/modes/gest_song.inc:20 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `gestSongSnap(GestSongStep& s)` | src/modes/gest_song.inc:38 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `get(const synth_params_t *p, const desc_t *t)` | ritual/core/synth_params.c:93 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `get(uint8_t reg)` | src/hwv2/codec_es8388.cpp:50 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `get16(const uint8_t *p)` | engine/sampler/smp_format.h:57 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `get32(const uint8_t *p)` | engine/sampler/smp_format.h:58 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `getArduinoLoopTaskStackSize(void)` | src/main.cpp:16455 | [src/main.cpp § PRESET PATTERNS](communities/src_main_cpp_PRESET_PATTERNS.md) |
| `geTick()` | src/modes/gene.inc:730 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `getJoyX()` | include/joystick.h:45 | [include/joystick.h](communities/include_joystick_h.md) |
| `getJoyX()` | include/joystick.h:97 | [include/joystick.h](communities/include_joystick_h.md) |
| `getJoyY()` | include/joystick.h:46 | [include/joystick.h](communities/include_joystick_h.md) |
| `getJoyY()` | include/joystick.h:119 | [include/joystick.h](communities/include_joystick_h.md) |
| `getLetterboxScale()` | simulator/sim_window.cpp:717 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `NoteMap::getMenuButton(uint8_t row, uint8_t col)` | src/NoteMap.cpp:105 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `NoteMap::getMidiNote(uint8_t row, uint8_t col)` | src/NoteMap.cpp:91 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `NoteMap::getMidiNoteByIdx(int idx)` | src/NoteMap.cpp:83 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `getNextKeyEvent(uint8_t& row, uint8_t& col, bool& pressed)` | simulator/sim_keyboard.cpp:27 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `getNextKeyEvent(uint8_t& row, uint8_t& col, bool& pressed)` | src/hwv2/hwv2_map.cpp:175 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `getNextKeyEvent(uint8_t &row, uint8_t &col, bool &pressed)` | src/keyboard.cpp:193 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `geTournament(int k, int avoid)` | src/modes/gene.inc:288 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `Multiplexer::getValue(uint8_t addr)` | simulator/sim_mux.cpp:36 | [simulator/sim_mux.cpp](communities/simulator_sim_mux_cpp.md) |
| `Multiplexer::getValue(uint8_t addr)` | src/mux.cpp:19 | [src/mux.cpp](communities/src_mux_cpp.md) |
| `geUndoDrop(int col)` | src/modes/gene.inc:411 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geWorst()` | src/modes/gene.inc:316 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geWrite(int col)` | src/modes/gene.inc:347 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `geWriteAll()` | src/modes/gene.inc:425 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `glow(SDL_Texture* g, int m, const Box& b, SDL_Color c, int alpha)` | simulator/sim_window_hwv2.cpp:154 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `glowMargin(const std::string& n)` | simulator/sim_window_hwv2.cpp:87 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `gmBgRoof(int ax, int ay, int x0, int x1, int by, uint8_t c)` | src/menu_game.inc:448 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmDraw()` | src/menu_game.inc:615 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmDrawLand(unsigned long t)` | src/menu_game.inc:378 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmDrawLandHw(unsigned long t)` | src/menu_game.inc:529 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmDrawMap(unsigned long t)` | src/menu_game.inc:326 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmDrawMapHw(unsigned long t)` | src/menu_game.inc:456 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmGlyph(MenuItem it, int cx, int cy, unsigned long t)` | src/menu_game.inc:140 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmHero(int x, int y, bool walking, unsigned long t)` | src/menu_game.inc:293 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmHeroHw(int x, int y, bool walking, unsigned long t)` | src/menu_game.inc:437 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmIris(unsigned long t)` | src/menu_game.inc:593 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmLandCol(int c)` | src/menu_game.inc:320 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmLandName(int c)` | src/menu_game.inc:58 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmLandPos(int c, int& x, int& y)` | src/menu_game.inc:28 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmLandShort(int c)` | src/menu_game.inc:59 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmLogo(int cat, int cx, int cy, unsigned long t)` | src/menu_game.inc:88 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmMapMove(int dx, int dy)` | src/menu_game.inc:62 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmMenuPoll()` | src/menu_game.inc:610 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gmWalk(float tx, float ty, unsigned long now, bool snap)` | src/menu_game.inc:304 | [src/menu_game.inc](communities/src_menu_game_inc.md) |
| `gran2KeyInfo(uint8_t row, uint8_t col, uint8_t& sampleIdx, uint8_t& sl...)` | src/main.cpp:2077 | [src/main.cpp § GEN HELPERS](communities/src_main_cpp_GEN_HELPERS.md) |
| `gran2NumSamples()` | src/main.cpp:1930 | [src/main.cpp § GRANULAR2 STATE](communities/src_main_cpp_GRANULAR2_STATE.md) |
| `gran2NumSlices()` | src/main.cpp:1931 | [src/main.cpp § GRANULAR2 STATE](communities/src_main_cpp_GRANULAR2_STATE.md) |
| `gran2SeqStartHead()` | src/main.cpp:1933 | [src/main.cpp § GRANULAR2 STATE](communities/src_main_cpp_GRANULAR2_STATE.md) |
| `gran2SqlStartHead()` | src/main.cpp:1953 | [src/main.cpp § GRANULAR2 STATE](communities/src_main_cpp_GRANULAR2_STATE.md) |
| `granAudioService()` | src/audio_engine.cpp:7982 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `granExec(const GranCmd &c)` | src/audio_engine.cpp:7918 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `granMarks(GranSample &g)` | src/audio_engine.cpp:8016 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `granPadFor(uint8_t osc)` | src/audio_engine.cpp:7903 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `granPush(const GranCmd &c)` | src/audio_engine.cpp:7890 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `grBrowseOpen()` | src/modes/grain.inc:69 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grBrowsePick()` | src/modes/grain.inc:79 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grButton(uint8_t btn, bool pressed)` | src/modes/grain.inc:178 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grDraw(char* buf, size_t bufN)` | src/modes/grain.inc:305 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grDrawBrowser(char* buf, size_t bufN)` | src/modes/grain.inc:283 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grEnc(int ea, int eb)` | src/modes/grain.inc:229 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grEnter(uint8_t prev)` | src/modes/grain.inc:130 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grExit(uint8_t next)` | src/modes/grain.inc:140 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grFmt(int layer, int k, char* o, size_t n, float* norm)` | src/modes/grain.inc:190 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grHoldSet(bool on)` | src/modes/grain.inc:57 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/grain.inc:183 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grKeySemis(int key)` | src/modes/grain.inc:40 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grLabels()` | src/modes/grain.inc:124 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grLeds()` | src/modes/grain.inc:395 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grLoad(const char* path, const char* name)` | src/modes/grain.inc:61 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/grain.inc:258 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grNoteOff(int key)` | src/modes/grain.inc:49 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grNoteOn(int key)` | src/modes/grain.inc:42 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grnRand()` | src/audio_engine.cpp:7275 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `grnRecBlock(const int16_t* in, int n)` | src/audio_engine.cpp:7281 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `grnRender(q15* L, q15* R, int n)` | src/audio_engine.cpp:7313 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `grnService()` | src/audio_engine.cpp:7456 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `grnTables()` | src/audio_engine.cpp:7276 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `grOptChange(int d)` | src/modes/grain.inc:165 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grOptValue(int i, char* o, size_t n)` | src/modes/grain.inc:153 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grPlay()` | src/modes/grain.inc:146 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grPotLive(int i, char* out, size_t n, float* norm)` | src/modes/grain.inc:204 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grPots()` | src/modes/grain.inc:205 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grPush()` | src/modes/grain.inc:251 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grRecToggle()` | src/modes/grain.inc:85 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grSaveStart()` | src/modes/grain.inc:95 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grSaveTick()` | src/modes/grain.inc:113 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grSend()` | src/modes/grain.inc:36 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grTick()` | src/modes/grain.inc:264 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grv_button(int b, int down)` | simulator/sim_capi.cpp:72 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_button_held(int b)` | simulator/sim_capi.cpp:83 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_enc(int e, int detents)` | simulator/sim_capi.cpp:75 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_enc_push(int e, int down)` | simulator/sim_capi.cpp:76 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_enc_push_held(int e)` | simulator/sim_capi.cpp:84 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_enc_total(int e)` | simulator/sim_capi.cpp:77 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_fn(int f, int down)` | simulator/sim_capi.cpp:71 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_fn_held(int f)` | simulator/sim_capi.cpp:82 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_joy(float x, float y, int click)` | simulator/sim_capi.cpp:78 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_knob(int k, float v)` | simulator/sim_capi.cpp:73 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_knob_pos(int k)` | simulator/sim_capi.cpp:74 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_leds(uint8_t* out)` | simulator/sim_capi.cpp:65 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_pad(int r, int c, int down)` | simulator/sim_capi.cpp:70 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_pad_held(int r, int c)` | simulator/sim_capi.cpp:81 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_ready()` | simulator/sim_capi.cpp:51 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_release_all()` | simulator/sim_capi.cpp:79 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_screen(uint32_t* out)` | simulator/sim_capi.cpp:55 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_start()` | simulator/sim_capi.cpp:40 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grv_stop()` | simulator/sim_capi.cpp:52 | [simulator/sim_capi.cpp](communities/simulator_sim_capi_cpp.md) |
| `grvAudioBlocks(void)` | simulator/audio_out_web.c:34 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `grvAudioResume(void)` | simulator/audio_out_web.c:92 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `grvBrightKeysPct()` | src/main.cpp:3312 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvBrightPct()` | src/main.cpp:3311 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvBrightPotsPct()` | src/main.cpp:3313 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvClamp(T x, L lo, H hi)` | src/main.cpp:9 | [src/main.cpp](communities/src_main_cpp.md) |
| `GrvDisplayHwv2::GrvDisplayHwv2() : U8G2()` | src/hwv2/display_hwv2.cpp:107 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `grvDrvTypeOf()` | src/grv_drive.h:141 | [src/grv_drive.h](communities/src_grv_drive_h.md) |
| `grvExcTypeOf()` | src/grv_exciter.h:55 | [src/grv_exciter.h](communities/src_grv_exciter_h.md) |
| `grvExtTypeOf()` | src/grv_ext_in.h:34 | [src/grv_ext_in.h](communities/src_grv_ext_in_h.md) |
| `grvInputPush(const int16_t *s, int n)` | src/grv_input_in.h:19 | [src/grv_input_in.h](communities/src_grv_input_in_h.md) |
| `grvInputTypeOf()` | src/grv_input_in.h:52 | [src/grv_input_in.h](communities/src_grv_input_in_h.md) |
| `grvJackBoost()` | src/main.cpp:3331 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvMfxTypeOf()` | src/grv_master_fx.h:206 | [src/grv_master_fx.h](communities/src_grv_master_fx_h.md) |
| `grvModeTypeOf()` | src/grv_mode_in.h:43 | [src/grv_mode_in.h](communities/src_grv_mode_in_h.md) |
| `grvNavByName(const char* v)` | src/main.cpp:3220 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grVoiceOf(int key)` | src/modes/grain.inc:41 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `grvOutMode()` | src/main.cpp:3330 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvRestart(const char* title = "RESET", const char* text = "REDEMARR...)` | src/main.cpp:8339 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `grvRgb565(uint32_t rgb)` | include/grv_color.h:56 | [include/grv_color.h](communities/include_grv_color_h.md) |
| `grvSdBegin()` | src/main.cpp:5604 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `grvSdCardSectors()` | src/hwv2/sd_diag.cpp:132 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdFatDiag(char* out, size_t n)` | src/hwv2/sd_diag.cpp:50 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdFatScan(char* out, size_t n)` | src/hwv2/sd_diag.cpp:72 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdPullups()` | src/hwv2/sd_diag.cpp:44 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdReadSectors(void* buf, uint32_t sector, uint32_t count)` | src/hwv2/sd_diag.cpp:124 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdRewrite(uint32_t sector)` | src/hwv2/sd_diag.cpp:33 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdStable(uint32_t fatOff, int reps, char* out, size_t n)` | src/hwv2/sd_diag.cpp:103 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdStatus()` | src/hwv2/sd_diag.cpp:21 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSdWriteSectors(const void* buf, uint32_t sector, uint32_t count)` | src/hwv2/sd_diag.cpp:128 | [src/hwv2/sd_diag.cpp](communities/src_hwv2_sd_diag_cpp.md) |
| `grvSettingsApplyBright()` | src/main.cpp:3316 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvSettingsApplyOutputs()` | src/main.cpp:3334 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvSettingsApplyQuality()` | src/main.cpp:3172 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `grvSettingsChanged()` | src/main.cpp:3423 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvSettingsLoad(bool applyBoot)` | src/main.cpp:3352 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvSettingsSave()` | src/main.cpp:3416 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvSettingsTick()` | src/main.cpp:3424 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvThemeApply(const char* name)` | src/main.cpp:3253 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvThemeBase(const char* name)` | src/main.cpp:3232 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvThemeScan()` | src/main.cpp:3198 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `grvTr(const char* s)` | src/main.cpp:3026 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `grvTypeOf()` | src/grv_pitch_shift.h:81 | [src/grv_pitch_shift.h](communities/src_grv_pitch_shift_h.md) |
| `gui_draw_text_centered(u8g2_t *g, gui_rect_t r, const char *s)` | ritual/core/ui_graphs_glue.c:5 | [ritual/core/ui_graphs_glue.c](communities/ritual_core_ui_graphs_glue_c.md) |
| `gui_rect(int x, int y, int w, int h)` | ritual/core/ui_internal.h:21 | [ritual/core/ui_internal.h](communities/ritual_core_ui_internal_h.md) |
| `hadamard_delays(int32_t size, int out[8])` | engine/modules/fx_hadamard.cpp:369 | [engine/modules/fx_hadamard.cpp](communities/engine_modules_fx_hadamard_cpp.md) |
| `hadamard_reverb_type()` | engine/modules/fx_hadamard.cpp:383 | [engine/modules/fx_hadamard.cpp](communities/engine_modules_fx_hadamard_cpp.md) |
| `SmpImporter::halve(int stage, int32_t x, int32_t& y)` | src/smp_import.cpp:316 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `handleButton(uint8_t rawBtn, bool pressed)` | src/main.cpp:9333 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `handleButtonLogical(uint8_t btn, bool pressed)` | src/main.cpp:9413 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `handleNoteKeyAudio(uint8_t row, uint8_t col, bool pressed)` | src/main.cpp:15293 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `hardclip15(int32_t x)` | engine/dsp/util.h:51 | [engine/dsp/util.h](communities/engine_dsp_util_h.md) |
| `hcApply()` | src/modes/hpcal.inc:61 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcButton(uint8_t btn, bool pressed)` | src/modes/hpcal.inc:307 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcDraw(char* buf, size_t bufN)` | src/modes/hpcal.inc:377 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcEnter(uint8_t prev)` | src/modes/hpcal.inc:289 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcEqBands()` | src/modes/hpcal.inc:65 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcEqOn()` | src/modes/hpcal.inc:63 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcExit(uint8_t next)` | src/modes/hpcal.inc:296 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcFit()` | src/modes/hpcal.inc:93 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcHasEq()` | src/modes/hpcal.inc:64 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcInputApply()` | src/modes/hpcal.inc:81 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/hpcal.inc:327 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcLabels()` | src/modes/hpcal.inc:288 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcLeds()` | src/modes/hpcal.inc:436 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcLoad()` | src/modes/hpcal.inc:69 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcMeasFromReport()` | src/modes/hpcal.inc:159 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/hpcal.inc:320 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcPga()` | src/modes/hpcal.inc:52 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcPlay()` | src/modes/hpcal.inc:303 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcPotLive(int i, char* out, size_t n, float* norm)` | src/modes/hpcal.inc:347 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcPots()` | src/modes/hpcal.inc:332 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcProtRefit()` | src/modes/hpcal.inc:169 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcPtHz(int i)` | src/modes/hpcal.inc:45 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcQ10(float db)` | src/modes/hpcal.inc:153 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcReportLoad(HcRep& r)` | src/modes/hpcal.inc:154 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcReportPrint(void (*line)(const char*))` | src/modes/hpcal.inc:198 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcReportSave(bool verify, float ref)` | src/modes/hpcal.inc:174 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcSave()` | src/modes/hpcal.inc:55 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcSetEqOn(bool on)` | src/modes/hpcal.inc:62 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcSignals()` | src/modes/hpcal.inc:123 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcSweepDone()` | src/modes/hpcal.inc:222 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcSweepStart(bool verify)` | src/modes/hpcal.inc:129 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcSweepStop()` | src/modes/hpcal.inc:139 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcSweepTick()` | src/modes/hpcal.inc:239 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcTargetDb(float hz)` | src/modes/hpcal.inc:88 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcTick()` | src/modes/hpcal.inc:357 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hcX(float hz)` | src/modes/hpcal.inc:376 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `hDownload(httpd_req_t* r)` | src/hwv2/wifi_xfer.cpp:129 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `heap_caps_free(void* p)` | simulator/hal/Arduino.h:325 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `heap_caps_get_free_size(uint32_t)` | simulator/hal/Arduino.h:321 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `heap_caps_get_largest_free_block(uint32_t)` | simulator/hal/Arduino.h:322 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `heap_caps_get_minimum_free_size(uint32_t)` | simulator/hal/Arduino.h:324 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `heap_caps_get_total_size(uint32_t)` | simulator/hal/Arduino.h:341 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `heap_caps_malloc(size_t sz, uint32_t)` | simulator/hal/Arduino.h:323 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `heatColor(float mag01)` | simulator/sim_spectrogram.cpp:110 | [simulator/sim_spectrogram.cpp](communities/simulator_sim_spectrogram_cpp.md) |
| `held_low(int pin)` | src/hwv2/codec_es8388.cpp:61 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `hermite15(q15 y0, q15 y1, q15 y2, q15 y3, uint32_t frac)` | engine/dsp/interp.h:19 | [engine/dsp/interp.h](communities/engine_dsp_interp_h.md) |
| `Sequencer::hit(const SeqStep &s, uint64_t off_at)` | engine/core/sequencer.cpp:189 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `hList(httpd_req_t* r)` | src/hwv2/wifi_xfer.cpp:105 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `hMkdir(httpd_req_t* r)` | src/hwv2/wifi_xfer.cpp:180 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `PadSequencer::hold(int pad, uint64_t off_at)` | engine/core/sequencer.cpp:297 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `hPage(httpd_req_t* r)` | src/hwv2/wifi_xfer.cpp:101 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `hRemove(httpd_req_t* r)` | src/hwv2/wifi_xfer.cpp:175 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `hUpload(httpd_req_t* r)` | src/hwv2/wifi_xfer.cpp:153 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `hwTestPoll()` | src/hw_test.cpp:1029 | [src/hw_test.cpp](communities/src_hw_test_cpp.md) |
| `hwv2Banner(const char* lab, const char* val, float bar)` | src/main.cpp:10177 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2BattIcon(int x, int y)` | src/main.cpp:10793 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2BattMv()` | src/hwv2/hwv2_map.cpp:210 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2BattRaw()` | src/hwv2/hwv2_map.cpp:209 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2ButtonHeld(int b)` | src/hwv2/hwv2_map.cpp:187 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2ClickHeld()` | src/hwv2/hwv2_map.cpp:198 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2ClickHeld()` | src/hwv2/hwv2_map.cpp:206 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2ColsUsesHalf(AppMode m)` | src/main.cpp:10515 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2ColTheme()` | src/main.cpp:10783 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2DisplayInit()` | src/hwv2/display_hwv2.cpp:134 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `hwv2DisplaySend(const uint8_t* frame)` | src/hwv2/display_hwv2.cpp:170 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `hwv2DisplaySetupAgain()` | src/hwv2/display_hwv2.cpp:132 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `hwv2DrawBanner()` | src/main.cpp:10474 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2DrawStrip()` | src/main.cpp:10806 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2EncPushHeld(int e)` | src/hwv2/hwv2_map.cpp:189 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2EncTake(int e)` | src/hwv2/hwv2_map.cpp:194 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2EncTotal(int e)` | src/hwv2/hwv2_map.cpp:191 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2Fm1Inst()` | src/main.cpp:10273 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2FnHeld(int f)` | src/hwv2/hwv2_map.cpp:186 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2FoldAltName(AppMode m, bool alt)` | src/main.cpp:10523 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2FullScreen()` | src/main.cpp:10789 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2GridToPad(int vr, int vc, int* r, int* c)` | src/hwv2/hwv2_map.cpp:98 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InBattery(uint16_t raw, uint16_t mv)` | src/hwv2/hwv2_map.cpp:165 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InButton(int b, bool down)` | src/hwv2/hwv2_map.cpp:148 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InEncDetents(int e, int n)` | src/hwv2/hwv2_map.cpp:154 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InEncPush(int e, bool down)` | src/hwv2/hwv2_map.cpp:155 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InFn(int f, bool down)` | src/hwv2/hwv2_map.cpp:135 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InJoy(int x, int y)` | src/hwv2/hwv2_map.cpp:163 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InJoyPush(bool down)` | src/hwv2/hwv2_map.cpp:164 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InKnob(int k, float pos)` | src/hwv2/hwv2_map.cpp:157 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InPad(int row, int col, bool down)` | src/hwv2/hwv2_map.cpp:59 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InReleaseAll()` | src/hwv2/hwv2_map.cpp:167 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2InScannerBit(int bit, bool down)` | src/hwv2/hwv2_map.cpp:141 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2JoyPushHeld()` | src/hwv2/hwv2_map.cpp:190 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2JoyRaw(int axis)` | src/hwv2/hwv2_map.cpp:201 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2JoyRaw(int axis)` | src/hwv2/hwv2_map.cpp:207 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2JoyScaled(int raw, int cal)` | include/joystick.h:41 | [include/joystick.h](communities/include_joystick_h.md) |
| `hwv2KnobLeds(float* kv, uint8_t* caught)` | src/main.cpp:10486 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2KnobPos(int k)` | src/hwv2/hwv2_map.cpp:193 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2KTarget(int i)` | src/main.cpp:10137 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2Layout()` | src/hwv2/hwv2_map.cpp:125 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2LayoutFor(AppMode m)` | src/main.cpp:10496 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2LedsBoard(const float* kv, uint8_t caught)` | src/hwv2/leds_hwv2.cpp:34 | [src/hwv2/leds_hwv2.cpp](communities/src_hwv2_leds_hwv2_cpp.md) |
| `hwv2MacroApply(int m, float pos)` | src/main.cpp:10185 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2MacroTarget(int m)` | src/main.cpp:10162 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2ModeBtn(int i, char* lbl, size_t n, bool act)` | src/main.cpp:10559 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2MuxRaw(int ch)` | src/hwv2/board_hwv2.cpp:270 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `hwv2MuxRaw(int)` | src/hwv2/hwv2_map.cpp:199 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2NotesStride()` | src/hwv2/hwv2_map.cpp:85 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2PadHeld(int r, int c)` | src/hwv2/hwv2_map.cpp:192 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2PadToGrid(int pg, int lay, int r, int c, int* vr, int* vc)` | src/hwv2/hwv2_map.cpp:87 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2Page()` | src/hwv2/hwv2_map.cpp:184 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2PageOf(int vr, int vc)` | src/hwv2/hwv2_map.cpp:120 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2PatSi()` | src/main.cpp:10224 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2PatStep(int d)` | src/main.cpp:10244 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2PotsToAccum()` | src/main.cpp:10332 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2QuickTake()` | src/hwv2/hwv2_map.cpp:188 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2QuickTick()` | src/main.cpp:10648 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2ScanCost(uint32_t* keys, uint32_t* analog, uint32_t* sens)` | src/hwv2/board_hwv2.cpp:265 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `hwv2ScannerRaw()` | src/hwv2/board_hwv2.cpp:271 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `hwv2SdBrowserLines()` | src/main.cpp:10314 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2SdCursorMove(int d, int lines)` | src/main.cpp:10327 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2SetKey(uint8_t r, uint8_t c, bool down)` | src/hwv2/hwv2_map.cpp:51 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2SetLayout(int lay)` | src/hwv2/hwv2_map.cpp:126 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2SetPage(int p)` | src/hwv2/hwv2_map.cpp:185 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hwv2Short8()` | src/main.cpp:10280 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `hwv2TestKnob(int k, float pos)` | src/hwv2/hwv2_map.cpp:158 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `hz_to_inc(float hz)` | engine/dsp/phase.h:18 | [engine/dsp/phase.h](communities/engine_dsp_phase_h.md) |
| `hzToPitchUnits(float hz)` | src/audio_engine.cpp:376 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `i2cRecover()` | src/hwv2/board_hwv2.cpp:188 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `ifft_q15(int16_t *re, int16_t *im)` | engine/dsp/fft.cpp:152 | [engine/dsp/fft.cpp](communities/engine_dsp_fft_cpp.md) |
| `ifft_q15(int16_t *re, int16_t *im)` | engine/dsp/fft.cpp:155 | [engine/dsp/fft.cpp](communities/engine_dsp_fft_cpp.md) |
| `ifft_q15_ref(int16_t *re, int16_t *im)` | engine/dsp/fft_ref.h:50 | [engine/dsp/fft_ref.h](communities/engine_dsp_fft_ref_h.md) |
| `imgCalloc(size_t n, size_t sz)` | include/img_fit.h:13 | [include/img_fit.h](communities/include_img_fit_h.md) |
| `imgCalloc(size_t n, size_t sz)` | include/img_fit.h:18 | [include/img_fit.h](communities/include_img_fit_h.md) |
| `imgFitEnlarge(const uint8_t* rgb, int w, int h, int dw, int dh, ImgPlac...)` | include/img_fit.h:176 | [include/img_fit.h](communities/include_img_fit_h.md) |
| `imgFitSize(int w, int h, int boxW, int boxH, int* fw, int* fh)` | include/img_fit.h:98 | [include/img_fit.h](communities/include_img_fit_h.md) |
| `imgViewClamp(int w, int h, ImgView* v)` | include/img_fit.h:136 | [include/img_fit.h](communities/include_img_fit_h.md) |
| `imgViewCrop(int w, int h, const ImgView& v)` | include/img_fit.h:116 | [include/img_fit.h](communities/include_img_fit_h.md) |
| `importBtnHitTest(int lx, int ly)` | simulator/sim_window.cpp:552 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `inButton(uint8_t btn, bool pressed)` | src/modes/input.inc:17 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `inc_a4()` | engine/dsp/phase.h:25 | [engine/dsp/phase.h](communities/engine_dsp_phase_h.md) |
| `inc_to_hz(uint32_t inc)` | engine/dsp/phase.h:22 | [engine/dsp/phase.h](communities/engine_dsp_phase_h.md) |
| `inCircle(const Box& b, int x, int y)` | simulator/sim_window_hwv2.cpp:199 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `inDraw(char* buf, size_t bufN)` | src/modes/input.inc:65 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `inDraw(char* buf, size_t bufN)` | src/modes/input.inc:128 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `indusColTheme()` | src/skin_indus.inc:146 | [src/skin_indus.inc](communities/src_skin_indus_inc.md) |
| `indusMenuDraw()` | src/skin_indus.inc:53 | [src/skin_indus.inc](communities/src_skin_indus_inc.md) |
| `indusPanel(int y0, int y1)` | src/skin_indus.inc:35 | [src/skin_indus.inc](communities/src_skin_indus_inc.md) |
| `indusPlate(int x, int y, int w, int h)` | src/skin_indus.inc:138 | [src/skin_indus.inc](communities/src_skin_indus_inc.md) |
| `indusScrew(int cx, int cy)` | src/skin_indus.inc:30 | [src/skin_indus.inc](communities/src_skin_indus_inc.md) |
| `indusSeg7(int x, int y, int value, int digits, int dw, int dh, bool...)` | src/skin_indus.inc:11 | [src/skin_indus.inc](communities/src_skin_indus_inc.md) |
| `indusStrip()` | src/skin_indus.inc:151 | [src/skin_indus.inc](communities/src_skin_indus_inc.md) |
| `inEnter(uint8_t prev)` | src/modes/input.inc:16 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `inEvent(const char* fmt, ...)` | src/modes/input.inc:8 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `Engine::init(Memory mem, int nvoices)` | engine/core/engine.cpp:55 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Heap::init(void *mem, size_t size)` | engine/core/heap.cpp:13 | [engine/core/heap.cpp](communities/engine_core_heap_cpp.md) |
| `ChordBank::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/chords/chord_bank.cpp:84 | [engine/mi/plaits/dsp/chords/chord_bank.cpp](communities/engine_mi_plaits_dsp_chords_chord_bank_cpp.md) |
| `BassDrumEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine/bass_drum_engine.cpp:38 | [engine/mi/plaits/dsp/engine/bass_drum_engine.cpp](communities/engine_mi_plaits_dsp_engine_bass_drum_engine_cpp.md) |
| `GrainEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine/grain_engine.cpp:38 | [engine/mi/plaits/dsp/engine/grain_engine.cpp](communities/engine_mi_plaits_dsp_engine_grain_engine_cpp.md) |
| `HiHatEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine/hi_hat_engine.cpp:36 | [engine/mi/plaits/dsp/engine/hi_hat_engine.cpp](communities/engine_mi_plaits_dsp_engine_hi_hat_engine_cpp.md) |
| `NoiseEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine/noise_engine.cpp:38 | [engine/mi/plaits/dsp/engine/noise_engine.cpp](communities/engine_mi_plaits_dsp_engine_noise_engine_cpp.md) |
| `SnareDrumEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine/snare_drum_engine.cpp:38 | [engine/mi/plaits/dsp/engine/snare_drum_engine.cpp](communities/engine_mi_plaits_dsp_engine_snare_drum_engine_cpp.md) |
| `VirtualAnalogEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp:40 | [engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp](communities/engine_mi_plaits_dsp_engine_virtual_analog_engine_cpp.md) |
| `ChiptuneEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine2/chiptune_engine.cpp:38 | [engine/mi/plaits/dsp/engine2/chiptune_engine.cpp](communities/engine_mi_plaits_dsp_engine2_chiptune_engine_cpp.md) |
| `PhaseDistortionEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine2/phase_distortion_engine.cpp:44 | [engine/mi/plaits/dsp/engine2/phase_distortion_engine.cpp](communities/engine_mi_plaits_dsp_engine2_phase_distortion_engine_cpp.md) |
| `VirtualAnalogVCFEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine2/virtual_analog_vcf_engine.cpp:42 | [engine/mi/plaits/dsp/engine2/virtual_analog_vcf_engine.cpp](communities/engine_mi_plaits_dsp_engine2_virtual_analog_vcf_engine_cpp.md) |
| `WaveTerrainEngine::Init(BufferAllocator* allocator)` | engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp:41 | [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](communities/engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) |
| `SampleBank::init(StorageDevice &dev, Memory &mem)` | engine/sampler/sample_bank.cpp:49 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `initGestPresets()` | src/main.cpp:16318 | [src/main.cpp § PRESET PATTERNS](communities/src_main_cpp_PRESET_PATTERNS.md) |
| `initPadsEngine()` | src/audio_engine.cpp:1447 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `inKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/input.inc:18 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `inLabels()` | src/modes/input.inc:15 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `inLeds()` | src/modes/input.inc:20 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `inPots()` | src/modes/input.inc:19 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `insert_raw(rack_t *r, int pos, int row, module_type_t type)` | ritual/core/rack.c:659 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `inTick()` | src/modes/input.inc:27 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `inTick()` | src/modes/input.inc:121 | [src/modes/input.inc](communities/src_modes_input_inc.md) |
| `irActive()` | src/modes/inrec.inc:21 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irBrowserLineSel()` | src/modes/inrec.inc:24 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irBrowserMode(int m)` | src/main.cpp:6067 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `irClickPulse()` | src/modes/inrec.inc:23 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irDeliver(const char* path)` | src/modes/inrec.inc:64 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irDrain()` | src/modes/inrec.inc:31 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irDraw()` | src/modes/inrec.inc:101 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irPath(int n, char* o, size_t z)` | src/modes/inrec.inc:20 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irStart(uint8_t deck)` | src/modes/inrec.inc:44 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irStop()` | src/modes/inrec.inc:79 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irStopReq()` | src/modes/inrec.inc:22 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `irTick()` | src/modes/inrec.inc:94 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `is_source(module_type_t t)` | ritual/core/rack.c:564 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `isAudioFile(const char* name)` | src/main.cpp:5622 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `isGifFile(const char* name)` | src/main.cpp:5811 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `isImgFile(const char* name)` | src/main.cpp:5801 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `isMediaFile(const char* name)` | src/main.cpp:5819 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `NoteMap::isMenuKey(uint8_t row, uint8_t col)` | src/NoteMap.cpp:101 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `NoteMap::isNoteKey(uint8_t row, uint8_t col)` | src/NoteMap.cpp:97 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `isqrt32(uint32_t x)` | felucca/src/eng_noise.c:69 | [felucca/src/eng_noise.c](communities/felucca_src_eng_noise_c.md) |
| `SampleBank::issue_admin(uint64_t now_us)` | engine/sampler/sample_bank.cpp:407 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `SampleBank::issue_scan(uint64_t now_us)` | engine/sampler/sample_bank.cpp:639 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `SampleBank::issue_streams(uint64_t now_us)` | engine/sampler/sample_bank.cpp:487 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `isVidFile(const char* name)` | src/main.cpp:5631 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `isVidOrImgFile(const char* name)` | src/main.cpp:5815 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `isWavFile(const char* name)` | src/main.cpp:5627 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `jbtnHitTest(int lx, int ly)` | simulator/sim_window.cpp:194 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `join(a,b)` | src/hwv2/wifi_xfer.cpp:49 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `joyFromKeys()` | simulator/sim_window_hwv2.cpp:189 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `joyFromPoint(int x, int y)` | simulator/sim_window_hwv2.cpp:193 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `joyHitTest(int mx, int my)` | simulator/sim_window.cpp:620 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `joyStepY(uint32_t& next)` | src/main.cpp:107 | [src/main.cpp § GLOBALS](communities/src_main_cpp_GLOBALS.md) |
| `joystickCalibration()` | include/joystick.h:29 | [include/joystick.h](communities/include_joystick_h.md) |
| `joystickCalibration()` | include/joystick.h:57 | [include/joystick.h](communities/include_joystick_h.md) |
| `joyUnderHold(int b)` | src/main.cpp:4225 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `kbdEventBridge(uint8_t row, uint8_t col, bool pressed)` | src/main.cpp:15196 | [src/main.cpp § AUDIO EVENT BRIDGE](communities/src_main_cpp_AUDIO_EVENT_BRIDGE.md) |
| `kbdGetStats(uint32_t& n, uint32_t& maxMs)` | simulator/sim_hwv2.cpp:21 | [simulator/sim_hwv2.cpp](communities/simulator_sim_hwv2_cpp.md) |
| `kbdGetStats(uint32_t& pollCount, uint32_t& maxIntervalMs)` | simulator/sim_keyboard.cpp:21 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `kbdGetStats(uint32_t& n, uint32_t& maxMs)` | src/hwv2/board_hwv2.cpp:254 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `kbdGetStats(uint32_t& pollCount, uint32_t& maxIntervalMs)` | src/keyboard.cpp:315 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `kbdInject(uint8_t row, uint8_t col, bool down)` | src/hwv2/board_hwv2.cpp:256 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `kbdInject(uint8_t row, uint8_t col, bool down)` | src/keyboard.cpp:212 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `kbdPollTask(void* arg)` | src/keyboard.cpp:134 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `keeps_value(const rack_slot_t *s, int i)` | ritual/core/rack.c:1194 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `keyCell(int c, int y, uint8_t icon, const char* txt, bool on, uin...)` | src/main.cpp:11187 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `keyHitTest(int mx, int my, int* row, int* col)` | simulator/sim_window.cpp:604 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `keyInput(SDL_Scancode sc, bool down)` | simulator/sim_window_hwv2.cpp:201 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `keyLedColor(uint8_t row, uint8_t col)` | simulator/sim_window.cpp:32 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `kModesInOrder()` | src/modes/mode_table.inc:295 | [src/modes/mode_table.inc](communities/src_modes_mode_table_inc.md) |
| `knob_label_of(int e, int idx)` | src/felucca_host.c:102 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `knobNorm(float raw)` | src/hwv2/board_hwv2.cpp:109 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `knobSet(int k, float v)` | simulator/sim_window_hwv2.cpp:186 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `labelWidth(const char* text)` | simulator/sim_window.cpp:328 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `lanimButton(uint8_t btn, bool pressed)` | src/modes/lanim.inc:16 | [src/modes/lanim.inc](communities/src_modes_lanim_inc.md) |
| `lanimDraw(char* buf, size_t bufN)` | src/modes/lanim.inc:22 | [src/modes/lanim.inc](communities/src_modes_lanim_inc.md) |
| `lanimKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/lanim.inc:127 | [src/modes/lanim.inc](communities/src_modes_lanim_inc.md) |
| `lanimLabels()` | src/modes/lanim.inc:7 | [src/modes/lanim.inc](communities/src_modes_lanim_inc.md) |
| `lanimLeds()` | src/modes/lanim.inc:53 | [src/modes/lanim.inc](communities/src_modes_lanim_inc.md) |
| `Heap::largest_free()` | engine/core/heap.cpp:69 | [engine/core/heap.cpp](communities/engine_core_heap_cpp.md) |
| `Processor::layout(ProcOp op, Processor *p, uint8_t *base, bool with_fast, u...)` | engine/offline/process.cpp:65 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `ldAskLoad()` | src/project.inc:927 | [src/project.inc](communities/src_project_inc.md) |
| `ldB1()` | src/project.inc:928 | [src/project.inc](communities/src_project_inc.md) |
| `ldB2()` | src/project.inc:933 | [src/project.inc](communities/src_project_inc.md) |
| `ldB3()` | src/project.inc:938 | [src/project.inc](communities/src_project_inc.md) |
| `ldButton(uint8_t btn, bool pressed)` | src/project.inc:959 | [src/project.inc](communities/src_project_inc.md) |
| `ldDeleteNow()` | src/project.inc:881 | [src/project.inc](communities/src_project_inc.md) |
| `ldDraw(char* buf, size_t bufN)` | src/project.inc:1074 | [src/project.inc](communities/src_project_inc.md) |
| `ldDrawNaming()` | src/project.inc:1030 | [src/project.inc](communities/src_project_inc.md) |
| `ldEnc(int ea, int eb)` | src/project.inc:946 | [src/project.inc](communities/src_project_inc.md) |
| `ldEnter(uint8_t prev)` | src/project.inc:957 | [src/project.inc](communities/src_project_inc.md) |
| `ldKey(uint8_t row, uint8_t col, bool pressed)` | src/project.inc:969 | [src/project.inc](communities/src_project_inc.md) |
| `ldLabels()` | src/project.inc:997 | [src/project.inc](communities/src_project_inc.md) |
| `ldLeds()` | src/project.inc:1020 | [src/project.inc](communities/src_project_inc.md) |
| `ldLoad()` | src/project.inc:863 | [src/project.inc](communities/src_project_inc.md) |
| `ldModeBtn(int i, char* lbl, size_t n, bool act)` | src/project.inc:963 | [src/project.inc](communities/src_project_inc.md) |
| `ldMove(int d)` | src/project.inc:944 | [src/project.inc](communities/src_project_inc.md) |
| `ldNameOpen()` | src/project.inc:901 | [src/project.inc](communities/src_project_inc.md) |
| `ldNameRandom()` | src/project.inc:917 | [src/project.inc](communities/src_project_inc.md) |
| `ldNameSaveNow()` | src/project.inc:918 | [src/project.inc](communities/src_project_inc.md) |
| `ldNameStep(int col, int d)` | src/project.inc:912 | [src/project.inc](communities/src_project_inc.md) |
| `ldPots()` | src/project.inc:977 | [src/project.inc](communities/src_project_inc.md) |
| `ldPushB()` | src/project.inc:943 | [src/project.inc](communities/src_project_inc.md) |
| `ldReadPreview()` | src/project.inc:1001 | [src/project.inc](communities/src_project_inc.md) |
| `ldRescanAt(int num)` | src/project.inc:874 | [src/project.inc](communities/src_project_inc.md) |
| `ldScan()` | src/project.inc:817 | [src/project.inc](communities/src_project_inc.md) |
| `ldTick()` | src/project.inc:978 | [src/project.inc](communities/src_project_inc.md) |
| `ledShown(int i)` | simulator/sim_window_hwv2.cpp:133 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `ledUpdateTask(void*)` | src/main.cpp:15165 | [src/main.cpp § LED UPDATE TASK](communities/src_main_cpp_LED_UPDATE_TASK.md) |
| `lerp15(q15 a, q15 b, uint32_t frac)` | engine/dsp/interp.h:10 | [engine/dsp/interp.h](communities/engine_dsp_interp_h.md) |
| `libFxOn(int k)` | src/audio_engine.cpp:1974 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `Engine::load(const GraphDesc &g, int nvoices)` | engine/core/engine.cpp:94 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `SampleBank::load(const char *name, int head_ms, uint32_t spare, uint32_t w...)` | engine/sampler/sample_bank.cpp:84 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `Processor::load_frame(FrameReader &r, int64_t centre)` | engine/offline/process.cpp:199 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `SampleBank::load_mapped(const uint8_t *smp, uint32_t bytes)` | engine/sampler/sample_bank.cpp:104 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `loadLayout()` | simulator/sim_window_hwv2.cpp:89 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `loadOrConvertBvid(const String& path, uint8_t* outFrame2048)` | src/main.cpp:5880 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `lofi_amp(track_t *t, voice_t *v, int32_t adsr)` | felucca/src/eng_lofi.c:83 | [felucca/src/eng_lofi.c](communities/felucca_src_eng_lofi_c.md) |
| `lofi_desc(const track_t *t, uint32_t k)` | felucca/src/eng_lofi.c:50 | [felucca/src/eng_lofi.c](communities/felucca_src_eng_lofi_c.md) |
| `lofi_note_on(track_t *t, voice_t *v)` | felucca/src/eng_lofi.c:67 | [felucca/src/eng_lofi.c](communities/felucca_src_eng_lofi_c.md) |
| `lofi_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` | felucca/src/eng_lofi.c:119 | [felucca/src/eng_lofi.c](communities/felucca_src_eng_lofi_c.md) |
| `log(const char* file, int line, T msg)` | include/logger.h:4 | [include/logger.h](communities/include_logger_h.md) |
| `loop()` | src/main.cpp:17491 | [src/main.cpp § LOOP](communities/src_main_cpp_LOOP.md) |
| `lpApplyInput()` | src/modes/loop.inc:56 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpButton(uint8_t btn, bool pressed)` | src/modes/loop.inc:208 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpButton(uint8_t btn, bool pressed)` | src/modes/loop_slices_old.inc:125 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpDrain()` | src/modes/loop.inc:131 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpDrain()` | src/modes/loop_slices_old.inc:83 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpDraw(char* buf, size_t bufN)` | src/modes/loop.inc:318 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpDraw(char* buf, size_t bufN)` | src/modes/loop_slices_old.inc:180 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpEnc(int ea, int eb)` | src/modes/loop.inc:280 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpEnter(uint8_t prev)` | src/modes/loop.inc:189 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpEnter(uint8_t prev)` | src/modes/loop_slices_old.inc:112 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpErase()` | src/modes/loop.inc:173 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpExit(uint8_t next)` | src/modes/loop.inc:197 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpExit(uint8_t next)` | src/modes/loop_slices_old.inc:118 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpFmt(int k, char* o, size_t n, float* norm)` | src/modes/loop.inc:246 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpFmt(int k, char* o, size_t n, float* norm)` | src/modes/loop_slices_old.inc:151 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/loop.inc:217 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/loop_slices_old.inc:139 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpLabels()` | src/modes/loop.inc:184 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpLabels()` | src/modes/loop_slices_old.inc:107 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpLayerGain(int i)` | src/modes/loop.inc:54 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpLayerSemis(int i)` | src/modes/loop.inc:53 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpLeds()` | src/modes/loop.inc:405 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpLeds()` | src/modes/loop_slices_old.inc:230 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/loop.inc:294 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpPath(int n, char* out, size_t sz)` | src/modes/loop.inc:46 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpPath(int n, char* out, size_t sz)` | src/modes/loop_slices_old.inc:34 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpPeriod()` | src/modes/loop.inc:49 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpPlay()` | src/modes/loop.inc:207 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpPlaySlice(uint8_t s)` | src/modes/loop_slices_old.inc:36 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpPotLive(int i, char* out, size_t n, float* norm)` | src/modes/loop.inc:254 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpPotLive(int i, char* out, size_t n, float* norm)` | src/modes/loop_slices_old.inc:159 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpPots()` | src/modes/loop.inc:255 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpPots()` | src/modes/loop_slices_old.inc:160 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpPush()` | src/modes/loop.inc:293 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpRatio()` | src/modes/loop.inc:47 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpReady()` | src/modes/loop_slices_old.inc:35 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpRecBegin(uint8_t state, uint32_t target)` | src/modes/loop.inc:93 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpRecEnd(bool keep)` | src/modes/loop.inc:109 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpRecPress()` | src/modes/loop.inc:145 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpRecStart()` | src/modes/loop_slices_old.inc:51 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpRecStop(bool keep)` | src/modes/loop_slices_old.inc:68 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpRevNow()` | src/modes/loop.inc:48 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpStart(float pos)` | src/modes/loop.inc:72 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpStartLayer(int i, float pos)` | src/modes/loop.inc:66 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpStepTick()` | src/modes/loop.inc:183 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpStepTick()` | src/modes/loop_slices_old.inc:99 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpStop()` | src/modes/loop.inc:80 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpTakeLoaded(int take)` | src/modes/loop_slices_old.inc:45 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpTick()` | src/modes/loop.inc:303 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpTick()` | src/modes/loop_slices_old.inc:177 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `lpTurn()` | src/modes/loop.inc:160 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpUndo()` | src/modes/loop.inc:164 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpUpdate()` | src/modes/loop.inc:85 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `lpView(float* v0, float* v1)` | src/modes/loop.inc:276 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `ls(p)` | src/hwv2/wifi_xfer.cpp:52 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `macDecayMul(float sec)` | src/machine_dsp.inc:44 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `machineRender(q15 *L, q15 *R, int n)` | src/machine_dsp.inc:223 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `macNoise(uint32_t &s)` | src/machine_dsp.inc:41 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `macRender(MacVoice &v)` | src/machine_dsp.inc:138 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `macSin(float ph)` | src/machine_dsp.inc:43 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `macSqr(float ph)` | src/machine_dsp.inc:42 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `macSvf(MacVoice &v, float x, int out)` | src/machine_dsp.inc:131 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `macTrigger(uint8_t pad, float vel, float tuneOfs, float decayMul)` | src/machine_dsp.inc:46 | [src/machine_dsp.inc](communities/src_machine_dsp_inc.md) |
| `main()` | simulator/build-windows-hwv2/CMakeFiles/3.28.3/CompilerIdC/CMakeCCompilerId.c:848 | [simulator/build-windows-hwv2/CMakeFiles/3.28.3/CompilerIdC/CMakeCCompilerId.c](communities/simulator_build_windows_hwv2_CMakeFiles_3_28_3_CompilerIdC_CMakeCCompilerId_c.md) |
| `main(int argc, char* argv[])` | simulator/build-windows-hwv2/CMakeFiles/3.28.3/CompilerIdCXX/CMakeCXXCompilerId.cpp:844 | [simulator/build-windows-hwv2/CMakeFiles/3.28.3/CompilerIdCXX/CMakeCXXCompilerId.cpp](communities/simulator_build_windows_hwv2_CMakeFiles_3_28_3_CompilerIdCXX_CMakeCXXCompilerId_.md) |
| `main(int argc, char* argv[])` | simulator/sim_main.cpp:93 | [simulator/sim_main.cpp](communities/simulator_sim_main_cpp.md) |
| `map(T x, TL inLo, TH inHi, FL outLo, FH outHi)` | simulator/hal/Arduino.h:131 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `map(long x, long il, long ih, long ol, long oh)` | simulator/hal/Arduino.h:134 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `mapf(float x, float il, float ih, float ol, float oh)` | simulator/hal/Arduino.h:137 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `max(T a, T b)` | simulator/hal/Arduino.h:124 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `mcEditP(MachinePatch& p, int k, float d, float& acc)` | src/modes/drum_voices.inc:144 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `mcFactoryPatch(int i, MachinePatch& p)` | src/modes/drum_voices.inc:118 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `mcFmtP(const MachinePatch& p, int k, char* o, size_t n, float* norm)` | src/modes/drum_voices.inc:131 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `menuBack()` | src/main.cpp:8501 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `menuCatItem(uint8_t cat, uint8_t idx)` | src/main.cpp:4004 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuCatSize(uint8_t cat)` | src/main.cpp:4001 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuCols()` | src/main.cpp:3963 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuColW()` | src/main.cpp:3965 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuColW()` | src/main.cpp:3967 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuItemAppMode(MenuItem it)` | src/main.cpp:11483 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `menuItemByLabel(const char* lb)` | src/main.cpp:3953 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuItemListed(uint8_t item)` | src/main.cpp:4009 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuItemStep(int d)` | src/main.cpp:8493 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `menuKeyAt(uint8_t row, uint8_t col)` | src/main.cpp:8507 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `menuKeyEvent(uint8_t row, uint8_t col, bool down)` | src/main.cpp:8517 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `menuLayDefault()` | src/main.cpp:3938 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuLayParse(const char* key, const char* val)` | src/main.cpp:3969 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuMove(int dx, int dy)` | src/main.cpp:8451 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `menuPotTick()` | src/main.cpp:8531 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `menuRecentLoad()` | src/main.cpp:4015 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuRecentPush(MenuItem item)` | src/main.cpp:4027 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuTabCount()` | src/main.cpp:3950 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuTabName(int t)` | src/main.cpp:3951 | [src/main.cpp § INSTRUMENT BROWSER](communities/src_main_cpp_INSTRUMENT_BROWSER.md) |
| `menuTabStep(int d)` | src/main.cpp:8485 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `metalAlloc()` | src/metal_sophie.inc:469 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metalCap()` | src/metal_sophie.inc:509 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metAllocate(int pad)` | src/metal_sophie.inc:142 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metalMaxVoices()` | src/metal_sophie.inc:510 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metalRate()` | src/metal_sophie.inc:448 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metalRender(q15 *L, q15 *R, int n)` | src/metal_sophie.inc:399 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metalSetCap(int n)` | src/metal_sophie.inc:508 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metalSetHalfRate(bool half)` | src/metal_sophie.inc:507 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metalSetVoices(int n)` | src/metal_sophie.inc:511 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metClamp(float x, float lo, float hi)` | src/metal_sophie.inc:43 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metControl(MetVoice *v)` | src/metal_sophie.inc:212 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metK(float c, bool half)` | src/metal_sophie.inc:110 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metKeep(const MetVoice &v)` | src/metal_sophie.inc:130 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metLive(int *weakest)` | src/metal_sophie.inc:131 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metNoise(uint32_t *s)` | src/metal_sophie.inc:76 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metPsram(size_t bytes)` | src/metal_sophie.inc:461 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metRecip(float d)` | src/metal_sophie.inc:46 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metRenderVoice(MetVoice *v, int16_t *dly)` | src/metal_sophie.inc:253 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metric(const char* w, double& v)` | src/hw_test.cpp:210 | [src/hw_test.cpp](communities/src_hw_test_cpp.md) |
| `metSinT(float rad)` | src/metal_sophie.inc:54 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metSoft(float x)` | src/metal_sophie.inc:53 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metTrigger(int pad_index, int note, float vel, float tuneOfs, float ...)` | src/metal_sophie.inc:157 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metWrap(float x)` | src/metal_sophie.inc:61 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metWrapC(float x)` | src/metal_sophie.inc:66 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `metXor(uint32_t *s)` | src/metal_sophie.inc:70 | [src/metal_sophie.inc](communities/src_metal_sophie_inc.md) |
| `mi_model_name(int model)` | engine/modules/mi_osc.cpp:102 | [engine/modules/mi_osc.cpp](communities/engine_modules_mi_osc_cpp.md) |
| `mi_model_percussive(int model)` | engine/modules/mi_osc.cpp:103 | [engine/modules/mi_osc.cpp](communities/engine_modules_mi_osc_cpp.md) |
| `mi_render_preview(int model, q15 timbre, q15 morph, q15 harm, int32_t pitch...)` | engine/modules/mi_osc.cpp:240 | [engine/modules/mi_osc.cpp](communities/engine_modules_mi_osc_cpp.md) |
| `micAllBits(uint8_t bit)` | src/modes/micro.inc:640 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micApply()` | src/modes/micro.inc:105 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micBrMove(int d)` | src/modes/micro.inc:318 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micBrowseBack()` | src/modes/micro.inc:386 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micBrowseOpen(int k)` | src/modes/micro.inc:327 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micBrowsePick()` | src/modes/micro.inc:353 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micBrRows()` | src/modes/micro.inc:317 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micBrSync()` | src/modes/micro.inc:324 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micBtnHold(int i, bool on)` | src/modes/micro.inc:788 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micButton(uint8_t btn, bool pressed)` | src/modes/micro.inc:463 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micClearAll()` | src/modes/micro.inc:761 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micDelete()` | src/modes/micro.inc:750 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micDrain()` | src/modes/micro.inc:222 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micDraw(char* buf, size_t bufN)` | src/modes/micro.inc:1030 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micEnc(int ea, int eb)` | src/modes/micro.inc:715 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micEnter(uint8_t prev)` | src/modes/micro.inc:428 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micExit(uint8_t next)` | src/modes/micro.inc:440 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micFilePath(int k)` | src/modes/micro.inc:75 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micHas(int k)` | src/modes/micro.inc:74 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/micro.inc:798 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micLabels()` | src/modes/micro.inc:422 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micLeds()` | src/modes/micro.inc:1252 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micLiveSend()` | src/modes/micro.inc:889 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micLoadDraw(int k)` | src/modes/micro.inc:260 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micLoadSlot(int k)` | src/modes/micro.inc:188 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micMapLoad()` | src/modes/micro.inc:157 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micMapSave()` | src/modes/micro.inc:142 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/micro.inc:770 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micMonToggle()` | src/modes/micro.inc:462 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micNrStr(char* o, size_t n)` | src/modes/micro.inc:44 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micOptChange(int d)` | src/modes/micro.inc:645 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micOptPush(int i)` | src/modes/micro.inc:639 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micOptValue(int i, char* o, size_t n)` | src/modes/micro.inc:677 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micPageToggle()` | src/modes/micro.inc:744 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micPlay()` | src/modes/micro.inc:461 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micPlaySlot(int k)` | src/modes/micro.inc:473 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micPotLive(int i, char* out, size_t n, float* norm)` | src/modes/micro.inc:925 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micPots()` | src/modes/micro.inc:837 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micQAdd(int k)` | src/modes/micro.inc:410 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micQClear()` | src/modes/micro.inc:406 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micQStart()` | src/modes/micro.inc:396 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micQTick()` | src/modes/micro.inc:416 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micRecStart(int slot)` | src/modes/micro.inc:206 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micRecStop()` | src/modes/micro.inc:295 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micRetryTick()` | src/modes/micro.inc:242 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micros()` | simulator/hal/Arduino.h:107 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `micScope(int y0, int h)` | src/modes/micro.inc:1009 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micSetFile(int k, const char* path)` | src/modes/micro.inc:341 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micSlotName(int k, char* o, size_t n)` | src/modes/micro.inc:195 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micSlotOf(uint8_t row, uint8_t col)` | src/modes/micro.inc:127 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micTakePath(int n, char* out, size_t sz)` | src/modes/micro.inc:104 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micTakeReady(uint8_t slot, int16_t take, float boost)` | src/modes/micro.inc:287 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micTick()` | src/modes/micro.inc:943 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micToneStr(char* out, size_t n)` | src/modes/micro.inc:920 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micView(const MicSlot& m, float* v0, float* v1)` | src/modes/micro.inc:700 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micVolFollow()` | src/modes/micro.inc:904 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micWavHeader(File& f, uint32_t samples)` | src/modes/micro.inc:131 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `micWinMs(int k)` | src/modes/micro.inc:391 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `midiAllNotesOff(uint8_t)` | simulator/sim_midi.cpp:17 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiAllNotesOff(uint8_t ch)` | src/midi_usb.cpp:95 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiCC(uint8_t cc, uint8_t v, uint8_t ch)` | simulator/sim_midi.cpp:18 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiCC(uint8_t cc, uint8_t val, uint8_t ch)` | src/midi_usb.cpp:102 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiClockOutRestart()` | src/main.cpp:16250 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `midiClockOutService()` | src/main.cpp:16251 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `midiClockTask(void *)` | src/main.cpp:16285 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `midiClockTick()` | src/main.cpp:186 | [src/main.cpp § MIDI CLOCK (proposition 07)](communities/src_main_cpp_MIDI_CLOCK_proposition_07.md) |
| `midiDinBegin()` | simulator/sim_midi.cpp:20 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiDinBegin()` | src/midi_usb.cpp:16 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiDinBegin()` | src/midi_usb.cpp:58 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiDinRead(uint8_t*, uint8_t*, uint8_t*)` | simulator/sim_midi.cpp:21 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiDinRead(uint8_t* st, uint8_t* d1, uint8_t* d2)` | src/midi_usb.cpp:26 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiDinRead(uint8_t*, uint8_t*, uint8_t*)` | src/midi_usb.cpp:59 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiDinStats(uint32_t* m, uint32_t* d)` | simulator/sim_midi.cpp:22 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiDinStats(uint32_t* msgs, uint32_t* dropped)` | src/midi_usb.cpp:56 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiDinStats(uint32_t* msgs, uint32_t* dropped)` | src/midi_usb.cpp:60 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiDrum(uint8_t, uint8_t)` | simulator/sim_midi.cpp:23 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiDrum(uint8_t pad, uint8_t vel)` | src/midi_usb.cpp:120 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiFeJoyOut(float jx, float jy)` | src/main.cpp:3857 | [src/main.cpp § KEYBOARD LAYOUT](communities/src_main_cpp_KEYBOARD_LAYOUT.md) |
| `midiFeKnobOut(int k, float norm)` | src/main.cpp:3849 | [src/main.cpp § KEYBOARD LAYOUT](communities/src_main_cpp_KEYBOARD_LAYOUT.md) |
| `midiInMessage(uint8_t status, uint8_t d1, uint8_t d2)` | src/main.cpp:16210 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `midiInPlay(MidiInRoute rt, uint8_t note, float vel, bool on)` | src/main.cpp:16185 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `midiInReleaseAll()` | src/main.cpp:16203 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `midiInRouteFor(AppMode m)` | src/main.cpp:16170 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `midiMMC(uint8_t cmd)` | simulator/sim_midi.cpp:25 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiMMC(uint8_t cmd)` | src/midi_usb.cpp:132 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiModeBtn(int i, char* lbl, size_t n, bool act)` | src/main.cpp:10536 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `midiModeKeyNote(int row, int col)` | src/main.cpp:3836 | [src/main.cpp § KEYBOARD LAYOUT](communities/src_main_cpp_KEYBOARD_LAYOUT.md) |
| `midiNoteOff(uint8_t n, uint8_t ch)` | simulator/sim_midi.cpp:16 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiNoteOff(uint8_t note, uint8_t ch)` | src/midi_usb.cpp:87 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiNoteOn(uint8_t n, uint8_t v, uint8_t ch)` | simulator/sim_midi.cpp:15 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiNoteOn(uint8_t note, uint8_t vel, uint8_t ch)` | src/midi_usb.cpp:79 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiOutStats(uint32_t* n, uint32_t* last)` | simulator/sim_midi.cpp:14 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiOutStats(uint32_t* n, uint32_t* last)` | src/midi_usb.cpp:76 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiPitchBend(double v, uint8_t ch)` | simulator/sim_midi.cpp:19 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiPitchBend(double val, uint8_t ch)` | src/midi_usb.cpp:110 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiPotName(int p, char* out, size_t n)` | src/main.cpp:3798 | [src/main.cpp § MIDI STATE](communities/src_main_cpp_MIDI_STATE.md) |
| `midiReadPacket(midiEventPacket_t*)` | simulator/sim_midi.cpp:28 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiReadPacket(midiEventPacket_t* pkt)` | src/midi_usb.cpp:143 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiRealtime(uint8_t b)` | simulator/sim_midi.cpp:27 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `midiRealtime(uint8_t status)` | src/midi_usb.cpp:125 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `midiRKnob(int m, float pos)` | src/main.cpp:10148 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `midiService()` | src/main.cpp:16264 | [src/main.cpp § MIDI IN (proposition 07)](communities/src_main_cpp_MIDI_IN_proposition_07.md) |
| `millis()` | simulator/hal/Arduino.h:101 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `mimeOf(const char* p)` | src/hwv2/wifi_xfer.cpp:118 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `min(T a, T b)` | simulator/hal/Arduino.h:123 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `mip_band(uint32_t inc)` | engine/dsp/wavetables.h:27 | [engine/dsp/wavetables.h](communities/engine_dsp_wavetables_h.md) |
| `mip_read(const int16_t *t, uint32_t ph)` | engine/dsp/wavetables.h:34 | [engine/dsp/wavetables.h](communities/engine_dsp_wavetables_h.md) |
| `mixActive(int b)` | src/main.cpp:7631 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixBusBanner(int b, char* lab, size_t labSz, char* val, size_t valSz)` | src/main.cpp:7745 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixBusScale(q15 *L, q15 *R, int bus, bool scale = true)` | src/audio_engine.cpp:3951 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `mixerKey(uint8_t row, uint8_t col, bool pressed)` | src/main.cpp:7783 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixerPots()` | src/main.cpp:7761 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixerResetSel()` | src/main.cpp:7791 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixerTick()` | src/main.cpp:7673 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixGain(int b)` | src/main.cpp:7630 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixGainApply(int b, float d)` | src/main.cpp:7741 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixGainStep(int b, float d)` | src/main.cpp:7752 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixIsOff(int b)` | src/main.cpp:7629 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixLoad()` | src/main.cpp:7634 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixPatStep(int b, int d)` | src/main.cpp:7704 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixPeakKeep(int bus, int32_t pk)` | src/audio_engine.cpp:3945 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `mixPotName(int k)` | src/main.cpp:7740 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixPotTrack()` | src/main.cpp:7727 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixSave()` | src/main.cpp:7660 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixSelect(int b)` | src/main.cpp:7722 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mixTouch(int b)` | src/main.cpp:7632 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `mk()` | src/hwv2/wifi_xfer.cpp:72 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `mod2ApplyP4P7()` | src/main.cpp:8555 | [src/main.cpp § MOD2 HELPERS](communities/src_main_cpp_MOD2_HELPERS.md) |
| `mod2ParamVal(uint8_t pi)` | src/main.cpp:8550 | [src/main.cpp § MOD2 HELPERS](communities/src_main_cpp_MOD2_HELPERS.md) |
| `mod_scaled_q8(int32_t v_q8, int32_t range)` | engine/core/module.h:220 | [engine/core/module.h](communities/engine_core_module_h.md) |
| `modDjvuNext(ModSlot &s)` | src/main.cpp:4943 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `modeAccent(AppMode m)` | src/main.cpp:10756 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `modeBus(AppMode m)` | src/main.cpp:7474 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `modePoolInit()` | src/audio_engine.cpp:190 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `modePotsDispatch()` | src/main.cpp:16646 | [src/main.cpp § LOOP](communities/src_main_cpp_LOOP.md) |
| `modExcursion(float sample, float base, float mn, float mx)` | src/main.cpp:5447 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `modRetunePitch()` | src/audio_engine.cpp:6283 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `modSlotAllocFxParam()` | src/main.cpp:4962 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `modSlotApplyDirect(ModSlot &s, float sample)` | src/main.cpp:5464 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `modSlotFindFxParam(uint8_t fx, uint8_t param)` | src/main.cpp:4967 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `modSlotRestore(ModSlot &s)` | src/main.cpp:5472 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `modSlotsTick10ms()` | src/main.cpp:5481 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `module_type_of()` | engine/core/module.h:270 | [engine/core/module.h](communities/engine_core_module_h.md) |
| `modUsesAmbientBase()` | src/main.cpp:5461 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `modWaveformSample(ModWaveShape shape, float phase, float shHold)` | src/main.cpp:4950 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `Engine::mono_play(int note, q15 velocity)` | engine/core/engine.cpp:251 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::mono_remove(int note)` | engine/core/engine.cpp:271 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `motion_lane_value_q16(const MotionBlob &b, int lane, int steps, uint32_t pos_q16)` | engine/modules/motion_seq.cpp:6 | [engine/modules/motion_seq.cpp](communities/engine_modules_motion_seq_cpp.md) |
| `motion_steps(int steps)` | engine/modules/motion_seq.h:32 | [engine/modules/motion_seq.h](communities/engine_modules_motion_seq_h.md) |
| `MP3FindSyncWord(unsigned char* buf, int nBytes)` | simulator/sim_mp3dec.cpp:48 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3FindSyncWord(unsigned char* buf, int nBytes)` | simulator/sim_mp3dec.cpp:179 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3FreeDecoder(HMP3Decoder hDec)` | simulator/sim_mp3dec.cpp:46 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3FreeDecoder(HMP3Decoder hDec)` | simulator/sim_mp3dec.cpp:171 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3GetLastFrameInfo(HMP3Decoder hDec, MP3FrameInfo* info)` | simulator/sim_mp3dec.cpp:81 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3GetLastFrameInfo(HMP3Decoder hDec, MP3FrameInfo* info)` | simulator/sim_mp3dec.cpp:226 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3GetNextFrameInfo(HMP3Decoder /*hDec*/, MP3FrameInfo* info, unsigned char* ...)` | simulator/sim_mp3dec.cpp:93 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3GetNextFrameInfo(HMP3Decoder /*hDec*/, MP3FrameInfo* info, unsigned char* ...)` | simulator/sim_mp3dec.cpp:238 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3InitDecoder(void)` | simulator/sim_mp3dec.cpp:41 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `MP3InitDecoder(void)` | simulator/sim_mp3dec.cpp:162 | [simulator/sim_mp3dec.cpp](communities/simulator_sim_mp3dec_cpp.md) |
| `mpAdvance(int64_t pos)` | src/modes/mpc.inc:396 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpBankOf(int b)` | src/modes/mpc.inc:132 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpButton(uint8_t btn, bool pressed)` | src/modes/mpc.inc:536 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCurPat()` | src/modes/mpc.inc:419 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyDamp(uint8_t pad, float velMul, int bank = -1)` | src/modes/mpc.inc:325 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyEng(int h, int role, int k, float* tune)` | src/modes/mpc.inc:217 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyEnsure()` | src/modes/mpc.inc:182 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyFactory(int i, MetalPatch& p)` | src/modes/mpc.inc:161 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyHolds(int k)` | src/modes/mpc.inc:128 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyMuteEng(int m)` | src/modes/mpc.inc:198 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyMutePatch(int m, MetalPatch& p)` | src/modes/mpc.inc:199 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyPatch(int i, MetalPatch& p)` | src/modes/mpc.inc:187 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCySend()` | src/modes/mpc.inc:233 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpCyShared(int k)` | src/modes/mpc.inc:127 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpDraw(char* buf, size_t bufN)` | src/modes/mpc.inc:671 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpDrumBtn()` | src/modes/mpc.inc:545 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpDrumEd()` | src/modes/mpc.inc:239 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpDrumOf(int p, int d, int b = -1)` | src/modes/mpc.inc:135 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEdEdit(int d, int pg, int k, float dl, float& acc)` | src/modes/mpc.inc:254 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEdFmt(int d, int pg, int k, char* o, size_t n, float* norm)` | src/modes/mpc.inc:250 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEdLabel(int d, int pg)` | src/modes/mpc.inc:247 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEdName(int d)` | src/modes/mpc.inc:248 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEdPages(int d)` | src/modes/mpc.inc:246 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEdPar(int d, int pg, int k)` | src/modes/mpc.inc:249 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEngNote(int e)` | src/modes/mpc.inc:215 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEnsure()` | src/modes/mpc.inc:294 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpEnter(uint8_t prev)` | src/modes/mpc.inc:530 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpExit(uint8_t next)` | src/modes/mpc.inc:531 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpFactoryKit()` | src/modes/mpc.inc:268 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpFmt(int k, char* o, size_t n, float* norm)` | src/modes/mpc.inc:592 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpFxSet(uint8_t k, bool on)` | src/modes/mpc.inc:433 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpFxSync(uint8_t want)` | src/modes/mpc.inc:444 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpH2Ensure()` | src/modes/mpc.inc:150 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpH2Factory()` | src/modes/mpc.inc:138 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpHit(uint8_t pad, bool rel, float velMul = 1.0f, int bank = -1)` | src/modes/mpc.inc:342 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpIsCy(int d)` | src/modes/mpc.inc:129 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpIsHat(int p)` | src/modes/mpc.inc:115 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/mpc.inc:580 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpLabels()` | src/modes/mpc.inc:519 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpLeds()` | src/modes/mpc.inc:751 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpLen()` | src/modes/mpc.inc:108 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpLoopTick()` | src/modes/mpc.inc:472 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpLp()` | src/modes/mpc.inc:107 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpMap(int d, int b = -1)` | src/modes/mpc.inc:133 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpMod(int64_t a, int64_t m)` | src/modes/mpc.inc:373 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/mpc.inc:564 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpPadOfSlot(int s)` | src/modes/mpc.inc:114 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpPatClear()` | src/modes/mpc.inc:420 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpPatStep(int d)` | src/modes/mpc.inc:418 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpPlaySnd(const MpSnd& s, float velMul, int pad = -1, bool rel = fa...)` | src/modes/mpc.inc:311 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpPosAt(uint32_t ms)` | src/modes/mpc.inc:368 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpPotLive(int i, char* out, size_t n, float* norm)` | src/modes/mpc.inc:616 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpPots()` | src/modes/mpc.inc:621 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpQPush(uint8_t f)` | src/modes/mpc.inc:358 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpQueue(uint8_t l)` | src/modes/mpc.inc:412 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpRecord(uint8_t f, int64_t raw, bool fromRoll)` | src/modes/mpc.inc:374 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpRollTick(uint32_t now)` | src/modes/mpc.inc:455 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpRollTicks()` | src/modes/mpc.inc:450 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpS16()` | src/modes/mpc.inc:366 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpSlotOf(uint8_t row, uint8_t col)` | src/modes/mpc.inc:109 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpSlotOfPad(int p)` | src/modes/mpc.inc:116 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpSndAt(int p, int side, int b = -1)` | src/modes/mpc.inc:156 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpSndName(int d)` | src/modes/mpc.inc:160 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpStartRun()` | src/modes/mpc.inc:411 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpTick()` | src/modes/mpc.inc:665 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `mpUndo()` | src/modes/mpc.inc:421 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `ms_pattern_default(ms_pattern_t *p)` | ritual/core/rack.c:500 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `ms_pool_free(const rack_t *r)` | ritual/core/rack.c:511 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `ms_value_at(const ms_lane_t *l, int steps, float pos)` | ritual/core/ui_graphs.c:309 | [ritual/core/ui_graphs.c](communities/ritual_core_ui_graphs_c.md) |
| `msCard(int cx, int cy, int w, int h, bool big, int idx, bool tab...)` | src/menu_styles.inc:72 | [src/menu_styles.inc](communities/src_menu_styles_inc.md) |
| `msDraw()` | src/menu_styles.inc:134 | [src/menu_styles.inc](communities/src_menu_styles_inc.md) |
| `msDrawCarousel(unsigned long t)` | src/menu_styles.inc:91 | [src/menu_styles.inc](communities/src_menu_styles_inc.md) |
| `msDrawList(unsigned long t)` | src/menu_styles.inc:20 | [src/menu_styles.inc](communities/src_menu_styles_inc.md) |
| `msg(s)` | src/hwv2/wifi_xfer.cpp:50 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `msgShow(const char* label, const char* text)` | src/main.cpp:4136 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `msItemCol(MenuItem it)` | src/menu_styles.inc:11 | [src/menu_styles.inc](communities/src_menu_styles_inc.md) |
| `mtEditP(MetalPatch& p, int slot, float d, float& acc)` | src/modes/drum_voices.inc:86 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `mtFactoryPatch(int i, MetalPatch& p)` | src/modes/drum_voices.inc:23 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `mtFmtP(const MetalPatch& p, int slot, char* o, size_t n, float* ...)` | src/modes/drum_voices.inc:61 | [src/modes/drum_voices.inc](communities/src_modes_drum_voices_inc.md) |
| `mul15(q15 a, q15 b)` | engine/dsp/q.h:32 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `mul15n(q15 a, q15 b)` | engine/dsp/q.h:31 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `mul31(q31 a, q31 b)` | engine/dsp/q.h:55 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `mul31_15(q31 a, q15 b)` | engine/dsp/q.h:63 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `mul_wrap(int32_t a, int32_t b)` | felucca/src/dsp.c:74 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `mulh(int32_t a, int32_t b)` | engine/dsp/q.h:36 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `mulq(q31 a, q31 b, int shift)` | engine/dsp/q.h:68 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `mulq15(int32_t a, int32_t b)` | felucca/src/dsp.c:64 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `mulq16(int32_t a, uint32_t k)` | felucca/src/dsp.c:66 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `Multiplexer::Multiplexer(uint8_t s0, uint8_t s1, uint8_t s2, uint8_t s3, uint8_t com)` | simulator/sim_mux.cpp:32 | [simulator/sim_mux.cpp](communities/simulator_sim_mux_cpp.md) |
| `Multiplexer::Multiplexer(uint8_t PIN_s0, uint8_t PIN_s1, uint8_t PIN_s2, uint8_t P...)` | src/mux.cpp:3 | [src/mux.cpp](communities/src_mux_cpp.md) |
| `muxRead(uint8_t ch, int reads)` | src/hwv2/board_hwv2.cpp:96 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `neg15(q15 a)` | engine/dsp/q.h:29 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `neg31(q31 a)` | engine/dsp/q.h:53 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `Heap::next(Hdr *h)` | engine/core/heap.cpp:8 | [engine/core/heap.cpp](communities/engine_core_heap_cpp.md) |
| `nextFrame(float* l, float* r)` | simulator/audio_out_web.c:36 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `NoteMap::nextOctave()` | src/NoteMap.cpp:60 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `NoteMap::nextScale()` | src/NoteMap.cpp:50 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `noAvgRgb(int x0, int y0, int w, int h)` | src/modes/noise.inc:96 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noButton(uint8_t btn, bool pressed)` | src/modes/noise.inc:52 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noCellsH()` | src/modes/noise.inc:38 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noCellsW()` | src/modes/noise.inc:37 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `nodeCreated(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user)` | simulator/audio_out_web.c:69 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `noDraw(char* buf, size_t bufN)` | src/modes/noise.inc:168 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noEnter(uint8_t prev)` | src/modes/noise.inc:45 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noFillCells()` | src/modes/noise.inc:40 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noFillLat(int8_t* l)` | src/modes/noise.inc:41 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noFmt(int i, char* out, size_t n, float* norm)` | src/modes/noise.inc:66 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noGrad(int v, int x, int y)` | src/modes/noise.inc:146 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noise32(int32_t *st)` | felucca/src/dsp.c:133 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `noise_desc(const track_t *t, uint32_t k)` | felucca/src/eng_noise.c:45 | [felucca/src/eng_noise.c](communities/felucca_src_eng_noise_c.md) |
| `noise_inc(int32_t p)` | felucca/src/eng_noise.c:58 | [felucca/src/eng_noise.c](communities/felucca_src_eng_noise_c.md) |
| `noise_note_on(track_t *t, voice_t *v)` | felucca/src/eng_noise.c:86 | [felucca/src/eng_noise.c](communities/felucca_src_eng_noise_c.md) |
| `noise_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` | felucca/src/eng_noise.c:99 | [felucca/src/eng_noise.c](communities/felucca_src_eng_noise_c.md) |
| `noKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/noise.inc:60 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noLabels()` | src/modes/noise.inc:44 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noLeds()` | src/modes/noise.inc:125 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noLedsCompute()` | src/modes/noise.inc:114 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/noise.inc:53 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noo2AllNotesOff()` | src/main.cpp:1837 | [src/main.cpp § NOOB2 STATE (MODE_NOOB2)](communities/src_main_cpp_NOOB2_STATE_MODE_NOOB2.md) |
| `noo2ApplyPreset()` | src/main.cpp:1825 | [src/main.cpp § NOOB2 STATE (MODE_NOOB2)](communities/src_main_cpp_NOOB2_STATE_MODE_NOOB2.md) |
| `noo2GenerateEvent(NooEvent& e)` | src/main.cpp:1870 | [src/main.cpp § NOOB2 STATE (MODE_NOOB2)](communities/src_main_cpp_NOOB2_STATE_MODE_NOOB2.md) |
| `noo2MidiNoteForDegree(int idx)` | src/main.cpp:1829 | [src/main.cpp § NOOB2 STATE (MODE_NOOB2)](communities/src_main_cpp_NOOB2_STATE_MODE_NOOB2.md) |
| `noo2Reseed()` | src/main.cpp:1887 | [src/main.cpp § NOOB2 STATE (MODE_NOOB2)](communities/src_main_cpp_NOOB2_STATE_MODE_NOOB2.md) |
| `noo2TriggerVoice(uint8_t note, uint32_t offAtMs, uint8_t chordSize = 1)` | src/main.cpp:1844 | [src/main.cpp § NOOB2 STATE (MODE_NOOB2)](communities/src_main_cpp_NOOB2_STATE_MODE_NOOB2.md) |
| `nooAllNotesOff()` | src/main.cpp:1725 | [src/main.cpp § NOOB STATE (MODE_NOOB)](communities/src_main_cpp_NOOB_STATE_MODE_NOOB.md) |
| `nooApplyVoice()` | src/main.cpp:1703 | [src/main.cpp § NOOB STATE (MODE_NOOB)](communities/src_main_cpp_NOOB_STATE_MODE_NOOB.md) |
| `noobCurVoice()` | src/main.cpp:8293 | [src/main.cpp § MERGED TWIN MODES (NOOB, OMNI, X0X)](communities/src_main_cpp_MERGED_TWIN_MODES_NOOB_OMNI_X0X.md) |
| `noobSetVoice(uint8_t voice)` | src/main.cpp:8296 | [src/main.cpp § MERGED TWIN MODES (NOOB, OMNI, X0X)](communities/src_main_cpp_MERGED_TWIN_MODES_NOOB_OMNI_X0X.md) |
| `nooGenerateEvent(NooEvent& e)` | src/main.cpp:1772 | [src/main.cpp § NOOB STATE (MODE_NOOB)](communities/src_main_cpp_NOOB_STATE_MODE_NOOB.md) |
| `nooMidiNoteForDegree(int idx)` | src/main.cpp:1714 | [src/main.cpp § NOOB STATE (MODE_NOOB)](communities/src_main_cpp_NOOB_STATE_MODE_NOOB.md) |
| `nooReseed()` | src/main.cpp:1793 | [src/main.cpp § NOOB STATE (MODE_NOOB)](communities/src_main_cpp_NOOB_STATE_MODE_NOOB.md) |
| `nooTriggerVoice(uint8_t note, uint32_t offAtMs, uint8_t chordSize = 1)` | src/main.cpp:1735 | [src/main.cpp § NOOB STATE (MODE_NOOB)](communities/src_main_cpp_NOOB_STATE_MODE_NOOB.md) |
| `noPotLive(int i, char* out, size_t n, float* norm)` | src/modes/noise.inc:74 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noPots()` | src/modes/noise.inc:75 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noPx(int x, int y, uint8_t c)` | src/modes/noise.inc:160 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noRand()` | src/modes/noise.inc:36 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noRandCol()` | src/modes/noise.inc:39 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noRedraw()` | src/modes/noise.inc:42 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `noSin(int a)` | src/modes/noise.inc:154 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `Engine::note_off(int note)` | engine/core/engine.cpp:200 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::note_on(int note, int velocity127)` | engine/core/engine.cpp:195 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `noteKeyLeds()` | src/beat_menu.inc:44 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `noteLedColour(uint8_t note, bool act)` | src/beat_menu.inc:35 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `noteLedMode()` | src/beat_menu.inc:29 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `noteNameOf(int semi)` | src/NoteMap.cpp:14 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `notePreviewSafeDuringFxOverlay()` | src/main.cpp:15279 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `notesIdx(int r, int c)` | src/hwv2/hwv2_map.cpp:86 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `NoteToFrequency(float midi_note)` | engine/mi/plaits/dsp/engine/engine.h:39 | [engine/mi/plaits/dsp/engine/engine.h](communities/engine_mi_plaits_dsp_engine_engine_h.md) |
| `noTick()` | src/modes/noise.inc:92 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `nowUs()` | src/audio_engine.cpp:6528 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `oled_prepare()` | include/joystick.h:13 | [include/joystick.h](communities/include_joystick_h.md) |
| `SampleBank::onsets(int id, Onset *out, int max)` | engine/sampler/sample_bank.cpp:585 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `SmpImporter::openMp3()` | src/smp_import.cpp:228 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `SmpImporter::openWav()` | src/smp_import.cpp:190 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `osc_pulse(uint32_t t, uint32_t dt, uint32_t pw)` | engine/dsp/osc.h:36 | [engine/dsp/osc.h](communities/engine_dsp_osc_h.md) |
| `osc_pulse(uint32_t ph, uint32_t inc, uint32_t pw)` | felucca/src/dsp.c:109 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `osc_saw(uint32_t t, uint32_t dt)` | engine/dsp/osc.h:29 | [engine/dsp/osc.h](communities/engine_dsp_osc_h.md) |
| `osc_saw(uint32_t ph, uint32_t inc)` | felucca/src/dsp.c:104 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `osc_sine(uint32_t ph)` | felucca/src/dsp.c:84 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `osc_tri(uint32_t t, uint32_t dt)` | engine/dsp/osc.h:57 | [engine/dsp/osc.h](communities/engine_dsp_osc_h.md) |
| `osc_tri(uint32_t ph)` | felucca/src/dsp.c:114 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `oscxShapeVoiceCap(SynthShape s)` | src/audio_engine.cpp:2842 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `out_reg(int db)` | src/hwv2/codec_es8388.cpp:37 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `outEqMake(const AudioOutEq& e, int k, float fs)` | src/audio_engine.cpp:4320 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `outMsg(uint8_t a, uint8_t b, uint8_t c)` | simulator/sim_midi.cpp:12 | [simulator/sim_midi.cpp](communities/simulator_sim_midi_cpp.md) |
| `outNote(uint8_t a, uint8_t b, uint8_t c)` | src/midi_usb.cpp:75 | [src/midi_usb.cpp](communities/src_midi_usb_cpp.md) |
| `overlayFxEnterAutomation(uint8_t opt)` | src/main.cpp:8840 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `overlayFxKeyRelease(uint8_t row, uint8_t col)` | src/main.cpp:8855 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `overlayFxPunchKeyRelease(uint8_t row, uint8_t col)` | src/main.cpp:8877 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `overlayFxToggle(uint8_t opt)` | src/main.cpp:8735 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `overlayKeyEvent(uint8_t row, uint8_t col, bool pressed)` | src/main.cpp:8886 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `overlayKeyPress(uint8_t row, uint8_t col)` | src/main.cpp:8898 | [src/main.cpp § OVERLAY KEY HANDLER](communities/src_main_cpp_OVERLAY_KEY_HANDLER.md) |
| `pads_graph_build(const rack_t &fx, const synth_config_t &cfg, const Regist...)` | ritual/platform/engine/rack_graph.cpp:345 | [ritual/platform/engine/rack_graph.cpp](communities/ritual_platform_engine_rack_graph_cpp.md) |
| `padSounding(int pad)` | src/audio_engine.cpp:6453 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `padsSetBlob(const void *data, size_t bytes)` | src/audio_engine.cpp:1528 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `padsSetParam(int idx, int32_t v)` | src/audio_engine.cpp:1534 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `pairs_ok(const void *p, int n)` | engine/dsp/block.h:13 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `panelSetup(bool reset)` | src/hwv2/display_hwv2.cpp:114 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `param_adjust(synth_params_t *p, param_id_t id, int dir)` | ritual/core/synth_params.c:105 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `param_format(const synth_params_t *p, param_id_t id, char *out, size_t n)` | ritual/core/synth_params.c:126 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `param_is_continuous(param_id_t id)` | ritual/core/synth_params.c:112 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `param_label(param_id_t id)` | ritual/core/synth_params.c:124 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `param_norm(const synth_params_t *p, param_id_t id)` | ritual/core/synth_params.c:114 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `param_reset(synth_params_t *p, param_id_t id)` | ritual/core/synth_params.c:81 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `param_set_norm(synth_params_t *p, param_id_t id, float n)` | ritual/core/synth_params.c:119 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `parButton(uint8_t btn, bool pressed)` | src/modes/param.inc:101 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parDraw(char* buf, size_t bufN)` | src/modes/param.inc:245 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parEnter(uint8_t prev)` | src/modes/param.inc:99 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parExit(uint8_t next)` | src/modes/param.inc:100 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parFmt(int k, char* o, size_t n)` | src/modes/param.inc:48 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parIcon(int k, int x, int y)` | src/modes/param.inc:168 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/param.inc:126 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parLabels()` | src/modes/param.inc:96 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parLeds()` | src/modes/param.inc:322 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parPots()` | src/modes/param.inc:127 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parStep(int d, bool big)` | src/modes/param.inc:75 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parThemeIdx()` | src/modes/param.inc:64 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parThemeN()` | src/modes/param.inc:63 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parThemeSet(int i)` | src/modes/param.inc:68 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `parTick()` | src/modes/param.inc:141 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `StepSeq::pass_start(uint64_t t)` | engine/core/sequencer.cpp:39 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `Processor::paul_frame(FrameReader &r)` | engine/offline/process.cpp:292 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `pcmCleanStart()` | src/main.cpp:6213 | [src/main.cpp § PCM CACHE CLEANER](communities/src_main_cpp_PCM_CACHE_CLEANER.md) |
| `pcmCleanStep(uint8_t entriesPerCall = 6)` | src/main.cpp:6225 | [src/main.cpp § PCM CACHE CLEANER](communities/src_main_cpp_PCM_CACHE_CLEANER.md) |
| `pd_fold_gain(uint32_t fold, uint32_t inc)` | felucca/src/eng_phase.c:141 | [felucca/src/eng_phase.c](communities/felucca_src_eng_phase_c.md) |
| `pd_setup(pd_t *b, uint32_t w, uint32_t dcw)` | felucca/src/eng_phase.c:33 | [felucca/src/eng_phase.c](communities/felucca_src_eng_phase_c.md) |
| `pd_slope(uint32_t span, uint32_t len)` | felucca/src/eng_phase.c:31 | [felucca/src/eng_phase.c](communities/felucca_src_eng_phase_c.md) |
| `pd_wave(const pd_t *b, uint32_t ph)` | felucca/src/eng_phase.c:74 | [felucca/src/eng_phase.c](communities/felucca_src_eng_phase_c.md) |
| `pdesc_choices(const param_desc_t *d)` | ritual/control/param.h:59 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_clamp(const param_desc_t *d, float v)` | ritual/control/param.h:54 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_detents(const param_desc_t *d, float v, int detents)` | ritual/control/param.h:98 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_fine_lin(float step, int decimals)` | ritual/control/param.h:65 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_fine_log(float factor)` | ritual/control/param.h:69 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_format(const param_desc_t *d, float v, char *out, size_t size)` | ritual/control/param.h:130 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_from_norm(const param_desc_t *d, float n)` | ritual/control/param.h:118 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_is_continuous(const param_desc_t *d)` | ritual/control/param.h:57 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_is_value(const param_desc_t *d)` | ritual/control/param.h:55 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_log_scale(const param_desc_t *d)` | ritual/control/param.h:62 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_step(const param_desc_t *d, float v, int dir, bool fine)` | ritual/control/param.h:72 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `pdesc_to_norm(const param_desc_t *d, float v)` | ritual/control/param.h:111 | [ritual/control/param.h](communities/ritual_control_param_h.md) |
| `peChanged(bool refit)` | src/modes/param_eq.inc:44 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peClose()` | src/modes/param_eq.inc:97 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peDraw(char* buf, size_t bufN)` | src/modes/param_eq.inc:116 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peFactory(int which, int line)` | src/modes/param_eq.inc:73 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peFmt(uint8_t id, char* o, size_t n)` | src/modes/param_eq.inc:26 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peFreqStep(int v, int d, int lo, int hi)` | src/modes/param_eq.inc:43 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peHz(char* o, size_t n, int hz)` | src/modes/param_eq.inc:25 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peId(int line)` | src/modes/param_eq.inc:14 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peIsOpen()` | src/modes/param_eq.inc:95 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/param_eq.inc:107 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peLineStep(int d)` | src/modes/param_eq.inc:98 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peMetric(int k)` | src/modes/param_eq.inc:164 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/param_eq.inc:99 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peN()` | src/modes/param_eq.inc:13 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peName(uint8_t id)` | src/modes/param_eq.inc:15 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `Sequencer::pending(uint64_t *at)` | engine/core/sequencer.cpp:231 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::pending(uint64_t *at)` | engine/core/sequencer.cpp:331 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `peOpen(int which)` | src/modes/param_eq.inc:96 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `SmpImporter::percent()` | src/smp_import.cpp:177 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `peRespDb(float hz)` | src/modes/param_eq.inc:112 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `peStep(int d)` | src/modes/param_eq.inc:49 | [src/modes/param_eq.inc](communities/src_modes_param_eq_inc.md) |
| `phase_note_on(track_t *t, voice_t *v)` | felucca/src/eng_phase.c:125 | [felucca/src/eng_phase.c](communities/felucca_src_eng_phase_c.md) |
| `phase_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` | felucca/src/eng_phase.c:252 | [felucca/src/eng_phase.c](communities/felucca_src_eng_phase_c.md) |
| `phAsk()` | src/modes/photo.inc:54 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phClose()` | src/modes/photo.inc:60 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phClose()` | src/modes/photo.inc:341 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phDraw()` | src/modes/photo.inc:267 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phDraw()` | src/modes/photo.inc:344 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phEnc(int ea, int eb)` | src/modes/photo.inc:231 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phEnc(int, int)` | src/modes/photo.inc:342 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phExit(uint8_t)` | src/modes/photo.inc:228 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phExit(uint8_t)` | src/modes/photo.inc:346 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phIndex(int* count)` | src/modes/photo.inc:80 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phJoy()` | src/modes/photo.inc:166 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/photo.inc:248 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phModeBtn(int, char*, size_t, bool)` | src/modes/photo.inc:343 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phOpen(const String& path)` | src/modes/photo.inc:59 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phOpen(const String&)` | src/modes/photo.inc:340 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phPreview(const ImgView& v)` | src/modes/photo.inc:122 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phRead(void* ctx, uint8_t* buf, size_t n)` | src/modes/photo.inc:47 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phRun()` | src/modes/photo.inc:88 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phSeek(void* ctx, size_t pos)` | src/modes/photo.inc:52 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phShowing()` | src/modes/photo.inc:45 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phShowing()` | src/modes/photo.inc:339 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phStep(int dir)` | src/modes/photo.inc:68 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phTaskFn(void*)` | src/modes/photo.inc:111 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phTick()` | src/modes/photo.inc:192 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phTick()` | src/modes/photo.inc:345 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phViewChanged()` | src/modes/photo.inc:163 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `phZoomTag(int y)` | src/modes/photo.inc:258 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `pianoNote(uint8_t row, uint8_t col, uint8_t baseNote)` | src/main.cpp:3829 | [src/main.cpp § KEYBOARD LAYOUT](communities/src_main_cpp_KEYBOARD_LAYOUT.md) |
| `SampleBank::pick(int inst, int note, int vel)` | engine/sampler/sample_bank.cpp:275 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `pinMode(uint8_t, uint8_t)` | simulator/hal/Arduino.h:142 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `pitch_inc(uint32_t p)` | felucca/src/fe_tables.h:122 | [felucca/src/fe_tables.h](communities/felucca_src_fe_tables_h.md) |
| `pitch_inc(uint32_t p)` | felucca/src/fe_tables_16k.h:122 | [felucca/src/fe_tables_16k.h](communities/felucca_src_fe_tables_16k_h.md) |
| `pitch_inc(uint32_t p)` | felucca/src/fe_tables_32k.h:122 | [felucca/src/fe_tables_32k.h](communities/felucca_src_fe_tables_32k_h.md) |
| `pitch_line(int32_t p0, int32_t pm, int32_t pe, int n, uint32_t a4_in...)` | engine/dsp/phase.h:58 | [engine/dsp/phase.h](communities/engine_dsp_phase_h.md) |
| `pitch_to_cv(int32_t pitch)` | engine/modules/builtin.h:21 | [engine/modules/builtin.h](communities/engine_modules_builtin_h.md) |
| `pitch_to_inc(int32_t pitch, uint32_t a4_inc)` | engine/dsp/phase.h:44 | [engine/dsp/phase.h](communities/engine_dsp_phase_h.md) |
| `pjApply()` | src/project.inc:269 | [src/project.inc](communities/src_project_inc.md) |
| `pjBtnLabel(int i, char* lbl, size_t n)` | src/project.inc:684 | [src/project.inc](communities/src_project_inc.md) |
| `pjButton(int i)` | src/project.inc:697 | [src/project.inc](communities/src_project_inc.md) |
| `pjCaptureFrame()` | src/project.inc:417 | [src/project.inc](communities/src_project_inc.md) |
| `pjCheckConfig(const char* p, uint32_t sum, uint32_t size)` | src/project.inc:229 | [src/project.inc](communities/src_project_inc.md) |
| `pjClose()` | src/project.inc:695 | [src/project.inc](communities/src_project_inc.md) |
| `pjDraw()` | src/project.inc:747 | [src/project.inc](communities/src_project_inc.md) |
| `pjEnc(int d)` | src/project.inc:673 | [src/project.inc](communities/src_project_inc.md) |
| `pjFade(int16_t x, uint32_t pos)` | src/project.inc:536 | [src/project.inc](communities/src_project_inc.md) |
| `pjFnKey(uint8_t f)` | src/project.inc:680 | [src/project.inc](communities/src_project_inc.md) |
| `pjFolder(char* out, size_t n)` | src/project.inc:192 | [src/project.inc](communities/src_project_inc.md) |
| `pjGather()` | src/project.inc:137 | [src/project.inc](communities/src_project_inc.md) |
| `pjIsOpen()` | src/project.inc:696 | [src/project.inc](communities/src_project_inc.md) |
| `pjListOpen()` | src/project.inc:672 | [src/project.inc](communities/src_project_inc.md) |
| `pjLoadFile(const char* path)` | src/project.inc:378 | [src/project.inc](communities/src_project_inc.md) |
| `pjLoopBegin()` | src/project.inc:606 | [src/project.inc](communities/src_project_inc.md) |
| `pjLoopLen()` | src/project.inc:594 | [src/project.inc](communities/src_project_inc.md) |
| `pjLoopPos()` | src/project.inc:602 | [src/project.inc](communities/src_project_inc.md) |
| `pjLoopStep()` | src/project.inc:616 | [src/project.inc](communities/src_project_inc.md) |
| `pjNextNum()` | src/project.inc:179 | [src/project.inc](communities/src_project_inc.md) |
| `pjOpen()` | src/project.inc:688 | [src/project.inc](communities/src_project_inc.md) |
| `pjPushB()` | src/project.inc:674 | [src/project.inc](communities/src_project_inc.md) |
| `pjRecFinish()` | src/project.inc:617 | [src/project.inc](communities/src_project_inc.md) |
| `pjRecTask(void*)` | src/project.inc:572 | [src/project.inc](communities/src_project_inc.md) |
| `pjRecToggle()` | src/project.inc:639 | [src/project.inc](communities/src_project_inc.md) |
| `pjSaveConfig()` | src/project.inc:244 | [src/project.inc](communities/src_project_inc.md) |
| `pjStemPath(int bus, char* p, size_t n)` | src/project.inc:479 | [src/project.inc](communities/src_project_inc.md) |
| `pjStemsClose(bool keep)` | src/project.inc:505 | [src/project.inc](communities/src_project_inc.md) |
| `pjStemsPrepare()` | src/project.inc:483 | [src/project.inc](communities/src_project_inc.md) |
| `pjStemsStart()` | src/project.inc:523 | [src/project.inc](communities/src_project_inc.md) |
| `pjTick()` | src/project.inc:723 | [src/project.inc](communities/src_project_inc.md) |
| `pjWriteConfig(const char* p, uint32_t& sum, uint32_t& size)` | src/project.inc:208 | [src/project.inc](communities/src_project_inc.md) |
| `pjWriterStart()` | src/project.inc:579 | [src/project.inc](communities/src_project_inc.md) |
| `pjWriterStep()` | src/project.inc:541 | [src/project.inc](communities/src_project_inc.md) |
| `pjWriteShot()` | src/project.inc:432 | [src/project.inc](communities/src_project_inc.md) |
| `pkmnApply()` | src/main.cpp:1522 | [src/main.cpp § DJ MODE](communities/src_main_cpp_DJ_MODE.md) |
| `Sequencer::play(uint64_t t, uint32_t slot)` | engine/core/sequencer.cpp:211 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::play(uint64_t t, uint32_t slot)` | engine/core/sequencer.cpp:310 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `playBassOff(uint8_t n)` | src/main.cpp:15222 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `playBassOn(uint8_t n, float v)` | src/main.cpp:15218 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `playDrum(uint8_t pi, float v, uint8_t pitch, float dec)` | src/main.cpp:15226 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `playNoteOff(uint8_t n)` | src/main.cpp:15214 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `playNoteOn(uint8_t n, float v)` | src/main.cpp:15210 | [src/main.cpp § NOTE KEY AUDIO HANDLER](communities/src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) |
| `polar_to_rect(uint32_t mag, uint32_t phase, int16_t &re, int16_t &im)` | engine/dsp/cordic.h:56 | [engine/dsp/cordic.h](communities/engine_dsp_cordic_h.md) |
| `pollKeyboard()` | simulator/sim_hwv2.cpp:18 | [simulator/sim_hwv2.cpp](communities/simulator_sim_hwv2_cpp.md) |
| `pollKeyboard()` | simulator/sim_keyboard.cpp:16 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `pollKeyboard()` | src/hwv2/board_hwv2.cpp:242 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `pollKeyboard()` | src/keyboard.cpp:234 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `polyBlep(float t, float dt)` | src/audio_engine.cpp:3025 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `potAcc(int pot, int key)` | src/main.cpp:11222 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `potEnum(int n)` | src/main.cpp:10115 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `potGridPos(uint8_t potIdx, int &col, int &row)` | src/main.cpp:11036 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `potHitTest(int mx, int my, int* idx)` | simulator/sim_window.cpp:585 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `potLive(int i, char* out, size_t n, float* norm)` | src/main.cpp:11240 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `potLiveMs(char* out, size_t n, float ms)` | src/main.cpp:11228 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `potPopupFrameTick()` | src/main.cpp:4180 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `potPopupOnScreen()` | src/main.cpp:11339 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `potPopupReset()` | src/main.cpp:4171 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `potPopupShow(const char* label, const char* valueStr)` | src/main.cpp:4262 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `potRect(int i, SDL_Rect* knob, SDL_Rect* track)` | simulator/sim_window.cpp:415 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `printCtrlLabels(AppMode m)` | src/main.cpp:7375 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `prNow()` | src/audio_engine.cpp:2614 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `prNow()` | src/audio_engine.cpp:2616 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `MiOsc::process(const ProcessCtx &ctx, const Ports &p)` | engine/modules/mi_osc.cpp:174 | [engine/modules/mi_osc.cpp](communities/engine_modules_mi_osc_cpp.md) |
| `Engine::prof_add(const char *name, uint32_t cycles, uint32_t ev0, uint32_t...)` | engine/core/engine.cpp:36 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `prof_ev(uint32_t addr)` | engine/core/engine.cpp:19 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `prof_now()` | engine/core/engine.cpp:10 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `prof_now()` | engine/core/engine.cpp:13 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::prof_take(ProfEntry *out, int max, uint32_t *blocks)` | engine/core/engine.cpp:45 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Processor::progress()` | engine/offline/process.cpp:469 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `ps_malloc(size_t sz)` | simulator/hal/Arduino.h:340 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `psCalloc(size_t n)` | src/hwv2/display_hwv2.cpp:26 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `Engine::pseq_hits(int first, int count, const PadHit *hits, int total, bool...)` | engine/core/engine.cpp:378 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::pseq_route(const int8_t *nodes)` | engine/core/engine.cpp:370 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::pseq_setup(const SeqSetup &s, int node)` | engine/core/engine.cpp:363 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `psramMark(const char *stage)` | src/audio_engine.cpp:2731 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `psramTableMake(void* p)` | src/main.cpp:65 | [src/main.cpp § PSRAM TABLES](communities/src_main_cpp_PSRAM_TABLES.md) |
| `psramTablesInit()` | src/main.cpp:73 | [src/main.cpp § PSRAM TABLES](communities/src_main_cpp_PSRAM_TABLES.md) |
| `psRandomName(char* out, size_t n)` | src/project.inc:151 | [src/project.inc](communities/src_project_inc.md) |
| `psReadName(int num, char* out, size_t n)` | src/project.inc:162 | [src/project.inc](communities/src_project_inc.md) |
| `psWordIdx(const char* const* list, int n, const char* w, size_t l)` | src/project.inc:172 | [src/project.inc](communities/src_project_inc.md) |
| `psWriteName(int num, const char* name)` | src/project.inc:152 | [src/project.inc](communities/src_project_inc.md) |
| `ptrDown(long id, int x, int y)` | simulator/sim_window_hwv2.cpp:231 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `ptrMove(long id, int x, int y)` | simulator/sim_window_hwv2.cpp:248 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `ptrOf(long id, bool make)` | simulator/sim_window_hwv2.cpp:226 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `ptrUp(long id)` | simulator/sim_window_hwv2.cpp:270 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `SampleBank::pump(uint64_t now_us)` | engine/sampler/sample_bank.cpp:674 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `punchAlloc()` | src/audio_engine.cpp:5334 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `punchApplyReq(const PunchReq& q)` | src/audio_engine.cpp:2411 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `punchFxSlot(PunchKind kind)` | src/main.cpp:5198 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `punchKindIsLooper(PunchKind k)` | src/main.cpp:4820 | [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](communities/src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) |
| `punchReadInterp(float pos, int ch)` | src/audio_engine.cpp:2402 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `put(synth_params_t *p, const desc_t *t, float v)` | ritual/core/synth_params.c:97 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `put(SDL_Texture* t, const Box& b, double angle = 0.0)` | simulator/sim_window_hwv2.cpp:140 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `put(uint8_t reg, uint8_t v)` | src/hwv2/codec_es8388.cpp:43 | [src/hwv2/codec_es8388.cpp](communities/src_hwv2_codec_es8388_cpp.md) |
| `put(f,i,n)` | src/hwv2/wifi_xfer.cpp:74 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `put16(uint8_t *p, uint32_t v)` | engine/sampler/smp_format.h:55 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `put32(uint8_t *p, uint32_t v)` | engine/sampler/smp_format.h:56 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `putTinted(SDL_Texture* t, const Box& b, SDL_Color c, float alpha)` | simulator/sim_window_hwv2.cpp:146 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `Processor::pv_frame(FrameReader &r)` | engine/offline/process.cpp:230 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `pyAdvance(uint32_t frac)` | src/modes/polyr.inc:157 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyAlt(uint8_t pat, uint8_t pad, uint8_t s)` | src/modes/polyr.inc:67 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyAltPopup(uint8_t a, const char* what)` | src/modes/polyr.inc:222 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyBankFlip()` | src/modes/polyr.inc:218 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyButton(uint8_t btn, bool pressed)` | src/modes/polyr.inc:313 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyCurPat()` | src/modes/polyr.inc:197 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyDraw(char* buf, size_t bufN)` | src/modes/polyr.inc:482 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyEnsure()` | src/modes/polyr.inc:87 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyEnter(uint8_t prev)` | src/modes/polyr.inc:311 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyEucCount(uint8_t pat, uint8_t pad)` | src/modes/polyr.inc:74 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyEuclid(uint8_t pat, uint8_t pad, int k, int rot)` | src/modes/polyr.inc:76 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyExit(uint8_t next)` | src/modes/polyr.inc:312 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyFill(uint8_t pad, int target)` | src/modes/polyr.inc:238 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyFirstHeld()` | src/modes/polyr.inc:223 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyFmt(int k, char* o, size_t n, float* norm)` | src/modes/polyr.inc:395 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyHasLock(uint8_t pat, uint8_t pad, uint8_t step)` | src/modes/polyr.inc:112 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyHit(uint8_t pad, float vel, float semi = 0.0f, float decMul =...)` | src/modes/polyr.inc:117 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float de...)` | src/modes/polyr.inc:132 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyHitStep(uint8_t pad, uint8_t step)` | src/modes/polyr.inc:144 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyIdx(uint8_t pad, int64_t pos)` | src/modes/polyr.inc:152 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyIsMetal(uint8_t pad)` | src/modes/polyr.inc:65 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/polyr.inc:336 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyLabels()` | src/modes/polyr.inc:302 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyLeds()` | src/modes/polyr.inc:571 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyLen()` | src/modes/polyr.inc:70 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyLenOf(uint8_t pad)` | src/modes/polyr.inc:69 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyLkFmt(int k, const int8_t* l, char* o, size_t n, float* norm)` | src/modes/polyr.inc:406 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyLkVal(int k, const int8_t* l)` | src/modes/polyr.inc:116 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyLoopTick()` | src/modes/polyr.inc:178 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/polyr.inc:323 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyOn(uint8_t pat, uint8_t pad, uint8_t s)` | src/modes/polyr.inc:66 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPadUsed(uint8_t pad)` | src/modes/polyr.inc:567 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPageNext()` | src/modes/polyr.inc:208 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPages()` | src/modes/polyr.inc:71 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPatClear()` | src/modes/polyr.inc:198 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPatStep(int d)` | src/modes/polyr.inc:196 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPick(uint8_t pad)` | src/modes/polyr.inc:217 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPos(uint32_t frac)` | src/modes/polyr.inc:151 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPotLive(int i, char* out, size_t n, float* norm)` | src/modes/polyr.inc:412 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyPots()` | src/modes/polyr.inc:423 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyQueue(uint8_t pat)` | src/modes/polyr.inc:190 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyResetIdx()` | src/modes/polyr.inc:73 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyRyEdit(int k, int m)` | src/modes/polyr.inc:282 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyRyFmt(int k, char* o, size_t n, float* norm)` | src/modes/polyr.inc:273 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pySendPad(uint8_t i)` | src/modes/polyr.inc:72 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pySetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a)` | src/modes/polyr.inc:68 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pySndLabel()` | src/modes/polyr.inc:215 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pySndNext()` | src/modes/polyr.inc:216 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pySndPages()` | src/modes/polyr.inc:214 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyStepMs(uint8_t pad)` | src/modes/polyr.inc:127 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyStepTick()` | src/modes/polyr.inc:168 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `pyTick()` | src/modes/polyr.inc:465 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `q15_from_float(float f)` | engine/dsp/q.h:73 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `q15_pair(q15 v)` | engine/dsp/block.h:14 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `q15_to_f(q15 x)` | engine/dsp/block.h:57 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `q15_to_f(q15 x)` | engine/dsp/block.h:104 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `q15_to_f_c(q15 x)` | engine/dsp/block.h:46 | [engine/dsp/block.h](communities/engine_dsp_block_h.md) |
| `q15_to_float(q15 x)` | engine/dsp/q.h:83 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `q31_from_f(float f)` | engine/dsp/q.h:79 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `q31_from_float(double f)` | engine/dsp/q.h:74 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `q31_to_double(q31 x)` | engine/dsp/q.h:84 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `qFxLoadMax()` | src/main.cpp:3162 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `qRackFmMax()` | src/main.cpp:3163 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `qRackStrMax()` | src/main.cpp:3164 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `qSampleRate()` | src/main.cpp:3165 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `rack_add_loose(rack_t *r, int row, module_type_t type)` | ritual/core/rack.c:975 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_add_m(rack_t *r, module_type_t type)` | ritual/core/rack.c:679 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_audio_can(const rack_t *r, int from, int to, char *why, int n)` | ritual/core/rack.c:945 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_audio_connect(rack_t *r, int from, int to)` | ritual/core/rack.c:985 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_audio_ins(const rack_t *r, int slot)` | ritual/core/rack.c:885 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_audio_next(const rack_t *r, int slot)` | ritual/core/rack.c:557 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_audio_outs(const rack_t *r, int slot)` | ritual/core/rack.c:893 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_audio_prev(const rack_t *r, int slot)` | ritual/core/rack.c:552 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_audio_reaches(const rack_t *r, int from, int to)` | ritual/core/rack.c:907 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_cable_adjust(rack_t *r, int k, int dir)` | ritual/core/rack.c:1059 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_cable_cycle_param(rack_t *r, int k, int dir)` | ritual/core/rack.c:1023 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_cable_format(const rack_t *r, int k, char *out, int n)` | ritual/core/rack.c:1064 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_cable_remove(rack_t *r, int k)` | ritual/core/rack.c:1017 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_can_insert(const rack_t *r, int pos, int row, module_type_t t)` | ritual/core/rack.c:641 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_can_para(const rack_t *r, int slot)` | ritual/core/rack.c:614 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_can_target(module_type_t t)` | ritual/core/rack.c:414 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_chain_level(const rack_t *r, int slot)` | ritual/core/rack.c:867 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_chain_to(const rack_t *r, int slot)` | ritual/core/rack.c:880 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_clear(rack_t *r)` | ritual/core/rack.c:420 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_cycle_param(rack_t *r, int slot, int dir)` | ritual/core/rack.c:761 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_cycle_target(rack_t *r, int slot, int dir)` | ritual/core/rack.c:713 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_delay_sync_units(int idx)` | ritual/core/rack.c:132 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_delete(rack_t *r, int pos)` | ritual/core/rack.c:520 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_depth_adjust(rack_t *r, int slot, int dir)` | ritual/core/rack.c:1071 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_depth_format(const rack_t *r, int slot, char *out, int n)` | ritual/core/rack.c:1076 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_depth_index(module_type_t t)` | ritual/core/rack.c:828 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_depth_norm(const rack_t *r, int slot)` | ritual/core/rack.c:1081 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_depth_unit(module_type_t t, int param)` | ritual/core/rack.c:804 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_describe(const rack_t *r, int slot, char *buf, int n)` | ritual/core/rack.c:774 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_find(const rack_t *r, int id)` | ritual/core/rack.c:534 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_fx_load_pct(const rack_t *fx)` | ritual/core/rack.c:439 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_fx_node(const rack_slot_t &s, NodeDesc *n)` | ritual/platform/engine/rack_graph.cpp:308 | [ritual/platform/engine/rack_graph.cpp](communities/ritual_platform_engine_rack_graph_cpp.md) |
| `rack_fx_node_mono(const rack_slot_t &s, NodeDesc *n)` | ritual/platform/engine/rack_graph.cpp:316 | [ritual/platform/engine/rack_graph.cpp](communities/ritual_platform_engine_rack_graph_cpp.md) |
| `rack_fx_param_count(module_type_t t)` | ritual/core/rack.c:454 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_has_signal(const rack_t *r, int slot)` | ritual/core/rack.c:700 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_init(rack_t *r)` | ritual/core/rack.c:464 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_init_fx(rack_t *r)` | ritual/core/rack.c:426 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_init_sampler(rack_t *r, int file, int loop)` | ritual/core/rack.c:492 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_init_startup(rack_t *r)` | ritual/core/rack.c:478 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_insert(rack_t *r, int pos, module_type_t type)` | ritual/core/rack.c:673 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_insert_row(rack_t *r, int pos, int row, module_type_t type)` | ritual/core/rack.c:675 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_instance(const rack_t *r, int slot)` | src/audio_engine.h:310 | [src/audio_engine.h](communities/src_audio_engine_h.md) |
| `rack_is_audio(module_type_t t)` | ritual/core/rack.c:412 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_is_fx(module_type_t t)` | ritual/core/rack.c:565 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_is_mode_module(int t)` | ritual/core/rack.h:140 | [ritual/core/rack.h](communities/ritual_core_rack_h.md) |
| `rack_is_modulator(module_type_t t)` | ritual/core/rack.c:413 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_is_processor(module_type_t t)` | ritual/core/rack.c:568 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mix_param(module_type_t t)` | ritual/core/rack.c:795 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mod_can(const rack_t *r, int from, int to, char *why, int n)` | ritual/core/rack.c:991 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mod_connect(rack_t *r, int from, int to, int param)` | ritual/core/rack.c:1008 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mod_targets(const rack_t *r, int slot)` | ritual/core/rack.c:899 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_adjust(rack_slot_t *s, int i, int dir)` | ritual/core/rack.c:1179 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_count(module_type_t t)` | ritual/core/rack.c:1171 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_format(const rack_slot_t *s, int i, char *out, int n)` | ritual/core/rack.c:1220 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_is_continuous(module_type_t t, int i)` | ritual/core/rack.c:1186 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_label(module_type_t t, int i)` | ritual/core/rack.c:1172 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_norm(const rack_slot_t *s, int i)` | ritual/core/rack.c:1188 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_reset(rack_slot_t *s, int i)` | ritual/core/rack.c:1196 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_mparam_set_norm(rack_slot_t *s, int i, float n)` | ritual/core/rack.c:1211 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms(rack_t *r, int slot)` | ritual/core/rack.c:1108 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_adjust_step(ms_lane_t *l, int step, int dir)` | ritual/core/rack.c:1158 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_const(const rack_t *r, int slot)` | ritual/core/rack.c:1109 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_cycle_target(rack_t *r, int slot, int lane, int dir)` | ritual/core/rack.c:1126 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_depth_adjust(const rack_t *r, int slot, ms_lane_t *l, int dir)` | ritual/core/rack.c:1093 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_depth_format(const rack_t *r, ms_lane_t *l, char *out, int n)` | ritual/core/rack.c:1100 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_target_name(const rack_t *r, const ms_lane_t *l, char *buf, int n)` | ritual/core/rack.c:1150 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_target_ok(module_type_t t, int param)` | ritual/core/rack.c:1112 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_ms_toggle_step(ms_lane_t *l, int step)` | ritual/core/rack.c:1167 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_param_count(module_type_t t)` | ritual/core/rack.c:415 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_param_long(module_type_t t, int p)` | ritual/core/rack.c:418 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_param_name(module_type_t t, int p)` | ritual/core/rack.c:417 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_route_name(int route)` | ritual/core/rack.c:432 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_set_chain_level(rack_t *r, int slot, float v)` | ritual/core/rack.c:872 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_set_para(rack_t *r, int slot, bool on)` | ritual/core/rack.c:632 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_set_row(rack_t *r, int slot, int row)` | ritual/core/rack.c:681 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_set_target(rack_t *r, int slot, int target, int param)` | ritual/core/rack.c:727 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_shared_start(const rack_t *r, int row)` | ritual/core/rack.c:578 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_slot_is_audio(const rack_t *r, int slot)` | ritual/core/rack.c:544 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_slot_is_mod(const rack_t *r, int slot)` | ritual/core/rack.c:539 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_slot_is_shared(const rack_t *r, int slot)` | ritual/core/rack.c:601 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_slot_mparam_label(const rack_slot_t *s, int i)` | ritual/core/rack.c:1174 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_slot_name(const rack_t *r, int slot, char *buf, int n)` | ritual/core/rack.c:770 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_slot_reset(rack_t *r, int slot)` | ritual/core/rack.c:1204 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_takes_audio(module_type_t t)` | ritual/core/rack.c:569 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_target_remove(rack_t *r, int slot)` | ritual/core/rack.c:1035 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_type_code(module_type_t t)` | ritual/core/rack.c:410 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_type_name(module_type_t t)` | ritual/core/rack.c:411 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_type_shared_only(module_type_t t)` | ritual/core/rack.c:566 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_type_voice_only(module_type_t t)` | ritual/core/rack.c:567 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_unlink(rack_t *r, int slot)` | ritual/core/rack.c:737 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_wave_class(int wav)` | ritual/core/rack.c:54 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_wave_id(int wav)` | ritual/core/rack.c:52 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rack_wave_pos(int id)` | ritual/core/rack.c:53 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `rackBtnHold(int, bool)` | src/main.cpp:7026 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackCapVoices(rack_t *r)` | src/main.cpp:6828 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackCellName(const rack_t *r, int sl, char *out, size_t n)` | src/main.cpp:6294 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackClampCursor(const rack_t *r)` | src/main.cpp:3564 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackCursorTo(const rack_t *r, int sl)` | src/main.cpp:6900 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackDollars(int cost)` | src/main.cpp:6525 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackDrawLinks(const rack_t *r, int sel, int y)` | src/main.cpp:6415 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackDrawMenu(const rack_t *r, int y)` | src/main.cpp:6533 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackDrawModulePic(const rack_t *r, int sel, gui_rect_t box)` | src/main.cpp:6324 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackDrawScreen()` | src/main.cpp:6595 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackDrawSynth(const rack_t *r, gui_rect_t box)` | src/main.cpp:6455 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackDxSync(rack_slot_t *s)` | src/main.cpp:6813 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackEnc(int eb)` | src/main.cpp:7028 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackEnumCount(const rack_slot_t *s, int i)` | src/main.cpp:3675 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackF1Sync()` | src/audio_engine.cpp:3797 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `rackF1Sync(rack_slot_t *s)` | src/main.cpp:6819 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackF4()` | src/main.cpp:7089 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackFamAt(int pos)` | src/main.cpp:3574 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackFamCol(module_type_t t)` | src/main.cpp:6288 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackFamPos(int fam)` | src/main.cpp:3581 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackFocusKind()` | src/main.cpp:7081 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackInit()` | src/audio_engine.cpp:3728 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `rackInputPoll()` | src/modes/micro.inc:90 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `rackInsertPicked()` | src/main.cpp:6859 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackK4Target(const rack_t *r, int sl)` | src/main.cpp:3594 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackKnobCell(int p, int y, const char *lab, const char *val, float nor...)` | src/main.cpp:6571 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackLfoAt(int shape, float ph)` | src/main.cpp:6298 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackLinkEnd(rack_t *r)` | src/main.cpp:6925 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackLinkFind(const rack_t *r, int src, int tsl, int param)` | src/main.cpp:3706 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackLinkFormat(const rack_t *r, int src, int lk, char *out, int n)` | src/main.cpp:3714 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackLinkPots(rack_t *r, int tsl)` | src/main.cpp:6941 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackLinkRemove(rack_t *r, int src, int lk)` | src/main.cpp:6936 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackLinkStart(rack_t *r, int sl)` | src/main.cpp:6908 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackLinkTargets(const rack_t *r, int tsl, uint8_t *out)` | src/main.cpp:3699 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackLoad()` | src/audio_engine.cpp:3664 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `rackLoadPreset(int i)` | src/main.cpp:6778 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackMenuFams(const rack_t *)` | src/main.cpp:3572 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackMenuItems(const rack_t *, int fam)` | src/main.cpp:3588 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackModeBtn(int i, char *lbl, size_t n, bool act)` | src/main.cpp:6987 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackModeOf(int t)` | src/main.cpp:7072 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackModular(const rack_t *r)` | src/main.cpp:3453 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackMpFormat(const rack_slot_t *s, int i, char *out, int n)` | src/main.cpp:6314 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackMpLabel(const rack_slot_t *s, int i)` | src/main.cpp:6309 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackMpOrder(module_type_t t, uint8_t *ord)` | src/main.cpp:3630 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackNormalizeParaEnv(rack_t *r)` | src/main.cpp:6769 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackOpenMenu(const rack_t *r, bool presets)` | src/main.cpp:6980 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackPageCount(const rack_t *r)` | src/main.cpp:3733 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackPageParam(const rack_t *r, int sl, int p)` | src/main.cpp:3669 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackPageStep(int d)` | src/main.cpp:7048 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackParamList(const rack_t *r, int sl, uint8_t *out)` | src/main.cpp:3640 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackParamModulated(const rack_t *r, int sl, int i)` | src/main.cpp:6583 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackParamNorm(const rack_slot_t *s, int i)` | src/main.cpp:3682 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackPotLive(int i, char *out, size_t n, float *norm)` | src/main.cpp:7122 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackPotsPickup()` | src/main.cpp:6775 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackPresetAcid(rack_t *r)` | src/main.cpp:2772 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetAdd(rack_t *r, int row, module_type_t t)` | src/main.cpp:2753 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetAddOrgan(rack_t *r)` | src/main.cpp:2883 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetAim(rack_t *r, int mod, int tgt, int param, float depth)` | src/main.cpp:2765 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetAmbient(rack_t *r)` | src/main.cpp:2909 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetBranches(rack_t *r)` | src/main.cpp:2807 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetCrush(rack_t *r)` | src/main.cpp:2855 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetDust(rack_t *r)` | src/main.cpp:2891 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetFilter(rack_t *r, int row, int type, float cut, float res, float...)` | src/main.cpp:2757 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetFlangePad(rack_t *r)` | src/main.cpp:2941 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetFm2Lead(rack_t *r)` | src/main.cpp:2867 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetFmBell(rack_t *r)` | src/main.cpp:2798 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetFoldBass(rack_t *r)` | src/main.cpp:2875 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetModal(rack_t *r)` | src/main.cpp:2829 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetOsc(rack_t *r, int row, int wave, int coarse = 0, int fine = 0)` | src/main.cpp:2747 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetPad(rack_t *r)` | src/main.cpp:2817 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetPluck(rack_t *r)` | src/main.cpp:2791 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetPunchBass(rack_t *r)` | src/main.cpp:2958 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetRing(rack_t *r)` | src/main.cpp:2837 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetSource(module_type_t t)` | src/main.cpp:6838 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackPresetSpectral(rack_t *r)` | src/main.cpp:2967 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetSquelch(rack_t *r)` | src/main.cpp:2931 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetStrings(rack_t *r)` | src/main.cpp:2902 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetSupersaw(rack_t *r)` | src/main.cpp:2781 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetTremKeys(rack_t *r)` | src/main.cpp:2950 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetVowel(rack_t *r)` | src/main.cpp:2846 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPresetWavetable(rack_t *r)` | src/main.cpp:2921 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `rackPriceCol(int d)` | src/main.cpp:6531 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackPushB()` | src/main.cpp:7041 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackRowExcited(const rack_t *r, int row)` | src/main.cpp:6506 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackRowSlots(const rack_t *r, int row, int *out)` | src/main.cpp:3554 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSameStructure(const GraphDesc &a, const GraphDesc &b)` | src/audio_engine.cpp:3636 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `rackSelSlot(const rack_t *r)` | src/main.cpp:3559 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSendConv(const RackGraph &r, int k)` | src/audio_engine.cpp:3647 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `rackSendVoiceMode()` | src/audio_engine.cpp:3656 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `rackSetType(uint8_t type)` | src/main.cpp:6797 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackSlotCost(const rack_t *r, int i)` | src/main.cpp:6474 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackSourceBefore(const rack_t *r, int sl)` | src/main.cpp:3603 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthDelete(rack_t *r)` | src/main.cpp:6853 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackSynthFormat(const rack_t *r, RackSynItem it, char *out, size_t n)` | src/main.cpp:3472 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthItem(const rack_t *r, int page, int p)` | src/main.cpp:3460 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthLabel(RackSynItem it)` | src/main.cpp:3464 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthName(const rack_t *r)` | src/main.cpp:3551 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthNorm(rack_t *r, RackSynItem it)` | src/main.cpp:3506 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthPages(const rack_t *r)` | src/main.cpp:3456 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthPot(rack_t *r, RackSynItem it, int p, float d)` | src/main.cpp:3515 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackSynthSel(const rack_t *r)` | src/main.cpp:3455 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackTargets(const rack_t *r, int self, uint8_t *ids, uint8_t *params,...)` | src/main.cpp:3747 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackTgtCur(const rack_t *r, int sl, const uint8_t *ids, const uint8_...)` | src/main.cpp:3768 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackTgtFormat(const rack_t *r, int sl, char *out, size_t no, float *norm)` | src/main.cpp:3774 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackTgtList(const rack_t *r, int sl, uint8_t *ids, uint8_t *prm, int max)` | src/main.cpp:3757 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackTgtStep(rack_t *r, int sl, int d)` | src/main.cpp:3786 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackTotalCost(const rack_t *r)` | src/main.cpp:6516 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackTypeCost(const rack_t *r, module_type_t t, int row)` | src/main.cpp:6495 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackUnlinkLast(rack_t *r)` | src/main.cpp:6969 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rackUpdateInPlace()` | src/audio_engine.cpp:3706 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `rackVpPos(int k, int key, float cur, float d)` | src/main.cpp:3492 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `rackVpSteps(int k, int key, float d, float per)` | src/main.cpp:3498 | [src/main.cpp § THEMES](communities/src_main_cpp_THEMES.md) |
| `radians(float d)` | simulator/hal/Arduino.h:333 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `random(long lo, long hi)` | simulator/hal/Arduino.h:335 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `random(long hi)` | simulator/hal/Arduino.h:336 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `rateOk(bool &ok, bool part, const char *name)` | src/audio_engine.cpp:8882 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `rateRestart(Engine &e, int nv)` | src/audio_engine.cpp:8881 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `readPots()` | src/main.cpp:10992 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `readTcaGpios()` | simulator/sim_hwv2.cpp:20 | [simulator/sim_hwv2.cpp](communities/simulator_sim_hwv2_cpp.md) |
| `readTcaGpios()` | simulator/sim_keyboard.cpp:19 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `readTcaGpios()` | src/hwv2/board_hwv2.cpp:252 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `readTcaGpios()` | src/keyboard.cpp:186 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `recAlloc()` | src/audio_engine.cpp:4695 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `recGain()` | src/audio_engine.cpp:4742 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `StepSeq::record_pass(int skip, bool stop)` | engine/core/sequencer.cpp:32 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `recOutput(const int16_t *stereo, int frames, uint32_t h, int fit)` | src/audio_engine.cpp:4817 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `recoverI2CBus()` | src/keyboard.cpp:97 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `recoverKeyboard()` | simulator/sim_hwv2.cpp:19 | [simulator/sim_hwv2.cpp](communities/simulator_sim_hwv2_cpp.md) |
| `recoverKeyboard()` | simulator/sim_keyboard.cpp:17 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `recoverKeyboard()` | src/hwv2/board_hwv2.cpp:251 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `recoverKeyboard()` | src/keyboard.cpp:203 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `reducePeaks(const uint8_t* in, uint32_t n, uint8_t* out, int bins)` | src/smp_import.cpp:62 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `register_builtin_modules(Registry &reg)` | engine/modules/builtin.cpp:178 | [engine/modules/builtin.cpp](communities/engine_modules_builtin_cpp.md) |
| `register_dx7_module(Registry &r)` | engine/modules/dx7_voice.cpp:185 | [engine/modules/dx7_voice.cpp](communities/engine_modules_dx7_voice_cpp.md) |
| `register_fx2_modules(Registry &r)` | engine/modules/fx2_modules.cpp:1232 | [engine/modules/fx2_modules.cpp](communities/engine_modules_fx2_modules_cpp.md) |
| `register_fx_modules(Registry &r)` | engine/modules/fx_modules.cpp:857 | [engine/modules/fx_modules.cpp](communities/engine_modules_fx_modules_cpp.md) |
| `register_mi_osc(Registry &r)` | engine/modules/mi_osc.cpp:238 | [engine/modules/mi_osc.cpp](communities/engine_modules_mi_osc_cpp.md) |
| `register_motion_module(Registry &r)` | engine/modules/motion_seq.cpp:74 | [engine/modules/motion_seq.cpp](communities/engine_modules_motion_seq_cpp.md) |
| `register_osc_engines(Registry &r)` | engine/modules/osc_engines.cpp:1029 | [engine/modules/osc_engines.cpp](communities/engine_modules_osc_engines_cpp.md) |
| `register_para_modules(Registry &reg)` | engine/modules/para_modules.cpp:70 | [engine/modules/para_modules.cpp](communities/engine_modules_para_modules_cpp.md) |
| `register_strings_modules(Registry &reg)` | engine/modules/strings_modules.cpp:266 | [engine/modules/strings_modules.cpp](communities/engine_modules_strings_modules_cpp.md) |
| `register_synth_modules(Registry &r)` | engine/modules/synth_modules.cpp:979 | [engine/modules/synth_modules.cpp](communities/engine_modules_synth_modules_cpp.md) |
| `registerGrvDrive(Registry &r)` | src/grv_drive.h:142 | [src/grv_drive.h](communities/src_grv_drive_h.md) |
| `registerGrvExciter(Registry &r)` | src/grv_exciter.h:56 | [src/grv_exciter.h](communities/src_grv_exciter_h.md) |
| `registerGrvExtIn(Registry &r)` | src/grv_ext_in.h:35 | [src/grv_ext_in.h](communities/src_grv_ext_in_h.md) |
| `registerGrvInput(Registry &r)` | src/grv_input_in.h:53 | [src/grv_input_in.h](communities/src_grv_input_in_h.md) |
| `registerGrvMasterFx(Registry &r)` | src/grv_master_fx.h:207 | [src/grv_master_fx.h](communities/src_grv_master_fx_h.md) |
| `registerGrvModeIn(Registry &r)` | src/grv_mode_in.h:44 | [src/grv_mode_in.h](communities/src_grv_mode_in_h.md) |
| `registerGrvModules(Registry &r)` | src/grv_pitch_shift.h:82 | [src/grv_pitch_shift.h](communities/src_grv_pitch_shift_h.md) |
| `releaseAll()` | simulator/sim_window_hwv2.cpp:287 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `releaseAllKeys()` | src/keyboard.cpp:84 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `SampleBank::remove_stream(Stream *s)` | engine/sampler/sample_bank.cpp:289 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `Engine::render(q15 *l, q15 *r)` | engine/core/engine.cpp:602 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `render(bool present = true)` | simulator/sim_window_hwv2.cpp:308 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `renderImportBtn()` | simulator/sim_window.cpp:556 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `renderJoyBtn()` | simulator/sim_window.cpp:518 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `renderJoystick()` | simulator/sim_window.cpp:486 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `renderKeyboard()` | simulator/sim_window.cpp:358 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `renderOled()` | simulator/sim_window.cpp:282 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `renderOthers(bool serum)` | src/audio_engine.cpp:4889 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `renderPanels()` | simulator/sim_window.cpp:1063 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `renderPots()` | simulator/sim_window.cpp:434 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `renderSerum()` | src/audio_engine.cpp:4879 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `reply(const char* fmt, ...)` | src/hw_test.cpp:186 | [src/hw_test.cpp](communities/src_hw_test_cpp.md) |
| `reportPost(int i, const char *fmt, ...)` | src/audio_engine.cpp:2652 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `StepSeq::reset()` | engine/core/sequencer.cpp:19 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `ChordBank::Reset()` | engine/mi/plaits/dsp/chords/chord_bank.cpp:92 | [engine/mi/plaits/dsp/chords/chord_bank.cpp](communities/engine_mi_plaits_dsp_chords_chord_bank_cpp.md) |
| `BassDrumEngine::Reset()` | engine/mi/plaits/dsp/engine/bass_drum_engine.cpp:44 | [engine/mi/plaits/dsp/engine/bass_drum_engine.cpp](communities/engine_mi_plaits_dsp_engine_bass_drum_engine_cpp.md) |
| `GrainEngine::Reset()` | engine/mi/plaits/dsp/engine/grain_engine.cpp:47 | [engine/mi/plaits/dsp/engine/grain_engine.cpp](communities/engine_mi_plaits_dsp_engine_grain_engine_cpp.md) |
| `HiHatEngine::Reset()` | engine/mi/plaits/dsp/engine/hi_hat_engine.cpp:42 | [engine/mi/plaits/dsp/engine/hi_hat_engine.cpp](communities/engine_mi_plaits_dsp_engine_hi_hat_engine_cpp.md) |
| `NoiseEngine::Reset()` | engine/mi/plaits/dsp/engine/noise_engine.cpp:53 | [engine/mi/plaits/dsp/engine/noise_engine.cpp](communities/engine_mi_plaits_dsp_engine_noise_engine_cpp.md) |
| `SnareDrumEngine::Reset()` | engine/mi/plaits/dsp/engine/snare_drum_engine.cpp:43 | [engine/mi/plaits/dsp/engine/snare_drum_engine.cpp](communities/engine_mi_plaits_dsp_engine_snare_drum_engine_cpp.md) |
| `VirtualAnalogEngine::Reset()` | engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp:53 | [engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp](communities/engine_mi_plaits_dsp_engine_virtual_analog_engine_cpp.md) |
| `ChiptuneEngine::Reset()` | engine/mi/plaits/dsp/engine2/chiptune_engine.cpp:55 | [engine/mi/plaits/dsp/engine2/chiptune_engine.cpp](communities/engine_mi_plaits_dsp_engine2_chiptune_engine_cpp.md) |
| `PhaseDistortionEngine::Reset()` | engine/mi/plaits/dsp/engine2/phase_distortion_engine.cpp:50 | [engine/mi/plaits/dsp/engine2/phase_distortion_engine.cpp](communities/engine_mi_plaits_dsp_engine2_phase_distortion_engine_cpp.md) |
| `VirtualAnalogVCFEngine::Reset()` | engine/mi/plaits/dsp/engine2/virtual_analog_vcf_engine.cpp:56 | [engine/mi/plaits/dsp/engine2/virtual_analog_vcf_engine.cpp](communities/engine_mi_plaits_dsp_engine2_virtual_analog_vcf_engine_cpp.md) |
| `WaveTerrainEngine::Reset()` | engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp:49 | [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](communities/engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) |
| `CaptureTap::reset()` | engine/sampler/capture.cpp:42 | [engine/sampler/capture.cpp](communities/engine_sampler_capture_cpp.md) |
| `resetFxLfo(uint8_t opt)` | src/main.cpp:5014 | [src/main.cpp § MODULATION-SLOT ENGINE](communities/src_main_cpp_MODULATION_SLOT_ENGINE.md) |
| `rfDrum(int kind)` | src/modes/rack_modes.inc:13 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfDrumName(int kind)` | src/modes/rack_modes.inc:34 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfExit()` | src/modes/rack_modes.inc:90 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfFmt(int kind, int pg, int k, char* o, size_t n, float* norm)` | src/modes/rack_modes.inc:44 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfft_cs(const float *t, int j, float &c, float &s)` | engine/offline/rfft.h:21 | [engine/offline/rfft.h](communities/engine_offline_rfft_h.md) |
| `rfft_forward(float *x, const float *t)` | engine/offline/rfft.cpp:46 | [engine/offline/rfft.cpp](communities/engine_offline_rfft_cpp.md) |
| `rfft_inverse(float *x, const float *t)` | engine/offline/rfft.cpp:65 | [engine/offline/rfft.cpp](communities/engine_offline_rfft_cpp.md) |
| `rfft_table(float *table)` | engine/offline/rfft.cpp:39 | [engine/offline/rfft.cpp](communities/engine_offline_rfft_cpp.md) |
| `rfKey(int kind, uint8_t row, uint8_t col, bool pressed)` | src/modes/rack_modes.inc:59 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfLabel(int kind, int pg, int k)` | src/modes/rack_modes.inc:39 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfLed(int kind, uint8_t row, uint8_t col)` | src/modes/rack_modes.inc:94 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfPageName(int kind, int pg)` | src/modes/rack_modes.inc:29 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfPages(int kind)` | src/modes/rack_modes.inc:24 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfPot(int kind, int pg, int k, float dl)` | src/modes/rack_modes.inc:51 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfRecOn(int kind)` | src/modes/rack_modes.inc:88 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rfRecToggle(int kind)` | src/modes/rack_modes.inc:83 | [src/modes/rack_modes.inc](communities/src_modes_rack_modes_inc.md) |
| `rkAllOff()` | src/modes/rack_seq.inc:45 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkChordRec(uint8_t row, uint8_t col, int n)` | src/scale_menu.inc:310 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `rkChordRelease(uint8_t row, uint8_t col)` | src/scale_menu.inc:327 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `rkCurPat()` | src/modes/rack_seq.inc:42 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkEnsure()` | src/modes/rack_seq.inc:34 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkFreeSlot(RkStep& st, uint8_t note)` | src/modes/rack_seq.inc:113 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkHeader(char* o, size_t n)` | src/modes/rack_seq.inc:175 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkLen()` | src/modes/rack_seq.inc:43 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkLenChange(bool twice)` | src/modes/rack_seq.inc:100 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkModeNotes()` | src/main.cpp:7105 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rkNoteOff(uint8_t note)` | src/main.cpp:7116 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rkNoteOn(uint8_t note, float vel)` | src/main.cpp:7111 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rkPatClear()` | src/modes/rack_seq.inc:49 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkPatStep(int d)` | src/modes/rack_seq.inc:84 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkPos()` | src/modes/rack_seq.inc:44 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkRateIdx()` | src/main.cpp:6472 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `rkRecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel)` | src/modes/rack_seq.inc:119 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkRecordRelease(uint8_t row, uint8_t col)` | src/modes/rack_seq.inc:149 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkRecToggle()` | src/modes/rack_seq.inc:93 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkSeqPoll()` | src/modes/rack_seq.inc:77 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkStepJoy(float jx)` | src/modes/rack_seq.inc:163 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkStepKeysHeld()` | src/modes/rack_seq.inc:162 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rkStepPlay()` | src/modes/rack_seq.inc:58 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `rm(p)` | src/hwv2/wifi_xfer.cpp:70 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `rowForDb(float db)` | simulator/sim_eq.cpp:160 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `rowForFreq(float hz)` | simulator/sim_spectrogram.cpp:132 | [simulator/sim_spectrogram.cpp](communities/simulator_sim_spectrogram_cpp.md) |
| `rows_ok(const rack_t *r)` | ritual/core/rack.c:621 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `Processor::rs_fill(FrameReader &r, q15 *dst, uint32_t n)` | engine/offline/process.cpp:349 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `Engine::run(const Plan *pl, int first, int count, int voice, ProcessC...)` | engine/core/engine.cpp:480 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `StepSeq::run(const Transport &tr, int frames)` | engine/core/sequencer.cpp:111 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `run(char* line)` | src/hw_test.cpp:592 | [src/hw_test.cpp](communities/src_hw_test_cpp.md) |
| `sample(int c)` | src/cpu_probe.cpp:17 | [src/cpu_probe.cpp](communities/src_cpu_probe_cpp.md) |
| `SampleBank::sample_idle(int id)` | engine/sampler/sample_bank.cpp:153 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `sampleLoadText(SampleLoadState st, float sec, uint8_t err, const char* w...)` | src/main.cpp:4446 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `sampleSqlStartHead()` | src/main.cpp:1971 | [src/main.cpp § GRANULAR2 STATE](communities/src_main_cpp_GRANULAR2_STATE.md) |
| `sampleWinEdit(float& st, float& en, float lenSec, float jx)` | src/main.cpp:4343 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `sampleWinPosPerTurn(float w, float lenSec, float d)` | src/main.cpp:4335 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `sampleWinView(float st, float en, float lenSec, float& v0, float& v1)` | src/main.cpp:4392 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `sat16(int32_t x)` | engine/dsp/q.h:23 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `sat32(int64_t x)` | engine/dsp/q.h:24 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `sat_q28(int64_t v)` | engine/dsp/svf.h:70 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `says(char *why, int n, const char *fmt, const char *name)` | ritual/core/rack.c:862 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `scaleApplySettings()` | src/scale_menu.inc:44 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `scaleInterval(Scale s, int deg)` | src/NoteMap.cpp:38 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `scaleLongName(Scale s)` | src/NoteMap.cpp:12 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `scaleName(Scale s)` | src/NoteMap.cpp:16 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `scaleNoteMode(AppMode m)` | src/scale_menu.inc:27 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `scaleSizeOf(Scale s)` | src/NoteMap.cpp:37 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `SampleBank::scan(int id)` | engine/sampler/sample_bank.cpp:579 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `SampleBank::scan_feed(const q15 *data, uint32_t frames)` | engine/sampler/sample_bank.cpp:597 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `SampleBank::scan_finish()` | engine/sampler/sample_bank.cpp:621 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `scanAnalog()` | src/hwv2/board_hwv2.cpp:118 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `scannerRead(uint8_t* f)` | src/hwv2/board_hwv2.cpp:56 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `scanScanner()` | src/hwv2/board_hwv2.cpp:63 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `scanSensors()` | src/hwv2/board_hwv2.cpp:149 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `scanSources()` | src/audio_engine.cpp:6563 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `scanTask(void*)` | src/hwv2/board_hwv2.cpp:172 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `scratchGraph()` | src/audio_engine.cpp:914 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `sdAbsPath(const char* sdPath)` | simulator/hal/SD.h:95 | [simulator/hal/SD.h](communities/simulator_hal_SD_h.md) |
| `sdBrowserDraw(int y0, int rows, const char* hint, const char* upLabel =...)` | src/main.cpp:7819 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `sdCardBack()` | src/project.inc:1187 | [src/project.inc](communities/src_project_inc.md) |
| `sdCardLost()` | src/project.inc:1174 | [src/project.inc](communities/src_project_inc.md) |
| `SDL_FRectEmpty(const SDL_FRect *r)` | simulator/sdl2_local/usr/include/SDL2/SDL_rect.h:242 | [simulator/sdl2_local/usr/include/SDL2/SDL_rect.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_rect_h.md) |
| `SDL_FRectEquals(const SDL_FRect *a, const SDL_FRect *b)` | simulator/sdl2_local/usr/include/SDL2/SDL_rect.h:267 | [simulator/sdl2_local/usr/include/SDL2/SDL_rect.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_rect_h.md) |
| `SDL_FRectEqualsEpsilon(const SDL_FRect *a, const SDL_FRect *b, const float epsilon)` | simulator/sdl2_local/usr/include/SDL2/SDL_rect.h:252 | [simulator/sdl2_local/usr/include/SDL2/SDL_rect.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_rect_h.md) |
| `SDL_HasExactlyOneBitSet32(Uint32 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_bits.h:110 | [simulator/sdl2_local/usr/include/SDL2/SDL_bits.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_bits_h.md) |
| `SDL_memcpy4(SDL_OUT_BYTECAP(dwords*4) void *dst, SDL_IN_BYTECAP(dword...)` | simulator/sdl2_local/usr/include/SDL2/SDL_stdinc.h:772 | [simulator/sdl2_local/usr/include/SDL2/SDL_stdinc.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_stdinc_h.md) |
| `SDL_memset4(void *dst, Uint32 val, size_t dwords)` | simulator/sdl2_local/usr/include/SDL2/SDL_stdinc.h:531 | [simulator/sdl2_local/usr/include/SDL2/SDL_stdinc.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_stdinc_h.md) |
| `SDL_MostSignificantBitIndex32(Uint32 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_bits.h:60 | [simulator/sdl2_local/usr/include/SDL2/SDL_bits.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_bits_h.md) |
| `SDL_PointInFRect(const SDL_FPoint *p, const SDL_FRect *r)` | simulator/sdl2_local/usr/include/SDL2/SDL_rect.h:233 | [simulator/sdl2_local/usr/include/SDL2/SDL_rect.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_rect_h.md) |
| `SDL_PointInRect(const SDL_Point *p, const SDL_Rect *r)` | simulator/sdl2_local/usr/include/SDL2/SDL_rect.h:110 | [simulator/sdl2_local/usr/include/SDL2/SDL_rect.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_rect_h.md) |
| `SDL_RectEmpty(const SDL_Rect *r)` | simulator/sdl2_local/usr/include/SDL2/SDL_rect.h:119 | [simulator/sdl2_local/usr/include/SDL2/SDL_rect.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_rect_h.md) |
| `SDL_RectEquals(const SDL_Rect *a, const SDL_Rect *b)` | simulator/sdl2_local/usr/include/SDL2/SDL_rect.h:127 | [simulator/sdl2_local/usr/include/SDL2/SDL_rect.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_rect_h.md) |
| `SDL_Swap16(Uint16 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:148 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap16(Uint16 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:155 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap16(Uint16 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:162 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap16(Uint16 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:171 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap16(Uint16 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:184 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap32(Uint32 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:197 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap32(Uint32 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:204 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap32(Uint32 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:211 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap32(Uint32 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:222 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap32(Uint32 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:235 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap64(Uint64 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:249 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap64(Uint64 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:265 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_Swap64(Uint64 x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:280 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `SDL_SwapFloat(float x)` | simulator/sdl2_local/usr/include/SDL2/SDL_endian.h:297 | [simulator/sdl2_local/usr/include/SDL2/SDL_endian.h](communities/simulator_sdl2_local_usr_include_SDL2_SDL_endian_h.md) |
| `sdListDir(const String &path, bool(*filter)(const char*) = nullptr)` | src/main.cpp:6069 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `sdReserveEnter()` | include/sd_reserve.h:33 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveEnter()` | include/sd_reserve.h:52 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveHeld()` | include/sd_reserve.h:49 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveHeld()` | include/sd_reserve.h:54 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveInit()` | include/sd_reserve.h:32 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveInit()` | include/sd_reserve.h:51 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveLeave()` | include/sd_reserve.h:41 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveLeave()` | include/sd_reserve.h:53 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveState()` | include/sd_reserve.h:19 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `sdReserveTake()` | include/sd_reserve.h:23 | [include/sd_reserve.h](communities/include_sd_reserve_h.md) |
| `seBip(float v)` | src/serum_dsp.inc:46 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seBipolar(int p)` | src/modes/serum.inc:152 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seButton(uint8_t btn, bool pressed)` | src/modes/serum.inc:205 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seChordRec(uint8_t row, uint8_t col, int n)` | src/scale_menu.inc:311 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `seChordRelease(uint8_t row, uint8_t col)` | src/scale_menu.inc:338 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `seClamp(float x, float lo, float hi)` | src/serum_dsp.inc:49 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `secStr(float sec, char* out, size_t n)` | src/main.cpp:4316 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `seCurve(float a)` | src/serum_dsp.inc:47 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seDefault(float* P)` | src/modes/serum.inc:84 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seDraw(char* buf, size_t bufN)` | src/modes/serum.inc:320 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seDrawWave(int x0, int y0, int w, int h)` | src/modes/serum.inc:307 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seen(uint8_t r, uint8_t g, uint8_t b)` | src/hwv2/leds_hwv2.cpp:31 | [src/hwv2/leds_hwv2.cpp](communities/src_hwv2_leds_hwv2_cpp.md) |
| `seEnc(int eb, bool pushedTurn)` | src/modes/serum.inc:432 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seEnsureInit()` | src/modes/serum.inc:117 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seEnter(uint8_t)` | src/modes/serum.inc:193 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seEnumN(int p)` | src/modes/serum.inc:141 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seEnumNorm(int i, int n)` | src/serum_params.h:44 | [src/serum_params.h](communities/src_serum_params_h.md) |
| `seEnumOf(float v, int n)` | src/serum_params.h:43 | [src/serum_params.h](communities/src_serum_params_h.md) |
| `seExit(uint8_t)` | src/modes/serum.inc:198 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seExp2(float x)` | src/serum_dsp.inc:53 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seFmt(int p, char* o, size_t n)` | src/modes/serum.inc:154 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seFmtTime(char* o, size_t n, float s)` | src/modes/serum.inc:153 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seJoyRep(int axis, float v)` | src/modes/serum.inc:267 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seJoySoundOff()` | src/modes/serum.inc:275 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/serum.inc:214 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seLabels()` | src/modes/serum.inc:187 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `selectMenuItem()` | src/main.cpp:8426 | [src/main.cpp § MENU](communities/src_main_cpp_MENU.md) |
| `seLfoValue(int k, int shape)` | src/serum_dsp.inc:223 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seLoadPreset(int i)` | src/modes/serum.inc:111 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/serum.inc:425 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `send(const void* data, size_t bytes)` | src/hwv2/display_hwv2.cpp:39 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `send(fs)` | src/hwv2/wifi_xfer.cpp:78 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `send_bus_for(const rack_t *r, int to)` | ritual/core/rack.c:930 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `sendDrumBlob(int padBlobIdx, int32_t tuneOffsetSemis, float decayMs, f...)` | src/audio_engine.cpp:1605 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `sendTiles(const uint8_t* frame, int tx, int ty, int count)` | src/hwv2/display_hwv2.cpp:62 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `seNoteOff(uint8_t note)` | src/modes/serum.inc:452 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seNoteOn(uint8_t note, float vel)` | src/modes/serum.inc:451 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `sePageStep(int d)` | src/modes/serum.inc:179 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `sePh(float cycles)` | src/serum_dsp.inc:73 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `sePlay()` | src/modes/serum.inc:204 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `sePotLive(int i, char* out, size_t n, float* norm)` | src/modes/serum.inc:237 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `sePots()` | src/modes/serum.inc:247 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `sePresetStep(int d)` | src/modes/serum.inc:180 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `Engine::seq_record(int skip, bool stop)` | engine/core/engine.cpp:344 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::seq_setup(const SeqSetup &s)` | engine/core/engine.cpp:337 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `seq_slot_time(uint64_t base, uint32_t k, int steps_per_beat, int swing)` | engine/core/sequencer.cpp:10 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `Engine::seq_steps(int first, int count, const SeqStep *steps, bool queue)` | engine/core/engine.cpp:352 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `seq_steps_per_beat(int rate)` | engine/core/sequencer.cpp:5 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `seqAbsStep()` | src/main.cpp:1106 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `seqCurLen()` | src/main.cpp:5729 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `seqIsPlaying()` | src/main.cpp:9111 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `seqLenChange(bool twice)` | src/main.cpp:5743 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `seqLenJoy()` | src/main.cpp:5757 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `seqLenLimit(const char* mode, bool twice)` | src/main.cpp:5699 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `seqLenPopup(const char* mode, int len, bool twice, bool back)` | src/main.cpp:5694 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `seqPatClear(uint8_t si)` | src/main.cpp:1215 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `seqPatLoad(uint8_t si)` | src/main.cpp:1171 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `seqPatNext(uint8_t si)` | src/main.cpp:1210 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `seqPatSelect(uint8_t si, uint8_t pat)` | src/main.cpp:1204 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `seqPatStore(uint8_t si)` | src/main.cpp:1129 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `seqRollDraw(const SeqRollView& v, NoteF nt, LenF ln)` | src/main.cpp:10887 | [src/main.cpp § ENCODER READING](communities/src_main_cpp_ENCODER_READING.md) |
| `seqSetPlaying(bool play)` | src/main.cpp:9233 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `seqStepDue(unsigned long &lastMs, unsigned long waitMs, uint32_t &se...)` | src/main.cpp:199 | [src/main.cpp § MIDI CLOCK (proposition 07)](communities/src_main_cpp_MIDI_CLOCK_proposition_07.md) |
| `seqTransportToggle(bool local)` | src/main.cpp:9124 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `seRand()` | src/serum_dsp.inc:45 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `serumRender(q15 *outL, q15 *outR, int n)` | src/serum_dsp.inc:235 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seSend()` | src/modes/serum.inc:110 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seSetParam(int p, float v)` | src/modes/serum.inc:178 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seSoftClip(float x)` | src/serum_dsp.inc:74 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seStart(uint8_t note, float vel)` | src/serum_dsp.inc:79 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seStop(uint8_t note)` | src/serum_dsp.inc:109 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `Engine::set_blob(int node_id, const void *data, size_t bytes)` | engine/core/engine.cpp:224 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::set_edge_depth(int edge, q15 depth)` | engine/core/engine.cpp:215 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `SampleBank::set_marks(int id, const uint32_t *frames, int n)` | engine/sampler/sample_bank.cpp:161 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `Engine::set_param(int node_id, int idx, int32_t value)` | engine/core/engine.cpp:210 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `set_sample_rate(int sr)` | engine/dsp/config.cpp:10 | [engine/dsp/config.cpp](communities/engine_dsp_config_cpp.md) |
| `set_sample_rate(float sr)` | engine/mi/plaits/resources.cpp:10556 | [engine/mi/plaits/resources.cpp](communities/engine_mi_plaits_resources_cpp.md) |
| `Engine::set_transport(int bpm, bool running, bool click)` | engine/core/engine.cpp:328 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `Engine::set_voice_mode(VoiceMode mode, bool legato, int glide_ms, int max_voices...)` | engine/core/engine.cpp:314 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `seTan(float x)` | src/serum_dsp.inc:61 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `setDelayModule(Module *m, bool &onFlag, float level, float delay_ms, flo...)` | src/audio_engine.cpp:5592 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `seTick()` | src/modes/serum.inc:276 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `seTime(float v, float lo, float hi)` | src/serum_dsp.inc:48 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `setNoteKeyCallback(NoteKeyCallback cb)` | simulator/sim_keyboard.cpp:25 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `setNoteKeyCallback(NoteKeyCallback cb)` | src/hwv2/hwv2_map.cpp:181 | [src/hwv2/hwv2_map.cpp](communities/src_hwv2_hwv2_map_cpp.md) |
| `setNoteKeyCallback(NoteKeyCallback cb)` | src/keyboard.cpp:323 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `NoteMap::setOctave(int8_t oct)` | src/NoteMap.cpp:55 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `NoteMap::setRoot(uint8_t semi)` | src/NoteMap.cpp:40 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `NoteMap::setScale(Scale s)` | src/NoteMap.cpp:45 | [src/NoteMap.cpp](communities/src_NoteMap_cpp.md) |
| `setSvfCutoffRes(SvfCoefF *coef, float cutoffHz, float resonance)` | src/audio_engine.cpp:2533 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `StepSeq::setup(const SeqSetup &s)` | engine/core/sequencer.cpp:49 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `setup()` | src/main.cpp:16466 | [src/main.cpp § SETUP](communities/src_main_cpp_SETUP.md) |
| `setup_leds()` | simulator/sim_leds.cpp:30 | [simulator/sim_leds.cpp](communities/simulator_sim_leds_cpp.md) |
| `setup_leds()` | src/Leds.cpp:6 | [src/Leds.cpp](communities/src_Leds_cpp.md) |
| `setupJoystick()` | include/joystick.h:28 | [include/joystick.h](communities/include_joystick_h.md) |
| `setupJoystick()` | include/joystick.h:48 | [include/joystick.h](communities/include_joystick_h.md) |
| `setupKeyboard()` | simulator/sim_hwv2.cpp:12 | [simulator/sim_hwv2.cpp](communities/simulator_sim_hwv2_cpp.md) |
| `setupKeyboard()` | simulator/sim_keyboard.cpp:15 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `setupKeyboard()` | src/hwv2/board_hwv2.cpp:215 | [src/hwv2/board_hwv2.cpp](communities/src_hwv2_board_hwv2_cpp.md) |
| `setupKeyboard()` | src/keyboard.cpp:145 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `setupOled()` | simulator/sim_oled.cpp:14 | [simulator/sim_oled.cpp](communities/simulator_sim_oled_cpp.md) |
| `setupOled()` | src/oled.cpp:11 | [src/oled.cpp](communities/src_oled_cpp.md) |
| `setupPadBlobs()` | src/audio_engine.cpp:1640 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `seVoiceRender(SeVoice &v, float *L, float *R, int n, const float *ctl, ...)` | src/serum_dsp.inc:125 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `seWave(uint32_t ph, const float *a, const float *b, float tf)` | src/serum_dsp.inc:65 | [src/serum_dsp.inc](communities/src_serum_dsp_inc.md) |
| `shaperDriveFromGain(float gain)` | src/audio_engine.cpp:5846 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `shl(int32_t x, uint32_t n)` | felucca/src/dsp.c:75 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `shl_sat(int32_t v, int n)` | engine/dsp/q.h:38 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `Engine::shutdown()` | engine/core/engine.cpp:184 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `SampleBank::shutdown()` | engine/sampler/sample_bank.cpp:55 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `sideBalance(uint32_t waitCyc)` | src/audio_engine.cpp:4977 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideKick()` | src/audio_engine.cpp:4945 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideKick()` | src/audio_engine.cpp:4953 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideReady()` | src/audio_engine.cpp:4944 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideReady()` | src/audio_engine.cpp:4952 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideRunJob()` | src/audio_engine.cpp:4911 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideStart()` | src/audio_engine.cpp:4938 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideStart()` | src/audio_engine.cpp:4951 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideTask(void *)` | src/audio_engine.cpp:4925 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `sideWait()` | src/audio_engine.cpp:4955 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `simEqDestroy()` | simulator/sim_eq.cpp:259 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `simEqInit()` | simulator/sim_eq.cpp:167 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `simEqRender()` | simulator/sim_eq.cpp:186 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `simKeyPress(uint8_t row, uint8_t col, bool pressed)` | simulator/sim_hwv2.cpp:24 | [simulator/sim_hwv2.cpp](communities/simulator_sim_hwv2_cpp.md) |
| `simKeyPress(uint8_t row, uint8_t col, bool pressed)` | simulator/sim_keyboard.cpp:37 | [simulator/sim_keyboard.cpp](communities/simulator_sim_keyboard_cpp.md) |
| `simLedsShow(const CRGB* leds, int count)` | simulator/sim_leds.cpp:24 | [simulator/sim_leds.cpp](communities/simulator_sim_leds_cpp.md) |
| `simMkdir(const char* p, int)` | simulator/sim_test.cpp:23 | [simulator/sim_test.cpp](communities/simulator_sim_test_cpp.md) |
| `simMkdir(const char* p, int m)` | simulator/sim_test.cpp:25 | [simulator/sim_test.cpp](communities/simulator_sim_test_cpp.md) |
| `simPhoneRoot()` | simulator/hal/SD.h:92 | [simulator/hal/SD.h](communities/simulator_hal_SD_h.md) |
| `simSdRoot()` | simulator/hal/SD.h:45 | [simulator/hal/SD.h](communities/simulator_hal_SD_h.md) |
| `simSpectrogramDestroy()` | simulator/sim_spectrogram.cpp:228 | [simulator/sim_spectrogram.cpp](communities/simulator_sim_spectrogram_cpp.md) |
| `simSpectrogramInit()` | simulator/sim_spectrogram.cpp:140 | [simulator/sim_spectrogram.cpp](communities/simulator_sim_spectrogram_cpp.md) |
| `simSpectrogramRender()` | simulator/sim_spectrogram.cpp:160 | [simulator/sim_spectrogram.cpp](communities/simulator_sim_spectrogram_cpp.md) |
| `simtArp(int what)` | src/arp_menu.inc:376 | [src/arp_menu.inc](communities/src_arp_menu_inc.md) |
| `simTaskNotifyFor(pthread_t t)` | simulator/hal/freertos/task.h:80 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `simtAuto(int what)` | src/auto_rec.inc:92 | [src/auto_rec.inc](communities/src_auto_rec_inc.md) |
| `simtBeatMenu(int what)` | src/beat_menu.inc:316 | [src/beat_menu.inc](communities/src_beat_menu_inc.md) |
| `simtChord(int what, int r, int c)` | src/scale_menu.inc:291 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `simtDj(int k)` | src/modes/dj.inc:504 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `simtDjAct(const char* act, int d, int arg)` | src/modes/dj.inc:516 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `simtDjDir(const char* p)` | src/modes/dj.inc:513 | [src/modes/dj.inc](communities/src_modes_dj_inc.md) |
| `simtDrums2(int k)` | src/modes/drums2.inc:1439 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `simtDrums2Model(int m, int drum)` | src/modes/drums2.inc:1483 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `simtDrums2Sample(const char* path)` | src/modes/drums2.inc:1484 | [src/modes/drums2.inc](communities/src_modes_drums2_inc.md) |
| `simtDuo(int k)` | src/modes/duo.inc:525 | [src/modes/duo.inc](communities/src_modes_duo_inc.md) |
| `simTestMain(const char* path)` | simulator/sim_test.cpp:1633 | [simulator/sim_test.cpp](communities/simulator_sim_test_cpp.md) |
| `simtFxLib(int k)` | src/modes/fxlib.inc:127 | [src/modes/fxlib.inc](communities/src_modes_fxlib_inc.md) |
| `simtGene(int k)` | src/modes/gene.inc:864 | [src/modes/gene.inc](communities/src_modes_gene_inc.md) |
| `simtGestSong(int k)` | src/modes/gest_song.inc:136 | [src/modes/gest_song.inc](communities/src_modes_gest_song_inc.md) |
| `simtGrain(int k)` | src/modes/grain.inc:409 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `simtGrainLoad(const char* path)` | src/modes/grain.inc:437 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `simtGrainOpt(int line, int d)` | src/modes/grain.inc:439 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `simtGrainPush()` | src/modes/grain.inc:438 | [src/modes/grain.inc](communities/src_modes_grain_inc.md) |
| `simtHpcal(int k)` | src/modes/hpcal.inc:446 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `simtHpcalReport(void (*line)(const char*))` | src/modes/hpcal.inc:476 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `simtHpcalSet(int band, float db)` | src/modes/hpcal.inc:470 | [src/modes/hpcal.inc](communities/src_modes_hpcal_inc.md) |
| `simtInRec(int k)` | src/modes/inrec.inc:118 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `simtIrLoaded()` | src/modes/inrec.inc:120 | [src/modes/inrec.inc](communities/src_modes_inrec_inc.md) |
| `simtLoop(int k)` | src/modes/loop.inc:426 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `simtLoop(int k)` | src/modes/loop_slices_old.inc:258 | [src/modes/loop_slices_old.inc](communities/src_modes_loop_slices_old_inc.md) |
| `simtLoopEnc(int e, int n)` | src/modes/loop.inc:440 | [src/modes/loop.inc](communities/src_modes_loop_inc.md) |
| `simtMediaDir(const char* path)` | src/modes/photo.inc:336 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `simtMediaDir(const char* path)` | src/modes/photo.inc:348 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `simtMicArm()` | src/modes/micro.inc:1320 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `simtMicDir(const char* p)` | src/modes/micro.inc:1316 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `simtMicMon()` | src/modes/micro.inc:1321 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `simtMicNr(int pct)` | src/modes/micro.inc:1317 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `simtMicPlay()` | src/modes/micro.inc:1319 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `simtMicro(int k)` | src/modes/micro.inc:1268 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `simtMicZoom()` | src/modes/micro.inc:1318 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `simtMpc(int k)` | src/modes/mpc.inc:774 | [src/modes/mpc.inc](communities/src_modes_mpc_inc.md) |
| `simtNoise(int k)` | src/modes/noise.inc:272 | [src/modes/noise.inc](communities/src_modes_noise_inc.md) |
| `simtPadNote(int r, int c)` | src/scale_menu.inc:182 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `simtParam(int k)` | src/modes/param.inc:326 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `simtPhoto(int k)` | src/modes/photo.inc:313 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `simtPhoto(int)` | src/modes/photo.inc:347 | [src/modes/photo.inc](communities/src_modes_photo_inc.md) |
| `simtPoly(int k)` | src/modes/polyr.inc:609 | [src/modes/polyr.inc](communities/src_modes_polyr_inc.md) |
| `simtPotPopup()` | src/main.cpp:11352 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `simtProj(int what)` | src/project.inc:1138 | [src/project.inc](communities/src_project_inc.md) |
| `simtRackSeq(int what)` | src/modes/rack_seq.inc:182 | [src/modes/rack_seq.inc](communities/src_modes_rack_seq_inc.md) |
| `simtRecLine(bool on)` | src/main.cpp:6066 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `simtScale(int what)` | src/scale_menu.inc:180 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `simtSerum(int what)` | src/modes/serum.inc:439 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `simtSerumPreset(int i)` | src/modes/serum.inc:450 | [src/modes/serum.inc](communities/src_modes_serum_inc.md) |
| `simtSetTheme(const char* name)` | src/modes/param.inc:361 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `simtSettingsReload()` | src/modes/param.inc:352 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `simtSetUi(int ui)` | src/modes/param.inc:353 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `simtSiren(int k)` | src/modes/siren.inc:429 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `simtSlicer(int k)` | src/modes/slicer.inc:1404 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `simtSlicerEnc(int n)` | src/modes/slicer.inc:1472 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `simtSlicerLoad(const char* path)` | src/modes/slicer.inc:1468 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `simtSlicerPush()` | src/modes/slicer.inc:1473 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `simtThemeSprites()` | src/theme_sprites.inc:101 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `simtUiKeep(bool restore)` | src/modes/param.inc:356 | [src/modes/param.inc](communities/src_modes_param_inc.md) |
| `simtXf(int k)` | src/modes/transfer.inc:99 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simtXfDemo()` | src/modes/transfer.inc:88 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simtXfGet(const char* path)` | src/modes/transfer.inc:78 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simtXfList(const char* dir)` | src/modes/transfer.inc:64 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simtXfMk(const char* path)` | src/modes/transfer.inc:94 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simtXfPathOk(const char* p)` | src/modes/transfer.inc:98 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simtXfPut(const char* path, int bytes)` | src/modes/transfer.inc:65 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simtXfRm(const char* path)` | src/modes/transfer.inc:87 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `simWantInput(void)` | simulator/audio_out_miniaudio.c:45 | [simulator/audio_out_miniaudio.c](communities/simulator_audio_out_miniaudio_c.md) |
| `simWindowDestroy()` | simulator/sim_window.cpp:708 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `simWindowDestroy()` | simulator/sim_window_hwv2.cpp:367 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `simWindowInit()` | simulator/sim_window.cpp:626 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `simWindowInit()` | simulator/sim_window_hwv2.cpp:333 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `simWindowPollEvents()` | simulator/sim_window.cpp:734 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `simWindowPollEvents()` | simulator/sim_window_hwv2.cpp:377 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `simWindowRender()` | simulator/sim_window.cpp:1087 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `simWindowRender()` | simulator/sim_window_hwv2.cpp:405 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `simWindowShot(const char* path)` | simulator/sim_window_hwv2.cpp:408 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `sine(uint32_t phase)` | engine/dsp/phase.h:70 | [engine/dsp/phase.h](communities/engine_dsp_phase_h.md) |
| `Sine(float phase)` | engine/mi/plaits/dsp/oscillator/sine_oscillator.h:48 | [engine/mi/plaits/dsp/oscillator/sine_oscillator.h](communities/engine_mi_plaits_dsp_oscillator_sine_oscillator_h.md) |
| `sine_i(uint32_t ph)` | felucca/src/dsp.c:78 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `SineNoWrap(float phase)` | engine/mi/plaits/dsp/oscillator/sine_oscillator.h:53 | [engine/mi/plaits/dsp/oscillator/sine_oscillator.h](communities/engine_mi_plaits_dsp_oscillator_sine_oscillator_h.md) |
| `SinePM(uint32_t phase, float pm)` | engine/mi/plaits/dsp/oscillator/sine_oscillator.h:58 | [engine/mi/plaits/dsp/oscillator/sine_oscillator.h](communities/engine_mi_plaits_dsp_oscillator_sine_oscillator_h.md) |
| `SineRaw(uint32_t phase)` | engine/mi/plaits/dsp/oscillator/sine_oscillator.h:74 | [engine/mi/plaits/dsp/oscillator/sine_oscillator.h](communities/engine_mi_plaits_dsp_oscillator_sine_oscillator_h.md) |
| `sirClamp(float x)` | src/audio_engine.cpp:3145 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `sirControl(SirenVoice &v)` | src/audio_engine.cpp:3107 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `sirenAlloc()` | src/audio_engine.cpp:3235 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `sirenRender(q15 *L, q15 *R, int n)` | src/audio_engine.cpp:3150 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `sirExp2(float x)` | src/audio_engine.cpp:3085 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `sirLfo(SirenVoice &v)` | src/audio_engine.cpp:3094 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `sirOsc(uint8_t wave, float t, float dt)` | src/audio_engine.cpp:3074 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `sirSync()` | src/audio_engine.cpp:3129 | [src/audio_engine.cpp § SIREN (MODE_SIREN)](communities/src_audio_engine_cpp_SIREN_MODE_SIREN.md) |
| `skinFile(const std::string& n)` | simulator/sim_window_hwv2.cpp:65 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `slApply()` | src/modes/slicer.inc:146 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkAnchorW(int slice)` | src/modes/slicer.inc:471 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkFmt(int k, char* o, size_t n, float* norm)` | src/modes/slicer.inc:921 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkHeldSet(int slice, bool rev, bool on)` | src/modes/slicer.inc:485 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkParam(int k)` | src/modes/slicer.inc:920 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkRand()` | src/modes/slicer.inc:470 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkSelect(int beat)` | src/modes/slicer.inc:475 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkStep(uint32_t at)` | src/modes/slicer.inc:493 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrkSubTick(uint32_t now)` | src/modes/slicer.inc:518 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrowseMove(int d)` | src/modes/slicer.inc:186 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrowseOpen()` | src/modes/slicer.inc:174 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBrowsePick()` | src/modes/slicer.inc:243 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slBtnHold(int i, bool on)` | src/modes/slicer.inc:1089 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slButton(uint8_t btn, bool pressed)` | src/modes/slicer.inc:822 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slcAnalyse(const uint16_t* env, uint32_t H, uint32_t frames, File& f...)` | src/audio_engine.cpp:8112 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `slCutsToggle()` | src/modes/slicer.inc:714 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slDraw(char* buf, size_t bufN)` | src/modes/slicer.inc:1235 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slDrawBrowser(char* buf, size_t bufN)` | src/modes/slicer.inc:1205 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slEnc(int ea, int eb)` | src/modes/slicer.inc:992 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slEnter(uint8_t prev)` | src/modes/slicer.inc:671 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slEqual()` | src/modes/slicer.inc:143 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slExit(uint8_t next)` | src/modes/slicer.inc:679 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slFmt(int k, char* o, size_t n, float* norm)` | src/modes/slicer.inc:911 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgAllOff()` | src/modes/slicer.inc:597 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgCloud()` | src/modes/slicer.inc:609 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgFmt(int k, char* o, size_t n, float* norm)` | src/modes/slicer.inc:655 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgKey(int key, int semis, float pos, bool on)` | src/modes/slicer.inc:643 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgParam(int k)` | src/modes/slicer.inc:654 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgParams()` | src/modes/slicer.inc:631 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgPosOf(float f)` | src/modes/slicer.inc:591 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgSync()` | src/modes/slicer.inc:622 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slgVoiceFor(int key)` | src/modes/slicer.inc:637 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slHue(int slice)` | src/modes/slicer.inc:1234 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slicerStep()` | src/audio_engine.cpp:8183 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `Processor::slide(FrameReader &r, q15 *dst, int64_t start, uint32_t n)` | engine/offline/process.cpp:123 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `slJoy()` | src/modes/slicer.inc:1064 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/slicer.inc:859 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slKeyForced(int& sl, bool& rev)` | src/modes/slicer.inc:111 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slKeyOf(int slice, bool rev)` | src/modes/slicer.inc:251 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slKeySlice(int key, int& slice, bool& rev)` | src/modes/slicer.inc:252 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slLabels()` | src/modes/slicer.inc:664 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slLeds()` | src/modes/slicer.inc:1380 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slLiveSend()` | src/modes/slicer.inc:271 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slLiveSlice(int slice)` | src/modes/slicer.inc:267 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slLoad(const char* path, const char* name)` | src/modes/slicer.inc:160 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slMinF()` | src/modes/slicer.inc:145 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/slicer.inc:1020 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slNoteOf(int slice)` | src/modes/slicer.inc:258 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slOptChange(int d)` | src/modes/slicer.inc:729 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slOptCount()` | src/modes/slicer.inc:712 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slOptId()` | src/modes/slicer.inc:711 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slOptList(uint8_t* ids)` | src/modes/slicer.inc:701 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slOptOnce(int i)` | src/modes/slicer.inc:713 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slOptValue(int i, char* o, size_t n)` | src/modes/slicer.inc:773 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slow_in(const Ports &p, int k)` | engine/core/module.h:171 | [engine/core/module.h](communities/engine_core_module_h.md) |
| `slow_mod(const Ports &p, int j)` | engine/core/module.h:144 | [engine/core/module.h](communities/engine_core_module_h.md) |
| `slPitchKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/slicer.inc:845 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPitchOn()` | src/modes/slicer.inc:812 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPitchSet(bool on)` | src/modes/slicer.inc:816 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPjApply(SlSaved& o)` | src/modes/slicer.inc:1181 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPjGather(SlSaved& o)` | src/modes/slicer.inc:1167 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPlay(int slice, bool rev, int key, uint32_t at = UINT32_MAX, i...)` | src/modes/slicer.inc:285 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPlayBtn()` | src/modes/slicer.inc:688 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPotLive(int i, char* out, size_t n, float* norm)` | src/modes/slicer.inc:922 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPots()` | src/modes/slicer.inc:929 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPpHeldSet(uint8_t id, int semis, bool on)` | src/modes/slicer.inc:834 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slPush()` | src/modes/slicer.inc:1014 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqAllOff()` | src/modes/slicer.inc:341 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqCount()` | src/modes/slicer.inc:464 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqEnsure()` | src/modes/slicer.inc:330 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqFilled(int p)` | src/modes/slicer.inc:344 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqLen()` | src/modes/slicer.inc:339 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqLenChange(bool twice)` | src/modes/slicer.inc:405 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqPatClear()` | src/modes/slicer.inc:349 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqPatStep(int d)` | src/modes/slicer.inc:358 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqPoll()` | src/modes/slicer.inc:392 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqPos()` | src/modes/slicer.inc:340 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqRecordPress(int key, int slice, bool rev)` | src/modes/slicer.inc:424 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqRecordRelease(int key)` | src/modes/slicer.inc:453 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqRecToggle()` | src/modes/slicer.inc:399 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqSlot(SlqStep& st, uint8_t ev)` | src/modes/slicer.inc:418 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slqStepPlay()` | src/modes/slicer.inc:366 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRecDrain()` | src/modes/slicer.inc:194 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRecPath(int n, char* o, size_t z)` | src/modes/slicer.inc:193 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRecStart()` | src/modes/slicer.inc:208 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRecStop()` | src/modes/slicer.inc:227 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRecut()` | src/modes/slicer.inc:152 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRunFrom(int slice)` | src/modes/slicer.inc:536 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRunStart(bool on)` | src/modes/slicer.inc:569 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRunStep(uint32_t at)` | src/modes/slicer.inc:543 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slRunTick()` | src/modes/slicer.inc:578 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slSemisOf(int note)` | src/modes/slicer.inc:813 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slSetN(uint8_t n)` | src/modes/slicer.inc:720 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slStart(int i)` | src/modes/slicer.inc:144 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slStepMs()` | src/modes/slicer.inc:531 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slStepMsNow()` | src/modes/slicer.inc:532 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slStopAll()` | src/modes/slicer.inc:159 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slTick()` | src/modes/slicer.inc:1090 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slView(float* v0, float* v1)` | src/modes/slicer.inc:977 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slWinMoved()` | src/modes/slicer.inc:985 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `slWins()` | src/modes/slicer.inc:142 | [src/modes/slicer.inc](communities/src_modes_slicer_inc.md) |
| `smChange(int d)` | src/scale_menu.inc:48 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smClose()` | src/scale_menu.inc:42 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smDraw()` | src/scale_menu.inc:78 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smEnc(int ea, int eb)` | src/scale_menu.inc:57 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smIsOpen()` | src/scale_menu.inc:39 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smOpen()` | src/scale_menu.inc:41 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smp_build(const SmpHeader &h, const int16_t *pcm)` | engine/sampler/smp_format.h:110 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `smp_compute_peaks(const int16_t *pcm, uint32_t frames, uint8_t out[kSmpPeaks])` | engine/sampler/smp_format.h:97 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `smp_parse_header(const uint8_t *block, uint32_t bytes, SmpHeader &h)` | engine/sampler/smp_format.h:80 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `smp_write_header(uint8_t *block, const SmpHeader &h)` | engine/sampler/smp_format.h:61 | [engine/sampler/smp_format.h](communities/engine_sampler_smp_format_h.md) |
| `smpAcquire(const char *path, bool normalize, int headMs, uint32_t sp...)` | src/audio_engine.cpp:6457 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpAnyLoadPending()` | src/audio_engine.cpp:7675 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `smpAutomap()` | src/main.cpp:9256 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `smpAutoRefill()` | src/main.cpp:9287 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `smpBigAlloc(size_t n)` | src/smp_import.cpp:75 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `smpCachePath(const char* src, char* out, size_t n)` | src/smp_import.cpp:92 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `smpCloseFiles()` | src/audio_engine.cpp:7684 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `smpGain(float mul)` | src/audio_engine.cpp:6693 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpKeyRC(int i, int& r, int& c)` | src/main.cpp:9247 | [src/main.cpp § SEQUENCER TRANSPORT](communities/src_main_cpp_SEQUENCER_TRANSPORT.md) |
| `smpKeysInUse()` | src/audio_engine.cpp:8327 | [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](communities/src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) |
| `smPlayedScan()` | src/scale_menu.inc:141 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smpLoaderBusy()` | src/audio_engine.cpp:7214 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpLoaderTask(void *)` | src/audio_engine.cpp:6656 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpLoadInfo(uint8_t s1, float *decodedSec, uint8_t *err)` | src/audio_engine.cpp:6911 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpLoopXfade(const SmpSource &s, int32_t st, int32_t en, bool rev, Pad...)` | src/audio_engine.cpp:7739 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `smpPadEvent(int pad, float vel, bool release)` | src/audio_engine.cpp:6719 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpPlayKey(uint8_t k, float vel, bool rev, float semis = 0.0f, float...)` | src/audio_engine.cpp:6743 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpPlayPreview()` | src/audio_engine.cpp:6765 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpRefreshGains()` | src/audio_engine.cpp:7692 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `smpRelease(uint8_t s1)` | src/audio_engine.cpp:6519 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpServiceMain()` | src/audio_engine.cpp:6901 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpSetMarks(SmpSource &s, const int32_t *frames, int n)` | src/audio_engine.cpp:6492 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpSoundEnd(const SmpSource &s)` | src/audio_engine.cpp:6731 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smpStaticAlloc(size_t n)` | src/smp_import.cpp:83 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `smpStaticBytes()` | src/smp_import.cpp:90 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `smpStopPad(int pad)` | src/audio_engine.cpp:6763 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smPushB()` | src/scale_menu.inc:61 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `smpViewWave(uint8_t s1, float f0, float f1, uint8_t *out, int bins, u...)` | src/audio_engine.cpp:7161 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `smqAllOff()` | src/modes/micro.inc:512 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqCount()` | src/modes/micro.inc:625 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqEnsure()` | src/modes/micro.inc:502 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqExit()` | src/modes/micro.inc:624 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqLen()` | src/modes/micro.inc:510 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqLenChange(bool twice)` | src/modes/micro.inc:565 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqPatClear()` | src/modes/micro.inc:515 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqPatStep(int d)` | src/modes/micro.inc:524 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqPoll()` | src/modes/micro.inc:552 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqPos()` | src/modes/micro.inc:511 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqRecordPress(int key)` | src/modes/micro.inc:584 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqRecordRelease(int key)` | src/modes/micro.inc:613 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqRecToggle()` | src/modes/micro.inc:559 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqSlot(SmqStep& st, uint8_t ev)` | src/modes/micro.inc:578 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smqStepPlay()` | src/modes/micro.inc:532 | [src/modes/micro.inc](communities/src_modes_micro_inc.md) |
| `smTick()` | src/scale_menu.inc:65 | [src/scale_menu.inc](communities/src_scale_menu_inc.md) |
| `soft_knee(int32_t y, int32_t k)` | felucca/src/dsp.c:195 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `softclip(int32_t x)` | felucca/src/dsp.c:122 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `softclip15(q15 x)` | engine/dsp/util.h:43 | [engine/dsp/util.h](communities/engine_dsp_util_h.md) |
| `Processor::source_of(uint32_t o)` | engine/offline/process.cpp:477 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `sourceSize(const char* src)` | src/smp_import.cpp:53 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `spkBqDb(const SpkBq& q, float c1, float s1, float c2, float s2)` | src/audio_engine.cpp:4342 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `spkBqHp(float hz, float Q, float fs)` | src/audio_engine.cpp:4312 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `spkBqMake(float db, float hz, float fs)` | src/audio_engine.cpp:4275 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `spkBqPeak(float db, float hz, float Q, float fs)` | src/audio_engine.cpp:4285 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `spkBqShelf(float db, float hz, bool high, float fs)` | src/audio_engine.cpp:4295 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `split(char* s, char** a, int max)` | src/hw_test.cpp:587 | [src/hw_test.cpp](communities/src_hw_test_cpp.md) |
| `sq(T v)` | simulator/hal/Arduino.h:126 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `sq2(float x)` | simulator/hal/Arduino.h:334 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `Squash(float x)` | engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp:61 | [engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp](communities/engine_mi_plaits_dsp_engine_virtual_analog_engine_cpp.md) |
| `Squash(float x, float a)` | engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp:123 | [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](communities/engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) |
| `sr44(int32_t f44)` | src/audio_engine.cpp:1313 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `srButton(uint8_t btn, bool pressed)` | src/modes/siren.inc:198 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `src1(uint8_t s1)` | src/audio_engine.cpp:6451 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `srcCacheValid(SmpSource &s)` | src/audio_engine.cpp:6538 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `srcReady(uint8_t s1)` | src/audio_engine.cpp:6452 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `srCurPat()` | src/modes/siren.inc:167 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srDraw(char* buf, size_t bufN)` | src/modes/siren.inc:338 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srEdit(uint8_t pg, int k, float d)` | src/modes/siren.inc:291 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srEnsure()` | src/modes/siren.inc:83 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srEnter(uint8_t prev)` | src/modes/siren.inc:187 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srExit(uint8_t next)` | src/modes/siren.inc:192 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srFactory()` | src/modes/siren.inc:50 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srFmt(int k, char* o, size_t n, float* norm)` | src/modes/siren.inc:242 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srK(float k44)` | src/audio_engine.cpp:1318 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `srKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/siren.inc:226 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srLabels()` | src/modes/siren.inc:176 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srLeds()` | src/modes/siren.inc:401 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srLen()` | src/modes/siren.inc:100 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srLenChange(bool twice)` | src/modes/siren.inc:101 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srLoopTick()` | src/modes/siren.inc:153 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srMixPat()` | src/modes/siren.inc:91 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srMixStep(int d)` | src/modes/siren.inc:93 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPadLive(uint8_t pad)` | src/modes/siren.inc:132 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPadOff(uint8_t pad)` | src/modes/siren.inc:128 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPadOn(uint8_t pad)` | src/modes/siren.inc:117 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPadPress(uint8_t pad, bool pressed)` | src/modes/siren.inc:212 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPatClear()` | src/modes/siren.inc:168 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPatFilled(uint8_t pat)` | src/modes/siren.inc:94 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPole(float p44)` | src/audio_engine.cpp:1317 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `srPotLive(int i, char* out, size_t n, float* norm)` | src/modes/siren.inc:265 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srPots()` | src/modes/siren.inc:271 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srQueue(uint8_t pat)` | src/modes/siren.inc:158 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srSendFx()` | src/modes/siren.inc:116 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srStepTick()` | src/modes/siren.inc:140 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srTick()` | src/modes/siren.inc:318 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `srVoiceOf(uint8_t pad)` | src/modes/siren.inc:115 | [src/modes/siren.inc](communities/src_modes_siren_inc.md) |
| `ss2DecayMs(uint8_t p)` | src/main.cpp:1022 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `ss2Gain(uint8_t p)` | src/main.cpp:1023 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `ss2LenChange(bool twice)` | src/main.cpp:5704 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `ss2PadUsed(uint8_t p)` | src/main.cpp:1024 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `ss2Played()` | src/main.cpp:1013 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `ss2PlayPad(uint8_t pad, uint8_t alt, float vel)` | src/main.cpp:1037 | [src/main.cpp § SS2 STATE](communities/src_main_cpp_SS2_STATE.md) |
| `Processor::st_hop(FrameReader &r)` | engine/offline/process.cpp:318 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `Processor::st_pull(FrameReader &r, q15 *dst, uint32_t n)` | engine/offline/process.cpp:329 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `Processor::stage1(FrameReader &r, q15 *dst, uint32_t n)` | engine/offline/process.cpp:339 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `startBankLoad(SmpSource &s)` | src/audio_engine.cpp:6548 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `startOnMain(void)` | simulator/audio_out_web.c:86 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `starts_shared(const rack_slot_t *s)` | ritual/core/rack.c:572 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `stemBuild(const q15* const (&src)[MIX_COUNT][3][2])` | src/audio_engine.cpp:4746 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `stemWaitCall()` | src/audio_engine.cpp:4769 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `Processor::step(FrameReader &r, FrameWriter &w, int chunks)` | engine/offline/process.cpp:479 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `step()` | simulator/sim_test.cpp:327 | [simulator/sim_test.cpp](communities/simulator_sim_test_cpp.md) |
| `SmpImporter::step()` | src/smp_import.cpp:428 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `StepSeq::step_due(uint64_t t)` | engine/core/sequencer.cpp:61 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `step_period(int32_t b)` | felucca/src/eng_lofi.c:65 | [felucca/src/eng_lofi.c](communities/felucca_src_eng_lofi_c.md) |
| `stepJoyRepeat(float jx)` | src/main.cpp:2656 | [src/main.cpp § RACK STATE (MODE_RACK)](communities/src_main_cpp_RACK_STATE_MODE_RACK.md) |
| `stepKeptOnRelease(uint32_t pressMs, uint32_t pressMoves)` | src/main.cpp:5693 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `stoneEnc(int ea, int eb)` | src/main.cpp:4398 | [src/main.cpp § DRANI STATE](communities/src_main_cpp_DRANI_STATE.md) |
| `stoneRebuildAudioIdx()` | src/main.cpp:6193 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `stoneReleaseVoice(int v)` | src/audio_engine.cpp:7773 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `stoneSendBlob(int v, const SmpSource &s, uint8_t note, bool live)` | src/audio_engine.cpp:7750 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `stoneWindowFrames(const SmpSource &s, int32_t &st, int32_t &en)` | src/audio_engine.cpp:7727 | [src/audio_engine.cpp § GRANU: a granular sampler on one buffer in memory (2026-12-08)](communities/src_audio_engine_cpp_GRANU_a_granular_sampler_on_one_buffer_in_memory_2026_12_08.md) |
| `CaptureTap::stop()` | engine/sampler/capture.cpp:37 | [engine/sampler/capture.cpp](communities/engine_sampler_capture_cpp.md) |
| `Sequencer::stop_all()` | engine/core/sequencer.cpp:180 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::stop_all()` | engine/core/sequencer.cpp:288 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `sub15(q15 a, q15 b)` | engine/dsp/q.h:28 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `sub31(q31 a, q31 b)` | engine/dsp/q.h:49 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `svf_a1_batch4(const float *g, const float *k, float (*a1)[N])` | engine/dsp/svf.h:152 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_a1_spread(const float *d, int n, float r, float *a1)` | engine/dsp/svf.h:119 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_coef(uint32_t g, int32_t k)` | engine/dsp/svf.h:55 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_coef_batch(float g, const float *k, int n, SvfCoefF *c)` | engine/dsp/svf.h:132 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_coef_f(uint32_t g_q28, int32_t k_q29)` | engine/dsp/svf.h:98 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_den_prod(const float *d, int n)` | engine/dsp/svf.h:113 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_g(uint32_t inc)` | engine/dsp/svf.h:28 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_in(q15 x)` | engine/dsp/svf.h:24 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_kmul(int32_t k, int32_t x)` | engine/dsp/svf.h:75 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_out(int32_t y)` | engine/dsp/svf.h:25 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_out_f(float y)` | engine/dsp/svf.h:177 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_recip_q26(uint32_t d)` | engine/dsp/svf.h:37 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_tick(const SvfCoef &c, SvfState &s, int32_t x, int32_t &lp, in...)` | engine/dsp/svf.h:81 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_tick_f(const SvfCoefF &c, SvfStateF &s, float x, float &lp, floa...)` | engine/dsp/svf.h:183 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `svf_to_float(const SvfCoef &c)` | engine/dsp/svf.h:167 | [engine/dsp/svf.h](communities/engine_dsp_svf_h.md) |
| `switchMode(AppMode newMode)` | src/main.cpp:7899 | [src/main.cpp § MODE_MASTER: the mixer](communities/src_main_cpp_MODE_MASTER_the_mixer.md) |
| `syncMarks()` | src/audio_engine.cpp:6505 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `synsFeLoad()` | src/main.cpp:1160 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `synsNoteOff(uint8_t n)` | src/main.cpp:1165 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `synsNoteOn(uint8_t n, float v)` | src/main.cpp:1164 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `synth_config_adjust(synth_config_t *c, cfg_param_id_t id, int dir)` | ritual/core/synth_config.c:39 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_config_format(const synth_config_t *c, cfg_param_id_t id, char *out, si...)` | ritual/core/synth_config.c:95 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_config_glide_ms(const synth_config_t *c)` | ritual/core/synth_config.c:37 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_config_init(synth_config_t *c)` | ritual/core/synth_config.c:13 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_config_is_mono(const synth_config_t *c)` | ritual/core/synth_config.c:35 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_config_label(cfg_param_id_t id)` | ritual/core/synth_config.c:32 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_config_speaker_pct(const synth_config_t *c)` | ritual/core/synth_config.c:36 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_config_voices(const synth_config_t *c)` | ritual/core/synth_config.c:34 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synth_params_default(synth_params_t *p)` | ritual/core/synth_params.c:67 | [ritual/core/synth_params.c](communities/ritual_core_synth_params_c.md) |
| `synth_type_is_fm(uint8_t t)` | ritual/core/synth_config.h:63 | [ritual/core/synth_config.h](communities/ritual_core_synth_config_h.md) |
| `synth_type_is_rack(uint8_t t)` | ritual/core/synth_config.h:65 | [ritual/core/synth_config.h](communities/ritual_core_synth_config_h.md) |
| `synth_type_is_strings(uint8_t t)` | ritual/core/synth_config.h:64 | [ritual/core/synth_config.h](communities/ritual_core_synth_config_h.md) |
| `synth_type_name(synth_type_t t)` | ritual/core/synth_config.c:31 | [ritual/core/synth_config.c](communities/ritual_core_synth_config_c.md) |
| `synthTemplateInitPresetBrowser(AppMode m)` | src/main.cpp:9101 | [src/main.cpp § SYNTH TEMPLATE](communities/src_main_cpp_SYNTH_TEMPLATE.md) |
| `synthTemplatePresetOverlay(AppMode m)` | src/main.cpp:9094 | [src/main.cpp § SYNTH TEMPLATE](communities/src_main_cpp_SYNTH_TEMPLATE.md) |
| `syseqSilence()` | src/main.cpp:1166 | [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](communities/src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) |
| `sz(n)` | src/hwv2/wifi_xfer.cpp:48 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `t303AmyWave(uint8_t w)` | src/main.cpp:466 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303ApplyP2(float p2)` | src/main.cpp:8673 | [src/main.cpp § MOD2 HELPERS](communities/src_main_cpp_MOD2_HELPERS.md) |
| `t303ApplyParams(float cutoff, float reso, float envMod)` | src/audio_engine.cpp:5940 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `t303ApplyWave(uint8_t prevWave, float p2)` | src/main.cpp:8688 | [src/main.cpp § MOD2 HELPERS](communities/src_main_cpp_MOD2_HELPERS.md) |
| `t303CyclePatch()` | src/main.cpp:463 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303DcBlock(q15 *L, q15 *R)` | src/audio_engine.cpp:3926 | [src/audio_engine.cpp § RACK (MODE_RACK)](communities/src_audio_engine_cpp_RACK_MODE_RACK.md) |
| `t303EffEnvMod()` | src/main.cpp:448 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303EffReso()` | src/main.cpp:447 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303FillWaveform(uint8_t wave, float p2, float* out, int len, bool disto =...)` | src/main.cpp:345 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303IsSubOctWave(uint8_t w)` | src/main.cpp:334 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303P2Label(uint8_t w)` | src/main.cpp:500 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303SetPatch(uint8_t p)` | src/main.cpp:450 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303SetRelease(float relMs)` | src/audio_engine.cpp:5997 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `t303Volume()` | src/audio_engine.cpp:412 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `t303WaveFromAmy(uint8_t amyWave)` | src/audio_engine.cpp:5926 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `t303WaveName(uint8_t w)` | src/main.cpp:481 | [src/main.cpp § TB-303 STATE](communities/src_main_cpp_TB_303_STATE.md) |
| `t303WaveReset()` | src/audio_engine.cpp:6056 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `Sequencer::take()` | engine/core/sequencer.cpp:173 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `PadSequencer::take()` | engine/core/sequencer.cpp:278 | [engine/core/sequencer.cpp](communities/engine_core_sequencer_cpp.md) |
| `CaptureTap::take(q15 *dst, uint32_t max)` | engine/sampler/capture.cpp:94 | [engine/sampler/capture.cpp](communities/engine_sampler_capture_cpp.md) |
| `tapTick()` | simulator/sim_window_hwv2.cpp:263 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `taskENTER_CRITICAL(portMUX_TYPE* mux)` | simulator/hal/freertos/task.h:66 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `taskEXIT_CRITICAL(portMUX_TYPE* mux)` | simulator/hal/freertos/task.h:67 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `taskYIELD()` | simulator/hal/freertos/task.h:54 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `tcaReadReg(uint8_t reg)` | src/keyboard.cpp:44 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `tcaWriteReg(uint8_t reg, uint8_t val)` | src/keyboard.cpp:57 | [src/keyboard.cpp](communities/src_keyboard_cpp.md) |
| `temperatureRead()` | simulator/hal/Arduino.h:167 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `WaveTerrainEngine::Terrain(float x, float y, int terrain_index)` | engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp:128 | [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](communities/engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) |
| `TerrainLookup(float x, float y, const int8_t* terrain)` | engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp:53 | [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](communities/engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) |
| `TerrainLookupWT(float x, float y, int bank)` | engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp:93 | [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](communities/engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) |
| `test_leds()` | simulator/sim_leds.cpp:37 | [simulator/sim_leds.cpp](communities/simulator_sim_leds_cpp.md) |
| `test_leds()` | src/Leds.cpp:20 | [src/Leds.cpp](communities/src_Leds_cpp.md) |
| `texOf(const std::string& n)` | simulator/sim_window_hwv2.cpp:69 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `thHero(const char* alt, int x, int y, bool left, bool step)` | src/theme_sprites.inc:89 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `thModeIcon(MenuItem it, int cx, int cy)` | src/theme_sprites.inc:75 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `threadStarted(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user)` | simulator/audio_out_web.c:79 | [simulator/audio_out_web.c](communities/simulator_audio_out_web_c.md) |
| `thSpr(const char* name, int x, int y, bool flip = false)` | src/theme_sprites.inc:50 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `thSprC(const char* name, int cx, int cy, bool flip = false)` | src/theme_sprites.inc:66 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `thSprFeet(const char* name, int fx, int fy, bool flip = false)` | src/theme_sprites.inc:70 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `thSprFind(const char* name)` | src/theme_sprites.inc:38 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `thSpritesLoad(const char* dir)` | src/theme_sprites.inc:15 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `thTabIcon(int tab, int cx, int cy)` | src/theme_sprites.inc:80 | [src/theme_sprites.inc](communities/src_theme_sprites_inc.md) |
| `tick0()` | src/cpu_probe.cpp:28 | [src/cpu_probe.cpp](communities/src_cpu_probe_cpp.md) |
| `tick1()` | src/cpu_probe.cpp:29 | [src/cpu_probe.cpp](communities/src_cpu_probe_cpp.md) |
| `time_at(int i)` | ritual/core/dx7.c:164 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `time_pos(uint32_t t)` | ritual/core/dx7.c:167 | [ritual/core/dx7.c](communities/ritual_core_dx7_c.md) |
| `to15(q31 x)` | engine/dsp/q.h:60 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `to31(q15 x)` | engine/dsp/q.h:58 | [engine/dsp/q.h](communities/engine_dsp_q_h.md) |
| `Engine::transport_block(q15 *l, q15 *r)` | engine/core/engine.cpp:391 | [engine/core/engine.cpp](communities/engine_core_engine_cpp.md) |
| `trCmpN(const char* a, const char* key, int n)` | src/main.cpp:3008 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `triggerPad(int pad, float vel)` | src/audio_engine.cpp:1546 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `triggerPadTuned(int padBlobIdx, float vel, int32_t tuneOffsetSemis, float...)` | src/audio_engine.cpp:1633 | [src/audio_engine.cpp](communities/src_audio_engine_cpp.md) |
| `trio_blep(int32_t j, int32_t x, int32_t g, int32_t *cr)` | felucca/src/eng_trio.c:68 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trio_frac(uint32_t past, uint32_t inc)` | felucca/src/eng_trio.c:76 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trio_inc(int32_t pitch16, int32_t semi, int32_t ct, int32_t fine)` | felucca/src/eng_trio.c:247 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trio_naive(uint32_t w, uint32_t ph, const trio_pw_t *q)` | felucca/src/eng_trio.c:101 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trio_note_on(track_t *t, voice_t *v)` | felucca/src/eng_trio.c:252 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trio_ps(uint32_t ph, const trio_pw_t *q)` | felucca/src/eng_trio.c:95 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trio_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` | felucca/src/eng_trio.c:267 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trio_st(uint32_t ph)` | felucca/src/eng_trio.c:94 | [felucca/src/eng_trio.c](communities/felucca_src_eng_trio_c.md) |
| `trUp(char c)` | src/main.cpp:3006 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `trWord(const char* w, int n)` | src/main.cpp:3016 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `trWordCh(char c)` | src/main.cpp:3007 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `tsvf_lp(const tsvf_t *c, int32_t in, int32_t *ic1, int32_t *ic2)` | felucca/src/dsp.c:164 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `tToFreq(float t)` | simulator/sim_eq.cpp:118 | [simulator/sim_eq.cpp](communities/simulator_sim_eq_cpp.md) |
| `twinVoiceFromPot(float v)` | src/main.cpp:8291 | [src/main.cpp § MERGED TWIN MODES (NOOB, OMNI, X0X)](communities/src_main_cpp_MERGED_TWIN_MODES_NOOB_OMNI_X0X.md) |
| `type_of()` | engine/modules/mi_osc.cpp:236 | [engine/modules/mi_osc.cpp](communities/engine_modules_mi_osc_cpp.md) |
| `u8x8_byte_null(u8x8_t*, uint8_t, uint8_t, void*)` | simulator/hal/U8g2lib.h:13 | [simulator/hal/U8g2lib.h](communities/simulator_hal_U8g2lib_h.md) |
| `u8x8_byte_null_lbl(u8x8_t*, uint8_t, uint8_t, void*)` | simulator/sim_window.cpp:316 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `u8x8_gpio_delay_null(u8x8_t*, uint8_t, uint8_t, void*)` | simulator/hal/U8g2lib.h:15 | [simulator/hal/U8g2lib.h](communities/simulator_hal_U8g2lib_h.md) |
| `u8x8_gpio_delay_null_lbl(u8x8_t*, uint8_t, uint8_t, void*)` | simulator/sim_window.cpp:317 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `uiGame()` | src/main.cpp:3155 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `uiGameAny()` | src/main.cpp:3157 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `uiIndus()` | src/main.cpp:3156 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `uiRowNav()` | src/main.cpp:3158 | [src/main.cpp § LANGUAGE](communities/src_main_cpp_LANGUAGE.md) |
| `ulTaskNotifyTake(int clearOnExit, uint32_t ticksToWait)` | simulator/hal/freertos/task.h:106 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `unit_of(const rack_t *r, int slot)` | ritual/core/rack.c:841 | [ritual/core/rack.c](communities/ritual_core_rack_c.md) |
| `SampleBank::unload(int id)` | engine/sampler/sample_bank.cpp:124 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |
| `updateJoyFromKeys()` | simulator/sim_window.cpp:170 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `updateLedsAndShow()` | src/main.cpp:14316 | [src/main.cpp § LED UPDATE TASK](communities/src_main_cpp_LED_UPDATE_TASK.md) |
| `updateScreen()` | simulator/sim_window_hwv2.cpp:163 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `updateSimCtrlLabels(AppMode m)` | src/main.cpp:7365 | [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](communities/src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) |
| `usbAudioCardBegin()` | src/audio_engine.cpp:5426 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `usbAudioCardBegin()` | src/audio_engine.cpp:5439 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `usbAudioCardOnEvent(void *arg, esp_event_base_t base, int32_t id, void *data)` | src/audio_engine.cpp:5416 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `usbAudioCardTick(const int16_t *stereoBlock, int frames)` | src/audio_engine.cpp:5431 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `usbAudioCardTick(const int16_t *stereoBlock, int frames)` | src/audio_engine.cpp:5440 | [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](communities/src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) |
| `usbMscBeginEnter()` | src/main.cpp:6120 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `usbMscExit()` | src/main.cpp:6167 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `usbMscLogFail(const char* op, uint32_t lba, uint32_t off, uint32_t len,...)` | src/main.cpp:1268 | [src/main.cpp § USB MASS STORAGE STATE (MODE_USB)](communities/src_main_cpp_USB_MASS_STORAGE_STATE_MODE_USB.md) |
| `usbMscPoll()` | src/main.cpp:6129 | [src/main.cpp § SAMPLE BROWSER](communities/src_main_cpp_SAMPLE_BROWSER.md) |
| `usbMscRawRead(uint8_t* b, uint32_t sec)` | src/main.cpp:1264 | [src/main.cpp § USB MASS STORAGE STATE (MODE_USB)](communities/src_main_cpp_USB_MASS_STORAGE_STATE_MODE_USB.md) |
| `usbMscRead(uint32_t lba, uint32_t offset, void *buffer, uint32_t buf...)` | src/main.cpp:1279 | [src/main.cpp § USB MASS STORAGE STATE (MODE_USB)](communities/src_main_cpp_USB_MASS_STORAGE_STATE_MODE_USB.md) |
| `usbMscStartStop(uint8_t power_condition, bool start, bool load_eject)` | src/main.cpp:1337 | [src/main.cpp § USB MASS STORAGE STATE (MODE_USB)](communities/src_main_cpp_USB_MASS_STORAGE_STATE_MODE_USB.md) |
| `usbMscWrite(uint32_t lba, uint32_t offset, uint8_t *buffer, uint32_t ...)` | src/main.cpp:1314 | [src/main.cpp § USB MASS STORAGE STATE (MODE_USB)](communities/src_main_cpp_USB_MASS_STORAGE_STATE_MODE_USB.md) |
| `uxQueueMessagesWaiting(QueueHandle_t q)` | simulator/hal/freertos/queue.h:97 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `uxQueueSpacesAvailable(QueueHandle_t q)` | simulator/hal/freertos/queue.h:104 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `uxTaskGetStackHighWaterMark(TaskHandle_t)` | simulator/hal/freertos/task.h:42 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `va_done(track_t *t, voice_t *v)` | src/baud_va.inc:58 | [src/baud_va.inc](communities/src_baud_va_inc.md) |
| `va_note_on(track_t *t, voice_t *v)` | src/baud_va.inc:40 | [src/baud_va.inc](communities/src_baud_va_inc.md) |
| `va_rate_ms(int r)` | src/baud_va.inc:33 | [src/baud_va.inc](communities/src_baud_va_inc.md) |
| `va_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` | src/baud_va.inc:71 | [src/baud_va.inc](communities/src_baud_va_inc.md) |
| `va_wave(uint32_t ph, uint32_t inc, uint32_t pw)` | src/baud_va.inc:61 | [src/baud_va.inc](communities/src_baud_va_inc.md) |
| `voice_amp(int32_t s, const vmod_t *m, uint32_t i)` | felucca/src/dsp.c:189 | [felucca/src/dsp.c](communities/felucca_src_dsp_c.md) |
| `voice_release(voice_t *v)` | src/felucca_host.c:366 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `voice_start(voice_t *v, uint8_t note, uint8_t vel)` | src/felucca_host.c:275 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `voices_clear(void)` | src/felucca_host.c:160 | [src/felucca_host.c](communities/src_felucca_host_c.md) |
| `volPotTick()` | src/main.cpp:7489 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `volTarget()` | src/main.cpp:7460 | [src/main.cpp § GLOBAL / LOCAL VOLUME](communities/src_main_cpp_GLOBAL_LOCAL_VOLUME.md) |
| `vQueueDelete(QueueHandle_t q)` | simulator/hal/freertos/queue.h:111 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `vSemaphoreDelete(SemaphoreHandle_t s)` | simulator/hal/freertos/semphr.h:79 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `vTaskDelay(uint32_t ticks)` | simulator/hal/freertos/task.h:43 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `vTaskDelayUntil(uint32_t* prev, uint32_t inc)` | simulator/hal/freertos/task.h:44 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `vTaskDelete(TaskHandle_t)` | simulator/hal/freertos/task.h:48 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `waveMark(bool hw, int x, int y, int h, uint8_t col, bool dotted = ...)` | src/main.cpp:11182 | [src/main.cpp § DISPLAY](communities/src_main_cpp_DISPLAY.md) |
| `wavHeader(FILE* f, uint32_t frames)` | simulator/sim_test.cpp:257 | [simulator/sim_test.cpp](communities/simulator_sim_test_cpp.md) |
| `wavStop()` | simulator/sim_test.cpp:267 | [simulator/sim_test.cpp](communities/simulator_sim_test_cpp.md) |
| `wheel(int x, int y, int d)` | simulator/sim_window_hwv2.cpp:283 | [simulator/sim_window_hwv2.cpp](communities/simulator_sim_window_hwv2_cpp.md) |
| `wheel_block(track_t *t)` | felucca/src/eng_wheel.c:131 | [felucca/src/eng_wheel.c](communities/felucca_src_eng_wheel_c.md) |
| `wheel_note_on(track_t *t, voice_t *v)` | felucca/src/eng_wheel.c:180 | [felucca/src/eng_wheel.c](communities/felucca_src_eng_wheel_c.md) |
| `wheel_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` | felucca/src/eng_wheel.c:199 | [felucca/src/eng_wheel.c](communities/felucca_src_eng_wheel_c.md) |
| `window(int tx, int ty, int count)` | src/hwv2/display_hwv2.cpp:53 | [src/hwv2/display_hwv2.cpp](communities/src_hwv2_display_hwv2_cpp.md) |
| `windowToLogical(int wx, int wy, int* lx, int* ly)` | simulator/sim_window.cpp:724 | [simulator/sim_window.cpp](communities/simulator_sim_window_cpp.md) |
| `winOpenDebugConsole()` | simulator/sim_main.cpp:77 | [simulator/sim_main.cpp](communities/simulator_sim_main_cpp.md) |
| `Processor::work_bytes(ProcOp op, bool with_fast)` | engine/offline/process.cpp:102 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `wrap_position(int64_t &pos_q32, int &dir, const LoopInfo &loop, uint32_...)` | engine/sampler/stream.h:162 | [engine/sampler/stream.h](communities/engine_sampler_stream_h.md) |
| `SmpLiveWriter::write(const int16_t* s, int n)` | src/smp_import.cpp:573 | [src/smp_import.cpp](communities/src_smp_import_cpp.md) |
| `Processor::ws_hop(FrameReader &r)` | engine/offline/process.cpp:163 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `Processor::ws_search()` | engine/offline/process.cpp:143 | [engine/offline/process.cpp](communities/engine_offline_process_cpp.md) |
| `wt_osc(uint32_t ph, uint32_t pw_off, const int16_t *tab)` | engine/dsp/wavetables.h:49 | [engine/dsp/wavetables.h](communities/engine_dsp_wavetables_h.md) |
| `wt_osc_any(int wave, bool mip, uint32_t ph, uint32_t pw_off, const i...)` | engine/dsp/wavetables.h:66 | [engine/dsp/wavetables.h](communities/engine_dsp_wavetables_h.md) |
| `wt_table(int wave, uint32_t inc)` | engine/dsp/wavetables.h:46 | [engine/dsp/wavetables.h](communities/engine_dsp_wavetables_h.md) |
| `xfB1()` | src/modes/transfer.inc:41 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfBigAlloc(size_t n)` | src/xfer_card.inc:38 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfBigFree(void* p)` | src/xfer_card.inc:39 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfButton(uint8_t btn, bool pressed)` | src/modes/transfer.inc:42 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfDlClose(bool ok)` | src/xfer_card.inc:187 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfDlOpen(const char* path, uint32_t* size)` | src/xfer_card.inc:170 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfDlRead(void* buf, size_t n)` | src/xfer_card.inc:180 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfDraw(char* buf, size_t bufN)` | src/modes/transfer.inc:61 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfDrawPage()` | src/xfer_card.inc:240 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfEnter(uint8_t prev)` | src/modes/transfer.inc:18 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfEnter(uint8_t prev)` | src/modes/transfer.inc:38 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfExit(uint8_t next)` | src/modes/transfer.inc:40 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfJsonStr(char* out, size_t cap, size_t k, const char* s)` | src/xfer_card.inc:51 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfKey(uint8_t row, uint8_t col, bool pressed)` | src/modes/transfer.inc:48 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfLabels()` | src/modes/transfer.inc:51 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfLeds()` | src/modes/transfer.inc:52 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfListJson(const char* dir, char* out, size_t cap)` | src/xfer_card.inc:63 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfMkdir(const char* path)` | src/xfer_card.inc:208 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfModeBtn(int i, char* lbl, size_t n, bool act)` | src/modes/transfer.inc:43 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfPathOk(const char* p)` | src/xfer_card.inc:45 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfPots()` | src/modes/transfer.inc:49 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfRemove(const char* path)` | src/xfer_card.inc:195 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfSetName(char* dst, size_t n, const char* path)` | src/xfer_card.inc:41 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfSize(char* b, size_t n, uint32_t v)` | src/xfer_card.inc:235 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfStart()` | src/xfer_card.inc:215 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfStop()` | src/xfer_card.inc:229 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfTick()` | src/modes/transfer.inc:50 | [src/modes/transfer.inc](communities/src_modes_transfer_inc.md) |
| `xfUpBegin(const char* path, uint32_t total)` | src/xfer_card.inc:132 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfUpEnd(bool ok)` | src/xfer_card.inc:152 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfUpWrite(const void* buf, size_t n)` | src/xfer_card.inc:145 | [src/xfer_card.inc](communities/src_xfer_card_inc.md) |
| `xfWifiClients()` | src/hwv2/wifi_xfer.cpp:19 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `xfWifiError()` | src/hwv2/wifi_xfer.cpp:18 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `xfWifiScanPrint()` | src/hwv2/wifi_xfer.cpp:232 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `xfWifiStart(char* ssid, size_t ssidN, char* pass, size_t passN, char*...)` | src/hwv2/wifi_xfer.cpp:186 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `xfWifiStop()` | src/hwv2/wifi_xfer.cpp:241 | [src/hwv2/wifi_xfer.cpp](communities/src_hwv2_wifi_xfer_cpp.md) |
| `xQueueCreate(size_t length, size_t itemSize)` | simulator/hal/freertos/queue.h:25 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `xQueueReceive(QueueHandle_t q, void* item, uint32_t wait)` | simulator/hal/freertos/queue.h:66 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `xQueueReceiveFromISR(QueueHandle_t q, void* item, int* wake)` | simulator/hal/freertos/queue.h:92 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `xQueueReset(QueueHandle_t q)` | simulator/hal/freertos/queue.h:123 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `xQueueSend(QueueHandle_t q, const void* item, uint32_t wait)` | simulator/hal/freertos/queue.h:36 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `xQueueSendToBack(QueueHandle_t q, const void* item, uint32_t wait)` | simulator/hal/freertos/queue.h:119 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `xQueueSendToFront(QueueHandle_t q, const void* item, uint32_t wait)` | simulator/hal/freertos/queue.h:51 | [simulator/hal/freertos/queue.h](communities/simulator_hal_freertos_queue_h.md) |
| `xSemaphoreCreateBinary()` | simulator/hal/freertos/semphr.h:26 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `xSemaphoreCreateCounting(int maxCount, int initCount)` | simulator/hal/freertos/semphr.h:34 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `xSemaphoreCreateMutex()` | simulator/hal/freertos/semphr.h:18 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `xSemaphoreGive(SemaphoreHandle_t s)` | simulator/hal/freertos/semphr.h:62 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `xSemaphoreGiveFromISR(SemaphoreHandle_t s, int*)` | simulator/hal/freertos/semphr.h:72 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `xSemaphoreTake(SemaphoreHandle_t s, uint32_t wait)` | simulator/hal/freertos/semphr.h:42 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `xSemaphoreTakeFromISR(SemaphoreHandle_t s, int*)` | simulator/hal/freertos/semphr.h:75 | [simulator/hal/freertos/semphr.h](communities/simulator_hal_freertos_semphr_h.md) |
| `xTaskGetTickCount()` | simulator/hal/freertos/task.h:49 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `xTaskNotifyGive(TaskHandle_t h)` | simulator/hal/freertos/task.h:97 | [simulator/hal/freertos/task.h](communities/simulator_hal_freertos_task_h.md) |
| `yield()` | simulator/hal/Arduino.h:120 | [simulator/hal/Arduino.h](communities/simulator_hal_Arduino_h.md) |
| `SampleBank::zero_near(int id, uint32_t frame, int dir)` | engine/sampler/sample_bank.cpp:559 | [engine/sampler/sample_bank.cpp](communities/engine_sampler_sample_bank_cpp.md) |

# src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)

src/audio_engine.cpp, lines 3392-3625, 28 functions.

> The owner: "remplacer FM2 par le mode DX7, qui serait très similaire à FM1, mais avec les instruments de DX7". FM2 keeps its mode, patterns, track and bus (MIX_FM2); its part (kFeDxPart) plays the RACK's DX7 voice (T_DX7, the 128 factory patches of ritual/core/dx7_factory.c) on a small engine of its own: NOTE -> DX7 -> VOICE OUT, rendered only while it sounds. K1-K4: ALGO (1..32), FDBK (0..99), BRIL (the modulators' levels -30..+30, the carriers kept: dx7_carrier_mask()), REL (the release's times x 10..400 %); the patch is converted again and posted whole (set_blob) at each change.

Calls into: [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](./src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) (7), [src/felucca_host.c](./src_felucca_host_c.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [engine/modules/dx7_voice.cpp](./engine_modules_dx7_voice_cpp.md) (1), [ritual/platform/engine/dx7_convert.cpp](./ritual_platform_engine_dx7_convert_cpp.md) (1)

Called from: [src/modes/gene.inc](./src_modes_gene_inc.md) (19), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (16), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (11), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (7), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (4), [src/project.inc](./src_project_inc.md) (4), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (4), [src/audio_engine.h](./src_audio_engine_h.md) (3), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3392 | `dxEngineInit()` | audioInit(), the arena held |  |
| 3394 | `buildDxGraph(GraphDesc &g, const Registry &reg)` |  |  |
| 3413 | `dxSendPatch()` | g_dxCtl held. | dx7_carrier_mask, dx7_convert, set_blob, set_param |
| 3433 | `dxLoad(int inst)` |  | dxSendPatch |
| 3444 | `dxKnob(int k, int v)` |  | dxSendPatch |
| 3452 | `dxNoteOn(uint8_t note, int vel)` |  | note_on |
| 3458 | `dxNoteOff(uint8_t note)` |  | load, millis, note_off |
| 3466 | `dxAllOff()` |  | all_notes_off, millis |
| 3473 | `dxJoy(float x)` | X bends +-1 semitone (posted only when it moves; +-2 until 2026-12-18) | set_param |
| 3482 | `audioDxCount()` |  |  |
| 3483 | `audioDxName(int i)` |  |  |
| 3484 | `audioDxAlgo(int i)` |  |  |
| 3485 | `audioDxKnobLabel(int k)` |  |  |
| 3488 | `audioDxVoiceMax(int n)` |  | set_voice_mode |
| 3495 | `audioDxVoicesActive()` |  | active_voices |
| 3496 | `audioDxVoiceCap()` |  |  |
| 3497 | `audioDxKnobRange(int k, int *mn, int *mx)` |  |  |
| 3498 | `audioDxFind(const char *name)` |  |  |
| 3503 | `audioFeOpen(bool open)` |  | dxAllOff, fePush |
| 3509 | `fePart(int part)` | part 2 = RACK's F1 module (2026-12-11): the host's part 1, free since FM2 plays the DX7 (kFeDxPart) |  |
| 3510 | `audioFeLoad(int inst, bool hold, int part)` |  | dxLoad, fePart, fePush, fe_inst_engine, fe_inst_gain, fe_inst_knob |
| 3518 | `audioFeNoteOn(uint8_t note, float vel, int part)` |  | dxNoteOn, fePart, fePush |
| 3523 | `audioFeNoteOff(uint8_t note, int part)` |  | dxNoteOff, fePart, fePush |
| 3524 | `audioFeAllOff(int part)` | part -1: both | dxAllOff, fePart, fePush |
| 3532 | `audioFeKnob(int k, int value, int part)` | The knobs as the UI last set them: the loaded instrument's own values from audioFeLoad() on, then each audioFeKnob(). | dxKnob, fePart, fePush |
| 3540 | `audioFeKnobsPlay(const int v[4], bool on, int part)` | RAND (main.cpp's FX library, 2026-12-19): the part plays these K1-K4 values (each in its knob's range) instead of the knobs', the knobs' values kept (audioFe... | dxSendPatch, fePart, fePush |
| 3552 | `audioFeKnobValue(int k, int part)` |  | fePart |
| 3558 | `audioFeJoy(float x, float y, int part)` | The joystick alone in FM1 (SAMPLER_PLAN.md step 1): X bends +-2 semitones, Y up opens the filter, down closes it (+-40 knob steps; | dxJoy, fePart |

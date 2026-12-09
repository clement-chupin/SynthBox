# simulator/audio_out_web.c

simulator/audio_out_web.c, lines 34-111, 10 functions.

> audio_out_web.c — the audio output of the HWV2 web build (web/grvmini/, 2026-12-08): the engine's HAL (engine/hal/hal_audio_out.h) on Emscripten's Wasm Audio Worklet. Not miniaudio's: that one must open its device on the browser's main thread and wait there for it (ASYNCIFY), but this build runs setup() on a pthread, as the desktop does. Here audio_out_start() only asks the main thread to create the AudioContext (always 44.1 kHz) and the worklet; the worklet's process() pulls 64-frame blocks from the app's render function at the engine's rate and resamples them to the context's (linear; ECO's 32 kHz switch is just a new ratio). The browsers start the sound only after a gesture: the page calls grvAudioResume() (Module._grvAudioResume) on a touch / key.

Calls into: [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 34 | `grvAudioBlocks(void)` |  |  |
| 36 | `nextFrame(float* l, float* r)` |  | process |
| 69 | `nodeCreated(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user)` |  |  |
| 79 | `threadStarted(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user)` |  |  |
| 86 | `startOnMain(void)` |  |  |
| 92 | `grvAudioResume(void)` |  |  |
| 96 | `audio_out_start(audio_render_fn render, int sample_rate)` |  |  |
| 105 | `audio_out_stop(void)` |  |  |
| 108 | `audio_out_set_rate(int sample_rate)` | GrvEP-fusion: ECO's rate changed at run time: only the resampler's ratio changes (the context stays at 44.1 kHz) |  |
| 110 | `audio_out_set_report(audio_report_fn report)` |  |  |

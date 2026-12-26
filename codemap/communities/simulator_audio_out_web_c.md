# simulator/audio_out_web.c

simulator/audio_out_web.c, lines 40-158, 14 functions.

> audio_out_web.c — the audio output of the HWV2 web build (web/grvmini/, 2026-12-08): the engine's HAL (engine/hal/hal_audio_out.h) on Emscripten's Wasm Audio Worklet. Not miniaudio's: that one must open its device on the browser's main thread and wait there for it (ASYNCIFY), but this build runs setup() on a pthread, as the desktop does. Here audio_out_start() only asks the main thread to create the AudioContext (always 44.1 kHz) and the worklet; the worklet's process() pulls 64-frame blocks from the app's render function at the engine's rate and resamples them to the context's (linear; ECO's 32 kHz switch is just a new ratio). The browsers start the sound only after a gesture: the page calls grvAudioResume() (Module._grvAudioResume) on a touch / key. The microphone (2026-12-25, the owner: "pour le site web accessible via téléphone/tablette, on puisse enregistrer et utiliser le micro"...

Calls into: [src/modes/micro.inc](./src_modes_micro_inc.md) (1), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 40 | `grvMicSet(int on)` |  |  |
| 42 | `grvMicLevel(void)` |  |  |
| 50 | `micPush(const AudioSampleFrame* in, int n)` |  |  |
| 56 | `micBlock(void)` |  | audioInputBlock, simPgaDbGet |
| 77 | `grvAudioBlocks(void)` |  |  |
| 79 | `nextFrame(float* l, float* r)` |  | micBlock, micPush, process |
| 114 | `nodeCreated(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user)` |  |  |
| 126 | `threadStarted(EMSCRIPTEN_WEBAUDIO_T ctx, bool ok, void* user)` |  |  |
| 133 | `startOnMain(void)` |  |  |
| 139 | `grvAudioResume(void)` |  |  |
| 143 | `audio_out_start(audio_render_fn render, int sample_rate)` |  |  |
| 152 | `audio_out_stop(void)` |  |  |
| 155 | `audio_out_set_rate(int sample_rate)` | GrvEP-fusion: ECO's rate changed at run time: only the resampler's ratio changes (the context stays at 44.1 kHz) |  |
| 157 | `audio_out_set_report(audio_report_fn report)` |  |  |

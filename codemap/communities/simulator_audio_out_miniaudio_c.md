# simulator/audio_out_miniaudio.c

simulator/audio_out_miniaudio.c, lines 45-126, 6 functions.

> The audio output of every non-ESP32 target — desktop simulator (Linux/Windows), Android, Web — implementing the engine's own HAL (engine/hal/hal_audio_out.h): miniaudio pulls stereo 16-bit blocks from the app's render function on its audio thread (on the Web, miniaudio's Web Audio backend; the AudioContext unlocks on the page's first gesture). Replaces AMY's libminiaudio-audio.c (structure/MIGRATION_PLAN.md, phase C). The ESP32's counterpart is src/audio_out_esp32.cpp (I2S). miniaudio (public domain / MIT-0, David Reid): simulator/third_party/miniaudio/.

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 45 | `simWantInput(void)` |  |  |
| 56 | `data_callback(ma_device *dev, void *out, const void *in, ma_uint32 frames)` |  | audioInputBlock |
| 73 | `audio_out_start(audio_render_fn render, int sample_rate)` |  | simWantInput |
| 110 | `audio_out_stop(void)` |  |  |
| 117 | `audio_out_set_rate(int sample_rate)` |  | audio_out_start, audio_out_stop |
| 125 | `audio_out_set_report(audio_report_fn report)` | No per-block statistics on these targets (the desktop has the headroom; |  |

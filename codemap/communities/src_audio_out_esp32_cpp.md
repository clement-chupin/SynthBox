# src/audio_out_esp32.cpp

src/audio_out_esp32.cpp, lines 37-153, 7 functions.

> The ESP32-S3's audio output (engine/hal/hal_audio_out.h): a task of its own on core 1 asks the app for sound and streams it to the PCM5102A I2S DAC. Replaces AMY's i2s.c (structure/MIGRATION_PLAN.md, phase C). Ported from sevenist's SevenistSynth_RitualMachine, framework/boards/hwv1/audio_out_esp32.cpp (same board: BCLK 9, LRC 7, DOUT 8, no MCLK). Kept: the dedicated task on core 1 above everything else, 64-frame writes paced by the DMA ring, the render statistics. Left out: the loudspeaker level / shutdown pin (that board documents GPIO 5 as an LM4871, active low;

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (2), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 37 | `dma_underrun_cb(i2s_chan_handle_t, i2s_event_data_t *, void *)` |  |  |
| 39 | `audio_task_main(void *)` |  | audioInputBlock, micros, millis |
| 92 | `audio_out_peak()` | The output's peak (0..32767) since the last call: HWV2's VU meter. |  |
| 94 | `audio_out_set_report(audio_report_fn report)` |  |  |
| 96 | `audio_out_start(audio_render_fn render, int sample_rate)` |  | codec_es8388_start, heap_caps_get_free_size, heap_caps_get_largest_free_block |
| 141 | `audio_out_set_rate(int sample_rate)` |  | vTaskDelay |
| 147 | `audio_out_stop(void)` |  | vTaskDelete |

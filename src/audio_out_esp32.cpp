// The ESP32-S3's audio output (engine/hal/hal_audio_out.h): a task of its own on core 1 asks
// the app for sound and streams it to the PCM5102A I2S DAC. Replaces AMY's i2s.c
// (structure/MIGRATION_PLAN.md, phase C).
//
// Ported from sevenist's SevenistSynth_RitualMachine, framework/boards/hwv1/audio_out_esp32.cpp
// (same board: BCLK 9, LRC 7, DOUT 8, no MCLK). Kept: the dedicated task on core 1 above
// everything else, 64-frame writes paced by the DMA ring, the render statistics. Left out: the
// loudspeaker level / shutdown pin (that board documents GPIO 5 as an LM4871, active low;
// GrvEP's HWConfig.h as a MAX98357A, active high — GrvEP never drives it, nor does this file),
// the closed-at-startup gate (his UI's loading screen), the test tone and the output trim.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <Arduino.h>
#include <driver/i2s_std.h>
#include <esp_heap_caps.h>
#include "HWConfig.h"
#include "engine/hal/hal_audio_out.h"

namespace {
constexpr int kFrames = 64;                 // frames per I2S write (the engine renders its own block size inside)

i2s_chan_handle_t tx = nullptr;
TaskHandle_t      audio_task = nullptr;
audio_render_fn   g_render = nullptr;
int               g_rate = 0;
audio_report_fn   g_report = nullptr;
volatile uint32_t g_dma_underruns = 0;      // the DMA ring ran empty and re-sent old data: an audible dropout
bool IRAM_ATTR dma_underrun_cb(i2s_chan_handle_t, i2s_event_data_t *, void *) { g_dma_underruns = g_dma_underruns + 1; return false; }

void audio_task_main(void *) {
    static int16_t buf[kFrames * 2];
    uint32_t t_report = millis(), blocks = 0, worst = 0, total = 0, late = 0;
    const uint32_t budget_us = (uint32_t)(1000000ull * kFrames / g_rate);
    for (;;) {
        const uint32_t t0 = micros();
        g_render(buf, kFrames);
        const uint32_t dt = micros() - t0;
        total += dt; blocks++;
        if (dt > worst) worst = dt;
        if (dt > budget_us) late++;
        size_t written = 0;
        i2s_channel_write(tx, buf, sizeof buf, &written, portMAX_DELAY);   // blocks until the DMA ring has room: paces the task
        if (millis() - t_report >= 1000) {
            if (g_report) {
                const audio_out_stats_t s = {blocks, late, total / blocks, worst, budget_us, (uint32_t)kFrames, g_dma_underruns};
                g_report(&s);
            }
            g_dma_underruns = 0;
            t_report = millis(); blocks = worst = total = late = 0;
        }
    }
}
}  // namespace

extern "C" void audio_out_set_report(audio_report_fn report) { g_report = report; }

extern "C" bool audio_out_start(audio_render_fn render, int sample_rate) {
    if (!render || sample_rate <= 0 || audio_task) return false;
    g_render = render;
    g_rate = sample_rate;
    i2s_chan_config_t chan = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    chan.dma_desc_num = 6;
    chan.dma_frame_num = kFrames;
    if (i2s_new_channel(&chan, &tx, nullptr) != ESP_OK) { Serial.println("[AUDIO] i2s_new_channel failed"); return false; }
    i2s_event_callbacks_t cbs = {};
    cbs.on_send_q_ovf = dma_underrun_cb;
    i2s_channel_register_event_callback(tx, &cbs, nullptr);
    i2s_std_config_t cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(static_cast<uint32_t>(sample_rate)),
        .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {.mclk = I2S_GPIO_UNUSED, .bclk = I2S_BCK, .ws = I2S_LRCK, .dout = I2S_DOUT, .din = I2S_GPIO_UNUSED,
                     .invert_flags = {false, false, false}},
    };
    i2s_channel_init_std_mode(tx, &cfg);
    i2s_channel_enable(tx);
    // Core 1 belongs to the audio task above everything else (a missed buffer is a click); loop() runs there too, below it.
    const bool ok = xTaskCreatePinnedToCore(audio_task_main, "audio", 8192, nullptr, configMAX_PRIORITIES - 2, &audio_task, 1) == pdPASS;
    Serial.printf("[AUDIO] I2S %s; internal free %u (largest block %u)\n", ok ? "running" : "TASK FAILED",
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
    return ok;
}

extern "C" void audio_out_stop(void) {
    if (audio_task) { vTaskDelete(audio_task); audio_task = nullptr; }
    if (tx) { i2s_channel_disable(tx); i2s_del_channel(tx); tx = nullptr; }
}
#endif

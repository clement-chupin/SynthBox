// The board's hardware under QEMU (env:hwv2-emu, tools/emu.py; emu/README.md). Never part of a firmware that is flashed: the same src/,
// engine/ and FreeRTOS tasks as HWV2, the parts QEMU does not emulate replaced here: the scan task (the key scanner's I2C, the mux's
// ADC), the codec, the I2S output (a ring of 6 x 64 frames drained by the clock, as the DMA's). platformio.ini wraps the drivers the
// rest of the code calls (the TFT's SPI, the LEDs' RMT, TinyUSB, the SDMMC host, the ADC's calibration): __wrap_* below.
#if defined(GRV_EMU) && defined(ESP_PLATFORM)
#include <Arduino.h>
#include <driver/rmt_tx.h>
#include <driver/spi_master.h>
#include <driver/sdmmc_host.h>
#include <esp_heap_caps.h>
#include <esp_task_wdt.h>
#include <esp_timer.h>
#include "HWConfig.h"
#include "board_hwv2.h"
#include "engine/hal/hal_audio_out.h"
#include "keyboard.h"

extern "C" void audioInputBlock(const int16_t *stereo, int frames);

// ---- the drivers QEMU has no device for ----
extern "C" {
uint32_t __wrap_adc_calc_hw_calibration_code(int, int) { return 0; }
esp_err_t __wrap_spi_bus_initialize(spi_host_device_t, const spi_bus_config_t *, spi_dma_chan_t) { return ESP_OK; }
esp_err_t __wrap_spi_bus_add_device(spi_host_device_t, const spi_device_interface_config_t *, spi_device_handle_t *h) { static int dev; *h = (spi_device_handle_t)&dev; return ESP_OK; }
// the TFT: its bytes at 15 MHz, as the DMA (the display task sleeps meanwhile; below a tick: at once)
esp_err_t __wrap_spi_device_transmit(spi_device_handle_t, spi_transaction_t *t) {
    static uint32_t us = 0;
    us += (uint32_t)(t->length / 15u) + 12u;
    if (us >= 1000) { vTaskDelay(us / 1000 / portTICK_PERIOD_MS ? us / 1000 / portTICK_PERIOD_MS : 1); us %= 1000; }
    return ESP_OK;
}
esp_err_t __wrap_sdmmc_host_init(void) { return ESP_ERR_NOT_SUPPORTED; }   // no card
esp_err_t __wrap_tinyusb_init(const void *) { return ESP_OK; }             // no USB device
esp_err_t __wrap_rmt_new_tx_channel(const rmt_tx_channel_config_t *, rmt_channel_handle_t *h) { static int c; *h = (rmt_channel_handle_t)&c; return ESP_OK; }
esp_err_t __wrap_rmt_enable(rmt_channel_handle_t) { return ESP_OK; }
esp_err_t __wrap_rmt_disable(rmt_channel_handle_t) { return ESP_OK; }
esp_err_t __wrap_rmt_transmit(rmt_channel_handle_t, rmt_encoder_handle_t, const void *, size_t, const rmt_transmit_config_t *) { return ESP_OK; }
esp_err_t __wrap_rmt_tx_wait_all_done(rmt_channel_handle_t, int) { vTaskDelay(1); return ESP_OK; }
esp_err_t __wrap_rmt_tx_register_event_callbacks(rmt_channel_handle_t, const rmt_tx_event_callbacks_t *, void *) { return ESP_OK; }
esp_err_t __wrap_rmt_del_channel(rmt_channel_handle_t) { return ESP_OK; }
}

// ---- the codec ----
bool codec_es8388_start(int) { return true; }
void codec_es8388_outputs(bool) {}
void codec_es8388_mute(bool) {}
void codec_es8388_input(int, int) {}
void codec_es8388_dual(int, int) {}

// ---- the inputs: only the test bridge's (kbdInject(), knob, enc...) ----
namespace {
struct Inj { uint8_t r, c; bool down; };
Inj inj[16];
volatile uint8_t injHead = 0, injTail = 0;
volatile uint32_t pollCount = 0;
void scanTask(void *) {
    TickType_t wake = xTaskGetTickCount();
    for (;;) { pollKeyboard(); vTaskDelayUntil(&wake, pdMS_TO_TICKS(5)); }
}
}
void setupKeyboard() {
    static const float kPos[HWV2_KNOBS] = {0.5916f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f, 0.0f};   // VOLUME at 100 %, R1's filter centred, R2 / R3 off
    for (int k = 0; k < HWV2_KNOBS; k++) hwv2InKnob(k, kPos[k]);
    hwv2InJoy(2048, 2048);
    hwv2InBattery(3000, 2400);
    if (xTaskCreatePinnedToCoreWithCaps(scanTask, "kbd", 4096, nullptr, 8, nullptr, 0, MALLOC_CAP_SPIRAM) != pdPASS)
        xTaskCreatePinnedToCore(scanTask, "kbd", 4096, nullptr, 8, nullptr, 0);
}
void pollKeyboard() {
    pollCount = pollCount + 1;
    while (injTail != injHead) {
        const Inj i = inj[injTail];
        injTail = (uint8_t)((injTail + 1) % 16);
        hwv2SetKey(i.r, i.c, i.down);
    }
}
void recoverKeyboard() {}
uint8_t readTcaGpios() { return 0; }
void kbdGetStats(uint32_t &n, uint32_t &maxMs) { n = pollCount; maxMs = 5; pollCount = 0; }
bool kbdInject(uint8_t row, uint8_t col, bool down) {
    const uint8_t next = (uint8_t)((injHead + 1) % 16);
    if (next == injTail || row >= KBD_ROWS || col >= KBD_COLS) return false;
    inj[injHead] = {row, col, down};
    injHead = next;
    return true;
}
void hwv2ScanCost(uint32_t *keys, uint32_t *analog, uint32_t *sens) { *keys = *analog = *sens = 0; }
uint16_t hwv2MuxRaw(int) { return 0; }
uint32_t hwv2ScannerRaw() { return 0; }

// ---- the audio output: audio_out_esp32.cpp's task, its DMA ring by the clock ----
namespace {
constexpr int kFrames = 64, kRing = 6;
TaskHandle_t audio_task = nullptr;
audio_render_fn g_render = nullptr;
int g_rate = 0;
audio_report_fn g_report = nullptr;
volatile int32_t g_peak = 0;
volatile int g_newRate = 0;
void audio_task_main(void *) {
    static int16_t buf[kFrames * 2];
    static int16_t in[kFrames * 2];
    uint32_t t_report = millis(), blocks = 0, worst = 0, total = 0, late = 0, under = 0;
    uint32_t budget_us = (uint32_t)(1000000ull * kFrames / g_rate);
    const bool wdt = esp_task_wdt_add(nullptr) == ESP_OK;
    double played = (double)esp_timer_get_time();       // when the ring runs dry
    for (;;) {
        if (wdt) esp_task_wdt_reset();
        if (g_newRate) {
            g_rate = g_newRate; g_newRate = 0;
            budget_us = (uint32_t)(1000000ull * kFrames / g_rate);
            t_report = millis(); blocks = worst = total = late = 0;
        }
        const uint32_t t0 = micros();
        audioInputBlock(in, kFrames);
        g_render(buf, kFrames);
        const uint32_t dt = micros() - t0;
        int32_t pk = g_peak;
        for (int i = 0; i < kFrames * 2; i += 2) { const int32_t a = buf[i] < 0 ? -buf[i] : buf[i]; if (a > pk) pk = a; }
        g_peak = pk;
        total += dt; blocks++;
        if (dt > worst) worst = dt;
        if (dt > budget_us) late++;
        double now = (double)esp_timer_get_time();
        if (played < now) { under++; played = now; }
        played += 1e6 * kFrames / g_rate;
        while (played - now > (double)budget_us * (kRing - 1)) { vTaskDelay(1); now = (double)esp_timer_get_time(); }
        if (millis() - t_report >= 1000) {
            if (g_report) {
                const audio_out_stats_t s = {blocks, late, total / blocks, worst, budget_us, (uint32_t)kFrames, under};
                g_report(&s);
            }
            t_report = millis(); blocks = worst = total = late = under = 0;
        }
    }
}
}
int audio_out_peak() { const int p = g_peak; g_peak = 0; return p; }
extern "C" void audio_out_set_report(audio_report_fn report) { g_report = report; }
extern "C" bool audio_out_start(audio_render_fn render, int sample_rate) {
    if (!render || sample_rate <= 0 || audio_task) return false;
    g_render = render; g_rate = sample_rate;
    // what the I2S driver takes (2 x 6 DMA buffers of 64 stereo frames and their descriptors), so the heap reads as the board's
    heap_caps_malloc(2 * kRing * (kFrames * 4 + 16) + 700, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
    const bool ok = xTaskCreatePinnedToCore(audio_task_main, "audio", 8192, nullptr, configMAX_PRIORITIES - 2, &audio_task, 1) == pdPASS;
    Serial.printf("[AUDIO] I2S %s; internal free %u (largest block %u)\n", ok ? "running" : "TASK FAILED",
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
    return ok;
}
extern "C" void audio_out_set_rate(int sample_rate) {
    if (!audio_task || sample_rate <= 0 || sample_rate == g_rate) return;
    g_newRate = sample_rate;
    for (int i = 0; i < 100 && g_newRate; i++) vTaskDelay(1);
}
extern "C" void audio_out_stop(void) { if (audio_task) { vTaskDelete(audio_task); audio_task = nullptr; } }
#endif

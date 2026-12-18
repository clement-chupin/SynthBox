// ==================== CRASH LOG (2026-12-17, proposition 13) ====================
// After a reset that was not a power-on (a panic, a watchdog, a brownout), the boot reads the core dump the firmware left in the flash's
// "coredump" partition (GrvEP_16MB.csv; the framework writes it at the panic: CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH, ELF), prints
// its summary on the serial port as "[CRASH] ..." lines, writes it to the card as /CRASH/CRASHnnn.txt (inside SdWriteGuard), shows
// "CRASH PRECEDENT" and keeps one line for DIAG; then erases the dump so it is reported once. The PCs are to be read with
// xtensa-esp32s3-elf-addr2line -e .pio/build/hwv2/firmware.elf ADDR... (the same firmware).
// The bridge's "crashtest" aborts on purpose: that crash is reported on the serial port, never written to the card (the owner's card is
// never written by a test: s_crashTest, in RTC memory that survives the reset).
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include "esp_core_dump.h"
#include "esp_system.h"
RTC_NOINIT_ATTR static uint32_t s_crashTest;   // 0xC4A5E7E5: the bridge asked for this crash
#endif
static char s_crashLine[40] = "";   // DIAG's line: the last crash's reason and task

static const char* crashReasonName(int r) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    switch ((esp_reset_reason_t)r) {
        case ESP_RST_POWERON: return "POWERON";  case ESP_RST_SW: return "SW";          case ESP_RST_PANIC: return "PANIC";
        case ESP_RST_INT_WDT: return "INT_WDT";  case ESP_RST_TASK_WDT: return "TASK_WDT"; case ESP_RST_WDT: return "WDT";
        case ESP_RST_BROWNOUT: return "BROWNOUT"; case ESP_RST_DEEPSLEEP: return "DEEPSLEEP"; case ESP_RST_EXT: return "EXT";
        case ESP_RST_USB: return "USB";          case ESP_RST_JTAG: return "JTAG";      default: return "?";
    }
#else
    (void)r; return "?";
#endif
}

void crashTestAbort() {   // the bridge's "crashtest" (src/hw_test.cpp)
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    s_crashTest = 0xC4A5E7E5u;
    Serial.println("[CRASH] test: abort()"); Serial.flush();
    abort();
#endif
}

static void crashLogBoot() {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    const esp_reset_reason_t rr = esp_reset_reason();
    const bool test = s_crashTest == 0xC4A5E7E5u;
    s_crashTest = 0;
    const bool bad = rr == ESP_RST_PANIC || rr == ESP_RST_INT_WDT || rr == ESP_RST_TASK_WDT || rr == ESP_RST_WDT || rr == ESP_RST_BROWNOUT;
    Serial.printf("[CRASH] reset reason %s\n", crashReasonName(rr));
    if (!bad) return;
    char txt[900]; int k = 0;
    k += snprintf(txt + k, sizeof txt - k, "GRV-mini crash report\nreset reason: %s\n", crashReasonName(rr));
    esp_core_dump_summary_t *sm = (esp_core_dump_summary_t*)heap_caps_malloc(sizeof(esp_core_dump_summary_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    bool dump = false;
    if (sm && esp_core_dump_image_check() == ESP_OK && esp_core_dump_get_summary(sm) == ESP_OK) {
        dump = true;
        k += snprintf(txt + k, sizeof txt - k, "task: %s\npc: 0x%08x\nexccause: %u  excvaddr: 0x%08x\nfirmware sha256: %s\nbacktrace%s:",
                      sm->exc_task, (unsigned)sm->exc_pc, (unsigned)sm->ex_info.exc_cause, (unsigned)sm->ex_info.exc_vaddr,
                      (const char*)sm->app_elf_sha256, sm->exc_bt_info.corrupted ? " (corrupted)" : "");
        for (uint32_t i = 0; i < sm->exc_bt_info.depth && i < 16 && k < (int)sizeof txt - 12; i++) k += snprintf(txt + k, sizeof txt - k, " 0x%08x", (unsigned)sm->exc_bt_info.bt[i]);
        k += snprintf(txt + k, sizeof txt - k, "\n");
        snprintf(s_crashLine, sizeof s_crashLine, "%s %s", crashReasonName(rr), sm->exc_task);
    } else {
        k += snprintf(txt + k, sizeof txt - k, "no core dump (a watchdog or a brownout leaves none)\n");
        snprintf(s_crashLine, sizeof s_crashLine, "%s", crashReasonName(rr));
    }
    if (sm) heap_caps_free(sm);
    // the serial port: every line prefixed
    for (char *p = txt; *p; ) { char *e = strchr(p, '\n'); if (e) *e = 0; Serial.printf("[CRASH] %s\n", p); if (!e) break; *e = '\n'; p = e + 1; }
    bool saved = false;
    if (!test && sdReady) {
        SdWriteGuard g_;
        if (SD.exists("/CRASH") || SD.mkdir("/CRASH")) {
            char path[32];
            for (int n = 1; n < 1000; n++) { snprintf(path, sizeof path, "/CRASH/CRASH%03d.txt", n); if (!SD.exists(path)) break; }
            File f = SD.open(path, FILE_WRITE);
            if (f) { saved = f.write((const uint8_t*)txt, (size_t)k) == (size_t)k; f.close(); }
            Serial.printf("[CRASH] %s %s\n", saved ? "saved to" : "NOT saved to", path);
        }
    } else if (test) Serial.println("[CRASH] (the bridge's test crash: not written to the card)");
    if (dump) esp_core_dump_image_erase();
    bigPopupShow("CRASH PRECEDENT", crashReasonName(rr), saved ? "RAPPORT DANS /CRASH" : (test ? "TEST" : "PAS DE CARTE"));
#endif
}
const char* crashLastLine() { return s_crashLine; }

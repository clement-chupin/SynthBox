// ==================== MODE_XFER ("WIFI"): the card over Wi-Fi, a web page (2026-12-23) ====================
// The owner: "un mode transfert, une page web permettant de recevoir et envoyer des samples". AUTRE tab, HWV2. At its entry the synth
// makes its own Wi-Fi network (src/hwv2/wifi_xfer.cpp: "GRV-mini-XXXX", its password and the page's address on the screen); a phone or a
// computer joins it and opens the page: the card's folders, a file downloaded by a tap, files sent into the folder shown (several at
// once, dragged in), a folder made, a file or an empty folder deleted. Leaving the mode switches the Wi-Fi off (its memory given back).
// B1 Wi-Fi off / on again. On the board the Wi-Fi is a second program in app1 (below, xfEnter()); the card's side (src/xfer_card.inc)
// runs on every target and the simulator tests it through the runner's xf* verbs; the server calls it from its own task, one request at
// a time. Every write inside an SdWriteGuard; a file received is written to
// NAME.part and renamed at its end (a transfer cut leaves no half file).
#include "../xfer_card.inc"

// ---- the mode ----
#if XF_BOARD
// The board: the Wi-Fi is the transfer firmware's, in app1 (xfer/xfer_main.cpp, written with the synth by `pio run -e hwv2 -t upload`
// and in firmware.factory.bin): app1 made the next boot, then a restart. It puts app0 back as the next boot as soon as it starts, and
// restarts into the synth when left. Without a valid image there the mode says so.
#include <esp_ota_ops.h>
static void xfEnter(uint8_t prev) {
    (void)prev;
    s_xf.on = false; s_xf.failed = true;
    const esp_partition_t* app1 = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_1, nullptr);
    esp_app_desc_t d;
    if (!app1 || esp_ota_get_partition_description(app1, &d) != ESP_OK) {
        snprintf(s_xf.err, sizeof s_xf.err, "FIRMWARE WI-FI ABSENT");
        Serial.println("[WIFI] no transfer firmware in app1 (flash with pio run -e hwv2 -t upload, or firmware.factory.bin)");
        return;
    }
    const esp_err_t e = esp_ota_set_boot_partition(app1);
    if (e != ESP_OK) {
        snprintf(s_xf.err, sizeof s_xf.err, "APP1 REFUSE (%d)", (int)e);
        Serial.printf("[WIFI] app1 refused as the next boot: %s\n", esp_err_to_name(e));
        return;
    }
    Serial.println("[WIFI] restarting into the transfer firmware (app1)");
    grvRestart("WIFI", "TRANSFERT...");
}
#else
static void xfEnter(uint8_t prev) { (void)prev; xfStart(); }
#endif
static void xfExit(uint8_t next) { (void)next; xfStop(); }
static void xfB1() { if (s_xf.on) xfStop(); else xfStart(); }
static void xfButton(uint8_t btn, bool pressed) { if (pressed && btn == 0) xfB1(); }
static bool xfModeBtn(int i, char* lbl, size_t n, bool act) {   // HWV2's B1..B3
    if (act && i == 0) xfB1();
    snprintf(lbl, n, "%s", i == 0 ? (s_xf.on ? "COUPER" : "WI-FI") : "-");
    return true;
}
static void xfKey(uint8_t row, uint8_t col, bool pressed) { (void)row; (void)col; (void)pressed; }
static void xfPots() {}
static void xfTick() {}
static CtrlLabels xfLabels() { return {"-", "-", "-", "-", "-", "-", "-", "-", "-"}; }
static void xfLeds() {
    const bool busy = s_xf.curTotal != 0;
    const uint8_t ph = (uint8_t)(millis() / 6);
    for (int r = 0; r < KBD_NOTE_ROWS; r++) for (int c = 0; c < KBD_COLS; c++) {
        const int li = crdToIdx((KBD_ROWS - 1 - r) * KBD_COLS + (KBD_COLS - 1 - c), 0);
        if (li < 0 || li >= NUM_LEDS) continue;
        leds[li] = !s_xf.on ? CRGB(0, 0, 0) : busy ? CHSV((uint8_t)(ph + r * 20 + c * 12), 200, 120) : CRGB(0, 10, 18);
    }
}
static void xfDraw(char* buf, size_t bufN) { (void)buf; (void)bufN; xfDrawPage(); }
// The runner's verbs and metrics (the card's side, as the server calls it)
static char s_xfJson[4096];
int simtXfList(const char* dir) { return xfListJson(dir, s_xfJson, sizeof s_xfJson); }
bool simtXfPut(const char* path, int bytes) {   // a file "received" in 1000-byte pieces (bytes < 0: cut before its end)
    const int n = bytes < 0 ? -bytes : bytes;
    if (!xfUpBegin(path, (uint32_t)n)) return false;
    uint8_t piece[1000];
    bool ok = true;
    for (int k = 0; k < n && ok; k += (int)sizeof piece) {
        const int m = n - k < (int)sizeof piece ? n - k : (int)sizeof piece;
        for (int i = 0; i < m; i++) piece[i] = (uint8_t)(k + i);
        ok = xfUpWrite(piece, (size_t)m);
        if (bytes < 0 && k + m >= n / 2) { ok = false; break; }
    }
    return xfUpEnd(ok && bytes >= 0) && bytes >= 0;
}
int simtXfGet(const char* path) {   // a file "sent": its bytes read, -1 refused
    uint32_t size = 0;
    if (!xfDlOpen(path, &size)) return -1;
    uint8_t b[700];
    int tot = 0, r;
    while ((r = xfDlRead(b, sizeof b)) > 0) tot += r;
    xfDlClose(r == 0);
    return tot;
}
bool simtXfRm(const char* path) { return xfRemove(path); }
void simtXfDemo() {   // the screen as on the board, Wi-Fi on and a file coming in (the simulator has no Wi-Fi)
    s_xf.on = true; s_xf.failed = false;
    snprintf(s_xf.ssid, sizeof s_xf.ssid, "GRV-mini-AB12"); snprintf(s_xf.pass, sizeof s_xf.pass, "48151623");
    snprintf(s_xf.ip, sizeof s_xf.ip, "192.168.4.1");
    snprintf(s_xf.curName, sizeof s_xf.curName, "break_amen_170.wav"); s_xf.curUp = true; s_xf.curDone = 600000; s_xf.curTotal = 1000000;
}
bool simtXfMk(const char* path) { return xfMkdir(path); }
// metrics: 0 received files, 1 sent files, 2 refused, 3 the last listing's folders, 4 its files, 5 Wi-Fi on, 6 the path check of the
// last xfok, 7 the last listing's length
static int s_xfLastOk = 0;
bool simtXfPathOk(const char* p) { s_xfLastOk = xfPathOk(p) ? 1 : 0; return true; }
int simtXf(int k) {
    switch (k) {
        case 0: return (int)s_xf.upFiles;
        case 1: return (int)s_xf.dlFiles;
        case 2: return (int)s_xf.errors;
        case 3: case 4: {   // count the entries of s_xfJson's "dirs" / "files" arrays (top-level commas + 1)
            const char* key = k == 3 ? "\"dirs\":[" : "\"files\":[";
            const char* p = strstr(s_xfJson, key);
            if (!p) return -1;
            p += strlen(key);
            if (*p == ']') return 0;
            int n = 1, depth = 0; bool str = false;
            for (; *p; p++) {
                if (str) { if (*p == '\\' && p[1]) p++; else if (*p == '"') str = false; continue; }
                if (*p == '"') str = true;
                else if (*p == '[') depth++;
                else if (*p == ']') { if (!depth) break; depth--; }
                else if (*p == ',' && !depth) n++;
            }
            return n;
        }
        case 5: return s_xf.on ? 1 : 0;
        case 6: return s_xfLastOk;
        case 7: return (int)strlen(s_xfJson);
    }
    return 0;
}

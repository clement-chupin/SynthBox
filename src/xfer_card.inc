// The card's side of MODE_XFER's transfers, its Wi-Fi start / stop and its page on the screen (2026-12-23): shared by the synth
// (src/modes/transfer.inc, main.cpp) and the transfer firmware in app1 (xfer/xfer_main.cpp), which alone has the Wi-Fi (GRVEP_WIFI_XFER).
#include "wifi_xfer.h"
#if defined(GRVEP_HWV2) && defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include "ff.h"
#define XF_BOARD 1
#else
#define XF_BOARD 0
#endif
// The Wi-Fi itself only in the transfer firmware (-DGRVEP_WIFI_XFER, env:hwv2-xfer): linked into the synth, the driver cost ~33 KB of
// internal RAM (libnet80211, lwip, wpa, the PHY's IRAM) and ~600 KB of flash whether the mode ran or not; the synth had ~17 KB free.
#if XF_BOARD && defined(GRVEP_WIFI_XFER)
#define XF_WIFI 1
#else
#define XF_WIFI 0
#endif

static struct {
    bool     on = false, failed = false;
    char     ssid[24] = "", pass[12] = "", ip[20] = "";
    char     err[48] = "";
    volatile uint32_t upFiles = 0, upBytes = 0, dlFiles = 0, dlBytes = 0, errors = 0;
    volatile uint32_t curDone = 0, curTotal = 0;   // the transfer going on (curTotal 0: none)
    volatile bool     curUp = false;
    char     curName[40] = "", lastName[40] = "";
    volatile uint32_t lastAt = 0;                   // millis() of the last request
    int32_t  freeKB = -1;
    bool     freeDirty = true;
} s_xf;

static File     s_xfUp, s_xfDl;
static char     s_xfUpPath[256], s_xfUpTmp[264];
static uint32_t s_xfStartMs = 0;

#ifndef XF_ALLOC
#define XF_ALLOC(n) smpBigAlloc(n)
#endif
void* xfBigAlloc(size_t n) { return XF_ALLOC(n); }
void  xfBigFree(void* p) { free(p); }

static void xfSetName(char* dst, size_t n, const char* path) {
    const char* b = strrchr(path, '/');
    snprintf(dst, n, "%s", b ? b + 1 : path);
}
bool xfPathOk(const char* p) {
    if (!p || p[0] != '/' || strlen(p) > 240) return false;
    if (strstr(p, "/../") || strstr(p, "\\") || !strcmp(p + (strlen(p) >= 3 ? strlen(p) - 3 : 0), "/..")) return false;
    for (const char* s = p; *s; s++) if ((unsigned char)*s < 0x20 || *s == ':' || *s == '*' || *s == '?' || *s == '"' || *s == '<' || *s == '>' || *s == '|') return false;
    return true;
}
static size_t xfJsonStr(char* out, size_t cap, size_t k, const char* s) {   // a JSON string ("..."), escaped
    if (k + 2 >= cap) return cap;
    out[k++] = '"';
    for (; *s && k + 3 < cap; s++) {
        const unsigned char c = (unsigned char)*s;
        if (c == '"' || c == '\\') { out[k++] = '\\'; out[k++] = (char)c; }
        else if (c >= 0x20) out[k++] = (char)c;
    }
    if (k + 1 >= cap) return cap;
    out[k++] = '"';
    return k;
}
int xfListJson(const char* dir, char* out, size_t cap) {
    char d[256];
    snprintf(d, sizeof d, "%s", dir);
    size_t L = strlen(d);
    while (L > 1 && d[L - 1] == '/') d[--L] = 0;   // (no trailing '/' but the root's)
    s_xf.lastAt = millis();
#if XF_BOARD
    if (s_xf.freeDirty) {   // the card's free space, read again after a change (f_getfree: FSINFO, fast)
        FATFS* fs = nullptr; DWORD fre = 0;
        s_xf.freeKB = f_getfree("0:", &fre, &fs) == FR_OK && fs ? (int32_t)((uint64_t)fre * fs->csize / 2) : -1;
        s_xf.freeDirty = false;
    }
    char fp[264];
    snprintf(fp, sizeof fp, "0:%s", d);
    FF_DIR dh;
    if (f_opendir(&dh, fp) != FR_OK) return -1;
#else
    File dh = SD.open(d);
    if (!dh || !dh.isDirectory()) return -1;
#endif
    // two passes over the folder would read it twice: the folders and the files go into two parts of the buffer, joined at the end
    const size_t half = cap / 2;
    char* fo = out + half;   // the files' part
    size_t kd = 0, kf = 0;
    int nd = 0, nf = 0;
    kd += snprintf(out, half, "{\"path\":");
    kd = xfJsonStr(out, half, kd, d);
    kd += snprintf(out + kd, half - kd, ",\"free\":%ld,\"dirs\":[", (long)s_xf.freeKB);
    bool full = false;
#if XF_BOARD
    FILINFO fi;
    while (!full && f_readdir(&dh, &fi) == FR_OK && fi.fname[0]) {
        if (fi.fattrib & (AM_HID | AM_SYS)) continue;
        const char* nm = fi.fname;
        const bool isDir = fi.fattrib & AM_DIR;
        const uint32_t size = (uint32_t)fi.fsize;
#else
    bool isDir = false;
    for (String full_ = dh.getNextFileName(&isDir); !full && full_.length(); full_ = dh.getNextFileName(&isDir)) {
        const char* sl = strrchr(full_.c_str(), '/');
        const char* nm = sl ? sl + 1 : full_.c_str();
        uint32_t size = 0;
        if (!isDir) { File f = SD.open(full_.c_str()); if (f) { size = (uint32_t)f.size(); f.close(); } }
#endif
        if (!nm[0] || !strcmp(nm, ".") || !strcmp(nm, "..")) continue;
        if (isDir) {
            if (kd + strlen(nm) * 2 + 8 >= half) { full = true; break; }
            if (nd++) out[kd++] = ',';
            kd = xfJsonStr(out, half, kd, nm);
        } else {
            if (kf + strlen(nm) * 2 + 24 >= cap - half) { full = true; break; }
            fo[kf++] = nf++ ? ',' : ' ';
            fo[kf++] = '[';
            kf = xfJsonStr(fo, cap - half, kf, nm);
            kf += snprintf(fo + kf, cap - half - kf, ",%lu]", (unsigned long)size);
        }
    }
#if XF_BOARD
    f_closedir(&dh);
#else
    dh.close();
#endif
    if (kd + 16 + kf >= cap) return -1;
    kd += snprintf(out + kd, cap - kd, "],\"files\":[");
    memmove(out + kd, fo, kf);   // (fo is past kd: half >= kd)
    kd += kf;
    kd += snprintf(out + kd, cap - kd, "]}");
    return (int)kd;
}
bool xfUpBegin(const char* path, uint32_t total) {
    if (!xfPathOk(path) || s_xfUp) return false;
    snprintf(s_xfUpPath, sizeof s_xfUpPath, "%s", path);
    snprintf(s_xfUpTmp, sizeof s_xfUpTmp, "%s.part", path);
    sdReserveEnter();   // (held until xfUpEnd(): the card's writes need their internal RAM)
    SD.remove(s_xfUpTmp);
    s_xfUp = SD.open(s_xfUpTmp, FILE_WRITE);
    if (!s_xfUp) { sdReserveLeave(); s_xf.errors++; return false; }
    xfSetName(s_xf.curName, sizeof s_xf.curName, path);
    s_xf.curDone = 0; s_xf.curTotal = total ? total : 1; s_xf.curUp = true;
    s_xf.lastAt = s_xfStartMs = millis();
    return true;
}
bool xfUpWrite(const void* buf, size_t n) {
    if (!s_xfUp) return false;
    const size_t w = s_xfUp.write((const uint8_t*)buf, n);
    s_xf.curDone += (uint32_t)w;
    s_xf.lastAt = millis();
    return w == n;
}
bool xfUpEnd(bool ok) {
    if (!s_xfUp) return false;
    const uint32_t n = s_xf.curDone;
    s_xfUp.close();
    s_xfUp = File();
    if (ok) {
        if (SD.exists(s_xfUpPath)) SD.remove(s_xfUpPath);
        ok = SD.rename(s_xfUpTmp, s_xfUpPath);
    }
    if (!ok) SD.remove(s_xfUpTmp);
    sdReserveLeave();
    s_xf.curTotal = 0;
    s_xf.freeDirty = true;
    if (ok) { s_xf.upFiles++; s_xf.upBytes += n; snprintf(s_xf.lastName, sizeof s_xf.lastName, "<%s", s_xf.curName); }
    else s_xf.errors++;
    Serial.printf("[WIFI] %s %s (%lu bytes, %lu ms)\n", ok ? "received" : "FAILED", s_xfUpPath, (unsigned long)n, (unsigned long)(millis() - s_xfStartMs));
    return ok;
}
bool xfDlOpen(const char* path, uint32_t* size) {
    if (!xfPathOk(path) || s_xfDl) return false;
    s_xfDl = SD.open(path);
    if (!s_xfDl || s_xfDl.isDirectory()) { if (s_xfDl) s_xfDl.close(); s_xfDl = File(); return false; }
    if (size) *size = (uint32_t)s_xfDl.size();
    xfSetName(s_xf.curName, sizeof s_xf.curName, path);
    s_xf.curDone = 0; s_xf.curTotal = s_xfDl.size() ? (uint32_t)s_xfDl.size() : 1; s_xf.curUp = false;
    s_xf.lastAt = s_xfStartMs = millis();
    return true;
}
int xfDlRead(void* buf, size_t n) {
    if (!s_xfDl) return -1;
    const int r = (int)s_xfDl.read((uint8_t*)buf, n);
    if (r > 0) s_xf.curDone += (uint32_t)r;
    s_xf.lastAt = millis();
    return r < 0 ? -1 : r;
}
void xfDlClose(bool ok) {
    if (!s_xfDl) return;
    s_xfDl.close();
    s_xfDl = File();
    if (ok) { s_xf.dlFiles++; s_xf.dlBytes += s_xf.curDone; snprintf(s_xf.lastName, sizeof s_xf.lastName, ">%s", s_xf.curName); }
    else s_xf.errors++;
    s_xf.curTotal = 0;
}
bool xfRemove(const char* path) {
    if (!xfPathOk(path) || !strcmp(path, "/")) return false;
    SdWriteGuard g;
    File f = SD.open(path);
    if (!f) return false;
    const bool dir = f.isDirectory();
    f.close();
    const bool ok = dir ? SD.rmdir(path) : SD.remove(path);
    s_xf.freeDirty = true;
    s_xf.lastAt = millis();
    Serial.printf("[WIFI] removed %s: %s\n", path, ok ? "ok" : "refused");
    return ok;
}
bool xfMkdir(const char* path) {
    if (!xfPathOk(path)) return false;
    SdWriteGuard g;
    s_xf.lastAt = millis();
    return SD.mkdir(path);
}

static void xfStart() {
    s_xf.failed = false; s_xf.err[0] = 0;
#if XF_WIFI
    s_xf.on = xfWifiStart(s_xf.ssid, sizeof s_xf.ssid, s_xf.pass, sizeof s_xf.pass, s_xf.ip, sizeof s_xf.ip);
    if (!s_xf.on) { s_xf.failed = true; snprintf(s_xf.err, sizeof s_xf.err, "%s", xfWifiError()); }
#elif XF_BOARD
    snprintf(s_xf.err, sizeof s_xf.err, "FIRMWARE WI-FI ABSENT");   // (the synth: its WIFI mode restarts into app1, transfer.inc)
    s_xf.failed = true;
#else
    snprintf(s_xf.err, sizeof s_xf.err, "PAS DE WI-FI ICI");   // (the simulator: the card's side only, the runner's xf* verbs)
    s_xf.failed = true;
#endif
    s_xf.freeDirty = true;
}
static void xfStop() {
#if XF_WIFI
    if (s_xf.on) xfWifiStop();
#endif
    s_xf.on = false;
}
static void xfSize(char* b, size_t n, uint32_t v) {
    if (v < 1024) snprintf(b, n, "%luo", (unsigned long)v);
    else if (v < 1024u * 1024u) snprintf(b, n, "%luKo", (unsigned long)(v / 1024));
    else snprintf(b, n, "%lu.%luMo", (unsigned long)(v >> 20), (unsigned long)((v % (1024u * 1024u)) * 10 / (1024u * 1024u)));
}
static void xfDrawPage() {
    char b[48], s1[12], s2[12];
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(2, 9, "WIFI");
    oled.setFont(u8g2_font_5x7_tf);
#if XF_WIFI
    const int cl = s_xf.on ? xfWifiClients() : 0;
#else
    const int cl = 0;
#endif
    if (s_xf.on) snprintf(b, sizeof b, cl ? "%d APPAREIL%s" : "EN ATTENTE", cl, cl > 1 ? "S" : "");
    else snprintf(b, sizeof b, "%s", s_xf.failed ? "ERREUR" : "COUPE");
    oled.drawStr(126 - oled.getStrWidth(b), 8, b);
    oled.drawHLine(0, 11, 128);
    colRect(0, 0, 128, 11, GC_CYAN);
    int y = 22;
    if (!s_xf.on) {
        oled.drawStr(2, y, s_xf.failed ? s_xf.err : "WI-FI COUPE");
        colRect(0, y - 7, 128, 9, s_xf.failed ? GC_RED : GC_GREY);
        oled.drawStr(2, y + 12, "B1 : RALLUMER LE WI-FI");
        return;
    }
    oled.drawStr(2, y, "1. RESEAU WI-FI :");                     y += 10;
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(8, y, s_xf.ssid); colRect(0, y - 8, 128, 10, GC_YELLOW); y += 12;
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(2, y, "   MOT DE PASSE :");                    y += 10;
    oled.setFont(u8g2_font_6x10_tf);
    oled.drawStr(8, y, s_xf.pass); colRect(0, y - 8, 128, 10, GC_YELLOW); y += 12;
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(2, y, "2. DANS LE NAVIGATEUR :");              y += 10;
    oled.setFont(u8g2_font_6x10_tf);
    snprintf(b, sizeof b, "%s", s_xf.ip);
    oled.drawStr(8, y, b); colRect(0, y - 8, 128, 10, GC_CYAN); y += 14;
    oled.setFont(u8g2_font_5x7_tf);
    xfSize(s1, sizeof s1, s_xf.upBytes); xfSize(s2, sizeof s2, s_xf.dlBytes);
    snprintf(b, sizeof b, "RECUS %lu  %s", (unsigned long)s_xf.upFiles, s1);
    oled.drawStr(2, y, b);                                      y += 9;
    snprintf(b, sizeof b, "ENVOYES %lu  %s", (unsigned long)s_xf.dlFiles, s2);
    oled.drawStr(2, y, b);
    if (s_xf.errors) { snprintf(b, sizeof b, "REFUS %lu", (unsigned long)s_xf.errors); oled.drawStr(126 - oled.getStrWidth(b), y, b); colRect(84, y - 7, 44, 9, GC_RED); }
    y += 11;
    const uint32_t tot = s_xf.curTotal;
    if (tot) {   // the transfer going on: its name and a bar
        snprintf(b, sizeof b, "%c %.24s", s_xf.curUp ? '<' : '>', s_xf.curName);
        oled.drawStr(2, y, b);
        const int w = (int)(124.0f * fminf(1.0f, (float)s_xf.curDone / (float)tot));
        oled.drawFrame(2, y + 3, 124, 6);
        if (w > 0) oled.drawBox(2, y + 3, w, 6);
        colRect(0, y - 7, 128, 17, GC_GREEN);
    } else if (s_xf.lastName[0]) {
        snprintf(b, sizeof b, "%.26s", s_xf.lastName);
        oled.drawStr(2, y, b);
    }
}

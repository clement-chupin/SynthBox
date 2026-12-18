// MEDIA's photos on HWV2's colour screen (2026-12-17, the owner: "je veux que le mode MEDIA permette de lire les .png / .jpg de la carte
// sd"). Until now a .png / .jpg became a 1-bit 128 x 128 .bvid (the first board's OLED, still so on HWV1). Here the picture is decoded
// in colour straight from the card (include/jpegdec.h's imgFitDecode(): JPEGDEC / a streaming PNG decoder, never the whole file in
// memory; the simulator: stb_image), fit into the 128 x 160 (aspect kept, black around) as RGB565 (40 KB of PSRAM, taken at the
// first photo and kept: the display task may still be sending it) and shown under the drawing (include/grv_color.h's photo layer).
//   encoder B turned   the folder's next / previous picture        the click             back to the list
//   encoder A turned   the zoom, x1 .. x16 (2026-12-17, the owner: "je veux pouvoir zoomer et faire tourner la photo")
//   the joystick       moves in a zoomed picture (stops at its edges)
//   B1 TOURNER         a quarter turn clockwise (4 positions; a landscape picture fills the screen held sideways)
//   B2 DIAPO           the next picture every 5 s                  B3 INFO   the name, its size, its place in the folder, zoom
// A zoom, a turn or a move shows at once a picture made from the one on screen (phPreview(): coarse), then the picture decoded again
// for that view (sharp: a zoomed JPEG at a finer scale, only the rows down to the view's last decoded).
// The board decodes on a task of its own ("photo", priority 1, its stack in PSRAM as the sampler loader's): a big PNG takes seconds and
// loop() stays free (the picture before stays on screen with a progress bar); a new picture asked meanwhile cancels it. The simulator
// decodes in phTick() (stb_image: at once). MEDIA has ~1 KB of DMA RAM left: the decoding holds the card reserve (SdWriteGuard).
#ifdef GRVEP_HWV2

static uint16_t* s_phBuf = nullptr;    // the picture shown (128 x 160 RGB565)
static uint16_t* s_phTmp = nullptr;    // (decoded here first: the display never shows a half-decoded picture)
static bool s_phOn = false;            // a picture on screen (else MEDIA's list)
static bool s_phOk = false;            // ...decoded (else its error)
static bool s_phHave = false;          // s_phBuf holds a picture (shown under the progress bar while the next one loads)
static bool s_phSlide = false, s_phInfo = false;
static ImgView s_phView;               // how the picture is looked at (zoom, centre, turn)
static ImgView s_phShownView;          // ...what s_phBuf shows (the preview's starting point)
static uint32_t s_phZoomAt = 0, s_phPanAt = 0, s_phPrevAt = 0;
static uint16_t* s_phPrev = nullptr;   // (the preview made here, then copied)
static const uint16_t kPhZoom[] = {16, 24, 32, 48, 64, 96, 128, 192, 256};
static const int kPhZoomN = (int)(sizeof kPhZoom / sizeof kPhZoom[0]);
static String s_phPath;
static const char* s_phErr = nullptr;
static int s_phW = 0, s_phH = 0;
static uint32_t s_phGen = 0, s_phLoadMs = 0, s_phShownAt = 0, s_phReqAt = 0;
static bool s_phReq = false;           // a picture asked: handed to the decoder at the next tick
// the decoding job (the task's): what it reads, what it gives back
static ImgCtl s_phCtl;
static volatile uint8_t s_phJob = 0;   // 0 idle, 1 decoding, 2 done (phTick() takes the result)
static String s_phJobPath;
static ImgView s_phJobView;
static bool s_phJobOk = false;
static const char* s_phJobErr = nullptr;
static int s_phJobW = 0, s_phJobH = 0;
static uint32_t s_phJobMs = 0;

static bool phShowing() { return currentMode == MODE_VID && s_phOn; }

static size_t phRead(void* ctx, uint8_t* buf, size_t n) {
    File* f = (File*)ctx;
    if (!buf) { const size_t pos = f->position(), sz = f->size(), to = pos + n > sz ? sz : pos + n; f->seek(to); return to - pos; }
    return f->read(buf, n);
}
static bool phSeek(void* ctx, size_t pos) { return ((File*)ctx)->seek(pos); }

static void phAsk() {
    s_phOn = true; s_phOk = false; s_phErr = nullptr; s_phReq = true; s_phReqAt = millis();
    if (s_phJob == 1) s_phCtl.cancel = true;   // (the one decoding: dropped)
}
// MEDIA's click on a .png / .jpg (the path built from the list's cursor)
static void phOpen(const String& path) { s_phPath = path; const int r = s_phView.rot; s_phView = ImgView(); s_phView.rot = r; phAsk(); }   // (the turn kept, the zoom not)
static void phClose() {
    s_phOn = false; s_phReq = false; s_phSlide = false; s_phHave = false;
    free(s_phPrev); s_phPrev = nullptr;
    if (s_phJob == 1) s_phCtl.cancel = true;
    colPhotoShow(nullptr, 0);
}

// the folder's next picture (dir +1 / -1), wrapping; false: none other
static bool phStep(int dir) {
    if (sdFileCount <= 0) return false;
    for (int k = 1; k <= sdFileCount; k++) {
        const int i = ((sdCursor + dir * k) % sdFileCount + sdFileCount) % sdFileCount;
        if (sdFileIsDir[i] || !isImgFile(sdFiles[i].c_str())) continue;
        if (i == sdCursor) return false;
        sdCursor = i;
        phOpen(buildSdFilePath());
        return true;
    }
    return false;
}
static int phIndex(int* count) {   // its place among the folder's pictures (1-based)
    int n = 0, at = 0;
    for (int i = 0; i < sdFileCount; i++) if (!sdFileIsDir[i] && isImgFile(sdFiles[i].c_str())) { n++; if (i == sdCursor) at = n; }
    *count = n;
    return at;
}

// the job: s_phJobPath decoded into s_phTmp (the task's, or phTick()'s on the simulator)
static void phRun() {
    s_phJobOk = false; s_phJobErr = nullptr; s_phJobW = s_phJobH = 0;
    const uint32_t t0 = millis();
    {
        SdWriteGuard sdGuard;   // (reads too need the card's DMA blocks: MEDIA has ~1 KB of DMA RAM left, the reserve's 4 KB meanwhile)
        File f = SD.open(s_phJobPath.c_str());
        if (!f) s_phJobErr = "FICHIER ILLISIBLE";
        else {
            f.setBufferSize(512);   // (its stdio buffer is internal RAM: 4 KB by default left the card's DMA none, "not enough mem")
            ImgIo io; io.ctx = &f; io.read = phRead; io.seek = phSeek; io.size = f.size();
            ImgResult r;
            s_phJobOk = imgFitDecode(io, s_phTmp, s_phJobView, &s_phCtl, &r);
            f.close();
            s_phJobW = r.srcW; s_phJobH = r.srcH; s_phJobErr = r.err;
        }
    }
    s_phJobMs = millis() - t0;
    Serial.printf("[PHOTO] %s %dx%d %s in %u ms%s%s\n", s_phJobPath.c_str(), s_phJobW, s_phJobH, s_phJobOk ? "ok" : "failed",
                  (unsigned)s_phJobMs, s_phJobErr ? ": " : "", s_phJobErr ? s_phJobErr : "");
}

#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
static TaskHandle_t s_phTask = nullptr;
static void phTaskFn(void*) {
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        phRun();
        s_phJob = 2;
    }
}
#endif

// s_phBuf redrawn for view v from what it shows (s_phShownView): each screen pixel's point of the picture, looked up where the shown
// view put it (nearest; black where the shown picture did not reach). At once: the sharp picture follows.
static void phPreview(const ImgView& v) {
    if (!s_phHave || !s_phBuf || s_phW <= 0 || s_phH <= 0) return;
    const size_t bytes = 128 * 160 * sizeof(uint16_t);
    if (!s_phPrev && !(s_phPrev = (uint16_t*)smpBigAlloc(bytes))) return;
    const ImgCrop cn = imgViewCrop(s_phW, s_phH, v), co = imgViewCrop(s_phW, s_phH, s_phShownView);
    const int nox = (cn.boxW - cn.fw) / 2, noy = (cn.boxH - cn.fh) / 2, oox = (co.boxW - co.fw) / 2, ooy = (co.boxH - co.fh) / 2;
    for (int oy = 0; oy < 160; oy++) for (int ox = 0; ox < 128; ox++) {
        uint16_t p = 0;
        int bx, by; ImgPlace::toBox(v.rot, ox, oy, 128, 160, &bx, &by);
        bx -= nox; by -= noy;
        if ((unsigned)bx < (unsigned)cn.fw && (unsigned)by < (unsigned)cn.fh) {
            // the picture's point, in half pixels (the pixel's centre), then where the shown view drew it
            const int64_t qx = (int64_t)(cn.x0 - co.x0) * 2 + ((int64_t)bx * 2 + 1) * cn.cw / cn.fw;
            const int64_t qy = (int64_t)(cn.y0 - co.y0) * 2 + ((int64_t)by * 2 + 1) * cn.ch / cn.fh;
            if (qx >= 0 && qy >= 0) {
                // bilinear between the shown pixels (2026-12-18, the owner: "anormalement pixélisé"; nearest made blocks on a zoom)
                int fx = (int)(qx * co.fw * 128 / (int64_t)co.cw) - 128, fy = (int)(qy * co.fh * 128 / (int64_t)co.ch) - 128;   // 8.8
                if (fx < 0) fx = 0;
                if (fy < 0) fy = 0;
                const int px = fx >> 8, py = fy >> 8;
                if (px < co.fw && py < co.fh) {
                    const int px1 = px + 1 < co.fw ? px + 1 : px, py1 = py + 1 < co.fh ? py + 1 : py, ax = fx & 255, ay = fy & 255;
                    auto at = [&](int x, int y) -> uint16_t {
                        int sx, sy; ImgPlace::toScreen(s_phShownView.rot, x + oox, y + ooy, 128, 160, &sx, &sy);
                        return (unsigned)sx < 128u && (unsigned)sy < 160u ? s_phBuf[sy * 128 + sx] : 0;
                    };
                    const uint16_t a = at(px, py), b = at(px1, py), c = at(px, py1), d = at(px1, py1);
                    auto mix = [&](int sh, int m) {
                        const int t = ((a >> sh) & m) * (256 - ax) + ((b >> sh) & m) * ax, u = ((c >> sh) & m) * (256 - ax) + ((d >> sh) & m) * ax;
                        return (uint16_t)((((t * (256 - ay) + u * ay) + 32768) >> 16) << sh);
                    };
                    p = mix(11, 31) | mix(5, 63) | mix(0, 31);
                }
            }
        }
        s_phPrev[oy * 128 + ox] = p;
    }
    memcpy(s_phBuf, s_phPrev, bytes);
    s_phShownView = v; s_phGen++;
}
// the view changed: shown at once (coarse), decoded again
static void phViewChanged() { phPreview(s_phView); phAsk(); s_phShownAt = millis(); }

// the joystick moves a zoomed picture: full deflection, the view's width a second, the way it points on the screen
static void phJoy() {
    if (s_phView.zoom <= 16 || s_phW <= 0) { s_phPanAt = 0; return; }
    auto dz = [](float v) { return fabsf(v) < 0.15f ? 0.0f : (v - (v > 0 ? 0.15f : -0.15f)) / 0.85f; };
    const float jx = dz(cachedJoyX / 64.0f), jy = dz(cachedJoyY / 64.0f);   // (+: right, down on the screen)
    const uint32_t now = millis();
    if (jx == 0.0f && jy == 0.0f) { s_phPanAt = 0; return; }
    const uint32_t dt = s_phPanAt ? now - s_phPanAt : 0;
    s_phPanAt = now;
    if (!dt) return;
    int x0, y0, x1, y1, x2, y2;   // the screen's right and down in the picture's frame (the turn undone)
    ImgPlace::toBox(s_phView.rot, 0, 0, 128, 160, &x0, &y0);
    ImgPlace::toBox(s_phView.rot, 1, 0, 128, 160, &x1, &y1);
    ImgPlace::toBox(s_phView.rot, 0, 1, 128, 160, &x2, &y2);
    const float mx = jx * (x1 - x0) + jy * (x2 - x0), my = jx * (y1 - y0) + jy * (y2 - y0);
    const ImgCrop c = imgViewCrop(s_phW, s_phH, s_phView);
    const float sec = (dt > 100 ? 100 : dt) / 1000.0f;
    const int dx = (int)(mx * sec * 65536.0f * c.cw / s_phW), dy = (int)(my * sec * 65536.0f * c.ch / s_phH);
    if (!dx && !dy) return;
    ImgView v = s_phView; v.cx += dx; v.cy += dy;
    imgViewClamp(s_phW, s_phH, &v);
    if (v.cx == s_phView.cx && v.cy == s_phView.cy) return;
    s_phView = v;
    if (now - s_phPrevAt >= 40) { s_phPrevAt = now; phPreview(s_phView); }   // (the preview 25 times a second at most)
    phAsk();
}

static void phTick() {
    if (s_phJob == 2) {   // a job done: its picture shown (unless another was asked meanwhile)
        const bool dropped = s_phCtl.cancel || s_phReq || !s_phOn;
        if (!dropped) {
            s_phW = s_phJobW; s_phH = s_phJobH; s_phLoadMs = s_phJobMs;
            if (s_phJobOk) {
                memcpy(s_phBuf, s_phTmp, 128 * 160 * sizeof(uint16_t));
                s_phShownView = s_phJobView;
                s_phGen++; s_phOk = true; s_phHave = true;
            } else { s_phErr = s_phJobErr ? s_phJobErr : "ILLISIBLE"; s_phHave = false; }
            s_phShownAt = millis();
        }
        free(s_phTmp); s_phTmp = nullptr;   // (40 KB given back between pictures)
        s_phJob = 0;
    }
    if (!s_phOn) return;
    phJoy();
    if (s_phReq && s_phJob == 0 && millis() - s_phReqAt >= (s_phPanAt ? 150u : 60u)) {   // (60 ms: a burst of detents asks for the last one only; 150 while moving)   // (60 ms: a burst of detents asks for the last one only)
        s_phReq = false;
        const size_t bytes = 128 * 160 * sizeof(uint16_t);
        if (!s_phBuf) { s_phBuf = (uint16_t*)smpBigAlloc(bytes); if (s_phBuf) memset(s_phBuf, 0, bytes); }
        if (!s_phTmp) s_phTmp = (uint16_t*)smpBigAlloc(bytes);
        if (!s_phBuf || !s_phTmp) { s_phErr = "MEMOIRE PLEINE"; free(s_phTmp); s_phTmp = nullptr; return; }
        s_phJobPath = s_phPath; s_phJobView = s_phView;
        s_phCtl.cancel = false; s_phCtl.pct = 0;
        s_phJob = 1;
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        if (!s_phTask && xTaskCreatePinnedToCoreWithCaps(phTaskFn, "photo", 12288, nullptr, 1, &s_phTask, tskNO_AFFINITY, MALLOC_CAP_SPIRAM) != pdPASS) s_phTask = nullptr;
        if (s_phTask) xTaskNotifyGive(s_phTask);
        else { phRun(); s_phJob = 2; }   // (no task: here, loop() waits)
#else
        phRun(); s_phJob = 2;
#endif
    }
    if (s_phSlide && !s_phReq && s_phJob == 0 && millis() - s_phShownAt >= 5000) { if (!phStep(1)) s_phShownAt = millis(); }
}
static void phExit(uint8_t) { phClose(); }

// encoder B: the next / previous picture; true: taken
static bool phEnc(int ea, int eb) {
    if (ea) {   // A: the zoom
        int i = 0;
        while (i + 1 < kPhZoomN && kPhZoom[i] < s_phView.zoom) i++;
        i += ea;   // (a detent a step)
        i = i < 0 ? 0 : i >= kPhZoomN ? kPhZoomN - 1 : i;
        if (kPhZoom[i] != s_phView.zoom) {
            s_phView.zoom = kPhZoom[i];
            if (s_phW > 0) imgViewClamp(s_phW, s_phH, &s_phView);
            s_phZoomAt = millis();
            phViewChanged();
        }
    }
    if (eb) { phStep(eb > 0 ? 1 : -1); s_phShownAt = millis(); }
    return true;
}

static bool phModeBtn(int i, char* lbl, size_t n, bool act) {
    if (!s_phOn) return false;
    if (i == 0) { if (act) { s_phView.rot = (s_phView.rot + 1) & 3; s_phZoomAt = millis(); phViewChanged(); } snprintf(lbl, n, "TOURNER"); return true; }
    if (i == 1) { if (act) { s_phSlide = !s_phSlide; s_phShownAt = millis(); } snprintf(lbl, n, "%s", s_phSlide ? "DIAPO ON" : "DIAPO"); return true; }
    if (act) s_phInfo = !s_phInfo;
    snprintf(lbl, n, "INFO");
    return true;
}

// the zoom and the turn, a second after a change (a tag in the bottom right corner, its text's baseline at y)
static void phZoomTag(int y) {
    if (!s_phZoomAt || millis() - s_phZoomAt > 1200) return;
    char t[16]; snprintf(t, sizeof t, "x%d.%d %d", s_phView.zoom / 16, (s_phView.zoom % 16) * 10 / 16, s_phView.rot * 90);
    const int w = oled.getStrWidth(t) + 4;
    oled.drawStr(128 - w + 2, y, t);
    colRect(128 - w, y - 8, w, 10, GC_YELLOW, GC_BLACK);
}

// true: the screen is the picture's (MEDIA's own drawing skipped)
static bool phDraw() {
    if (!s_phOn) return false;
    oled.setDrawColor(0); oled.drawBox(0, 0, 128, 160); oled.setDrawColor(1);
    oled.setFont(u8g2_font_5x7_tf);
    if (s_phReq || s_phJob) {   // loading: the picture before (if any) under a progress bar
        const int pct = s_phJob == 1 ? s_phCtl.pct : 0;
        if (s_phHave) {
            colPhotoShow(s_phBuf, s_phGen);
            oled.drawFrame(0, 154, 128, 6);
            oled.drawBox(1, 155, (126 * pct) / 100, 4);
            colRect(0, 152, 128, 8, GC_CYAN, GC_BLACK);
            phZoomTag(150);
        } else {
            char m[24]; snprintf(m, sizeof m, "CHARGEMENT %d%%", pct);
            oled.drawStr((128 - oled.getStrWidth(m)) / 2, 80, m);
            oled.drawFrame(14, 86, 100, 6);
            oled.drawBox(15, 87, (98 * pct) / 100, 4);
            colRect(0, 72, 128, 22, GC_CYAN);
        }
        return true;
    }
    if (!s_phOk) {
        const char* m = s_phErr ? s_phErr : "ILLISIBLE";
        oled.drawStr((128 - oled.getStrWidth(m)) / 2, 76, m);
        int ls = s_phPath.lastIndexOf('/');
        String fn = ls >= 0 ? s_phPath.substring(ls + 1) : s_phPath;
        oled.drawStr(2, 90, fn.substring(0, 25).c_str());
        colRect(0, 68, 128, 10, GC_RED);
        return true;
    }
    colPhotoShow(s_phBuf, s_phGen);
    phZoomTag(158);
    if (s_phInfo) {   // a black band at the top: the name, the size, its place
        int count = 0; const int at = phIndex(&count);
        char l[40];
        int ls = s_phPath.lastIndexOf('/');
        String fn = ls >= 0 ? s_phPath.substring(ls + 1) : s_phPath;
        oled.drawStr(2, 7, fn.substring(0, 25).c_str());
        snprintf(l, sizeof l, "%dx%d %d/%d x%d.%d %d %ums", s_phW, s_phH, at, count, s_phView.zoom / 16, (s_phView.zoom % 16) * 10 / 16,
                 s_phView.rot * 90, (unsigned)s_phLoadMs);
        oled.drawStr(2, 16, l);
        colRect(0, 0, 128, 18, GC_WHITE, GC_DARK);   // (a background set: the photo is not shown there)
    }
    return true;
}

uint32_t simtPhoto(int k) {   // the runner's photo* metrics
    switch (k) {
    case 0: return s_phOn ? 1 : 0;
    case 1: return s_phOk ? 1 : 0;
    case 2: return (uint32_t)s_phW;
    case 3: return (uint32_t)s_phH;
    case 4: return (uint32_t)s_phView.rot;
    case 5: return s_phSlide ? 1 : 0;
    case 6: {   // the picture's hash (FNV-1a over its RGB565)
        if (!s_phBuf || !s_phOk) return 0;
        uint32_t h = 2166136261u;
        for (int i = 0; i < 128 * 160; i++) { h = (h ^ (s_phBuf[i] & 0xFF)) * 16777619u; h = (h ^ (s_phBuf[i] >> 8)) * 16777619u; }
        return h & 0x7FFFFFFF;
    }
    case 7: { int c = 0; return (uint32_t)phIndex(&c); }
    case 8: return s_phBuf && s_phOk ? s_phBuf[80 * 128 + 64] : 0;   // the centre pixel (RGB565)
    case 9: return s_phJob;              // the decoder: 0 idle, 1 decoding, 2 done
    case 10: return (uint32_t)s_phView.zoom;   // in 16ths
    case 11: return (uint32_t)s_phView.cx;     // the centre, 1/65536 of the picture
    case 12: return (uint32_t)s_phView.cy;
    default: return 0;
    }
}
void simtMediaDir(const char* path) { if (currentMode == MODE_VID && sdReady) { phClose(); sdListDir(path, isMediaFile); } }

#else
static bool phShowing() { return false; }
static void phOpen(const String&) {}
static void phClose() {}
static bool phEnc(int, int) { return false; }
static bool phModeBtn(int, char*, size_t, bool) { return false; }
static bool phDraw() { return false; }
static void phTick() {}
static void phExit(uint8_t) {}
uint32_t simtPhoto(int) { return 0; }
void simtMediaDir(const char* path) { if (currentMode == MODE_VID && sdReady) sdListDir(path, isMediaFile); }
#endif

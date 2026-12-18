#pragma once
// A picture fit into a box (2026-12-17, MEDIA's photos on HWV2's colour screen): the decoders hand their pixels over in raster order
// (PNG a row at a time, JPEG an MCU row at a time, rows never going back), each source pixel is added to the box pixel it falls in
// (a box filter: every source pixel counts), and a box row is written out once no later source row can reach it. Only a few box rows
// are held at once (kRows), so the memory does not grow with the picture (a 4000 x 3000 photo needs nothing more than a 64 x 48 one).
// A source smaller than the box is enlarged by the caller instead (ImgFit needs at least one source pixel a box pixel).
// Portable: the board (include/jpegdec.h) and the simulator (simulator/hal/jpegdec.h) share it.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <esp_heap_caps.h>
static inline void* imgCalloc(size_t n, size_t sz) {   // (PSRAM: the internal RAM is the card's DMA's)
    void* p = heap_caps_calloc(n, sz, MALLOC_CAP_SPIRAM);
    return p ? p : calloc(n, sz);
}
#else
static inline void* imgCalloc(size_t n, size_t sz) { return calloc(n, sz); }
#endif

// Area-weighted (2026-12-18, the owner: "anormalement pixélisé"): a source pixel straddling two box columns / rows gives each its share
// (8-bit weights), so a ratio between 1 and 2 no longer puts 1 pixel in a box and 2 in the next (jagged).
struct ImgFit {
    static constexpr int kRows = 24;            // box rows held at once (a JPEG MCU row is 16 source rows at most, ratio >= 1)
    int srcW = 0, srcH = 0, dstW = 0, dstH = 0;
    uint32_t* sum = nullptr;                    // [kRows][dstW][3], weighted
    uint32_t* cnt = nullptr;                    // [kRows][dstW], the weights
    uint8_t* colMap = nullptr;                  // [srcW]: each source column's first box column
    uint16_t* colW = nullptr;                   // [srcW]: its weight there (0..256; the rest goes to the next column)
    int done = 0;                               // the box rows below this one are written
    // the box pixel (x, y) is RGB565 p: the caller places it (offset, rotation)
    void (*put)(void* ctx, int x, int y, uint16_t p) = nullptr;
    void* ctx = nullptr;

    bool begin(int sw, int sh, int dw, int dh) {
        srcW = sw; srcH = sh; dstW = dw; dstH = dh; done = 0;
        sum = (uint32_t*)imgCalloc((size_t)kRows * dstW * 3, sizeof(uint32_t));
        cnt = (uint32_t*)imgCalloc((size_t)kRows * dstW, sizeof(uint32_t));
        colMap = (uint8_t*)imgCalloc((size_t)srcW, 1);
        colW = (uint16_t*)imgCalloc((size_t)srcW, sizeof(uint16_t));
        if (colMap && colW) for (int x = 0; x < srcW; x++) { int w; colMap[x] = (uint8_t)split(x, srcW, dstW, &w); colW[x] = (uint16_t)w; }
        return sum && cnt && colMap && colW && dstW <= 256;
    }
    void end() { free(sum); free(cnt); free(colMap); free(colW); sum = nullptr; cnt = nullptr; colMap = nullptr; colW = nullptr; }
    // source index i of n over m boxes: its first box and the weight (0..256) it gives that box
    static int split(int i, int n, int m, int* w) {
        const int64_t a = (int64_t)i * m, e = a + m;              // its span, in 1/n of a box
        int d = (int)(a / n);
        if (d >= m) { *w = 256; return m - 1; }
        const int64_t B = (int64_t)(d + 1) * n;
        *w = (e <= B || d == m - 1) ? 256 : (int)((B - a) * 256 / m);
        return d;
    }
    int rowOf(int sy) const { int d = (int)((int64_t)sy * dstH / srcH); return d >= dstH ? dstH - 1 : d; }
    // the box rows before row(sy) are complete: written and their slots cleared
    void flushBefore(int sy) {
        const int upTo = sy >= srcH ? dstH : rowOf(sy);
        for (; done < upTo; done++) {
            const int s = done % kRows;
            uint32_t* S = sum + (size_t)s * dstW * 3;
            uint32_t* C = cnt + (size_t)s * dstW;
            for (int x = 0; x < dstW; x++) {
                const uint32_t c = C[x] ? C[x] : 1, h = c / 2;
                const uint32_t r = (S[x * 3] + h) / c, g = (S[x * 3 + 1] + h) / c, b = (S[x * 3 + 2] + h) / c;
                if (put) put(ctx, x, done, (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)));
            }
            memset(S, 0, sizeof(uint32_t) * dstW * 3);
            memset(C, 0, sizeof(uint32_t) * dstW);
        }
    }
    void addRow(int d, int wr, int sx0, const uint8_t* rgb, int n) {
        if (d < done || d >= done + kRows || d >= dstH || wr <= 0) return;   // (a decoder going back, or too tall a band: dropped)
        const int s = d % kRows;
        uint32_t* S = sum + (size_t)s * dstW * 3;
        uint32_t* C = cnt + (size_t)s * dstW;
        const uint8_t* cm = colMap + sx0;
        const uint16_t* cw = colW + sx0;
        for (int i = 0; i < n; i++) {
            const int x = cm[i];
            const uint32_t w1 = (uint32_t)(cw[i] * wr) >> 8, w2 = (uint32_t)((256 - cw[i]) * wr) >> 8;
            const uint32_t R = rgb[i * 3], G = rgb[i * 3 + 1], Bl = rgb[i * 3 + 2];
            S[x * 3] += R * w1; S[x * 3 + 1] += G * w1; S[x * 3 + 2] += Bl * w1; C[x] += w1;
            if (w2 && x + 1 < dstW) { S[x * 3 + 3] += R * w2; S[x * 3 + 4] += G * w2; S[x * 3 + 5] += Bl * w2; C[x + 1] += w2; }
        }
    }
    // n pixels of source row sy from column sx0, RGB888
    void addRun(int sx0, int sy, const uint8_t* rgb, int n) {
        if (sx0 < 0 || sx0 + n > srcW) n = sx0 < 0 ? 0 : srcW - sx0;
        if (n <= 0) return;
        int wr;
        const int d = split(sy, srcH, dstH, &wr);
        addRow(d, wr, sx0, rgb, n);
        if (wr < 256) addRow(d + 1, 256 - wr, sx0, rgb, n);
    }
};

// The box size a w x h picture takes in a boxW x boxH box, its aspect kept.
static inline void imgFitSize(int w, int h, int boxW, int boxH, int* fw, int* fh) {
    if ((int64_t)w * boxH >= (int64_t)h * boxW) { *fw = boxW; *fh = (int)((int64_t)h * boxW / w); }
    else                                         { *fh = boxH; *fw = (int)((int64_t)w * boxH / h); }
    if (*fw < 1) *fw = 1;
    if (*fh < 1) *fh = 1;
}

// How the picture is looked at (2026-12-17, the owner: "dans média, je veux pouvoir zoomer et faire tourner la photo"): a quarter turn
// clockwise rot times, a zoom (in 16ths: 16 = the whole picture in the screen), the point of the picture at the screen's centre (in
// 1/65536 of its width / height; kept inside the picture by imgViewCrop()).
struct ImgView {
    int rot = 0;                                // 0..3
    int zoom = 16;                              // 16 .. 256 (x1 .. x16)
    int cx = 32768, cy = 32768;
};
// What a view of a w x h picture shows: the source rectangle (x0, y0, cw, ch) drawn as fw x fh, centred in the box (boxW x boxH,
// the screen in the picture's own frame: 160 x 128 when turned a quarter).
struct ImgCrop { int boxW, boxH, x0, y0, cw, ch, fw, fh; };
static inline ImgCrop imgViewCrop(int w, int h, const ImgView& v) {
    ImgCrop c;
    c.boxW = (v.rot & 1) ? 160 : 128; c.boxH = (v.rot & 1) ? 128 : 160;
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    const int z = v.zoom < 16 ? 16 : v.zoom;
    int64_t num, den;                           // the whole picture's scale num / den, x z / 16
    if ((int64_t)w * c.boxH >= (int64_t)h * c.boxW) { num = c.boxW; den = w; } else { num = c.boxH; den = h; }
    const int64_t vw = ((int64_t)c.boxW * den * 16 + num * z - 1) / (num * z), vh = ((int64_t)c.boxH * den * 16 + num * z - 1) / (num * z);
    c.cw = vw < w ? (int)vw : w; c.ch = vh < h ? (int)vh : h;
    if (c.cw < 1) c.cw = 1;
    if (c.ch < 1) c.ch = 1;
    auto clampI = [](int64_t a, int64_t lo, int64_t hi) { return (int)(a < lo ? lo : a > hi ? hi : a); };
    c.x0 = clampI(((int64_t)v.cx * w >> 16) - c.cw / 2, 0, w - c.cw);
    c.y0 = clampI(((int64_t)v.cy * h >> 16) - c.ch / 2, 0, h - c.ch);
    c.fw = clampI((int64_t)c.cw * num * z / (den * 16), 1, c.boxW);
    c.fh = clampI((int64_t)c.ch * num * z / (den * 16), 1, c.boxH);
    return c;
}
// the view's centre kept where imgViewCrop() puts it (a pan stops at the picture's edge)
static inline void imgViewClamp(int w, int h, ImgView* v) {
    const ImgCrop c = imgViewCrop(w, h, *v);
    if (w > 0) v->cx = (int)((((int64_t)c.x0 * 2 + c.cw) << 16) / (2 * (int64_t)w));
    if (h > 0) v->cy = (int)((((int64_t)c.y0 * 2 + c.ch) << 16) / (2 * (int64_t)h));
}

// Where the fitted picture lands in the output (128 x 160 RGB565): centred, turned rot quarters clockwise (the box is then 160 x 128
// before an odd turn).
struct ImgPlace {
    uint16_t* out = nullptr;
    int outW = 128, outH = 160;
    int offX = 0, offY = 0;                     // in the box's own frame
    int rot = 0;
    // box (bx, by) -> screen
    static inline void toScreen(int rot, int bx, int by, int outW, int outH, int* ox, int* oy) {
        switch (rot & 3) {
        case 1:  *ox = outW - 1 - by; *oy = bx; break;
        case 2:  *ox = outW - 1 - bx; *oy = outH - 1 - by; break;
        case 3:  *ox = by; *oy = outH - 1 - bx; break;
        default: *ox = bx; *oy = by; break;
        }
    }
    // screen -> box
    static inline void toBox(int rot, int ox, int oy, int outW, int outH, int* bx, int* by) {
        switch (rot & 3) {
        case 1:  *bx = oy; *by = outW - 1 - ox; break;
        case 2:  *bx = outW - 1 - ox; *by = outH - 1 - oy; break;
        case 3:  *bx = outH - 1 - oy; *by = ox; break;
        default: *bx = ox; *by = oy; break;
        }
    }
    static void put(void* c, int x, int y, uint16_t p) {
        ImgPlace* pl = (ImgPlace*)c;
        int ox, oy;
        toScreen(pl->rot, x + pl->offX, y + pl->offY, pl->outW, pl->outH, &ox, &oy);
        if ((unsigned)ox < (unsigned)pl->outW && (unsigned)oy < (unsigned)pl->outH) pl->out[oy * pl->outW + ox] = p;
    }
};

// A small picture held whole (RGB888 w x h) enlarged into the box, bilinear (2026-12-18: nearest pixel looked blocky on a zoom).
static inline void imgFitEnlarge(const uint8_t* rgb, int w, int h, int dw, int dh, ImgPlace* pl) {
    for (int y = 0; y < dh; y++) {
        int fy = (int)(((int64_t)(2 * y + 1) * h * 256) / (2 * dh)) - 128;   // the source row, 8.8 (pixel centres)
        if (fy < 0) fy = 0;
        int y0 = fy >> 8, y1 = y0 + 1; const int ay = fy & 255;
        if (y0 >= h - 1) { y0 = y1 = h - 1; }
        for (int x = 0; x < dw; x++) {
            int fx = (int)(((int64_t)(2 * x + 1) * w * 256) / (2 * dw)) - 128;
            if (fx < 0) fx = 0;
            int x0 = fx >> 8, x1 = x0 + 1; const int ax = fx & 255;
            if (x0 >= w - 1) { x0 = x1 = w - 1; }
            const uint8_t *p00 = rgb + ((size_t)y0 * w + x0) * 3, *p01 = rgb + ((size_t)y0 * w + x1) * 3;
            const uint8_t *p10 = rgb + ((size_t)y1 * w + x0) * 3, *p11 = rgb + ((size_t)y1 * w + x1) * 3;
            uint8_t c[3];
            for (int k = 0; k < 3; k++) {
                const int t = p00[k] * (256 - ax) + p01[k] * ax, b = p10[k] * (256 - ax) + p11[k] * ax;
                c[k] = (uint8_t)((t * (256 - ay) + b * ay + 32768) >> 16);
            }
            ImgPlace::put(pl, x, y, (uint16_t)(((c[0] >> 3) << 11) | ((c[1] >> 2) << 5) | (c[2] >> 3)));
        }
    }
}

// The file the decoders pull from: n bytes into buf (buf null: skipped), the count read; seek to a byte; its size.
struct ImgIo {
    void* ctx = nullptr;
    size_t (*read)(void* ctx, uint8_t* buf, size_t n) = nullptr;
    bool (*seek)(void* ctx, size_t pos) = nullptr;
    size_t size = 0;
};
// Shared with the task decoding: cancel (set by the UI: the decoder stops at its next block), its progress 0..100.
struct ImgCtl {
    volatile bool cancel = false;
    volatile uint8_t pct = 0;
};

struct ImgResult {
    int srcW = 0, srcH = 0;                     // the picture's own size
    const char* err = nullptr;                  // a short reason, French, for the screen (nullptr: fine)
};

// The decoders' rows into the view: a source of sw x sh pixels (the picture at 1 / 2^n for a scaled JPEG), only the crop's rectangle
// kept, box-filtered into fw x fh (ImgFit) or, when the crop is smaller than that, held whole and enlarged (a zoom past the picture's
// own pixels, a small picture). Rows come in order: flush(y) once every row before y is complete, then add() its runs.
struct ImgSink {
    ImgFit fit;
    ImgPlace* pl = nullptr;
    uint8_t* whole = nullptr;
    int x0 = 0, y0 = 0, cw = 1, ch = 1, fw = 1, fh = 1;
    // the picture is fullW x fullH, delivered as sw x sh
    bool begin(int fullW, int fullH, int sw, int sh, const ImgView& v, ImgPlace* place) {
        pl = place;
        const ImgCrop c = imgViewCrop(fullW, fullH, v);
        pl->offX = (c.boxW - c.fw) / 2; pl->offY = (c.boxH - c.fh) / 2;
        fw = c.fw; fh = c.fh;
        x0 = (int)((int64_t)c.x0 * sw / fullW); y0 = (int)((int64_t)c.y0 * sh / fullH);
        cw = (int)(((int64_t)(c.x0 + c.cw) * sw + fullW - 1) / fullW) - x0;
        ch = (int)(((int64_t)(c.y0 + c.ch) * sh + fullH - 1) / fullH) - y0;
        if (cw < 1) cw = 1;
        if (ch < 1) ch = 1;
        if (x0 + cw > sw) cw = sw - x0;
        if (y0 + ch > sh) ch = sh - y0;
        if (cw < fw || ch < fh) {
            whole = (uint8_t*)imgCalloc((size_t)cw * ch, 3);
            return whole != nullptr;
        }
        fit.put = ImgPlace::put; fit.ctx = pl;
        return fit.begin(cw, ch, fw, fh);
    }
    void flush(int y) {
        if (whole) return;
        y -= y0;
        if (y > 0) fit.flushBefore(y > ch ? ch : y);
    }
    // n RGB888 pixels of row y from column x
    void add(int x, int y, const uint8_t* rgb, int n) {
        y -= y0;
        if (y < 0 || y >= ch) return;
        int a = x < x0 ? x0 : x, b = x + n > x0 + cw ? x0 + cw : x + n;
        if (b <= a) return;
        if (whole) memcpy(whole + ((size_t)y * cw + (a - x0)) * 3, rgb + (size_t)(a - x) * 3, (size_t)(b - a) * 3);
        else fit.addRun(a - x0, y, rgb + (size_t)(a - x) * 3, b - a);
    }
    bool pastEnd(int y) const { return y >= y0 + ch; }   // (nothing more wanted: the decoder may stop)
    void finish() {
        if (whole) imgFitEnlarge(whole, cw, ch, fw, fh, pl);
        else fit.flushBefore(ch);
    }
    void end() { fit.end(); free(whole); whole = nullptr; }
};

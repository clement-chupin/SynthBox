#pragma once
// Simulator / android-native image decode shim — backs the cross-target
// imgDecodeGray() used by loadOrConvertBvid() (src/main.cpp) to auto-convert
// photos to .bvid. Desktop/mobile side, so no memory-bounded scratch decoding
// is needed: just decode straight to grayscale via stb_image (vendored, public
// domain, single header, alongside the other HAL shims in this dir) for both
// JPEG and PNG — unlike the ESP32 side (include/jpegdec.h), there's no PNG
// pixel-count safety cap here since desktop/phone RAM dwarfs a typical photo's
// decoded size; the two headers are never compiled together.

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Decodes JPEG or PNG bytes to 8-bit grayscale (row-major, 1 byte/pixel). On
// success, *outGray is a buffer the caller must free() (plain free() works —
// stb_image uses malloc internally); dimensions come back via *outW/*outH.
// Returns false on failure (nothing to free).
static inline bool imgDecodeGray(const uint8_t* buf, size_t len, uint8_t** outGray, int* outW, int* outH) {
    int w = 0, h = 0, channels = 0;
    uint8_t* gray = stbi_load_from_memory(buf, (int)len, &w, &h, &channels, 1);
    if (!gray || w <= 0 || h <= 0) { if (gray) stbi_image_free(gray); return false; }
    *outGray = gray;
    *outW    = w;
    *outH    = h;
    return true;
}

// Decodes an animated GIF's frames to 8-bit grayscale, all frames concatenated
// row-major (frame 0's w*h bytes, then frame 1's, ...). stb_image's GIF decoder
// (vendored above, STBI_NO_GIF never defined here) already does the palette
// resolution and multi-frame walk — this just requests 1 output channel
// (grayscale) instead of the RGB/RGBA it'd otherwise produce, same as
// imgDecodeGray() does for stills. On success, *outGray and *outDelaysMs (one
// entry per frame, in ms) are buffers the caller must free() (both are plain
// malloc under the hood); returns false on failure (nothing to free).
static inline bool imgDecodeGifFrames(const uint8_t* buf, size_t len, uint8_t** outGray,
                                       int* outW, int* outH, int* outFrameCount, int** outDelaysMs) {
    int w = 0, h = 0, frames = 0, channels = 0;
    int* delays = nullptr;
    uint8_t* gray = stbi_load_gif_from_memory(buf, (int)len, &delays, &w, &h, &frames, &channels, 1);
    if (!gray || w <= 0 || h <= 0 || frames <= 0) {
        if (gray) stbi_image_free(gray);
        if (delays) free(delays);
        return false;
    }
    *outGray = gray; *outW = w; *outH = h; *outFrameCount = frames; *outDelaysMs = delays;
    return true;
}

// ---- MEDIA's colour photos (2026-12-17): the board's imgFitDecode() (include/jpegdec.h: JPEGDEC / streaming PNG) done here with
// stb_image on the whole file, through the same box filter (include/img_fit.h), so the screens match (a progressive JPEG: stb reads it
// whole, the board its 1/8 DC thumbnail).
#include <string.h>
#include "img_fit.h"
static inline bool imgFitDecode(const ImgIo& io, uint16_t* out, const ImgView& view, ImgCtl* ctl, ImgResult* res) {
    memset(out, 0, 128 * 160 * 2);
    size_t cap = 1 << 16, n = 0;
    uint8_t* buf = (uint8_t*)malloc(cap);
    for (;;) {
        if (n == cap) { cap *= 2; buf = (uint8_t*)realloc(buf, cap); }
        const size_t got = io.read(io.ctx, buf + n, cap - n);
        if (!got) break;
        n += got;
    }
    const bool png = n >= 4 && buf[0] == 0x89 && buf[1] == 'P', jpg = n >= 2 && buf[0] == 0xFF && buf[1] == 0xD8;
    if (!png && !jpg) { free(buf); res->err = "FORMAT INCONNU"; return false; }
    int w = 0, h = 0, ch = 0;
    uint8_t* rgba = stbi_load_from_memory(buf, (int)n, &w, &h, &ch, 4);
    free(buf);
    if (!rgba) {
        const char* why = stbi_failure_reason();
        (void)why;
        res->err = jpg ? "JPEG ILLISIBLE" : "PNG ILLISIBLE";
        return false;
    }
    res->srcW = w; res->srcH = h;
    uint8_t* rgb = (uint8_t*)malloc((size_t)w * h * 3);
    for (size_t i = 0; i < (size_t)w * h; i++) {   // (alpha over black, as the board)
        const uint32_t a = rgba[i * 4 + 3];
        for (int k = 0; k < 3; k++) rgb[i * 3 + k] = (uint8_t)(rgba[i * 4 + k] * a / 255);
    }
    stbi_image_free(rgba);
    ImgPlace pl; pl.out = out; pl.rot = view.rot & 3;
    ImgSink sink;
    if (!sink.begin(w, h, w, h, view, &pl)) { free(rgb); res->err = "MEMOIRE PLEINE"; return false; }
    for (int y = 0; y < h && !sink.pastEnd(y); y++) {
        sink.flush(y); sink.add(0, y, rgb + (size_t)y * w * 3, w);
        if (ctl) ctl->pct = (uint8_t)(100 * (y + 1) / h);
    }
    sink.finish();
    sink.end();
    free(rgb);
    return true;
}

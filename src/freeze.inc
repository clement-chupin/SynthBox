// ==================== THE TRACKS' CACHE (2026-12-27) ====================
// The owner: "dès qu'on veut quitter le mode et garder le son, mettre en cache le mode gourmand si jamais on veut accéder à un autre mode
// gourmand". A track playing its pattern in the background (FM1, DX7, RACK, SERUM, SIREN, the drums) is recorded over one loop, before the
// master FX, compressed 2:1 or 4:1 (ADPCM, 44 or 22 KB a second and a channel) in the free PSRAM, then played back in place of its engine: ~1 %
// of the block instead of 10..50 %. This file is the audio side (included by audio_engine.cpp before the render): it knows loops of
// frames, nothing of patterns. When to record, play or give back is src/freeze_ui.inc's.
//
// One loop a unit (FRZ_*). The UI owns the memory and posts one command at a time (cmd, taken at a block's start, 0 once done); the audio
// task owns the positions. A capture starts at any moment of the pattern (index 0 = then), lasts the loop's L frames, then kXf more, blended
// over its first ones: the seam between the end and the start. The sources stay rendered: silent (the UI stops their notes), they cost
// nothing (each engine's own idle test).
struct FrzHead { uint32_t pos, blk; int off; int pred[2], idx[2]; };          // a place in a loop and its ADPCM state
struct FrzLoop {
    std::atomic<int> cmd{0}, st{FRZ_NONE}, fail{0};                             // FRZC_*, FRZ_*, FRZF_*
    uint8_t *pg[64]; int pages;                                                  // FRZ_PAGE bytes each: 64 ADPCM blocks of 128 bytes
    uint8_t arena[8];                                                            // a bit a page: from the arena (else the system's PSRAM)
    uint32_t len; int ch; int32_t gain0;                                         // frames, channels, the bus's gain when recorded (Q12)
    int bn;                                                                      // samples an ADPCM block: 248 (4 bits) or 124 (8 bits)
    FrzHead w, r, r2; uint32_t done; int peak;                                   // recorded frames; the write head, the read heads
    int xf;                                                                      // > 0: r2 (the new place) fades in over what is left of kFrzSeek
    int32_t play, live;                                                          // Q15: the loop's and the engine's levels, ramped
    std::atomic<int> want{0};                                                    // 1: the loop plays, the engine is silent
    std::atomic<uint32_t> seekTo{0}, posAt{0}, posUs{0};
};
enum { FRZC_NONE, FRZC_CAPTURE, FRZC_PLAY, FRZC_LIVE, FRZC_DROP, FRZC_SEEK };
// In internal RAM on the board, code and tables (measured 2026-12-31: from the flash, recording FM1 + DRUMS took the audio core past its block)
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#define FRZ_HOT __attribute__((noinline)) IRAM_ATTR
#define FRZ_TAB DRAM_ATTR
#else
#define FRZ_HOT
#define FRZ_TAB
#endif
static FrzLoop *g_frz = nullptr;                                                 // [FRZ_UNITS], PSRAM, at the first capture
static std::atomic<bool> g_frzOn{false};
static constexpr int FRZ_PAGE = 8192, kFrzBlkN = 248;                             // a page: 64 blocks of 128 bytes
static constexpr int kFrzXf = 2 * kFrzBlkN, kFrzSeek = 512, kFrzRamp = 32767 / 16;   // the seam (11 ms), a move's fade, the levels' step a block (~12 ms)
static FRZ_TAB const int16_t kImaStep[89] = {7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,
    209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,
    4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
static FRZ_TAB const int8_t kImaIdx[8] = {-1, -1, -1, -1, 2, 4, 6, 8};

static inline uint8_t *frzBlk(const FrzLoop &f, uint32_t blk, int c) { const uint32_t b = blk * (uint32_t)f.ch + (uint32_t)c; return f.pg[b >> 6] + (b & 63) * 128; }
static inline void imaStep(int code, int &pred, int &idx) {
    const int s = kImaStep[idx];
    int d = s >> 3;
    if (code & 4) d += s;
    if (code & 2) d += s >> 1;
    if (code & 1) d += s >> 2;
    pred += code & 8 ? -d : d;
    pred = pred > 32767 ? 32767 : pred < -32768 ? -32768 : pred;
    idx += kImaIdx[code & 7];
    idx = idx < 0 ? 0 : idx > 88 ? 88 : idx;
}
// 8 bits a sample (the memory allowing): the same law, four times finer and four times faster (up to 8 steps at once). 4 bits round off a
// saw's edge (-6 dB past 9 kHz on FM1's brightest sounds, 2026-12-27).
static inline void imaStep8(int code, int &pred, int &idx) {
    const int m = code & 127, d = ((2 * m + 1) * kImaStep[idx]) >> 5;
    pred += code & 128 ? -d : d;
    pred = pred > 32767 ? 32767 : pred < -32768 ? -32768 : pred;
    const int c = m >> 2;
    idx += c < 8 ? kImaIdx[c] : 8 + (c >> 2);
    idx = idx < 0 ? 0 : idx > 88 ? 88 : idx;
}
static inline void frzNext(const FrzLoop &f, FrzHead &h, int n) {
    h.pos += (uint32_t)n; h.off += n;
    if (h.pos >= f.len) { h.pos = 0; h.blk = 0; h.off = 0; }
    else if (h.off >= f.bn) { h.off = 0; h.blk++; }
}
static inline int frzSpan(const FrzLoop &f, const FrzHead &h, int n) {            // up to the ADPCM block's or the loop's end
    int m = f.bn - h.off;
    if ((uint32_t)m > f.len - h.pos) m = (int)(f.len - h.pos);
    return m < n ? m : n;
}
static FRZ_HOT void frzPut(FrzLoop &f, FrzHead &h, const q15 (*in)[kBlock], int n) {
    for (int k = 0; k < n; ) {
        const int m = frzSpan(f, h, n - k);
        for (int c = 0; c < f.ch; c++) {
            uint8_t *b = frzBlk(f, h.blk, c);
            int pred = h.pred[c], idx = h.idx[c];
            if (!h.off) { b[0] = (uint8_t)pred; b[1] = (uint8_t)(pred >> 8); b[2] = (uint8_t)idx; b[3] = 0; }   // each block starts alone
            if (f.bn != kFrzBlkN) {
                for (int i = 0; i < m; i++) {
                    int d = in[c][k + i] - pred, code = 0;
                    if (d < 0) { code = 128; d = -d; }
                    const int q = (int)(((uint32_t)d << 4) / (uint32_t)kImaStep[idx]);
                    code |= q > 127 ? 127 : q;
                    imaStep8(code, pred, idx);
                    b[4 + h.off + i] = (uint8_t)code;
                }
            } else for (int i = 0; i < m; i++) {
                int d = in[c][k + i] - pred, code = 0, s = kImaStep[idx];
                if (d < 0) { code = 8; d = -d; }
                if (d >= s) { code |= 4; d -= s; }
                s >>= 1; if (d >= s) { code |= 2; d -= s; }
                s >>= 1; if (d >= s) code |= 1;
                imaStep(code, pred, idx);
                uint8_t &o = b[4 + ((h.off + i) >> 1)];
                o = (h.off + i) & 1 ? (uint8_t)((o & 15) | (code << 4)) : (uint8_t)((o & 0xF0) | code);
            }
            h.pred[c] = pred; h.idx[c] = idx;
        }
        frzNext(f, h, m); k += m;
    }
}
static FRZ_HOT void frzGet(const FrzLoop &f, FrzHead &h, q15 (*out)[kBlock], int n) {
    for (int k = 0; k < n; ) {
        const int m = frzSpan(f, h, n - k);
        for (int c = 0; c < f.ch; c++) {
            const uint8_t *b = frzBlk(f, h.blk, c);
            int pred = h.pred[c], idx = h.idx[c];
            if (!h.off) { pred = (int16_t)(b[0] | b[1] << 8); idx = b[2] > 88 ? 88 : b[2]; }
            if (f.bn != kFrzBlkN) for (int i = 0; i < m; i++) { imaStep8(b[4 + h.off + i], pred, idx); out[c][k + i] = (q15)pred; }
            else for (int i = 0; i < m; i++) { const int o = h.off + i; imaStep(o & 1 ? b[4 + (o >> 1)] >> 4 : b[4 + (o >> 1)] & 15, pred, idx); out[c][k + i] = (q15)pred; }
            h.pred[c] = pred; h.idx[c] = idx;
        }
        frzNext(f, h, m); k += m;
    }
}
static void frzPlace(const FrzLoop &f, FrzHead &h, uint32_t pos) {                 // a head at pos: its block's start, then decoded up to it
    q15 skip[2][kBlock];
    h = FrzHead{};
    h.blk = pos / (uint32_t)f.bn; h.pos = h.blk * (uint32_t)f.bn;
    for (int left = (int)(pos - h.pos); left > 0; ) { const int m = left < kBlock ? left : kBlock; frzGet(f, h, skip, m); left -= m; }
}
static inline q15 frzSat(int32_t x) { return (q15)(x > 32767 ? 32767 : x < -32768 ? -32768 : x); }

// One unit's block, after every engine: own[]: its sources' blocks (L, R; R == L: mono), extra: heard on its bus but not muted with it (the
// Pads' drums: null when other pads sound: taint). bus: its MASTER track, whose gain is already in the blocks.
static FRZ_HOT void frzUnit(FrzLoop &f, q15 *const own[][2], int nOwn, const q15 *exL, const q15 *exR, bool taint, int bus) {
    if (f.st.load(std::memory_order_relaxed) == FRZ_NONE && !f.cmd.load(std::memory_order_relaxed)) return;
    const int32_t gain = g_busGainQ12[bus].load(std::memory_order_relaxed);
    switch (f.cmd.load(std::memory_order_acquire)) {
        case FRZC_CAPTURE: f.w = FrzHead{}; f.done = 0; f.peak = 0; f.gain0 = gain; f.fail.store(gain < 64 ? FRZF_CHANGED : 0); f.st.store(gain < 64 ? FRZ_FAILED : FRZ_CAPTURING); f.play = 0; f.live = 32767; f.want.store(0); f.cmd.store(0, std::memory_order_release); break;
        case FRZC_PLAY: frzPlace(f, f.r, f.w.pos); f.xf = 0; f.want.store(1); f.st.store(FRZ_PLAYING); f.cmd.store(0, std::memory_order_release); break;
        case FRZC_LIVE: f.want.store(0); f.cmd.store(0, std::memory_order_release); break;
        case FRZC_SEEK: if (f.st.load() == FRZ_PLAYING) { frzPlace(f, f.r2, f.seekTo.load() % f.len); f.xf = kFrzSeek; } f.cmd.store(0, std::memory_order_release); break;
        case FRZC_DROP: f.st.store(FRZ_NONE); f.want.store(0); f.play = 0; f.live = 32767; f.cmd.store(0, std::memory_order_release); return;
        default: break;
    }
    const int st = f.st.load(std::memory_order_relaxed);
    q15 t[2][kBlock];
    if (st == FRZ_CAPTURING) {
        int32_t side = 0;
        for (int k = 0; k < kBlock; k++) {
            int32_t l = exL ? exL[k] : 0, r = exR ? exR[k] : 0;
            for (int j = 0; j < nOwn; j++) { l += own[j][0][k]; r += own[j][1][k]; }
            const int32_t s = l > r ? l - r : r - l;
            if (s > side) side = s;
            if (f.ch == 1) l = (l + r) >> 1;
            t[0][k] = frzSat(l); t[1][k] = frzSat(r);
            const int a = l < 0 ? -l : l; if (a > f.peak) f.peak = a;
        }
        if (taint || gain != f.gain0) { f.fail.store(FRZF_CHANGED); f.st.store(FRZ_FAILED); return; }
        if (f.ch == 1 && side > 48 && !g_monoBlk) { f.fail.store(FRZF_STEREO); f.st.store(FRZ_FAILED); return; }   // (again, on two channels)
        int k0 = 0;
        if (f.done < f.len) {
            k0 = f.len - f.done < (uint32_t)kBlock ? (int)(f.len - f.done) : kBlock;
            frzPut(f, f.w, t, k0);
            f.done += (uint32_t)k0;
            if (f.done == f.len) { f.r = FrzHead{}; }                               // (the write head is back at 0, its ADPCM state running on)
        }
        if (k0 < kBlock) {                                                          // the seam: what follows the end fades into the start
            q15 o[2][kBlock], u[2][kBlock];
            int n = kBlock - k0; const int x = (int)(f.done - f.len);
            if (n > kFrzXf - x) n = kFrzXf - x;
            frzGet(f, f.r, o, n);
            for (int c = 0; c < f.ch; c++) for (int k = 0; k < n; k++) { const int32_t w = (x + k) * 32767 / kFrzXf; u[c][k] = (q15)((t[c][k0 + k] * (32767 - w) + o[c][k] * w) >> 15); }
            frzPut(f, f.w, u, n);
            f.done += (uint32_t)n;
            if (f.done >= f.len + (uint32_t)kFrzXf) {                                 // ready: the write head goes on alone, the loop's place
                f.w.pos = (uint32_t)kFrzXf + (uint32_t)(kBlock - k0 - n); if (f.w.pos >= f.len) f.w.pos -= f.len;
                f.st.store(FRZ_READY, std::memory_order_release);
            }
        }
    } else if (st == FRZ_READY || st == FRZ_PLAYING) {                              // the loop's place, counted on whether it is heard or not
        f.w.pos += kBlock; if (f.w.pos >= f.len) f.w.pos -= f.len;
    }
    if (st == FRZ_PLAYING) {
        const bool on = f.want.load(std::memory_order_relaxed) != 0;
        const int32_t p0 = f.play, l0 = f.live;
        f.play = on ? (p0 + kFrzRamp > 32767 ? 32767 : p0 + kFrzRamp) : (p0 < kFrzRamp ? 0 : p0 - kFrzRamp);
        f.live = 32767 - f.play;
        frzGet(f, f.r, t, kBlock);
        if (f.xf > 0) {
            q15 v[2][kBlock];
            frzGet(f, f.r2, v, kBlock);
            for (int c = 0; c < f.ch; c++) for (int k = 0; k < kBlock; k++) { const int32_t w = (f.xf - k) * 64; t[c][k] = (q15)((t[c][k] * w + v[c][k] * (32768 - w)) >> 15); }
            if ((f.xf -= kBlock) <= 0) { f.r = f.r2; f.w.pos = f.r.pos; }
        }
        // MASTER's gain now over the one recorded (16: +24 dB at most)
        const int32_t g = gain == f.gain0 ? 4096 : (int32_t)((float)gain * 4096.0f / (float)f.gain0 > 65536.0f ? 65536.0f : (float)gain * 4096.0f / (float)f.gain0);
        int32_t pk = 0;
        const bool mono = own[0][0] == own[0][1];
        for (int k = 0; k < kBlock; k++) {
            const int32_t w = (p0 * (kBlock - k) + f.play * k) >> 5, e = (l0 * (kBlock - k) + f.live * k) >> 5;
            for (int j = 0; j < nOwn; j++) { own[j][0][k] = (q15)((own[j][0][k] * e) >> 15); if (!mono) own[j][1][k] = (q15)((own[j][1][k] * e) >> 15); }
            const int32_t l = ((int32_t)(((int64_t)t[0][k] * g) >> 12) * (w >> 3)) >> 12, r = f.ch == 2 ? ((int32_t)(((int64_t)t[1][k] * g) >> 12) * (w >> 3)) >> 12 : l;
            own[0][0][k] = frzSat(own[0][0][k] + l);
            if (!mono) own[0][1][k] = frzSat(own[0][1][k] + r);
            const int32_t a = l < 0 ? -l : l; if (a > pk) pk = a;
        }
        mixPeakKeep(bus, pk);
        if (!on && !f.play) f.st.store(FRZ_READY, std::memory_order_release);        // the engine alone again; the loop kept
    }
    f.posAt.store(st == FRZ_CAPTURING ? f.w.pos : f.st.load() == FRZ_PLAYING ? f.r.pos : f.w.pos, std::memory_order_relaxed);
    f.posUs.store(micros(), std::memory_order_release);
}

// ---- the UI's side (loop() only) ----
static std::mutex g_frzMux;
static constexpr size_t kFrzKeep = 88 * 1024, kFrzArenaKeep = 150 * 1024;      // what stays free: for the modes (the system's PSRAM), RACK's graphs and the FX (the arena)
static uint8_t *frzPage(bool *fromArena) {
    *fromArena = false;
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    if (heap_caps_get_free_size(MALLOC_CAP_SPIRAM) > kFrzKeep + FRZ_PAGE) if (void *p = heap_caps_malloc(FRZ_PAGE, MALLOC_CAP_SPIRAM)) return (uint8_t *)p;
#else
    {   // (the simulator: the board's ~170 KB past the reserve, 2026-12-27)
        int n = 0;
        for (int u = 0; u < FRZ_UNITS; u++) for (int i = 0; i < g_frz[u].pages; i++) n += !((g_frz[u].arena[i >> 3] >> (i & 7)) & 1);
        if (n < 21) return (uint8_t *)malloc(FRZ_PAGE);
    }
#endif
    std::lock_guard<ArenaLock> al(g_arenaMtx);
    if (g_arena.largest_free() < kFrzArenaKeep + FRZ_PAGE) return nullptr;
    *fromArena = true;
    return (uint8_t *)g_arena.alloc(FRZ_PAGE);
}
static int frzRoom() {   // the pages that can still be taken (about)
    int n = 0;
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    const size_t fr = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
    if (fr > kFrzKeep) n += (int)((fr - kFrzKeep) / (FRZ_PAGE + 16));
#else
    n = 21;
    for (int u = 0; u < FRZ_UNITS; u++) for (int i = 0; i < g_frz[u].pages; i++) n -= !((g_frz[u].arena[i >> 3] >> (i & 7)) & 1);
#endif
    std::lock_guard<ArenaLock> al(g_arenaMtx);
    const size_t a = g_arena.largest_free();
    return n + (a > kFrzArenaKeep ? (int)((a - kFrzArenaKeep) / (FRZ_PAGE + 16)) : 0);
}
static void frzFree(FrzLoop &f) {   // (g_frzMux held, the audio task no longer on it)
    for (int i = 0; i < f.pages; i++) {
        if ((f.arena[i >> 3] >> (i & 7)) & 1) { std::lock_guard<ArenaLock> al(g_arenaMtx); g_arena.free(f.pg[i]); }
        else free(f.pg[i]);
    }
    f.pages = 0; memset(f.arena, 0, sizeof f.arena);
}
int audioFrzState(int u) { return g_frz && u >= 0 && u < FRZ_UNITS ? (g_frz[u].cmd.load() ? FRZ_BUSY : g_frz[u].st.load(std::memory_order_acquire)) : FRZ_NONE; }
int audioFrzFail(int u) { return g_frz ? g_frz[u].fail.load() : 0; }
bool audioFrzHeard(int u) { return g_frz && g_frz[u].want.load() && g_frz[u].st.load() == FRZ_PLAYING; }
int audioFrzKB() { int n = 0; if (g_frz) for (int u = 0; u < FRZ_UNITS; u++) n += g_frz[u].pages; return n * FRZ_PAGE / 1024; }
bool audioFrzCapture(int u, uint32_t frames, bool stereo) {   // false: no memory for it, or not now
    if (frames < 4 * kFrzXf) return false;
    std::lock_guard<std::mutex> lk(g_frzMux);
    if (!g_frz) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
        void *m = heap_caps_calloc(FRZ_UNITS, sizeof(FrzLoop), MALLOC_CAP_SPIRAM);
#else
        void *m = calloc(FRZ_UNITS, sizeof(FrzLoop));
#endif
        if (!m) return false;
        FrzLoop *a = static_cast<FrzLoop *>(m);
        for (int i = 0; i < FRZ_UNITS; i++) { new (&a[i]) FrzLoop(); a[i].live = 32767; a[i].pages = 0; memset(a[i].arena, 0, sizeof a[i].arena); }
        g_frz = a;
    }
    FrzLoop &f = g_frz[u];
    if (f.cmd.load() || f.st.load() != FRZ_NONE) return false;
    frzFree(f);
    const int ch = stereo ? 2 : 1;
    for (int bn : {kFrzBlkN / 2, kFrzBlkN}) {                                        // 8 bits a sample while it leaves as much for the others, else 4
        const int need = (int)(((frames + (uint32_t)bn - 1) / (uint32_t)bn * (uint32_t)ch + 63) / 64);
        if (need > 64 || (bn != kFrzBlkN && need * 2 > frzRoom())) continue;
        for (int i = 0; i < need; i++) {
            bool ar; uint8_t *p = frzPage(&ar);
            if (!p) { frzFree(f); break; }
            f.pg[i] = p; if (ar) f.arena[i >> 3] |= (uint8_t)(1 << (i & 7));
            f.pages = i + 1;
        }
        if (f.pages == need) { f.bn = bn; break; }
    }
    if (!f.pages) return false;
    f.len = frames; f.ch = ch;
    f.cmd.store(FRZC_CAPTURE, std::memory_order_release);
    g_frzOn.store(true, std::memory_order_release);
    return true;
}
static bool frzPost(int u, int c) { if (!g_frz || g_frz[u].cmd.load(std::memory_order_acquire)) return false; g_frz[u].cmd.store(c, std::memory_order_release); return true; }
bool audioFrzPlay(int u) { std::lock_guard<std::mutex> lk(g_frzMux); return audioFrzState(u) == FRZ_READY && frzPost(u, FRZC_PLAY); }
bool audioFrzLive(int u) { return frzPost(u, FRZC_LIVE); }
bool audioFrzDrop(int u) { return frzPost(u, FRZC_DROP); }
bool audioFrzSeek(int u, uint32_t pos) { if (!g_frz || g_frz[u].cmd.load()) return false; g_frz[u].seekTo.store(pos); return frzPost(u, FRZC_SEEK); }
bool audioFrzPos(int u, uint32_t *pos, uint32_t *us, uint32_t *len) {
    if (!g_frz) return false;
    const FrzLoop &f = g_frz[u];
    const uint32_t a = f.posUs.load(std::memory_order_acquire);
    *pos = f.posAt.load(); *us = a; *len = f.len;
    return f.posUs.load() == a;
}
void audioFrzService() {   // loop(): the memory of the loops dropped
    if (!g_frz) return;
    std::lock_guard<std::mutex> lk(g_frzMux);
    bool any = false;
    for (int u = 0; u < FRZ_UNITS; u++) {
        FrzLoop &f = g_frz[u];
        if (!f.cmd.load() && f.st.load(std::memory_order_acquire) == FRZ_NONE) { if (f.pages) frzFree(f); }
        else any = true;
    }
    if (!any) g_frzOn.store(false, std::memory_order_release);
}
// Someone needs memory now (a mode's patterns, RACK's graph, an FX's delay): the loops that are ready but not heard are given back at once;
// those heard are asked back (freeze_ui.inc turns them live, their engine sounds again). True: something was freed, try again.
static std::atomic<bool> g_frzWantMem{false};
bool audioFrzGiveBack() {
    if (!g_frz) return false;
    std::lock_guard<std::mutex> lk(g_frzMux);
    bool freed = false;
    for (int u = 0; u < FRZ_UNITS; u++) {
        FrzLoop &f = g_frz[u];
        if (f.cmd.load() || f.st.load(std::memory_order_acquire) != FRZ_READY || !f.pages) continue;
        f.st.store(FRZ_NONE, std::memory_order_release);   // (READY: the audio task reads no page of it)
        frzFree(f); freed = true;
    }
    for (int u = 0; u < FRZ_UNITS; u++) if (g_frz[u].pages) g_frzWantMem.store(true);
    return freed;
}
bool audioFrzMemAsked() { return g_frzWantMem.exchange(false); }

// On-board WAV/MP3 -> .smp conversion — see smp_import.h.
#include "smp_import.h"
#include "audio_engine.h"   // KEY_ERR_*

#include <Arduino.h>
#include "grv_sd.h"
#include "sd_reserve.h"   // SdWriteGuard: the card's writes find internal RAM
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <new>
#include <atomic>

#include "mp3dec.h"
#include "engine/sampler/smp_format.h"

#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <esp_heap_caps.h>
#endif

using namespace sc;

namespace {

// GrvEP-fusion's own tag in the header block, past smp_format.h's last field (the peaks end at byte 164); the
// engine's parser never reads it. "GRV1", converter version, source size, the SMP_WAVE_BINS overview, then "PK" and
// the length of the block-peak trailer (one byte per 4 KB audio block, appended after the audio: the zoomed views of
// a long file). A cache written before the trailer existed has zeros there and simply has no zoomed view.
constexpr uint32_t kGrvTagOffset = 256;
constexpr uint32_t kGrvPeaksTag = 12 + SMP_WAVE_BINS;
constexpr uint32_t kConverterVersion = 1;
constexpr int kInBytes = 8192;                                     // WAV read / MP3 feed buffer
constexpr int kMp3FrameSamples = MAX_NGRAN * MAX_NCHAN * MAX_NSAMP;
constexpr int32_t kTargetPeak = 29205;                             // about -1 dBFS
constexpr uint32_t kFadeInFrames = 32;                             // GrvEP's applyBufferFades(): no click at the start
constexpr uint32_t kMaxStoredRate = 50000;                         // a WAV above it is halved (SmpImporter::halve())

File& asFile(void* p) { return *static_cast<File*>(p); }

uint32_t fnv1a(const char* s) {
    uint32_t h = 2166136261u;
    while (*s) { h ^= static_cast<uint8_t>(*s++); h *= 16777619u; }
    return h;
}

bool endsWithNoCase(const char* s, const char* ext) {
    size_t n = strlen(s), m = strlen(ext);
    if (n < m) return false;
    for (size_t i = 0; i < m; i++)
        if (tolower(static_cast<unsigned char>(s[n - m + i])) != tolower(static_cast<unsigned char>(ext[i]))) return false;
    return true;
}

uint32_t sourceSize(const char* src) {
    File f = SD.open(src, FILE_READ);
    if (!f) return 0;
    uint32_t s = f.size();
    f.close();
    return s;
}

// The max of `in` over `bins` equal ranges (at least one entry each).
void reducePeaks(const uint8_t* in, uint32_t n, uint8_t* out, int bins) {
    for (int b = 0; b < bins; b++) {
        uint32_t lo = static_cast<uint32_t>(static_cast<uint64_t>(n) * b / bins);
        uint32_t hi = static_cast<uint32_t>(static_cast<uint64_t>(n) * (b + 1) / bins);
        if (hi <= lo) hi = lo + 1;
        uint8_t m = 0;
        for (uint32_t i = lo; i < hi && i < n; i++) if (in[i] > m) m = in[i];
        out[b] = m;
    }
}

}  // namespace

void* smpBigAlloc(size_t n) {
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    if (void* p = heap_caps_malloc(n, MALLOC_CAP_SPIRAM)) return p;
#endif
    return malloc(n);
}

static size_t s_staticBytes = 0;   // constant-initialized: safe from another file's static initialization
void* smpStaticAlloc(size_t n) {
    void* p = smpBigAlloc(n);
    if (!p) abort();               // before setup(): nothing to show it on, and every table is needed
    memset(p, 0, n);
    s_staticBytes += n;
    return p;
}
size_t smpStaticBytes() { return s_staticBytes; }

void smpCachePath(const char* src, char* out, size_t n) {
    snprintf(out, n, SMP_CACHE_DIR "/%08lx.smp", static_cast<unsigned long>(fnv1a(src)));
}

bool smpCacheValid(const char* src, const char* cache, uint8_t* wave, uint32_t* frames, uint32_t* rate,
                   uint8_t** blockPeaks, uint32_t* blockPeakCount) {
    if (blockPeaks) *blockPeaks = nullptr;
    if (blockPeakCount) *blockPeakCount = 0;
    File f = SD.open(cache, FILE_READ);
    if (!f) return false;
    f.setBufferSize(512);   // (not the default 4 KB of internal RAM while the source is opened too: 400 bytes were left, 2027-01-02)
    uint8_t* hdr = static_cast<uint8_t*>(smpBigAlloc(kSmpBlockBytes));
    if (!hdr) { f.close(); return false; }
    const bool read = f.read(hdr, kSmpBlockBytes) == static_cast<int>(kSmpBlockBytes);
    const uint32_t size = f.size();
    SmpHeader h;
    const uint8_t* t = hdr + kGrvTagOffset;
    bool ok = read && smp_parse_header(hdr, kSmpBlockBytes, h) && size >= h.file_bytes()
              && memcmp(t, "GRV1", 4) == 0 && get32(t + 4) == kConverterVersion
              && h.sample_rate <= kMaxStoredRate;                         // a 96 kHz cache from before: converted again
    if (!ok)   // (a cache there but refused: why, 2026-12-11: the board converted every SAMPL take again)
        Serial.printf("smp: %s refused: read %d, header %d, size %u / %u, tag %d, version %u, rate %u\n", cache, (int)read,
                      (int)smp_parse_header(hdr, kSmpBlockBytes, h), (unsigned)size, (unsigned)h.file_bytes(), (int)(memcmp(t, "GRV1", 4) == 0),
                      (unsigned)get32(t + 4), (unsigned)h.sample_rate);
    if (ok) {
        const uint32_t srcSize = sourceSize(src);
        ok = srcSize != 0 && get32(t + 8) == srcSize;
        if (!ok) Serial.printf("smp: %s refused: source %s is %u bytes, the cache was made for %u\n", cache, src, (unsigned)srcSize, (unsigned)get32(t + 8));
    }
    if (ok) {
        if (wave) memcpy(wave, t + 12, SMP_WAVE_BINS);
        if (frames) *frames = h.frames;
        if (rate) *rate = h.sample_rate;
        const uint32_t n = memcmp(t + kGrvPeaksTag, "PK", 2) == 0 ? get32(t + kGrvPeaksTag + 2) : 0;
        if (blockPeaks && n && n == h.blocks() && size >= h.file_bytes() + n && f.seek(h.file_bytes())) {
            uint8_t* p = static_cast<uint8_t*>(smpBigAlloc(n));
            if (p && f.read(p, n) == static_cast<int>(n)) { *blockPeaks = p; if (blockPeakCount) *blockPeakCount = n; }
            else free(p);
        }
    }
    f.close();
    free(hdr);
    return ok;
}

bool SmpImporter::begin(const char* src, const char* cache, bool normalize) {
    SdWriteGuard g_;
    abort();
    err_ = KEY_ERR_IO;
    frames_ = blocks_ = normBlk_ = srcSize_ = rate_ = 0;
    outN_ = pendN_ = pendPos_ = 0;
    peak_ = 0;
    gainQ15_ = 32767;
    normalize_ = normalize;
    eof_ = false;
    consErr_ = 0;
    inLeft_ = 0;
    snprintf(dst_, sizeof dst_, "%s", cache);
    snprintf(tmp_, sizeof tmp_, "%s.tmp", cache);

    in_ = static_cast<uint8_t*>(smpBigAlloc(kInBytes));
    blockPeakCap_ = 256;
    peakStride_ = 1;
    blockPeak_ = static_cast<uint8_t*>(smpBigAlloc(blockPeakCap_));
    if (!in_ || !blockPeak_) { fail(KEY_ERR_ALLOC); return false; }
    inPtr_ = in_;

    srcFile_ = new (std::nothrow) File(SD.open(src, FILE_READ));
    if (!srcFile_ || !asFile(srcFile_)) { Serial.printf("smp: %s: cannot open the source\n", src); fail(KEY_ERR_IO); return false; }
    asFile(srcFile_).setBufferSize(512);
    srcSize_ = asFile(srcFile_).size();
    if (srcSize_ <= 44) { Serial.printf("smp: %s: empty (%u bytes)\n", src, (unsigned)srcSize_); fail(KEY_ERR_EMPTY); return false; }
    mp3_ = endsWithNoCase(src, ".mp3");
    if (!(mp3_ ? openMp3() : openWav())) { fail(err_); return false; }

    SD.mkdir("/grvsmp");
    SD.mkdir(SMP_CACHE_DIR);
    SD.remove(tmp_);
    dstFile_ = new (std::nothrow) File(SD.open(tmp_, "w+b"));
    if (!dstFile_ || !asFile(dstFile_)) { Serial.printf("smp: %s: cannot create (card full? FAT?)\n", tmp_); fail(KEY_ERR_IO); return false; }
    asFile(dstFile_).setBufferSize(512);  // (a 512-byte stdio buffer: the default 4 KB of internal RAM left the card's writes none, 2026-12-25)
    memset(out_, 0, sizeof out_);                                   // header placeholder, rewritten by finish()
    if (asFile(dstFile_).write(reinterpret_cast<const uint8_t*>(out_), kSmpBlockBytes) != kSmpBlockBytes) { Serial.printf("smp: %s: first write failed\n", tmp_); fail(KEY_ERR_IO); return false; }
    phase_ = DECODE;
    return true;
}

// The share done: the source's bytes read while decoding (95 % of the bar), the normalisation pass after it (the last 4 %).
uint8_t SmpImporter::percent() const {
    switch (phase_) {
        case DECODE: {
            if (!srcFile_ || !srcSize_) return 0;
            const uint32_t pos = asFile(srcFile_).position();
            return static_cast<uint8_t>(pos >= srcSize_ ? 95 : (uint64_t)pos * 95u / srcSize_);
        }
        case NORMALIZE: return static_cast<uint8_t>(95 + (blocks_ ? (uint64_t)normBlk_ * 4u / blocks_ : 0));
        case FINISH:    return 99;
        default:        return 0;
    }
}

bool SmpImporter::openWav() {
    File& f = asFile(srcFile_);
    uint8_t h[12];
    if (f.read(h, 12) != 12 || memcmp(h, "RIFF", 4) != 0 || memcmp(h + 8, "WAVE", 4) != 0) { err_ = KEY_ERR_FORMAT; return false; }
    bool haveFmt = false;
    for (;;) {
        uint8_t c[8];
        if (f.read(c, 8) != 8) { err_ = KEY_ERR_FORMAT; return false; }
        const uint32_t len = get32(c + 4);
        if (memcmp(c, "fmt ", 4) == 0) {
            uint8_t fm[40] = {};
            const uint32_t rd = len < sizeof fm ? len : static_cast<uint32_t>(sizeof fm);
            if (rd < 16 || f.read(fm, rd) != static_cast<int>(rd)) { err_ = KEY_ERR_FORMAT; return false; }
            uint16_t fmt = static_cast<uint16_t>(get16(fm));
            if (fmt == 0xFFFE && rd >= 26) fmt = static_cast<uint16_t>(get16(fm + 24));   // WAVE_FORMAT_EXTENSIBLE: the sub-format GUID
            channels_ = static_cast<uint16_t>(get16(fm + 2));
            rate_ = get32(fm + 4);
            decimStages_ = 0; memset(dHist_, 0, sizeof dHist_); memset(dOdd_, 0, sizeof dOdd_);
            while (rate_ > kMaxStoredRate && decimStages_ < 2) { rate_ /= 2; decimStages_++; }
            bits_ = static_cast<uint16_t>(get16(fm + 14));
            float_ = fmt == 3;
            const bool bitsOk = float_ ? bits_ == 32 : (bits_ == 8 || bits_ == 16 || bits_ == 24 || bits_ == 32);
            if ((fmt != 1 && fmt != 3) || channels_ == 0 || channels_ > 8 || rate_ == 0 || !bitsOk) { err_ = KEY_ERR_FORMAT; return false; }
            haveFmt = true;
            const uint32_t skip = (len - rd) + (len & 1);
            if (skip && !f.seek(f.position() + skip)) { err_ = KEY_ERR_FORMAT; return false; }
        } else if (memcmp(c, "data", 4) == 0) {
            if (!haveFmt) { err_ = KEY_ERR_FORMAT; return false; }
            const uint32_t rem = f.size() - f.position();
            dataLeft_ = (len == 0 || len > rem) ? rem : len;             // streamed writers leave 0 / 0xFFFFFFFF here
            return true;
        } else if (!f.seek(f.position() + len + (len & 1))) {
            err_ = KEY_ERR_FORMAT;
            return false;
        }
    }
}

bool SmpImporter::openMp3() {
    File& f = asFile(srcFile_);
    uint8_t id3[10];
    uint32_t start = 0;
    if (f.read(id3, 10) == 10 && memcmp(id3, "ID3", 3) == 0) {          // skip an ID3v2 tag (syncsafe size, optional footer)
        start = ((id3[6] & 0x7Fu) << 21) | ((id3[7] & 0x7Fu) << 14) | ((id3[8] & 0x7Fu) << 7) | (id3[9] & 0x7Fu);
        start += 10 + ((id3[5] & 0x10) ? 10 : 0);
    }
    if (!f.seek(start)) { err_ = KEY_ERR_FORMAT; return false; }
    // The Helix decoder makes a dozen allocations, each under the 4 KB threshold below which ESP-IDF's malloc() picks internal
    // RAM: ~8.6 KB of it, measured, out of ~11 KB left after boot — enough that any other file opened during a conversion
    // (newlib's per-FILE lock is internal) aborted. Let them go to PSRAM for the duration of this call.
#if defined(ESP_PLATFORM) && !defined(SIMULATOR)
    heap_caps_malloc_extmem_enable(32);
    dec_ = MP3InitDecoder();
    heap_caps_malloc_extmem_enable(CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL);
#else
    dec_ = MP3InitDecoder();
#endif
    pend_ = static_cast<int16_t*>(smpBigAlloc(kMp3FrameSamples * sizeof(int16_t)));
    if (!dec_ || !pend_) { err_ = KEY_ERR_ALLOC; return false; }
    // refill() inline: the first fill
    const int rd = f.read(in_, kInBytes);
    inLeft_ = rd > 0 ? rd : 0;
    if (inLeft_ < kInBytes) eof_ = true;
    const int sync = MP3FindSyncWord(inPtr_, inLeft_);
    if (sync < 0) { err_ = KEY_ERR_FORMAT; return false; }
    inPtr_ += sync;
    inLeft_ -= sync;
    return true;
}

// One source frame (any format) -> out_, with the fade-in and the peak.
#define SMP_PUSH(v)                                                                           \
    do {                                                                                      \
        int32_t s_ = (v);                                                                     \
        const uint32_t at_ = frames_ + outN_;                                                 \
        if (at_ < kFadeInFrames) s_ = s_ * static_cast<int32_t>(at_) / kFadeInFrames;        \
        out_[outN_++] = static_cast<int16_t>(s_ > 32767 ? 32767 : (s_ < -32768 ? -32768 : s_)); \
    } while (0)

// The conversion's time by part (proposition 21): the source's reads, the rest of the fill (decoding), the block writes; printed every 10 s
static uint32_t s_cvRead = 0, s_cvFill = 0, s_cvWrite = 0, s_cvBlocks = 0, s_cvAt = 0;
#define CV_READ(expr) ([&]() { const uint32_t t0_ = micros(); auto r_ = (expr); s_cvRead += micros() - t0_; return r_; }())
bool SmpImporter::fillWav() {
    File& f = asFile(srcFile_);
    const uint32_t bps = bits_ / 8, bpf = bps * channels_;
    while (outN_ < 2048 && dataLeft_ >= bpf) {
        uint32_t want = (2048 - outN_) * bpf;
        const uint32_t cap = (kInBytes / bpf) * bpf;
        if (want > cap) want = cap;
        if (want > dataLeft_) want = (dataLeft_ / bpf) * bpf;
        int rd = CV_READ(f.read(in_, want));
        if (rd <= 0) { dataLeft_ = 0; break; }
        rd -= rd % static_cast<int>(bpf);
        dataLeft_ -= static_cast<uint32_t>(rd);
        for (const uint8_t* p = in_; p < in_ + rd; p += bpf) {
            int32_t sum = 0;
            for (uint32_t c = 0; c < channels_; c++) {
                const uint8_t* q = p + c * bps;
                int32_t v;
                if (float_) {
                    float x;
                    memcpy(&x, q, 4);
                    x = x > 1.0f ? 1.0f : (x < -1.0f ? -1.0f : x);
                    v = static_cast<int32_t>(x * 32767.0f);
                } else if (bits_ == 8) {
                    v = (static_cast<int32_t>(q[0]) - 128) << 8;
                } else if (bits_ == 16) {
                    v = static_cast<int16_t>(get16(q));
                } else if (bits_ == 24) {
                    v = static_cast<int32_t>((static_cast<uint32_t>(q[0]) << 8) | (static_cast<uint32_t>(q[1]) << 16) | (static_cast<uint32_t>(q[2]) << 24)) >> 16;
                } else {
                    v = static_cast<int32_t>(get32(q)) >> 16;
                }
                sum += v;
            }
            int32_t v = sum / static_cast<int32_t>(channels_);
            bool out = true;
            for (int st = 0; st < decimStages_ && out; st++) out = halve(st, v, v);
            if (out) SMP_PUSH(v);
        }
    }
    return dataLeft_ >= bpf;
}

// A half-band low-pass (-1 0 9 16 9 0 -1)/32, one output every second input: 96 kHz -> 48 kHz without folding the top
// octave down into the audible band.
bool SmpImporter::halve(int stage, int32_t x, int32_t& y) {
    int32_t* h = dHist_[stage];
    memmove(h + 1, h, 6 * sizeof(int32_t));
    h[0] = x;
    if ((dOdd_[stage] ^= 1)) return false;
    y = (16 * h[3] + 9 * (h[2] + h[4]) - (h[0] + h[6])) >> 5;
    return true;
}

bool SmpImporter::decodeMp3Frame() {
    File& f = asFile(srcFile_);
    HMP3Decoder dec = static_cast<HMP3Decoder>(dec_);
    auto refill = [&]() {
        if (inPtr_ != in_ && inLeft_ > 0) memmove(in_, inPtr_, static_cast<size_t>(inLeft_));
        inPtr_ = in_;
        if (eof_) return;
        const int space = kInBytes - inLeft_;
        const int rd = CV_READ(f.read(in_ + inLeft_, static_cast<size_t>(space)));
        inLeft_ += rd > 0 ? rd : 0;
        if (rd < space) eof_ = true;
    };
    // Same error handling as GrvEP's svcLoadMp3(), including its end-of-file rule: the desktop simulator's decoder
    // shim (libmpg123) takes its whole input at once, so it can still hold undecoded audio once the file's bytes run
    // out — keep calling until 32 calls in a row bring nothing (one or two on the board's Helix decoder).
    for (int guard = 0; guard < 2000; guard++) {
        if (inLeft_ < MAINBUF_SIZE && !eof_) refill();
        const int ret = MP3Decode(dec, &inPtr_, &inLeft_, pend_, 0);
        if (ret == ERR_MP3_INDATA_UNDERFLOW) {
            if (eof_) { if (++consErr_ > 32) return false; continue; }
            refill();
            consErr_ = 0;
            continue;
        }
        if (ret == ERR_MP3_MAINDATA_UNDERFLOW) {
            if (eof_ && ++consErr_ > 32) return false;
            continue;
        }
        if (ret < 0) {
            if (++consErr_ > 64) return false;
            const int sk = inLeft_ > 1 ? MP3FindSyncWord(inPtr_ + 1, inLeft_ - 1) : -1;
            if (sk < 0) { if (eof_) return false; inLeft_ = 0; refill(); continue; }
            inPtr_ += sk + 1;
            inLeft_ -= sk + 1;
            continue;
        }
        consErr_ = 0;
        MP3FrameInfo info;
        MP3GetLastFrameInfo(dec, &info);
        if (info.nChans < 1 || info.nChans > 2 || info.outputSamps < 1 || info.outputSamps > kMp3FrameSamples || info.samprate <= 0) continue;
        if (!rate_) rate_ = static_cast<uint32_t>(info.samprate);
        const uint32_t n = static_cast<uint32_t>(info.outputSamps / info.nChans);
        if (info.nChans == 2)
            for (uint32_t j = 0; j < n; j++) pend_[j] = static_cast<int16_t>((static_cast<int32_t>(pend_[2 * j]) + pend_[2 * j + 1]) >> 1);
        pendN_ = n;
        pendPos_ = 0;
        return true;
    }
    return false;
}

bool SmpImporter::fillMp3() {
    while (outN_ < 2048) {
        if (pendPos_ >= pendN_) { if (!decodeMp3Frame()) return false; continue; }
        SMP_PUSH(pend_[pendPos_++]);
    }
    return true;
}

bool SmpImporter::flushBlock() {
    SdWriteGuard g_;
    int32_t pk = 0;
    for (uint32_t i = 0; i < outN_; i++) { const int32_t v = out_[i] < 0 ? -out_[i] : out_[i]; if (v > pk) pk = v; }
    for (uint32_t i = outN_; i < 2048; i++) out_[i] = 0;
    // A write occasionally fails on the board's SD card at a random point of a long conversion. FatFs then marks the open
    // file as failed for good (every later call on it fails too), so a retry has to reopen the file before rewriting the block.
    const uint32_t at = (blocks_ + 1) * kSmpBlockBytes;
    bool written = asFile(dstFile_).write(reinterpret_cast<const uint8_t*>(out_), kSmpBlockBytes) == kSmpBlockBytes;
    for (int attempt = 0; attempt < 3 && !written; attempt++) {
        asFile(dstFile_).close();
        delay(5 << attempt);
        asFile(dstFile_) = SD.open(tmp_, "r+b");
        File& d = asFile(dstFile_);
        written = d && d.seek(at) && d.write(reinterpret_cast<const uint8_t*>(out_), kSmpBlockBytes) == kSmpBlockBytes;
    }
    if (!written) { Serial.printf("smp: %s: write failed at block %u\n", dst_, (unsigned)blocks_); return false; }
    // The per-block peaks: grown x2 when full. A growth refused (the PSRAM is short: a song past ~190 s asked 8 KB and the whole
    // conversion failed "unreadable", 2026-12-03) halves them instead, a peak for 2 blocks, then 4...: only the zoomed view is lost.
    if (blocks_ / peakStride_ >= blockPeakCap_) {
        uint8_t* grown = peakStride_ == 1 ? static_cast<uint8_t*>(smpBigAlloc(blockPeakCap_ * 2)) : nullptr;
        if (grown) {
            memcpy(grown, blockPeak_, blockPeakCap_);
            free(blockPeak_);
            blockPeak_ = grown;
            blockPeakCap_ *= 2;
        } else {
            if (peakStride_ == 1) Serial.printf("smp: %s: no memory for the block peaks past %u blocks: coarser (no zoom)\n", dst_, (unsigned)blocks_);
            for (uint32_t i = 0; i < blockPeakCap_ / 2; i++) blockPeak_[i] = blockPeak_[2 * i] > blockPeak_[2 * i + 1] ? blockPeak_[2 * i] : blockPeak_[2 * i + 1];
            peakStride_ *= 2;
        }
    }
    {
        const uint8_t v = static_cast<uint8_t>((pk >> 7) > 255 ? 255 : (pk >> 7));
        uint8_t& slot = blockPeak_[blocks_ / peakStride_];
        if (blocks_ % peakStride_ == 0 || v > slot) slot = v;
        blocks_++;
    }
    if (pk > peak_) peak_ = pk;
    frames_ += outN_;
    outN_ = 0;
    return true;
}

SmpImporter::Result SmpImporter::step() {
    switch (phase_) {
    case DECODE: {
        uint32_t t0 = micros();
        const bool more = mp3_ ? fillMp3() : fillWav();
        s_cvFill += micros() - t0;
        t0 = micros();
        if ((outN_ == 2048 || (!more && outN_ > 0)) && !flushBlock()) { fail(KEY_ERR_IO); return FAILED; }
        if (outN_ == 0) { s_cvWrite += micros() - t0; s_cvBlocks++; }
        if (millis() - s_cvAt > 10000) {
            s_cvAt = millis();
            Serial.printf("smp: converting %s: %lu blocks (%.1f s of audio), read %lu ms, decode %lu ms, write %lu ms\n", dst_, (unsigned long)s_cvBlocks,
                          s_cvBlocks * 2048.0f / 44100.0f, (unsigned long)(s_cvRead / 1000), (unsigned long)((s_cvFill - s_cvRead) / 1000), (unsigned long)(s_cvWrite / 1000));
            s_cvRead = s_cvFill = s_cvWrite = s_cvBlocks = 0;
        }
        if (more) return RUNNING;
        if (frames_ == 0 || rate_ == 0) { fail(KEY_ERR_FORMAT); return FAILED; }
        if (normalize_ && peakStride_ == 1 && peak_ > 0 && peak_ < kTargetPeak && frames_ <= kNormalizeMaxSec * rate_) {
            gainQ15_ = static_cast<int32_t>(static_cast<int64_t>(kTargetPeak) * 32767 / peak_);   // above 32767 = a boost
            normBlk_ = 0;
            phase_ = NORMALIZE;
        } else {
            phase_ = FINISH;
        }
        return RUNNING;
    }
    case NORMALIZE: {
        if (normBlk_ >= blocks_) { phase_ = FINISH; return RUNNING; }
        File& d = asFile(dstFile_);
        const uint32_t off = (normBlk_ + 1) * kSmpBlockBytes;
        uint8_t* raw = reinterpret_cast<uint8_t*>(out_);
        if (!d.seek(off) || d.read(raw, kSmpBlockBytes) != static_cast<int>(kSmpBlockBytes)) { fail(KEY_ERR_IO); return FAILED; }
        for (uint32_t i = 0; i < kSmpBlockFrames; i++) {                // little-endian on every target (ESP32, x86, wasm)
            const int32_t v = (static_cast<int32_t>(out_[i]) * gainQ15_) >> 15;
            out_[i] = static_cast<int16_t>(v > 32767 ? 32767 : (v < -32768 ? -32768 : v));
        }
        if (!d.seek(off) || d.write(raw, kSmpBlockBytes) != kSmpBlockBytes) { fail(KEY_ERR_IO); return FAILED; }
        const int32_t p = (static_cast<int32_t>(blockPeak_[normBlk_]) * gainQ15_) >> 15;
        blockPeak_[normBlk_] = static_cast<uint8_t>(p > 255 ? 255 : p);
        normBlk_++;
        return RUNNING;
    }
    case FINISH:
        if (finish()) return DONE;
        fail(KEY_ERR_IO);
        return FAILED;
    default:
        return FAILED;
    }
}

bool SmpImporter::finish() {
    SdWriteGuard g_;
    SmpHeader h;
    h.sample_rate = rate_;
    h.frames = frames_;
    h.root_note = 60;
    const uint32_t nPk = (blocks_ + peakStride_ - 1) / peakStride_;   // (the peaks stored: one a block, or coarser)
    reducePeaks(blockPeak_, nPk, h.peaks, kSmpPeaks);
    uint8_t* hdr = reinterpret_cast<uint8_t*>(out_);                   // out_ is exactly one 4 KB block
    smp_write_header(hdr, h);
    uint8_t* t = hdr + kGrvTagOffset;
    memcpy(t, "GRV1", 4);
    put32(t + 4, kConverterVersion);
    put32(t + 8, srcSize_);
    reducePeaks(blockPeak_, nPk, t + 12, SMP_WAVE_BINS);
    File& d = asFile(dstFile_);
    // The block peaks after the audio (zoomed views, see kGrvPeaksTag). Optional: a failed write only loses the zoom.
    if (blocks_ && peakStride_ == 1 && d.seek((blocks_ + 1) * kSmpBlockBytes) && d.write(blockPeak_, blocks_) == blocks_) {
        memcpy(t + kGrvPeaksTag, "PK", 2);
        put32(t + kGrvPeaksTag + 2, blocks_);
    }
    if (!d.seek(0) || d.write(hdr, kSmpBlockBytes) != kSmpBlockBytes) return false;
    closeFiles();
    SD.remove(dst_);
    if (!SD.rename(tmp_, dst_)) return false;
    free(blockPeak_);
    blockPeak_ = nullptr;
    free(in_);
    in_ = nullptr;
    phase_ = IDLE;
    return true;
}

void SmpImporter::fail(uint8_t err) {
    abort();
    err_ = err;
}

void SmpImporter::closeFiles() {
    if (srcFile_) { asFile(srcFile_).close(); delete static_cast<File*>(srcFile_); srcFile_ = nullptr; }
    if (dstFile_) { asFile(dstFile_).close(); delete static_cast<File*>(dstFile_); dstFile_ = nullptr; }
    if (dec_) { MP3FreeDecoder(static_cast<HMP3Decoder>(dec_)); dec_ = nullptr; }
    if (pend_) { free(pend_); pend_ = nullptr; }
}

void SmpImporter::abort() {
    const bool hadOutput = dstFile_ != nullptr || phase_ != IDLE;
    closeFiles();
    if (hadOutput && tmp_[0]) SD.remove(tmp_);
    if (blockPeak_) { free(blockPeak_); blockPeak_ = nullptr; }
    if (in_) { free(in_); in_ = nullptr; }
    phase_ = IDLE;
}

// ==================== SmpLiveWriter ====================
bool SmpLiveWriter::begin(const char* src, uint32_t rate) {
    abort();
    rate_ = rate;
    char cache[64];
    smpCachePath(src, cache, sizeof cache);
    snprintf(dst_, sizeof dst_, "%s", cache);
    snprintf(tmp_, sizeof tmp_, "%s.tmp", cache);
    SD.mkdir("/grvsmp");
    SD.mkdir(SMP_CACHE_DIR);
    SD.remove(tmp_);
    File* f = new (std::nothrow) File(SD.open(tmp_, "w+b"));
    if (!f) return false;
    if (!*f) { delete f; return false; }
    f->setBufferSize(512);  // (a 512-byte stdio buffer: the default 4 KB of internal RAM left the card's writes none, 2026-12-25)
    f_ = f;
    cap_ = 256;
    pk_ = static_cast<uint8_t*>(smpBigAlloc(cap_));
    if (!out_) out_ = static_cast<int16_t*>(smpBigAlloc(kSmpBlockBytes));
    outN_ = frames_ = blocks_ = 0; peak_ = 0;
    if (out_) memset(out_, 0, kSmpBlockBytes);
    if (!pk_ || !out_ || f->write(reinterpret_cast<const uint8_t*>(out_), kSmpBlockBytes) != kSmpBlockBytes) { abort(); return false; }   // the header's place
    return true;
}
bool SmpLiveWriter::flush() {
    SdWriteGuard g_;
    int32_t pk = 0;
    for (uint32_t i = 0; i < outN_; i++) { const int32_t v = out_[i] < 0 ? -out_[i] : out_[i]; if (v > pk) pk = v; }
    for (uint32_t i = outN_; i < 2048; i++) out_[i] = 0;
    File& f = asFile(f_);
    if (f.write(reinterpret_cast<const uint8_t*>(out_), kSmpBlockBytes) != kSmpBlockBytes) return false;
    if (blocks_ >= cap_) {
        uint8_t* g = static_cast<uint8_t*>(smpBigAlloc(cap_ * 2));
        if (!g) return false;
        memcpy(g, pk_, cap_); free(pk_); pk_ = g; cap_ *= 2;
    }
    pk_[blocks_++] = static_cast<uint8_t>((pk >> 7) > 255 ? 255 : (pk >> 7));
    if (pk > peak_) peak_ = pk;
    frames_ += outN_;
    outN_ = 0;
    return true;
}
bool SmpLiveWriter::write(const int16_t* s, int n) {
    if (!f_) return false;
    for (int i = 0; i < n; i++) {
        out_[outN_++] = s[i];
        if (outN_ == 2048 && !flush()) { abort(); return false; }
    }
    return true;
}
bool SmpLiveWriter::finish(uint32_t srcSize, int32_t* peak) {
    SdWriteGuard g_;
    if (!f_) return false;
    if (outN_ && !flush()) { abort(); return false; }
    if (peak) *peak = peak_;
    SmpHeader h;
    h.sample_rate = rate_ ? rate_ : audioSampleRate();   // (the input, at the image's rate; RecWav: the WAV's)
    h.frames = frames_;
    h.root_note = 60;
    reducePeaks(pk_, blocks_, h.peaks, kSmpPeaks);
    uint8_t* hdr = reinterpret_cast<uint8_t*>(out_);
    smp_write_header(hdr, h);
    uint8_t* t = hdr + kGrvTagOffset;
    memcpy(t, "GRV1", 4);
    put32(t + 4, kConverterVersion);
    put32(t + 8, srcSize);
    reducePeaks(pk_, blocks_, t + 12, SMP_WAVE_BINS);
    File& f = asFile(f_);
    if (blocks_ && f.seek((blocks_ + 1) * kSmpBlockBytes) && f.write(pk_, blocks_) == blocks_) {
        memcpy(t + kGrvPeaksTag, "PK", 2);
        put32(t + kGrvPeaksTag + 2, blocks_);
    }
    const bool ok = f.seek(0) && f.write(hdr, kSmpBlockBytes) == kSmpBlockBytes;
    f.close();
    delete static_cast<File*>(f_);
    f_ = nullptr;
    free(pk_); pk_ = nullptr;
    if (!ok || frames_ == 0) { SD.remove(tmp_); return false; }
    SD.remove(dst_);
    return SD.rename(tmp_, dst_);
}
void SmpLiveWriter::abort() {
    if (f_) { asFile(f_).close(); delete static_cast<File*>(f_); f_ = nullptr; SD.remove(tmp_); }
    if (pk_) { free(pk_); pk_ = nullptr; }
    outN_ = frames_ = blocks_ = 0;
}

// ==================== RecWav ====================
static void recWavHeader(uint8_t* h, uint8_t ch, uint32_t rate, uint32_t frames) {
    const uint32_t bytes = frames * ch * 2, riff = 36 + bytes, br = rate * ch * 2;
    memcpy(h, "RIFF", 4); put32(h + 4, riff); memcpy(h + 8, "WAVEfmt ", 8); put32(h + 16, 16);
    h[20] = 1; h[21] = 0; h[22] = ch; h[23] = 0; put32(h + 24, rate); put32(h + 28, br);
    h[32] = (uint8_t)(ch * 2); h[33] = 0; h[34] = 16; h[35] = 0; memcpy(h + 36, "data", 4); put32(h + 40, bytes);
}
// ---- the WAVs being written (recWavBusy()) ----
static std::atomic<const RecWav*> s_recOpen[16];
static char s_recRes[2][64];
static std::atomic<bool> s_recResOn[2];
static void recOpenSet(const RecWav* w, bool on) {
    for (auto& e : s_recOpen) {
        const RecWav* cur = e.load();
        if (!on && cur == w) { e.store(nullptr); return; }
        if (on && cur == w) return;
    }
    if (on) for (auto& e : s_recOpen) { const RecWav* z = nullptr; if (e.compare_exchange_strong(z, w)) return; }
}
bool recAnyOpen() { for (auto& e : s_recOpen) if (e.load()) return true; return false; }
bool recWavBusy(const char* path) {
    if (!path || !path[0]) return false;
    for (auto& e : s_recOpen) { const RecWav* w = e.load(); if (w && !strcmp(w->path(), path)) return true; }   // (listed until its live .smp is done)
    for (int i = 0; i < 2; i++) if (s_recResOn[i].load() && !strcmp(s_recRes[i], path)) return true;
    return false;
}
void recPathReserve(int slot, const char* path) {
    if (slot < 0 || slot > 1) return;
    s_recResOn[slot].store(false);
    if (!path || !path[0]) return;
    snprintf(s_recRes[slot], sizeof s_recRes[slot], "%s", path);
    s_recResOn[slot].store(true);
}
bool smpCacheRename(const char* fromSrc, const char* toSrc) {   // (toSrc's old cache always removed: a loop of the same length has the
    char a[64], b[64];                                           //  same size, its cache would be taken for the new file's)
    smpCachePath(fromSrc, a, sizeof a);
    smpCachePath(toSrc, b, sizeof b);
    SD.remove(b);
    if (!SD.exists(a)) return false;
    return SD.rename(a, b);
}

bool RecWav::begin(const char* path, uint8_t inCh, uint32_t inRate, uint8_t outCh, uint32_t outRate, bool live) {
    abort();
    SdWriteGuard g_;
    snprintf(path_, sizeof path_, "%s", path);
    ich_ = inCh == 2 ? 2 : 1; och_ = outCh == 2 ? 2 : 1;
    irate_ = inRate; orate_ = outRate && outRate < inRate ? outRate : inRate;   // (never above the engine's: nothing there to keep)
    out_ = in_ = err_ = 0; peak_ = 0; bufN_ = 0; t_ = 0.0f; prev_[0] = prev_[1] = 0.0f;
    memset(z_, 0, sizeof z_);
    rs_ = orate_ != irate_;
    step_ = (float)irate_ / (float)orate_;
    if (rs_) {   // the low-pass: an 8th-order Butterworth at 0.45 of the new rate (4 biquads, their Qs)
        static const float kQ[4] = {0.50980f, 0.60134f, 0.89998f, 2.56292f};
        const float w = 6.2831853f * 0.45f * (float)orate_ / (float)irate_, cw = cosf(w), sw = sinf(w);
        for (int k = 0; k < 4; k++) {
            const float al = sw / (2.0f * kQ[k]), a0 = 1.0f + al;
            bqc_[k][0] = (1.0f - cw) * 0.5f / a0; bqc_[k][1] = (1.0f - cw) / a0; bqc_[k][2] = bqc_[k][0];
            bqc_[k][3] = -2.0f * cw / a0; bqc_[k][4] = (1.0f - al) / a0;
        }
    }
    if (!buf_) buf_ = static_cast<int16_t*>(smpBigAlloc(512 * 2 * sizeof(int16_t)));
    if (!mono_) mono_ = static_cast<int16_t*>(smpBigAlloc(512 * sizeof(int16_t)));
    if (!buf_ || !mono_) return false;
    File* f = new (std::nothrow) File(SD.open(path_, FILE_WRITE));
    if (!f) return false;
    if (!*f) { delete f; return false; }
    f->setBufferSize(512);   // (the default 4 KB of internal RAM left the card's writes none: they were lost, 2026-12-24 / 25)
    f_ = f;
    recOpenSet(this, true);
    uint8_t h[44]; recWavHeader(h, och_, orate_, 0);
    if (f->write(h, sizeof h) != sizeof h) err_++;
    liveOn_ = live && live_.begin(path_, orate_);
    if (live && !liveOn_) Serial.printf("[REC] %s: no live .smp, it will be converted\n", path_);
    return true;
}
bool RecWav::flushBuf() {
    if (!bufN_) return true;
    File& f = asFile(f_);
    const size_t n = (size_t)bufN_ * och_ * 2;
    const bool ok = f.write(reinterpret_cast<const uint8_t*>(buf_), n) == n;
    if (!ok) err_++;
    if (liveOn_) {
        if (och_ == 1) live_.write(buf_, bufN_);
        else { for (int i = 0; i < bufN_; i++) mono_[i] = (int16_t)(((int32_t)buf_[2 * i] + buf_[2 * i + 1]) >> 1); live_.write(mono_, bufN_); }
        if (!live_.active()) liveOn_ = false;   // (its write failed: the WAV will be converted)
    }
    bufN_ = 0;
    return ok;
}
void RecWav::emit(const float* v) {
    for (int c = 0; c < och_; c++) {
        const float x = v[c];
        int32_t s = (int32_t)(x < 0.0f ? x - 0.5f : x + 0.5f);
        s = s > 32767 ? 32767 : s < -32768 ? -32768 : s;
        const int32_t a = s < 0 ? -s : s;
        if (a > peak_) peak_ = a;
        buf_[bufN_ * och_ + c] = (int16_t)s;
    }
    out_++;
    if (++bufN_ == 512) flushBuf();
}
bool RecWav::write(const int16_t* in, int frames) {
    if (!f_) return false;
    SdWriteGuard g_;
    const uint32_t e0 = err_;
    for (int i = 0; i < frames; i++) {
        float x[2];
        const int16_t* fr = in + (size_t)i * ich_;
        if (och_ == ich_) { x[0] = fr[0]; x[1] = ich_ == 2 ? fr[1] : 0.0f; }
        else if (och_ == 2) x[0] = x[1] = fr[0];
        else x[0] = ((float)fr[0] + (float)fr[1]) * 0.5f;
        in_++;
        if (!rs_) { emit(x); continue; }
        for (int c = 0; c < och_; c++) {   // the low-pass (transposed direct form II)
            float y = x[c];
            for (int k = 0; k < 4; k++) {
                const float* q = bqc_[k]; float* z = z_[c][k];
                const float o = q[0] * y + z[0];
                z[0] = q[1] * y - q[3] * o + z[1];
                z[1] = q[2] * y - q[4] * o;
                y = o;
            }
            x[c] = y;
        }
        while (t_ < 1.0f) {
            float v[2];
            for (int c = 0; c < och_; c++) v[c] = prev_[c] + (x[c] - prev_[c]) * t_;
            emit(v);
            t_ += step_;
        }
        t_ -= 1.0f;
        prev_[0] = x[0]; prev_[1] = x[1];
    }
    return err_ == e0;
}
bool RecWav::finish(int32_t* peak) {
    if (!f_) return false;
    SdWriteGuard g_;
    flushBuf();
    File& f = asFile(f_);
    uint8_t h[44]; recWavHeader(h, och_, orate_, out_);
    if (!f.seek(0) || f.write(h, sizeof h) != sizeof h) err_++;
    f.close();
    delete static_cast<File*>(f_);
    f_ = nullptr;
    if (peak) *peak = peak_;
    // (still listed as busy: the live .smp is written below, the loader must not take the WAV before it)
    // read back: the size and the header (a header write lost left "data" at 0 or zeros: an error, or noise played)
    bool ok = err_ == 0;
    if (ok) {
        File r = SD.open(path_, FILE_READ);
        uint8_t b[44];
        ok = r && (uint32_t)r.size() == 44 + out_ * och_ * 2u && r.read(b, sizeof b) == (int)sizeof b && !memcmp(b, h, sizeof h);
        if (r) r.close();
        if (!ok) err_++;
    }
    if (!ok) { live_.abort(); liveOn_ = false; recOpenSet(this, false); return false; }
    if (liveOn_ && !live_.finish(44 + out_ * och_ * 2u)) Serial.printf("[REC] %s: live .smp failed, it will be converted\n", path_);
    liveOn_ = false;
    recOpenSet(this, false);
    return true;
}
void RecWav::abort() {
    if (f_) { asFile(f_).close(); delete static_cast<File*>(f_); f_ = nullptr; SD.remove(path_); }
    live_.abort(); liveOn_ = false;
    recOpenSet(this, false);
}
void RecWav::remove() { live_.abort(); liveOn_ = false; if (path_[0]) SD.remove(path_); }

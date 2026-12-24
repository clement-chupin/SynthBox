#pragma once
// On-board WAV/MP3 -> .smp conversion.
//
// SevenistSynth_RitualMachine's sampler (engine/sampler/) only streams its own ".smp" container (mono 16-bit,
// 4 KB blocks, see smp_format.h). Its ESP32 app expects them cooked on a PC (tools/wav2smp.py); its simulator
// converts a .wav/.mp3 the first time it is used. GrvEP-fusion does the latter on every target, so the SD card
// keeps taking plain WAV/MP3: the first use of a file converts it once into SMP_CACHE_DIR, later uses (and
// reboots) reuse the cached file as long as the source keeps the same size.
//
// Incremental: step() produces about one 4 KB output block, so the loader task that runs it (audio_engine.cpp,
// smpLoaderTask) keeps the playing streams fed between steps. Written to "<cache>.tmp" and renamed when complete:
// an interrupted conversion never leaves a truncated file that looks valid.
#include <cstdint>
#include <cstddef>

#define SMP_CACHE_DIR  "/grvsmp/cache"
#define SMP_WAVE_BINS  128              // the overview MODE_DJ draws (audioDJComputeWaveform)

// malloc() that prefers PSRAM on the board (internal RAM is nearly full, see CLAUDE.md); free() releases it.
void* smpBigAlloc(size_t n);
// A table kept for the whole run (main.cpp's PSRAM_TABLE): smpBigAlloc() zeroed, never freed, counted in
// smpStaticBytes() so the simulator's arena shrinks by the same amount as the board's (audio_engine.cpp's arenaInit()).
// Called from setup() (psramTablesInit()): during static initialization the board's PSRAM is not in the heap yet.
void* smpStaticAlloc(size_t n);
size_t smpStaticBytes();

// The cache file for a source path: SMP_CACHE_DIR "/<fnv1a32 of the path>.smp".
void smpCachePath(const char* src, char* out, size_t n);

// True when `cache` is a finished conversion of `src` by this converter version and the source still has the
// size it had then. Fills (when non-null) the SMP_WAVE_BINS-bin overview, the length and the sample rate, and
// `blockPeaks` with a smpBigAlloc() copy of the per-block peaks (one byte per kSmpBlockFrames frames, the zoomed
// views; nullptr for a cache written before they existed), which the caller frees.
bool smpCacheValid(const char* src, const char* cache, uint8_t* wave, uint32_t* frames, uint32_t* rate,
                   uint8_t** blockPeaks = nullptr, uint32_t* blockPeakCount = nullptr);

class SmpImporter {
public:
    enum Result { RUNNING, DONE, FAILED };

    // normalize: scale the result to about -1 dBFS (sample keys, matching GrvEP's normalizeBuffer(); not the DJ
    // deck, a whole track keeps its own mastering). Only done for files up to kNormalizeMaxSec long.
    bool begin(const char* src, const char* cache, bool normalize);
    Result step();
    void abort();                       // stops and deletes the partial output
    bool active() const { return phase_ != IDLE; }
    uint32_t frames() const { return frames_; }   // output frames written so far
    uint32_t rate() const { return rate_; }
    uint8_t percent() const;                      // 0..99 while it runs (the source read, then the normalisation): SAMPL's "CHARGEMENT 42%"
    uint8_t error() const { return err_; }        // KEY_ERR_* (audio_engine.h) after FAILED

    static constexpr uint32_t kNormalizeMaxSec = 120;

private:
    enum Phase { IDLE, DECODE, NORMALIZE, FINISH };
    bool openWav();
    bool openMp3();
    bool fillWav();                     // appends source frames to out_; false at the end of the data
    bool fillMp3();
    bool decodeMp3Frame();              // one MP3 frame into pend_; false when the stream is exhausted
    bool halve(int stage, int32_t x, int32_t& y);   // a 2:1 decimation stage: true when it has an output sample
    bool flushBlock();                  // writes out_ as one audio block
    bool finish();
    void fail(uint8_t err);
    void closeFiles();

    Phase phase_ = IDLE;
    bool mp3_ = false, normalize_ = false;
    uint8_t err_ = 0;
    char tmp_[64] = {}, dst_[64] = {};
    uint32_t srcSize_ = 0, rate_ = 0, frames_ = 0, blocks_ = 0, normBlk_ = 0;
    int32_t peak_ = 0, gainQ15_ = 32767;
    // output
    int16_t out_[2048];
    uint32_t outN_ = 0;
    uint8_t* blockPeak_ = nullptr;      // max |sample| >> 7 per output block (overview + header peaks)
    uint32_t blockPeakCap_ = 0;
    uint32_t peakStride_ = 1;           // blocks a stored peak (2, 4...: the array could not grow, 2026-12-03: kept coarser)
    // WAV
    uint16_t channels_ = 1, bits_ = 16;
    bool float_ = false;
    uint32_t dataLeft_ = 0;
    // Above 50 kHz (a 96 kHz WAV) the source is halved once or twice (2026-11-21): stored at 96 kHz, a sample took twice
    // the Pads heap for its head (20 KB) and was read from the card 2.2x faster than real time (ALEA's pads lost their
    // heads, and several of them at once outran the card).
    uint8_t decimStages_ = 0;
    int32_t dHist_[2][7] = {};
    uint8_t dOdd_[2] = {};
    // MP3
    void* dec_ = nullptr;
    uint8_t* in_ = nullptr;
    uint8_t* inPtr_ = nullptr;
    int inLeft_ = 0;
    bool eof_ = false;
    int consErr_ = 0;
    int16_t* pend_ = nullptr;           // the decoded frame not yet copied to out_ (mono)
    uint32_t pendN_ = 0, pendPos_ = 0;
    // files (opaque: Arduino File objects live in the .cpp)
    void* srcFile_ = nullptr;
    void* dstFile_ = nullptr;
};

// A take written as the engine's .smp while it records (MODE_MICRO / MODE_LOOP, 2026-12-01, the owner: "pendant l'enregistrement, tout
// doit se faire en temps réel affin qu'a la fin de l'enregistrement, l'audio soit directement disponible, comme n'importe quel sampler"):
// next to its WAV, the WAV's cache file (smpCachePath()) fills block by block; finish() writes its header with the WAV's final size, so
// smpCacheValid() takes it at once: the key loads it without a conversion. Not normalised (the key's PadBlob::boost raises it).
// 44.1 kHz mono. From one task (loop()).
class SmpLiveWriter {
public:
    bool begin(const char* src);                 // src: the WAV being recorded
    bool write(const int16_t* s, int n);
    bool finish(uint32_t srcSize, int32_t* peak = nullptr);   // srcSize: the WAV's size once closed; peak: the take's
    void abort();
    bool active() const { return f_ != nullptr; }
    uint32_t frames() const { return frames_ + outN_; }
    // the recording's overview so far: one byte per 2048 frames (max |sample| >> 7), count() of them
    const uint8_t* blockPeaks() const { return pk_; }
    uint32_t count() const { return blocks_; }
private:
    bool flush();
    void* f_ = nullptr;
    char tmp_[64] = {}, dst_[64] = {};
    int16_t* out_ = nullptr;                    // 2048 frames (PSRAM: 4 KB of internal RAM back)
    uint32_t outN_ = 0, frames_ = 0, blocks_ = 0, cap_ = 0;
    int32_t peak_ = 0;
    uint8_t* pk_ = nullptr;
};

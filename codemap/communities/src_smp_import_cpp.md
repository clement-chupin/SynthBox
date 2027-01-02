# src/smp_import.cpp

src/smp_import.cpp, lines 38-793, 41 functions.

> On-board WAV/MP3 -> .smp conversion — see smp_import.h.

Calls into: [engine/sampler/smp_format.h](./engine_sampler_smp_format_h.md) (28), [simulator/sim_mp3dec.cpp](./simulator_sim_mp3dec_cpp.md) (12), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (11), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (10), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1)

Called from: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (20), [src/project.inc](./src_project_inc.md) (16), [simulator/hal/SD.h](./simulator_hal_SD_h.md) (14), [include/img_fit.h](./include_img_fit_h.md) (10), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/modes/micro.inc](./src_modes_micro_inc.md) (6), [engine/core/module.h](./engine_core_module_h.md) (6), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (5), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [src/crash_log.inc](./src_crash_log_inc.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 38 | `asFile(void* p)` |  |  |
| 40 | `fnv1a(const char* s)` |  |  |
| 46 | `endsWithNoCase(const char* s, const char* ext)` |  |  |
| 54 | `sourceSize(const char* src)` |  |  |
| 63 | `reducePeaks(const uint8_t* in, uint32_t n, uint8_t* out, int bins)` | The max of `in` over `bins` equal ranges (at least one entry each). |  |
| 76 | `smpBigAlloc(size_t n)` |  | heap_caps_malloc |
| 84 | `smpStaticAlloc(size_t n)` |  | abort, smpBigAlloc |
| 91 | `smpStaticBytes()` |  |  |
| 93 | `smpCachePath(const char* src, char* out, size_t n)` |  | fnv1a, free, get32, smpBigAlloc, smp_parse_header, sourceSize |
| 138 | `SmpImporter::begin(const char* src, const char* cache, bool normalize)` |  | abort, asFile, endsWithNoCase, fail, openMp3, openWav, remove, smpBigAlloc +1 |
| 181 | `SmpImporter::percent()` | The share done: the source's bytes read while decoding (95 % of the bar), the normalisation pass after it (the last 4 %). | asFile |
| 194 | `SmpImporter::openWav()` |  | asFile, get16, get32 |
| 232 | `SmpImporter::openMp3()` |  | MP3FindSyncWord, MP3InitDecoder, asFile, micros, smpBigAlloc |
| 276 | `SmpImporter::fillWav()` | The conversion's time by part (proposition 21): the source's reads, the rest of the fill (decoding), the block writes; | asFile, get16, get32, halve |
| 320 | `SmpImporter::halve(int stage, int32_t x, int32_t& y)` | A half-band low-pass (-1 0 9 16 9 0 -1)/32, one output every second input: 96 kHz -> 48 kHz without folding the top octave down into the audible band. |  |
| 329 | `SmpImporter::decodeMp3Frame()` |  | MP3FindSyncWord, MP3GetLastFrameInfo, asFile |
| 380 | `SmpImporter::fillMp3()` |  | decodeMp3Frame |
| 388 | `SmpImporter::flushBlock()` |  | asFile, delay, free, smpBigAlloc, write |
| 432 | `SmpImporter::step()` |  | asFile, fail, fillMp3, fillWav, finish, flushBlock, micros, millis +1 |
| 483 | `SmpImporter::finish()` |  | asFile, closeFiles, free, put32, reducePeaks, remove, smp_write_header, write |
| 516 | `SmpImporter::fail(uint8_t err)` |  | abort |
| 521 | `SmpImporter::closeFiles()` |  | MP3FreeDecoder, asFile, free |
| 528 | `SmpImporter::abort()` |  | closeFiles, free, remove |
| 538 | `SmpLiveWriter::begin(const char* src, uint32_t rate)` |  | abort, remove, smpBigAlloc, smpCachePath, write |
| 561 | `SmpLiveWriter::flush()` |  | asFile, free, smpBigAlloc, write |
| 579 | `SmpLiveWriter::write(const int16_t* s, int n)` |  | abort, flush |
| 587 | `SmpLiveWriter::finish(uint32_t srcSize, int32_t* peak)` |  | abort, asFile, audioSampleRate, flush, free, put32, reducePeaks, remove +2 |
| 618 | `SmpLiveWriter::abort()` |  | asFile, free, remove |
| 625 | `recWavHeader(uint8_t* h, uint8_t ch, uint32_t rate, uint32_t frames)` |  | put32 |
| 635 | `recOpenSet(const RecWav* w, bool on)` | ---- the WAVs being written (recWavBusy()) ---- | load |
| 643 | `recAnyOpen()` |  | load |
| 644 | `recWavBusy(const char* path)` |  | load |
| 650 | `recPathReserve(int slot, const char* path)` |  |  |
| 657 | `smpCacheRename(const char* fromSrc, const char* toSrc)` | (toSrc's old cache always removed: a loop of the same length has the | remove, smpCachePath |
| 666 | `RecWav::begin(const char* path, uint8_t inCh, uint32_t inRate, uint8_t ...)` |  | abort, recOpenSet, recWavHeader, smpBigAlloc, write |
| 700 | `RecWav::flushBuf()` |  | asFile, write |
| 714 | `RecWav::emit(const float* v)` |  | flushBuf |
| 726 | `RecWav::write(const int16_t* in, int frames)` |  | emit |
| 760 | `RecWav::finish(int32_t* peak)` |  | abort, asFile, flushBuf, recOpenSet, recWavHeader, write |
| 787 | `RecWav::abort()` |  | asFile, recOpenSet, remove |
| 792 | `RecWav::remove()` |  | abort |

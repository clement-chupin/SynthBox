# src/smp_import.cpp

src/smp_import.cpp, lines 37-617, 28 functions.

> On-board WAV/MP3 -> .smp conversion — see smp_import.h.

Calls into: [engine/sampler/smp_format.h](./engine_sampler_smp_format_h.md) (23), [simulator/sim_mp3dec.cpp](./simulator_sim_mp3dec_cpp.md) (12), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (11), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (10), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1)

Called from: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (16), [simulator/hal/SD.h](./simulator_hal_SD_h.md) (8), [include/img_fit.h](./include_img_fit_h.md) (7), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [src/project.inc](./src_project_inc.md) (4), [engine/core/module.h](./engine_core_module_h.md) (4), [src/modes/micro.inc](./src_modes_micro_inc.md) (3), [src/modes/photo.inc](./src_modes_photo_inc.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/crash_log.inc](./src_crash_log_inc.md) (2), [src/main.cpp § PSRAM TABLES](./src_main_cpp_PSRAM_TABLES.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 37 | `asFile(void* p)` |  |  |
| 39 | `fnv1a(const char* s)` |  |  |
| 45 | `endsWithNoCase(const char* s, const char* ext)` |  |  |
| 53 | `sourceSize(const char* src)` |  |  |
| 62 | `reducePeaks(const uint8_t* in, uint32_t n, uint8_t* out, int bins)` | The max of `in` over `bins` equal ranges (at least one entry each). |  |
| 75 | `smpBigAlloc(size_t n)` |  | heap_caps_malloc |
| 83 | `smpStaticAlloc(size_t n)` |  | abort, smpBigAlloc |
| 90 | `smpStaticBytes()` |  |  |
| 92 | `smpCachePath(const char* src, char* out, size_t n)` |  | fnv1a, free, get32, smpBigAlloc, smp_parse_header, sourceSize |
| 136 | `SmpImporter::begin(const char* src, const char* cache, bool normalize)` |  | abort, asFile, endsWithNoCase, fail, openMp3, openWav, smpBigAlloc, write |
| 177 | `SmpImporter::percent()` | The share done: the source's bytes read while decoding (95 % of the bar), the normalisation pass after it (the last 4 %). | asFile |
| 190 | `SmpImporter::openWav()` |  | asFile, get16, get32 |
| 228 | `SmpImporter::openMp3()` |  | MP3FindSyncWord, MP3InitDecoder, asFile, micros, smpBigAlloc |
| 272 | `SmpImporter::fillWav()` | The conversion's time by part (proposition 21): the source's reads, the rest of the fill (decoding), the block writes; | asFile, get16, get32, halve |
| 316 | `SmpImporter::halve(int stage, int32_t x, int32_t& y)` | A half-band low-pass (-1 0 9 16 9 0 -1)/32, one output every second input: 96 kHz -> 48 kHz without folding the top octave down into the audible band. |  |
| 325 | `SmpImporter::decodeMp3Frame()` |  | MP3FindSyncWord, MP3GetLastFrameInfo, asFile |
| 376 | `SmpImporter::fillMp3()` |  | decodeMp3Frame |
| 384 | `SmpImporter::flushBlock()` |  | asFile, delay, free, smpBigAlloc, write |
| 428 | `SmpImporter::step()` |  | asFile, fail, fillMp3, fillWav, finish, flushBlock, micros, millis +1 |
| 479 | `SmpImporter::finish()` |  | asFile, closeFiles, free, put32, reducePeaks, smp_write_header, write |
| 512 | `SmpImporter::fail(uint8_t err)` |  | abort |
| 517 | `SmpImporter::closeFiles()` |  | MP3FreeDecoder, asFile, free |
| 524 | `SmpImporter::abort()` |  | closeFiles, free |
| 534 | `SmpLiveWriter::begin(const char* src)` |  | abort, smpBigAlloc, smpCachePath, write |
| 555 | `SmpLiveWriter::flush()` |  | asFile, free, smpBigAlloc, write |
| 573 | `SmpLiveWriter::write(const int16_t* s, int n)` |  | abort, flush |
| 581 | `SmpLiveWriter::finish(uint32_t srcSize, int32_t* peak)` |  | abort, asFile, audioSampleRate, flush, free, put32, reducePeaks, smp_write_header +1 |
| 612 | `SmpLiveWriter::abort()` |  | asFile, free |

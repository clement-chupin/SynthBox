# src/smp_import.cpp

src/smp_import.cpp, lines 36-591, 27 functions.

> On-board WAV/MP3 -> .smp conversion — see smp_import.h.

Calls into: [engine/sampler/smp_format.h](./engine_sampler_smp_format_h.md) (20), [simulator/sim_mp3dec.cpp](./simulator_sim_mp3dec_cpp.md) (12), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (11), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (10), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (1)

Called from: [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (16), [simulator/hal/SD.h](./simulator_hal_SD_h.md) (8), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [engine/core/module.h](./engine_core_module_h.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/main.cpp § PSRAM TABLES](./src_main_cpp_PSRAM_TABLES.md) (2), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/modes/dj.inc](./src_modes_dj_inc.md) (2), [src/modes/micro.inc](./src_modes_micro_inc.md) (2), [simulator/hal/U8g2lib.h](./simulator_hal_U8g2lib_h.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 36 | `asFile(void* p)` |  |  |
| 38 | `fnv1a(const char* s)` |  |  |
| 44 | `endsWithNoCase(const char* s, const char* ext)` |  |  |
| 52 | `sourceSize(const char* src)` |  |  |
| 61 | `reducePeaks(const uint8_t* in, uint32_t n, uint8_t* out, int bins)` | The max of `in` over `bins` equal ranges (at least one entry each). |  |
| 74 | `smpBigAlloc(size_t n)` |  | heap_caps_malloc |
| 82 | `smpStaticAlloc(size_t n)` |  | abort, smpBigAlloc |
| 89 | `smpStaticBytes()` |  |  |
| 91 | `smpCachePath(const char* src, char* out, size_t n)` |  | fnv1a, free, get32, smpBigAlloc, smp_parse_header, sourceSize |
| 130 | `SmpImporter::begin(const char* src, const char* cache, bool normalize)` |  | abort, asFile, endsWithNoCase, fail, openMp3, openWav, smpBigAlloc, write |
| 168 | `SmpImporter::openWav()` |  | asFile, get16, get32 |
| 206 | `SmpImporter::openMp3()` |  | MP3FindSyncWord, MP3InitDecoder, asFile, micros, smpBigAlloc |
| 250 | `SmpImporter::fillWav()` | The conversion's time by part (proposition 21): the source's reads, the rest of the fill (decoding), the block writes; | asFile, get16, get32, halve |
| 294 | `SmpImporter::halve(int stage, int32_t x, int32_t& y)` | A half-band low-pass (-1 0 9 16 9 0 -1)/32, one output every second input: 96 kHz -> 48 kHz without folding the top octave down into the audible band. |  |
| 303 | `SmpImporter::decodeMp3Frame()` |  | MP3FindSyncWord, MP3GetLastFrameInfo, asFile |
| 354 | `SmpImporter::fillMp3()` |  | decodeMp3Frame |
| 362 | `SmpImporter::flushBlock()` |  | asFile, delay, free, smpBigAlloc, write |
| 405 | `SmpImporter::step()` |  | asFile, fail, fillMp3, fillWav, finish, flushBlock, micros, millis +1 |
| 456 | `SmpImporter::finish()` |  | asFile, closeFiles, free, put32, reducePeaks, smp_write_header, write |
| 488 | `SmpImporter::fail(uint8_t err)` |  | abort |
| 493 | `SmpImporter::closeFiles()` |  | MP3FreeDecoder, asFile, free |
| 500 | `SmpImporter::abort()` |  | closeFiles, free |
| 510 | `SmpLiveWriter::begin(const char* src)` |  | abort, smpBigAlloc, smpCachePath, write |
| 531 | `SmpLiveWriter::flush()` |  | asFile, free, smpBigAlloc, write |
| 548 | `SmpLiveWriter::write(const int16_t* s, int n)` |  | abort, flush |
| 556 | `SmpLiveWriter::finish(uint32_t srcSize, int32_t* peak)` |  | abort, asFile, audioSampleRate, flush, free, put32, reducePeaks, smp_write_header +1 |
| 586 | `SmpLiveWriter::abort()` |  | asFile, free |

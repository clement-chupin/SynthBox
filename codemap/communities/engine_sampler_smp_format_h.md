# engine/sampler/smp_format.h

engine/sampler/smp_format.h, lines 55-120, 8 functions (vendored: keep changes minimal and marked).

> ".smp" cooked sample container (ADR-021). Block 0 is a 4 KB header, the audio follows in 4 KB blocks of mono 16-bit little-endian PCM, so every read the player issues is aligned to the card's sector size and the player never parses chunks at run time. Created by tools/wav2smp.py (or smp_build() for tests). offset  size  field 0       4     magic "SMP1" 4       4     version (1) 8       4     sample rate (Hz)

Called from: [src/smp_import.cpp](./src_smp_import_cpp.md) (20), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [engine/sampler/sample_bank.cpp](./engine_sampler_sample_bank_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 55 | `put16(uint8_t *p, uint32_t v)` |  |  |
| 56 | `put32(uint8_t *p, uint32_t v)` |  | put16 |
| 57 | `get16(const uint8_t *p)` |  |  |
| 58 | `get32(const uint8_t *p)` |  | get16 |
| 61 | `smp_write_header(uint8_t *block, const SmpHeader &h)` | Serialises the header into a 4 KB block. | put16, put32 |
| 80 | `smp_parse_header(const uint8_t *block, uint32_t bytes, SmpHeader &h)` | Validates and parses the first block of a file. | get16, get32 |
| 97 | `smp_compute_peaks(const int16_t *pcm, uint32_t frames, uint8_t out[kSmpPeaks])` | The amplitude overview of a whole sample (what the sample list draws): per bucket the largest /sample/, scaled to 0..255. |  |
| 110 | `smp_build(const SmpHeader &h, const int16_t *pcm)` | Builds a complete file image in memory (tests, tools). | put16, smp_compute_peaks, smp_write_header |

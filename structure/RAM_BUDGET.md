# Internal RAM budget (proposition 06)

Measured 2026-11-24 on the ESP32 build (`pio run -e esp32-s3-devkitc-1`, `xtensa-esp32s3-elf-nm --size-sort -S` on
`firmware.elf`, symbols in `0x3FC…` = internal DRAM), then on the board (`[AUDIO] I2S running; internal free …`, DIAG's `INT`
line, `hw_test.py`'s `heap` / `heapmin`).

## What changed on 2026-11-24

- **`EXT_RAM_ATTR` / `EXT_RAM_BSS_ATTR` do nothing in this framework.** pioarduino's libs are built with
  `CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY` off: the macro expands to a deprecation warning and the array stays in internal RAM.
  `g_drumPats`, `g_303sPats`, `g_synsPats`, `g_sampsPats` and `vidFrameBuf`, "in PSRAM" since 2026-11-13, were in fact internal.
- `main.cpp`'s `PSRAM_TABLE(name, type);` + `#define name PSRAM_TAB(name)` replaces them: `*pointer` to an array allocated in
  the PSRAM by `psramTablesInit()`, first thing in `setup()` (`smpStaticAlloc()`: zeroed, never freed). Indexing, `sizeof`, `&`
  and `memcpy` work as before. **Not during static initialization**: the board's libs (`qio_qspi`) have no
  `CONFIG_SPIRAM_BOOT_INIT`, the PSRAM joins the heap in `initArduino()`, after the constructors. The first version allocated
  there: `smpBigAlloc()` fell back to `malloc()`, the tables landed in internal RAM and the board's free heap did not move
  (72 696 bytes after boot, 74 392 before). The boot line `[PSRAM] UI tables: N bytes (M of them in internal RAM)` checks it
  (M must be 0). 13 tables moved (28 176 bytes):
  GEST's four pattern banks, `fm1Pats`, DR2's four pattern banks, GROOVE's two, `ss2Path`, `vidFrameBuf`. They are read by
  `loop()` and the core-0 tasks only, never by the audio render (core 1) nor a DMA.
- Static RAM: **135 700 → ~107 900 bytes (−28 KB)**, `tools/ram_budget.txt` updated. **On the board** (2026-11-24): internal
  free after boot **72 696 → 102 068 bytes** (largest block 63 476 → 94 196); in RACK, after FM / Strings chords, free 75 980,
  lowest since boot 75 780, largest block 65 520 (it was 46 600 / 46 400 / 36 850). The proposition's target was ≥ 40 KB.
- The PSRAM pays for it: the shared arena (`g_arena`, sized from what the PSRAM has left) is ~27 KB smaller. The simulator's arena
  shrinks by the same amount (`kArenaSim - smpStaticBytes()`), so a RACK that no longer fits shows in the tests too. The boot
  line `arena: … KB … (the UI's PSRAM tables: N KB)` gives both figures.
- Boot checks: every `xTaskCreatePinnedToCore()` of `setup()` is checked (`bootTaskCheck()`), and `audioInit()`'s failures are
  recorded (`audioBootError()`): `[BOOT] FAILED: …` on the serial port, a 6 s popup at boot ("BOOT / ERREUR"; drawn directly when
  the display task itself could not start), and DIAG's `ERR:` line.
- DIAG (menu SD) shows live: PSRAM free / total / lowest since boot, internal free / lowest / largest block, the render load, the
  stack high water of `loop()`, `audioHdlr`, `led` and `disp` (bytes never used), the first boot failure.

## The 30 largest internal-RAM symbols left (102 KB in 1 804 symbols)

| Bytes | Symbol | From | Can it move? |
|---:|---|---|---|
| 6416 | `ncm_epbuf` | TinyUSB NCM (framework) | no: USB DMA, and a framework library |
| 4192 | `port_IntStack` | FreeRTOS | no |
| 4096 | `_mscd_epbuf` | TinyUSB MSC | no: USB DMA |
| 4096 | `_transfer_buf` | TinyUSB DFU | no: USB DMA |
| 3104 ×2 | `ep_out_sw_buf`, `ep_in_sw_buf` | TinyUSB audio | no: USB DMA |
| 2050 ×2 | `sc::kTanhTab`, `sc::kSineTab` | engine/dsp/tables.cpp | no: read by the render every sample |
| 2048 | `sc::g_buf` | engine/dsp/fft.cpp | no: the spectral FX's work buffer, audio thread |
| 2048 | `buf` | ritual/core/ui_graphs.c | could (UI only), but it is the friend's file: leave it |
| 2048 | `buf` | U8g2's frame buffer | no: the display task's, library |
| 1892 | `s_coredump_stack` | framework | no |
| 1152 | `fxList` | src/main.cpp | the FX grid's table: its users not traced yet, keep |
| 1064 | `osc` in `sc::mi_render_preview` | engine/modules/mi_osc.cpp | UI preview of a MI model: could, vendored |
| 1064 | `bus` | Arduino's I2C | no |
| 1040 ×6 | `cordic_polar_bins<…>` statics | engine/dsp/cordic.h | no: audio thread |
| 1028 ×2 | `kRecipTab`, `kExp2Tab` | engine/dsp/tables.cpp | no: audio thread |
| 1024 | `sc::g_tw` | engine/dsp/fft.cpp | no: audio thread |
| 1024 | `g_fxRegistry` | src/audio_engine.cpp | the master FX's module registry (`fxModulesInit()`): not traced, keep |
| 1024 ×2 | `kStftWin`, `kFftRev` | engine/dsp/tables.cpp | no: audio thread |
| 952 | `g_sdStorage` | src/audio_engine.cpp | the card's storage object: not traced, keep |
| 936 | `sc::kTanTab` | engine/dsp/tables.cpp | no: audio thread |
| 884 | `tabs()::t` | engine/modules/osc_engines.cpp | no: audio thread |
| 837 | `_usbh_devices` | TinyUSB host | no |
| 800 | `g_keyBlob` | src/audio_engine.cpp | the sample keys' blobs: not traced, keep |

What is left is DMA buffers, the render's tables and libraries: the UI's own big tables are all in the PSRAM now. The DRANI
buffers (`draniBaseBuf`… 20 KB, still marked `EXT_RAM_ATTR`) are dead code the linker drops: they cost nothing (CLEANUP.md).

## Not done (and why)

- **`ENGINE_CMD_RING` 32 → 64.** Every `Engine` object (its command ring inside it) is allocated in the PSRAM since
  2026-11-13 (`arenaEngine()`, the Pads engine's `engMem`): a bigger ring costs PSRAM, not internal RAM, and the dropped-command
  bug it was meant for was fixed otherwise (`Engine::commands_pending()`). Raise it only for a measured overflow.
- **Smaller task stacks.** Measured (below): not needed with 102 KB free; `disp` was raised instead.
- A CI guard on the link's RAM: already there (`tools/check_ram_budget.py`, proposition 04).

## On the board (2026-11-24)

Boot: `[PSRAM] UI tables: 28176 bytes (0 of them in internal RAM)`, `arena: 799 KB` (831 before: the tables' 27 KB plus
alignment), `[AUDIO] I2S running; internal free 102068 (largest block 94196)`.

Stacks' high water (bytes never used since boot, `hw_test.py`'s `stacks`) after a mixed load (RACK FM 6 voices + REVERB +
CHORUS, DRUMS playing, FM1, ALEA drawing from the card, MASTER, DIAG):

| Task | Stack | Never used | Decision |
|---|---:|---:|---|
| `loop()` | 20 480 | 14 760 | kept: MEDIA's PNG decoding, FM1's kit scan were not in the run |
| `audioHdlr` | 8 192 | 7 096 | kept: the paths that load (SAMPL's folder, a rack reload) were not all in the run |
| `led` | 3 072 | 1 696 | kept |
| `disp` | 2 048 → **3 072** | 296 → 1 320 | raised: 296 bytes was one deeper `snprintf` away from an overflow |

With 102 KB free there is no need to cut a stack now; cut `audioHdlr` / `loop()` only after a run that covers those paths.

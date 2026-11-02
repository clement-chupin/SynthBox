# GrvEP-fusion — context for Claude

**This is a fork of GrvEP** (same portable groovebox/synthesizer firmware for an ESP32-S3:
30+ modes, SD-card sample playback, OLED, 4×8 key grid, joystick, 7 potentiometers,
addressable LEDs), forked to run a friend's own graph-based DSP engine (from
`SevenistSynth_RitualMachine`, same hardware: https://github.com/sevenist/SevenistSynth_RitualMachine,
cloned locally at `~/projects/SevenistSynth_RitualMachine`) underneath GrvEP's own UI/UX.
**AMY, GrvEP's original synth engine, was removed on 2026-11-01**; the goal now is a custom
DSP optimized for the ESP32-S3 on top of that engine. `structure/MIGRATION_PLAN.md` holds the
plan and per-mode status (phases A-D done 2026-11-01 — CRUNCH and TRACKER were removed; what's
left is phase E, the DSP work); `python3 tools/amy_report.py` checks no facade function is
empty. Proposition 18 (his rack, FM, Strings and sample tools in GrvEP's modes) is under way:
MODE_RACK (steps 1-2) is in; saving racks, FM, Strings and the sample tools are next.

The same application code (`src/`) runs on four targets. **Read this whole file before
touching build config, the audio path or the vendored engine.**

## One synth engine, one render point

- **The engine** (`engine/` — `SevenistSynth_RitualMachine`'s `framework/engine/`):
  graph-based (`GraphDesc`/`Engine::load()`). `src/audio_engine.cpp` is the facade GrvEP's
  modes call (`audio_engine.h`); it runs several `Engine` instances ("roles": the main
  graph, T303, the "mod" wavetable voice, one shared Pads instance for drums and every SD
  sample) plus a few hand-written voices of its own (OMNI's strum). Canonical minimal usage:
  `SevenistSynth_RitualMachine/apps/template/src/synth.cpp`.
- **One render function**: `audioEngineRenderBlock()` (every engine, the strum voices, the
  master FX chain in activation order, FX Punch, the limiter). Two callers only: the audio
  output (through `audioOutRender()`, which also feeds the USB audio card when it is built: off by
  default, `GRVEP_USB_AUDIO_CARD`, its capture breaks next to USB MIDI and froze FL Studio) and the headless
  test runner. Change the sound there, once, and every target follows.
- **The audio output is the engine's HAL** (`engine/hal/hal_audio_out.h`,
  `audio_out_start(render, sample_rate)`), started at the end of `audioInit()`:
  - `src/audio_out_esp32.cpp` on the board — ported from the friend's
    `framework/boards/hwv1/audio_out_esp32.cpp`: I2S on its own task on core 1, 64-frame
    writes paced by the DMA. Its once-a-second statistics go to `audioOutReport()`, which
    prints `[AUDIO] ... late ... dropouts` on the serial port for the first seconds after
    boot and whenever a block was late or the DMA ran dry — the first thing to read when
    the board's sound misbehaves. (Measured 2026-11-01: render ~0.23 ms per 1.45 ms block.)
  - `simulator/audio_out_miniaudio.c` for the desktop simulator, Android and Web
    (miniaudio, vendored in `simulator/third_party/miniaudio/`). It also keeps the
    `output_ring` the spectrogram/EQ windows read.
- `loop()` is no longer paced by the audio (AMY's `amy_update()` used to block on each
  block): on the board it yields one tick (`vTaskDelay(1)`) per pass, since it shares core 1
  with the audio task.
- `src/amy_ids.h` keeps AMY's wave/filter ids (`SINE`, `PULSE`, `FILTER_LPF24`...) because
  many tables in `main.cpp` still name sounds that way; the facade translates them.
- **The engine is vendored, with a few GrvEP-fusion changes marked as such in the source**:
  `engine/modules/sampler_modules.*` (live tune/direction on a sounding pad, `PadBlob.reverse`
  and `decay`, the reversed window `end < start` used by GRANU/BREAK's reversed slices),
  `SampleBank::kMaxSamples` 32→64, `Engine::commands_pending()` (an engine rendered only while it sounds
  must also be rendered while commands wait, or a 32-entry ring fills and drops the next note-on: I303
  went mute after a pot move), and every module file's `type_of<T>()` (a temporary probe
  instead of one static instance per module type: ~20 KB of internal RAM). Keep new changes there minimal and marked, so the
  friend's upstream changes can still be merged.

## MODE_RACK — the friend's module rack

`ritual/` holds his rack model and its graph compiler, copied unchanged (`ritual/README.md`):
`rack_t` (16 slots on rows 1, 2 and M) is pure data that `main.cpp` edits with `core/rack.h`;
`audio_engine.cpp`'s "RACK" section compiles it (`rack_graph_build`) into a fifth `Engine`, created
on the first entry into the mode, its heap sized from the free PSRAM (up to 512 KB). A changed
structure reloads the graph, a moved value is only posted (`audioRackApply()`). Not offered in the
mode: the sampler module (no sample bank on that engine) and the motion sequencer (no editor yet).
The rack heap spills into the master FX heap (`Heap::set_spill`, as his fast heap spills into his bulk
one). The lower half of the screen draws the selected module with his `ui_graphs.c` (shims in
`ritual/README.md`). A branch's heavy FX gets `PARA_ENV_VOICE` (`rackNormalizeParaEnv()`): with his
default shared envelope after it, a delay's echo stopped at key release. A modulator can aim at another
(LFO Rate / Depth, ENV / EG Depth): a marked GrvEP-fusion change in `rack_graph.cpp` (`ritual/README.md`).
Test `16_rack` (level, chord, insert/delete, OLED goldens).

## Sample playback from SD (keys, preview, MODE_DJ) — the engine's own streaming sampler

The sample keys (MODE_SAMPLE/SS2), the browser preview and MODE_DJ's deck all play through
the vendored engine's SampleBank + Pads (same engine instance as the drums), see the
"SD streaming" section at the end of `src/audio_engine.cpp`:
- A WAV/MP3 is converted **once, on the board** into the engine's `.smp` format
  (`src/smp_import.*`), cached in `/grvsmp/cache/<hash>.smp` and reused while the source
  keeps its size. Upstream's ESP32 app has no such import (it expects `.smp` cooked on a PC);
  ours mirrors its simulator's convert-on-first-use. `.smp` is mono 16-bit: ~5.3 MB per minute.
- **One loader task** (`smpLoaderTask`) does all of the sampler's SD work: conversions and
  `SampleBank::pump()`. Keep `SampleBank::load()/unload()` on that task too (upstream calls them
  from its card task, never concurrently with `pump()`).
- Small `GrvEP-fusion` additions in `engine/modules/sampler_modules.*` (live tune/direction on a
  sounding pad, `PadBlob.reverse`) and `SampleBank::kMaxSamples` 32→64 — marked in the source.
- Measured on the board (2026-10-28): converting is ~2.4x real time for an MP3 (a 2:22 track
  takes ~60 s: 2/3 Helix decoding on core 0 next to the audio render, 1/3 SD writes), once per
  file; a cached file loads in ~1 s. SD writes fail at random a few times per long conversion and
  FatFs then fails every later call on that FILE — `flushBlock()` reopens the file to retry.
- Every `fopen` needs a small internal-RAM lock and aborts when there is none: with AMY the
  internal heap after boot was down to ~10 KB (2.6 KB before three function-static 6 KB
  `GraphDesc`s moved to one PSRAM scratch, `scratchGraph()`); ~78 KB since AMY's removal. The
  Helix MP3 decoder's ~8.6 KB of small allocations are pushed to PSRAM
  (`heap_caps_malloc_extmem_enable()` around `MP3InitDecoder()`). The PSRAM is small: the pads
  heap gets 768 KB and ~530 KB stay free (see "RAM is tight" below for the reserve).
- **The engine's command queue is single-producer and only `ENGINE_CMD_RING=32` deep; a full
  queue drops commands silently.** This facade is called from both `loop()` and main.cpp's
  `audioHandlerTask`, so every post to the Pads engine goes through `padsSetBlob()`/
  `padsSetParam()` (a mutex) — and never burst dozens of commands at once (e.g. only stop the
  pads that `pads_playing()` says are sounding).

## RAM is tight on real hardware — measure, don't guess

The ESP32-S3's internal DRAM (~320KB) is shared by `main.cpp`'s ~19K lines of state, the
engine instances' static state (each `Engine` is dominated by its `ENGINE_CMD_RING` command
queue — kept at `-DENGINE_CMD_RING=32` in `platformio.ini`), FreeRTOS stacks and the SD/USB
drivers. The simulator has effectively unlimited RAM and catches none of this:
- Too large a static buffer overflowed DRAM at link time; too small an engine heap failed
  `Engine::load()` silently (`Err::NoMem`) and starved a later `xTaskCreatePinnedToCore()`
  (frozen OLED, no other symptom). Free internal heap after boot was **~10KB with AMY**,
  **~78KB without it** (2026-11-01, SD mounted).
- **PSRAM is shared too**: `initPadsEngine()` tries 2048/1280/768KB but keeps a 448KB
  reserve for what initializes after it (T303 and mod engines, the sample loader's stack,
  GRANU's state, FX Punch's buffer). Without it, the first AMY-free boot gave Pads 1280KB,
  left 3KB, and T303 / modular / the loader all failed at init.
- Big tables that aren't touched by DMA go to PSRAM (`smpBigAlloc()`); this framework has
  no PSRAM `.bss` (`CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY` is off).
- `tools/check_ram_budget.py` (run in CI) fails a build whose static RAM grows more than
  512 bytes over `tools/ram_budget.txt`. After a deliberate increase: flash, read the
  `[AUDIO] I2S running; internal free ...` boot line, then `--update`.

## The four build targets

| Target | Source | Build |
|---|---|---|
| **ESP32-S3** (real hardware) | `src/` + `engine/` via PlatformIO | `pio run -e esp32-s3-devkitc-1` |
| **Linux/Windows desktop simulator** | `src/` + `engine/` + `simulator/` via SDL2 | `cd simulator && ./build.sh` (Linux) or `./build_windows.sh` (cross-compile a Windows .exe) |
| **Android APK** | `src/` + `engine/` + the same SDL2 simulator, native C++ | `./build_native_apk.sh` (first run: `cd android-native && ./setup_android.sh`) |
| **Web (WASM/Emscripten)** | `src/` + `engine/` + `web/` via Emscripten | `cd web && ./build.sh`, see `structure/WEB_SIMULATOR.md` |

`platformio.ini`'s `src_dir` is the repo root (not the default `src`) specifically so its
`build_src_filter` can pull in both `src/` and `engine/` as one firmware image — mirrors
`SevenistSynth_RitualMachine/apps/ritual_machine/platformio.ini`'s own `src_dir = ../..`
for the identical split. `simulator/CMakeLists.txt` and `web/CMakeLists.txt` each have
their own `ENGINE_SOURCES` glob doing the same job for their targets.

Full commands (flashing, monitor, `--install`, release builds, etc.) are in the root
`README.md`.

If PlatformIO ever seems to build stale objects (or a link step can't find an object file
after switching build flags):
```bash
rm -rf .pio/build/esp32-s3-devkitc-1
pio run -e esp32-s3-devkitc-1     # first run after clearing can hit a transient SCons error; just re-run
```
Switching `PLATFORMIO_BUILD_FLAGS` (e.g. a temporary instrumented build) invalidates the
whole cache: a plain upload with unchanged flags only recompiles what changed (~1 min).

## Architecture docs (`structure/`)

Deep-dive documentation lives in `structure/` — see `structure/README.md` for an index.
Taking over the project? Read `structure/HANDOFF.md` first (owner's working agreements,
current state, pitfalls, pending work). Then `structure/SOFTWARE.md` (modes, FX chain; its AMY channel map is historical) and
`structure/TEMPLATES.md` (the shared UI conventions every mode follows — read this before
adding a new mode, most of the wiring is copy-a-template-and-fill-in-the-blanks).

`docs/GUIDE_UTILISATEUR.md` is the end-user manual (French), not developer documentation.

## Testing methodology

**Automated headless tests first** (`tests/sim/README.md`): `tests/run_sim_tests.sh` builds
the simulator and runs every `tests/sim/*.txt` script through `grvep_sim --test` — the real
firmware code with no window/sound card, a virtual clock (`millis()`/`delay()`), and audio
rendered offline through `audioEngineRenderBlock()` (the exact function the audio output
calls for every block). Scripts drive modes/keys/pots/buttons/FX and `expect` on RMS/peak/clipping/
brightness, mode, FX order. The whole suite runs in seconds; CI
(`.github/workflows/ci.yml`) runs it plus the ESP32 build and the static-RAM budget check
(`tools/check_ram_budget.py`, baseline in `tools/ram_budget.txt`). For a new behavior, add a
script (calibrate with `show`, then `expect`) rather than temporary `setup()` injection;
the temporary-instrumentation recipes below remain for what the runner can't reach yet
(e.g. real hardware, OLED inspection beyond `oled f.pbm`).

**Simulator first, then the board — always.** The owner hears the synth while it's being
tested, and unvalidated hardware runs have produced horrible sounds (e.g. 13 FX switched on
at once over a chord). Any scenario about to run on the ESP32 must first run *as is* (same
steps, FX, params) as a `tests/sim` script: check peak/clip/levels (and record a `wav` when
in doubt), fix anything harsh, and only then port it to the board — short, at moderate
volume — saying in the report which hardware steps were pre-validated in the simulator.

- **Interactive GUI automation (`xdotool` driving the SDL window) has proven unreliable**
  in sandboxed/headless environments partway through past sessions — inputs stop reaching
  the app despite correct window IDs/focus. This is an X11/WM-level issue, not a code
  regression; don't spend long debugging it.
- **The reliable fallback is headless boot-time injection**: temporarily edit `setup()` to
  force a mode/state and fire the sequence of actions you want to test, verify via
  `Serial.printf`/`fprintf(stderr, ...)` output (redirect stdout/stderr to a file, `grep`
  it) and, for anything audio-observable on the board, a tap in `src/audio_out_esp32.cpp`'s
  audio task (or, better, the `[AUDIO]` statistics it already reports). On
  real hardware without a serial monitor attached to a TTY, read `/dev/ttyACM*`/
  `/dev/ttyUSB*` directly with `pyserial` instead of `pio device monitor` (which refuses
  piped/non-interactive stdin) — toggle RTS low→high→low first to force a clean reset so
  the baud-rate framing lines up with the bootloader's own banner. **Always remove the
  temporary instrumentation before finishing** — grep the diff for stray `TEMP DBG`/debug
  defines before considering a fix done.
- `setup()` runs to completion before `loop()` ever starts — a test that blocks with
  `delay()` inside `setup()` will never see `loop()`-driven ticks (10ms modulation engines,
  sequencer clocks, etc.) run at all. Either drive those ticks manually in a loop inside
  `setup()` (e.g. call the tick function directly, `delay(10)` between calls) or restructure
  the test to not need `loop()`'s natural cadence.
- The two extra simulator windows (spectrogram + real-time EQ curve, see README) are the
  fastest way to visually sanity-check a filter/EQ/FX change, especially with the NOISE
  category instruments (WHT/PINK/BRWN) whose full-band spectrum makes a filter's frequency
  response immediately visible.
- Kill any simulator process you started for a test before finishing your turn —
  `pgrep -af grvep_sim` / `kill`. Background instances left running (especially ones still
  holding a note or looping FX) both hint at test state you haven't cleaned up and can make
  a *later* test's audio device contend with a zombie instance and hang.

## Recurring bug classes worth knowing about

These have each shown up more than once across different modes — worth checking for by
default when touching related code:

- (AMY-era classes — a full `amy_event` reconfigure killing a sounding voice, shared FX not
  reaching dedicated oscillator ranges — are gone with AMY: every sound now goes through
  `audioEngineRenderBlock()`'s single master FX chain.)
- **A test that streams a sample from the SD must run `realtime on`** before waiting on the
  load: the sampler's loader task works in real time, the test runner renders ~50x faster.
  A test that passed by luck broke once rendering got cheaper (AMY's removal).
- **Two positional arrays are indexed by `AppMode`, not by name**: `kIsSeq[MODE_COUNT]` and
  `kVizMode[MODE_COUNT]` in `main.cpp`. Adding a new `AppMode` enum value requires adding an
  entry to *both*, in the same relative position — C++ aggregate init silently zero-pads a
  short `bool` array (a harmless-looking but real bug: a missing entry defaults to `false`),
  while a short `const char*` array crashes on the missing entry (`printf("%s", nullptr)`).
  Grep for `kIsSeq\[` / `kVizMode\[` to find both when adding a mode.
- Before adding a new FX or mode, check whether an existing generic mechanism already
  covers what's needed rather than adding a special case — e.g. the generic modulation-slot
  engine (`ModSlot`/`gModSlots[]`) can automate any `fxList[]` param already; a bespoke
  fixed-destination FX (the project used to have a dedicated filter-cutoff-only "LFO" FX
  slot) is redundant once that exists.
- **The engine's Shaper `drive` is in octaves of gain** (Q8: 256 = x2, clamped at x64), not a
  multiplier — go through `shaperDriveFromGain()`. Writing a plain gain there made the 303's
  P2 fold silence SAW and pinned the 303 disto / REP at x64.
- **Exact-equality thresholds and flat clamps near a parameter's own range boundary are
  fragile, in two different ways.** (1) A hard `value >= 18000.0f`-style bypass check can
  flicker unpredictably even at a fixed knob position, because an exponential pot-to-value
  mapping (`mn*powf(mx/mn, potValue)`) doesn't reliably land exactly on the literal even at
  `potValue==1.0` — plain float rounding in `powf` is enough to land a few units on either
  side. (2) A flat clamp like `fminf(value, ceiling)` applied above some threshold can turn
  a large fraction of a knob's travel into a dead zone with zero perceptible change (e.g.
  capping FILT's cutoff at a patch's native ~994Hz made ~half the pot's range — everything
  from 994Hz to 18000Hz — sound identical). The fix in both cases: don't gate on
  "value crossed a threshold" — either add real margin/hysteresis, or better, replace the
  clamp with a continuous remap so the *whole* physical range of the control stays
  meaningful (see `remapCutoffResToNative()` in `audio_engine.cpp`). The same "half the
  control does nothing" symptom can also come from splitting one physical pot into two
  logically-independent halves (e.g. a BPM-sync toggle whose "off" half didn't drive the
  displayed rate at all) — reads to a user as "the pot got stuck," worth checking for
  whenever a single control's range is conceptually divided into sub-modes.
- **GIF playback (MEDIA/`MODE_VID`) is simulator/Android-only.** `imgDecodeGifFrames()` (in
  `simulator/hal/jpegdec.h`) uses stb_image's already-vendored GIF decoder
  (`stbi_load_gif_from_memory`); the ESP32-side `include/jpegdec.h` copy is a stub that logs
  and points at `tools/to_bvid.py` — no on-device LZW/multi-frame GIF decoder has been
  written (a much bigger undertaking than the existing hand-rolled streaming PNG decoder in
  that same file, and not something to attempt untested against real hardware).

## Conventions

- Commits are made only when explicitly requested — don't `git add`/`commit`/`push` as a
  side effect of finishing a task, even a large one. Report what changed and wait.
- No `Co-Authored-By` / Claude attribution line in commit messages (the owner's Claude Code
  setting `includeCoAuthoredBy: false`).
- "Done" means built cleanly for the target(s) touched, `tests/run_sim_tests.sh` passing,
  *and* the change itself verified (a new/updated test script where it fits), not just
  "compiles."

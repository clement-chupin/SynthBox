# GrvEP-mini: GrvEP-fusion on the second prototype (HWV2, "GRV-mini")

Started 2026-11-23. The owner: "develop the new software from the current version (GrvEP-fusion) adapted to the new hardware, in a new
project; analyse the friend's code, its structure and how he set up his AI agent, to merge the two; make the most of the new hardware's
improvements and constraints". This project is a copy of `~/projects/SynthBox` (GrvEP-fusion) as of 2026-11-23, its git history and its
uncommitted work included. The friend's repo: `~/projects/SevenistSynth_RitualMachine` (pulled to `92f691b`, 2026-11-23).

## 1. The two boards

| | HWV1 (GrvEP's board until now) | HWV2 (GRV-mini, rev A) |
|---|---|---|
| Module | Waveshare ESP32-S3-Pico, 16 MB flash, 2 MB PSRAM | the same (PSRAM still 2 MB: every RAM rule of CLAUDE.md holds) |
| Keys | 4 function buttons + 4 x 8, TCA8418 (I2C, Wire1), 36 RGB LEDs | 4 x 4 + a function row of 4 (20 keys, LEDs), on a CH32V006 scanner (I2C 0x42, 8-byte frame with a check byte, polled every 5 ms) |
| Buttons | the 4 function buttons (row 4 of the matrix) | PLAY, B1, B2, B3 on the analog mux (no LED); rev A: a button pushed at boot counts once seen up |
| Pots | 7 endless (sin/cos pairs on the mux) | 8 pots with end stops and an LED each (VOLUME, K1-K4 above the columns, R1-R3), read reversed on rev A |
| Encoders | none | 2 with pushes (on the scanner, 4 counts a detent) |
| Joystick | X/Y on GPIO, push on GPIO 40 | on the mux (both axes inverted on rev A); known fault on the friend's board: its push also acts as B3 |
| Screen | SH1107 128 x 128 mono OLED, I2C 400 kHz (~47 ms a frame) | GMT177-10 1.77" 128 x 160 colour TFT (ST7735S), SPI 15 MHz with DMA (~22 ms a full frame, changed tiles only); no CS / reset line on rev A |
| Audio | PCM5102A (out only), MSB I2S, no MCLK | ES8388 codec (I2C 0x10): DAC to the headphones + speaker (OUT1, the speaker = LOUT1: on/off only) and a 2nd jack (OUT2); **ADC wired (ASDOUT on GPIO 34): line in / mic** |
| Card | SPI 10 MHz, polled by the CPU (~7.6 ms of CPU a 4 KB read: ALEA's limit, CLAUDE.md) | **4-bit SDMMC, DMA** (20 MHz; 40 MHz to try) |
| LEDs | 36 SK6812 | 35 WS2812B: K4..K1 (0-3), VOLUME 4, a VU meter 5-10, indicator 11, function row 12-15, R2 R3 R1 (16-18), the 4 x 4 (19-34) |
| MIDI | USB (TinyUSB) | USB (the same module: kept as is). **DIN/TRS and the mic: in the owner's description of the board, not in the friend's code** (no pin, no driver): see section 6 |
| Power | latch PWR_ON_EN 6, sense PWR_SENSE 12 | PWR_EN 10; the switch has no pin: mux channel 7 reads the battery when on, 0 V when off (or with no battery) |

All HWV2 pins: `include/HWConfig.h` (`GRVEP_HWV2` block), from the friend's `framework/boards/esp32/board_pins.h`.

## 2. What the friend's project brings (analysis of 2026-11-23)

- **The engine** (`framework/engine/`): our `engine/` is an older copy (before his 2026-10-29). Upstream since: the command ring moved out of
  the `Engine` object into its heap (internal RAM back on our board), `gc()` returns false while the audio swaps plans, send buses, ADR-050's
  float modules and per-block modulation, a Filter FM quality, Reverb quality/stereo, the Hadamard FDN reverb, 10 new oscillator engines
  (GENDY, ROSSL, CA, PULSAR, TONEW, FOF, TERRA, SCAN, WIND, FOLEY), a pads sequencer routed to several modules, a sequencer pass resampled
  (`record_pass` + `CaptureTap::arm_seq`), `module_type_of<T>()` (the same intent as our `type_of` probe), PMU profiling. No source break for
  `src/audio_engine.cpp` (checked symbol by symbol); our GrvEP-fusion changes (Pads/Sampler/Stream/SampleBank, `kMaxSamples` 64,
  `commands_pending()`) have no upstream equivalent and conflict textually with his `Pads::process` rewrite. Phase 5.
- **The board layer** (`framework/boards/hwv2/`): the scanner, mux, panel, codec, SDMMC and LED drivers. Ported into `src/hwv2/` (phase 1),
  each file saying what it took.
- **His UI ideas for this board** (ADR-045, `apps/ritual_machine/docs/DESIGN.md`): an LED under each pot, dim until the knob has caught its
  value, bright after; the value as the colour's saturation; R1-R3 a macro colour each; holding Shift / Mod shows each pot's role. TechnoGen
  (ADR-048): the function row as page keys (STEP / TRK / PERF + a SHIFT latch), the 16 keys as steps, encoder A = track, B = a depth, colour
  canvas (`ui/canvas.h`: u8g2 drawing in RGB565 or an 8-bit palette, 80 KB of PSRAM for the palette version).
- **His tools**: `tools/perf_view` (a live profiler over USB: load per render, per module, PMU stalls), `tools/module_bench` (a QEMU
  instruction-count bench per module with an output checksum: "a change that keeps `sum` is exact"), `serial_test.py`. Phase 6.
- **His agent setup** (no CLAUDE.md: 4 skills + a CONTINUE.md per part): `/session-start` (catch up, a status of ~15 lines, 2-4 questions,
  a dated "Session todo" in CONTINUE.md, 2-4 options with a recommendation), `board-session` (flashing allowed for one conversation only),
  `esp32-optimize` (measure -> locate -> change -> host test -> flash -> re-measure; "exact optimizations are just done, quality trades are the
  user's"; one change per round; stop after two rounds that move nothing), `improve-codebase-architecture` (an HTML report of candidates).
  His rules worth keeping: every claim carries its verification state (built / host-tested / flashed / measured / listened to), absolute
  dates, decisions against the agent's advice recorded with their risk and never re-litigated, ADRs numbered repo-wide. Borrowed here:
  `/session-start` (`.claude/skills/session-start/`) and `CONTINUE.md` (this project's handoff and session todo).

## 3. Phase 1: everything runs on HWV2 as it is (compatibility layer) — built 2026-11-23, NOT flashed

The application is untouched; the board is chosen at build time (`pio run -e hwv2`: `-DGRVEP_HWV2`; the default environment stays HWV1, so
the same tree still runs on the first board). `include/board_hwv2.h` is the table of what stands in for what:

| The modes see (HWV1) | HWV2 gives |
|---|---|
| B1 B2 B3 B4 (grid row 4, cols 7..4) | PLAY, B1, B2, B3 |
| the 4 x 8 note keys (`keyState[4][8]`) | the 4 x 4 through a **page** (F1 = page A, F2 = page B) and a **layout** per mode (below); a held key releases where it pressed |
| P1 volume | VOLUME |
| P2, P3 (the menu, mode values) | encoders A, B (a detent = 0.08 = one menu item) |
| P4..P7 | K1..K4 |
| the joystick click | the joystick's push, or either encoder's push |
| key LEDs | the visible page's keys; F1/F2 lit for the page; the pots' LEDs show P1/P4-P7's values; the VU meter the output's peak |
| the 128 x 128 OLED | the TFT's top 128 x 128 (white); rows 128-159 a status strip (page, BPM, play) in blue |

The grid's columns run right to left (the first board's column 7 is its leftmost key: step 1, the lowest notes) and its row 3 is the top.
Two layouts (`hwv2PadToGrid()`, 2026-11-23; until then page A showed columns 0-3 left to right: every half was mirrored):

| Layout | Page A | Page B | Modes (`hwv2LayoutFor()`) |
|---|---|---|---|
| COLS | grid columns 7..4 (the first board's left half), the 4 rows | columns 3..0 | every mode but these: |
| FOLD | grid rows 3 and 2, each row of 8 on two rows of 4: the 16 steps in reading order | rows 1 and 0 (alterations / mutes, then the pads) | DRUMS, SAMPS, ALEA, TRIBE, TRIG |

A mode change goes back to page A. The strip's second line says what the page shows ("A: PAS 1-16", "B: PADS", "A: TOUCHES 1-4"...).

Pots with end stops: a knob's move is sent as the old endless pot's turn (a full travel = the whole range): no value ever jumps (the owner
refused the pickup, GRVEP_POT_PICKUP), at the price of a knob whose position does not say its value — the pot LEDs show it instead. A knob
must move 6/1023 at rest, then counts every 2/1023 while it turns (the friend's thresholds): the ADC's noise cannot walk a value.

Files: `src/hwv2/hwv2_map.cpp` (the mapping, shared with the simulator: pages, layouts, the virtual grid's queue, encoders' detents, knob
positions), `src/hwv2/board_hwv2.cpp` (the hardware only: the scan task, scanner, mux, buttons' debounce, I2C recovery, feeding
`hwv2In*()`), `src/hwv2/display_hwv2.cpp` (the panel, a `U8G2` of 128 x 160), `src/hwv2/codec_es8388.cpp` (the friend's, unchanged but its
pins), `src/hwv2/leds_hwv2.cpp` (the chain's map, following the layout, and the board's own LEDs, shared with the simulator), `include/joystick.h`, `include/grv_sd.h` (`SD` = `SD_MMC` on HWV2), `src/audio_out_esp32.cpp` (MCLK, Philips, the
codec's start, the output peak), main.cpp's `#ifdef GRVEP_HWV2` blocks (setup's pins, readPots' `hwv2PotsToAccum()`, the strip, the battery
and the soft power-off, the codec unmuted at the end of setup()).

**To check on the board, in this order** (none of it has run on HWV2 yet): the boot log (`[KBD] key scanner found`, `[LCD]`, `[CODEC] ES8388
set up`, `SD OK`), the screen upright and not mirrored (MADCTL), each key on its LED (and the LED colours: the chain is driven BGR so that
main.cpp's colours, tuned on HWV1 whose strip swaps them, look the same — a guess from `kShownRed` / `kShownBlue`), the pots' and the joystick's
directions (`HWV2_KNOBS_REVERSED`, `HWV2_JOY_INVERT_X/Y`), the encoders' signs, the output level (the codec's OUT1/OUT2 at **-12 dB** by
default, `HWV2_OUT1_DB` / `HWV2_OUT2_DB` in platformio.ini: raise after listening), the card at 20 MHz (`sdbench`), the battery's scale.

## 4. Phase 1b: the simulator as HWV2 — done 2026-11-23

`cd simulator && ./build.sh hwv2` builds it in `simulator/build_hwv2/` (CMake option `GRVEP_HWV2`): `sim_hwv2.cpp` (the scan task's
stand-in) and `sim_window_hwv2.cpp` (the window: the 128 x 160 screen in its two colours, the 4 x 4 and the function row with their LEDs as
the board's strip would show them, PLAY / B1-B3, the 8 pots with their LEDs, the 2 encoders, the VU meter, the joystick; PC keys
1234 / QWER / ASDF / ZXCV, F1-F4, 7890, arrows, Enter, [ ] and ; ' for the encoders) replace the first board's keyboard and window; the
mapping, the LEDs and the strip are the board's own files. `GRVEP_SIM_SHOT=f.bmp` saves a picture of the window and quits.

`tests/run_sim_tests.sh --hwv2` runs `tests/sim/*.txt` (the 61 scripts of the first board, unchanged: they drive the virtual grid) then
`tests/sim_hwv2/*.txt` (pages and layouts, pots and encoders, buttons and the menu, the screen with its strip and the LEDs) with the runner's
HWV2 verbs: `hwpad R C`, `hwfn N`, `hwbtn PLAY|B1|B2|B3`, `knob VOL|K1..K4|R1..R3 POS`, `enc A|B N`, `encpush A|B`, `gridkey R C on|off`,
`chainled N on|off`, `screen save|check` (the whole 160 rows), `expect page / potN / held`. The simulator as HWV2 keeps the first board's boot
waits (`delay(5)` and the joystick check), or its virtual clock's phase shifts and 3 timing-tight scripts (27, 47, 53) land elsewhere.

## 5. Phase 2: modes made for the new controls (the owner decides the layouts; proposals)

- **16 keys = 16 steps: done for DRUMS, SAMPS, ALEA, TRIBE, TRIG** (the FOLD layout, section 3, 2026-11-23). Next: 303S and FM1's
  sequencer (their steps are entered by recording notes, not on a step grid), GEST2's halves, and the function row as TechnoGen's
  (STEP / PAD / PAT / SHIFT: F3 / F4 are still free).
- **Playing notes on 16 keys**: rows a fourth apart (the 4 x 4 spans 2 octaves minus a step), F3 / F4 octave down / up; the old 32-key
  layouts (OMNI's chords, the scales) on two pages.
- **Pots with LEDs (the friend's ADR-045)**: K1-K4 absolute with a catch shown by the LED (dim until caught, bright after), or kept relative
  as now — the owner's choice; R1-R3 = three macros that stay the same in every mode (e.g. the master filter, the FX send, the active FX's
  main value), each with its colour.
- **Encoders**: A = the menu and the mode's pages, B = the value under the cursor, with acceleration; push = enter / back.
- **Colour screen**: the friend's canvas (u8g2 in an 8-bit palette, 80 KB of PSRAM: RGB565's 160 KB is too much for 2 MB), each mode with the
  colours of its LEDs; the 32 extra rows for a permanent strip (mode, page, tempo, levels).

## 6. Phase 3: audio in and the microphone; phase 4: MIDI DIN/TRS

- **Audio in**: the I2S channel full duplex (RX on GPIO 34), the ES8388's ADC powered with its PGA (mic gain) and input select, the samples
  handed to the engine (a `CaptureTap` feed already exists upstream) -> SAMPLER recording (`structure/SAMPLER_PLAN.md`), the input through the
  master FX, a monitoring level in MASTER. **Missing: which of the codec's inputs (LIN1/RIN1, LIN2/RIN2) is the mic and which the line in**
  (the schematic, `Audio.kicad_sch`, is not in the friend's repo).
- **MIDI DIN/TRS**: a UART at 31250 baud (in + out), parsed into the same `midiInMessage()` as USB MIDI, the clock and notes sent on both.
  **Missing: the GPIOs** (free on the module: 3, 11, 12, 21, 38, 45-48; 43/44 are the CH343's serial port) — the schematic or the friend.
  2026-12-03 (the owner: "en mode FM1, l'entrée midi du synthé permette à un autre instrument de jouer les notes"): the board bridge's
  `midiprobe MS` (src/hw_test.cpp) counts the edges on the free GPIOs (0, 3, 11, 12, 21, 38, 45-48) while an instrument plays into the jack.

## 7. Phase 5: the engine on upstream's latest; phase 6: the tools

- Phase 5 (**the inventory and the order of work: `structure/ENGINE_MERGE_PLAN.md`, 2026-11-23**): replace `engine/` with his `framework/engine/` and re-apply our GrvEP-fusion changes one by one (each marked, each with its test:
  tests 44, 47, 48, 59, 61 cover them), drop our `type_of` probe for his `module_type_of`. Gains: the command ring out of internal RAM, the
  Hadamard reverb and the new oscillators for RACK / FM1, his Pads perf path. Risk: `Pads::process` and `Pads::start` conflict with ours.
- Phase 6: his `perf_view` (needs his profiler hooks: they come with phase 5), `module_bench` on QEMU, the SD bench numbers for SDMMC, and the
  ALEA limits (`AL_MAX_STREAMS`, `kOpenMax`, the reader task) re-measured: DMA reads cost no CPU, so the 3-stream cap may go.

## Decisions (with the date and who took them)

- 2026-11-29 (the owner): the HWV2 received; GrvEP-fusion (`~/projects/SynthBox`) continues on it, the 32-key version saved as
  `~/projects/SynthBox_32`; this plan's phase 1 merged into it. Phase 2's choices: K1-K4 absolute with a catch (LED dim until caught),
  R1-R3 global macros, notes in fourths + F3 / F4 octave, a full colour redesign mode by mode (CLAUDE.md, "HWV2").

- 2026-11-23 (Claude, to review with the owner): a new project `~/projects/GrvEP-mini`, copy of GrvEP-fusion, one tree for both boards
  (HWV1 stays buildable: the board on the desk today keeps working); phase 1 = a compatibility layer so all 40 modes run before any is
  redesigned; the codec's outputs at -12 dB until listened to.
- 2026-11-23 (the owner): no HWV2 on hand and the friend still developing it: this project is upstream work before the merge (pins may
  change: diff his `framework/boards/hwv2/` at each session). The owner asked for phase 1b, the phase 2 layouts and the engine merge's
  preparation, worked autonomously.
- 2026-11-23 (Claude, to review with the owner): the FOLD layout for the five 16-step sequencers; COLS for every other mode; a mode change
  goes back to page A.

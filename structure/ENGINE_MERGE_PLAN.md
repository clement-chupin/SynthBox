# Merging the friend's current engine into GrvEP-mini (phase 5 of HWV2_PLAN.md)

Prepared 2026-11-23 (task 3 of the owner's "travail en amont"): an inventory and an order of work, **nothing merged**. OURS =
`engine/` + `ritual/` of this tree; UP = `SevenistSynth_RitualMachine` at `92f691b` (`framework/engine/`, `apps/ritual_machine/src/`).
The friend's engine is still moving (11 engine commits between 2026-10-29 and 2026-11-21): redo the inventory's numbers before starting,
and merge once he says a state is stable.

## 1. The base

UP's git history starts at `890597c` (2026-10-29), a flat snapshot; our copy was vendored on 2026-10-16 and re-copied on 2026-10-29
(GrvEP-fusion commits `3f21a63`, `b91680d`). It matches no upstream commit: it lacks what `890597c` already had (`Cmd::SeqRecord`,
`StepSeq::record_pass`, `CaptureTap::arm_seq`, the command ring in the heap). The only usable 3-way base is **our own first vendor commit
(B0)**: every B0 → OURS diff is one of our marked changes (`GrvEP-fusion` in the source), every B0 → UP diff is upstream's evolution.

## 2. The inventory (2026-11-23)

- **Only in UP:** `core/host.h` (EngineHost), `modules/fx_hadamard.cpp` (ADR-051). **Only in OURS:** `engine/hal/` (UP keeps the same
  headers in `framework/hal/`, plus `display_send_rgb565/indexed` and `storage_card_reader()`: useful for HWV2's screen and card).
- **50 files differ.** 37 are upstream evolution only (OURS = B0): take UP's file as is (`dsp/*`, `mi/braids/*`, `core/plan.*`,
  `core/engine.cpp`, `core/module.h`, `core/sequencer.*`, `core/command_queue.h`, `sampler/capture.*`, most module headers).
- **Upstream never touched the sampler's streaming:** `sampler/sample_bank.cpp/.h`, `sampler/stream.h`, `modules/sampler_modules.h` are
  B0 in UP. Our ~60 marked changes there (heads, reserve, marks, aux, epoch, ring keep, read horizon, `kMaxSamples` 64) carry over with
  no conflict.
- **Conflicts, from easy to hard:**

| Where | Ours | Upstream | Resolution |
|---|---|---|---|
| `type_of<T>()` in 11 module files | a temporary `new T` probe (~20 KB of internal RAM back) | `module_type_of<T>()` (`core/module.h:218`), same purpose | take UP's, drop our mark |
| `core/engine.h` | `commands_pending()` (one line) | `bool gc()`, `set_voice_mode(..., max_voices = 0)` next to it | keep our line on UP's file (`CommandRing::size()` still exists) |
| `modules/fx2_modules.cpp` | `SC_HOT` on Phaser, Flanger, Compressor, Shifter, TunedComb | float modules, Eq3 `SC_HOT` | our 5 hunks are clear of UP's: reapply |
| `modules/osc_engines.cpp:101-114` | (unmarked) a silent engine skips its render | +10 engines, 590 lines | reapply by hand, mark it |
| `modules/synth_modules.cpp:354-362` | (unmarked) Filter `moving` only when the cutoff really moves | ADR-050 per-block modulation, FM quality | check whether ADR-050 already covers it; drop or reapply |
| `modules/sampler_modules.cpp` Pads | per-pad decay (`dk`/`dg`), live window, voice kept by its ring (`kept_slot`), `SMPR_REVERSE` | `Pads::process` rewritten: `SC_HOT`, profiler marks, a fast path around the mixing loop, `start_due_pad` + `waiting_` | **the real conflict**: our decay must also run in UP's fast path (or exclude it); merge by hand, then test 48, 50, 52-61 |
| `modules/sampler_modules.cpp` Sampler (`:41-516`) | windows, jump crossfade, start wait, reversed window, runtime marks, aux | untouched (UP's hunks are in GranularCloud) | carries over; check the hunk near `GranularCloud::norm_` |
| `ritual/platform/engine/rack_graph.cpp` | modulator → modulator (4 marks) | 443 lines: multi-target modulators, cables (Node GUI steps 1-17); still no mod → mod | merge by hand |
| `ritual/core/rack.h/.c` | copy of `890597c` | `rack_instance()` removed, `OC_FIRST_MI` 15 → 25, `OC_WAVE_COUNT` 62 → 72, cables | `src/main.cpp` uses `rack_instance` (:5993, :5999, :11994, :12007, :19201) and `OC_FIRST_MI` (:5966-5968): adapt RACK's UI; saved racks change meaning (generator numbers) |

## 3. What changes for GrvEP beyond the text

- **The command ring moves into the engine's heap** (`Engine::init` returns false when the heap cannot hold it). Our four `Engine`s take
  their rings from `g_arena` / the Pads heap (PSRAM) instead of internal RAM: internal RAM back (measure the `[AUDIO] ... internal free`
  line), the arena's budget (`[PSRAM]` / `[HEAP]` boot lines) a little tighter. `ENGINE_CMD_RING=32` stays.
- **`gc()` returns false** while the audio thread swaps plans: our callers (`audio_engine.cpp:2827`, `:2864-2866`) must retry later,
  not assume the memory is back (RACK's `rackLoad()` swaps an empty rack first because a reload did not fit: check it).
- **ADR-050** (q15 and float modules in one graph, per-block modulation, the engine loop in IRAM): the FX costs change; re-run the
  FX benchmark (`-DGRVEP_FX_BENCH`) and update `kFxCostUs[]` before trusting `FX_LOAD_MAX`. IRAM is shared with our own `applyMasterFx()`:
  check the link map.
- **New for us:** send buses (`kSendBuses` 2: a shared reverb / delay per part), the Hadamard FDN reverb, 10 oscillator engines, the
  pad sequencer's routing (`pseq_route`), the live profiler (`serial_test.py`, `perf_view`) and the QEMU module bench. `modules/fx_hadamard.cpp`
  needs nothing in `platformio.ini` (`+<engine/>` takes the folder) nor in CMake (globs).
- **Build files:** `-DENGINE_PADSEQ_HITS`, `host.h` are optional; nothing else to add.

## 4. The order of work (when the owner says go)

1. A branch or a worktree (never a stash: the tree has uncommitted work). Copy UP's 37 "take" files.
2. `type_of`, `engine.h`, `fx2_modules.cpp`, `osc_engines.cpp`, `synth_modules.cpp` (table above). Build the simulator, run
   `tests/run_sim_tests.sh` (both boards: `--hwv2` too).
3. `sampler_modules.cpp`'s Pads by hand; the sample tests (35, 44, 47, 48, 50, 52-61) with `realtime on`.
4. `gc()`'s callers, the ring in the arena: build both boards, read the RAM budget (`tools/check_ram_budget.py`), flash the first board
   (silent bridge run), read the boot lines.
5. The FX benchmark on the board, `kFxCostUs[]`.
6. `ritual/` (rack model, graph compiler) and RACK's UI in `main.cpp`; test 16-21, 40, saved racks.
7. Only then the new features (send buses, Hadamard reverb in the FX grid, the new oscillators in RACK / FM1...), one at a time.

Each step is a commit of its own; `structure/MIGRATION_PLAN.md`'s rule holds: the vendored engine's own changes stay minimal and marked.

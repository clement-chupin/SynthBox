# ritual/ — the RitualMachine's rack, vendored

Files copied unchanged from [SevenistSynth_RitualMachine](https://github.com/sevenist/SevenistSynth_RitualMachine)
(commit `890597c`, 2026-10-29, merged up to `c972b2e` on 2026-12-09; `apps/ritual_machine/src/`, same tree under `core/` and `platform/engine/` so their own `#include`s resolve
with `-Iritual`), the same way `engine/` holds its `framework/engine/`:

- `core/rack.*`: the rack model (16 slots, two branches + row M, sources / processors / modulators, targets, Para).
  Pure data, no drawing, no audio.
- `platform/engine/rack_graph.*`: compiles a rack into a `GraphDesc` for the engine (stable node ids).
- What those need: `control/param.h` (his `framework/control/param.h`, for `core/fine_step.h`), `core/synth_params.*`, `core/synth_config.*`, `core/fine_step.h`, `core/dx7.*` and its 128 factory
  patches (`dx7_factory.c`), `platform/engine/dx7_convert.*`, `platform/engine/fm_patch_gain.h`.

- `core/ui_graphs.c` (+ `core/dx7_algos.*`): his module pictures (waves, MI previews, envelopes, filter curves,
  FX), drawn with GrvEP's own u8g2 display (`oled.getU8g2()`). `core/ui_internal.h`, `core/audio.h` and
  `core/ui_graphs_glue.c` are NOT his files: GrvEP-fusion shims with the few things those pictures need from his
  UI toolkit and audio layer (`audio_osc_preview()` is in `src/audio_engine.cpp`).

GrvEP-fusion changes in his files. (2) Since 2026-12-09 an OSC has a parameter `MP_OC_COMB` ("Op", `core/rack.h` / `rack.c`):
Mul makes `rack_graph.cpp` multiply the row's sources before it by that OSC (a `T_MULT_V` on its aux node) instead of adding it.
(1) `platform/engine/rack_graph.cpp` realises a modulator aimed at another
modulator (an LFO's Rate or Depth, an ENV / EG's Depth), which his compiler skips. Since the 2026-12-09 merge (his
modulators have several targets: the first and the mod cables) it is a layer on his code: `depth_target()` knows the
three modulators, `chain_mod` / `mod_reaches` (a loop of modulators is refused), a pre-pass makes the modulators aimed
at into targets from the chains' ends up (scope = their own targets', an EG only on a voice), `depth_mod` = a VCA after
a modulator whose Depth is modulated, and the modulator block runs in two passes (every node, then every cable).
Test `21_rack_mod_mod`.

**Merging his later changes**: `/home/a/projects/SynthBox_rackmerge_wip/m3.py OUTDIR` (a three-way merge: his
`890597c` (ritual) or our vendoring commit `3f21a63` (engine) as the base, his HEAD, our tree; prints NEW / THEIRS /
MERGED / CONFLICT per file). After a merge: grep the `GrvEP` markers' count per file against HEAD (a hunk taken from
his side can drop one), and look for a new `constexpr` of `kSampleRate` (a variable here: ECO).

GrvEP's side (the RACK mode: engine role, screen, controls) is in `src/audio_engine.cpp` ("RACK" section) and
`src/main.cpp`. Keep any change here minimal and marked `GrvEP-fusion`, so upstream changes can still be merged.

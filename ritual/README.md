# ritual/ — the RitualMachine's rack, vendored

Files copied unchanged from [SevenistSynth_RitualMachine](https://github.com/sevenist/SevenistSynth_RitualMachine)
(commit `890597c`, 2026-10-29; `apps/ritual_machine/src/`, same tree under `core/` and `platform/engine/` so their own `#include`s resolve
with `-Iritual`), the same way `engine/` holds its `framework/engine/`:

- `core/rack.*`: the rack model (16 slots, two branches + row M, sources / processors / modulators, targets, Para).
  Pure data, no drawing, no audio.
- `platform/engine/rack_graph.*`: compiles a rack into a `GraphDesc` for the engine (stable node ids).
- What those need: `core/synth_params.*`, `core/synth_config.*`, `core/fine_step.h`, `core/dx7.*` and its 128 factory
  patches (`dx7_factory.c`), `platform/engine/dx7_convert.*`, `platform/engine/fm_patch_gain.h`.

- `core/ui_graphs.c` (+ `core/dx7_algos.*`): his module pictures (waves, MI previews, envelopes, filter curves,
  FX), drawn with GrvEP's own u8g2 display (`oled.getU8g2()`). `core/ui_internal.h`, `core/audio.h` and
  `core/ui_graphs_glue.c` are NOT his files: GrvEP-fusion shims with the few things those pictures need from his
  UI toolkit and audio layer (`audio_osc_preview()` is in `src/audio_engine.cpp`).

One GrvEP-fusion change in his files: `platform/engine/rack_graph.cpp` realises a modulator aimed at another
modulator (an LFO's Rate or Depth, an ENV / EG's Depth), which his compiler skipped: chains are followed to their
last target (its scope), every modulator node is built before the cables, a modulated Depth is a VCA after the
modulator. Test `21_rack_mod_mod`.

GrvEP's side (the RACK mode: engine role, screen, controls) is in `src/audio_engine.cpp` ("RACK" section) and
`src/main.cpp`. Keep any change here minimal and marked `GrvEP-fusion`, so upstream changes can still be merged.

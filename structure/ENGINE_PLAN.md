# Engine management — plan (started 2026-11-13)

The owner, 2026-11-13: "RACK : moteur absent (PSRAM) ?!? je veux avoir un moteur global pour tout l'instrument, pas
juste plein de moteurs différents que tu charges et décharges ... un système fonctionnel, optimisé, qui consomme la
RAM de manière équilibrée, tournant sur l'ESP32. Comme pour les firmwares du FM-1 ... dont tu peux largement
t'inspirer."

## Where GrvEP is

The board has **2 MB of PSRAM** (2013 KB free at boot). Measured on the board, 2026-11-13 (`[PSRAM]` / `[HEAP]`
boot lines):

| Source | Before (own fixed heap) | Used | Now |
|---|---|---|---|
| main `Engine` (SYNTH-template modes) | 96 KB | 37 KB | arena |
| master FX modules | 512 KB | 314 KB | arena |
| T303 `Engine` (303 modes, GEST's 303 track) | 48 KB | 32 KB | arena |
| "mod" `Engine` (MODULAR, AMBIENT, NOOB2, OMNI2) | 96 KB | 31 KB | arena |
| RACK `Engine` | 96..512 KB **at its first entry**, from what was left: nothing | 90..210 KB a preset | arena, created at boot |
| Pads `Engine` + SampleBank (drums, every SD sample) | 768 KB | 591 KB (more with GRANU / long samples) | unchanged, first |
| punch history | 176 KB **at the first FX menu** | 176 KB | at boot (recorded into from the first FX menu: ~80 us a block) |
| Felucca host (FM1) | ~3 KB | | unchanged |

Now (steps 2-3 done): Pads, punch, then **one arena** of everything left but 96 KB (879 KB): 475 KB in use after
boot, ~400 KB for RACK. A rack reload that does not fit next to the sounding graph swaps in an empty rack first.
Render cost at boot: 274 us a block (256 before; ~15 us of it was a FreeRTOS mutex each block, replaced by a flag,
the rest is the new PSRAM layout).

## What Felucca does (firmware/src, GPL-3.0: read for the design, not copied)

- 4 parts (tracks), one engine each at a time, **8 voices shared by all parts** (`core.h` NVOICE, NPART).
- **One fixed memory region per part** (`engines.c` `eng_mem[NPART]`, 13 KB, sized by the largest engine), claimed
  and zeroed when a part switches engine; every engine's state is checked to fit at compile time
  (`ENG_MEM_FITS`). Nothing is allocated after boot.
- One mix: parts -> sends -> global effects (`fx.c`), the second core renders half the parts (`FELUCCA_CPU2`).

## Target for GrvEP

1. **Parts.** A fixed number of parts (proposal: 4 — the played instrument, and three sequencer tracks: drums, bass /
   303, chords / samples, the way GEST already groups them). Each part plays one *instrument* at a time: SYNTH's
   graph, the 303, an FM1 instrument, a rack, the sampler. A mode is a view on a part, not an engine of its own.
2. **Memory, budgeted once.** At boot, one map in PSRAM, printed on the serial port: a region per part (sized by its
   largest instrument, checked like Felucca's), one region for the master FX (sized to the chain it really builds),
   the sample cache, the punch history. No allocation on first use; a mode that does not fit is a build error or a
   boot report, never a silent failure in use.
3. **One voice budget** shared by the parts, with stealing, instead of per-engine voice counts.
4. **One render**: parts -> bus -> master FX -> limiter, with a per-part CPU figure in `[AUDIO]` (and the second core
   as Felucca's, once measured).

## Steps (each tested in the simulator first, then measured on the board)

1. **Measure** — `psramMark()` and `audioHeapReport()` print the map at boot. Done.
2. **Stop wasting** — punch history and RACK's engine at boot. Done.
3. **One arena** — `g_arena` (audio_engine.cpp): the master FX and the four parts' engines, one lock
   (`g_arenaMtx`), the test runner's `arenahold KB` takes part of it like other loaded instruments. Done.
4. **Parts** — the owner (2026-11-13): **4 parts, interchangeable and invisible to the user**; many modes will
   be merged soon. A `Part` (instrument + voices) wrapping the four engines, the mode asking for an instrument and
   the system choosing the part (the oldest silent one), with every engine registering every module type so any
   part loads any graph. FM1's host first (it already is Felucca's part model), then SYNTH, T303, RACK. To do
   together with the mode merge.
5. **Shared voices and one render** — the voice budget across parts, then retire the per-role engines.

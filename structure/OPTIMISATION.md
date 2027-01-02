# The optimisation work (started 2026-12-27)

The owner: "les limitations viennent de 2 principaux : la surcharge CPU et l'allocation de ram [...] optimiser les processus les plus
gourmands, mettre en cache dès que possible, réduire la qualité de certains mécanismes quand la surcharge se fait sentir, gérer l'espace ram,
travailler en allocations dynamiques à la volée. Le but n'est pas de réduire les modes [...] dès qu'on veut quitter le mode et garder le
son, mettre en cache le mode gourmand".

## Where the time goes (board, 2026-12-18, us per 64 frames, budget 1451)

With nothing sounding ~365 us (25 %): speaker EQ 116, mix loop 70, limiter / governor 65, FM1's block work 50, gc 31, input 8, FX 12...
Then the voices: FM1 65 each, DX7 90-170, METAL ~100 (a cymbal ~360), ACOUSTIC ~100, SERUM 104 + 48 each, a siren ~350, RACK 300-1300.

## Done (2026-12-27; checked in the simulator and under QEMU, measured on the board on 2026-12-31: CLAUDE.md)

1. **The tracks' cache** (`src/freeze.inc`, `src/freeze_ui.inc`; PARAM > CACHE PISTES): a background track becomes a loop in PSRAM.
2. **Exact savings** (the same samples): the mix adds only the sources that sound; `Engine::gc()` returns at once with nothing to free;
   the limiter on locals; the speaker's EQ computes one side when both are equal.
3. **Internal RAM**: the USB classes never offered (network, DFU, audio card) out of the link (`src/usb_trim.c`).
4. **The firmware under QEMU** (`emu/README.md`).

## Next, in order (each needs the board to be measured)

- Read `prof`, `heap`, `loadfast`, `frzkb` on the board; compare with the table above.
- The built-in master FX (168 KB of the arena, `fxModulesInit()`) made at their first use, T303 / mod roles (63 KB) too.
- The punch's history (176 KB) given back when F3 has not been opened for a while.
- Lighter quality under load, before any voice is taken: DRIVE without its x2, METAL's new voices at half rate.
- The shared-scope twins of Osc / Filter / Env / Lfo (14 KB of IRAM) in flash: only RACK's row M uses them.
- The cache: several loops a unit (GEST LIVE / SONG), SAMPS and SLICER, RACK's arena freed while its loop is heard.

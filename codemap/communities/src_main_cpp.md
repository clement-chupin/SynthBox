# src/main.cpp

src/main.cpp, lines 9-64, 1 functions.

> A clamp that evaluates its value once: on the board Arduino's constrain() is a macro that evaluates it up to three times, and a value with a side effect (a pot's stepped(), which consumes its accumulator) then moved two or three steps, past the clamp (NOISE's K2: a palette past the table, a division by zero; METAL / MACHINE's model, MOD's shape: an index past their table).

Called from: [src/modes/slicer.inc](./src_modes_slicer_inc.md) (60), [src/modes/grain.inc](./src_modes_grain_inc.md) (23), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (16), [src/modes/gene.inc](./src_modes_gene_inc.md) (16), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (15), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (13), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (13), [src/modes/param_eq.inc](./src_modes_param_eq_inc.md) (12), [src/arp_menu.inc](./src_arp_menu_inc.md) (11), [src/modes/serum.inc](./src_modes_serum_inc.md) (11), [src/beat_menu.inc](./src_beat_menu_inc.md) (10), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (10)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9 | `grvClamp(T x, L lo, H hi)` | A clamp that evaluates its value once: on the board Arduino's constrain() is a macro that evaluates it up to three times, and a value with a side effect (a p... |  |

# src/main.cpp

src/main.cpp, lines 9-60, 1 functions.

> A clamp that evaluates its value once: on the board Arduino's constrain() is a macro that evaluates it up to three times, and a value with a side effect (a pot's stepped(), which consumes its accumulator) then moved two or three steps, past the clamp (NOISE's K2: a palette past the table, a division by zero; METAL / MACHINE's model, MOD's shape: an index past their table).

Called from: [src/modes/slicer.inc](./src_modes_slicer_inc.md) (24), [src/modes/grain.inc](./src_modes_grain_inc.md) (23), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (13), [src/modes/beat.inc](./src_modes_beat_inc.md) (10), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (9), [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (8), [src/modes/micro.inc](./src_modes_micro_inc.md) (6), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/scale_menu.inc](./src_scale_menu_inc.md) (2), [src/modes/mod.inc](./src_modes_mod_inc.md) (2), [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (2), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9 | `grvClamp(T x, L lo, H hi)` | A clamp that evaluates its value once: on the board Arduino's constrain() is a macro that evaluates it up to three times, and a value with a side effect (a p... |  |

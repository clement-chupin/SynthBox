# src/main.cpp § FX STATE

src/main.cpp, lines 4691-4795, 6 functions.

Called from: [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (17), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (17), [src/modes/mod.inc](./src_modes_mod_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4691 | `fxMenuHasOctave()` | The RACK's octave (it has no button for it: B4 deletes a module) — JY while its FX menu is open (it used to be the grid's two spare cells, OCT- / OCT+, gone ... |  |
| 4696 | `fxFiltTypName()` | Noms des types de filtre FILT — LPF, HPF, BPF |  |
| 4702 | `fxDriveTypName()` | Noms des types de saturation DRIVE — Overdrive, Distort, Fuzz, Destrukt |  |
| 4726 | `fxIdx(const FxEffect &e, int p, int n)` |  |  |
| 4728 | `fxEnumName(uint8_t fx, uint8_t p)` | The name of fxList[fx].params[p] when it is an enum (else nullptr). | fxIdx |
| 4746 | `fxCellName(uint8_t fx)` | The grid cell's label: FILT / DRIVE / DELAY show their type (LPF, FUZZ, TAPE...) | fxDriveTypName, fxFiltTypName, fxIdx |

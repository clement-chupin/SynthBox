# src/main.cpp § FX STATE

src/main.cpp, lines 4710-4814, 6 functions.

Called from: [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (17), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (17), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (3), [src/modes/mod.inc](./src_modes_mod_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4710 | `fxMenuHasOctave()` | The RACK's octave (it has no button for it: B4 deletes a module) — JY while its FX menu is open (it used to be the grid's two spare cells, OCT- / OCT+, gone ... |  |
| 4715 | `fxFiltTypName()` | Noms des types de filtre FILT — LPF, HPF, BPF |  |
| 4721 | `fxDriveTypName()` | Noms des types de saturation DRIVE — Overdrive, Distort, Fuzz, Destrukt |  |
| 4745 | `fxIdx(const FxEffect &e, int p, int n)` |  |  |
| 4747 | `fxEnumName(uint8_t fx, uint8_t p)` | The name of fxList[fx].params[p] when it is an enum (else nullptr). | fxIdx |
| 4765 | `fxCellName(uint8_t fx)` | The grid cell's label: FILT / DRIVE / DELAY show their type (LPF, FUZZ, TAPE...) | fxDriveTypName, fxFiltTypName, fxIdx |

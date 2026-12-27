# src/modes/drum_voices.inc

src/modes/drum_voices.inc, lines 23-196, 10 functions.

> The drum voices DRUMS (src/modes/drums2.inc) and POLY (src/modes/polyr.inc) play, kept from the METAL and MACHINE modes when the drum modes merged (2026-12-09, the owner: "rationnaliser les modes de drums"; the modes themselves are gone, git 507a577 has them). METAL: SOPHIE's metallic FM percussion (src/metal_sophie.inc, Matt Estela's Sophie for Schwung, MIT); MACHINE: drums synthesized from scratch, analog / FM / physical models (src/machine_dsp.inc).

Calls into: [src/main.cpp](./src_main_cpp.md) (10), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (6)

Called from: [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (6), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (5), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (4), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (3), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 23 | `mtFactoryPatch(int i, MetalPatch& p)` | The original's factory kit (set_factory_kit(), GM order, its patch() defaults); |  |
| 61 | `mtFmtP(const MetalPatch& p, int slot, char* o, size_t n, float* ...)` | A patch's parameter (kMtSlot[]'s ids), as shown, and its place in its range (the pot popup's gauge). | potEnum |
| 86 | `mtEditP(MetalPatch& p, int slot, float d, float& acc)` | A patch's parameter moved by a knob's turn d (acc: the enumerations' leftover steps). | grvClamp |
| 118 | `mcFactoryPatch(int i, MachinePatch& p)` | The factory sound of model i (MACHINE's kit was pad N = model N) | grvClamp |
| 131 | `mcFmtP(const MachinePatch& p, int k, char* o, size_t n, float* norm)` | A patch's parameter k (page * 4 + knob), as shown, and its place in its range | potEnum |
| 144 | `mcEditP(MachinePatch& p, int k, float d, float& acc)` | A patch's parameter k moved by a knob's turn d (acc: the enumerations' leftover steps) | grvClamp |
| 164 | `acModelPatch(int i, MachinePatch& p)` | The factory sound of model i | grvClamp |
| 176 | `acKitPatch(int pad, MachinePatch& p)` | DRUMS2's factory kit: bank 1 KICK SNARE CL.HAT OP.HAT TOM 1-3 CRASH, bank 2 RIM SNARE2 PED.HAT RIDE COWBELL KICK2 TAMB SHAKER | acModelPatch |
| 188 | `acFmtP(const MachinePatch& p, int k, char* o, size_t n, float* norm)` |  | mcFmtP, potEnum |
| 192 | `acEditP(MachinePatch& p, int k, float d, float& acc)` |  | grvClamp, mcEditP |

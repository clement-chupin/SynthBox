# src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)

src/modes/drums2.inc, lines 162-305, 24 functions.

> The owner: "fusionner POLY dans DRUMS, ce sera un mode activable via le menu de F2 qui rajoutera simplement une fenêtre B3. On garde l'affichage séquenceur de DRUMS actuel. On peut désactiver le mode poly [...] un drums avec poly activé est considéré comme un pattern à part entière, par conséquent, le nombre de step n'a plus de réalité concrète". A pattern with POLY on (the BEAT panel's line POLY): each drum its own LONGUEUR 1..16 steps (the owner, same day: "en mode Poly, je veux que ce soit sur 16 steps max") and BASE (a step's note value), looping alone on the shared clock read finely (dxPyAdvance()); B3's first page RYTHME: K1 LONGUEUR, K2 BASE, K3 REMPLISSAGE (one hit a detent, toward an even spread, the steps set by hand kept: EUCLI's job, dxPyFill()), K4 ALTERATION (all the drum's steps). The keys, the screen, the steps' settings, conditions: DRUMS's, on the picked drum's lengt...

Calls into: [src/modes/drum_voices.inc](./src_modes_drum_voices_inc.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (3), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (2), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (2), [src/main.cpp](./src_main_cpp.md) (1), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (1), [src/machine_dsp.inc](./src_machine_dsp_inc.md) (1), [src/acoustic_dsp.inc](./src_acoustic_dsp_inc.md) (1)

Called from: [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (77), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (40), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (6), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (4), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (4), [src/beat_menu.inc](./src_beat_menu_inc.md) (2), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [src/modes/drums2.inc § DRUMS: the SAMPLE drums' random draw (ALEA's walk, 2026-11-21)](./src_modes_drums2_inc_DRUMS_the_SAMPLE_drums_random_draw_ALEA_s_walk_2026_11_21.md) (1), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (1), [src/modes/gene.inc](./src_modes_gene_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 162 | `dxPolyOf(uint8_t pat)` |  |  |
| 163 | `dxPolyOn()` |  | dxPolyOf |
| 164 | `dxPyReset()` |  |  |
| 178 | `dxSrc(uint8_t pad)` |  | dxSrcOf |
| 179 | `dxIsMetal(uint8_t pad)` |  | dxSrc |
| 180 | `dxOn(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 181 | `dxAlt(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 182 | `dxSetAlt(uint8_t pat, uint8_t pad, uint8_t s, uint8_t a)` |  |  |
| 183 | `dxCond(uint8_t pat, uint8_t pad, uint8_t s)` |  |  |
| 184 | `dxSetCond(uint8_t pat, uint8_t pad, uint8_t s, uint8_t c)` |  |  |
| 185 | `dxLenOf(uint8_t pad)` |  | dxPolyOn, grvClamp |
| 186 | `dxLen()` | (POLY: the picked drum's) | dxLenOf |
| 187 | `dxPages()` |  | dxLen |
| 188 | `dxFactoryModel(uint8_t pad)` | the factory kit's model of this drum | acKitPatch, mtFactoryPatch |
| 195 | `dxModelName(uint8_t m)` |  |  |
| 202 | `dxFamilyName(uint8_t m)` |  | dxSrcOf |
| 203 | `dxFileName(uint8_t pad)` |  |  |
| 208 | `dxPadName(uint8_t pad)` | The drum's name: the factory kit's own (KICK, RIM...) while it has its factory model, else its model's (a sample: its file) | dxFactoryModel, dxFileName, dxModelName |
| 214 | `dxSendPad(uint8_t i)` |  | audioAcouSetPad, audioMachineSetPad, audioMetalSetPad, dxSrc |
| 220 | `dxSmpLoad(uint8_t pad)` | a SAMPLE drum's file into its key | audioLoadKey |
| 226 | `dxSmpAssign(bool load)` | The SAMPLE drums' keys: each keeps its own, the others get the free ones (8 at most); | audioStopKey, dxSmpLoad |
| 239 | `dxSmpCount(int except)` |  |  |
| 241 | `dxFactoryPad(uint8_t i)` | a drum's factory sound (its steps untouched) | acKitPatch, dxFactoryModel, mcFactoryPatch, mtFactoryPatch |
| 252 | `dxEnsure()` |  | audioModeMem, dxFactoryPad, dxPyReset, dxSendPad |

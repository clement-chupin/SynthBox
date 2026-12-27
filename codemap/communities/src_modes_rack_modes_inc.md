# src/modes/rack_modes.inc

src/modes/rack_modes.inc, lines 13-103, 12 functions.

> RACK: DRUMS and MPC played and set from the rack (2026-12-20, the owner: "dans RACK, je veux pouvoir jouer et régler le module DRUMS et MPC"). While RACK's cursor sits on an MD / MP module (and no menu, no LIER): the 16 keys are its pads (the COLS layout: DRUMS's 16 drums from the bottom-left, MPC's own pads and charleys, press and release), and its pages after the module's own (Lvl) are the sound pages of the drum last struck (DRUMS: dxSel; MPC: its pad's press sound, a DRUMS drum or an MPC cymbal), edited by K1-K4 with the modes' own code. Included after mpc.inc (DRUMS's and MPC's statics); main.cpp declares the rf*() functions. 2026-12-21 (the owner: "dans RACK, le module SIREN ne fonctionne pas, je n'arrive pas à rec des notes joué du modul drums"): SIREN too (its 16 sirens held on the keys, its pages SON LFO ENV DUB on the siren last pressed), and F2 in the focus = the mode's own...

Calls into: [src/modes/mpc.inc](./src_modes_mpc_inc.md) (15), [src/modes/siren.inc](./src_modes_siren_inc.md) (8), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (4), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (3), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (3), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (1)

Called from: [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (12), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (11), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `rfDrum(int kind)` | The drum K1-K4 edit: DRUMS's picked drum, MPC's last pad's press sound (-1: none) | dxEnsure, mpDrumEd, mpEnsure, srEnsure |
| 24 | `rfPages(int kind)` |  | dxSndPagesOf, mpEdPages, rfDrum |
| 29 | `rfPageName(int kind, int pg)` |  | dxSndLabelOf, mpEdLabel, rfDrum |
| 34 | `rfDrumName(int kind)` |  | dxPadName, mpSndName, rfDrum |
| 39 | `rfLabel(int kind, int pg, int k)` |  | dxParNameOf, mpEdPar, rfDrum |
| 44 | `rfFmt(int kind, int pg, int k, char* o, size_t n, float* norm)` |  | dxFmtOf, mpEdFmt, rfDrum, srFmt |
| 51 | `rfPot(int kind, int pg, int k, float dl)` |  | dxSndEdit, mpEdEdit, potAcc, rfDrum, srEdit |
| 59 | `rfKey(int kind, uint8_t row, uint8_t col, bool pressed)` | A key (the keys' task): DRUMS's pad = its grid place (row 0 the bottom, grid column 7 the left), MPC's own mapping | dxEnsure, dxHitAlt, dxRecHit, mpCySend, mpEnsure, mpKey, srEnsure, srPadPress +1 |
| 83 | `rfRecToggle(int kind)` | F2 in the focus: the mode's own REC (as its F2 in the mode); | dxEnsure, mpButton, mpEnsure, msgShow, srEnsure |
| 88 | `rfRecOn(int kind)` |  |  |
| 90 | `rfExit()` | RACK left: the sirens its keys hold released | srPadOff |
| 94 | `rfLed(int kind, uint8_t row, uint8_t col)` | A key's LED state: 2 the drum K1-K4 edit, 1 another, 0 none | mpPadOfSlot, mpSlotOf |

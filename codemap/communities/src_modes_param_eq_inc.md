# src/modes/param_eq.inc

src/modes/param_eq.inc, lines 13-181, 18 functions.

> PARAM's EQ SPK / EQ JACK pages (2026-12-16, the owner: "pour le réglage EQ du haut parleur, j'ai l'impression que le paramètre n'est pas actif. dans les param tu va faire 2 menu : EQ SPK et EQ JACK qui ouvriront de quoi correctement et constament régler ces sorties là"). Each output its own EQ (audio_engine.cpp's "THE OUTPUTS' EQ": audioOutEqSet()), always on, whatever MODE_HPCAL's F3 says: one DAC feeds both, so the speaker's plays while the speaker is on (the headphones hear it then) and the jack's with SORTIES = JACK SEUL; the page says which plays now. Its curve (the whole EQ of that output), its lines; the keys play DRUMS's 16 drums to listen. JY / encoder B turned: the line; JX / K1: the value; B1 or encoder B pushed: back to the cards; B2: A/B (heard without any EQ, until pressed again or the page is left); B3: the page's factory values; F4: the line's. Included after hpcal.inc...

Calls into: [src/main.cpp](./src_main_cpp.md) (12), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (11), [src/modes/hpcal.inc](./src_modes_hpcal_inc.md) (7), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (3), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (3), [include/grv_color.h](./include_grv_color_h.md) (3), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (1), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (1)

Called from: [src/modes/param.inc](./src_modes_param_inc.md) (19), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `peN()` | (s_peWhich, s_peLine: param.inc) |  |
| 14 | `peId(int line)` |  |  |
| 15 | `peName(uint8_t id)` |  |  |
| 25 | `peHz(char* o, size_t n, int hz)` |  |  |
| 26 | `peFmt(uint8_t id, char* o, size_t n)` |  | hcEqOn, hcHasEq, peHz |
| 43 | `peFreqStep(int v, int d, int lo, int hi)` | ~6 % a step | grvClamp |
| 44 | `peChanged(bool refit)` |  | grvSettingsApplyOutputs, grvSettingsChanged |
| 49 | `peStep(int d)` |  | grvClamp, grvSettingsChanged, hcHasEq, hcSetEqOn, msgShow, peChanged, peFreqStep, peId |
| 73 | `peFactory(int which, int line)` | the factory value of a line (-1: the whole page) | peChanged, peId, peN |
| 95 | `peIsOpen()` |  |  |
| 96 | `peOpen(int which)` |  | dxEnsure |
| 97 | `peClose()` |  | audioOutEqAB |
| 98 | `peLineStep(int d)` |  | grvClamp, peN |
| 99 | `peModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 in PARAM (hwv2ModeBtn()) | audioOutEqAB, audioOutEqABOn, msgShow, peClose, peFactory, peIsOpen, peOpen |
| 107 | `peKey(uint8_t row, uint8_t col, bool pressed)` | DRUMS's 16 drums, to listen (MODE_HPCAL's keys) | dxHit |
| 112 | `peRespDb(float hz)` |  | audioOutEqResponseDb, audioSpkEqResponseDb, hcEqBands, hcEqOn |
| 116 | `peDraw(char* buf, size_t bufN)` |  | audioOutEqABOn, audioOutEqLive, colRect, grvClamp, millis, peFmt, peId, peN +2 |
| 164 | `peMetric(int k)` | The runner's metrics (simtParam() 21..): the page (0 none, 1 SPK, 2 JACK), its line, the A/B, which EQ plays (0 / 1) | audioOutEqABOn, audioOutEqLive, hcEqOn |

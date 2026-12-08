# src/main.cpp § TB-303 STATE

src/main.cpp, lines 484-720, 9 functions.

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (3), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (1)

Called from: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (13), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (10), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (9), [src/main.cpp § MOD2 HELPERS](./src_main_cpp_MOD2_HELPERS.md) (6), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (3), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 484 | `t303IsSubOctWave(uint8_t w)` | Vrai si la vague utilise les sous-canaux de sous-octaves (blend via P2) | t303AmyWave |
| 495 | `t303FillWaveform(uint8_t wave, float p2, float* out, int len, bool disto =...)` | Calcule `len` échantillons normalisés [-1,1] représentant 3 cycles de la vague courante, tels que le moteur les produit avant le filtre : l'oscillateur (engi... | millis, t303AmyWave, t303IsSubOctWave |
| 596 | `t303EffReso()` |  |  |
| 597 | `t303EffEnvMod()` |  |  |
| 599 | `t303SetPatch(uint8_t p)` |  | audioT303Params, audioT303SetDisto, audioT303SetFilterType, t303EffEnvMod, t303EffReso |
| 612 | `t303CyclePatch()` |  | t303SetPatch |
| 615 | `t303AmyWave(uint8_t w)` | Returns the AMY wave constant for any t303Wave value (sentinels map to their base wave). |  |
| 630 | `t303WaveName(uint8_t w)` | Returns a short display name for any t303Wave value. |  |
| 649 | `t303P2Label(uint8_t w)` | Returns what pot 2 ("P2") actually controls for the current wave — mirrors the per-wave-type branches in the P2 pot-handling code (MODE_303S/303S2/I303/GEST2). | t303ApplyWave, t303IsSubOctWave |

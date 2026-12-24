# src/main.cpp § MOD2 HELPERS

src/main.cpp, lines 8550-8729, 6 functions.

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (54), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (9), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (6), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (7), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/main.cpp § TB-303 STATE](./src_main_cpp_TB_303_STATE.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8550 | `mod2ParamVal(uint8_t pi)` |  |  |
| 8555 | `mod2ApplyP4P7()` |  | audioSetChorus, audioSetEnvelope, audioSetFilter, audioSetFmDepth, audioSetReverb, audioSetWavefold, mod2ParamVal |
| 8604 | `feluParamVal(uint8_t pi)` |  |  |
| 8609 | `feluApplyP4P7()` |  | audioSetChorus, audioSetEnvelope, audioSetFilter, audioSetFmDepth, audioSetReverb, audioSetWavefold, feluParamVal |
| 8673 | `t303ApplyP2(float p2)` | P2 on the 303 (every 303 mode: 303S, I303, GEST2's 303), by wave: SWF / SQF / SNF = the sub-octaves' blend, SQR = the pulse width (50 % -> 2 %), NAP = its na... | audioSW2SetBlend, audioT303Duty, audioT303Pwm, audioT303Wavefold, audioT303WavefoldAsym, t303IsSubOctWave |
| 8688 | `t303ApplyWave(uint8_t prevWave, float p2)` | Apply t303Wave audio parameters after t303Wave has been updated (prevWave: the old one), P2 at p2 (< 0: the pot's). | audioSW2Deactivate, audioSW2Init, audioT303Wave, audioT303Wavefold, msgShow, t303AmyWave, t303ApplyP2, t303IsSubOctWave |

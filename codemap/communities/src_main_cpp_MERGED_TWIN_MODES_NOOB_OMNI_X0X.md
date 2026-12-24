# src/main.cpp § MERGED TWIN MODES (NOOB, OMNI, X0X)

src/main.cpp, lines 8291-8338, 3 functions.

> NOOB/NOOB2 and OMNI/OMNI2 are one menu entry each: P2 sweeps every SynthShape, then carries on into the ambient presets — crossing that boundary swaps the underlying mode (synth engine <-> MODE_AMBIENT's engine), carrying over everything the user set so the swap only changes the sound. X0X (DRUMS2/DRUMS3) is one entry too: P2 picks the 808 or 909 kit, and the live pattern/bank/transport follow the kit change.

Calls into: [src/main.cpp § NOOB2 STATE (MODE_NOOB2)](./src_main_cpp_NOOB2_STATE_MODE_NOOB2.md) (2), [src/main.cpp § NOOB STATE (MODE_NOOB)](./src_main_cpp_NOOB_STATE_MODE_NOOB.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (6)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8291 | `twinVoiceFromPot(float v)` | NOOB/NOOB2 and OMNI/OMNI2 are one menu entry each: P2 sweeps every SynthShape, then carries on into the ambient presets — crossing that boundary swaps the un... |  |
| 8293 | `noobCurVoice()` |  |  |
| 8296 | `noobSetVoice(uint8_t voice)` | voice < SHAPE_COUNT: NOOB on that SynthShape; | grvSettingsSave, noo2ApplyPreset, noo2Reseed, nooApplyVoice, nooReseed, switchMode |

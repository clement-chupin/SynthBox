# engine/modules/fx2_modules.cpp

engine/modules/fx2_modules.cpp, lines 1216-1255, 3 functions (vendored: keep changes minimal and marked).

Calls into: [ritual/core/dx7.c](./ritual_core_dx7_c.md) (3), [ritual/core/ui_internal.h](./ritual_core_ui_internal_h.md) (3)

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (3), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 1216 | `conv_builtin_ir(int which, int len, int16_t *out)` |  | clampi |
| 1218 | `conv_blobs(const int16_t *taps, int n, ConvBlob *out)` |  | clampi |
| 1232 | `register_fx2_modules(Registry &r)` |  |  |

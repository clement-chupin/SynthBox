# engine/modules/fx2_modules.cpp

engine/modules/fx2_modules.cpp, lines 703-737, 3 functions (vendored: keep changes minimal and marked).

Calls into: [ritual/core/dx7.c](./ritual_core_dx7_c.md) (3), [ritual/core/ui_internal.h](./ritual_core_ui_internal_h.md) (3)

Called from: [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 703 | `conv_builtin_ir(int which, int len, int16_t *out)` |  | clampi |
| 705 | `conv_blobs(const int16_t *taps, int n, ConvBlob *out)` |  | clampi |
| 719 | `register_fx2_modules(Registry &r)` |  |  |

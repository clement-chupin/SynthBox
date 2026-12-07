# ritual/core/dx7.h

ritual/core/dx7.h, lines 42-84, 1 functions (vendored: keep changes minimal and marked).

> Editable 6-operator FM patch (DX7 style) and the factory bank (originally AMY's DX7 patches, see tools/gen_dx7.py). Portable data + editing helpers; platform/engine/dx7_convert.cpp turns a dx7_patch_t into the engine's FM voice. Envelope: 4 stages. Stage i moves to eg_l[i] (level 0..99) in eg_t[i] milliseconds; stages 1..3 run on note-on, stage 4 (the release) runs on note-off and normally ends at 0. Levels use the DX7 scale: 99 = full, every 8 steps = 6 dB.

Calls into: [ritual/core/dx7.c](./ritual_core_dx7_c.md) (17)

Called from: [ritual/platform/engine/dx7_convert.cpp](./ritual_platform_engine_dx7_convert_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 42 | `dx7_ratio(const dx7_op_t *o)` |  | dx7_algorithm_adjust, dx7_amp, dx7_eg_adjust, dx7_eg_format, dx7_env_value, dx7_feedback_adjust, dx7_feedback_format, dx7_op_adjust +9 |

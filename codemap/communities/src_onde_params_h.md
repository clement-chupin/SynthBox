# src/onde_params.h

src/onde_params.h, lines 21-36, 5 functions.

> ONDE's parameters (GrvEP, 2026-12-31): shared by its engine (src/onde_dsp.inc, the audio thread), its mode and its screen (src/modes/onde.inc). Every value is a 0..1 float (a knob's travel). 4 a module = K1-K4.

Called from: [src/modes/onde.inc](./src_modes_onde_inc.md) (17), [src/onde_dsp.inc](./src_onde_dsp_inc.md) (5)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 21 | `odEnumOf(float v, int n)` |  |  |
| 22 | `odEnumNorm(int i, int n)` |  |  |
| 24 | `odWarp(float p, float w)` | The wave itself, one sample at phase p (0..1): the engine's shapes without their anti-aliasing (the screen's; |  |
| 28 | `odShape(float p, float sh, float pw)` |  |  |
| 35 | `odFoldGain(float f)` | cycles of the curve crossed by a full-scale wave / 2 |  |

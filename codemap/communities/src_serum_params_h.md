# src/serum_params.h

src/serum_params.h, lines 43-45, 2 functions.

> SERUM's parameters (GrvEP, 2026-12-22): shared by its engine (src/serum_dsp.inc, the audio thread) and its mode (src/modes/serum.inc, the UI). Every value is a 0..1 float (a knob's travel); the engine maps it. 11 pages of 4 = K1-K4.

Called from: [src/modes/serum.inc](./src_modes_serum_inc.md) (14), [src/serum_dsp.inc](./src_serum_dsp_inc.md) (7)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `seEnumOf(float v, int n)` |  |  |
| 44 | `seEnumNorm(int i, int n)` |  |  |

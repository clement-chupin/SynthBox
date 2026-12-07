# felucca/src/eng_wheel.c

felucca/src/eng_wheel.c, lines 73-301, 6 functions (vendored: keep changes minimal and marked).

> SPDX-License-Identifier: MIT Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */ WHEEL: a tonewheel-style additive organ. Felucca's own design. Partials: nine sines per voice at the classic drawbar footages, 16' 5 1/3' 8' 4' 2 2/3' 2' 1 3/5' 1 1/3' 1' (0.5, 1.5, 1, 2, 3, 4, 5, 6, 8 times the note), each with a level 0..8 (about 3 dB a step). One shared sine table (plain lookup), one free-running integer phase per partial: a note starts wherever its wheels are, as on the real generators. A partial

Calls into: [felucca/src/dsp.c](./felucca_src_dsp_c.md) (14)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 73 | `drw_ratio(uint32_t k, uint32_t x)` |  |  |
| 120 | `drw_part(const track_t *t)` |  |  |
| 123 | `drw_level(const int16_t *p, uint32_t k)` |  | clamp |
| 131 | `wheel_block(track_t *t)` |  | drw_level, drw_part, mulq15, sine_i |
| 180 | `wheel_note_on(track_t *t, voice_t *v)` |  | drw_part |
| 199 | `wheel_render(track_t *t, voice_t *v, int32_t *out, uint32_t n, const v...)` |  | drw_part, drw_ratio, mulq15, noise32, shl, softclip, voice_amp |

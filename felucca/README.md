# felucca/ — the Felucca-Engines, vendored

The six synthesis engines of [Felucca](https://github.com/hugelton/Felucca) (the custom firmware for the M-VAVE FM-1),
from [hugelton/Felucca-Engines](https://github.com/hugelton/Felucca-Engines) at commit `d0260074ce100a47675814b7f38d61f11176c926`
(2026-10-28), under the MIT licence (`LICENSE`, © 2026 Leo Kuroshita, Hügelton Instruments).

- `src/dsp.c`, `src/eng_*.c`, `src/felucca_engine.h`: **copied unchanged** (ANALOG, LOFI, TRIO, WHEEL, NOISE, PHASE and
  their 37 factory sounds). Keep them so, to take upstream changes as they come. One marked "GrvEP:" change (2026-12-07):
  `eng_phase.c`'s `phase_xfade()` scratch (`pd_xa`, `pd_xb`) is on the stack instead of static, since two cores render a
  part's voices at once (audio_engine.cpp's `renderFe()`); nothing else in the engines is shared between voices.
- `src/fe_tables_32k.h`: the same at 32 kHz (`--fs 32000`, with the engines' rate constants), for the ECO image (2026-12-07).
- `src/fe_tables.h`: generated at 44.1 kHz (GrvEP's rate, the engines' own: bit-exact with upstream's) by
  `python3 tools/gen_engine_tables.py src/fe_tables.h` (`tools/` is upstream's generator, unchanged).

They are not compiled on their own: `src/felucca_host.c` (GrvEP's host) includes them in one translation unit, as
`felucca_engine.h` asks, with `src/baud_va.inc` (MODE_BAUD's VA engine, GrvEP's own, in the same `engine_t` form).
Felucca's firmware itself (its voice allocator, envelopes, effects, the FM6 engine) is GPL-3.0 and is **not** copied:
the host is GrvEP's, written after its behaviour (times, envelope curves, accent; see the header of
`src/felucca_host.c`). The presets' effect sends (DIST / CHORUS / DELAY / REVERB) are not carried: the modes play
through GrvEP's own FX chain.

Used by MODE_FELUCA ("FM1": the 128-instrument bank `src/fm1_bank.inc`); test `tests/sim/30_fm1.txt`.

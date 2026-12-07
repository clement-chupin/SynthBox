# engine/dsp/fft_ref.h

engine/dsp/fft_ref.h, lines 9-53, 2 functions (vendored: keep changes minimal and marked).

> The first FFT (ADR-016), kept only as the bit-exact reference for the tests and the boot benchmark: fft_q15 must give identical bins and exponents. Not used by the engine.

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9 | `fft_q15_ref(int16_t *re, int16_t *im)` |  |  |
| 50 | `ifft_q15_ref(int16_t *re, int16_t *im)` |  | fft_q15_ref |

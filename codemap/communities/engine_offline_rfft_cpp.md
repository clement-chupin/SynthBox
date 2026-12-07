# engine/offline/rfft.cpp

engine/offline/rfft.cpp, lines 39-82, 3 functions (vendored: keep changes minimal and marked).

Calls into: [engine/offline/rfft.h](./engine_offline_rfft_h.md) (2)

Called from: [engine/offline/process.cpp](./engine_offline_process_cpp.md) (5)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 39 | `rfft_table(float *table)` |  |  |
| 46 | `rfft_forward(float *x, const float *t)` | The real signal as kM complex points z[n] = x[2n] + j x[2n + 1] (the pairs as they lie), one complex FFT, then the even and odd halves are told apart: with E... | rfft_cs |
| 65 | `rfft_inverse(float *x, const float *t)` | The other way: E[k] = (X[k] + conj X[M - k]) / 2, O[k] = w^-k (X[k] - conj X[M - k]) / 2, Z[k] = E[k] + jO[k], Z[M - k] = conj E[k] + j conj O[k]; | rfft_cs |

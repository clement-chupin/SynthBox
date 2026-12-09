# engine/modules/fx_hadamard.cpp

engine/modules/fx_hadamard.cpp, lines 364-381, 2 functions (vendored: keep changes minimal and marked).

> Hadamard: a stereo feedback-delay-network reverb, eight lines (fx_modules.h has its parameters). The loop: s = the eight delay outputs; f = damp(g . sign . s / sqrt 8) per line; m = H8 (f + the input on two lines); line perm[k] gets m[k]. What breaks the symmetry of a plain Hadamard network: - the feedback matrix is P . H8 . D (a permutation after it, sign flips before it): still orthogonal (lossless), but not symmetric and not its own inverse; its eigenvalues spread around the unit circle (smallest gap 0.72 rad of the 0.785 possible; H8's are +-1, a gap of 0) and it has no finite order (no number of passes brings a vector back). Chosen by a search over permutations and signs. - the delays are primes (pairwise coprime at every size: each length is snapped to a prime, all distinct), and no two of them are

Called from: [engine/modules/fx_modules.cpp](./engine_modules_fx_modules_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 364 | `hadamard_delays(int32_t size, int out[8])` | Each line's length scaled by the size and snapped to a prime; |  |
| 378 | `hadamard_reverb_type()` |  |  |

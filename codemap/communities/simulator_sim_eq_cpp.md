# simulator/sim_eq.cpp

simulator/sim_eq.cpp, lines 43-266, 10 functions.

> sim_eq.cpp — real-time EQ-curve window (desktop simulator only) Companion to sim_spectrogram.cpp's scrolling waterfall: instead of a history view, this window shows a single live curve of the current frequency content, plotted left (bass) to right (treble) — the classic real-time EQ/analyzer look, and more direct than the waterfall for "does turning this knob visibly move the curve" tuning-by-eye.

Called from: [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 43 | `fftInitWindow()` |  |  |
| 49 | `fft(float* re, float* im, int n)` | In-place iterative radix-2 Cooley-Tukey FFT. |  |
| 118 | `tToFreq(float t)` | A pure per-octave log scale (freq = FREQ_MIN * ratio^t) gives every octave the same pixel width — technically even, but most instruments concentrate their en... |  |
| 121 | `freqToT(float hz)` |  |  |
| 126 | `freqForCol(int x)` |  | tToFreq |
| 142 | `dbAtFreq(float hz)` |  |  |
| 160 | `rowForDb(float db)` |  |  |
| 167 | `simEqInit()` |  | fftInitWindow |
| 186 | `simEqRender()` |  | dbAtFreq, fft, freqForCol, freqToT, rowForDb |
| 259 | `simEqDestroy()` |  |  |

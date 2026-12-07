# simulator/sim_spectrogram.cpp

simulator/sim_spectrogram.cpp, lines 62-237, 7 functions.

> sim_spectrogram.cpp — real-time scrolling spectrogram window (desktop simulator only) Added specifically to test/tune FX by ear-and-eye together, especially with the noise-based synth shapes (SHAPE_NOISE_WHITE/PINK/BROWN): full-spectrum noise makes a filter/EQ/effect's frequency response immediately visible as a shape in the waterfall, rather than having to guess from a sine/pluck's mostly-empty spectrum. Taps the audio engine's own post-FX output ring buffer (output_ring / ring_write_ptr,

Calls into: [engine/core/heap.cpp](./engine_core_heap_cpp.md) (1)

Called from: [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 62 | `fftInitWindow()` |  |  |
| 68 | `fft(float* re, float* im, int n)` | In-place iterative radix-2 Cooley-Tukey FFT. |  |
| 110 | `heatColor(float mag01)` |  |  |
| 132 | `rowForFreq(float hz)` | Y row for a given frequency, matching the linear bin→row mapping used when filling each new column below (row 0 = top = USABLE_BINS-1, row SPEC_H-1 = bottom ... |  |
| 140 | `simSpectrogramInit()` |  | fftInitWindow |
| 160 | `simSpectrogramRender()` |  | fft, heatColor, rowForFreq |
| 228 | `simSpectrogramDestroy()` |  | free |

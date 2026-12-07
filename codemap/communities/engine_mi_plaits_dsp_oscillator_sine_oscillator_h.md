# engine/mi/plaits/dsp/oscillator/sine_oscillator.h

engine/mi/plaits/dsp/oscillator/sine_oscillator.h, lines 48-255, 4 functions (vendored: keep changes minimal and marked).

> Copyright 2016 Emilie Gillet. Author: Emilie Gillet (emilie.o.gillet@gmail.com) Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell

Calls into: [engine/mi/plaits/dsp/chords/chord_bank.cpp](./engine_mi_plaits_dsp_chords_chord_bank_cpp.md) (2), [engine/mi/plaits/dsp/engine/bass_drum_engine.cpp](./engine_mi_plaits_dsp_engine_bass_drum_engine_cpp.md) (2), [engine/mi/plaits/dsp/engine/grain_engine.cpp](./engine_mi_plaits_dsp_engine_grain_engine_cpp.md) (2)

Called from: [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](./engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) (9), [engine/mi/plaits/dsp/engine2/phase_distortion_engine.cpp](./engine_mi_plaits_dsp_engine2_phase_distortion_engine_cpp.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 48 | `Sine(float phase)` | Safe for phase >= 0.0f, will wrap. |  |
| 53 | `SineNoWrap(float phase)` | Potentially unsafe, if phase >= 1.25. |  |
| 58 | `SinePM(uint32_t phase, float pm)` | With positive of negative phase modulation up to an index of 32. |  |
| 74 | `SineRaw(uint32_t phase)` | Direct lookup without interpolation. | Init, SineNoWrap |

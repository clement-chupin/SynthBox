# engine/mi/braids/digital_oscillator.cpp

engine/mi/braids/digital_oscillator.cpp, lines 51-2573, 2 functions (vendored: keep changes minimal and marked).

> Copyright 2012 Emilie Gillet. Author: Emilie Gillet (emilie.o.gillet@gmail.com) Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell

Calls into: [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (5), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [engine/mi/plaits/dsp/chords/chord_bank.cpp](./engine_mi_plaits_dsp_chords_chord_bank_cpp.md) (1), [engine/mi/plaits/dsp/engine/bass_drum_engine.cpp](./engine_mi_plaits_dsp_engine_bass_drum_engine_cpp.md) (1), [engine/mi/plaits/dsp/engine/grain_engine.cpp](./engine_mi_plaits_dsp_engine_grain_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 51 | `DigitalOscillator::ComputePhaseIncrement(int16_t midi_pitch)` |  |  |
| 73 | `DigitalOscillator::ComputeDelay(int16_t midi_pitch)` |  | ComputePhaseIncrement, Init, fill, min |

# engine/mi/plaits/dsp/engine/bass_drum_engine.cpp

engine/mi/plaits/dsp/engine/bass_drum_engine.cpp, lines 38-101, 2 functions (vendored: keep changes minimal and marked).

> Copyright 2016 Emilie Gillet. Author: Emilie Gillet (emilie.o.gillet@gmail.com) Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (7), [engine/mi/plaits/dsp/engine/engine.h](./engine_mi_plaits_dsp_engine_engine_h.md) (1)

Called from: [engine/mi/plaits/dsp/engine/engine.h](./engine_mi_plaits_dsp_engine_engine_h.md) (3), [engine/mi/plaits/dsp/oscillator/sine_oscillator.h](./engine_mi_plaits_dsp_oscillator_sine_oscillator_h.md) (2), [engine/mi/braids/analog_oscillator.cpp](./engine_mi_braids_analog_oscillator_cpp.md) (1), [engine/mi/braids/digital_oscillator.cpp](./engine_mi_braids_digital_oscillator_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 38 | `BassDrumEngine::Init(BufferAllocator* allocator)` |  |  |
| 44 | `BassDrumEngine::Reset()` |  | NoteToFrequency, max, min |

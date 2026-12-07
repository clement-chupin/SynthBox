# engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp

engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp, lines 40-246, 4 functions (vendored: keep changes minimal and marked).

> Copyright 2016 Emilie Gillet. Author: Emilie Gillet (emilie.o.gillet@gmail.com) Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell

Calls into: [engine/mi/plaits/dsp/engine/engine.h](./engine_mi_plaits_dsp_engine_engine_h.md) (10), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 40 | `VirtualAnalogEngine::Init(BufferAllocator* allocator)` |  |  |
| 53 | `VirtualAnalogEngine::Reset()` |  |  |
| 61 | `Squash(float x)` |  |  |
| 65 | `VirtualAnalogEngine::ComputeDetuning(float detune)` |  | NoteToFrequency, Squash, max, min |

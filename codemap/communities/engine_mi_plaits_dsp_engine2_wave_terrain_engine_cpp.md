# engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp

engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp, lines 41-236, 6 functions (vendored: keep changes minimal and marked).

> Copyright 2021 Emilie Gillet. Author: Emilie Gillet (emilie.o.gillet@gmail.com) Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell

Calls into: [engine/mi/plaits/dsp/oscillator/sine_oscillator.h](./engine_mi_plaits_dsp_oscillator_sine_oscillator_h.md) (9), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [engine/mi/plaits/dsp/engine/engine.h](./engine_mi_plaits_dsp_engine_engine_h.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 41 | `WaveTerrainEngine::Init(BufferAllocator* allocator)` |  |  |
| 49 | `WaveTerrainEngine::Reset()` |  |  |
| 53 | `TerrainLookup(float x, float y, const int8_t* terrain)` |  |  |
| 93 | `TerrainLookupWT(float x, float y, int bank)` | Lookup from the wavetable data re-interpreted as a terrain. |  |
| 123 | `Squash(float x, float a)` |  |  |
| 128 | `WaveTerrainEngine::Terrain(float x, float y, int terrain_index)` |  | NoteToFrequency, Sine, Squash, TerrainLookup, TerrainLookupWT, max, min |

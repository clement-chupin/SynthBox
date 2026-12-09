# engine/mi/plaits/dsp/engine/engine.h

engine/mi/plaits/dsp/engine/engine.h, lines 39-133, 1 functions (vendored: keep changes minimal and marked).

> Copyright 2016 Emilie Gillet. Author: Emilie Gillet (emilie.o.gillet@gmail.com) Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell

Calls into: [engine/mi/plaits/dsp/chords/chord_bank.cpp](./engine_mi_plaits_dsp_chords_chord_bank_cpp.md) (3), [engine/mi/plaits/dsp/engine/bass_drum_engine.cpp](./engine_mi_plaits_dsp_engine_bass_drum_engine_cpp.md) (3), [engine/mi/plaits/dsp/engine/grain_engine.cpp](./engine_mi_plaits_dsp_engine_grain_engine_cpp.md) (3), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (1), [ritual/core/synth_params.c](./ritual_core_synth_params_c.md) (1)

Called from: [engine/mi/plaits/dsp/engine/virtual_analog_engine.cpp](./engine_mi_plaits_dsp_engine_virtual_analog_engine_cpp.md) (10), [engine/mi/plaits/dsp/engine/grain_engine.cpp](./engine_mi_plaits_dsp_engine_grain_engine_cpp.md) (3), [engine/mi/plaits/dsp/engine/noise_engine.cpp](./engine_mi_plaits_dsp_engine_noise_engine_cpp.md) (3), [engine/mi/plaits/dsp/engine/bass_drum_engine.cpp](./engine_mi_plaits_dsp_engine_bass_drum_engine_cpp.md) (1), [engine/mi/plaits/dsp/engine/hi_hat_engine.cpp](./engine_mi_plaits_dsp_engine_hi_hat_engine_cpp.md) (1), [engine/mi/plaits/dsp/engine/snare_drum_engine.cpp](./engine_mi_plaits_dsp_engine_snare_drum_engine_cpp.md) (1), [engine/mi/plaits/dsp/engine2/chiptune_engine.cpp](./engine_mi_plaits_dsp_engine2_chiptune_engine_cpp.md) (1), [engine/mi/plaits/dsp/engine2/phase_distortion_engine.cpp](./engine_mi_plaits_dsp_engine2_phase_distortion_engine_cpp.md) (1), [engine/mi/plaits/dsp/engine2/virtual_analog_vcf_engine.cpp](./engine_mi_plaits_dsp_engine2_virtual_analog_vcf_engine_cpp.md) (1), [engine/mi/plaits/dsp/engine2/wave_terrain_engine.cpp](./engine_mi_plaits_dsp_engine2_wave_terrain_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 39 | `NoteToFrequency(float midi_note)` |  | Init, Reset, get |

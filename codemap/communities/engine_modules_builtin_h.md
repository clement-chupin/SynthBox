# engine/modules/builtin.h

engine/modules/builtin.h, lines 21-32, 1 functions (vendored: keep changes minimal and marked).

> Structural modules every patch needs: they connect the graph to the voice manager and the output. NoteIn    (voice)  outs: pitch CV, gate, velocity. Pitch CV: q15, 1.0 = 72 semitones above C4 (note 60), -1.0 = 72 below; one LSB = 0.5625 / 256 semitone = 0.22 cent. Gate: 0 / 32767. VoiceOut  (voice)  ins: signal, signal 2. Params: Level (q15), Pan (-32768..32767), Tail (ms): longest ring-out after note-off before the voice is stolen back; In2 (0 / 1): input 2 is used. Accumulates input 1 into the voice bus and input 2 into the second bus (the rack's branch 2, ADR-041), and frees the voice once its inputs have been silent for a short time after note-off.

Calls into: [engine/dsp/q.h](./engine_dsp_q_h.md) (1), [engine/modules/builtin.cpp](./engine_modules_builtin_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 21 | `pitch_to_cv(int32_t pitch)` |  | register_builtin_modules, sat16 |

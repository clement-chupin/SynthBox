# engine/core/sequencer.cpp

engine/core/sequencer.cpp, lines 5-323, 26 functions (vendored: keep changes minimal and marked).

Calls into: [src/hw_test.cpp](./src_hw_test_cpp.md) (2)

Called from: [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (32), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (22), [src/modes/beat.inc](./src_modes_beat_inc.md) (9), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1), [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5 | `seq_steps_per_beat(int rate)` |  |  |
| 10 | `seq_slot_time(uint64_t base, uint32_t k, int steps_per_beat, int swing)` |  |  |
| 19 | `StepSeq::reset()` |  |  |
| 30 | `StepSeq::setup(const SeqSetup &s)` |  |  |
| 41 | `StepSeq::step_due(uint64_t t)` | The next step is due at t: which one it is (the direction; | play, take |
| 82 | `StepSeq::run(const Transport &tr, int frames)` |  | fire, pending, step_due, stop_all |
| 123 | `Sequencer::clear()` |  | reset |
| 131 | `Sequencer::chunk(const SeqChunk &c)` |  |  |
| 136 | `Sequencer::take()` |  |  |
| 138 | `Sequencer::emit(bool on, int note, int vel)` |  |  |
| 143 | `Sequencer::stop_all()` |  | emit |
| 152 | `Sequencer::hit(const SeqStep &s, uint64_t off_at)` | One hit of a step: its notes start, each held until off_at. | emit |
| 174 | `Sequencer::play(uint64_t t, uint32_t slot)` |  | hit |
| 194 | `Sequencer::pending(uint64_t *at)` | What is owed: a note's end, or a ratchet hit; |  |
| 202 | `Sequencer::fire()` |  | emit, hit |
| 218 | `Sequencer::advance(const Transport &tr, int frames, SeqEvent *out, int max)` |  | run |
| 226 | `PadSequencer::clear()` |  | reset |
| 235 | `PadSequencer::chunk(const PadHitChunk &c)` |  |  |
| 241 | `PadSequencer::take()` |  |  |
| 246 | `PadSequencer::emit(int pad, int level, bool release)` |  |  |
| 251 | `PadSequencer::stop_all()` |  | emit |
| 260 | `PadSequencer::hold(int pad, uint64_t off_at)` | The pad is let go at off_at (a pad pushed again before that: at the later hit's time). | emit |
| 273 | `PadSequencer::play(uint64_t t, uint32_t slot)` |  | emit, hold |
| 294 | `PadSequencer::pending(uint64_t *at)` | What is owed: a pad to let go, or a ratchet hit; |  |
| 301 | `PadSequencer::fire()` |  | emit |
| 316 | `PadSequencer::advance(const Transport &tr, int frames, PadSeqEvent *out, int max)` |  | run |

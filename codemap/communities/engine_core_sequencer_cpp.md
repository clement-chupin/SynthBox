# engine/core/sequencer.cpp

engine/core/sequencer.cpp, lines 5-360, 28 functions (vendored: keep changes minimal and marked).

Calls into: [src/hw_test.cpp](./src_hw_test_cpp.md) (2)

Called from: [ritual/platform/engine/rack_graph.cpp](./ritual_platform_engine_rack_graph_cpp.md) (32), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (22), [src/modes/beat.inc](./src_modes_beat_inc.md) (9), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (4), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (2), [engine/core/module.h](./engine_core_module_h.md) (2), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (1), [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5 | `seq_steps_per_beat(int rate)` |  |  |
| 10 | `seq_slot_time(uint64_t base, uint32_t k, int steps_per_beat, int swing)` |  |  |
| 19 | `StepSeq::reset()` |  |  |
| 32 | `StepSeq::record_pass(int skip, bool stop)` |  |  |
| 39 | `StepSeq::pass_start(uint64_t t)` | A pass starts at t, at slot slot_: the recorded one has ended, the one asked for begins. |  |
| 49 | `StepSeq::setup(const SeqSetup &s)` |  |  |
| 61 | `StepSeq::step_due(uint64_t t)` | The next step is due at t: which one it is (the direction; | pass_start, play, stop_all, take |
| 111 | `StepSeq::run(const Transport &tr, int frames)` |  | fire, pending, step_due, stop_all |
| 160 | `Sequencer::clear()` |  | reset |
| 168 | `Sequencer::chunk(const SeqChunk &c)` |  |  |
| 173 | `Sequencer::take()` |  |  |
| 175 | `Sequencer::emit(bool on, int note, int vel)` |  |  |
| 180 | `Sequencer::stop_all()` |  | emit |
| 189 | `Sequencer::hit(const SeqStep &s, uint64_t off_at)` | One hit of a step: its notes start, each held until off_at. | emit |
| 211 | `Sequencer::play(uint64_t t, uint32_t slot)` |  | hit |
| 231 | `Sequencer::pending(uint64_t *at)` | What is owed: a note's end, or a ratchet hit; |  |
| 239 | `Sequencer::fire()` |  | emit, hit |
| 255 | `Sequencer::advance(const Transport &tr, int frames, SeqEvent *out, int max)` |  | run |
| 263 | `PadSequencer::clear()` |  | reset |
| 272 | `PadSequencer::chunk(const PadHitChunk &c)` |  |  |
| 278 | `PadSequencer::take()` |  |  |
| 283 | `PadSequencer::emit(int pad, int level, bool release)` |  |  |
| 288 | `PadSequencer::stop_all()` |  | emit |
| 297 | `PadSequencer::hold(int pad, uint64_t off_at)` | The pad is let go at off_at (a pad pushed again before that: at the later hit's time). | emit |
| 310 | `PadSequencer::play(uint64_t t, uint32_t slot)` |  | emit, hold |
| 331 | `PadSequencer::pending(uint64_t *at)` | What is owed: a pad to let go, or a ratchet hit; |  |
| 338 | `PadSequencer::fire()` |  | emit |
| 353 | `PadSequencer::advance(const Transport &tr, int frames, PadSeqEvent *out, int max)` |  | run |

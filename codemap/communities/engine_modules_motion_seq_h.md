# engine/modules/motion_seq.h

engine/modules/motion_seq.h, lines 32-42, 1 functions (vendored: keep changes minimal and marked).

> Motion sequencer (the MS rack module): up to four lanes of 16 steps, each lane a value 0..100 per step that may be active or not. It outputs one control signal per lane, so "motion" is just a cable into any parameter. Clock: it has none. It follows the engine's step sequencer (ProcessCtx::seq, engine/core/sequencer.h): the step that plays and how far into it, whatever the rate, the swing and the direction are, so both are always in step. A pattern longer than the lanes' 16 steps plays them again every 16 steps. It is silent while the sequencer does not play. Lane model (apps/ritual_machine/docs/DEVELOPING.md): interpolation is always between ACTIVE steps. At position p (in steps, fractional)

Calls into: [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (2)

Called from: [engine/modules/motion_seq.cpp](./engine_modules_motion_seq_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 32 | `motion_steps(int steps)` | MotionSeq: out 0..3 = lane 1..4. | motion_lane_value_q16, register_motion_module |

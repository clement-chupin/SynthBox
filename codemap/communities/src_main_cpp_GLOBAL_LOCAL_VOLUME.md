# src/main.cpp § GLOBAL / LOCAL VOLUME

src/main.cpp, lines 6755-6931, 5 functions.

> P1's target for the current context (see gVolGlobal). P1 is an endless encoder: its turn (rawDelta) moves the current target from wherever that target is, so switching context never jumps and nothing has to be caught (the owner did not want the soft pickup, 2026-11-02). GRVEP_POT_PICKUP=1 brings the pickup back for absolute pots with end stops: the pot then only takes over a target once it reaches the stored value.

Calls into: [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1)

Called from: [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 6755 | `gestDrillSeq()` |  |  |
| 6760 | `volTarget()` |  | gestDrillSeq, mixGainApply |
| 6774 | `modeBus(AppMode m)` | P1 in a mode that has its own track in the mixer (MODE_MASTER, audio_engine.h's MixBus) sets that track's gain, the same one as MASTER's line (mixGainStep(),... |  |
| 6788 | `volPotTick()` |  | audioSetOutputOpen, audioSetSampleVolume, audioSetT303Volume, audioSetVolume, gestDrillSeq, hwv2DrawBanner, millis, mixBusBanner +3 |
| 6847 | `drawVolPopup()` |  | gestDrillSeq, hwv2DrawBanner, millis, mixBusBanner, modeBus, volTarget |

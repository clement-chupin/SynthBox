# src/main.cpp § SETUP

src/main.cpp, lines 16466-16645, 2 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (17), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (8), [src/main.cpp § BOOT CHECKS (proposition 06)](./src_main_cpp_BOOT_CHECKS_proposition_06.md) (8), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (5), [include/joystick.h](./include_joystick_h.md) (4), [include/sd_reserve.h](./include_sd_reserve_h.md) (4), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (3), [simulator/hal/freertos/semphr.h](./simulator_hal_freertos_semphr_h.md) (3), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (2), [src/keyboard.cpp](./src_keyboard_cpp.md) (2), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/main.cpp § DJ MODE](./src_main_cpp_DJ_MODE.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [simulator/sim_capi.cpp](./simulator_sim_capi_cpp.md) (1), [simulator/sim_main.cpp](./simulator_sim_main_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16466 | `setup()` |  | audioFeLoad, audioFeOpen, audioHeapReport, audioInit, audioSampleRate, audioSetEnvelope, audioSetShape, audioSetVolume +47 |
| 16620 | `djGateService()` | MODE_DJ "+" play modes: turns the held cue keys (djGateHeld) into deck play/pause. | audioDJIsLoaded, audioDJPlayPause, audioDJSeek, autoTick, djGateMode |

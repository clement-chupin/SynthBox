# src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)

src/audio_engine.cpp, lines 7713-7786, 5 functions.

> The owner: "je ne veux pas 2 versions [...] mais régler le mode eco dans les paramètres audio quality". The engine's rate is a variable (engine/dsp/config.h: sc::set_sample_rate(), Braids' and Plaits' tables with it), FM1 / FM2 have a host per rate (src/felucca_host_32k.c), every coefficient here comes from audioRateCoeffs(). A change stops the blocks (silence), reloads every engine's graph (new instances: their coefficients are computed at their creation), the master FX's modules, the FM instruments, and clocks the output at the rate. What a mode sends at its entry (T303's sound, the synth's shape...) is sent again at the next entry; the drums cooked at boot keep their rate (the sampler resamples them).

Calls into: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (19), [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](./src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) (2), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (2), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [engine/dsp/config.cpp](./engine_dsp_config_cpp.md) (1), [engine/mi/plaits/resources.cpp](./engine_mi_plaits_resources_cpp.md) (1), [engine/core/module.h](./engine_core_module_h.md) (1), [src/audio_out_esp32.cpp](./src_audio_out_esp32_cpp.md) (1), [simulator/audio_out_miniaudio.c](./simulator_audio_out_miniaudio_c.md) (1), [simulator/audio_out_web.c](./simulator_audio_out_web_c.md) (1)

Called from: [src/modes/duo.inc](./src_modes_duo_inc.md) (18), [src/modes/loop.inc](./src_modes_loop_inc.md) (5), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (3), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (2), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 7713 | `audioRateCoeffs()` | The owner: "je ne veux pas 2 versions [...] mais régler le mode eco dans les paramètres audio quality". | metalRate, sr44, srK, srPole |
| 7735 | `audioSampleRate()` |  | feRateSwitch, rackLoad |
| 7739 | `rateRestart(Engine &e, int nv)` | An engine shut down for a rate change, started again on the arena: its shutdown() gives its command ring back to the heap (the engine's change of 2026-12-09)... | init, shutdown |
| 7740 | `rateOk(bool &ok, bool part, const char *name)` |  |  |
| 7741 | `audioSetSampleRate(int sr)` |  | audioRateCoeffs, audioStrumAllOff, audio_out_set_rate, buildMainGraph, buildModularGraph, buildT303Graph, delay, destroy_module +8 |

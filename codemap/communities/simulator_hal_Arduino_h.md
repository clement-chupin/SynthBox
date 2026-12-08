# simulator/hal/Arduino.h

simulator/hal/Arduino.h, lines 101-346, 33 functions (vendored: keep changes minimal and marked).

> Arduino HAL stub for the GrvEP simulator (Linux/SDL2)

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (3), [engine/core/sequencer.cpp](./engine_core_sequencer_cpp.md) (2), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (1), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (156), [src/hw_test.cpp](./src_hw_test_cpp.md) (55), [src/hwv2/board_hwv2.cpp](./src_hwv2_board_hwv2_cpp.md) (40), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (39), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (36), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (36), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (28), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (26), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (24), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (22), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (21), [src/main.cpp § ALEA — DRUMS with random SD samples (the owner, 2026-11-21)](./src_main_cpp_ALEA_DRUMS_with_random_SD_samples_the_owner_2026_11_21.md) (19)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 101 | `millis()` | ---- Time ---- Headless test mode (grvep_sim --test, simulator/sim_test.cpp) switches to a virtual clock advanced by the test runner as it renders audio, so ... |  |
| 107 | `micros()` |  |  |
| 115 | `delay(uint32_t ms)` | In virtual time a delay() advances the clock itself (nothing else would), with a tiny real sleep so helper threads (display, sample loader) still get to run. |  |
| 119 | `delayMicroseconds(uint32_t us)` |  |  |
| 120 | `yield()` |  |  |
| 123 | `min(T a, T b)` | ---- Math helpers ---- |  |
| 124 | `max(T a, T b)` |  |  |
| 125 | `abs(T v)` |  |  |
| 126 | `sq(T v)` |  |  |
| 131 | `map(T x, TL inLo, TH inHi, FL outLo, FH outHi)` |  |  |
| 134 | `map(long x, long il, long ih, long ol, long oh)` |  |  |
| 137 | `mapf(float x, float il, float ih, float ol, float oh)` |  |  |
| 142 | `pinMode(uint8_t, uint8_t)` | ---- GPIO ---- |  |
| 143 | `digitalWrite(uint8_t, uint8_t)` |  |  |
| 144 | `digitalRead(uint8_t pin)` |  |  |
| 154 | `analogRead(uint8_t pin)` | ---- Analog read ---- Returns 0-4095 (12-bit ADC) |  |
| 163 | `analogReadResolution(uint8_t)` |  |  |
| 164 | `analogSetAttenuation(int)` |  |  |
| 167 | `temperatureRead()` | ESP32 temperature sensor stub | begin, clear, flush |
| 321 | `heap_caps_get_free_size(uint32_t)` | ---- heap_caps stub ---- |  |
| 322 | `heap_caps_get_largest_free_block(uint32_t)` |  |  |
| 323 | `heap_caps_malloc(size_t sz, uint32_t)` |  |  |
| 324 | `heap_caps_get_minimum_free_size(uint32_t)` |  |  |
| 325 | `heap_caps_free(void* p)` |  | free |
| 328 | `esp_get_free_heap_size()` | ---- esp_get_free_heap stubs ---- |  |
| 329 | `esp_get_minimum_free_heap_size()` |  |  |
| 332 | `degrees(float r)` | ---- Math ---- |  |
| 333 | `radians(float d)` |  |  |
| 334 | `sq2(float x)` |  |  |
| 335 | `random(long lo, long hi)` |  |  |
| 336 | `random(long hi)` |  |  |
| 340 | `ps_malloc(size_t sz)` | ---- PSRAM ---- ps_malloc = PSRAM malloc → just use system malloc on Linux |  |
| 341 | `heap_caps_get_total_size(uint32_t)` |  |  |

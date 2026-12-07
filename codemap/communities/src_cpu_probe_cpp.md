# src/cpu_probe.cpp

src/cpu_probe.cpp, lines 17-65, 5 functions.

> The two cores' use, measured on the board (2026-12-07, the owner: "regarde l'utilisation cpu, notamment si tu réussis à utiliser correctement l'entièreté du esp32 s3"): each core's FreeRTOS tick (1 kHz) samples the task running on it, so a task's share is its ticks over the total (statistical, +-1 % over a second). The idle tasks' share is what the core has free. Read by the test bridge's "cpu" verb and the "idle0" / "idle1" metrics (src/hw_test.cpp). Board only.

Called from: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (2), [src/hw_test.cpp](./src_hw_test_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 17 | `sample(int c)` |  |  |
| 28 | `tick0()` |  | sample |
| 29 | `tick1()` |  | sample |
| 32 | `cpuProbeStart()` |  |  |
| 39 | `cpuProbeTake(char* out, size_t n, int* idlePct, bool reset)` | Each core's tasks by share since the last call (or since cpuProbeReset()), "c0: audio2 52 loopTask 30 IDLE0 9 ... |  |

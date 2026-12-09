# simulator/sim_main.cpp

simulator/sim_main.cpp, lines 55-174, 3 functions.

> sim_main.cpp — entry point for the GrvEP PC simulator Calls the real setup() in a pthread, then runs the SDL event loop.

Calls into: [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (7), [simulator/sim_window.cpp](./simulator_sim_window_cpp.md) (6), [simulator/sim_spectrogram.cpp](./simulator_sim_spectrogram_cpp.md) (3), [simulator/sim_eq.cpp](./simulator_sim_eq_cpp.md) (3), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 55 | `arduinoThread(void*)` |  | loop, setup |
| 77 | `winOpenDebugConsole()` | The Windows build links with -mwindows (GUI subsystem, no console window, so a plain double-click doesn't flash a black cmd box behind the app) — but that al... | simTestMain |
| 93 | `main(int argc, char* argv[])` |  | simEqDestroy, simEqInit, simEqRender, simSpectrogramDestroy, simSpectrogramInit, simSpectrogramRender, simTestMain, simWindowDestroy +5 |

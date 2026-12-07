# simulator/sim_keyboard.cpp

simulator/sim_keyboard.cpp, lines 15-56, 8 functions.

> sim_keyboard.cpp — replaces keyboard.cpp in simulator build Key events are injected by sim_window via simKeyPress()

Called from: [simulator/sim_window.cpp](./simulator_sim_window_cpp.md) (11), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 15 | `setupKeyboard()` |  |  |
| 16 | `pollKeyboard()` |  |  |
| 17 | `recoverKeyboard()` |  |  |
| 19 | `readTcaGpios()` |  |  |
| 21 | `kbdGetStats(uint32_t& pollCount, uint32_t& maxIntervalMs)` |  |  |
| 25 | `setNoteKeyCallback(NoteKeyCallback cb)` |  |  |
| 27 | `getNextKeyEvent(uint8_t& row, uint8_t& col, bool& pressed)` |  |  |
| 37 | `simKeyPress(uint8_t row, uint8_t col, bool pressed)` | Called from SDL event loop (sim_window.cpp) to inject a key event |  |

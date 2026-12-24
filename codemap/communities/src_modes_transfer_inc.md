# src/modes/transfer.inc

src/modes/transfer.inc, lines 18-126, 20 functions.

Calls into: [src/xfer_card.inc](./src_xfer_card_inc.md) (15), [simulator/hal/esp_partition.h](./simulator_hal_esp_partition_h.md) (1), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (1), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [src/Leds.cpp](./src_Leds_cpp.md) (1), [src/hwv2/leds_hwv2.cpp](./src_hwv2_leds_hwv2_cpp.md) (1), [simulator/sim_leds.cpp](./simulator_sim_leds_cpp.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (23), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (1), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 18 | `xfEnter(uint8_t prev)` |  | esp_partition_find_first, grvRestart |
| 38 | `xfEnter(uint8_t prev)` |  | xfStart |
| 40 | `xfExit(uint8_t next)` |  | xfStop |
| 41 | `xfB1()` |  | xfStart, xfStop |
| 42 | `xfButton(uint8_t btn, bool pressed)` |  | xfB1 |
| 43 | `xfModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 | xfB1 |
| 48 | `xfKey(uint8_t row, uint8_t col, bool pressed)` |  |  |
| 49 | `xfPots()` |  |  |
| 50 | `xfTick()` |  |  |
| 51 | `xfLabels()` |  |  |
| 52 | `xfLeds()` |  | crdToIdx, millis |
| 61 | `xfDraw(char* buf, size_t bufN)` |  | xfDrawPage |
| 64 | `simtXfList(const char* dir)` | The runner's verbs and metrics (the card's side, as the server calls it) | xfListJson |
| 65 | `simtXfPut(const char* path, int bytes)` | a file "received" in 1000-byte pieces (bytes < 0: cut before its end) | xfUpBegin, xfUpEnd, xfUpWrite |
| 78 | `simtXfGet(const char* path)` | a file "sent": its bytes read, -1 refused | xfDlClose, xfDlOpen, xfDlRead |
| 87 | `simtXfRm(const char* path)` |  | xfRemove |
| 88 | `simtXfDemo()` | the screen as on the board, Wi-Fi on and a file coming in (the simulator has no Wi-Fi) |  |
| 94 | `simtXfMk(const char* path)` |  | xfMkdir |
| 98 | `simtXfPathOk(const char* p)` | metrics: 0 received files, 1 sent files, 2 refused, 3 the last listing's folders, 4 its files, 5 Wi-Fi on, 6 the path check of the last xfok, 7 the last list... | xfPathOk |
| 99 | `simtXf(int k)` |  |  |

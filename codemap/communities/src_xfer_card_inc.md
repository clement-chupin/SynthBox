# src/xfer_card.inc

src/xfer_card.inc, lines 38-295, 18 functions.

> The card's side of MODE_XFER's transfers, its Wi-Fi start / stop and its page on the screen (2026-12-23): shared by the synth (src/modes/transfer.inc, main.cpp) and the transfer firmware in app1 (xfer/xfer_main.cpp), which alone has the Wi-Fi (GRVEP_WIFI_XFER).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (7), [include/grv_color.h](./include_grv_color_h.md) (7), [include/sd_reserve.h](./include_sd_reserve_h.md) (6), [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (4), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (1)

Called from: [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (16), [src/modes/transfer.inc](./src_modes_transfer_inc.md) (15)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 38 | `xfBigAlloc(size_t n)` |  |  |
| 39 | `xfBigFree(void* p)` |  | free |
| 41 | `xfSetName(char* dst, size_t n, const char* path)` |  |  |
| 45 | `xfPathOk(const char* p)` |  |  |
| 51 | `xfJsonStr(char* out, size_t cap, size_t k, const char* s)` | a JSON string ("..."), escaped |  |
| 63 | `xfListJson(const char* dir, char* out, size_t cap)` |  | millis, xfJsonStr |
| 132 | `xfUpBegin(const char* path, uint32_t total)` |  | millis, remove, sdReserveEnter, sdReserveLeave, xfPathOk, xfSetName |
| 145 | `xfUpWrite(const void* buf, size_t n)` |  | millis, write |
| 152 | `xfUpEnd(bool ok)` |  | millis, remove, sdReserveLeave |
| 170 | `xfDlOpen(const char* path, uint32_t* size)` |  | millis, xfPathOk, xfSetName |
| 180 | `xfDlRead(void* buf, size_t n)` |  | millis |
| 187 | `xfDlClose(bool ok)` |  |  |
| 195 | `xfRemove(const char* path)` |  | millis, remove, xfPathOk |
| 208 | `xfMkdir(const char* path)` |  | millis, xfPathOk |
| 215 | `xfStart()` |  | xfWifiError, xfWifiStart |
| 229 | `xfStop()` |  | xfWifiStop |
| 235 | `xfSize(char* b, size_t n, uint32_t v)` |  |  |
| 240 | `xfDrawPage()` |  | colRect, xfSize, xfWifiClients |

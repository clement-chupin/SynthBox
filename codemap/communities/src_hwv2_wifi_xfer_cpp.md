# src/hwv2/wifi_xfer.cpp

src/hwv2/wifi_xfer.cpp, lines 18-247, 22 functions.

> MODE_XFER's Wi-Fi and web server, the board only (include/wifi_xfer.h). The synth makes its own access point ("GRV-mini-XXXX", WPA2, a password made from the chip's MAC: shown on the screen, nothing stored), the page at http://192.168.4.1. ESP-IDF's esp_http_server runs the requests one at a time on its own task, its stack in PSRAM (no internal RAM: ~17 KB are free after boot); the Wi-Fi's and lwIP's buffers go to PSRAM too (the framework's CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP). Started at the mode's entry, stopped at its exit (the driver's memory given back). WiFi.persistent(false): the access point's settings are not written to the NVS.

Calls into: [src/xfer_card.inc](./src_xfer_card_inc.md) (16), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (4), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (3)

Called from: [src/modes/jam.inc](./src_modes_jam_inc.md) (10), [src/project.inc](./src_project_inc.md) (8), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (4), [src/xfer_card.inc](./src_xfer_card_inc.md) (4), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (3), [include/img_fit.h](./include_img_fit_h.md) (3)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 18 | `xfWifiError()` |  |  |
| 19 | `xfWifiClients()` |  |  |
| 48 | `sz(n)` |  |  |
| 49 | `join(a,b)` |  |  |
| 50 | `msg(s)` |  |  |
| 51 | `esc(s)` |  |  |
| 52 | `ls(p)` |  | esc, fetch, join, msg, rm, split, sz |
| 70 | `rm(p)` |  | fetch, ls, msg |
| 72 | `mk()` |  | fetch, join, ls, msg |
| 74 | `put(f,i,n)` |  | join, msg, send, sz |
| 78 | `send(fs)` |  | ls, msg, put, remove |
| 87 | `argPath(httpd_req_t* r, char* out, size_t n)` | ---- the requests ---- | xfPathOk |
| 101 | `hPage(httpd_req_t* r)` |  |  |
| 105 | `hList(httpd_req_t* r)` |  | argPath, xfBigAlloc, xfBigFree, xfListJson |
| 118 | `mimeOf(const char* p)` |  |  |
| 129 | `hDownload(httpd_req_t* r)` |  | argPath, mimeOf, xfBigAlloc, xfBigFree, xfDlClose, xfDlOpen, xfDlRead |
| 153 | `hUpload(httpd_req_t* r)` |  | argPath, xfBigAlloc, xfBigFree, xfUpBegin, xfUpEnd, xfUpWrite |
| 175 | `hRemove(httpd_req_t* r)` |  | argPath, xfRemove |
| 180 | `hMkdir(httpd_req_t* r)` |  | argPath, xfMkdir |
| 186 | `xfWifiStart(char* ssid, size_t ssidN, char* pass, size_t passN, char*...)` |  | heap_caps_get_free_size, xfWifiStop |
| 232 | `xfWifiScanPrint()` | the serial port's "xfscan" (xfer_main.cpp): the radio's own view, to check it receives and what it sends at |  |
| 241 | `xfWifiStop()` |  | heap_caps_get_free_size |

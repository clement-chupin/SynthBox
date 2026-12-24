#pragma once
// MODE_XFER ("WIFI", 2026-12-23, the owner: "un mode transfert, une page web permettant de recevoir et envoyer des samples").
// Two halves:
//  - the Wi-Fi and the web server, the board only: src/hwv2/wifi_xfer.cpp (an access point, ESP-IDF's esp_http_server on a task whose
//    stack is in PSRAM); every request handled one at a time by that task;
//  - the card's side, every target (the simulator tests it): src/modes/transfer.inc (main.cpp), called by the server's handlers.
#include <stddef.h>
#include <stdint.h>

// ---- the board's Wi-Fi (wifi_xfer.cpp) ----
bool xfWifiStart(char* ssid, size_t ssidN, char* pass, size_t passN, char* ip, size_t ipN);   // false: refused (the reason: xfWifiError())
void xfWifiStop();
int  xfWifiClients();               // the devices connected to the access point
const char* xfWifiError();
void xfWifiScanPrint();            // the networks the board hears, its transmit power (the serial port's "xfscan")

// ---- the card's side (transfer.inc), called from the server's task ----
bool xfPathOk(const char* p);                                  // an absolute path on the card, no "..", not too long
int  xfListJson(const char* dir, char* out, size_t cap);       // {"path":..,"free":KB,"dirs":[..],"files":[[name,size],..]}: its length, -1 none
bool xfUpBegin(const char* path, uint32_t total);              // a file received: written to PATH.part, renamed at its end
bool xfUpWrite(const void* buf, size_t n);
bool xfUpEnd(bool ok);                                         // ok: renamed over PATH; else the part removed
bool xfDlOpen(const char* path, uint32_t* size);               // a file sent
int  xfDlRead(void* buf, size_t n);
void xfDlClose(bool ok);
bool xfRemove(const char* path);                               // a file, or an empty folder
bool xfMkdir(const char* path);
void* xfBigAlloc(size_t n);                                    // a transfer's buffer (PSRAM)
void  xfBigFree(void* p);

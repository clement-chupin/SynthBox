#pragma once
// ESP32 Preferences (NVS) simulator — one small file per key, stored next to the
// simulated SD card (simSdRoot()/.grvep_prefs/<namespace>.<key>), so the desktop and
// Android builds remember settings across launches like the board's flash does.
// Only the subset src/ actually uses is implemented.

#include <stdint.h>
#include <stdio.h>
#include <string>
#include <sys/stat.h>
#include "SD.h"

class Preferences {
public:
    bool begin(const char* name, bool readOnly = false, const char* partition_label = nullptr) {
        (void)partition_label;
        _ns = name ? name : "";
        _readOnly = readOnly;
        std::string dir = simSdRoot() + "/.grvep_prefs";
#ifdef _WIN32
        ::mkdir(dir.c_str());
#else
        ::mkdir(dir.c_str(), 0755);
#endif
        _started = true;
        return true;
    }
    void end() { _started = false; }

    size_t putBytes(const char* key, const void* value, size_t len) {
        if (!_started || _readOnly) return 0;
        FILE* f = fopen(path(key).c_str(), "wb");
        if (!f) return 0;
        size_t n = fwrite(value, 1, len, f);
        fclose(f);
        return n;
    }
    size_t getBytes(const char* key, void* buf, size_t maxLen) {
        if (!_started) return 0;
        FILE* f = fopen(path(key).c_str(), "rb");
        if (!f) return 0;
        size_t n = fread(buf, 1, maxLen, f);
        fclose(f);
        return n;
    }

private:
    std::string path(const char* key) const { return simSdRoot() + "/.grvep_prefs/" + _ns + "." + key; }
    std::string _ns;
    bool _started = false;
    bool _readOnly = false;
};

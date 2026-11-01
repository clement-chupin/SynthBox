#pragma once
// ESP32 Preferences (NVS) stub for the web build — in-memory only, like this build's SD
// stub (no persistent filesystem is mounted): values last until the page is reloaded.
// Only the subset src/ actually uses is implemented.

#include <stdint.h>
#include <string.h>
#include <map>
#include <string>
#include <vector>

class Preferences {
public:
    bool begin(const char* name, bool readOnly = false, const char* partition_label = nullptr) {
        (void)partition_label;
        _ns = name ? name : "";
        _readOnly = readOnly;
        _started = true;
        return true;
    }
    void end() { _started = false; }

    size_t putBytes(const char* key, const void* value, size_t len) {
        if (!_started || _readOnly) return 0;
        const uint8_t* p = (const uint8_t*)value;
        store()[_ns + "." + key].assign(p, p + len);
        return len;
    }
    size_t getBytes(const char* key, void* buf, size_t maxLen) {
        if (!_started) return 0;
        auto it = store().find(_ns + "." + key);
        if (it == store().end()) return 0;
        size_t n = it->second.size() < maxLen ? it->second.size() : maxLen;
        memcpy(buf, it->second.data(), n);
        return n;
    }

private:
    static std::map<std::string, std::vector<uint8_t>>& store() {
        static std::map<std::string, std::vector<uint8_t>> s;
        return s;
    }
    std::string _ns;
    bool _started = false;
    bool _readOnly = false;
};

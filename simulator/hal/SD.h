#pragma once
// SD card simulator — maps SD paths to ~/Music/ using POSIX I/O

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>   // rmdir()
#include <string>
#include <vector>
#include <algorithm>
#include "Arduino.h"
#include "SPI.h"
#ifdef __ANDROID__
#include <SDL2/SDL.h>
#endif
#ifdef _WIN32
// Arduino.h (included above) already defined INPUT/OUTPUT as pinMode() constants —
// windows.h's own same-named INPUT struct (SendInput()) would otherwise get corrupted
// by macro substitution here, same issue as AMY-Arduino.h's amy.h include; see there.
#undef INPUT
#undef OUTPUT
#include <shlobj.h>   // SHGetKnownFolderPath/FOLDERID_Music
#include <windows.h>  // WideCharToMultiByte
#define INPUT  0
#define OUTPUT 1
#endif

// "b" (binary mode) matters only on Windows — its CRT's text mode does CRLF<->LF
// translation and treats byte 0x1A as a mid-stream EOF marker, silently corrupting/
// truncating any binary file (.wav/.png/.jpg/.bvid/.mp3) that happens to contain
// those byte patterns. POSIX (Linux/Android) has no text/binary distinction at all —
// "r"/"rb" are identical there — so this is a free, harmless no-op everywhere except
// Windows, where it was the actual cause of samples/images failing to load correctly.
#define FILE_READ   "rb"
#define FILE_WRITE  "wb"
#define FILE_APPEND "ab"
#define O_READ  1
#define O_WRITE 2
#define O_CREAT 4

static inline std::string simSdRoot() {
    // Override (used by the headless tests, so they never touch the user's real ~/Music).
    if (const char* forced = getenv("GRVEP_SD_ROOT")) if (forced[0]) return std::string(forced);
#ifdef __ANDROID__
    // HOME is never set for an Android app process, so the desktop fallback
    // below resolves to an undefined/likely-unwritable "./Music" here. Use the
    // app's own external files dir instead — always available, no permissions
    // needed. This is also where the SAF import (GrvActivity.java) copies
    // picked-folder files into, so imported files land exactly where the rest
    // of the app already expects its "SD card" to be.
    const char* ext = SDL_AndroidGetExternalStoragePath();
    if (ext && ext[0]) return std::string(ext);
#endif
#ifdef _WIN32
    // Ask Windows directly for the user's actual Music folder (SHGetKnownFolderPath /
    // FOLDERID_Music) instead of assuming "%USERPROFILE%\Music" — on any machine with
    // OneDrive "Folder Backup" enabled (the default on most Windows 10/11 setups signed
    // into a Microsoft account), the real, Explorer-visible Music folder is silently
    // redirected to somewhere under %USERPROFILE%\OneDrive\Music instead, leaving the
    // raw profile path empty or nonexistent — this API resolves wherever it actually is.
    {
        PWSTR wpath = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Music, 0, nullptr, &wpath)) && wpath) {
            int need = WideCharToMultiByte(CP_UTF8, 0, wpath, -1, nullptr, 0, nullptr, nullptr);
            std::string result;
            if (need > 1) {
                result.resize(need - 1);
                WideCharToMultiByte(CP_UTF8, 0, wpath, -1, &result[0], need, nullptr, nullptr);
            }
            CoTaskMemFree(wpath);
            if (!result.empty()) return result;
        }
    }
    // Fallback if the API above ever fails: raw profile path + \Music.
    const char* home = getenv("USERPROFILE");
#else
    const char* home = getenv("HOME");
#endif
    return std::string(home ? home : ".") + "/Music";
}

#ifdef __ANDROID__
// The phone's own files (2026-12-08, the owner: "aller chercher dans les musiques du téléphone pour les samples"): the card's
// /TELEPHONE is the phone's shared storage (Music, Download...; the app asks READ_MEDIA_AUDIO at launch, sim_main.cpp), read where
// they are; the .smp caches and everything written stay in the app's own folder. An empty TELEPHONE folder is made at the root so
// the browsers list it.
#define SIM_PHONE_DIR "/TELEPHONE"
static inline const char* simPhoneRoot() { return "/storage/emulated/0"; }
#endif

static inline std::string sdAbsPath(const char* sdPath) {
#ifdef __ANDROID__
    if (sdPath && !strncmp(sdPath, SIM_PHONE_DIR, sizeof SIM_PHONE_DIR - 1)
        && (sdPath[sizeof SIM_PHONE_DIR - 1] == 0 || sdPath[sizeof SIM_PHONE_DIR - 1] == '/'))
        return std::string(simPhoneRoot()) + (sdPath + sizeof SIM_PHONE_DIR - 1);
#endif
    std::string root = simSdRoot();
    if (sdPath && sdPath[0] == '/') return root + sdPath;
    return root + "/" + (sdPath ? sdPath : "");
}

// The test runner's "sdlatency US": a 4 KB read waits US + a quarter of it (a call's own cost), others in proportion,
// as the board's SPI card does (0: no wait).
inline uint32_t g_simSdReadUs = 0;
// the runner's "writefail N": the next N writes of a file fail (nothing written: the board's lost writes, 2026-12-25)
inline int g_simSdWriteFail = 0;

class File {
public:
    File() : _fp(nullptr), _dir(nullptr), _size(0), _isDir(false) {}

    // Directory entry
    File(const char* path, bool isDir, DIR* d)
        : _fp(nullptr), _dir(d), _size(0), _isDir(isDir), _path(path) {}

    // File entry
    File(const char* path, FILE* fp, size_t sz)
        : _fp(fp), _dir(nullptr), _size(sz), _isDir(false), _path(path) {}

    operator bool() const { return _isDir ? (_dir != nullptr) : (_fp != nullptr); }
    bool isDirectory() const { return _isDir; }
    const char* name() const { return _path.c_str(); }

    // A folder's entries in name order (2026-12-08): readdir() gives them in the filesystem's order, on ext4 a hash of the names
    // seeded per filesystem, so a test drawing "a random entry" (ALEA) drew other files on GitHub's runner than here (52_alea's
    // golden). Sorted, every machine sees the same card. (The board's FAT gives them in creation order: not emulated.)
    const char* nextEntryName() {
        if (!_listed) {
            _listed = true;
            struct dirent* ent;
            while ((ent = readdir(_dir)) != nullptr)
                if (strcmp(ent->d_name, ".") && strcmp(ent->d_name, "..")) _names.push_back(ent->d_name);
            std::sort(_names.begin(), _names.end());
        }
        return _next < _names.size() ? _names[_next++].c_str() : nullptr;
    }

    File openNextFile() {
        if (!_dir) return File();
        const char* nm;
        while ((nm = nextEntryName()) != nullptr) {
            if (nm[0] == '.') continue;
            std::string child = _path + "/" + nm;
            struct stat st;
            if (::stat(child.c_str(), &st) != 0) continue;
            if (S_ISDIR(st.st_mode)) {
                DIR* d = opendir(child.c_str());
                return File(child.c_str(), true, d);
            }
            FILE* fp = fopen(child.c_str(), "rb");
            return File(child.c_str(), fp, (size_t)st.st_size);
        }
        return File();
    }

    // The next entry's path without opening it (Arduino-ESP32's FS: readdir only; openNextFile() opens every file).
    String getNextFileName(bool* isDir) {
        if (!_dir) return String("");
        const char* nm;
        while ((nm = nextEntryName()) != nullptr) {
            std::string child = _path + "/" + nm;
            struct stat st;
            if (::stat(child.c_str(), &st) != 0) continue;
            if (isDir) *isDir = S_ISDIR(st.st_mode);
            return String(child.c_str());
        }
        return String("");
    }

    int read() {
        if (!_fp) return -1;
        int c = fgetc(_fp);
        return c == EOF ? -1 : c;
    }
    size_t read(uint8_t* buf, size_t len) {
        if (!_fp) return 0;
        if (g_simSdReadUs && len >= 512) usleep(g_simSdReadUs / 4 + (useconds_t)((uint64_t)g_simSdReadUs * len / 4096));   // (below)
        return fread(buf, 1, len, _fp);
    }
    size_t write(const uint8_t* buf, size_t len) {
        if (!_fp) return 0;
        if (g_simSdWriteFail > 0 && len > 0) { g_simSdWriteFail--; return 0; }
        return fwrite(buf, 1, len, _fp);
    }

    void flush() { if (_fp) fflush(_fp); }   // (Arduino's File::flush(): DUO's time shift, its reader opened again after)
    int getWriteError() const { return 0; }
    void close() {
        if (_fp)  { fclose(_fp);    _fp  = nullptr; }
        if (_dir) { closedir(_dir); _dir = nullptr; }
    }

    uint32_t size()     const { return (uint32_t)_size; }
    uint32_t position() const { return _fp ? (uint32_t)ftell(_fp) : 0; }
    bool seek(uint32_t pos)   { return _fp ? (fseek(_fp, pos, SEEK_SET) == 0) : false; }
    bool setBufferSize(size_t) { return true; }   // the board's stdio buffer (Arduino VFS): nothing to set here
    // Matches the real Arduino File::available() contract: remaining byte count (not a
    // boolean) — callers like the WAV/MP3 chunk parsers compare it against thresholds
    // (e.g. "> 8" to ensure a full chunk header is left to read).
    int available() {
        if (!_fp) return 0;
        long cur = ftell(_fp);
        long remain = (long)_size - cur;
        return remain > 0 ? (int)remain : 0;
    }

private:
    FILE*       _fp;
    DIR*        _dir;
    size_t      _size;
    bool        _isDir;
    std::string _path;
    std::vector<std::string> _names;   // (nextEntryName())
    size_t      _next = 0;
    bool        _listed = false;
};

class SDClass {
public:
    bool begin(uint8_t, SPIClass&, uint32_t = 4000000) { return _init(); }
    bool begin(uint8_t, SPIClass&, uint32_t, const char*, uint8_t = 5) { return _init(); }   // + mountpoint, max_files (ESP32 SD)
    bool begin(uint8_t) { return _init(); }
    void end() {}  // no real unmount/remount distinction on the desktop filesystem — begin() is always idempotent

    File open(const char* path, const char* mode = FILE_READ) {
        std::string abs = sdAbsPath(path);
        struct stat st;
        if (::stat(abs.c_str(), &st) != 0) {
            // For write modes, try to create the file
            if (strcmp(mode, FILE_READ) != 0) {
                FILE* fp = fopen(abs.c_str(), mode);
                if (fp) return File(abs.c_str(), fp, 0);
            }
            return File();
        }
        if (S_ISDIR(st.st_mode)) {
            DIR* d = opendir(abs.c_str());
            if (!d) return File();
            return File(abs.c_str(), true, d);
        }
        FILE* fp = fopen(abs.c_str(), mode);
        if (!fp) return File();
        return File(abs.c_str(), fp, (size_t)st.st_size);
    }
    File open(const String& path, const char* mode = FILE_READ) {
        return open(path.c_str(), mode);
    }

    bool exists(const char* path) {
        struct stat st;
        return ::stat(sdAbsPath(path).c_str(), &st) == 0;
    }
    bool exists(const String& path) { return exists(path.c_str()); }

    bool mkdir(const char* path) {
#ifdef _WIN32
        return ::mkdir(sdAbsPath(path).c_str()) == 0;  // mingw's mkdir() takes no mode arg
#else
        return ::mkdir(sdAbsPath(path).c_str(), 0755) == 0;
#endif
    }
    bool remove(const char* path) {
        return ::remove(sdAbsPath(path).c_str()) == 0;
    }
    bool rmdir(const char* path) {
        return ::rmdir(sdAbsPath(path).c_str()) == 0;
    }
    bool rename(const char* pathFrom, const char* pathTo) {
        return ::rename(sdAbsPath(pathFrom).c_str(), sdAbsPath(pathTo).c_str()) == 0;
    }
    bool rename(const String& pathFrom, const String& pathTo) {
        return rename(pathFrom.c_str(), pathTo.c_str());
    }

    uint64_t totalBytes() const { return (uint64_t)16 * 1024 * 1024 * 1024; }
    uint64_t usedBytes()  const { return (uint64_t) 1 * 1024 * 1024 * 1024; }

private:
    bool _init() {
        std::string root = simSdRoot();
        struct stat st;
#ifdef _WIN32
        if (::stat(root.c_str(), &st) != 0) ::mkdir(root.c_str());
#else
        if (::stat(root.c_str(), &st) != 0) ::mkdir(root.c_str(), 0755);
#endif
#ifdef __ANDROID__
        ::mkdir((root + SIM_PHONE_DIR).c_str(), 0755);   // (listed at the root; its contents are the phone's: sdAbsPath())
#endif
        printf("[sim] SD card → %s\n", root.c_str());
        return true;
    }
};

extern SDClass SD;

// sim_main.cpp — entry point for the GrvEP PC simulator
// Calls the real setup() in a pthread, then runs the SDL event loop.

// SDL_main.h must be included before main() is defined.
// On Android it applies: #define main SDL_main
// so SDLActivity can find the SDL_main symbol in libmain.so.
// On Linux/Desktop this include is harmless (no rename occurs).
#include <SDL2/SDL.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#if !defined(__ANDROID__) && !defined(__EMSCRIPTEN__)
#define SIM_EXTRA_WINDOWS 1   // the spectrogram and EQ windows (one canvas only in a browser)
#endif

#include "sim_state.h"
#include <pthread.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#ifdef _WIN32
#include <windows.h>
#endif

// Forward declarations from the real main.cpp (C++ functions)
void setup();
void loop();

// sim_window API
bool simWindowInit();
void simWindowDestroy();
bool simWindowPollEvents();
void simWindowRender();
#ifdef GRVEP_HWV2
bool simWindowShot(const char* path);   // sim_window_hwv2.cpp
#endif

// sim_spectrogram API (desktop only — see sim_spectrogram.cpp)
#ifdef SIM_EXTRA_WINDOWS
bool simSpectrogramInit();
void simSpectrogramRender();
void simSpectrogramDestroy();
#endif

// sim_eq API (desktop only — see sim_eq.cpp)
#ifdef SIM_EXTRA_WINDOWS
bool simEqInit();
void simEqRender();
void simEqDestroy();
#endif

static volatile bool s_quit = false;

static void* arduinoThread(void*) {
    setup();
    while (!s_quit) {
        loop();
        // loop() never blocks on its own: on the board that's fine (it owns its core), here it
        // would pin a whole desktop CPU core. 1 ms is far below every tick loop() schedules
        // (all millis()-based: 10 ms modulation ticks, sequencer steps, 100 ms display).
        usleep(1000);
    }
    return nullptr;
}

#ifdef _WIN32
// The Windows build links with -mwindows (GUI subsystem, no console window, so a
// plain double-click doesn't flash a black cmd box behind the app) — but that also
// means every Serial.printf()/printf() call (all the SD-card/file-load diagnostics
// this app relies on for troubleshooting) had nowhere to go and was silently
// discarded. AllocConsole() + redirecting stdout/stderr to it opens a normal console
// window alongside the app so that output is visible — simplest, most standard fix
// for this exact GUI-subsystem-vs-debug-output tradeoff; the app still has no
// console flash on systems where nothing gets printed before this runs, but here we
// always want it since debug visibility was the actual ask.
static void winOpenDebugConsole() {
    AllocConsole();
    SetConsoleTitleA("GrvEP - console de debug");
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
    freopen_s(&f, "CONOUT$", "w", stderr);
    freopen_s(&f, "CONIN$",  "r", stdin);
    printf("GrvEP - console de debug. Les messages IMG:/CACHE:/WAV:/MP3:/etc. du\n");
    printf("chargement de fichiers s'affichent ici. Fermer cette fenetre ferme l'appli.\n\n");
}
#endif

#ifndef __ANDROID__
int simTestMain(const char* path);   // sim_test.cpp
#endif

int main(int argc, char* argv[]) {
#ifndef __ANDROID__
    // Headless test run (no window, no sound card, virtual clock) — see sim_test.cpp.
    if (argc >= 3 && !strcmp(argv[1], "--test")) {
        int rc = simTestMain(argv[2]);
        fflush(stdout);
        _exit(rc);   // helper threads are still blocked in their own waits — don't join them
    }
#else
    (void)argc; (void)argv;
#endif
#ifdef _WIN32
    winOpenDebugConsole();
#endif

#ifdef __ANDROID__
    // The microphone (the device's input) and the phone's music (the card's /TELEPHONE, simulator/hal/SD.h), asked before the
    // audio opens (setup()'s audioInit(), after this): SDL_AndroidRequestPermission() waits for the answer.
    SDL_AndroidRequestPermission("android.permission.RECORD_AUDIO");
    SDL_AndroidRequestPermission(SDL_GetAndroidSDKVersion() >= 33 ? "android.permission.READ_MEDIA_AUDIO"
                                                                   : "android.permission.READ_EXTERNAL_STORAGE");
#endif
    if (!simWindowInit()) {
        fprintf(stderr, "Failed to create window\n");
        return 1;
    }
#ifdef SIM_EXTRA_WINDOWS
    if (!simSpectrogramInit())
        fprintf(stderr, "Failed to create spectrogram window (continuing without it)\n");
    if (!simEqInit())
        fprintf(stderr, "Failed to create EQ window (continuing without it)\n");
#endif

    // Start the Arduino setup()/loop() thread
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&tid, &attr, arduinoThread, nullptr);
    pthread_attr_destroy(&attr);

#ifdef __EMSCRIPTEN__
    // The browser: the main thread must return to its event loop; the window polled and drawn at each animation frame
    // (setup() / loop() run on their pthread as on the desktop: web/grvmini/)
    emscripten_set_main_loop([] { simWindowPollEvents(); simWindowRender(); }, 0, 1);
#endif
#ifdef GRVEP_HWV2
    // GRVEP_SIM_SHOT=file.bmp: a picture of the window after GRVEP_SIM_SHOT_MS (3000 by default), then quit (the layout checked headless)
    const char* shot = getenv("GRVEP_SIM_SHOT");
    const int shotMs = getenv("GRVEP_SIM_SHOT_MS") ? atoi(getenv("GRVEP_SIM_SHOT_MS")) : 3000;
    const uint32_t shotAt = SDL_GetTicks() + (uint32_t)shotMs;
#endif
    // SDL event loop (must run on main thread on most platforms)
    while (!s_quit) {
#ifdef GRVEP_HWV2
        if (shot && SDL_GetTicks() >= shotAt) {
            fprintf(stderr, simWindowShot(shot) ? "window saved to %s\n" : "could not save %s\n", shot);
            s_quit = true;
            break;
        }
#endif
        if (!simWindowPollEvents()) {
            s_quit = true;
            break;
        }
        simWindowRender();
#ifdef SIM_EXTRA_WINDOWS
        simSpectrogramRender();
        simEqRender();
#endif
        // ~60 fps
        usleep(16000);
    }

#ifdef SIM_EXTRA_WINDOWS
    simSpectrogramDestroy();
    simEqDestroy();
#endif
    simWindowDestroy();
    return 0;
}

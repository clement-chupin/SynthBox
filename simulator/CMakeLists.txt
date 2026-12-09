cmake_minimum_required(VERSION 3.16)
project(grvep_sim CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

# ---- Paths ----
set(ROOT      ${CMAKE_SOURCE_DIR}/..)
set(U8G2_SRC  ${ROOT}/lib/U8g2/src)
set(U8G2_CLIB ${U8G2_SRC}/clib)
if(WIN32)
    # Cross-compiling via toolchain-mingw64.cmake / build_windows.sh — SDL2_MINGW_DIR
    # is set by build_windows.sh to wherever it bootstrapped the SDL2 mingw devel package.
    if(NOT DEFINED SDL2_MINGW_DIR)
        set(SDL2_MINGW_DIR ${CMAKE_SOURCE_DIR}/.winbuild-toolchain/SDL2-mingw/x86_64-w64-mingw32)
    endif()
    set(SDL2_INC ${SDL2_MINGW_DIR}/include)
    set(SDL2_LIB ${SDL2_MINGW_DIR}/lib)
elseif(EMSCRIPTEN)
    # The browser (web/grvmini/build.sh): Emscripten's own SDL2 port (-sUSE_SDL=2), no local headers
    set(SDL2_INC ${CMAKE_SOURCE_DIR}/hal)
    set(SDL2_LIB "")
else()
    set(SDL2_INC  ${CMAKE_SOURCE_DIR}/sdl2_local/usr/include)
    set(SDL2_LIB  ${CMAKE_SOURCE_DIR}/sdl2_local/usr/lib/x86_64-linux-gnu)
endif()

# ---- U8g2 clib sources ----
file(GLOB U8G2_SOURCES ${U8G2_CLIB}/*.c)

# ---- Vendored engine sources (SevenistSynth_RitualMachine's framework/engine, see
# structure/MIGRATION_PLAN.md). The only synth engine since AMY's removal. ----
file(GLOB_RECURSE ENGINE_SOURCES
    ${ROOT}/engine/core/*.cpp
    ${ROOT}/engine/dsp/*.cpp
    ${ROOT}/engine/modules/*.cpp
    ${ROOT}/engine/mi/*.cpp
    ${ROOT}/engine/sampler/*.cpp
    ${ROOT}/engine/offline/*.cpp
    ${ROOT}/ritual/core/*.c
    ${ROOT}/ritual/platform/engine/*.cpp
)

# ---- GrvEP original sources (compiled with simulator HAL) ----
set(GRVEP_SOURCES
    ${ROOT}/src/main.cpp
    ${ROOT}/src/audio_engine.cpp
    ${ROOT}/src/smp_import.cpp
    ${ROOT}/src/felucca_host_32k.c   # the same at 32 kHz (ECO)
    ${ROOT}/src/felucca_host.c   # FELUCA / BAUD: the Felucca-Engines (felucca/) and the VA engine, one C unit
    ${ROOT}/src/NoteMap.cpp
    # Replaced: keyboard.cpp, mux.cpp, oled.cpp, Leds.cpp, midi_usb.cpp
)

# ---- HWV2 (the friend's GRV-mini, structure/HWV2_PLAN.md phase 1b): ./build.sh hwv2 builds the simulator as that board, in build_hwv2/.
# The board's own mapping (src/hwv2/hwv2_map.cpp, leds_hwv2.cpp) replaces the first board's keyboard / window / LED table. ----
option(GRVEP_HWV2 "Build the simulator as the HWV2 board (GRV-mini)" OFF)
if(GRVEP_HWV2)
    list(APPEND GRVEP_SOURCES ${ROOT}/src/hwv2/hwv2_map.cpp ${ROOT}/src/hwv2/leds_hwv2.cpp ${ROOT}/src/hwv2/color_hwv2.cpp)
    set(SIM_KEYBOARD ${CMAKE_SOURCE_DIR}/sim_hwv2.cpp)
    set(SIM_WINDOW   ${CMAKE_SOURCE_DIR}/sim_window_hwv2.cpp)
else()
    set(SIM_KEYBOARD ${CMAKE_SOURCE_DIR}/sim_keyboard.cpp)
    set(SIM_WINDOW   ${CMAKE_SOURCE_DIR}/sim_window.cpp)
endif()

# ---- Simulator replacement sources ----
set(SIM_SOURCES
    ${CMAKE_SOURCE_DIR}/sim_main.cpp
    ${SIM_KEYBOARD}
    ${CMAKE_SOURCE_DIR}/sim_mux.cpp
    ${CMAKE_SOURCE_DIR}/sim_oled.cpp
    ${CMAKE_SOURCE_DIR}/sim_leds.cpp
    ${CMAKE_SOURCE_DIR}/sim_midi.cpp
    ${CMAKE_SOURCE_DIR}/sim_state.cpp
    ${SIM_WINDOW}
    ${CMAKE_SOURCE_DIR}/sim_mp3dec.cpp
    ${CMAKE_SOURCE_DIR}/sim_test.cpp
    # The audio output (engine/hal/hal_audio_out.h), shared with the Android and Web builds
    ${CMAKE_SOURCE_DIR}/audio_out_miniaudio.c
)

if(NOT EMSCRIPTEN)   # (the spectrogram and EQ windows: the desktop's)
    list(APPEND SIM_SOURCES ${CMAKE_SOURCE_DIR}/sim_spectrogram.cpp ${CMAKE_SOURCE_DIR}/sim_eq.cpp)
else()               # (the browser: its own output, opened from the main thread: audio_out_web.c)
    list(REMOVE_ITEM SIM_SOURCES ${CMAKE_SOURCE_DIR}/audio_out_miniaudio.c)
    list(APPEND SIM_SOURCES ${CMAKE_SOURCE_DIR}/audio_out_web.c)
endif()

add_executable(grvep_sim
    ${GRVEP_SOURCES}
    ${SIM_SOURCES}
    ${ENGINE_SOURCES}
    ${U8G2_SOURCES}
)

# ---- Include paths ----
target_include_directories(grvep_sim PRIVATE
    # Simulator HAL headers (must come BEFORE system headers so they shadow Arduino.h etc.)
    ${CMAKE_SOURCE_DIR}/hal
    ${CMAKE_SOURCE_DIR}/hal/freertos
    ${CMAKE_SOURCE_DIR}
    # GrvEP project headers
    ${ROOT}/include
    ${ROOT}/src
    # Vendored engine headers (included as "engine/core/engine.h" etc. — the repo root
    # itself is the include root, not engine/ directly)
    ${ROOT}
    # miniaudio (audio_out_miniaudio.c)
    ${CMAKE_SOURCE_DIR}/third_party/miniaudio
    # U8g2 headers
    ${U8G2_CLIB}
    ${U8G2_SRC}
    # SDL2 headers (include arch-specific dir for _real_SDL_config.h)
    ${SDL2_INC}
    ${SDL2_INC}/SDL2
    ${SDL2_INC}/x86_64-linux-gnu
    ${SDL2_INC}/x86_64-linux-gnu/SDL2
    # The RitualMachine's rack (ritual/README.md), included as "core/rack.h" etc.
    ${ROOT}/ritual
)

# ---- Compile definitions ----
target_compile_definitions(grvep_sim PRIVATE
    SIMULATOR=1
    OOPSIE_LED_FLAG=1
    $<$<BOOL:${GRVEP_HWV2}>:GRVEP_HWV2=1>
    # Vendored engine (framework/engine/dsp/config.h): 44.1kHz at most, same as the board (ECO runs it at 32 kHz, set at run time)
    ENGINE_SR=44100
    # Same engine build as the board (platformio.ini): mono delay/reverb, half-rate reverb tank and the
    # 32-entry command ring, so the simulator sounds, fills its heaps and drops commands like the ESP32.
    ENGINE_CMD_RING=32
    ENGINE_FX_MONO=1
    ENGINE_REVERB_HALF=1
    # The board's USB MIDI code paths (MODE_MIDI, notes / clock in, MMC), on the platform stubs (sim_midi.cpp).
    CONFIG_TINYUSB_MIDI_ENABLED=1
    $<$<BOOL:${WIN32}>:WIN32_LEAN_AND_MEAN>
    $<$<BOOL:${WIN32}>:NOMINMAX>
    # ^ SDL2 pulls in <windows.h> transitively on this target; without
    # WIN32_LEAN_AND_MEAN it drags in <dlgs.h>, whose own `CRGB` typedef (a Windows
    # GDI dialog-template struct, unrelated to and unluckily same-named as FastLED's
    # CRGB used throughout main.cpp) collides at global scope. NOMINMAX avoids the
    # matching min/max macro collision some other Windows header would introduce.
)

# ---- Compile options ----
target_compile_options(grvep_sim PRIVATE
    -O2
    -Wall
    -Wno-unused-variable
    -Wno-unused-function
    -Wno-unused-parameter
    -Wno-sign-compare
    -Wno-deprecated-declarations
    -fno-strict-aliasing
    # U8g2 clib compiles as C, needs relaxed settings
    $<$<COMPILE_LANGUAGE:C>:-Wno-implicit-function-declaration>
)

# ---- Link ----
if(WIN32)
    # Fully static single-file .exe: no SDL2.dll / libwinpthread-1.dll / libstdc++-6.dll
    # to ship alongside it. -mwindows = no console window (a GUI app, like any other
    # Windows program); -static(-libgcc/-libstdc++) + -lwinpthread statically pull in
    # the mingw/pthread runtime instead of needing their DLLs at runtime. The rest of
    # the list is SDL2's own static-link dependency set for Windows (from its
    # sdl2-config --static-libs), no dl/pthread (POSIX-only, not on this target).
    target_link_libraries(grvep_sim PRIVATE
        -static -static-libgcc -static-libstdc++ -lwinpthread
        -mwindows
        mingw32 SDL2main SDL2
        m dinput8 dxguid dxerr8 user32 gdi32 winmm imm32 ole32 oleaut32 shell32 setupapi version uuid
    )
    target_link_directories(grvep_sim PRIVATE ${SDL2_LIB})
elseif(EMSCRIPTEN)
    # The browser (web/grvmini/build.sh -> docs/grvmini/): the same sources, setup() / loop() and the tasks on pthreads (a pool:
    # the browser starts a worker per thread ahead), miniaudio's Web Audio worklet (its only Emscripten backend), the page served
    # cross-origin isolated (docs/coi-serviceworker.js). The card (/home/web_user/Music, in memory): web/grvmini/sd/ + the files dropped on the page.
    # GRV_WEB_TEL (web/grvmini/build.sh tel): the phone's portrait skin, the APK's (simulator/skin_tel/), its own page -> docs/grvmini/tel/
    # (the card's index.data is the desktop page's, read from ../: build.sh removes the copy)
    option(GRV_WEB_TEL "the web build with the phone's skin" OFF)
    if(GRV_WEB_TEL)
        target_compile_definitions(grvep_sim PRIVATE GRV_SKIN_TELEPHONE=1)
        set(GRV_WEB_SHELL ${ROOT}/web/grvmini/shell_tel.html)
        set(GRV_WEB_OUT ${ROOT}/docs/grvmini/tel)
    else()
        set(GRV_WEB_SHELL ${ROOT}/web/grvmini/shell.html)
        set(GRV_WEB_OUT ${ROOT}/docs/grvmini)
    endif()
    target_compile_options(grvep_sim PRIVATE -pthread -sUSE_SDL=2)
    target_link_options(grvep_sim PRIVATE
        -pthread -sUSE_SDL=2 -sAUDIO_WORKLET=1 -sWASM_WORKERS=1
        -sPTHREAD_POOL_SIZE=24 -sDEFAULT_PTHREAD_STACK_SIZE=1048576 -sSTACK_SIZE=1048576
        -sINITIAL_MEMORY=268435456 -sALLOW_MEMORY_GROWTH=0
        -sEXIT_RUNTIME=0 -sENVIRONMENT=web,worker
        --shell-file ${GRV_WEB_SHELL}
        # the card: the samples of web/grvmini/make_sd.py (index.data), the files dropped on the page written by the page's JS (FS)
        --preload-file ${ROOT}/web/grvmini/sd@/home/web_user/Music
        -sFORCE_FILESYSTEM=1 "-sEXPORTED_RUNTIME_METHODS=['FS']"
        -lm)
    set_target_properties(grvep_sim PROPERTIES SUFFIX ".html" OUTPUT_NAME "index"
        RUNTIME_OUTPUT_DIRECTORY "${GRV_WEB_OUT}")
else()
    target_link_libraries(grvep_sim PRIVATE
        # SDL2 — link to the system runtime directly (the local .so is a dangling symlink)
        /usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0.3000.0
        # Pthreads
        pthread
        # Math
        m
        # Dynamic linking for miniaudio
        dl
    )
    # Set RPATH so the binary finds libSDL2.so at runtime
    set_target_properties(grvep_sim PROPERTIES
        BUILD_RPATH "${SDL2_LIB};/usr/lib/x86_64-linux-gnu"
        INSTALL_RPATH "${SDL2_LIB}"
    )
endif()

# ---- The core as a shared library for tools/grvsim.py (HWV2 only, 2026-12-08): every source but the window and main(), plus
# sim_capi.cpp's C API. Not built by default (`cmake --build build_hwv2 --target grvsim`, done by tools/grvsim.py when missing). ----
if(GRVEP_HWV2)
    set(GRVSIM_SOURCES ${SIM_SOURCES})
    list(REMOVE_ITEM GRVSIM_SOURCES ${CMAKE_SOURCE_DIR}/sim_main.cpp ${SIM_WINDOW})
    add_library(grvsim SHARED EXCLUDE_FROM_ALL
        ${GRVEP_SOURCES} ${GRVSIM_SOURCES} ${CMAKE_SOURCE_DIR}/sim_capi.cpp ${ENGINE_SOURCES} ${U8G2_SOURCES})
    get_target_property(_inc grvep_sim INCLUDE_DIRECTORIES)
    get_target_property(_def grvep_sim COMPILE_DEFINITIONS)
    get_target_property(_opt grvep_sim COMPILE_OPTIONS)
    target_include_directories(grvsim PRIVATE ${_inc})
    target_compile_definitions(grvsim PRIVATE ${_def})
    target_compile_options(grvsim PRIVATE ${_opt})
    set_target_properties(grvsim PROPERTIES POSITION_INDEPENDENT_CODE ON PREFIX "lib")
    if(WIN32)
        target_link_libraries(grvsim PRIVATE -static-libgcc -static-libstdc++ -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
            mingw32 SDL2 m dinput8 dxguid user32 gdi32 winmm imm32 ole32 oleaut32 shell32 setupapi version uuid)
        target_link_directories(grvsim PRIVATE ${SDL2_LIB})
    else()
        target_link_libraries(grvsim PRIVATE /usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0.3000.0 pthread m dl)
    endif()
endif()

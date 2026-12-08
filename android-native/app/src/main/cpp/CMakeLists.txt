cmake_minimum_required(VERSION 3.18)
project(grvep_android CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

# ---- Paths (relative to this CMakeLists.txt directory) ----
# Structure: GrvEP/android-native/app/src/main/cpp/CMakeLists.txt
#   4 levels up (../../../../)           = GrvEP/android-native/
#   5 levels up (../../../../../)        = GrvEP/
get_filename_component(ANDROID_NATIVE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)
get_filename_component(GRVEP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../../.." ABSOLUTE)

set(SDL2_DIR       "${ANDROID_NATIVE_ROOT}/SDL2")
set(SIM_DIR        "${GRVEP_ROOT}/simulator")
set(U8G2_SRC       "${GRVEP_ROOT}/lib/U8g2/src")
set(U8G2_CLIB      "${U8G2_SRC}/clib")

# ---- SDL2 ----
# SDL2's CMakeLists detects Android via the NDK toolchain and compiles accordingly
add_subdirectory("${SDL2_DIR}" SDL2_build)

# ---- Vendored engine sources (the only synth engine since AMY's removal; same glob as
# simulator/CMakeLists.txt — this build had not been given them since the fork) ----
file(GLOB_RECURSE ENGINE_SOURCES
    "${GRVEP_ROOT}/engine/core/*.cpp"
    "${GRVEP_ROOT}/engine/dsp/*.cpp"
    "${GRVEP_ROOT}/engine/modules/*.cpp"
    "${GRVEP_ROOT}/engine/mi/*.cpp"
    "${GRVEP_ROOT}/engine/sampler/*.cpp"
    "${GRVEP_ROOT}/engine/offline/*.cpp"
    "${GRVEP_ROOT}/ritual/core/*.c"
    "${GRVEP_ROOT}/ritual/platform/engine/*.cpp"
)

# ---- U8g2 clib sources ----
file(GLOB U8G2_SOURCES "${U8G2_CLIB}/*.c")

# ---- GrvEP core sources ----
set(GRVEP_SOURCES
    "${GRVEP_ROOT}/src/main.cpp"
    "${GRVEP_ROOT}/src/audio_engine.cpp"
    "${GRVEP_ROOT}/src/smp_import.cpp"
    "${GRVEP_ROOT}/src/felucca_host_32k.c"
    "${GRVEP_ROOT}/src/felucca_host.c"
    "${GRVEP_ROOT}/src/NoteMap.cpp"
)

# ---- The board: HWV2 (GRV-mini, the main target since 2026-11-29) with its skin window, as tools/anim/grvanim.py's videos
# (simulator/sim_window_hwv2.cpp, the skin embedded: simulator/skin/skin_pack.h); -DGRVEP_HWV2=OFF builds the first board's ----
option(GRVEP_HWV2 "The HWV2 board (GRV-mini)" ON)
if(GRVEP_HWV2)
    list(APPEND GRVEP_SOURCES "${GRVEP_ROOT}/src/hwv2/hwv2_map.cpp" "${GRVEP_ROOT}/src/hwv2/leds_hwv2.cpp" "${GRVEP_ROOT}/src/hwv2/color_hwv2.cpp")
    set(SIM_KEYBOARD "${SIM_DIR}/sim_hwv2.cpp")
    set(SIM_WINDOW   "${SIM_DIR}/sim_window_hwv2.cpp")
else()
    set(SIM_KEYBOARD "${SIM_DIR}/sim_keyboard.cpp")
    set(SIM_WINDOW   "${SIM_DIR}/sim_window.cpp")
endif()

# ---- Simulator replacement sources ----
set(SIM_SOURCES
    "${SIM_DIR}/sim_main.cpp"
    "${SIM_KEYBOARD}"
    "${SIM_DIR}/sim_mux.cpp"
    "${SIM_DIR}/sim_oled.cpp"
    "${SIM_DIR}/sim_leds.cpp"
    "${SIM_DIR}/sim_midi.cpp"
    "${SIM_DIR}/sim_state.cpp"
    "${SIM_WINDOW}"
    "${SIM_DIR}/sim_mp3dec.cpp"
    # The audio output (engine/hal/hal_audio_out.h), shared with the desktop and Web builds
    "${SIM_DIR}/audio_out_miniaudio.c"
)

# ---- libmain.so — loaded by SDLActivity ----
add_library(main SHARED
    ${GRVEP_SOURCES}
    ${SIM_SOURCES}
    ${ENGINE_SOURCES}
    ${U8G2_SOURCES}
)

# ---- Include paths ----
target_include_directories(main PRIVATE
    # Simulator HAL (shadows Arduino.h, U8g2lib.h, etc.)
    "${SIM_DIR}/hal"
    "${SIM_DIR}/hal/freertos"
    "${SIM_DIR}"
    # GrvEP project headers
    "${GRVEP_ROOT}/include"
    "${GRVEP_ROOT}/src"
    # The vendored engine (included as "engine/core/engine.h": the repo root is the include root)
    "${GRVEP_ROOT}"
    # miniaudio (audio_out_miniaudio.c)
    "${SIM_DIR}/third_party/miniaudio"
    # U8g2
    "${U8G2_CLIB}"
    "${U8G2_SRC}"
    # SDL2 headers (from the SDL2 build target)
    "$<TARGET_PROPERTY:SDL2,INCLUDE_DIRECTORIES>"
    # The RitualMachine's rack (ritual/README.md), included as "core/rack.h" etc.
    "${GRVEP_ROOT}/ritual"
)

# ---- Compile definitions ----
target_compile_definitions(main PRIVATE
    SIMULATOR=1
    OOPSIE_LED_FLAG=1
    # Vendored engine (engine/dsp/config.h): 44.1kHz, same as the board and the simulator.
    ENGINE_SR=44100
    # Same engine build as the board (platformio.ini): mono delay/reverb, half-rate reverb tank and the
    # 32-entry command ring, so the simulator sounds, fills its heaps and drops commands like the ESP32.
    ENGINE_CMD_RING=32
    ENGINE_FX_MONO=1
    ENGINE_REVERB_HALF=1
    # The board's USB MIDI code paths (MODE_MIDI, notes / clock in, MMC), on the platform stubs (sim_midi.cpp).
    CONFIG_TINYUSB_MIDI_ENABLED=1
    $<$<BOOL:${GRVEP_HWV2}>:GRVEP_HWV2=1>
    $<$<BOOL:${GRVEP_HWV2}>:GRV_SKIN_TELEPHONE=1>   # the phone skin (simulator/skin_tel/)
    # Suppress PROGMEM / pgm_read_byte for Android (already defined in hal/pgmspace.h)
)

# ---- Compile options ----
target_compile_options(main PRIVATE
    -O2
    -Wall
    -Wno-unused-variable
    -Wno-unused-function
    -Wno-unused-parameter
    -Wno-sign-compare
    -Wno-deprecated-declarations
    -fno-strict-aliasing
    $<$<COMPILE_LANGUAGE:C>:-Wno-implicit-function-declaration>
)

# ---- Link libraries ----
target_link_libraries(main PRIVATE
    SDL2        # SDL2 shared library (libSDL2.so)
    android     # Android NDK platform lib
    log         # Logcat (printf replacement on Android)
    OpenSLES    # Audio backend for miniaudio (older devices)
    # aaudio is included via miniaudio's detection on API 26+
    EGL
    GLESv1_CM
    GLESv2
    # pthread is part of Android libc — do not link explicitly
    m
    dl
    atomic
)

cmake_minimum_required(VERSION 3.16)
project(grvep_web CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

# ---- Paths ----
set(ROOT      ${CMAKE_SOURCE_DIR}/..)
set(U8G2_SRC  ${ROOT}/lib/U8g2/src)
set(U8G2_CLIB ${U8G2_SRC}/clib)

# ---- U8g2 clib sources ----
file(GLOB U8G2_SOURCES ${U8G2_CLIB}/*.c)

# ---- Vendored engine sources (SevenistSynth_RitualMachine's framework/engine, see
# structure/MIGRATION_PLAN.md) — the only synth engine since AMY's removal; plain portable
# C++17 DSP, no Emscripten-specific requirement. ----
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

# ---- GrvEP original sources (compiled with the web HAL) ----
set(GRVEP_SOURCES
    ${ROOT}/src/main.cpp
    ${ROOT}/src/audio_engine.cpp
    ${ROOT}/src/smp_import.cpp
    ${ROOT}/src/felucca_host_32k.c   # the same at 32 kHz (ECO)
    ${ROOT}/src/felucca_host.c   # FELUCA / BAUD: the Felucca-Engines (felucca/) and the VA engine, one C unit
    ${ROOT}/src/NoteMap.cpp
    # Replaced: keyboard.cpp, mux.cpp, oled.cpp, Leds.cpp, midi_usb.cpp, mp3dec.cpp
)

# ---- Web replacement sources ----
set(WEB_SOURCES
    ${CMAKE_SOURCE_DIR}/web_main.cpp
    ${CMAKE_SOURCE_DIR}/web_keyboard.cpp
    ${CMAKE_SOURCE_DIR}/web_mux.cpp
    ${CMAKE_SOURCE_DIR}/web_oled.cpp
    ${CMAKE_SOURCE_DIR}/web_leds.cpp
    ${CMAKE_SOURCE_DIR}/web_midi.cpp
    ${CMAKE_SOURCE_DIR}/web_mp3dec.cpp
    ${CMAKE_SOURCE_DIR}/web_state.cpp
    ${CMAKE_SOURCE_DIR}/web_tasks.cpp
    # The audio output (engine/hal/hal_audio_out.h), shared with the desktop and Android builds
    ${ROOT}/simulator/audio_out_miniaudio.c
)

add_executable(grvep_web
    ${GRVEP_SOURCES}
    ${WEB_SOURCES}
    ${ENGINE_SOURCES}
    ${U8G2_SOURCES}
)

# ---- Include paths ----
target_include_directories(grvep_web PRIVATE
    # Web HAL headers (must come BEFORE system headers so they shadow Arduino.h etc.)
    ${CMAKE_SOURCE_DIR}/hal
    ${CMAKE_SOURCE_DIR}/hal/freertos
    ${CMAKE_SOURCE_DIR}
    # GrvEP project headers
    ${ROOT}/include
    ${ROOT}/src
    # Vendored engine headers (included as "engine/core/engine.h" etc.)
    ${ROOT}
    # miniaudio (simulator/audio_out_miniaudio.c)
    ${ROOT}/simulator/third_party/miniaudio
    # U8g2 headers
    ${U8G2_CLIB}
    ${U8G2_SRC}
    # The RitualMachine's rack (ritual/README.md), included as "core/rack.h" etc.
    ${ROOT}/ritual
)

# ---- Compile definitions ----
# SIMULATOR=1 reuses every "not real ESP32 hardware" code path already present in
# src/main.cpp/src/audio_engine.cpp for the desktop simulator (the miniaudio output,
# the audioHandlerTask-queue-drain fallback in loop(), the on-screen control-label
# mirror) — all of which the web build needs too. __EMSCRIPTEN__ is defined
# automatically by emcc itself.
# MA_ENABLE_AUDIO_WORKLETS: this vendored miniaudio.h's __EMSCRIPTEN__ backend has NO
# non-worklet fallback at all (confirmed by reading it — every code path under
# `#if defined(__EMSCRIPTEN__)` goes through emscripten_create_wasm_audio_worklet_node()),
# so this define (and -sAUDIO_WORKLET=1/-sWASM_WORKERS=1/-pthread below) aren't optional
# extras, they're the only way this backend produces sound at all (the settings AMY's own
# web build used for this same miniaudio.h, kept since its removal).
target_compile_definitions(grvep_web PRIVATE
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
    MA_ENABLE_AUDIO_WORKLETS=1
)

# ---- Compile options ----
# -pthread: required at COMPILE time too, not just link — without it, audio_out_miniaudio.c
# (and anything else) calling pthread_mutex_*/pthread_create fails to link with "undefined
# symbol", since Emscripten only provides real pthread_* implementations in a -pthread build
# (see the matching -pthread in target_link_options below for why this is unavoidable here).
target_compile_options(grvep_web PRIVATE
    -O2
    -pthread
    -Wno-unused-variable
    -Wno-unused-function
    -Wno-unused-parameter
    -Wno-sign-compare
    -Wno-deprecated-declarations
    -fno-strict-aliasing
    $<$<COMPILE_LANGUAGE:C>:-Wno-implicit-function-declaration>
)

# ---- Emscripten link flags (structure/WEB_SIMULATOR.md's exact flag set, plus
# EXPORTED_FUNCTIONS/EXPORTED_RUNTIME_METHODS so the bridge functions and
# ccall/cwrap are actually reachable from docs/index.html's JS) ----
#   -sMODULARIZE=1 -sEXPORT_NAME=createGrvEP   module factory instead of an auto-run global
#   -sASYNCIFY               needed for this build's Emscripten-fiber-based FreeRTOS task
#                             emulation (web_tasks.cpp) — separate from, and in addition to,
#                             the audio worklet thread below
#   -pthread -sAUDIO_WORKLET=1 -sWASM_WORKERS=1   real Web Audio Worklet support, the only
#                             way this miniaudio.h backend produces sound in a browser (see
#                             target_compile_definitions' comment). Emscripten's own
#                             documentation (settings.js) states AUDIO_WORKLET "depends on
#                             WASM_WORKERS and Wasm SharedArrayBuffer" — i.e. -pthread is not
#                             optional once AUDIO_WORKLET is requested, and the resulting
#                             SharedArrayBuffer usage means the page MUST be served
#                             cross-origin-isolated (COOP/COEP response headers) in any
#                             browser enforcing Spectre mitigations. GitHub Pages cannot set
#                             custom response headers at all — docs/coi-serviceworker.js
#                             (vendored, see docs/index.html's own comment) works around
#                             that entirely client-side, so this still works as a plain
#                             GitHub Pages static site with no server-side config.
#                             ⚠️ Incompatible with -sSINGLE_FILE=1 (Emscripten hard-errors:
#                             "-sAUDIO_WORKLET does not support -sSINGLE_FILE") — dropped;
#                             the extra .wasm/.aw.js/.ww.js files are same-origin static
#                             assets GitHub Pages serves exactly like any other file, no
#                             CORS involved (CORS only applies cross-origin).
#   -sINITIAL_MEMORY=67108864 / -sALLOW_MEMORY_GROWTH=1   64MB start, grow as needed
#   --no-entry                no auto-called main(); JS calls grvepBoot() itself
# Each flag is passed as its own target_link_options() list element (rather than one
# combined LINK_FLAGS string) so CMake quotes the EXPORTED_FUNCTIONS/EXPORTED_RUNTIME_METHODS
# values (which contain brackets, commas and single quotes) correctly regardless of generator.
target_link_options(grvep_web PRIVATE
    -sMODULARIZE=1
    -sEXPORT_NAME=createGrvEP
    -sASYNCIFY
    -pthread
    -sAUDIO_WORKLET=1
    -sWASM_WORKERS=1
    -sINITIAL_MEMORY=67108864
    -sALLOW_MEMORY_GROWTH=1
    --no-entry
    "-sEXPORTED_RUNTIME_METHODS=['ccall','cwrap','HEAPU8','HEAPF32']"
    "-sEXPORTED_FUNCTIONS=['_grvepBoot','_simKeyPress','_getJoyXPtr','_getJoyYPtr','_getJoySWPtr','_getSliderPtr','_getOledBuffer','_getOledWidth','_getOledHeight','_getLedsBuffer','_getLedsCount','_isOledDirty','_isLedsDirty','_malloc','_free']"
    -lm
)

set_target_properties(grvep_web PROPERTIES
    SUFFIX ".js"
    RUNTIME_OUTPUT_DIRECTORY "${ROOT}/docs"
    OUTPUT_NAME "grvep"
)

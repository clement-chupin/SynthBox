#!/bin/bash
# The GRV-mini simulator in a browser: the HWV2 desktop simulator (simulator/, its skin window sim_window_hwv2.cpp, the same as
# tools/anim/grvanim.py's videos) built by Emscripten -> docs/grvmini/ (index.html, .js, .wasm, .data = the card: web/grvmini/sd/, layout.txt).
# Serve the repo root (python3 -m http.server 8080), open http://localhost:8080/docs/grvmini/
set -e
SELF="$(cd "$(dirname "$0")" && pwd)/$(basename "$0")"
cd "$(dirname "$0")"
if [ -f "$HOME/emsdk/emsdk_env.sh" ]; then source "$HOME/emsdk/emsdk_env.sh" >/dev/null 2>&1
elif ! command -v emcc >/dev/null 2>&1; then
    echo "emcc not found: git clone https://github.com/emscripten-core/emsdk.git ~/emsdk && ~/emsdk/emsdk install latest && ~/emsdk/emsdk activate latest" >&2
    exit 1
fi
# ./build.sh: the PC page (docs/grvmini/); ./build.sh tel: the phone's (docs/grvmini/tel/, the APK's portrait skin; the PC page sends a phone
# there); ./build.sh all: both
if [ "$1" = "all" ]; then shift; "$SELF" pc "$@"; "$SELF" tel "$@"; exit 0; fi
TEL=OFF; BUILD=build
if [ "$1" = "tel" ]; then TEL=ON; BUILD=build_tel; shift; elif [ "$1" = "pc" ]; then shift; fi
mkdir -p $BUILD
cd $BUILD
emcmake cmake ../../../simulator -DGRVEP_HWV2=ON -DGRV_WEB_TEL=$TEL -DCMAKE_BUILD_TYPE=Release "$@"
[ -d ../sd/SAMPLES ] || python3 ../make_sd.py      # the card's samples (made by the desktop simulator: cd simulator && ./build.sh hwv2)
emmake make -j"$(nproc)" grvep_sim
cp ../grv_micro.js ../../../docs/grvmini/grv_micro.js   # the microphone and the recordings (both pages)
if [ $TEL = ON ]; then
    # the card: the PC page's index.data (shell_tel.html reads ../index.data); the same files -> the same bytes, checked
    if [ -f ../../../docs/grvmini/index.data ] && ! cmp -s ../../../docs/grvmini/tel/index.data ../../../docs/grvmini/index.data; then
        echo "docs/grvmini/tel/index.data differs from docs/grvmini/index.data: rebuild the PC page too (./build.sh all)" >&2; exit 1
    fi
    rm -f ../../../docs/grvmini/tel/index.data
    echo ""; echo "Build done: docs/grvmini/tel/index.html"
    exit 0
fi
cp ../../../simulator/skin/layout.txt ../../../docs/grvmini/layout.txt   # the page's PC-key labels (shell.html)
echo ""
echo "Build done: docs/grvmini/index.html"
echo "Serve with: python3 -m http.server 8080 (from the repo root), then open http://localhost:8080/docs/grvmini/"

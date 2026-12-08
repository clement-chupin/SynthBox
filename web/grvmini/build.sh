#!/bin/bash
# The GRV-mini simulator in a browser: the HWV2 desktop simulator (simulator/, its skin window sim_window_hwv2.cpp, the same as
# tools/anim/grvanim.py's videos) built by Emscripten -> docs/grvmini/ (index.html, .js, .wasm, .data = the card: web/grvmini/sd/, layout.txt).
# Serve the repo root (python3 -m http.server 8080), open http://localhost:8080/docs/grvmini/
set -e
cd "$(dirname "$0")"
if [ -f "$HOME/emsdk/emsdk_env.sh" ]; then source "$HOME/emsdk/emsdk_env.sh" >/dev/null 2>&1
elif ! command -v emcc >/dev/null 2>&1; then
    echo "emcc not found: git clone https://github.com/emscripten-core/emsdk.git ~/emsdk && ~/emsdk/emsdk install latest && ~/emsdk/emsdk activate latest" >&2
    exit 1
fi
mkdir -p build
cd build
emcmake cmake ../../../simulator -DGRVEP_HWV2=ON -DCMAKE_BUILD_TYPE=Release "$@"
[ -d ../sd/SAMPLES ] || python3 ../make_sd.py      # the card's samples (made by the desktop simulator: cd simulator && ./build.sh hwv2)
emmake make -j"$(nproc)" grvep_sim
cp ../../../simulator/skin/layout.txt ../../../docs/grvmini/layout.txt   # the page's PC-key labels (shell.html)
echo ""
echo "Build done: docs/grvmini/index.html"
echo "Serve with: python3 -m http.server 8080 (from the repo root), then open http://localhost:8080/docs/grvmini/"

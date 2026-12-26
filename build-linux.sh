#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

for tool in g++ gcc; do
    command -v "$tool" >/dev/null 2>&1 || { echo "Missing required tool: $tool" >&2; exit 1; }
done

echo "[1/3] Building dependency-free TRGVM console runtime"
g++ -std=c++17 -O2 -pipe -Wall -Wextra -Wpedantic TRG-VM.cpp -o trgvm
chmod +x trgvm

echo "[2/3] Running portable VM regression tests"
bash ./tests/vm/run-tests.sh

echo "[3/3] Checking optional Linux graphical dependencies"
if ! command -v pkg-config >/dev/null 2>&1 || ! pkg-config --exists sdl2 SDL2_ttf; then
    echo "SDL2 development packages are unavailable."
    echo "The portable console runtime is ready: ./trgvm compile file.trg -o file.trgb"
    echo "Run bytecode with: ./trgvm run file.trgb"
    echo "Install SDL2 + SDL2_ttf development packages to build the optional Linux Studio."
    exit 0
fi

[[ -f TRG-Linux-Studio.inc ]] || { echo "Missing TRG-Linux-Studio.inc" >&2; exit 1; }
[[ -f trg-game-engine/include/trg_game_engine.h && -f trg-game-engine/src/trg_game_engine.cpp ]] || { echo "Missing native TRG engine source files" >&2; exit 1; }

echo "[optional] Building libtrg.so and graphical Studio"
g++ -std=c++17 -O2 -pipe -fPIC -shared -pthread -DTRG_BUILD_SHARED TRG.cpp -o libtrg.so $(pkg-config --cflags --libs sdl2 SDL2_ttf)
g++ -std=c++17 -O2 -pipe -pthread trg-linux-launcher.cpp -L. -ltrg -Wl,-rpath,'$ORIGIN' -o trg-linux
chmod +x trg-linux

echo "[optional] Building legacy source interpreter"
g++ -std=c++17 -O2 -pipe -pthread -ffunction-sections -fdata-sections TRG-interpreter.cpp -Wl,--gc-sections -o trg-interpreter $(pkg-config --cflags --libs sdl2 SDL2_ttf)

echo "Build complete: dependency-free trgvm plus optional SDL Studio/runtime."
echo "Run ./trg-linux for Studio, ./trg-interpreter file.trg for legacy source, or ./trgvm run file.trgb for portable bytecode."

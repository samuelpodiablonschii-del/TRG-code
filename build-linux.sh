#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

for tool in g++ pkg-config; do
    command -v "$tool" >/dev/null 2>&1 || { echo "Missing required tool: $tool" >&2; exit 1; }
done
[[ -f TRG-Linux-Studio.inc ]] || { echo "Missing TRG-Linux-Studio.inc" >&2; exit 1; }
pkg-config --exists sdl2 SDL2_ttf || {
    echo "Missing SDL2 development packages." >&2
    echo "Debian/Ubuntu: sudo apt install build-essential pkg-config libsdl2-dev libsdl2-ttf-dev fonts-dejavu-core" >&2
    exit 1
}

echo "[1/3] Building libtrg.so"
g++ -std=c++17 -O2 -pipe -fPIC -shared -pthread -DTRG_BUILD_SHARED TRG.cpp -o libtrg.so $(pkg-config --cflags --libs sdl2 SDL2_ttf)

echo "[2/3] Building trg-linux"
g++ -std=c++17 -O2 -pipe -pthread trg-linux-launcher.cpp -L. -ltrg \
    -Wl,-rpath,'$ORIGIN' -o trg-linux
chmod +x trg-linux

echo "[3/3] Building standalone TRG interpreter (no bundled IDE editor assets)"
g++ -std=c++17 -O2 -pipe -pthread -ffunction-sections -fdata-sections TRG-interpreter.cpp -Wl,--gc-sections -o trg-interpreter $(pkg-config --cflags --libs sdl2 SDL2_ttf)

echo "[4/4] Building portable TRGVM bytecode runtime"
g++ -std=c++17 -O2 -pipe -Wall -Wextra -pedantic TRG-VM.cpp -o trgvm
chmod +x trgvm

echo "Build complete: libtrg.so, trg-linux, trg-interpreter, and trgvm"
echo "Run ./trg-linux for Studio, ./trg-interpreter program.trg for legacy source, or ./trgvm run program.trgb for bytecode."

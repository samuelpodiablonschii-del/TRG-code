#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

echo "========================================"
echo "       TRG - STEAMOS / STEAM DECK"
echo "========================================"

if [[ "$(uname -m)" != "x86_64" ]]; then
    echo "ERROR: This build currently targets the x86_64 Steam Deck." >&2
    exit 1
fi

if [[ ! -r /etc/os-release ]] || ! grep -qiE 'steamos|steam deck' /etc/os-release; then
    echo "WARNING: SteamOS was not detected. Continuing with the compatible x86_64 Linux build."
fi

for tool in g++ gcc; do
    command -v "$tool" >/dev/null 2>&1 || {
        echo "ERROR: Missing $tool." >&2
        echo "Install the C and C++ build tools first. SDL2 is only needed for the optional graphical build." >&2
        echo "See STEAMOS.md for the safe setup instructions." >&2
        exit 1
    }
done

echo "[1/6] Building dependency-free TRGVM console runtime..."
g++ -std=c++17 -O2 -pipe -Wall -Wextra -Wpedantic TRG-VM.cpp -o trgvm
chmod 755 trgvm
echo "[2/6] Running portable VM regression tests..."
bash ./tests/vm/run-tests.sh

if ! command -v pkg-config >/dev/null 2>&1 || ! pkg-config --exists sdl2 SDL2_ttf; then
    echo "SDL2 development packages were not found; skipping optional graphical builds."
    echo "Portable console runtime is ready: ./trgvm compile file.trg -o file.trgb"
    echo "Run bytecode with: ./trgvm run file.trgb"
    exit 0
fi

for file in TRG.cpp TRG-interpreter.cpp EditorSources.h trg-linux-launcher.cpp TRG-Linux-UI.inc TRG-Linux-Studio.inc; do
    [[ -f "$file" ]] || { echo "ERROR: Missing graphical source file: $file" >&2; exit 1; }
done

echo "[3/6] Building TRG shared runtime (ELF libtrg.so)..."
g++ -std=c++17 -O2 -pipe -fPIC -shared -pthread -DTRG_BUILD_SHARED \
    TRG.cpp -o libtrg.so $(pkg-config --cflags --libs sdl2 SDL2_ttf)

echo "[4/6] Building TRG Studio (native ELF executable)..."
g++ -std=c++17 -O2 -pipe -pthread trg-linux-launcher.cpp -L. -ltrg \
    -Wl,-rpath,'$ORIGIN' -o trg-linux
chmod 755 trg-linux

echo "[5/6] Building standalone TRG interpreter (legacy source runtime)..."
g++ -std=c++17 -O2 -pipe -pthread -ffunction-sections -fdata-sections TRG-interpreter.cpp -Wl,--gc-sections -o trg-interpreter $(pkg-config --cflags --libs sdl2 SDL2_ttf)

echo "[6/6] Verifying output formats..."
file libtrg.so trg-linux trg-interpreter trgvm
readelf -h trg-linux >/dev/null
readelf -h libtrg.so >/dev/null
readelf -h trg-interpreter >/dev/null

echo
echo "BUILD COMPLETE"
echo "  ./trg-linux              Launch TRG Studio"
echo "  ./trg-interpreter file.trg Run a legacy TRG source program"
echo "  ./trgvm compile file.trg  Compile bytecode"
echo "  ./trgvm run file.trgb    Run portable bytecode"
echo "  ./trg-linux edit file.trg Open a TRG source file"
echo
echo "Keep libtrg.so beside trg-linux. Run ./install-steamos.sh to add TRG"
echo "to the Steam Deck application menu and Desktop."

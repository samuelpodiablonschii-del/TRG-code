#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
command -v g++ >/dev/null 2>&1 || { echo "Missing required tool: g++" >&2; exit 1; }
echo "Building portable TRG bytecode compiler and VM..."
g++ -std=c++17 -O2 -pipe -Wall -Wextra -pedantic TRG-VM.cpp -o trgvm
chmod +x trgvm
echo "Built ./trgvm"
echo "Compile: ./trgvm compile program.trg"
echo "Run:     ./trgvm run program.trgb"

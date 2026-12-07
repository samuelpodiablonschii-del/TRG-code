#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
command -v g++ >/dev/null 2>&1 || { echo "Missing required tool: g++" >&2; exit 1; }
echo "Building dependency-free TRGVM console runtime..."
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic TRG-VM.cpp -o trgvm
chmod +x trgvm
echo "Running TRGVM regression tests..."
./tests/vm/run-tests.sh
echo "Portable TRGVM build and tests passed."
echo "Usage: ./trgvm compile program.trg -o program.trgb"
echo "       ./trgvm run program.trgb"

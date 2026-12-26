#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")/../.."
CXX="${CXX:-g++}"
OUT="${TMPDIR:-/tmp}/trg-pixel-buffer-tests"
"$CXX" -std=c++17 -O3 -Wall -Wextra -Wpedantic -I. tests/pixel_buffer/pixel_buffer_tests.cpp -o "$OUT"
"$OUT"
echo "TRG pixel-buffer SIMD and bounds tests passed."

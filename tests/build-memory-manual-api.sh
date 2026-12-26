#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CXX="${CXX:-g++}"
OUT="${TMPDIR:-/tmp}/trg-memory-manual-api-test"
"$CXX" -std=c++17 -Wall -Wextra -Wpedantic -I"$ROOT" "$ROOT/tests/memory-manual-api.cpp" -o "$OUT"
"$OUT"
echo "TRG Memory/Manual API smoke test passed."

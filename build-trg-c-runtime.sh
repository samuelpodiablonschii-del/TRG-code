#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
command -v cc >/dev/null 2>&1 || { echo "Missing required C compiler: cc" >&2; exit 1; }
mkdir -p build/trg-c-runtime
cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Itrg-c/runtime/include \
  trg-c/runtime/src/trg_memory.c trg-c/runtime/src/trg_string.c \
  trg-c/runtime/src/trg_value.c trg-c/runtime/src/trg_diagnostic.c \
  trg-c/runtime/src/trg_platform.c trg-c/runtime/tests/runtime_smoke.c \
  -o build/trg-c-runtime/runtime-smoke
./build/trg-c-runtime/runtime-smoke

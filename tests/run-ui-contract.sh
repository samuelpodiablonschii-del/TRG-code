#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")/.."
CXX="${CXX:-g++}"
if ! command -v "$CXX" >/dev/null 2>&1; then
    echo "ERROR: C++ compiler '$CXX' was not found on PATH." >&2
    exit 1
fi
mkdir -p build
"$CXX" -std=c++17 -Wall -Wextra -Werror -pedantic tests/ui_contract.cpp -o build/trg-ui-contract-tests
./build/trg-ui-contract-tests
echo "TRG UI contract tests passed."

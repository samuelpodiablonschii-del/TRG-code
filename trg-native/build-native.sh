#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")"
CXX="${CXX:-g++}"
"$CXX" -std=c++17 -O2 -Wall -Wextra -pedantic trg_native.cpp -o trg-native
printf 'Built %s/trg-native\n' "$PWD"
printf 'Usage: ./trg-native tests/basic.trg output.elf\n'

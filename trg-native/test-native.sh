#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
CXX="${CXX:-g++}"
"$CXX" -std=c++17 -O2 -Wall -Wextra -Werror -pedantic trg_native.cpp -o "$TMP/trg-native"
"$TMP/trg-native" tests/basic.trg "$TMP/basic.elf"
chmod +x "$TMP/basic.elf"
"$TMP/basic.elf" > "$TMP/actual.txt"
diff -u tests/basic.expected "$TMP/actual.txt"
printf 'TRG native ELF compiler tests passed.\n'

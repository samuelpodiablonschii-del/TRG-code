#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
CXX="${CXX:-g++}"
"$CXX" -std=c++17 -O2 -Wall -Wextra -Werror -pedantic trg_native.cpp -o "$TMP/trg-native"
"$TMP/trg-native" --target arm64-android tests/basic.trg "$TMP/basic-arm64"
MAGIC="$(od -An -tx1 -N7 "$TMP/basic-arm64" | tr -d ' \n')"
MACHINE="$(od -An -tx1 -j18 -N2 "$TMP/basic-arm64" | tr -d ' \n')"
TYPE="$(od -An -tx1 -j16 -N2 "$TMP/basic-arm64" | tr -d ' \n')"
[ "$MAGIC" = "7f454c46020101" ]
[ "$TYPE" = "0200" ]
[ "$MACHINE" = "b700" ]
printf 'TRG Android ARM64 ELF header test passed.\n'

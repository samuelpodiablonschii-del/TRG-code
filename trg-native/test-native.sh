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
# Optimisation regression: an unused declaration with an invalid expression is
# eliminated at -O2, while -O0 keeps it and correctly reports division by zero.
cat > "$TMP/optimise.trg" <<'TRG'
num dead = 1 / 0
num live = 6 * 7
say live
TRG
"$TMP/trg-native" -O2 "$TMP/optimise.trg" "$TMP/optimise.elf"
chmod +x "$TMP/optimise.elf"
[ "$("$TMP/optimise.elf")" = "42" ]
if "$TMP/trg-native" -O0 "$TMP/optimise.trg" "$TMP/no-opt.elf" >/dev/null 2>&1; then
  echo "Expected -O0 to retain the unused invalid declaration." >&2
  exit 1
fi
printf 'TRG native optimisation tests passed.\\n'

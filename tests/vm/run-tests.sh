#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.."
BIN="./trgvm"
if [[ ! -x "$BIN" ]]; then
  echo "Build the VM first with ./build-trgvm.sh" >&2
  exit 1
fi
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
"$BIN" compile tests/vm/core.trg -o "$TMP/core.trgb"
"$BIN" run "$TMP/core.trgb" > "$TMP/actual.txt"
diff -u tests/vm/core.expected "$TMP/actual.txt"
echo "TRGVM core test passed."

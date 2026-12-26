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
# Run memory regressions first so memory failures are isolated from core fixtures.
"$BIN" compile tests/vm/memory.trg -o "$TMP/memory.trgb"
"$BIN" run "$TMP/memory.trgb" > "$TMP/memory.actual.txt"
diff -u tests/vm/memory.expected "$TMP/memory.actual.txt"
"$BIN" compile tests/vm/memory-variants.trg -o "$TMP/memory-variants.trgb"
"$BIN" run "$TMP/memory-variants.trgb" > "$TMP/memory-variants.actual.txt"
diff -u tests/vm/memory-variants.expected "$TMP/memory-variants.actual.txt"
# Covers exact u64/i64 extrema, rejected overflow, ordinary integer literals, and one-past-end bounds.
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/memory_library_smoke.cpp -o "$TMP/memory-library-smoke"
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/memory_variant_smoke.cpp -o "$TMP/memory-variant-smoke"
"$TMP/memory-variant-smoke"
"$TMP/memory-library-smoke"
"$BIN" compile tests/vm/core.trg -o "$TMP/core.trgb"
"$BIN" run "$TMP/core.trgb" > "$TMP/actual.txt"
diff -u tests/vm/core.expected "$TMP/actual.txt"
"$BIN" compile tests/vm/unknown-identifiers.trg -o "$TMP/unknown-identifiers.trgb" > "$TMP/unknown-identifiers.compile.out" 2> "$TMP/unknown-identifiers.compile.err"
grep -q 'unknown identifier "wsup"' "$TMP/unknown-identifiers.compile.err"
grep -q 'has no value; quote literal text' "$TMP/unknown-identifiers.compile.err"
grep -q 'did you mean "name"' "$TMP/unknown-identifiers.compile.err"
"$BIN" run "$TMP/unknown-identifiers.trgb" > "$TMP/unknown-identifiers.actual.txt"
diff -u tests/vm/unknown-identifiers.expected "$TMP/unknown-identifiers.actual.txt"
"$BIN" compile tests/vm/stack-trace.trg -o "$TMP/stack-trace.trgb"
if "$BIN" run "$TMP/stack-trace.trgb" > "$TMP/stack-trace.out" 2> "$TMP/stack-trace.err"; then
  echo "ERROR: expected stack-trace fixture to fail" >&2
  exit 1
fi
grep -q "at inner_task" "$TMP/stack-trace.err"
grep -q "at outer_task" "$TMP/stack-trace.err"
"$BIN" compile tests/vm/recursion-guard.trg -o "$TMP/recursion-guard.trgb"
if "$BIN" run "$TMP/recursion-guard.trgb" > "$TMP/recursion-guard.out" 2> "$TMP/recursion-guard.err"; then
  echo "ERROR: expected recursion guard fixture to fail" >&2
  exit 1
fi
grep -q "maximum function call depth exceeded" "$TMP/recursion-guard.err"
rm -f tests/vm/high-scores-output.csv
"$BIN" compile tests/vm/dataframe.trg -o "$TMP/dataframe.trgb"
"$BIN" run "$TMP/dataframe.trgb" > "$TMP/dataframe.actual.txt"
diff -u tests/vm/dataframe.expected "$TMP/dataframe.actual.txt"
diff -u tests/vm/dataframe-saved.expected.csv tests/vm/high-scores-output.csv
rm -f tests/vm/high-scores-output.csv tests/vm/multiline-output.csv
"$BIN" compile tests/vm/multiline-csv.trg -o "$TMP/multiline-csv.trgb"
"$BIN" run "$TMP/multiline-csv.trgb" > "$TMP/multiline-csv.actual.txt"
grep -q "CSV_MULTILINE_PASSED" "$TMP/multiline-csv.actual.txt"
grep -q "second line" "$TMP/multiline-csv.actual.txt"
grep -q 'a "quoted" value' "$TMP/multiline-csv.actual.txt"
grep -q "comma, inside" "$TMP/multiline-csv.actual.txt"
diff -u tests/vm/multiline.csv tests/vm/multiline-output.csv
rm -f tests/vm/multiline-output.csv
"$BIN" compile tests/vm/modules.trg -o "$TMP/modules.trgb"
"$BIN" run "$TMP/modules.trgb" > "$TMP/modules.actual.txt"
diff -u tests/vm/modules.expected "$TMP/modules.actual.txt"
"$BIN" compile tests/vm/math-plain-english.trg -o "$TMP/math-plain-english.trgb"
"$BIN" run "$TMP/math-plain-english.trgb" > "$TMP/math-plain-english.actual.txt"
diff -u tests/vm/math-plain-english.expected "$TMP/math-plain-english.actual.txt"
"$BIN" compile tests/vm/error-count.trg -o "$TMP/error-count.trgb"
"$BIN" run "$TMP/error-count.trgb" > "$TMP/error-count.actual.txt" 2> "$TMP/error-count.err"
diff -u tests/vm/error-count.expected "$TMP/error-count.actual.txt"
grep -q "unknown command: missing_command" "$TMP/error-count.err"
"$BIN" compile tests/vm/exceptions.trg -o "$TMP/exceptions.trgb"
"$BIN" run "$TMP/exceptions.trgb" > "$TMP/exceptions.actual.txt"
diff -u tests/vm/exceptions.expected "$TMP/exceptions.actual.txt"
"$BIN" compile tests/vm/dictionaries-sets.trg -o "$TMP/dictionaries-sets.trgb"
"$BIN" run "$TMP/dictionaries-sets.trgb" > "$TMP/dictionaries-sets.actual.txt"
diff -u tests/vm/dictionaries-sets.expected "$TMP/dictionaries-sets.actual.txt"
"$BIN" compile tests/vm/strings.trg -o "$TMP/strings.trgb"
"$BIN" run "$TMP/strings.trgb" > "$TMP/strings.actual.txt"
diff -u tests/vm/strings.expected "$TMP/strings.actual.txt"
"$BIN" compile tests/vm/lists.trg -o "$TMP/lists.trgb"
"$BIN" run "$TMP/lists.trgb" > "$TMP/lists.actual.txt"
diff -u tests/vm/lists.expected "$TMP/lists.actual.txt"
"$BIN" compile tests/vm/function-calls.trg -o "$TMP/functions.trgb"
"$BIN" run "$TMP/functions.trgb" > "$TMP/functions.actual.txt"
diff -u tests/vm/function-calls.expected "$TMP/functions.actual.txt"
"$BIN" compile tests/vm/flow-input.trg -o "$TMP/flow-input.trgb"
printf 'Ada\n' | "$BIN" run "$TMP/flow-input.trgb" > "$TMP/flow-input.actual.txt"
diff -u tests/vm/flow-input.expected "$TMP/flow-input.actual.txt"
gcc -std=c11 -Wall -Wextra -Wpedantic -c tests/vm/c-api-header.c -o "$TMP/c-api-header.o"
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/vm/embed-api.cpp -o "$TMP/embed-api"
"$TMP/embed-api" tests/vm/core.trg "$TMP/api.trgb" > "$TMP/api.txt"
diff -u tests/vm/core.expected "$TMP/api.txt"
"$TMP/embed-api" tests/vm/core.trg "$TMP/output-callback.trgb" --output > "$TMP/output-callback.txt"
diff -u tests/vm/core.expected "$TMP/output-callback.txt"
"$TMP/embed-api" tests/vm/flow-input.trg "$TMP/flow-api.trgb" --input > "$TMP/flow-api.actual.txt"
diff -u tests/vm/flow-input.expected "$TMP/flow-api.actual.txt"
"$BIN" compile tests/vm/nonfinite-number.trg -o "$TMP/nonfinite.trgb"
if "$BIN" run "$TMP/nonfinite.trgb" > "$TMP/nonfinite.log" 2>&1; then
  echo "ERROR: a non-finite numeric value was accepted" >&2
  exit 1
fi
grep -q "numeric value must be finite" "$TMP/nonfinite.log"
if "$BIN" compile tests/vm/unsupported.trg -o "$TMP/unsupported.trgb" > "$TMP/unsupported.log" 2>&1; then
  echo "ERROR: an unsupported command was accepted by the bytecode compiler" >&2
  exit 1
fi
grep -q "not supported by TRGVM yet" "$TMP/unsupported.log"
if "$BIN" compile tests/vm/undeclared-set.trg -o "$TMP/undeclared-set.trgb" > "$TMP/undeclared-set.log" 2>&1; then
  echo "ERROR: assignment to an undeclared variable was accepted" >&2
  exit 1
fi
grep -q "must be declared before assignment" "$TMP/undeclared-set.log"
echo "TRGVM core, memory, lists, dictionaries/sets, exceptions, error_count, dataframes, modules, math, plain-English commands, stack traces, recursion guard, strings, functions, recursion, flow-control, input, C API header, host I/O callbacks, and unsupported-feature tests passed."

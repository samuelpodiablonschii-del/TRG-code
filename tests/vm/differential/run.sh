#!/usr/bin/env bash
set -uo pipefail
ROOT="$(cd -- "$(dirname -- "\${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
VM_BIN="\${TRGVM_BIN:-$ROOT/trgvm}"
INTERPRETER="\${TRG_INTERPRETER:-}"
MANIFEST="\${TRG_VM_DIFFERENTIAL_MANIFEST:-$ROOT/tests/vm/differential/cases.txt}"
TODO="\${TRG_VM_TODO_FILE:-$ROOT/vm-todo.txt}"
if [[ ! -x "$VM_BIN" ]]; then echo "TRGVM binary missing: $VM_BIN (build with bash build-portable-vm.sh)" >&2; exit 2; fi
if [[ -z "$INTERPRETER" || ! -x "$INTERPRETER" ]]; then
  echo "Set TRG_INTERPRETER to an executable main-interpreter adapter." >&2
  echo "Adapter receives SOURCE.trg, reads stdin, writes output to stdout, diagnostics to stderr, returns program exit code." >&2
  exit 2
fi
if [[ ! -f "$MANIFEST" ]]; then echo "Manifest missing: $MANIFEST" >&2; exit 2; fi
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
: > "$TMP/findings"
total=0; passed=0; failed=0; unsupported=0
record() { printf '%s\t%s\t%s\n' "$1" "$2" "$3" >> "$TMP/findings"; }
while IFS= read -r entry || [[ -n "$entry" ]]; do
  [[ -z "$entry" || "$entry" == \#* ]] && continue
  source="$ROOT/$entry"; ((total+=1))
  if [[ ! -f "$source" ]]; then echo "MISSING $entry"; record MISSING_FIXTURE "$entry" "Manifest entry does not exist"; ((failed+=1)); continue; fi
  name="$(basename "$entry" .trg)"; dir="$TMP/$name"; mkdir -p "$dir"
  if ! "$VM_BIN" compile "$source" -o "$dir/program.trgb" >"$dir/compile.out" 2>"$dir/compile.err"; then
    if grep -Eqi 'not supported by TRGVM|unsupported|not implemented' "$dir/compile.err"; then
      echo "UNSUPPORTED $entry"; record UNSUPPORTED "$entry" "$(tr '\n' ' ' < "$dir/compile.err" | cut -c1-300)"; ((unsupported+=1))
    else
      echo "VM_COMPILE_ERROR $entry"; record VM_COMPILE_ERROR "$entry" "$(tr '\n' ' ' < "$dir/compile.err" | cut -c1-300)"; ((failed+=1))
    fi
    continue
  fi
  "$INTERPRETER" "$source" >"$dir/interpreter.out" 2>"$dir/interpreter.err"; interpreter_status=$?
  "$VM_BIN" run "$dir/program.trgb" >"$dir/vm.out" 2>"$dir/vm.err"; vm_status=$?
  if [[ "$interpreter_status" -eq "$vm_status" ]] && cmp -s "$dir/interpreter.out" "$dir/vm.out"; then
    echo "PASS $entry"; ((passed+=1))
  else
    echo "MISMATCH $entry (interpreter=$interpreter_status VM=$vm_status)"
    diff -u "$dir/interpreter.out" "$dir/vm.out" > "$dir/output.diff" || true
    record MISMATCH "$entry" "exit interpreter=$interpreter_status VM=$vm_status; output differs"; ((failed+=1))
  fi
done < "$MANIFEST"
{
  echo "# TRG VM differential compatibility TODO"; echo
  echo "Generated: $(date -u '+%Y-%m-%d %H:%M:%S UTC')"; echo
  echo "## Summary"; echo "- Cases: $total"; echo "- Matching: $passed"; echo "- Mismatches/errors: $failed"; echo "- Unsupported by VM: $unsupported"; echo
  echo "## Outstanding items"
  if [[ ! -s "$TMP/findings" ]]; then echo "- None detected by this run."
  else while IFS=$'\t' read -r kind case_name detail; do printf -- '- [%s] %s — %s\n' "$kind" "$case_name" "$detail"; done < "$TMP/findings"; fi
  echo; echo "## Priority"; echo "1. Fix core-language mismatches and unsupported core constructs."; echo "2. Keep every fixed mismatch as a permanent regression fixture."; echo "3. Expand to standard libraries after core compatibility is clean."
} > "$TODO"
echo; echo "Differential results: $passed/$total matched; $failed mismatches/errors; $unsupported unsupported."
echo "TODO report: $TODO"
[[ "$failed" -eq 0 && "$unsupported" -eq 0 ]]

#!/usr/bin/env bash
set -eo pipefail
cd -- "$(dirname -- "$0")"
command -v cc >/dev/null 2>&1 || { echo "Missing required C compiler: cc" >&2; exit 1; }
mkdir -p build/trg-c-runtime

flags=(-std=c11 -O2 -Wall -Wextra -Wpedantic)
if [[ "${TRG_SANITIZE:-0}" == "1" ]]; then
    flags+=(-g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer)
fi

runtime_sources=(
  trg-c/runtime/src/trg_memory.c
  trg-c/runtime/src/trg_string.c
  trg-c/runtime/src/trg_value.c
  trg-c/runtime/src/trg_diagnostic.c
  trg-c/runtime/src/trg_platform.c
  trg-c/runtime/src/trg_lexer.c
  trg-c/runtime/src/trg_parser.c
  trg-c/runtime/src/trg_safety.c
  trg-c/runtime/src/trg_vm.c
  trg-c/runtime/src/trg_regex.c
  trg-c/runtime/src/trg_database.c
  trg-c/runtime/src/trg_network.c
)

cc "${flags[@]}" -Itrg-c/runtime/include "${runtime_sources[@]}" \
  trg-c/runtime/tests/runtime_smoke.c -lm -o build/trg-c-runtime/runtime-smoke
./build/trg-c-runtime/runtime-smoke

cc "${flags[@]}" -Itrg-c/runtime/include "${runtime_sources[@]}" \
  trg-c/runtime/tests/lexer_smoke.c -lm -o build/trg-c-runtime/lexer-smoke
./build/trg-c-runtime/lexer-smoke

cc "${flags[@]}" -Itrg-c/runtime/include "${runtime_sources[@]}" \
  trg-c/runtime/tests/parser_smoke.c -lm -o build/trg-c-runtime/parser-smoke
./build/trg-c-runtime/parser-smoke

cc "${flags[@]}" -Itrg-c/runtime/include "${runtime_sources[@]}" \
  trg-c/runtime/tests/safety_smoke.c -lm -o build/trg-c-runtime/safety-smoke
./build/trg-c-runtime/safety-smoke

cc "${flags[@]}" -Itrg-c/runtime/include "${runtime_sources[@]}" \
  trg-c/runtime/tests/vm_smoke.c -lm -o build/trg-c-runtime/vm-smoke
./build/trg-c-runtime/vm-smoke

cc "${flags[@]}" -Itrg-c/runtime/include "${runtime_sources[@]}" \
  trg-c/runtime/src/trg_cli.c -lm -o build/trg-c-runtime/trg-c
./build/trg-c-runtime/trg-c --version
cli_output="$(./build/trg-c-runtime/trg-c run trg-c/runtime/tests/cli/smoke.trg)"
if [[ "$cli_output" != "23" ]]; then
    echo "CLI source smoke test failed: expected '23', received '$cli_output'" >&2
    exit 1
fi
./build/trg-c-runtime/trg-c compile trg-c/runtime/tests/cli/smoke.trg -o build/trg-c-runtime/cli-smoke.trgc
bytecode_output="$(./build/trg-c-runtime/trg-c run build/trg-c-runtime/cli-smoke.trgc)"
if [[ "$bytecode_output" != "23" ]]; then
    echo "CLI bytecode smoke test failed: expected '23', received '$bytecode_output'" >&2
    exit 1
fi
rm -f build/trg-c-runtime/cli-smoke.trgc

./build/trg-c-runtime/trg-c build trg-c/runtime/tests/cli/smoke.trg -o build/trg-c-runtime/standalone
standalone_output="$(./build/trg-c-runtime/standalone)"
if [[ "$standalone_output" != "23" ]]; then
    echo "Standalone executable smoke test failed: expected '23', received '$standalone_output'" >&2
    exit 1
fi
rm -f build/trg-c-runtime/standalone

echo "TRG C runtime, frontend, bytecode VM and CLI tests passed."

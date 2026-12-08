# TRG-C migration

This directory contains the new C implementation built alongside the existing runtime during migration.

## Phase 2: runtime foundation

The C11 foundation currently provides:

- Pluggable allocation callbacks and checked size arithmetic.
- A resettable, alignment-aware arena allocator with overflow checks.
- Owned, length-aware byte strings with allocator-aware growth.
- Safe string self-appends, including when appending forces buffer growth.
- Tagged TRG values for nil, booleans, numbers, word strings, and RGBA colors.
- Structured diagnostics with source, line, column, error category, and message.
- Portable binary file read/write helpers.
- A CMake static-library target and standalone smoke-test builds.

The public API is `runtime/include/trg_runtime.h`. It is C11 and can also be included from C++.

## Build and test

Windows (MinGW-w64):

```bat
build-trg-c-runtime.bat
```

Linux / SteamOS:

```sh
bash build-trg-c-runtime.sh
```

On GCC or Clang, run the Linux script with AddressSanitizer and UndefinedBehaviorSanitizer enabled:

```sh
TRG_SANITIZE=1 bash build-trg-c-runtime.sh
```

CMake:

```sh
cmake -S trg-c/runtime -B build/trg-c-runtime-cmake
cmake --build build/trg-c-runtime-cmake
ctest --test-dir build/trg-c-runtime-cmake --output-on-failure
```

Enable CMake sanitizers with `-DTRG_ENABLE_SANITIZERS=ON` on supported GCC/Clang toolchains.

## Test coverage

The smoke test checks size-overflow helpers, arena alignment and invalid alignment rejection, allocation-failure handling, string growth and self-aliasing, custom allocators without realloc callbacks, deep-copy ownership of string values, diagnostic fields, and binary file round-tripping including embedded zero bytes.

The repository changes have been committed, but the build and smoke test have not yet been executed in this environment. Do not treat source-level test additions as a passing test result.

## Phase 3: lexer and statement parser (implemented; validation pending)

The frontend consists of:

- `runtime/include/trg_frontend.h` and `runtime/src/trg_lexer.c`: UTF-8 byte-span tokens, source line/column tracking, comments, quoted strings, numbers, identifiers, punctuation, and operators.
- `runtime/include/trg_parser.h` and `runtime/src/trg_parser.c`: arena-owned expression and statement ASTs with operator precedence, unary/grouped expressions, member access, function-call expressions, and comma-separated list initializer expressions.
- Structural parsing for declarations, assignments, conditionals, else-if/else chains, loops/for-each, functions/lambdas, returns, imports/add statements, try/catch, and generic command/library/UI statements.
- Parenthesized blocks can open on the statement line or on the following line. The AST retains source token ranges so later compiler phases can interpret command-specific arguments without losing original syntax.
- Both fail-fast parsing and an error-recovery API that collects multiple diagnostics and skips malformed balanced blocks.

Unknown command names are retained as generic statements rather than rejected. This is intentional: library commands are extensible, and semantic command validation belongs to the compiler/runtime phases. The C++ interpreter remains untouched as the compatibility reference.

The lexer and parser smoke-test executables are wired into both local build scripts and CMake/CTest. Their execution is still pending; no passing build/test result is claimed.

Phase 4 (bytecode compilation) has not started.

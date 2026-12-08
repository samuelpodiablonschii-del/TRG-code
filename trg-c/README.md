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

## Phase 3: lexer and expression parser (in progress)\n\nThe frontend now includes `runtime/include/trg_frontend.h` and `runtime/src/trg_lexer.c` for source tokenization, plus `runtime/include/trg_parser.h` and `runtime/src/trg_parser.c` for arena-owned expression ASTs and precedence-aware expression parsing. The lexer preserves source spans and line/column positions. The parser supports numeric/string/identifier atoms, unary operators, grouped expressions, arithmetic, comparisons, and logical operators.\n\nThe statement and block grammar is not complete yet: declarations, assignments, commands (`say`, `ask`), control flow, functions, and imports still need AST and parser support. Build scripts now include lexer and parser smoke-test executables, but those tests have not been executed in this environment.\n\nThe bytecode compiler, VM, and standard libraries are still future phases. The existing C++ implementation remains unchanged and is not silently replaced.

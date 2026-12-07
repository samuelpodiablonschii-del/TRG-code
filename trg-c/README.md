# TRG-C migration

This directory contains the new C implementation built alongside the existing runtime during migration.

## Phase 2: runtime foundation

The initial C11 foundation provides:

- Pluggable allocation callbacks and checked size arithmetic.
- A resettable, alignment-aware arena allocator.
- Owned UTF-8 byte strings with explicit lengths and capacities.
- Tagged TRG values for nil, booleans, numbers, word strings, and RGBA colors.
- Structured diagnostics with source, line, column, error category, and message.
- Portable binary file read/write helpers and a platform path-separator query.
- A CMake static-library target and standalone smoke-test builds.

The public API is runtime/include/trg_runtime.h. It is C11 and can also be included from C++.

## Build and test

Windows (MinGW-w64): run build-trg-c-runtime.bat.

Linux / SteamOS: run bash build-trg-c-runtime.sh.

CMake:
cmake -S trg-c/runtime -B build/trg-c-runtime-cmake
cmake --build build/trg-c-runtime-cmake
ctest --test-dir build/trg-c-runtime-cmake --output-on-failure

This is the foundation only. It does not yet contain the lexer, parser, bytecode compiler, VM, or standard libraries; those belong to later migration phases. The existing C++ implementation remains unchanged and is not silently replaced by this initial library.

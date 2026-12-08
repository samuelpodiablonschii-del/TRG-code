# TRG-C migration status

## Goal

Move the TRG language implementation to portable C without changing the language's established syntax or silently dropping features. The existing C++ interpreter remains available as the compatibility reference while the C implementation is built and validated. Production cutover happens only after feature parity and regression testing.

## Phase tracking

| Phase | Scope | Status |
|---|---|---|
| 1 | Repository audit and migration specification | Planned / ongoing |
| 2 | C runtime foundation | Implemented; validation pending |
| 3 | Lexer and parser | Implemented; validation pending |
| 4 | Bytecode compiler and TRGVM | Not started |
| 5 | Complete language implementation | Not started |
| 6 | Standard libraries | Not started |
| 7 | UI and platform backends | Not started |
| 8 | Toolchain and compilation | Not started |
| 9 | Compatibility and regression testing | Not started |
| 10 | Final migration and C++ production removal | Not started |

The existing C++ TRGVM is not the C implementation. Its C-compatible embedding header does not mean its implementation has been migrated.

## Phase 3 implementation (implemented; validation pending)

The first C frontend layer is under trg-c/runtime:

- include/trg_frontend.h: token kinds and source-span token API.
- src/trg_lexer.c: source lexer for identifiers, numeric literals, quoted strings, comments, newlines, punctuation, and operators.
- include/trg_parser.h and src/trg_parser.c: arena-owned expression AST and Pratt parser with arithmetic, comparison, logical, unary, and grouped expressions.
- tests/lexer_smoke.c and tests/parser_smoke.c: source-level regression cases for tokenization, errors, capacity limits, and operator precedence.

Current limitation: this is the lexer and expression-parser foundation, not the complete statement/block parser. TRG declarations, commands, function definitions, imports, and parenthesized code blocks still need statement grammar and AST nodes before Phase 3 can be marked complete.

## Phase 2 implementation

The new C11 runtime is under trg-c/runtime:

- include/trg_runtime.h: public C ABI and shared runtime types.
- src/trg_memory.c: allocator callbacks, checked size arithmetic, aligned resettable arena.
- src/trg_string.c: owned length-aware strings with allocator-aware growth.
- src/trg_value.c: tagged values for nil, boolean, number, word, and RGBA color.
- src/trg_diagnostic.c: structured errors with source locations.
- src/trg_platform.c: portable binary file I/O and path separator helper.
- tests/runtime_smoke.c: foundation-level assertions.
- CMakeLists.txt: standalone C11 static library and CTest target.
- build-trg-c-runtime.sh and build-trg-c-runtime.bat: direct local build/test entry points.

## Build commands

Linux / SteamOS: bash build-trg-c-runtime.sh

Windows with MinGW-w64: build-trg-c-runtime.bat

CMake:
cmake -S trg-c/runtime -B build/trg-c-runtime-cmake
cmake --build build/trg-c-runtime-cmake
ctest --test-dir build/trg-c-runtime-cmake --output-on-failure

## Phase 3 exit criteria (implementation complete; validation pending)

- [x] C lexer with source offsets and line/column tracking.
- [x] Quoted string, numeric, identifier, comment, newline, punctuation, and operator tokenization.
- [x] Expression AST allocated from the runtime arena.
- [x] Pratt parser with operator precedence and right-associative exponentiation.
- [x] Word logical operators (`and`, `or`, `not`) recognized by the expression parser.
- [ ] Complete statement and block parser for established TRG syntax.
- [ ] Parse declarations, assignments, `say`, `ask`, conditionals, loops, functions, and imports.
- [ ] Parser diagnostics and recovery across multiple statements.
- [ ] Run frontend tests against the existing TRG regression corpus.

## Phase 2 exit criteria

- [x] Public C11 header and CMake target.
- [x] Pluggable allocation interface and checked size arithmetic.
- [x] Arena allocator with explicit alignment and overflow checks.
- [x] Owned strings with explicit byte lengths, allocator-aware growth, and safe self-appends.
- [x] Tagged base values and explicit copy/destruction operations.
- [x] Structured diagnostics and source locations.
- [x] Portable binary file helpers.
- [x] Standalone C smoke-test source and Windows/Linux build scripts.
- [x] Smoke-test cases for alignment, self-aliasing, custom allocators, deep-copy ownership, and binary file I/O.
- [x] Optional GCC/Clang AddressSanitizer and UndefinedBehaviorSanitizer build mode.
- [ ] Execute the C build and smoke tests on Windows and Linux; record actual compiler versions and results.
- [ ] Integrate the runtime foundation into the next C frontend/runtime layers.

A checked box records implementation in the repository, not a claim that the code has been compiled or tested. No build/test success is claimed until the scripts are actually run.

## Engineering constraints

- Keep TRG language spelling and semantics (word, num, var, say, ask, and add) intact.
- Use explicit ownership rules. Strings and string values own their buffers; arena allocations live until reset/destroy.
- Keep the runtime independent of SDL, Qt, Python, Java, and platform UI frameworks.
- Keep OS-specific services behind platform interfaces.
- Never remove the existing interpreter until C feature parity is demonstrated by automated differential tests.
- Work directly on main; do not create migration branches.

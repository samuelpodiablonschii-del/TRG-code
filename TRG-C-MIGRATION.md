# TRG-C migration status

## Goal
Move the TRG language implementation to portable C without changing the language's established syntax or silently dropping features. The existing C++ interpreter remains available as the compatibility reference while the C implementation is built and validated. Production cutover happens only after feature parity and regression testing.

## Phase tracking

| Phase | Scope | Status |
|---|---|---|
| 1 | Repository audit and migration specification | Initial audit completed; feature inventory ongoing |
| 2 | C runtime foundation | Implemented; validation pending |
| 3 | Lexer and parser | Implemented; validation pending |
| 4 | Bytecode compiler and TRGVM | Expanded executable core implemented; validation pending |
| 5 | Complete language implementation | In progress: core functions, expressions, collections, loops, strings and exceptions implemented; full parity remains |
| 6 | Standard libraries | Expanded: math, text, collections, CSV/dataframe, persistent database, regex, network request-state/polling, pixel buffers, AI, binary/bitwise/checksum and RLE compression; valid HTTP transport and remaining platform libraries still require host integrations |
| 7 | UI and platform backends | Partial: bounded memory pixel buffers, variable-driven drawing, and an Android pixel/touch game host; full widget/scene rendering and platform backends remain |
| 8 | Toolchain and compilation | Partial: C CLI source runner and versioned `.trgc` bytecode compile/run; standalone native launcher packaging embeds validated source in the C runtime executable; ahead-of-time native code generation remains |
| 9 | Compatibility and regression testing | Regression tests authored for runtime, frontend, VM, callbacks, CSV dataframes, structs, executable code variables, pixel buffers, regex, database persistence, async HTTP invalid-URL handling, import aliases with exported-global dictionaries and function-bearing modules, wait timing and `.trgc` v4 round-trip; local execution and C++ differential testing pending |
| 10 | Final migration and C++ production removal | Not started |
| 11 | Rust-inspired strict safety profile (typed semantic IR, ownership, borrow/lifetime checking, thread-safety and audited library effects) | Initial opt-in primitive type-analysis pass integrated into C VM; simple mixed-operand checks added for arithmetic, comparisons and boolean expressions, with negative smoke tests authored; ownership/borrowing/lifetimes/concurrency still not implemented |

The existing C++ TRGVM is not the C implementation. Its C-compatible embedding header does not mean its implementation has been migrated.

## Phase 4 initial implementation

The first C bytecode compiler and interpreter are under `trg-c/runtime`:

- `include/trg_vm.h` exposes an opaque program API, compile/run functions, and host-provided output/input callbacks.
- `src/trg_vm.c` compiles source into architecture-neutral instructions and executes them on a C11 stack VM.
- The currently implemented subset includes `num`, `word`, `bool`/`boolean`, `toggle`, `color`, and `list` declarations; typed defaults (`num` = zero, `word` = empty, `bool`/`toggle` = false, `color` = `#FFFFFFFF`, `list` = empty); unquoted multi-word `word` initializers; assignment; declaration-before-use and duplicate-declaration checks; runtime type enforcement for typed variables; numeric, string, boolean, color-string, reference-counted nested list, dictionary and set values; unary operations; arithmetic, `sqrt`, comparison and short-circuit logical expressions; `say` (quoted values, unquoted text, slash-separated values); callback-backed `ask`; bounded millisecond/second `wait`; `set`; `increase`; `decrease`; `stop`/`exit`; `if`/`else if`/`else`; `loop`; `while`; counted `repeat`; `for each`; `break`; `continue`; named `define`/`lambda` functions with positional typed parameters, return values, recursive calls, local frames and `->` result assignment; list literals, append, indexed get, insert, pop, length, reverse, sort, unique, for-each, `map` and `filter`; stack/queue operations; string trim/contains/index_of/substring/replace/split/join/starts_with/ends_with/count_text; dictionary create/set/get/remove/has/count; set create/add/has/count; assertion/throw/type_of/format_number/debug; struct declarations with typed default fields, instance construction and dotted member reads/writes; `use manual`, `register` and `register_add` compatibility commands; memory-backed `add (ui)` pixel buffers with read/write, coordinate addressing, fill, line, clear and visibility state; `add (regex)` matching/search/replacement with bounded pattern matching; persistent `add (database)` tables with open/save, create/count, row CRUD, and comparison queries; asynchronous HTTP request state/polling with host-delegated transport; function aliases; string interpolation and `format`; `exists`; script-level `test begin/assert/equal/summary`; math functions (trigonometry, square root, rounding, absolute value, min/max/clamp and distance); file read/write/append/exists/delete/copy/move/size/list/is_directory/mkdir/rmdir with the program directory as project root, traversal rejection and resolved symlink/reparse escape protection; CSV-backed dataframe values with load, row/column counts, mean/median/population standard deviation, sum/min/max, grouped sum/mean/min/max/count, filter, stable sort, unique/group, inner join, pivot tables, head display, column drop/rename, display and save; grouping/unique/pivot operations enforce 10000-row work limits; built-in core math/string/data/collections/files imports, CPU neural-network training and model persistence (`add (ai)`, dense networks, teach/train/predict/classify/evaluate/save/load), text-safe RLE compression (`add (compression)`, encode/decode with a 16 MiB decode cap), built-in binary conversions/hex/Base64/32-bit bitwise/checksum tools (`add (binary)`), sandboxed `.trg` source-module imports with shared globals and exported-global alias dictionaries (exported function calls remain unsupported), and other `add (...)` module imports dispatched through the embedding host's module-loader callback, with remaining generic library/UI commands dispatched through its extension-command callback. The VM defaults to a 10-million-instruction execution budget and rejects non-finite numeric results. Embedding hosts may set a custom budget or use UINT64_MAX for a host-managed long-running game loop.
- Multiple `say` operands are emitted separately with a space between them. Parenthesized arithmetic remains available inside `say`.
- Unsupported statements fail compilation with a source diagnostic rather than being silently accepted.
- `tests/vm_smoke.c` covers declarations and typed defaults, color literals, arithmetic, conditionals, short-circuit evaluation, undeclared/duplicate declarations, type mismatch, non-finite results, `sqrt`, variable updates, `stop`, unquoted output, callback input, `while`, counted `repeat`, `for each`, list construction/mutation/indexing/pop/length/reverse/sort/unique/insert, stack/queue operations, string operations, split/join, dictionary/set operations, assertions, type/number formatting, named functions, aliases, typed parameters, return values and recursion, executable code variables, struct instances/member access, manual register commands, pixel-buffer drawing/addressing, regex match/search/replace, database CRUD/query/save/reload, async HTTP invalid-URL lifecycle/polling, and wait timing.
- `src/trg_cli.c` adds an experimental `trg-c run program.trg` console runner with stdin/stdout callbacks. Both direct build scripts and CMake build this executable; the CLI smoke fixture runs a real .trg program and checks its output.
- CMake/CTest and both direct build scripts include runtime, lexer, parser, VM and CLI checks. The C VM currently compiles directly from tokens; the separate C parser AST is not yet the bytecode compiler's input. A separate versioned `.trgc` v3 format is implemented for C VM programs; it is intentionally not compatible with the existing C++ `TRGBYTE1` `.trgb` format.

This is still a bounded executable subset, not a full TRG implementation. nested lexical closures and anonymous function values, advanced dataframe operations (SQL and multi-column aggregation), most advanced string utilities, module namespaces/isolation and function exports (sandboxed source modules can execute and update predeclared globals), the remaining bundled standard libraries and module/package resolution beyond the host callbacks, UI, platform services, cross-runtime `.trgb` compatibility, and native executable generation are not implemented by this C VM. The embedding host must implement the module loader and extension-command callback; the standalone CLI does not ship platform libraries.

## Phase 3 implementation (source implemented; validation pending)

The C frontend lives under `trg-c/runtime`:

- `include/trg_frontend.h` and `src/trg_lexer.c`: UTF-8 byte-span tokenization, line/column tracking, comments, quoted strings, decimal/scientific numbers, identifiers, punctuation, and symbolic operators.
- `include/trg_parser.h` and `src/trg_parser.c`: arena-owned expression and statement ASTs.
- Expression grammar: literals, identifiers, unary operators, grouped expressions, arithmetic, comparisons, logical operators, right-associative exponentiation, member access, function calls, and comma-separated list initializer sequences.
- Statement grammar: declarations, assignments, generic commands, conditionals, else-if/else, loops/for-each, function/lambda definitions, returns, imports/add statements, and try/catch.
- Parenthesized blocks can open on the statement line or the following line. The parser preserves original header token ranges for command-specific syntax and future compiler lowering.
- Fail-fast diagnostics and a recovery API that records multiple errors and skips malformed balanced blocks.
- Regression tests cover the above syntax, expression precedence, list initializers, nested blocks, missing delimiters, and recovery after errors.

Unknown library/UI command names are retained as generic statements rather than rejected. This keeps the frontend extensible; semantic command validation and bytecode generation belong to later phases. The C++ interpreter remains untouched as the compatibility reference.

## Phase 2 implementation (source implemented; validation pending)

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

Linux / SteamOS: `bash build-trg-c-runtime.sh`

Windows with MinGW-w64: `build-trg-c-runtime.bat`

CMake:
```sh
cmake -S trg-c/runtime -B build/trg-c-runtime-cmake
cmake --build build/trg-c-runtime-cmake
ctest --test-dir build/trg-c-runtime-cmake --output-on-failure
```

## Phase 3 exit criteria (implementation complete; validation pending)

- [x] C lexer with source offsets and line/column tracking.
- [x] Quoted strings, numeric literals, identifiers, comments, newlines, punctuation, and operators.
- [x] Expression AST and precedence-aware parser.
- [x] Unary/grouped expressions, member access, function calls, logical operators, and list initializer sequences.
- [x] Statement and nested block AST for declarations, assignments, commands, conditionals, loops, functions, returns, imports, and try/catch.
- [x] Same-line and separate-line parenthesized code blocks.
- [x] Else-if/else and catch clause attachment.
- [x] Source-preserving generic command statements for extensible libraries/UI commands.
- [x] Fail-fast diagnostics and multi-error recovery across balanced blocks.
- [x] Frontend regression tests authored for representative existing TRG syntax.
- [ ] Execute C build and frontend tests; compare parsing against the existing TRG regression corpus.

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
- [x] Integrate the runtime foundation into the C lexer, parser, bytecode VM and CLI layers.
- [ ] Execute the runtime, frontend and VM build/tests on Windows and Linux.

A checked box records implementation in the repository, not a claim that the code has been compiled or tested. No build/test success is claimed until the scripts are actually run.

## Engineering constraints

- Keep TRG language spelling and semantics (`word`, `num`, `say`, `ask`, and `add`) intact.
- Use explicit ownership rules. Strings and string values own their buffers; arena allocations live until reset/destroy.
- Keep the runtime independent of SDL, Qt, Python, Java, and platform UI frameworks.
- Keep OS-specific services behind platform interfaces.
- Never remove the existing interpreter until C feature parity is demonstrated by automated differential tests.
- Work directly on main; do not create migration branches.

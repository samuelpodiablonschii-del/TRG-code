# TRG Runtime Evolution Roadmap

This document separates capabilities already present in the interpreter from the work needed to make TRG suitable for larger, compute-heavy, concurrent, data-oriented, and cross-platform applications. The roadmap is incremental: compatibility with existing .trg programs and the approachable TRG syntax take priority over adding features all at once.

## Current baseline

TRG already has useful foundations: cached block-boundary indexes, local function declarations and return values, dictionaries and lists, a basic database format, asynchronous HTTP request commands, native Windows UI/2D/3D features, and a regression suite.

The current performance update adds two pieces of reusable program metadata:

- Each indexed source body stores its trimmed source lines and tokenized instructions. Normal execution reuses those tokens instead of trimming and tokenizing the same line every time a loop reaches it. Dynamic code variables are still expanded and tokenized at runtime.
- Function-local declaration names, including parameters and for-each iterators, are collected when the function is registered rather than rescanned on every function call.

These are interpreter optimizations, not native compilation. The next performance step is a real instruction representation and compiled expression evaluator.

## Target architecture

### 1. Compiler front end and fast execution

Build a proper pipeline:

1. Lexer with source locations and clear syntax errors.
2. Parser that produces a validated syntax tree.
3. Lowering to a compact TRG bytecode/instruction stream.
4. A virtual machine that executes instructions without repeatedly interpreting source strings.
5. Constant folding and safe expression simplification at compile time.
6. Optional native-code backends only after the bytecode runtime is stable.

The existing compile command should keep its current interpreter-package behaviour until a separate native compiler is genuinely implemented. A future command should make the distinction explicit, for example: compile package versus compile native.

**Performance requirements:** publish reproducible benchmarks for startup, arithmetic loops, function calls, list/array traversal, and memory use. Compare debug and release builds and test on Windows and Android. Do not claim a speed improvement without measured results.

### 2. Modules and large-project structure

Introduce explicit modules with namespaces and controlled visibility:

- module NAME, import path, and export NAME.
- Module aliases such as import graphics as gfx.
- Private-by-default declarations, with explicit exported functions/types.
- One independent module environment per imported module, rather than one shared global symbol space.
- Deterministic import resolution, cycle detection, and clear duplicate-name diagnostics.
- A small project manifest for source files, resources, target platforms, and build settings.

Existing add connect, add global, and run behaviour should remain supported during migration.

### 3. Stronger types and data-oriented compute

Keep TRG's current dynamic declarations working, then add an opt-in strict mode:

- Explicit integer, 64-bit integer, floating-point, boolean, text, and colour types.
- Compile-time checks for unknown names, incompatible assignments, invalid function arguments, and missing return values.
- Contiguous typed arrays for numeric workloads, with checked indexing and bulk operations.
- Efficient iteration and built-in vector/statistics operations.
- Optional SIMD acceleration selected at runtime when the host CPU supports it; scalar implementations remain the portable fallback.

Do not turn every value into an object or allocate one heap object per numeric array element. Numeric data should use contiguous storage.

### 4. Concurrency and networking

Replace the platform-specific worker-pool approach with a portable asynchronous I/O layer:

- A bounded event loop with non-blocking operations, task completion, cancellation, and timeouts.
- Language-level async and await, while retaining existing synchronous and asynchronous HTTP commands.
- HTTP/HTTPS, WebSocket client/server, and TCP/UDP APIs with consistent error handling.
- Safe message passing between tasks; interpreter variables must not be mutated concurrently without an explicit synchronization model.
- Backends for Windows, Linux, macOS, and Android, with unsupported targets reporting a capability error instead of silently behaving differently.

TLS must use a maintained platform or library implementation; TRG should not create its own cryptography.

### 5. Production database support

Keep the lightweight TRGDB1 format useful for small settings and local saves, but add SQLite for relational applications:

- Prepared statements and parameter binding.
- Transactions, rollback, and isolation.
- Indexes, primary keys, foreign keys, and schema migrations.
- Typed query results and iteration without loading every table into memory.
- A migration/import path from existing TRGDB1 files where practical.

The database API should remain optional so simple TRG apps do not carry unnecessary overhead.

### 6. Structured data and safer function execution

Expand records and structs into a consistent data model:

- Value and reference semantics that are documented and testable.
- Nested lists, dictionaries, records, and typed collections.
- Classes/interfaces only where they add clear value; generics and pattern matching can follow after the type system is stable.
- Heap-backed call frames, clear lexical scope rules, and tail-call optimisation for eligible functions.
- A configurable recursion/resource budget instead of simply raising the current stack-depth limit.

### 7. Cross-platform runtime

Move operating-system calls behind a platform interface for files, networking, audio, input, windows, process launching, and accessibility. Keep the language core independent from Win32. Implement and test each backend separately, and publish a capability matrix for Windows, Linux, macOS, Android, and Web.

A feature should be marked supported only when its behaviour is tested on that target.

### 8. Editor and visual quality

Keep the TRG purple identity while making the tools consistent and less cluttered:

- Shared spacing, typography, colours, controls, icons, and panel behaviour across Studio, Terminal, 2D, and 3D tools.
- Clear project navigation, tabs, code folding, diagnostics with line/column positions, and useful autocomplete.
- A formatter, linter, test runner, and profiler integrated into Studio.
- Consistent selection, property editing, undo/redo, and asset handling in the 2D and 3D workspaces.
- Accessible contrast, keyboard navigation, and layouts that adapt cleanly to different window sizes.

## Delivery order

| Milestone | Main result | Exit criteria |
|---|---|---|
| M1 — Execution core | Token/instruction caching, compiled expressions, profiling and benchmarks | Existing regression suite passes; benchmark data is published |
| M2 — Project structure | Modules, namespaces, imports and exports | Multi-file tests prove isolation, visibility and deterministic imports |
| M3 — Types and compute | Strict mode, typed arrays and bulk numeric operations | Type-error tests pass; large-array benchmarks avoid per-element heap allocation |
| M4 — Async runtime | Portable tasks, cancellation and non-blocking networking | Concurrency tests pass on at least Windows and Android before claiming both supported |
| M5 — Database | SQLite adapter, prepared queries and transactions | Transaction, index, migration and large-table tests pass |
| M6 — Portability | Platform abstraction and verified backends | Feature matrix is backed by platform build and runtime tests |
| M7 — Studio quality | Unified editor, diagnostics, profiler and visual tooling | Usability and accessibility checks pass across desktop and mobile layouts |

The milestones should be delivered as small, reviewable changes. Each one must keep the existing TRG regression suite green before the next layer is added.

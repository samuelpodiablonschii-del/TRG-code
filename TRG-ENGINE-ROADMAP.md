# TRG Runtime Evolution Roadmap

This document separates capabilities already present in the interpreter from the work needed to make TRG suitable for larger, compute-heavy, concurrent, data-oriented, and cross-platform applications. The roadmap is incremental: compatibility with existing .trg programs and the approachable TRG syntax take priority over adding features all at once.

## Current baseline

TRG already has useful foundations: cached block-boundary indexes, local function declarations and return values, dictionaries and lists, a basic database format, asynchronous HTTP request commands, native Windows UI/2D/3D features, and a regression suite.

The current performance update adds two pieces of reusable program metadata:

- Each indexed source body stores its trimmed source lines and tokenized instructions. Normal execution reuses those tokens instead of trimming and tokenizing the same line every time a loop reaches it. Dynamic code variables are still expanded and tokenized at runtime.
- Function-local declaration names, including parameters and for-each iterators, are collected when the function is registered rather than rescanned on every function call.

These are interpreter optimizations, not native compilation. The next performance step is a real instruction representation and compiled expression evaluator.

## Runtime feedback implementation status — 6 December 2026

The following language/runtime improvements have now been added to the C++ interpreter and mirrored in `code.txt`:

| Area | Implemented capability | Status / limits |
|---|---|---|
| Error recovery | `try (...)`, `catch error_name (...)`, and `throw`; runtime `reportError` failures inside a try block unwind into the catch handler | Implemented; uncaught errors still reach the normal error report |
| Runtime diagnostics | `error_count` exposes the cumulative interpreter error count, including errors caught by `try/catch` | Implemented and regression tested |
| Reusable UI styles | `style NAME ( ... )`, `button style NAME`, style application, and CSS-style hyphenated property aliases | Implemented; style-backed buttons require a label and derive a stable name from the style name |
| UI widget naming and input binding | UI widget names may be omitted; `input set VARIABLE` binds entered text to a TRG variable, while `name` remains supported for compatibility | Implemented in the C++ interpreter and mirrored sources; input binding regression coverage added |
| Callable values | `lambda NAME PARAMS (...)`, `function ALIAS = NAME`, captured lexical values, and persistent captured assignments | Implemented for named lambdas and aliases; anonymous inline expressions and general function-valued parameters remain future work |
| Collections | Sets, stacks, queues, `sort`, `reverse`, `unique`, `map`, and `filter`; for-each accepts lists, stacks, and queues | Implemented; collections remain dynamically typed |
| Beginner branching | `choose VALUE` with quoted value branches and `otherwise` fallback | Implemented in the C++ interpreter; regression fixture added |
| Advanced branching | `switch VALUE`, `case VALUE`, and `default` blocks with single-branch execution and `break` support | Implemented in the C++ interpreter; regression fixture added |
| Symbolic enums | `enum NAME ( ... )` declares scoped text values such as `Direction.north` | Implemented in the C++ interpreter; covered by the language regression fixture |
| Nested data | Dotted dictionary paths such as `dict_set settings display.theme "purple"` | Implemented for dictionaries; this does not yet provide general nested record/class field mutation |
| Text formatting | `${name}` interpolation, `format TEMPLATE RESULT`, and `format_number VALUE DECIMAL_PLACES RESULT` | Implemented; interpolation is intentionally simple and does not yet support expression evaluation inside braces |
| Testing and inspection | `type_of`, `exists`, `assert`, `assert_equal`, and `test begin/assert/equal/summary` | Implemented; this is a script-level test runner, not an interactive debugger or breakpoint engine |
| AI | `ai network MODEL INPUTS;HIDDEN...;1`, binary training with backpropagation, `ai predict`, and `ai classify` | Implemented as a small CPU dense-network backend; it is not an LLM framework or a GPU training engine |

### New syntax examples

```trg
word user = "Ada"
try (
    throw "example failure"
)
catch message (
    say "Recovered: ${message}"
)

num offset = 7
lambda add_offset value (
    return value + offset
)
function add = add_offset
add 5 -> answer

list scores = 5, 2, 5, 1
sort scores asc
unique scores
reverse scores

stack history
stack_push history "opened"
stack_pop history last_action

queue tasks
queue_enqueue tasks "compile"
queue_dequeue tasks next_task

set_create tags
set_add tags "stable"
set_has tags "stable" is_stable

dictionary settings
dict_set settings display.theme "purple"
dict_get settings display.theme theme

format "Welcome, ${user}" greeting
format_number 12.345 2 rounded
type_of scores scores_type
assert_equal rounded "12.35"
test begin "example"
test assert is_stable = true
test summary

add (ai)
ai network classifier 2;4;1
ai teach classifier 0;0 0
ai teach classifier 0;1 1
ai teach classifier 1;0 1
ai teach classifier 1;1 1
ai train classifier 4000 0.4
ai classify classifier 0;1 result
```

### Isolated module syntax

A module file exports only the names it explicitly lists:

```trg
// modules/math.trg
num private_factor = 6
num answer = 42
export answer

define helper value (
    return value * private_factor
)

define multiply value (
    return helper value
)
export multiply
```

The importing file uses its namespace:

```trg
import "modules/math.trg" as math
dict_get math "answer" answer
math.multiply 3 -> result
```

Unexported names such as `math.helper` are rejected by callers outside the module. Calls made from another function in the same module can still use private helpers by their local names.

### Remaining work from the review

- **Modules:** v1 is now implemented through `import "file.trg" as alias` and `export NAME`. A module executes with its own variable/type map and temporary function registry; only exported variables are placed in the alias dictionary, and only exported functions can be called as `alias.function`. Private module helper functions remain callable from functions in the same module. Cyclic imports are detected. Existing `add global`, `add connect`, and `run` retain their backward-compatible shared-program behavior. Follow-up work: module reload/versioning, richer package resolution, and per-module library/UI resource isolation.
- **Debugger:** assertions are available. Source breakpoints, stepping, variable watches, and stack-frame inspection UI remain separate IDE capabilities.
- **AI:** dense networks and model save/load persistence are implemented and covered by regression tests. Multiple output targets, optimisers beyond basic gradient descent, batching, GPU acceleration, and larger-model tooling remain future work.
- **3D and media:** the existing primitive 3D scene/editor and scene-file round-trip remain available. The C++17 engine foundation in `trg-game-engine/` is now exposed to the main C++ TRG interpreter through `add (engine)`: fixed-step simulation, named box/sphere bodies, static bodies, linear velocity, position outputs, and deterministic dependency-free AABB contacts. The optional Jolt 5.3 backend remains available for higher-fidelity rigid bodies; optional raylib 5.5 rendering/model loading remains available through the native C API. Custom lighting, material/shader management, and GPU instance batching remain future renderer work. Current integration gaps include rotation-aware contacts, broadphase acceleration, full TRG scene/GPU integration, TRGVM host callbacks, and generated Studio autocomplete. The `add (audio)` library continues to synthesize 44.1 kHz stereo PCM directly to native output (Android AudioTrack, Windows waveOut, Linux SDL).
- **Performance:** the current C++ TRGVM is documented at bytecode v20 and supports indexed variable slots, expressions, control flow, recursive function frames, collections, string utilities, and bounded memory-library commands. It still lacks closures/function aliases, map/filter, numeric arrays, broad standard-library host dispatch, graphics/platform APIs, async tasks, and full interpreter parity. The interpreter remains the compatibility path for unsupported commands. Benchmark results must compare equivalent workloads before any speedup is claimed.

The regression suite covers the new language constructs. Platform builds must still be checked independently before claiming every backend works.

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

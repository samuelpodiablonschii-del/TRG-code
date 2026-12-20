# TRG Memory and Type Safety

Status: design and implementation contract. This document does not claim that TRG currently has Rust-equivalent guarantees. The production C++ interpreter and the experimental C VM still permit dynamic values and do not yet implement ownership or borrow checking.

## Goal

Add a safe-by-default language profile that catches memory and data-race errors before execution, while preserving the existing TRG syntax and compatibility mode. The target is Rust-inspired safety, not a claim of formal equivalence to Rust.

## Proposed safe profile

Enable with:

```trg
safety strict
```

A project may also set `safety strict` in its project configuration. Strict mode must fail closed: an unsupported construct or library with no safety contract is a compile-time error, not an implicit escape hatch. Existing projects remain in compatibility mode until they opt in, so upgrades do not silently change old programs.

## Guarantees required before strict mode is called Rust-like

### 1. Static types

- Every local and field has one declared type; inference may fill in omitted annotations but cannot change a binding's type later.
- No implicit conversion that can lose information. Explicit conversion functions report failure.
- `num` remains the convenient numeric family, but strict mode distinguishes integer and floating-point representations and checks overflow, division by zero, and non-finite results.
- `word`, `bool`, `list<T>`, `dict<K,V>`, `set<T>`, structs, enums, options and results have statically checked element/member types.
- `nil` is not a valid value for a non-optional type. Use `option<T>` and exhaustive `match`.
- Functions declare or infer one return type. Every return path must agree.

### 2. Ownership and moves

- Each owned heap value has exactly one owning binding at a time.
- Assignment of an owned value moves it by default. The source becomes unavailable after the move.
- Explicit `clone value` is the only implicit-cost-free way to duplicate an owned heap value; clone implementations must be visible in type metadata.
- Scope exit deterministically releases owned values. Destructors cannot resurrect moved values or access already-dropped objects.
- Reference-counted collections may be used internally, but reference counting alone is not accepted as proof of memory safety.

### 3. Borrow checker

- Shared borrows (`&T`) may coexist.
- A mutable borrow (`&mut T`) is exclusive: no other shared or mutable borrow of the same value may overlap it.
- A value cannot be moved or destroyed while borrowed.
- References cannot outlive their owner. The compiler checks lexical scopes and inferred lifetimes; ambiguous cases require explicit lifetime annotations.
- Borrowing through list/dictionary members must account for aliasing and mutations that can reallocate storage.

### 4. Concurrency

- Shared state crossing a thread/task boundary must satisfy a `Send`-like contract.
- Shared immutable data may be read concurrently.
- Mutable shared data requires a checked synchronization primitive; ordinary mutable references cannot be shared across threads.
- The compiler rejects data races. Runtime locks are not a substitute for static alias checks.

### 5. Unsafe boundary

- Raw pointers, FFI, direct memory access, and unchecked native extensions are isolated behind explicit `unsafe` blocks/modules.
- Unsafe code requires a documented invariant and a narrow API. Safe callers must not be able to violate that invariant.
- Strict mode rejects unsafe code unless the project explicitly enables the unsafe capability.
- All standard libraries declare their effects, ownership behavior, thread-safety, and failure modes. A library without a contract is unavailable in strict mode.

## Syntax direction

Keep TRG's no-braces style. These are proposed examples, not currently supported syntax:

```trg
safety strict

word title = "TRG"
list<num> scores = [10, 20, 30]

borrow title as view
borrow mut scores as editable
scores.push(40)

define total(list<num> values) -> num
(
    num result = 0
    for each value in values
    (
        result = result + value
    )
    return result
)
```

The exact surface syntax must be finalized alongside parser and autocomplete changes. The compiler's semantic model, not syntax spelling, defines the guarantees.

## Implementation sequence

1. **Audit and baseline** — document every allocation, owner, reference count, native pointer, FFI boundary, library side effect, and thread entry point in both runtimes. Add sanitizer and fuzzing targets.
2. **Typed semantic IR** — build a real type-checking pass between parsing and bytecode generation. Resolve names, infer types, validate every assignment/call/return/member access, and report source spans.
3. **Ownership model** — add move analysis, deterministic drop scopes, and compiler-owned temporary lifetimes. Add negative compile tests for use-after-move and double ownership.
4. **Borrow checker** — track shared/mutable loans across control-flow branches and loops; reject overlapping mutable aliases and escaping references.
5. **Collections and structs** — use typed containers and checked indexing; define mutation invalidation rules and safe iteration.
6. **Concurrency and effects** — add Send-like checks, synchronized shared state, and effect/capability declarations for IO, filesystem, network, UI, and FFI.
7. **Standard-library contracts** — audit every library and platform callback. Strict mode enables only reviewed APIs.
8. **Compatibility and proof testing** — differential tests against compatibility mode where behavior should match, plus compile-fail tests, fuzzing, ASan/UBSan, static analysis, and cross-platform CI/local build scripts.

## Required compile-fail tests

- Assigning a word to a number or a list of the wrong element type.
- Reading an undeclared variable or using a moved value.
- Two overlapping mutable borrows.
- Mutating a value while a shared borrow exists.
- Returning/storing a reference beyond its owner's lifetime.
- Mutating a collection while an incompatible element borrow is active.
- Calling a function with wrong argument or return types.
- Sending non-thread-safe state to another task.
- Calling an unreviewed native/library command in strict mode.

## Implemented first slice (experimental)

The C VM now recognizes an opt-in `safety strict` directive and runs a pre-bytecode primitive type-analysis pass. It currently checks `num`, `word`, `bool`/`boolean`/`toggle` declarations, typed parameters in the supported `define name type parameter (` form, obvious literal/known-variable initializer mismatches, obvious reassignment mismatches, and incompatible operands in simple arithmetic, comparison, and boolean expressions. It tracks simple parenthesized block scopes and preserves compatibility behavior when the directive is absent. Expression analysis remains intentionally conservative: calls, member expressions, and constructs it cannot prove are still not a substitute for a complete semantic type checker. CMake, the Windows batch build, and the portable shell build include a dedicated smoke-test target covering accepted programs, rejected mismatches, scoped shadowing, typed parameter assignment, and compatibility mode.

This is deliberately a small first slice, not a completed strict profile. It does not yet prove all expression types, validate every command output/parameter, reject every undeclared name, or provide ownership, borrowing, lifetime, or thread-safety guarantees. The analyzer must be expanded before strict mode can be recommended for security-critical code.

## Current implementation facts

The experimental C VM currently has tagged runtime values, typed declarations for a limited set of variable kinds, runtime assignment checks, bounded execution, checked arithmetic outcomes, project-root file confinement, and reference-counted list/dictionary/dataframe storage. These are useful foundations, but they are not a static type system, ownership checker, borrow checker, lifetime checker, or complete thread-safety system. The production C++ interpreter is separate and remains the compatibility implementation.

The `safety strict` directive is available in the experimental C VM for the limited primitive checks described above. Do not describe it as Rust-equivalent or use it as a security boundary until ownership, borrowing, lifetime, concurrency, full type/effect checking, and the complete negative test suite are implemented and validated.

# TRG Memory Library

Enable once:

```trg
add (memory)
```

The memory library provides explicit byte allocations and pointer-style handles. Handles are opaque and bounds-checked by the interpreter; they are not arbitrary process addresses.

## Example

```trg
add (memory)

alloc 16 -> block
write block u32 305419896
read block u32 -> number

offset block 4 -> next_byte
write next_byte u8 255
read next_byte u8 -> byte

memory_size block -> remaining
memory_address block -> address_text

alloc 16 -> copy_block
copy block copy_block 16

free copy_block
free block
```

## Commands

| Command | Purpose |
|---|---|
| `alloc SIZE -> RESULT` | Allocate zero-initialized bytes (1–67,108,864). |
| `resize HANDLE SIZE -> RESULT` | Resize an allocation while preserving existing bytes; new bytes are zeroed. |
| `free HANDLE` | Release the original allocation handle. |
| `pointer HANDLE -> RESULT` | Copy and validate a pointer handle. |
| `offset HANDLE BYTES -> RESULT` | Create a bounded offset handle. |
| `read HANDLE TYPE -> RESULT` | Read a typed value. |
| `write HANDLE TYPE VALUE` | Write a typed value. |
| `copy SOURCE DEST SIZE` | Copy bytes between allocations. |
| `memory_size HANDLE -> RESULT` | Get bytes remaining from this offset. |
| `memory_address HANDLE -> RESULT` | Return the current native address as text. |

Supported types: `u8`, `u16`, `u32`, `u64`, `i8`, `i16`, `i32`, `i64`, `f32`, and `f64`. Multi-byte values use the host machine's native byte order. Integer writes require whole values within the selected type's range. `u64` and `i64` use exact integer accessors and never pass through `double`. In TRG programs, `read` returns these two types as decimal `word` values so all digits are preserved; use the exact decimal text when writing them. The C++ API provides exact `std::uint64_t`/`std::int64_t` read/write support, an integral write template that keeps ordinary integer literals unambiguous, and decimal-string overloads. Passing a `double` to the `u64`/`i64` API is rejected rather than silently rounding.

Every read, write, offset, and copy is checked against its allocation. Invalid, freed, and out-of-bounds handles produce TRG errors rather than intentionally accessing unrelated process memory. The returned address is informational: it does not grant permission to dereference arbitrary addresses or call native functions. Full raw-pointer FFI and ownership/lifetime analysis are separate future work.

Remember to call `free` for allocations when they are no longer needed.


TRGVM supports this memory command set as of bytecode version 20. The interpreter and TRGVM share the same bounded memory implementation and validation rules.

## Native scalar declaration types

When the native AOT compiler is used, enabling the memory library also enables these fixed-width scalar declarations:

```trg
add (memory)

int score = 100
i64 population = 9000000000
u64 identifier = 18446744073709551615
long long distance = 5000000000
double precision = 3.141592653589793
float speed = 9.81
```

The AOT backend maps these to `std::int32_t`, `std::int64_t`, `std::uint64_t`, `long long`, `double`, and `float`. Integer literals assigned to `i64`, `u64`, and `long long` receive matching C++ literal suffixes so large values are not first parsed as `double`.

**Backend status:** these declarations are currently implemented in the native AOT translator. They are not yet implemented in the C bytecode VM/interpreter, so programs using them must not be assumed to run on those backends. Full backend parity, exact 64-bit arithmetic/output, and explicit overflow diagnostics remain unfinished.

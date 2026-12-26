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

Supported types: `u1`, `u2`, `u4`, `u8`, `u16`, `u32`, `u64`, `u128`, `u256`, the matching signed types `i1`, `i2`, `i4`, `i8`, `i16`, `i32`, `i64`, `i128`, `i256`, plus `f32` and `f64`. Integer widths are measured in bits; `i1`/`u1`, `i2`/`u2`, and `i4`/`u4` each occupy one byte, with unused high bits zeroed. Multi-byte values use the host machine's native byte order. Integer writes require whole decimal values within the selected type's exact range. Every integer width, including 128-bit and 256-bit values, is read and written as decimal `word` text in TRGVM and never passes through `double`. The C++ API retains exact `std::uint64_t`/`std::int64_t` overloads and provides decimal-string access for all integer widths, including 128-bit and 256-bit values. The byte-array conversion is portable and does not depend on compiler-specific 128-bit integer extensions. Passing a `double` to the `u64`/`i64` API is rejected rather than silently rounding.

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

**Backend status:** these declarations are currently implemented in the native AOT translator. They are not yet implemented in the C bytecode VM/interpreter. The bounded memory library's exact integer read/write support is separate from native scalar variable declarations.


## Tagged variant values (C++ memory API)

Include `TRG-Memory-Variant.h` after the core memory header to use tagged values in bounded allocations. A variant stores its active type tag and payload together, so reading it returns both the type and the exact value. Supported tags are `word`, `num`, `toggle`, `f32`, `f64`, and every fixed-width signed/unsigned integer type through 256 bits.

```cpp
#include "TRG-Memory-Variant.h"

std::string error, slot;
trg::memory::allocate(128, slot, error);
trg::memory::variantWrite(slot, "word", "hello", error);

trg::memory::VariantValue value;
trg::memory::variantRead(slot, value, error);
// value.type == "word"; value.value == "hello"

trg::memory::variantWrite(slot, "u256",
    "115792089237316195423570985008687907853269984665640564039457584007913129639935", error);
trg::memory::variantRead(slot, value, error);
// value.type == "u256"; value.value retains the exact decimal integer.
trg::memory::release(slot, error);
```

The variant header uses a compact tag plus a 32-bit payload length and reserved version bytes. All reads and writes are bounds-checked. Invalid tags, malformed values, unsupported types, and out-of-range integers are rejected without converting wide integers through `double`. The C++ variant API and TRG-language `variant_write`, `variant_read`, and `variant_type` commands are implemented. The commands are covered by the VM memory-variant regression fixture and use the same tagged-value validation rules. The separate native AOT backend does not yet lower these commands to native instructions.

## TRG variant commands

Variants are tagged values stored directly in a bounded memory allocation. The tag is stored with the payload, so the active type travels with the value.

```trg
add (memory)
alloc 128 -> slot

variant_write slot word "Hello"
variant_type slot -> kind
variant_read slot -> result
say kind
say result

variant_write slot u256 115792089237316195423570985008687907853269984665640564039457584007913129639935
variant_type slot -> kind
variant_read slot -> result
say kind
say result

variant_write slot toggle true
variant_read slot -> enabled
say enabled
free slot
```

Commands:
- `variant_write HANDLE TYPE VALUE` stores a value and its explicit type tag.
- `variant_read HANDLE -> RESULT` reads the value using its stored tag. `word` and integer values are returned as exact words; `num`/float values as numbers; `toggle` as a boolean.
- `variant_type HANDLE -> RESULT` returns the active type name as a word.

Supported types: `word`, `num`, `toggle`, `f32`, `f64`, and all `i1/i2/i4/i8/i16/i32/i64/i128/i256` and `u1/u2/u4/u8/u16/u32/u64/u128/u256` integer types. Wide integers remain exact decimal text and never pass through binary64. Each operation checks the allocation bounds and rejects unknown tags, malformed values, and out-of-range integers. Allocate at least 9 bytes plus the payload size; reserve enough space for the largest value you intend to store.

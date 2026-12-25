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

Supported types: `u8`, `u16`, `u32`, `u64`, `i8`, `i16`, `i32`, `i64`, `f32`, and `f64`. Multi-byte values use the host machine's native byte order. Integer writes require whole values within the selected type's range.

Every read, write, offset, and copy is checked against its allocation. Invalid, freed, and out-of-bounds handles produce TRG errors rather than intentionally accessing unrelated process memory. The returned address is informational: it does not grant permission to dereference arbitrary addresses or call native functions. Full raw-pointer FFI and ownership/lifetime analysis are separate future work.

Remember to call `free` for allocations when they are no longer needed.

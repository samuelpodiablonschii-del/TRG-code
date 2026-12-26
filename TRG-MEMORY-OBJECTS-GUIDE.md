# TRG Memory Library — C++-style data tools

Enable the TRG memory library in TRG source with `add (memory)`. Its existing TRG commands remain the bounded allocator API documented below. For native C++ projects, include `TRG-Memory-Objects.h` after `TRG-Memory.h` to get easier, strongly typed C++-style containers.

## Native C++ API

- `trg::memory::Vector<T>`: checked indexing, push/emplace, insert, erase, sort, iteration.
- `trg::memory::Map<K,V>`: set, get (nullable pointer), contains, erase, iteration.
- `trg::memory::Object`: named heterogeneous fields stored as `std::any`; `get<T>()` returns null for missing or mismatched types.
- `trg::memory::Optional<T>`: C++17 optional value.
- `trg::memory::Box<T>` and `Shared<T>`: unique and shared ownership aliases.
- `trg::memory::Result<T>`: explicit success/error result without exceptions for ordinary failure paths.
- `trg::memory::Allocation`: move-only RAII owner for the existing bounds-checked byte allocator; releases automatically.

Example:

```cpp
#include "TRG-Memory-Objects.h"

trg::memory::Vector<int> scores;
scores.push(10);
scores.push(20);
if (int* second = scores.get(1)) *second += 5;

trg::memory::Map<std::string, int> inventory;
inventory.set("coins", 100);
if (const int* coins = inventory.get("coins")) { /* use *coins */ }

trg::memory::Object player;
player.set("name", std::string("Player"));
player.set("health", 100);
if (int* health = player.get<int>("health")) *health -= 10;

trg::memory::Allocation bytes(32);
std::string error;
bytes.write("u64", "18446744073709551615", error);
```

This is a native C++ header API, not new TRG-language syntax. The interpreter/VM currently expose the allocator commands (`alloc`, `resize`, `free`, `pointer`, `offset`, `read`, `write`, `copy`, `memory_size`, `memory_address`). C++ classes, templates, and ownership wrappers are not yet parsed as TRG declarations.

## Existing TRG allocator

```trg
add (memory)
alloc 16 -> block
write block u32 305419896
read block u32 -> number
offset block 4 -> next_byte
write next_byte u8 255
free block
```

All handles are opaque and bounds-checked. Allocation limits are 64 MiB per block and 256 MiB total. Exact decimal strings preserve wide integer values through 256 bits; do not convert them through floating point.

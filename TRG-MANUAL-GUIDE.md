# TRG Manual Library — assembly-style virtual CPU

The Manual library is the low-level counterpart to Memory. Memory provides C++-style data structures and ownership helpers. Manual provides registers, flags, a stack, byte-addressed memory, and assembly-like instructions.

## Native C++ API

Include `TRG-Manual.h` and use `trg::manual::Machine`. It is a portable virtual CPU, not unrestricted inline assembly and not a promise to execute host CPU opcodes.

```cpp
#include "TRG-Manual.h"

trg::manual::Machine cpu;
cpu.run(R"(
    mov r0, 10
    mov r1, 20
    add r0, r1
    cmp r0, 30
    je finished
    mov r2, 999
finished:
    push r0
    pop r3
    halt
)");
auto answer = cpu.get(3); // 30
```

## Instruction set

| Instruction | Meaning |
|---|---|
| `mov rD, value` | Copy an immediate or register value. |
| `add/sub/mul/div rD, value` | Arithmetic; division by zero is an error. |
| `and/or/xor/shl/shr rD, value` | Bitwise operations and shifts. |
| `cmp left, right` | Update zero, negative, carry, and overflow flags. |
| `push value`, `pop rD` | Use the bounded virtual stack. |
| `load8/16/32/64 rD, address` | Read virtual RAM. |
| `store8/16/32/64 address, value` | Write virtual RAM. |
| `jmp/je/jne/jg/jge/jl/jle/jc/jnc label` | Conditional or unconditional branch. |
| `halt` | Stop execution. |

Registers are `r0`–`r15`. The virtual machine has 1 MiB of RAM, a 4096-entry stack limit, and a default one-million-instruction execution limit. Every memory access is checked. Labels occupy their own line and end with a colon; semicolon begins a comment. Commas are optional.

## Important backend status

This header provides a working C++ virtual-machine API. It does not yet add an `asm` block or instruction parser to ordinary `.trg` files, nor does it emit native x86-64/ARM64 machine code. TRG interpreter/VM integration and architecture-specific native code generation are separate compiler tasks. This avoids presenting a C++-only API as if TRG source already supported it.

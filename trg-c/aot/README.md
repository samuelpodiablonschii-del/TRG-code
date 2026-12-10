# TRG Native AOT compiler

`trg_aot.cpp` is a host-side C++17 translator used by the Android Full Compile pipeline. It converts the supported TRG source subset directly into generated C++17. Android NDK Clang++ then compiles that C++ directly into ABI-specific shared libraries. No intermediate C file, bytecode, TRG VM, or runtime interpreter is included.

## Current language subset

- `num` and numeric `var` declarations
- Numeric assignments and arithmetic expressions
- Comparisons, parentheses, unary minus, and `and`, `or`, `not`
- `say` with a string literal or numeric expression
- `if`, `else if`, `else`, `while`, and `loop` blocks using TRG's parenthesized block syntax

Unsupported syntax produces a source-line error. The compiler deliberately does not fall back to the VM. Word variables, function declarations/calls, imports, UI commands, and standard-library integrations remain future work.

## Build and smoke test

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Werror trg-c/aot/trg_aot.cpp -o trg-aot
./trg-aot trg-c/aot/tests/control-flow.trg generated.cpp
g++ -std=c++17 -O2 -Wall -Wextra -Werror generated.cpp -o aot-test
./aot-test
```

The `.github/workflows/trg-aot.yml` workflow runs this test on changes to the AOT backend.

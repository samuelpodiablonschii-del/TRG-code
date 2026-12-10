# TRG Native AOT compiler

`trg_aot.cpp` is a host-side C++17 translator used by the Android Full Compile pipeline. It converts the supported TRG source subset directly into C11. The generated C is then cross-compiled by Android NDK Clang into a shared library. The generated library does not link the TRG-C bytecode VM or compile TRG source at application startup.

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
./trg-aot trg-c/aot/tests/control-flow.trg generated.c
printf 'int main(void) { return trg_app_main(); }\n' >> generated.c
cc -std=c11 -O2 -Wall -Wextra -Werror generated.c -o aot-test
./aot-test
```

The `.github/workflows/trg-aot.yml` workflow runs this test on changes to the AOT backend.

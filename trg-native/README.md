# TRG Native Compiler (direct ELF backend)

This directory contains an experimental compiler that emits a Linux x86-64 ELF executable itself. It writes the ELF header, load segment, x86-64 instruction bytes, RIP-relative string references, and Linux system-call sequences. The generated program does not contain or invoke TRGVM, the TRG interpreter, a C/C++ runtime, GCC, Clang, an assembler, or a linker.

## Build the compiler

The compiler executable is built from C++17 source. A host C++ compiler is currently needed to build the compiler tool itself:

- Windows: run `build-native.bat` (MinGW-w64 g++).
- Linux: run `bash build-native.sh` (g++).

This host compiler is not used to compile TRG programs. The TRG-to-ELF stage is implemented by the code in `trg_native.cpp`.

## Run the local regression test

```sh
bash test-native.sh
```

This builds the compiler in a temporary directory, emits the test ELF, executes it, and compares its output with `tests/basic.expected`.

## Compile a program

```sh
./trg-native tests/basic.trg output.elf
chmod +x output.elf
./output.elf
```

Expected output:

```text
TRG native ELF works
42
54
```

The generated file is a real ELF64 executable for Linux x86-64. It is not a .trgb bytecode package and does not need the TRG VM.

## Supported subset (initial backend)

- `num` and numeric `var` declarations with compile-time constant initializers.
- `word` declarations with quoted text initializers.
- Numeric assignments and constant-folded expressions using parentheses, unary minus, `+`, `-`, `*`, `/`, and `%`.
- `say` of quoted text, text variables, numeric variables, and numeric expressions.
- Division-by-zero, unknown-variable, invalid-expression, and unsupported-statement diagnostics.

All values are resolved at compile time. This first backend does not yet support runtime input, dynamic variables, branches, loops, functions, modules, UI, or the standard libraries. It intentionally reports unsupported syntax rather than falling back to an interpreter.

## Target formats and next stages

The current backend emits **Linux x86-64 ELF64** only. Windows PE/COFF (.exe/.dll), Linux shared objects (.so), and ARM64 ELF are not implemented by this backend yet. A shared-object entry/ABI and platform-specific syscall/runtime interfaces require separate output backends.

The next compiler milestones are dynamic register/stack-based expression code generation, control flow and loops, function calls, relocations and symbol tables, then PE/COFF and ELF shared-object output. The long-term goal is to bootstrap the compiler so the compiler can build itself without a third-party host compiler.

This is an early, deliberately small machine-code backend—not yet a complete TRG compiler.

# TRG Native Compiler

TRG Native is a direct machine-code backend written in C++. It reads a deliberately supported TRG source subset, evaluates constant expressions, emits native instructions itself, and writes a real ELF64 executable. It does **not** generate C/C++, bytecode, or invoke GCC, Clang, an assembler, a linker, or TRGVM when compiling a TRG program.

## Targets

- `x86_64-linux`: Linux x86-64 ELF64 executable.
- `arm64-android`: AArch64 ELF64 executable using the Linux/Android syscall ABI (`write` and `exit`). This target is suitable for ARM64 Android/Termux environments. Android app packaging as a JNI `.so` is a separate output format and is not claimed by this executable backend.

## Build the compiler tool

The compiler implementation is C++17. A C++ compiler is needed once to build the compiler tool itself; it is **not** used to compile TRG source programs.

Windows:
```bat
build-native.bat
```

Linux / Termux:
```sh
bash build-native.sh
```

Set `CXX` to choose the host compiler used to build the tool. For Termux, install/use the native `clang++` or `g++` package if available; this is only a build-time dependency for the C++ tool.

## Optimisation levels

The compiler accepts `-O0`, `-O1`, `-O2`, and `-O3`; the default is `-O2`. Constant expressions are folded by the expression evaluator. `-O1` and above also run backward dead-assignment elimination before compilation. `-O2` and `-O3` enable the function-inlining and loop-optimisation policy switches, but those passes cannot transform code yet: this frontend currently has no function or loop representation and rejects those statements. They are not advertised as implemented optimisations until the corresponding language constructs and IR passes exist.

## Compile TRG

Linux x86-64:
```sh
./trg-native -O2 --target x86_64-linux tests/basic.trg program.elf
chmod +x program.elf
./program.elf
```

Android ARM64 (run from Termux's private home directory, not shared storage if it is mounted no-exec):
```sh
./trg-native -O2 --target arm64-android tests/basic.trg program-arm64
chmod +x program-arm64
./program-arm64
```

The ARM64 file is AArch64 machine code in an ELF64 executable container. It does not contain a VM or interpreter. Its current output calls Linux-compatible syscalls directly.

## Supported TRG subset

- `num` declarations with compile-time constant initializers.
- `word` declarations with quoted text initializers.
- Numeric assignments and constant-folded expressions: parentheses, unary minus, `+`, `-`, `*`, `/`, `%`, `^`, `sqrt(...)`, and the existing precision suffixes.
- `say` of quoted text, text variables, numeric variables, and numeric expressions.
- Diagnostics for unsupported statements, unknown variables, invalid expressions, division by zero, and non-finite results.

All values are currently resolved at compile time. The emitted program contains native write/exit instruction sequences and literal data; it does not evaluate variables at runtime yet. Runtime input, mutable runtime values, branches, loops, functions, modules, UI, and standard-library calls are not implemented in this backend. Unsupported syntax fails explicitly instead of silently falling back to the VM.

## Regression tests

```sh
bash test-native.sh
bash test-arm64.sh
```

The x86-64 test executes the generated program and compares exact output. The ARM64 test validates the generated ELF class, endianness, executable type, and AArch64 machine ID. Execute the ARM64 output on an ARM64 Android/Linux device to validate its syscall behavior.

## Next compiler stages

1. Runtime stack/register-based values and arithmetic.
2. Comparisons, conditional branches, and loops.
3. Function ABI, calls, and relocations.
4. ARM64 Android shared-library output with JNI entry points.
5. Windows PE/COFF output.
6. TRG self-hosting: port the compiler frontend/backend to TRG and compile that source to a standalone native compiler.

This is an early native backend, not yet a complete or self-hosting TRG compiler.

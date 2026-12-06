# TRGVM — portable bytecode runtime

TRGVM is the first compiled execution path for TRG. It is a C++17 compiler and virtual machine that runs architecture-neutral .trgb bytecode. The VM does not read .trg source lines while executing a compiled program.

## Build

- Windows: run build-trgvm.bat to create TRGVM.exe.
- Linux / SteamOS: run bash build-trgvm.sh to create ./trgvm.
- Android: the Android NDK CMake target compiles the same source into libtrg.so. The JNI bridge exposes nativeCompileBytecode(sourcePath, bytecodePath) and nativeRunBytecode(bytecodePath) for app-side integration.
- The runtime uses only the C++ standard library. No Qt, Python, or external VM is required. Java is only the Android host bridge.

## Use

~~~text
TRGVM compile program.trg
TRGVM compile program.trg -o output.trgb
TRGVM run output.trgb
~~~

If -o is omitted, the compiler replaces the source extension with .trgb. A compiled program can be copied to another supported platform and run by that platform's native TRGVM build.

## Language coverage in bytecode v2

Implemented:
- word, num, and var declarations.
- say, including slash-separated values and unquoted multi-word text.
- set, increase, and decrease.
- Arithmetic (including right-associative `^` and `sqrt(...)`), comparisons, boolean operators, unary minus, and not.
- if, else if, else, while, and repeat blocks using TRG parentheses.
- break and continue inside while/repeat loops.
- ask prompts with the final token as the destination variable (interactive stdin on the CLI runtime).
- stop and exit.
- Source-line metadata in every instruction and runtime diagnostics.
- Versioned bytecode validation, bounds checks, and an instruction execution limit.

Not yet implemented in bytecode v2:
- User-defined functions, return values, closures, and local call frames.
- User-defined functions (`define`), return values, closures, and local call frames.
- File/network/database/process libraries, UI/graphics, and platform-specific APIs.
- Project connect/module loading, async tasks, and debugger breakpoints.

Unsupported instructions fail during compilation with a source-line diagnostic. They are never silently translated back into source-line execution. The existing TRG interpreter remains available for programs that use features outside bytecode v1.

## Bytecode format

The file begins with the eight-byte TRGBYTE1 signature, followed by a little-endian format version and instruction count. Version 2 adds the input opcode; the loader continues to accept version 1 bytecode. Each instruction stores an opcode, original source line, length-prefixed UTF-8 operand, and IEEE-754 64-bit numeric field. The reader validates the signature, version, instruction count, opcode range, operand lengths, truncation, and trailing data.

The format contains no native pointers, compiler-specific object layouts, or platform API handles. The same bytecode is intended to run on any platform with a compatible TRGVM implementation. The Android native library builds that same VM source and exposes its C API through JNI. Android Studio now has **Compile Bytecode** and **Run Bytecode** actions in both its desktop-style and mobile menus. These actions compile the current editor buffer to a cache-local `.trgb` file and execute it through the native VM. The Android JNI runtime supplies the VM input callback through Studio's native prompt dialog, so `ask` works in both the CLI and Android Studio. Native UI/graphics and other host libraries are still outside this VM subset.

## Tests

- Windows: build-trgvm.bat, then tests/vm/run-tests.bat.
- Linux: bash build-trgvm.sh, then bash tests/vm/run-tests.sh.

Bytecode v2 is still a deliberately bounded executable language subset, not a claim that every existing TRG command or library has been migrated. The next migration stages are function frames and return semantics, runtime host interfaces for existing libraries, and then the UI/platform backends. The C API exposes a callback hook so other hosts can supply input without relying on standard input. Do not remove the legacy interpreter until the full regression suite passes against the VM.

# TRGVM — portable bytecode runtime

TRGVM is the first compiled execution path for TRG. It is a C++17 compiler and virtual machine that runs architecture-neutral .trgb bytecode. The VM does not read .trg source lines while executing a compiled program.

## Build

- Windows: run `build-portable-vm.bat` to build `TRGVM.exe` and execute the VM regression suite.
- Linux / SteamOS: run `bash build-portable-vm.sh` to build `./trgvm` and execute the same regression suite.
- The portable build requires both a C++17 compiler (`g++`) and a C compiler (`gcc`) because the suite verifies that the public embedding header is valid C11.
- Android: the Android NDK CMake target compiles the same source into libtrg.so. The JNI bridge exposes nativeCompileBytecode(sourcePath, bytecodePath) and nativeRunBytecode(bytecodePath) for app-side integration.
- The runtime uses only the C++ standard library. No Qt or external VM is required. Java is only the Android host bridge.

## Use

~~~text
TRGVM compile program.trg
TRGVM compile program.trg -o output.trgb
TRGVM run output.trgb
~~~

If -o is omitted, the compiler replaces the source extension with .trgb. A compiled program can be copied to another supported platform and run by that platform's native TRGVM build.

## Language coverage in bytecode v20

Implemented:
- `word`, `num`, `toggle`, `color`, and `list` declarations, including TRG defaults and `#RRGGBB` / `#RRGGBBAA` color literals.
- List construction, indexing, insertion, append, pop, length, iteration (`for each`), sort, reverse, and unique operations; lists can be passed to functions.
- Dictionary create/set/get/remove/has/count and set create/add/has/count operations.
- Stack push/pop/peek and queue enqueue/dequeue/peek operations.
- String `trim`, `substring`, `contains`, `index_of`, `replace`, `split`, and `join` operations.
- `say` accepts quoted string literals, numeric/boolean literals, and declared variables. Unknown unquoted identifiers contribute an empty value and produce a compile-time warning with a source line and a likely variable-name suggestion. Commas insert one space, periods insert a newline, and adjacent values concatenate directly; plus is arithmetic, not text joining.
- `set`, `increase`, and `decrease`.
- `add (memory)` with bounded `alloc`, `resize`, `free`, `pointer`, `offset`, typed `read`/`write`, `copy`, `memory_size`, and `memory_address` commands. `u64`/`i64` reads are preserved as exact decimal words and writes accept exact integer literals; they are never converted through binary64.
- `set` only targets variables declared earlier in the program; undeclared targets fail compilation.
- Arithmetic, right-associative `^`, `sqrt(...)`, comparisons, and boolean operators.
- Short-circuit `and` / `or`: the unused expression is not evaluated.
- `if`, `else if`, `else`, `while` / `loop` (equivalent condition-controlled loops), and `repeat` blocks using TRG parentheses.
- `break` and `continue` inside `while` / `repeat` / `for each` loops.
- Named `define` and `lambda` functions, positional parameters, `return`, nested calls, recursion, local variable frames, and `->` result assignment.
- `ask` prompts with the final token as the destination variable (CLI stdin or host callback).
- `stop` and `exit`.
- Source-line metadata, runtime diagnostics, bytecode validation, bounds checks, and an instruction execution limit.

Performance architecture:
- The compiler assigns every variable a fixed integer slot. The runtime stores values and declared types in contiguous vectors, so variable loads/stores do not hash or compare variable-name strings.
- Control-flow destinations are stored as integer instruction offsets, so hot loops do not parse jump-target strings.
- The bytecode loader accepts versions 1 through 20. Versions 3+ contain indexed variable slots; version 4 introduced short-circuit boolean jumps; version 5 stores integer jump targets; version 6 adds toggle/color declarations; version 7 adds function metadata, call instructions, and return instructions; version 8 adds list values and list manipulation instructions; version 9 adds list sort/reverse/unique; version 10 adds string utilities; version 11 adds dictionaries and sets; version 12 adds stack and queue operations; version 20 adds bounded memory-library commands. Older files are upgraded in memory when loaded.

Not yet implemented in bytecode:
- Closures, function aliases, anonymous function values, and functions used directly as expression operands.
- Map/filter operations, modules, and the full standard-library command surface.
- Numeric arrays and the full standard-library command surface.
- File/network/database/process libraries, UI/graphics, and platform-specific APIs.
- Project connect/module loading, async tasks, and debugger breakpoints.

Unsupported instructions fail during compilation with a source-line diagnostic. They are never silently translated back into source-line execution. The existing TRG interpreter remains the compatibility path for programs that use features outside bytecode.

## Bytecode format

The file begins with the eight-byte `TRGBYTE1` signature, followed by a little-endian format version and instruction count. Version 3 added the variable-slot table and a slot index per variable instruction. Version 4 added short-circuit jump opcodes. Version 5 added a numeric jump destination per instruction. Each instruction retains its opcode, source line, length-prefixed UTF-8 operand, and IEEE-754 64-bit numeric field. The reader validates the signature, version, instruction count, opcode range, slot indices, jump destinations, operand lengths, truncation, and trailing data.

Version 7 stores function entry points, parameter slots, and local-frame slots. Version 8 adds typed list values and list operations; version 9 adds list algorithms; version 10 adds string utility instructions; version 11 adds dictionary/set instructions; version 12 adds stack/queue instructions. Versions 13–19 add type inspection, assertions, data operations, and numeric precision helpers. Version 20 adds the bounded memory command instruction. The format contains no native pointers, compiler-specific object layouts, or platform API handles. The same bytecode is intended to run on any platform with a compatible TRGVM implementation. The Android native library builds that same VM source and exposes its C API through JNI. Android Studio's Compile Bytecode and Run Bytecode actions compile the current editor buffer to a cache-local `.trgb` file and execute it through the native VM. The Android JNI runtime supplies the VM input callback through Studio's native prompt dialog, so `ask` works in both the CLI and Android Studio. Native UI/graphics and other host libraries remain outside this VM subset.

## Tests

- Windows: `build-portable-vm.bat` (builds and runs `tests/vm/run-tests.bat`).
- Linux: `bash build-portable-vm.sh` (builds and runs `tests/vm/run-tests.sh`).
- The suite covers C11 header compatibility, typed declarations, direct assignment, core expressions, control flow, recursive function frames, list and string operations, dictionary/set/stack/queue operations, input/output callbacks, non-finite numeric rejection, and unsupported/undeclared-command diagnostics.

Bytecode v20 is still a deliberately bounded executable language subset, not a claim that every existing TRG command or library has been migrated. The next migration stages are closure capture and function aliases, map/filter operations, runtime host interfaces for existing libraries, and then the UI/platform backends. The public `TRG-VM.h` embedding header is valid C11 and C++ and exposes C-linkage functions for compilation, execution, input callbacks, and output callbacks. Host applications can include it from C or C++ and link against the VM implementation. Input callbacks receive an explicit writable-buffer capacity; the VM reserves and enforces a final NUL terminator. Output callbacks receive a UTF-8 byte pointer and explicit length, so GUI hosts do not need to redirect global standard output. Numeric conversions reject NaN and infinity, and diagnostics for multiline strings retain the opening source line. Do not remove the legacy interpreter until the full regression suite passes against the VM.

## Differential compatibility suite

The differential harness runs the same deterministic .trg fixture through the main interpreter and TRGVM, compares stdout byte-for-byte, and checks exit status. VM compile-time unsupported-feature diagnostics are tracked separately from runtime/output mismatches. Each run regenerates the repository-root vm-todo.txt report.

Configure TRG_INTERPRETER as an executable adapter. The adapter receives the source path as its only argument, reads program input from stdin, writes program output to stdout, diagnostics to stderr, and returns the program exit code. This adapter boundary avoids assuming that the main interpreter's desktop/mobile launcher is a headless command-line runner.

Run after building TRGVM:

~~~sh
TRG_INTERPRETER=/absolute/path/to/interpreter-adapter bash tests/vm/differential/run.sh
~~~

Add deterministic source paths to tests/vm/differential/cases.txt. Start with core-language fixtures; add standard-library fixtures only after the core suite is clean. A clean run requires zero mismatches and zero unsupported fixtures. The existing VM-only regression suite does not establish full interpreter compatibility.

- Memory variants: `variant_write HANDLE TYPE VALUE`, `variant_read HANDLE -> RESULT`, and `variant_type HANDLE -> RESULT`; tagged values preserve exact integer words through 256 bits.

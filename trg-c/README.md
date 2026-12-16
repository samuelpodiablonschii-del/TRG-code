# TRG-C migration

This is the portable C11 implementation being developed alongside the existing C++ runtime. The C implementation is not yet a production replacement. The existing interpreter and TRGVM remain the compatibility references until C feature parity and regression testing are demonstrated.

## Current C implementation

### Runtime foundation
- Pluggable allocation callbacks and checked size arithmetic.
- Resettable, alignment-aware arena allocator with overflow checks.
- Owned, length-aware byte strings with allocator-aware growth and safe self-appends.
- Tagged values for nil, booleans, numbers, word strings and RGBA colors.
- Structured diagnostics with source, line, column, category and message.
- Portable binary file read/write helpers.

### Frontend
- UTF-8 byte-span lexer with source locations, comments, strings, numbers, identifiers, punctuation and operators.
- Arena-owned expression and statement ASTs.
- Expression precedence, unary/grouped expressions, member access, calls and list initializer sequences.
- Structural parsing for declarations, assignments, conditionals, loops, functions/lambdas, returns, imports, try/catch and generic library/UI commands.
- Error recovery across malformed balanced blocks.

### Bytecode core
- C11 compiler and stack-based bytecode interpreter.
- var, num, word, bool/boolean, toggle, color, list and dataframe declarations; assignment; numeric/string/boolean/color/list/dictionary/set/dataframe values and expressions.
- Typed defaults: num starts at zero, word at an empty word, bool/toggle at false, and var remains dynamically typed. Numeric values are reclassified after each calculation and assignment: whole values are classified as int or long long based on range, values representable with six significant decimal digits use float, and values needing more precision use double. Near-integer floating-point residue is normalized before classification. `type_of` reports the selected numeric kind for num variables. Word initializers accept unquoted multi-word text.
- Declared-variable checking, duplicate declaration diagnostics and runtime type enforcement for typed variables.
- Arithmetic, sqrt, comparisons, textual and symbolic and/or, and short-circuit boolean evaluation.
- say (including unquoted text), callback-backed ask, bounded `wait 5ms`/`wait 1s`, set, increase, decrease, stop/exit, if/else if/else, loop/while/repeat/for-each, break and continue.
- Named `define`/`lambda` functions, positional typed parameters, return values, recursive and forward calls, calls inside expressions, function aliases, local variable frames and `->` result assignment. Top-level lambdas can capture and update global variables.
- `code` variables and `run`/`execute` dynamic source compilation, with shared global variables, typed write-back checks and a nested-execution depth limit.
- `struct` declarations with typed fields/defaults, `new` instances, dotted member reads and writes backed by dictionaries; `register`/`register_add` and the built-in `manual` module.
- Memory-backed `add (ui)` pixel buffers with bounded dimensions, address/row lookup, pixel read/write, fill, line, clear, visibility state and optional host `present_pixel_buffer` rendering callback. Drawing coordinates, dimensions, and colours may be supplied as literals or variables; numeric variables are rounded to the nearest pixel coordinate.
- List literals, append, indexed get, insert, pop, length, reverse, sort, unique, for-each, `map` and `filter`.
- Stack push/pop/peek and queue enqueue/dequeue/peek using list-backed storage.
- String interpolation (`${name}`), `format`, fixed-decimal `format_number`, trim, contains, index_of, substring, replace, split, join, starts_with, ends_with and count_text.
- Math commands: sin, cos, tan, sqrt, round, abs, floor, ceil, min, max, clamp and distance, plus `add_numbers`, `subtract_numbers`, `multiply_numbers`, `divide_numbers`, `square_root`, `round_number`, `absolute_number`, `minimum`, `maximum` and `distance_between` aliases.
- File operations: `file read/write/append/exists/delete/copy/move/size/list/is_directory/mkdir/rmdir`, with a 64 MiB per-file read limit, streaming copy, and project-root path confinement that rejects traversal and resolved symlink/reparse escapes.
- Built-in `add (regex)` text pattern module: portable matching/search/replacement with anchors, wildcard characters, character classes, escaped digit/word/space classes and `*`, `+`, `?` quantifiers; bounded backtracking prevents unbounded matching work. Grouping and alternation are not part of this initial subset.
- Built-in `add (ai)` CPU neural-network module: dense networks with 2–6 layers, sigmoid activations, binary training examples, backpropagation, prediction, classification, training-set evaluation, and portable versioned model save/load. Training and model sizes have explicit resource limits.
- Async HTTP request lifecycle: `add (network)`, `http_get_async URL REQUEST`, `http_result REQUEST RESPONSE STATUS`, `http_forget REQUEST`; malformed URLs complete with an error state, while valid HTTP transport is delegated to the embedding host's `execute_command` callback. The standalone CLI does not bundle a socket/HTTP transport.
- Persistent database tables: `add (database)`, `database open/save`, `table create/count`, `row add/get/update/delete`, `record add` and comparison-based `query`; `.trgdb` files use a bounded, versioned binary format and project-root path confinement.
- CSV dataframes: `data load/rows/columns/mean/median/std/sum/min/max/aggregate/filter/sort/unique/group/join/pivot/head/drop/rename/show/save`; grouped aggregate supports sum, mean, min, max and count; data unique returns sorted semicolon-delimited values; unique/group/aggregate and pivot operations are capped at 10,000 source rows to bound grouping work; pivot tables group one row column and one column column over a numeric value column; filters support numeric/text comparisons and contains. quoted CSV fields, numeric statistics, filtering, stable sorting, grouping, unique-column extraction, inner joins and CSV export. Text commands also accept `find`, `find_position` and `replace_text` aliases.
- Dictionary create/set/get/remove/has/count, dotted keys and nested values; set create/add/has/count commands.
- `try`/`catch` for runtime errors, `throw`, cumulative `error_count`, `type_of`, `exists`, `debug VARIABLE`, and script-level `test begin/assert/equal/summary`; function returns and control-flow jumps unwind active try scopes.
- A 10-million-instruction execution budget to stop accidental infinite loops.
- Non-finite numeric results are rejected.
- Unsupported statements fail explicitly rather than being silently ignored.

### Source-file modules

A quoted `add` path or `import "path.trg" as alias` loads a source module from inside the project directory. Module code runs with the importer and can update shared global variables. `add` requires the importer to declare module globals in advance; `import` discovers and declares them during compilation. The optional import alias creates a dictionary containing the module's exported global values. Exported functions are parsed but are not yet callable through the alias.

~~~trg
num shared_value
import "modules/settings.trg" as settings
say shared_value
~~~

The module file can assign shared_value. Source modules are sandboxed to the project root and may import other modules. Module files may contain function definitions and `export` declarations, but those functions are not yet callable from the importing program.

### Built-in binary module

The add (binary) module provides binary text conversion, hexadecimal, Base64, unsigned 32-bit bitwise operations, and non-cryptographic checksums.

~~~trg
add (binary)
binary to_bin 42 binary_text
binary from_bin 101010 number_again
binary to_hex "TRG" hex_text
binary from_hex "545247" decoded_text
binary base64_encode "Hello TRG" encoded
binary base64_decode encoded decoded
bit and 12 10 result
checksum crc32 "123456789" checksum
~~~

Binary integer conversions are limited to exact whole numbers up to 53 bits. Bitwise operations use unsigned 32-bit values. CRC32 and FNV-1a are checksums, not encryption or password-security functions. Hex/Base64 decoding is size-limited.

### Built-in compression module

The add (compression) module provides a text-safe run-length encoding format.

~~~trg
add (compression)
compress encode "aaabbbcccc" packed
compress decode packed restored
say packed / restored
~~~

Each run is encoded as a decimal count, a colon, and a two-digit hexadecimal byte, with commas between runs. Decoding is limited to 16 MiB per result.

### Built-in AI module

The add (ai) module is available without a host plugin in the C VM. It provides CPU dense neural networks with sigmoid activation and binary backpropagation training.

~~~trg
add (ai)
ai network gate 2;4;1
ai teach gate 0;0 0
ai teach gate 0;1 1
ai teach gate 1;0 1
ai teach gate 1;1 1
ai train gate 4000 0.4
toggle result
ai classify gate 1;0 result
say result
~~~

Commands:
- ai create MODEL INPUT_COUNT creates a single-layer logistic model.
- ai network MODEL INPUTS;HIDDEN...;1 creates a dense network with 2–6 layers and layer sizes from 1–64.
- ai teach MODEL INPUTS EXPECTED stores a binary training example.
- ai train MODEL EPOCHS [LEARNING_RATE] trains with backpropagation; the VM limits each run to 16 models, 10,000 examples per model, and a bounded training computation budget.
- ai predict MODEL INPUTS RESULT stores a probability; ai classify stores a boolean using a 0.5 threshold.
- ai evaluate MODEL ACCURACY_RESULT MSE_RESULT evaluates the stored examples.
- ai save MODEL FILE and ai load FILE MODEL save and restore versioned, little-endian model weights.

This is a compact CPU neural-network toolkit, not an LLM or a GPU framework.

### Command-line runner
Builds an experimental trg-c executable. It reads a .trg source file, compiles it with the C bytecode compiler, runs it, writes output to stdout, and uses stdin for ask.

Example:

```text
trg-c run program.trg
trg-c compile program.trg -o program.trgc
trg-c run program.trgc
trg-c build program.trg -o program.exe
trg-c program.trg
trg-c --version
```

The CLI reads `.trg` source and the C-specific `.trgc` bytecode format. The `build` command creates a standalone native launcher by copying the C runtime executable and appending the validated TRG source with a length-checked footer; the launcher runs the embedded source without requiring a separate `.trg` or `.trgc` file. On run, the source/bytecode file's containing directory becomes the project root for file, CSV and model operations. `.trgc` version 4 is versioned and portable (the reader remains backward-compatible with version 3) but is not yet compatible with the existing C++ `TRGBYTE1` `.trgb` format. The CLI does not ship platform libraries; imports and extension commands require host callbacks.

## Build and test

Windows (MinGW-w64):

```bat
build-trg-c-runtime.bat
```

Linux / SteamOS:

```sh
bash build-trg-c-runtime.sh
```

On GCC or Clang, enable AddressSanitizer and UndefinedBehaviorSanitizer:

```sh
TRG_SANITIZE=1 bash build-trg-c-runtime.sh
```

CMake:

```sh
cmake -S trg-c/runtime -B build/trg-c-runtime-cmake
cmake --build build/trg-c-runtime-cmake
ctest --test-dir build/trg-c-runtime-cmake --output-on-failure
```

CMake sanitizers can be enabled with -DTRG_ENABLE_SANITIZERS=ON.

The scripts and CMake define runtime, lexer, parser, VM and CLI build/test targets. The repository has not yet been built in this execution environment: the available GitHub connection can read and commit files, but the local container cannot resolve GitHub to clone the repository. Treat added tests as unverified until the build scripts have actually run on Windows and Linux.

## Migration status

Implemented in source, validation pending:
- Runtime foundation.
- Lexer and parser.
- Initial C bytecode compiler/VM and smoke tests.
- CLI runner and direct build integration.

Not yet implemented in the C VM:
- Nested lexical closures and anonymous function values; source-file modules currently share predeclared global values, but do not yet export functions or provide isolated namespaces.
- Multi-column dataframe aggregation, SQL integration and the wider standard library.
- Bundled platform libraries. Built-in `math`, `string`/`text`, `data`, `collections`, `files`, `database`, `regex`, `network` request-state, `ui`/`manual` pixel-buffer support, `ai`, `binary`, and `compression` imports are handled in the C VM, as are sandboxed `.trg` source-module imports; remaining `add (...)` libraries and generic UI/platform commands are dispatched through explicit host callbacks in `trg_vm_io`.
- A bundled HTTP/socket transport, process, Git, Windows, Android and other platform libraries; valid HTTP requests currently require a host transport callback. Richer file metadata and platform-specific file permissions also remain.
- Full UI widget/scene rendering, graphics windows, Studio/editor integration, Android JNI integration and ahead-of-time native code generation. The standalone `build` command packages a native VM launcher with embedded TRG source. The pixel-buffer API is implemented, but requires a host `present_pixel_buffer` callback to display frames.
- Cross-runtime `.trgb` compatibility with the existing C++ `TRGBYTE1` format.
- Differential testing against the C++ interpreter and TRGVM regression corpus.

See TRG-C-MIGRATION.md in the repository root for phase tracking. Do not remove the C++ implementation until the C implementation passes the complete compatibility suite.


### Android Full Compile game host

The TRG Android Full Compile adapter builds the portable C VM and its support modules into each ABI-specific `.so`, embeds the project's TRG source, and supplies a small Android game host. The game host supports `add (game)` commands for `pointer_x`, `pointer_y`, `touching`, `screen_width`, `screen_height`, and `delta_time`. The UI/manual pixel-buffer API can draw to the Android game surface. This is native runtime packaging, not full machine-code AOT for every TRG statement; the C VM's documented feature gaps still apply.

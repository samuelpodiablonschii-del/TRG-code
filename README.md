# TRG

## Android build and Info folder

On Termux or Linux, run:

```bash
cd ~/storage/shared/Download/TRG-code
bash build-trg.sh
```

The script builds the TRG Studio debug APK with the Android Gradle wrapper and copies the result to `TRG-Studio.apk` in the repository root. It also creates or refreshes the `Info/` folder with these four documentation files:

- `Info/manual.txt` — the complete TRG manual and interpreter reference.
- `Info/code.txt` — the synchronized C++ interpreter source copy.
- `dictionary.txt` — the canonical full language reference, library index, and editor vocabulary.
- `android-app/app/src/main/assets/dictionary.txt` — the identical copy bundled into TRG Studio for the mobile dictionary and autocomplete.
- `Info/README.txt` — a plain-text copy of this README.

The original documentation files remain in the repository root; the script copies them, rather than moving or deleting them. A successful build verifies that the APK and all four Info files exist and are non-empty. The first Gradle build may need internet access to download Gradle and Android dependencies. Use JDK 17 or newer and configure the Android SDK/NDK for your device.

`code.txt` is an exact, automatically synchronized copy of the latest C++ interpreter source in `TRG.cpp`.

Read [`manual.txt`](manual.txt) for the command dictionary, ordered TRG learning guide, syntax examples, and a complete copy of the C++ interpreter source. Read [`dictionary.txt`](dictionary.txt) for the full language reference, syntax glossary, library index, and editor vocabulary. See [`TRG-PLATFORM-ROADMAP.md`](TRG-PLATFORM-ROADMAP.md) for the cross-platform widget catalogue and the next data, AI, and language upgrades. Read [`TRG-SAFETY.md`](TRG-SAFETY.md) for the Rust-inspired memory-safety, ownership, borrow-checking, type-system, and concurrency plan, including a clear list of guarantees that are not implemented yet.

## Easy game library

Enable the beginner-friendly game syntax with `add (easy)`. It creates menu buttons, switches between screens, and sets up a draggable bouncing player and screen-edge walls using short declarative statements. See [the easy library guide](TRG-GAME-GUIDE.md) and [the runnable example](examples/game-menu-drag-launch.trg).

## Joke library

Enable the deliberately pointless command collection with `add (joke)`. Every joke command is standalone and takes no arguments. See [JOKE-LIBRARY.md](JOKE-LIBRARY.md) and [the runnable example](examples/joke-library.trg).

## Audio synthesis

TRG includes a native C++ audio-generation library, enabled with \`add (audio)\`. Audio sequences play directly through the native audio output when the program finishes; no WAV file is required. The engine synthesizes sine, square, triangle, sawtooth, and noise waveforms; musical notes and chords; and generated kick, snare, and hi-hat sounds.

Named sound variables save complete beat or melody patterns for reuse:

\`\`\`trg
add (audio)

sound clubBeat
audio bpm 112
audio wave triangle
audio volume 0.65
audio drum kick
audio drum hat
audio chord "C4,E4,G4" 1
audio drum snare
audio note A4 1
sound save

sound play clubBeat
\`\`\`

Use \`audio play\` to play the current sequence immediately, or \`audio render beat.wav\` when you explicitly want a WAV export. Playback uses Android AudioTrack, Windows waveOut, or SDL queued audio on Linux. See [the complete beat example](examples/audio-beats.trg) and [the command manual](manual.txt).

## Low-level memory library

The C++ interpreter and TRGVM include `add (memory)` for explicit byte allocations and resizing, pointer-style handles, offsets, typed reads/writes, copying, allocation-size inspection, and native-address reporting. Allocations are bounded and access is checked; handles do not permit arbitrary process-memory dereferencing. 64-bit integer reads/writes preserve every bit: the interpreter exposes `u64`/`i64` values as exact decimal words, and the VM does the same. Neither runtime converts those values through `double`. See [TRG-MEMORY-GUIDE.md](TRG-MEMORY-GUIDE.md). The experimental C VM and native AOT backend do not yet implement this library.

## Low-level manual pixel buffers

Use both `add (manual)` and `add (ui)` for a contiguous ARGB32 pixel buffer. The manual library exposes checked pixel indices and row offsets, direct pixel reads/writes, SIMD-accelerated fills, integer lines, filled circles, a compact 5x7 bitmap text rasterizer, overlap-safe rectangle copies, and equal-size buffer swapping for manual double buffering. The UI library presents the buffer in the native window and scales it with nearest-neighbour sampling. On Windows and Android, `pointer_pressed` and `pointer_released` expose pointer edge events alongside the held `pointer_down` state.

```trg
add (manual)
add (ui)

pixel_buffer create frame 320 180 #FF101018
pixel_buffer fill frame 0 0 320 180 #FF101018
pixel_buffer fill frame 20 20 80 40 #FFAA55FF
pixel_buffer line frame 0 0 319 179 #FFFFFFFF
pixel_buffer present frame 10 10 80 45
```

The C++ pixel kernels use AVX2 or SSE2 on supported x86 builds and ARM NEON on supported ARM builds; other targets use a portable fallback. The `copy` action validates both rectangles and handles overlapping copies like `memmove`. Circle and text drawing clip pixels to the buffer. `swap` exchanges equal-sized pixel arrays so scripts can render into a back buffer before presenting the front buffer. Row/address results are buffer-relative pixel offsets, not arbitrary native pointers. Run `tests/pixel_buffer/run-tests.sh` (or the `.bat` equivalent) for the standalone C++ kernel tests. See [examples/manual-pixel-buffer.trg](examples/manual-pixel-buffer.trg) and [examples/manual-ui-bounce-game.trg](examples/manual-ui-bounce-game.trg) for examples.

## Experimental TRG-C migration

The staged C rewrite is tracked in [TRG-C-MIGRATION.md](TRG-C-MIGRATION.md). Its C11 runtime foundation, lexer, parser, bytecode compiler/VM, and experimental command-line runner are under `trg-c/runtime`. The C VM currently supports a limited core subset (typed declarations, expressions, short-circuit logic, output/input callbacks, conditionals, and loops); it is not yet a replacement for the production C++ interpreter or the more complete C++ TRGVM.

Build the C runtime, frontend, VM, CLI, and smoke tests on Windows with `build-trg-c-runtime.bat`, or on Linux/SteamOS with `bash build-trg-c-runtime.sh`. The experimental runner is `trg-c run program.trg` after building. On supported GCC/Clang systems, set `TRG_SANITIZE=1` to enable AddressSanitizer and UndefinedBehaviorSanitizer. The migration document lists unsupported language features and remaining phases.

## Native 3D game engine (experimental)

The new C++17 engine foundation lives in [trg-game-engine](trg-game-engine/README.md). It provides C-compatible vector/quaternion/matrix math and a bounded fixed-step clock, with optional Jolt Physics 5.3 and raylib 5.5 backends. The raylib backend loads glTF/GLB models; the Jolt backend simulates 3D rigid bodies. Existing interpreter 2D physics and primitive 3D scene commands remain unchanged.

Run `build-game-engine.bat` on Windows or `bash build-game-engine.sh` on Linux/SteamOS to fetch Jolt and raylib, build the native backends, and run the math/API tests. For the dependency-free math-only build, use `cmake -S trg-game-engine -B build/trg-game-engine`, then `cmake --build build/trg-game-engine --config Release` and `ctest --test-dir build/trg-game-engine --output-on-failure`. This is an initial embeddable C ABI, not yet a set of TRG source commands: interpreter dispatch, TRGVM host integration, Studio autocomplete, Android packaging, custom lighting/instancing, and platform-specific validation remain follow-up work. See the engine guide for exact build options.

## Build and run

For the dependency-free console VM on Linux, run `bash build-portable-vm.sh`; on Windows, run `build-portable-vm.bat`. These build the TRGVM executable and run its regression tests without SDL or Qt. For the graphical Linux runtime and Studio, run `bash build-linux.sh`; it builds/tests TRGVM first, then builds the optional SDL2 desktop apps when SDL2 and SDL2_ttf development packages are installed. Install those packages with `sudo apt install build-essential pkg-config libsdl2-dev libsdl2-ttf-dev fonts-dejavu-core`. The graphical build creates `libtrg.so` and `trg-linux`; keep them together. Run a program with `./trg-linux program.trg`. For Steam Deck / SteamOS, use [`STEAMOS.md`](STEAMOS.md), run `./build-steamos.sh`, then `./install-steamos.sh` from Desktop Mode. This creates a native x86-64 ELF build and adds TRG Studio to the application menu and Desktop.

Linux graphical programs open a native SDL2 window. The renderer supports 2D blocks and circles, text, buttons with executable TRG bodies, pixel buffers, BMP sprites, resize handling, pointer variables, repeating tasks, and physics updates. Buttons run their existing TRG code in the interpreter. The Linux renderer is independent of the Win32 renderer.

Linux now includes a native TRG Studio source editor. Run `./trg-linux` or `./trg-linux --studio` to open it; use `./trg-linux edit path/to/file.trg` to open a source file directly. Studio provides a resizable dark-purple workspace, syntax-coloured source view with line numbers, keyboard editing, automatic indentation, clipboard shortcuts, undo/redo, open/save/save-as path prompts, an output panel, and F5 Run. A **2D Scene** toolbar action launches the built-in TRG 2D visual editor. Linux Studio supports F9 line breakpoints, F5 run/continue, F10 step over, F11 step into, Shift+F11 step out, and Ctrl+Space/Tab autocomplete. The runtime renderer draws TRG 3D boxes, spheres, and thin planes with rotation, face shading, depth ordering, and a ground grid; 3D objects render behind the 2D UI. Running code opens its SDL2 application preview; closing the preview returns to the editor. `.trg` files continue to launch as programs when double-clicked.

The Linux-only library is enabled with `add (linux)`. It provides `linux info RESULT`, `linux home RESULT`, `linux user RESULT`, `linux cwd RESULT`, `linux temp RESULT`, `linux exists PATH RESULT`, and `linux open PATH_OR_URL`.

To register the `.trg` extension for double-click launching, run `bash install-linux.sh` after building. This installs the runtime under `~/.local/lib/trg`, adds a `trg-linux` command under `~/.local/bin`, registers the `application/x-trg` MIME type, and associates `.trg` files with TRG, and adds **Edit in TRG Studio** to the file's desktop actions. A separate TRG Studio application launcher opens the editor without a terminal. The `.trg` default action opens a terminal so text programs and inline `ask` input remain usable; graphical programs also open their SDL2 window.

Run `build.bat` from the repository root to build the Windows desktop applications. It supports MinGW-w64 or MSVC from a Visual Studio Developer Command Prompt. It creates `Checker.exe`, `UI-app.exe`, `Console-app.exe`, and `TRG.exe` (the editor). The two app executables are compiled as separate UI and terminal launch modes.

Run `build-installer.bat` to build the applications and create `TRG-Installer.exe` in one step. The installer embeds Checker, both app executables, TRG Studio, the purple icon, README, and the interactive example. It installs under `C:\Program Files\TRG Code`, registers `.trg` files to open with `Checker.exe`, and adds **Edit in TRG** to the right-click menu. The Desktop shortcut opens TRG Studio; the example file is placed on the Desktop and launches through Checker. Existing Desktop files are preserved, and the installer does not download anything from the internet.

## Rule-driven source checker

Windows `Checker.exe` loads `checker.txt` from its installation directory (or, for portable use, beside the source file). It validates the rule file first and fails closed on unknown, duplicate, malformed, or unsupported rules. The initial rule set checks source readability, quoted strings, balanced parentheses/brackets, and the TRG no-curly-braces syntax rule. Optional `FORBID_COMMAND=name;name` entries reject listed top-level commands. A failed check prevents the program from launching. The installer embeds and installs `checker.txt` beside `Checker.exe`.

This is a deterministic preflight checker, not a complete TRG parser, formal proof system, or guarantee that arbitrary programs are bug-free. Passing means only that the configured checks passed; compiler/runtime errors and rules not yet implemented remain possible. Add a rule only when its semantics and enforcement are implemented together in `Checker.cpp`.

When a `.trg` file is opened, `Checker.exe` reads the source and selects the graphical app only when the program enables the UI library and contains actual UI display commands such as `text`, `button`, `block`, `image`, or 3D objects. Merely loading `add (ui)` or `add (all)` does not force a graphical window when the script creates no UI. Text-only programs run in `Console-app.exe` with terminal output and inline `ask` input. UI programs run in `UI-app.exe`; `ask` displays its prompt and input field in the terminal area without opening a separate popup. Program launches stay hidden while the runtime scans the source, then show the correct terminal or UI layout directly. Checker exits after launching the selected app. No background runtime or Windows startup task is installed.

The Windows desktop editor has **Open**, **Save**, **Run**, **Preview**, **New**, **Compile**, **Export .TRG**, **Dictionary**, **2D Editor**, and **3D Engine** buttons. The built-in visual editors are embedded in the TRG runtime, so opening them does not replace the current source tab or appear as a separate `.trg` document. The editor uses the purple TRG theme, a Consolas code editor, syntax highlighting for commands, strings, numbers, comments, and colours, automatic bracket pairing, and four-space block indentation. **Compile** saves the active source and packages the TRG runtime plus program into a standalone `.exe` beside it; this is an interpreter package, not native machine-code compilation. **Export .TRG** saves a copy of the current source as a TRG file. **Dictionary** opens a scrollable, selectable language reference. The output pane is a scrollable, selectable terminal that follows new output automatically; TRG `ask` prompts use its inline input field instead of a separate dialog.

The desktop **3D Engine** opens its embedded native workspace directly in TRG Studio. Its Roblox Studio-inspired desktop layout has a TRG Engine title bar and Home/Model/Terrain/View/Plugins tabs, a tool ribbon, left Explorer, central perspective viewport with an XYZ orientation gizmo, right Properties inspector, bottom Toolbox/Assets dock, and Output terminal. The ribbon provides Select, Move, Rotate, Scale, Part, Sphere, Camera, Spawn, Plane, Play preview, Stop, Save, and Load. Assets can be clicked or dragged into the viewport. Select objects in the Explorer or viewport; right-drag to orbit, use the mouse wheel to zoom, use **W/A/S/D** to move the camera, **Q/E** to move vertically, and the arrow keys to look around. Click a Properties row to edit the object's name, absolute position, rotation, size, material color, texture, or visibility. Right-click an object for rename, duplicate, delete, texture, focus, and transform actions. Scene files use the versioned `.trgscene` format. The renderer is a TRG-native primitive editor, not full Unity, Unreal, or Roblox Studio feature parity.

After installation, double-click a `.trg` file to open it with TRG. Before installation, drag a file onto the app or click **Open .trg**. TRG displays output and errors in its window and stays open until you close it. `ask` opens an input dialog. You can also run a file from a command prompt:

```text
TRG.exe hello.trg
```

Package a source file as a single-file executable:

```text
TRG.exe compile hello.trg
```

This creates `hello.exe`, which contains the TRG app and source program. It runs without a separate `.trg` file, but is an interpreter package rather than native machine-code compilation. Packaged apps use the purple TRG icon. Launching a `.trg` file or a compiled app that enables `add (ui)` opens a separate full-window TRG UI app with the editor, code pane, and terminal hidden. Programs without `add (ui)` open in a dedicated purple TRG Terminal window; the desktop editor's own Preview button remains available when you run a project from the editor.

Open `TRG-Example.trg` from your Desktop for a clickable tour. Each button explains the feature, shows the relevant code, and runs it; UI and animation examples appear in the display area.

`TRG-ComputationalEngine.trg` is a non-interactive, loop-heavy example that performs prime and perfect-number searches, generates Fibonacci numbers, approximates pi, applies Newton's square-root method, and calculates a harmonic sum.

## Interpreter performance and asynchronous networking

TRG precomputes matching block boundaries for each source body before execution. The same index now caches trimmed source lines and tokenized instructions, so normal execution reuses parsed tokens instead of tokenizing a line again every time a loop reaches it. Dynamic code variables are still expanded and tokenized at runtime. Code variables also support reusable multiline blocks: declare them with `code NAME = (` followed by TRG commands and a closing `)`, then invoke the variable name to execute the stored block in the caller's variable scope. Existing single-command code values remain supported. Function-local names, parameters, and for-each iterator names are also collected when a function is registered rather than rescanned on each call. These are optimizations to the legacy source interpreter, not native compilation. A separate TRGVM bytecode compiler/runtime is now available for the initial language subset; see TRG-VM.md for its coverage and limitations.

The data library and portable TRGVM now parse complete quoted CSV records, including embedded commas, escaped quotes, and multiline fields, with bounded field/row/column sizes and malformed-record checks. The larger runtime work is tracked in [TRG-ENGINE-ROADMAP.md](TRG-ENGINE-ROADMAP.md). It covers modules and namespaces, opt-in static type checking, contiguous numeric arrays, portable asynchronous networking, SQLite, platform abstraction, and a consistent Studio design system.

For network operations, the existing `http_get` and `http_post` commands remain synchronous for compatibility. Use `http_get_async` or `http_post_async` to queue a request on TRG's small worker pool without blocking the interpreter's UI/update thread:

```trg
add (network)
http_get_async "https://example.com" request
word response = ""
word status = pending

while status = pending (
    http_result request response status
    if status = pending (
        wait 5ms
    )
)

if status = complete (
    say response
)
http_forget request
```

The status returned by `http_result` is `pending`, `complete`, `error`, or `unknown`. Completed request entries can be released with `http_forget`.


## TRGVM portable bytecode runtime

TRG includes a separate C++17 bytecode compiler and virtual machine. Build on Windows with `build-portable-vm.bat` or on Linux/SteamOS with `bash build-portable-vm.sh`; each script builds the console runtime and runs the regression suite. Both the VM implementation and its public C11/C++ embedding header are independent of SDL, Win32, and Qt. Compile source with `TRGVM compile program.trg -o program.trgb`, then run the architecture-neutral `.trgb` file with `TRGVM run program.trgb`. The VM executes compiled instructions rather than tokenizing source lines during execution. Bytecode v5 supports declarations, expressions (including exponentiation and square root), output, assignment, conditionals, while and repeat loops, break/continue, and input. The public `TRG-VM.h` API provides C-linkage compile/run functions plus input and output callbacks for embedding from C or C++. User-defined functions, return values, and platform libraries remain to be migrated. Android Studio exposes Compile Bytecode and Run Bytecode actions, with `ask` routed through the same inline terminal input row as interpreted programs. Unsupported commands are rejected at compile time; the existing interpreter remains available for full-language programs while the VM migration continues. See [TRG-VM.md](TRG-VM.md) for the bytecode format, exact coverage, embedding API, and build/test instructions.

## Android app

The Android Studio project is in `android-app`. Install Android Studio with a JDK (17 or newer; the CI build uses Java 21) and these SDK components: Android SDK Platform 35, Build-Tools 36.0.0, NDK 28.2.13676358, and CMake 3.22.1. Then double-click `build-apk.bat` in the repository root. It detects common Android Studio JDK/SDK locations, checks the required SDK components, runs the Gradle wrapper, and opens File Explorer with the generated APK selected. The first build needs internet access to download Gradle and Android/Gradle dependencies. You can also build from PowerShell:

```text
cd android-app
gradlew.bat assembleDebug
```

The APK is written to `android-app\\app\\build\\outputs\\apk\\debug\\app-debug.apk`. TRG Studio's editor toolbar and file tabs are drawn by the C++ TRG UI renderer from `android-app\\app\\src\\main\\assets\\StudioChrome.trg` and use the reusable `add (style)` library. The toolbar provides menu/run, new, undo/redo, open/save, project, delete, format, theme, and breakpoint actions; file tabs are generated from the open-document list and support switching, closing, and long-press file actions. The workspace menu remains a TRG UI program in `StudioMenu.trg` / `StudioMenuMobile.trg`. The editor fills the main screen with line numbers. Choose **Run** from the menu to switch to a full-screen output view; reopen the same menu and choose **Back to code** to return. Android Java still hosts the native multiline code editor/IME, terminal text and `ask` input controls, status text, and operating-system integrations such as document pickers and lifecycle. It no longer constructs the Studio toolbar or file-tab visuals; those are TRG-rendered.

**Package .trgpack** saves the current source and a short readme in an importable archive. It is not a standalone native executable, an APK compiler, or machine-code compilation; open the package in TRG Studio to edit or run it. Android keyboard/controller controls and Windows-only features are not available in this mobile runtime.

### Android editor workspace

The mobile toolbar and workspace menu are TRG UI programs in `android-app/app/src/main/assets`:
- `StudioChrome.trg` defines the editor toolbar and shared visual styles used by the Android editor.
- `Studio.trg` and `StudioMobile.trg` are the compact landing/legacy toolbar layouts.
- `StudioMenu.trg` and `StudioMenuMobile.trg` define the workspace menus.
- Open-file tabs are generated as TRG UI at runtime and use the same style library.

The Android editor now focuses on source editing, running programs, importing/exporting files, packaging projects, full-screen previews, the command dictionary, settings, error explanations, and bytecode tools. The dedicated 2D and 3D visual editor screens and their Android launch buttons have been removed. This does not remove the TRG `ui` or `3d` libraries: programs can still create and render 2D UI objects and 3D scene objects in their own previews.

The Android command dictionary documents the optional button `name` and `label` properties and the new `background` widget. A background is a full-canvas UI layer at z -100 by default:

```trg
add (ui)
background name page_bg color #171222
text "Welcome" x 8 y 82 size 6 color #FFFFFF
```

The background defaults to opaque white, spans the full 100-by-100 UI canvas, and can accept optional `x`, `y`, `w`, `h`, `z`, `opacity`, and `name` properties. See `manual.txt` for the complete language reference and examples.

UI text labels can be declared inside `add (ui)`:

```text
text "TRG Studio" x 8 y 10 size 8 color #FFFFFF
```

### Orientation, screen dimensions, and automatic image sizing

TRG exposes the live window dimensions and orientation to every program. The values update when the desktop window is resized:

- `screen_width` and `screen_height` are the client-area dimensions in pixels.
- `orientation` (also `screen_orientation`) is `"landscape"`, `"portrait"`, or `"square"`.
- `landscape`, `portrait`, `is_landscape`, and `is_portrait` are boolean values.
- `aspect_ratio` is reduced automatically, such as `"16:9"`, `"3:4"`, or `"1:1"`; `aspect_width` and `aspect_height` are its numeric parts.

```text
if orientation = "landscape" (
    say "Landscape layout"
)
if portrait = true (
    say "Portrait layout"
)
say "Current ratio:" aspect_ratio
```

UI image coordinates and dimensions can be omitted and use automatic defaults. Images support optional `x`, `y`, `w`, and `h` properties. Set a dimension to `auto`, or omit it, to preserve the source image's intrinsic aspect ratio. For example, `w 5 h auto` fixes the width to five percent of the UI canvas and calculates the height from the image file's own ratio. With both dimensions automatic, the image is shown at its natural pixel size, scaled down only when needed to fit the canvas.

```text
add (ui)
image logo "assets/logo.png" x 5 y 5 w 5 h auto
```

Omitted block and button coordinates retain their default automatic positions and sizes; `auto` is accepted for their optional x/y/w/h properties as well.

## Learn TRG the easy way

TRG uses explicit variable types so each declaration has a clear value type.

Your first program:

```text
word name = "Sam"
num score = 10

say "Hello", name
say "Your score is", score

score = score + 5
say "New score:" score
```

That's the basics:
- `num`, `word`, `toggle`, `color`, and `list` declare typed values.
- `say` writes text and values to the output panel.
- `ask` asks the user a question and stores their answer.
- `if` checks something; `else` runs when it is not true.
- `while` repeats code while a condition is true.
- Use `(` and `)` around blocks.

A small interactive program:

```text
word name = "there"
ask "What is your name?" name

if name = "Sam" (
    say "Welcome back!"
)
else (
    say "Nice to meet you," name
)
```

You can still use the typed declarations (`num`, `word`, `toggle`, and `color`) and `say`. They work exactly as before. The shorter beginner syntax is just another way to write TRG.

## Language

Comments start with `//`. Variables receive defaults when declared without a value: `num` is `0`, `word` is `none`, `toggle` is `false`, and `color` is `#FFFFFFFF` (opaque white).

```text
num score
word player = "Alex"
toggle ready = true
color gray = #333333

say "Player:" player "Score:" score
ask "What is your name?" player
```

Colors accept `#RRGGBB`, `#RRGGBBAA`, `0xRRGGBB`, or `0xAARRGGBB`. For `#RRGGBBAA`, the final two digits are the alpha channel; the current RGB renderer treats colours as opaque.

### Blocks use parentheses

Every block uses `(` and `)`. Curly braces are not part of TRG and produce an error. Libraries apply to the whole file and do not take a block: prefer `use json` (the older `add (json)` spelling remains supported).

```text
if score > 0 (
    say "The score is positive"
)
else (
    say "The score is zero"
)

while score > 0 (
    score = score - 1
)

every 1s (
    say "tick"
)
```


### Command namespaces and assignment direction

Prefer these separate command families in new programs:

- `use LIBRARY` enables a standard library, for example `use math`, `use ui`, or `use database`.
- `global ( ... )` declares project-wide setup; `connect FILE.trg` joins a project file.
- `register_add NAME VALUE` performs manual register arithmetic.
- `row add|get|update|delete ...` works with database rows. `struct NAME ( ... )` declares a typed field container.
- Assign directly with `NAME = EXPRESSION`. There is no separate `set NAME = EXPRESSION` assignment form.

Legacy spellings (`add (library)`, `add global`, `add connect`, `add REGISTER VALUE`, `record NAME ( ... )`, and database `record` CRUD actions) remain accepted for older projects.
### TRG-native database

Full command reference: [DATABASE-GUIDE.md](DATABASE-GUIDE.md).

The `database` library uses TRG's own compact record store and `.trgdb` files. It is not SQL and does not require SQLite or a database server. New programs should use this syntax:

```trg
use database
database "game.trgdb"

table players name:word score:num active:toggle
store players name "Ari" score 120 active true
store players name "Bea" score 95 active false

find players where score >= 100 into winners
say "Matching players:" query_count

change players where name = "Bea" set score 110
sort players by score descending
count players into player_count
remove players where active = false

database save
```

Supported field types are `word`, `num`, `toggle`, and `color`. Numeric and toggle values are validated when stored or changed. `find` returns a list of matching row indexes and sets `query_count`. `change` and `remove` affect every matching row and expose `changed_count` or `removed_count`. `sort` uses numeric ordering when both values are numeric, otherwise text ordering.

The new `TRGDB2` format persists field types and remains able to read older `TRGDB1` files. Database paths are confined to the current project directory. Existing `table create`, `record`, and `row` commands remain available for older projects.

### Crypto, logging, and profiling

The built-in libraries also include:

```trg
add (crypto)
crypto sha256 "abc" digest
crypto hmac_sha256 secret "message" signature

word password = "correct horse battery staple"
crypto password_hash password stored_hash
crypto password_verify password stored_hash password_matches

crypto random_bytes 32 random_hex

use logging
log info "Application started"
log warn "A value was missing"
log error "The operation failed"

use profiler
profile start render_pass
// run the work being measured
profile stop render_pass elapsed_ms
say "Elapsed milliseconds:" elapsed_ms
```

- `crypto sha256 TEXT RESULT` calculates a SHA-256 digest; `crypto hmac_sha256 KEY TEXT RESULT` calculates an HMAC-SHA-256 message authentication code.
- `crypto password_hash PASSWORD RESULT` creates a salted PBKDF2-HMAC-SHA-256 password hash (600,000 iterations by default). The encoded result stores its algorithm, iteration count, salt, and derived hash.
- `crypto password_verify PASSWORD HASH RESULT` verifies a password and stores a `toggle` result. The comparison is constant-time for the derived hash.
- `crypto random_bytes COUNT RESULT` generates 1–64 random bytes and returns their hexadecimal encoding.
- Password hashes are for password storage; SHA-256 and HMAC are not substitutes for password hashing. Keep the encoded password hash private.
- `add (encrypt)` enables file encryption with Monocypher XChaCha20-Poly1305 authenticated encryption:
  ```trg
  add (encrypt)
  encrypt key "private.key"
  encrypt file "notes.txt" "notes.trge" "private.key"
  decrypt file "notes.trge" "notes-restored.txt" "private.key"
  ```
- The key command creates a random 256-bit key. Encrypted files contain a format marker, nonce, authentication tag, and ciphertext. Decryption rejects a wrong key or modified data. Keep key files separate, back them up securely, and never commit them to a public repository.
- `log info|warn|error|debug MESSAGE` appends a structured-level line to `trg.log` in the project directory.
- `profile start NAME` and `profile stop NAME RESULT` measure elapsed time in milliseconds using a monotonic clock.

Script assertions and the `test` runner commands are implemented directly in the runtime.

### Groups and defaults

A group's `default TYPE VALUE` setting applies only inside that group. Variables declared inside a group stay available afterward, and they are remembered as members of that group so `json` can serialize them. Variables in nested groups also belong to the outer group.

```text
group round (
    default num 10
    num score
    say score

    group inner (
        num bonus = 5
    )
)
```

### Conditions and expressions

Commands and function names are case-insensitive, while variable names are case-sensitive. Numeric expressions support parentheses, right-associative exponentiation with `^` (so `2 ^ 3 ^ 2` means `2 ^ (3 ^ 2)`), unary signs, and square roots with `sqrt(VALUE)`. Conditions use `=`, `!=`, `<`, `<=`, `>`, and `>=`; equality uses one `=`. Logical operators are `and`, `or`, and `not`. Parentheses group conditions, `and` binds more tightly than `or`, and quoted text is compared literally:

```text
num area = 3 * 3 ^ 2
num side = sqrt(area)
```

### Functions and return values

Define reusable functions with `define`. Parameters are local to each call, and declarations made inside a function do not leak into the caller. A function can return a typed value with `return`; capture it with `-> RESULT_VARIABLE`.

```text
define add_bonus amount (
    num private_value = 100
    return amount + 5
)

add_bonus 10 -> total
say "Total:", total
```

A function can also be called without capturing its result. Functions see program-level variables and their explicit parameters, not private locals belonging to the caller. A local declaration shadows a same-named global inside that function; a globally defined function called from inside it can still access the original global. Assignments to visible globals remain visible after the call. Runtime errors include the function call chain and call-site line numbers. Function calls are limited to 128 nested calls so runaway recursion cannot exhaust the native stack.

### Typed lists

Lists can contain numbers, text, toggles, other lists, and dictionaries. Values retrieved from a list keep their original type.

```text
list inventory = "key", 3, true
push inventory 12
get inventory 1 count
say "Count:", count

for each item in inventory (
    say item
)
```

Use `push LIST VALUE`, `get LIST INDEX VARIABLE`, `remove LIST INDEX`, `insert LIST INDEX VALUE`, and `pop LIST RESULT` to edit lists. `split` also creates a list, and `join` combines its values into text.

### Dictionaries

Dictionaries store typed values under text keys:

```text
dictionary player
dict_set player name "Sam"
dict_set player score 42
dict_get player score score
dict_has player name has_name
dict_count player entries
dict_keys player keys
dict_remove player name
```

The commands are `dict_set`, `dict_get`, `dict_has`, `dict_remove`, `dict_keys`, and `dict_count`. Dictionary values can be numbers, text, toggles, lists, or other dictionaries.

Use `wait 10s` or `wait 100ms` to pause. Durations are seconds by default; add `ms` for milliseconds.

`random MIN MAX RESULT` creates a random number. Whole-number bounds produce an integer; decimal bounds produce a decimal.

`every 1s ( ... )` and `every 100ms ( ... )` schedule a block to repeat at that interval while the program UI stays responsive. Use `stop` to end all scheduled work or `break` in a repeating block to remove that repeating task.

### Database

TRG includes a portable embedded database engine. It needs no external server or database package and stores data in a compact project-local `.trgdb` file. Tables have named columns and records; values are stored as text so a program can choose its own types. Changes are saved automatically, with an explicit save command available too.

```text
use database
database open "game.trgdb"
table create players name score level
row add players name "Alex" score 120 level 3
row add players name "Jordan" score 95 level 2
row get players 0 name player_name
say "First player:" player_name
query players score >= 100 winners
say "Matching rows:" query_count
row update players 0 score 150
row delete players 1
database save
```

Commands:
- `database open FILE`, `database save`, `database close`, `database tables`
- `table create NAME COLUMN...`, `table delete NAME`, `table count NAME RESULT`
- `row add TABLE FIELD VALUE...`, `row get TABLE INDEX FIELD RESULT`
- `row update TABLE INDEX FIELD VALUE`, `row delete TABLE INDEX` (legacy `record` CRUD spelling is also accepted)
- `query TABLE FIELD OP VALUE RESULT` where OP is `=`, `!=`, `>`, `<`, `>=`, or `<=`
- SQL-like query: `sql select from TABLE where FIELD OP VALUE into RESULT`

Query results are a list of matching row indexes; `query_count` contains the number of matches. Database files are restricted to the current TRG project folder. This is TRG's own embedded engine, not a drop-in implementation of SQLite, Oracle SQL, Firebase, or a network database server. Cloud sync and remote backends can be added as optional adapters.

### Records

`struct` declares a beginner-friendly field container. `record` and `class` remain accepted as compatibility aliases when followed by a declaration block; `new` creates a named instance. Database rows use the separate `row` command. Fields can be read or updated with dot notation:

```text
struct Player (
    word name = "Alex"
    num score = 0
)

new Player hero
hero.score = 10
say hero.name "has" hero.score "points"
```

These are simple field containers; they do not yet define methods or inheritance.

### Lists and strings

String helpers include `upper VALUE RESULT`, `lower VALUE RESULT`, `trim VALUE RESULT`, `length VALUE RESULT`, `contains VALUE SEARCH RESULT`, `index_of VALUE SEARCH RESULT`, `replace VALUE SEARCH REPLACEMENT RESULT`, and `substring VALUE START LENGTH RESULT`. `index_of` returns `-1` when the text is not found. `split VALUE DELIMITER RESULT` converts text into a list.

Lists store text values and use indexes that start at zero. `push` adds to the end, `insert` adds at an index, `get` reads an item, `remove` deletes an item, `pop` removes the last item and stores it in a variable, and `join` combines a list into text:

```text
list names = "Alex", "Sam"
push names "Taylor"
insert names 1 "Jordan"
get names 1 selected
index_of selected "or" found_at
pop names last_name
join names ", " all_names
split "red|green|blue" "|" colors
trim "  hello  " clean_text
substring "TRG language" 0 3 prefix
say selected found_at last_name all_names
```

## Libraries

### Additional domain libraries

Twenty-five focused libraries are available, each with one core command:

| Library | Command | Purpose |
|---|---|---|
| `geometry` | `geometry_distance X1 Y1 X2 Y2 RESULT` | 2D point distance |
| `color` | `color_hex_valid HEX RESULT` | Validate 6- or 8-digit hexadecimal colors |
| `datetime` | `datetime_is_leap_year YEAR RESULT` | Gregorian leap-year check |
| `validation` | `validation_ipv4 ADDRESS RESULT` | Validate dotted-decimal IPv4 addresses |
| `encoding` | `encoding_hex_encode TEXT RESULT` | Encode text as hexadecimal |
| `uuid` | `uuid_is_valid TEXT RESULT` | Validate UUID text |
| `xml` | `xml_escape TEXT RESULT` | Escape XML-sensitive characters |
| `yaml` | `yaml_quote TEXT RESULT` | Quote a YAML scalar safely |
| `checksum` | `checksum_fnv1a TEXT RESULT` | Calculate a 32-bit FNV-1a checksum |
| `csv` | `csv_field_count CSV_RECORD RESULT` | Count fields in a CSV record |
| `hashing` | `hashing_fnv1a TEXT RESULT` | Stable 64-bit FNV-1a hash |
| `randomx` | `randomx_int MIN MAX RESULT` | Generate an inclusive random integer |
| `collections` | `collections_chunk_count ITEM_COUNT CHUNK_SIZE RESULT` | Calculate fixed-size chunk count |
| `vector3` | `vector3_dot AX AY AZ BX BY BZ RESULT` | 3D vector dot product |
| `formatting` | `formatting_bytes BYTE_COUNT RESULT` | Format byte counts using IEC units |
| `matrix` | `matrix_transpose MATRIX ROWS COLUMNS RESULT` | Transpose a numeric matrix (`;` rows, `,` columns) |
| `signal` | `signal_smooth NUMBERS WINDOW RESULT` | Trailing moving average |
| `textsearch` | `textsearch_distance TEXT_A TEXT_B RESULT` | Levenshtein edit distance |
| `datecalc` | `datecalc_days_between DATE_A DATE_B RESULT` | Difference between ISO dates |
| `unitsx` | `unitsx_convert VALUE FROM_UNIT TO_UNIT RESULT` | Convert supported length, mass, and temperature units |
| `graph` | `graph_degree EDGES NODE RESULT` | Count neighbours in a comma-separated edge list |
| `statisticsx` | `statisticsx_percentile NUMBERS PERCENTILE RESULT` | Interpolated percentile |
| `sortx` | `sortx_numeric NUMBERS RESULT` | Sort comma-separated numbers |
| `simulation` | `simulation_euler_step POSITION VELOCITY ACCELERATION DT NEW_POSITION NEW_VELOCITY` | Constant-acceleration simulation step |
| `algebra` | `algebra_quadratic_roots A B C ROOT_1 ROOT_2` | Solve a quadratic with real roots |

Enable one with `add (geometry)` or `use geometry`. All 25 focused libraries are included in `add (all)`. Each command validates its inputs and writes its result to the final variable argument.


Libraries are file-wide. Put `add (...)` anywhere in the file and every line in that file can use it. Do not put a block after a library line.

```text
add (files)
add (json)
add (all)
```

### Files library

The files library works in the desktop runtime and in the Android app. On desktop, paths are relative to the TRG project folder. On Android, the native runtime sets the project folder to TRG Studio's private app storage, so scripts can read and write their own project files without requesting broad storage access. Use Studio's Import/Export document actions to bring files into or out of that app folder. Paths are kept inside the project folder.

\`\`\`text
add (files)
create_directory "data"
write_file "data/notes.txt" "Hello from TRG"
append_file "data/notes.txt" "Another line"
read_file "data/notes.txt" contents
file_exists "data/notes.txt" exists
file_size "data/notes.txt" bytes
list_files "data" names
copy_file "data/notes.txt" "data/backup.txt"
rename_file "data/backup.txt" "saved.txt"
move_file "data/saved.txt" "saved.txt"
delete_file "saved.txt"
\`\`\`

Available additions are \`create_directory\` (also \`make_directory\`), \`copy_file\`, \`move_file\`, \`rename_file\`, \`list_files\`, and \`file_size\`. \`list_files\` returns newline-separated entry names in a text variable. File writes create missing parent folders automatically.

### Windows library

The Windows library is available only in the Windows desktop runtime. It launches apps through the Windows Shell; it does not run shell command strings or silently elevate privileges. URLs are restricted to HTTP and HTTPS, and file/folder paths are restricted to the current TRG project folder.

\`\`\`text
add (windows)
windows open "notepad"
windows run "notepad.exe" "notes.txt"
windows open_file "data/notes.txt"
windows open_folder "data"
windows open_url "https://example.com"
windows info computer_name machine
windows info user_name account
windows info windows_dir windows_folder
windows info temp_dir temporary_folder
say machine account
\`\`\`

The \`windows open\` and \`windows run\` actions launch a named application or executable with optional arguments. \`open_file\` opens a project file in its registered application; \`open_folder\` opens a project folder in Explorer; \`open_url\` opens a web address; and \`info\` reads one of the listed environment values. The library reports an unsupported-platform error on Android and other non-Windows runtimes.


`add (all)` enables every built-in library, including `json`, `math`, `ai`, `binary`, `memory`, `regex`, `compression`, `time`, `convert`, `stats`, `units`, `style`, and `3d`. Everyday text and number commands such as `find`, `replace_text`, `add_numbers`, and `square_root` work without adding a library.

The PowerShell, Raspberry, and accessibility libraries are also registered:

```text
add (powershell)
powershell get_date current_date

add (raspberry)
pin_mode 15 output
digital_write 15 high
digital_read 14 button_state

add (accessibility)
popup "Hello from TRG"
tap 500 300
open_app "Calculator"
autoclick 500 300 interval 100ms
stop_autoclick
```

Command style:
- PowerShell commands keep the `powershell` prefix because they invoke a separate shell.
- Raspberry commands do not repeat `raspberry` on every line. Use direct commands such as `pin_mode`, `digital_write`, and `analog_read`.
- Accessibility commands do not repeat `accessibility`. Use direct commands such as `popup`, `tap`, `swipe`, `open_app`, and `autoclick`.

**Implementation status:** the Windows PowerShell library now provides bounded, read-only system and project queries. Raspberry and accessibility remain registered extension points; only commands with an implemented platform backend should be treated as available. The Windows library and expanded files library are implemented in the native runtime.


### Time and conversion

`add (time)` reads the current local date/time or Unix timestamp. `add (convert)` converts simple values between number, text, and boolean types.

```text
add (time)
time year current_year
time month current_month
time day current_day
time hour current_hour
time unix timestamp

add (convert)
convert number "42.5" amount
convert text amount label
convert bool "yes" enabled
```

### Statistics

`add (stats)` calculates common statistics from a numeric list. The list must contain only values that can be read as numbers.

```text
list scores = 10, 20, 30, 40
add (stats)
stats sum scores total
stats average scores average_score
stats median scores middle_score
stats min scores lowest
stats max scores highest
stats range scores spread
```

### Unit conversions

`add (units)` converts common temperature, distance, and mass units. The result is stored as a number.

```text
add (units)
units c_to_f 20 fahrenheit
units km_to_mi 10 miles
units m_to_ft 5 feet
units kg_to_lb 2 pounds
```

Supported conversions: `c_to_f`, `f_to_c`, `km_to_mi`, `mi_to_km`, `m_to_ft`, `ft_to_m`, `kg_to_lb`, and `lb_to_kg`.
### Math

`add (math)` enables beginner-friendly math commands. Angles for `sin`, `cos`, and `tan` are in radians.

```text
add (math)
math sin 0 result
math sqrt 81 root
math min 5 10 smaller
math max 5 10 larger
math clamp 15 0 10 limited
math distance 0 0 3 4 distance_value
math round 2.6 nearest
```

Supported operations: `sin`, `cos`, `tan`, `abs`, `floor`, `ceil`, `round`, `sqrt`, `min`, `max`, `clamp`, and `distance`.
### Plain-English commands

You do not need to know terms like *regular expression* to do common text jobs. These commands work directly:

```text
find "Hello there" "there" found
find_position "Hello there" "there" place
replace_text "Hello there" "there" "TRG" updated
count_text "one fish two fish" "fish" how_many
starts_with "TRG language" "TRG" begins
ends_with "TRG language" "language" ends

add_numbers 5 3 total
subtract_numbers 5 3 difference
multiply_numbers 5 3 product
divide_numbers 10 2 answer
square_root 81 root
round_number 2.6 rounded
absolute_number -12 positive
minimum 5 3 smaller
maximum 5 3 bigger
distance_between 0 0 3 4 distance
```

- `find` gives `true` if the text is there, otherwise `false`.
- `find_position` gives the starting character number, or `-1` if it is missing.
- `replace_text` changes every matching part of the text.
- `count_text` counts matching parts that do not overlap.
- `starts_with` and `ends_with` check the beginning and end.
- The number commands do the operation named by their command. Division by zero is reported as an error.

These are built-in commands; you do not need to add a library first. Advanced `regex` and `math` commands remain available too.

### Binary and bitwise tools

TRG includes byte conversion, encoding, bitwise operations, and checksums without extra packages.

```text
add (binary)

binary to_bin 42 binary_text
binary from_bin 101010 number_again
binary to_hex "TRG" hex_text
binary from_hex "545247" decoded_text
binary base64_encode "Hello TRG" encoded
binary base64_decode "SGVsbG8gVFJH" decoded

bit and 12 10 bit_result
bit xor 12 10 xor_result
bit shift_left 3 2 shifted
bit not 0 inverted

checksum crc32 "123456789" crc
checksum fnv1a "TRG" fingerprint
```

- `binary to_bin VALUE RESULT` and `from_bin` convert unsigned whole numbers (up to 53 bits) to/from binary text.
- `to_hex` and `from_hex` convert text bytes to/from hexadecimal.
- `base64_encode` and `base64_decode` handle Base64 text.
- `bit and|or|xor|not|shift_left|shift_right` perform unsigned 32-bit operations.
- `checksum crc32|fnv1a TEXT RESULT` calculates a non-cryptographic checksum/hash. These are **not encryption or password-security functions**.

### Regular expressions

`add (regex)` enables pattern matching, search, and replacement using C++ ECMAScript regular expressions.

```text
add (regex)
regex match "TRG language" "^TRG" starts_with_trg
regex search "version 4.2" "[0-9]+\\.[0-9]+" version_position
regex replace "TRG language" "language" "runtime" updated
```

### Compression

`add (compression)` enables a built-in run-length encoding (RLE) format. It is useful for learning and repeated data; it is not a general-purpose replacement for ZIP, zlib, or LZMA.

```text
add (compression)
compress encode "aaabbbcccc" packed
compress decode packed restored
```

RLE output is text-safe and stores each run as a count plus a hexadecimal byte. Decoding is limited to 16 MiB per result.

### AI and machine learning

`add (ai)` combines CPU dense networks, differentiable tensors, HBL neural simulations, neuroscience profiles, and a local language-model toolkit.

**HBL neural simulation** supports named neurons, weighted directed connections, synchronous propagation steps, per-neuron activation thresholds and bias, activation decay, Hebbian learning, state inspection, network statistics, connection removal, neuron removal, and reset. Neuroscience profiles can modulate the learning rate. Their chemical values are normalized simulation parameters, not measurements of real human brain chemistry.

**Local language-model tools** support whitespace tokenization, training-corpus ingestion, configurable context order (1–5), longest-context backoff, temperature sampling, top-k filtering, next-token prediction, multi-token generation, vocabulary inspection, model statistics, and clearing a model. The current backend is a bounded variable-order n-gram model. It is useful for experimenting with token prediction and generation, but it is **not a transformer LLM** and does not claim large-scale language-model training.

```trg
add (ai)

ai hbl create brain
ai hbl neuron brain input 0.5
ai hbl neuron brain concept 0.4
ai hbl connect brain input concept 0.7
ai hbl stimulate brain input 1
ai hbl step brain 3
ai hbl threshold brain concept 0.45
ai hbl bias brain concept 0.1
ai hbl decay brain 0.15
ai hbl learn brain 0.05
ai hbl state brain concept activation
ai hbl activate brain concept is_active
ai hbl stats brain brain_stats

ai neuro preset focus_state focus
ai neuro bind focus_state brain
ai neuro get focus_state dopamine dopamine_level

ai llm create tiny_text 3
ai llm configure tiny_text temperature 0.8
ai llm configure tiny_text top_k 8
ai llm teach tiny_text "hello there hello world hello there"
ai llm train tiny_text
ai llm predict tiny_text "hello there" next_token
ai llm generate tiny_text "hello there" 8 generated_text
ai llm tokenize tiny_text "hello there" token_list
ai llm vocab tiny_text vocabulary
ai llm stats tiny_text model_stats
```

HBL operations include `create`, `neuron`, `connect`, `disconnect`, `remove`, `set`, `bias`, `threshold`, `stimulate`, `step`, `decay`, `learn`, `activate`, `state`, `stats`, and `reset`.

LLM operations include `create`, `configure`, `teach`, `train`, `predict`, `generate`, `tokenize`, `vocab`, `stats`, and `clear`. Configure `order` from 1–5, `temperature` from 0.1–5, and `top_k` from 0–128 (0 disables the candidate limit).

## Web, media, and low-level libraries

TRG Web is a simple, responsive website builder. Use short commands such as `page`, `text`, `row`, `card`, and `button`; the library supplies the layout, styling, mobile sizing, focus states, and reduced-motion behaviour automatically. The older `web_*` commands remain available.

**Simple syntax**

```text
add (web)

page "TRG Studio"
theme dark
description "A website built with TRG."

navbar "TRG" "https://TRG-official.vercel.app"
badge "NEW"
hero "Build something better"
text "Create polished websites with very little code."

row
  card "Fast" "Quick development."
  card "Simple" "Easy syntax."

button "Get started"
link "Visit TRG" "https://TRG-official.vercel.app"
input "username" "Enter your username"

note "Your project is ready."
quote "Make useful things."
bullet "Responsive layouts"
progress 75
accent "#A855F7"
divider
footer "Built with TRG."
show
```

Rows close automatically when another row starts or when `show` runs. The default row has two columns and becomes a single column on small screens. No HTML, CSS, or JavaScript is needed for ordinary pages.

**Simple commands**
- `page TITLE`: create a page.
- `title TEXT` / `heading TEXT`: add a heading.
- `text TEXT` / `paragraph TEXT`: add paragraph text.
- `theme dark|light`: choose a built-in theme.
- `row [1-4]`: start an automatically closed responsive row.
- `card TITLE [TEXT]`: add a card.
- `hero TEXT`, `section TITLE`, `footer TEXT`: add page sections.
- `navbar LABEL URL`, `link LABEL URL`: add navigation links.
- `button LABEL [MESSAGE]`, `input NAME PLACEHOLDER`: add controls.
- `badge TEXT`, `note TEXT`, `quote TEXT`, `bullet TEXT`: add content components.
- `progress 0-100`: show a progress bar.
- `accent COLOR`, `background COLOR`: change colours.
- `description TEXT`: set the page description metadata.
- `image PROJECT_FILE`, `video PROJECT_FILE`: embed local project media.
- `divider`, `spacer HEIGHT`: add spacing.
- `style SELECTOR PROPERTY VALUE`: apply a validated CSS rule.
- `show`: open the page.

The original `web_page`, `web_text`, `web_heading`, `web_button`, `web_image`, `web_color`, and extended `web_*` commands remain supported for compatibility.

`play_audio FILE`, `show_image FILE`, and `play_video FILE` open supported media from the project folder.

`add (manual)` is the language's basic low-level/register mode; it is built into the TRG runtime, not a separate library. It supports named registers plus `move`, `register_add`, `subtract`, `multiply`, and `divide`. The old `add REGISTER VALUE` form remains accepted, but `register_add` avoids colliding with library selection. It is not a full assembler: it does not currently provide arbitrary CPU instructions, machine-code output, or an "ultra assembly" mode.

```text
add (manual)

register counter num
move counter 5
register_add counter 2
subtract counter 1
say counter
```

Windows UI blocks use percentages of the TRG window's canvas for position and size. The output panel remains available below the canvas.

Native UI text inputs can assign their entered text directly to a TRG variable with the `set` property. The variable is populated when the user submits the input: If the variable already has a value, that value is used as the input's initial text unless an explicit `value` property overrides it.

```trg
add (ui)
input set your_name label "Your name" placeholder "Enter your name" x 40 y 90 w 20 h 8
button label "Show name" x 40 y 78 w 20 h 7 (
    say your_name
)
```

```text
add (ui)

block z 1 x 0 y 0 h 100 w 100 color gray edges round name style
sprite portrait "portrait.png" x 40 y 20 w 20 h 30

add (animation)

animate style x +10 y +10 fps 60 time 2s
```

The name declared on a block, button, or sprite is a handle you can use on later lines. For example, `style y +10` moves the named UI item down by 10 percentage points; `style x 25` sets its x position. Use `edges round` or `edges square` on blocks and buttons. A sprite file must be in the project folder; Android users can import the image into TRG Studio first.

### Easy library

Enable the beginner-friendly game syntax with `add (easy)`. The library creates the menu, screens, draggable player, physics, and edge walls automatically.

```trg
add (easy)

play button bottom middle click = show game
shop button middle left click = show shop

game = show player launch where player drag

player bounce off wall
wall = edges
```

- Play opens the game screen; Shop opens the shop screen.
- Drag and release the player to launch it.
- The player bounces off the screen-edge walls.

See [TRG-GAME-GUIDE.md](TRG-GAME-GUIDE.md) and [the runnable example](examples/game-menu-drag-launch.trg).

### Physics

`add (physics)` adds reusable 2D physics bodies to named TRG UI blocks, sprites, and buttons. Physics coordinates use the same percentage-based canvas units as the UI. Gravity, drag, and bounce are configurable per body.

```text
add (ui)
add (physics)

block x 10 y 10 w 5 h 5 color #44AAFF shape circle name ball
block x 0 y 90 w 100 h 5 color #888888 name floor
block x 0 y 0 w 5 h 100 color #888888 name left_wall
block x 95 y 0 w 5 h 100 color #888888 name right_wall

physics body ball
physics solid floor
physics solid left_wall
physics solid right_wall
physics velocity ball 35 -10
physics gravity ball 0
physics bounce ball 1

every 16ms (
    physics step 0.016
)
```

Constraints now include distance joints, one-way ropes, and damped springs:
- `physics joint NAME BODY_A BODY_B [LENGTH]`
- `physics rope NAME BODY_A BODY_B [MAX_LENGTH]`
- `physics spring NAME BODY_A BODY_B LENGTH STIFFNESS DAMPING`
- `physics constraint_remove NAME`

Physics narrow-phase collision now follows rendered circles, triangles, pentagons, hexagons, stars, and rotated rectangles instead of relying only on rectangular bounds.

Commands:
- `physics body OBJECT` registers a moving body.
- `physics solid OBJECT` registers a stationary collider that reflects moving bodies.
- `physics trigger OBJECT` registers a non-solid overlap target. Triggers never bounce bodies; use `watch_collision` to react when a body overlaps one.
- `physics velocity BODY VX VY` sets velocity in canvas units per second.
- `physics gravity BODY VALUE` sets vertical acceleration; zero means no gravity.
- `physics drag BODY VALUE` applies exponential velocity damping; zero means no drag.
- `physics bounce BODY VALUE` sets the restitution multiplier. `1` keeps speed, values below `1` reduce bounce speed, and values above `1` increase it.
- `physics step SECONDS` advances all dynamic bodies by up to 0.1 seconds. Put it in an `every` block for continuous simulation.
- `physics position BODY X Y` teleports a registered body to a canvas position.
- `physics freeze BODY` stops a dynamic body and suspends its movement until unfrozen.
- `physics unfreeze BODY` resumes a frozen body; set its velocity separately to launch it again.
- `physics drag_launch BODY MAX_SPEED` waits for a pointer drag that starts inside the body, then launches it in the direction of the drag when released. The speed is proportional to the start-to-release distance (`distance × 4` canvas units/second), capped by `MAX_SPEED`. A longer pull gives a stronger launch; pulling right/up launches right/up. This works with desktop mouse and Android touch, without requiring `add (controls)`.
- Add `(controls)` only if the program also needs to read `pointer_x`, `pointer_y`, and `pointer_down` directly. These are 0–100 canvas coordinates and `press`/`released` states.

Example:

```trg
add (ui)
add (physics)

block ball x 40 y 40 w 8 h 8 color #44AAFF shape circle
physics body ball
physics drag_launch ball 65

every 16ms (
    physics step 0.016
)
```

Drag from inside the ball and release: the displacement vector determines launch direction and power. Use `physics reset ball` to arm another one-shot launch.
- `physics reset BODY` stops the body and resets its one-shot drag-launch state for another attempt.
- `physics remove OBJECT` unregisters an object.

The first version resolves axis-aligned rectangle collisions against registered solid bodies. It does not yet include rotated-shape collision, frictional contact, joints, or continuous collision detection for very fast objects. For accurate results, use small fixed steps (for example, 0.016 seconds).

### Reusable UI styles

`add (style)` enables named, reusable visual styles for UI blocks, buttons, and text. Define a style with the short form `style NAME ( ... )`; the older `style name NAME ( ... )` spelling remains supported. Apply a style to an existing object with `style apply OBJECT NAME`, or create a style-backed button with `button style NAME`.

```trg
add (ui)
add (style)

style action-style
(
    label "Run"
    x 10
    y 10
    w 35
    h 12
    background #7043BE
    text #FFFFFF
    radius 7
    opacity 1
    font sans
    size 0.4
    bold true
)

button style action-style (
    say "Started"
)

block name panel x 10 y 30 w 40 h 20 color #FFFFFF
style apply panel action-style
```

A style-backed button takes its label and appearance from the style when those properties are present. Its stable name is derived from the style name (hyphens become underscores); an explicit `name NAME` property can override it. A style may omit its label. Direct buttons may omit both `name` and `label`; omitted names are generated as `button_1`, `button_2`, and so on, and an omitted label creates an unlabeled button. Explicit button properties override matching style properties.

Supported style properties are `label`, `x`, `y`, `w`, `h`, `background`/`color`, `text`/`text_color`/`font-color`, `glow COLOR [INTENSITY]`, `radius`, `opacity`, `font`, `size`/`font-size`, `bold`/`text-bold`, and `align`/`text-align`. Blocks use background, geometry, glow, radius, and opacity. Buttons also support label, geometry, text colour, font, text size, and bold. Text labels support position, text colour, font, size, bold, alignment, and opacity. Glow is currently rendered on blocks.

### Editing 2D UI objects

After `add (ui)`, TRG can create and edit objects at runtime. Coordinates and sizes use the same 0–100 canvas units as the UI library.

**2D coordinate origin:** the bottom-left corner is `x 0 y 0`. X increases to the right and Y increases upwards. For blocks, buttons, sprites, and pixel-buffer displays, `x/y` identifies the object's bottom-left corner; `w` and `h` extend right and up. Text `y` identifies its baseline, measured upwards from the bottom. Pointer input and `pointer_y` use the same bottom-left coordinate system. The desktop, Android, and web renderers convert this to their native screen coordinates automatically. Three-dimensional objects already use a conventional Y-up world axis. Pixel-buffer pixel indices remain image-row coordinates (top row first), because they address raw image memory.

```text
add (ui)

ui create block panel x 10 y 15 w 30 h 20 color #8B5CF6 shape square z 5
ui duplicate panel panel_copy
ui move panel_copy 5 0
ui resize panel_copy 2 2
ui color panel_copy #22C55E
ui shape panel_copy circle
ui rename panel_copy green_circle
ui delete panel
```

Supported operations are `ui create block`, `ui duplicate` (or `ui copy`), `ui rename`, `ui move`, `ui resize`, `ui color`, `ui shape`, and `ui delete`. A new object name can be `auto`; the generated name is returned in `last_ui_object`. The current shape choices are square, circle, triangle, pentagon, hexagon, and star.


### Manual ARGB32 pixel buffers

Pixel buffers are a low-level drawing feature. They are unlocked only when a program enables **both** `add (ui)` and `add (manual)`. Each buffer stores contiguous 32-bit pixels as `uint32_t` values in **ARGB32** order (`0xAARRGGBB`), similar to the memory returned by `QImage::bits()` for `QImage::Format_ARGB32`.

```trg
use ui
use manual

pixel_buffer create frame 320 180 #FF101018

// A linear index is exactly y * width + x.
num x = 12
num y = 8
num offset = y * 320 + x
pixel_buffer write frame offset 0xFFFF40A0

// Coordinate access is a readable shortcut for the same address math.
pixel_buffer set frame 13 8 #FF40C0FF
pixel_buffer get frame 13 8 pixel_value

// Direct rectangle fill and integer line drawing.
pixel_buffer fill frame 20 20 40 24 #FF7043BE
pixel_buffer line frame 0 0 319 179 #FFFFFFFF

// Display the whole buffer in this UI rectangle (coordinates are percentages).
pixel_buffer present frame 0 0 100 100
```

Available operations are `create`, `clear`, `write`, `read`, `set`, `get`, `address`, `row`, `fill`, `line`, `circle`, `text`, `copy`, `swap`, `present`, `show`, `hide`, and `remove`. `circle` fills a clipped circle. `text` rasterizes uppercase A–Z, digits, spaces, and periods with a 5x7 bitmap font at an integer scale. `swap` exchanges the pixel arrays of two same-sized buffers. `write` and `read` use a linear pixel index just like `pixels[index]`; calculate an address with `y * width + x`, or use `address`/`row` to obtain it. `get` and `set` use x/y coordinates. Read results are numeric ARGB32 values. `#RRGGBB` is treated as opaque, `#AARRGGBB` preserves alpha, and `0xAARRGGBB` or a decimal integer is used as the raw 32-bit value.

A scene can allocate up to 262,144 pixels across all its buffers (1 MiB of raw pixel storage). Each dimension is limited to 2,048. Pixel buffers render in the desktop UI and Android preview. This is a safe indexed interface to contiguous `uint32_t` storage, not an unrestricted native pointer or arbitrary memory access.

### 3D primitives

The general-purpose `add (3d)` library creates reusable scene objects in world coordinates. Rotation values are degrees; move and rotate values are increments, while scale is a positive multiplier.

```text
add (ui)
add (3d)

3d box platform x 0 y -2 z 0 w 8 h 0.5 d 5 color #8B5CF6
3d sphere ball x 0 y 1 z 0 size 1.5 color #22C55E
3d duplicate platform platform_copy
3d move ball 0 0.5 0
3d rotate platform 0 15 0
3d scale platform_copy 1.2
3d color ball #3B82F6
3d rename ball player_ball
3d delete platform_copy
```

The initial primitive set is box and sphere. Use `3d scale NAME FACTOR` for uniform scaling or `3d scale NAME X Y Z` for independent axis factors. The mobile Studio editor uses a perspective-style grid and axis gizmo, supports model selection and dragging, one-finger camera orbit, two-finger orbit and pinch zoom, inspector transforms and colour changes, and project-relative scene save/load. It remains a lightweight primitive renderer: arbitrary imported meshes, a shader pipeline, and full 3D physics are not implemented.

For simple games, `add (collision)` enables automatic rectangle overlap checks and movement helpers. `watch_collision A B hit` keeps `hit` updated every scheduled tick, `collides A B hit` checks immediately, and `move_ui player x +1 y 0` moves a named item:

```text
add (ui)

block x 0 y 40 w 10 h 10 color #44AAFF name player
block x 30 y 40 w 10 h 10 color #FF4444 name wall

add (collision)

watch_collision player wall hit
every 100ms (
    move_ui player x +1 y 0
    if hit = true (
        move_ui player x -1 y 0
    )
)
```

UI buttons run their code when clicked:

```text
add (ui)

button name greet label "Say hello" x 10 y 10 w 30 h 12 color #7043BE opacity 0.8 (
    say "Hello from a button"
)
```

Button names and labels are optional. If `name` is omitted, TRG generates a unique name; if `label` is omitted, the button has no visible text. Style-backed buttons derive their default name from the style name and use its label only when one is defined. Buttons and text support simple properties with CSS-like aliases:

```trg
add (ui)

button name start label "Start" x 10 y 10 w 35 h 12 background #7043BE font_color #FFFFFF font sans font_size 0.4 bold true rounding round opacity 1 (
    say "Started"
)

text heading "Welcome" x 10 y 30 size 6 font_color #FFFFFF font serif align center bold true opacity 1
```

- `background COLOR`: button fill colour (alias for `color`).
- `font_color COLOR`: button label or text colour (alias for `text_color` on buttons and `color` on text).
- `font sans|serif|mono`: typeface.
- `font_size NUMBER`: button label size (greater than 0 and at most 1); text size uses the existing 0 to 100 scale.
- `bold true|false`: bold text.
- `rounding round|square`: button corners (alias for `edges`).
- `text_align left|center|right`: text alignment (alias for `align`).
- `opacity 0..1`: transparency.

The `background` widget creates a full-canvas background layer (z -100 by default). Its default colour is opaque white; specify `color` to change it. Optional `x`, `y`, `w`, `h`, `z`, `opacity`, and `name` properties are supported:

```trg
add (ui)
background name page_bg color #171222
text "Welcome" x 8 y 82 size 6 color #FFFFFF
```

You can change styles after creation with `start font_color #FFE080` or `start background #30243F`. Both desktop and Android previews use the shared TRG style properties.

Button activation is routed through the shared UI event dispatcher before the button body runs. Inside that body, these TRG variables describe the click:

- `ui_event_widget`: activated widget name.
- `ui_event_type`: event name (`click` for current native button support).
- `ui_event_value` and `ui_event_previous_value`: current and previous values (empty for button clicks).
- `ui_event_key`: keyboard key when supplied by the backend.
- `ui_event_sequence`: increasing event sequence number.

The shared C++ contract also validates change, submit, selection, focus, open/close, drag, and keyboard events. Change validation rejects invalid checkbox/switch values and stores accepted aliases canonically as true/false, rejects non-finite or out-of-range number/slider values, and reversed or out-of-range range-slider pairs; option-backed dropdown, combobox, segmented-control, radio-group, and tab selections must match a declared option. These checks are in the shared contract and regression suite; native text fields, sliders, menus, and other non-button controls are still awaiting renderer integration. See [TRG-PLATFORM-ROADMAP.md](TRG-PLATFORM-ROADMAP.md) for remaining platform work.

`add (controls)` declares keyboard, pointer, touch, and controller inputs. Keyboard variables use `press`/`released` states; Windows reads the desktop keyboard, Linux reads SDL keyboard state, and Android accepts hardware-keyboard events. Android also maps gamepad buttons and analogue axes. Windows reads the first XInput controller. Controller buttons include `controller_a/b/x/y`, bumpers, triggers, stick clicks, start/back, and the D-pad. Stick axes are normalised to -1..1 with a configurable radial deadzone; trigger axes and stick magnitudes are 0..1. `controller_connected` reports controller availability on Windows and Android. Android exposes `mobile_touch_count`, `mobile_tap`, `mobile_hold`, swipe directions, and gamepad `mobile_button_1..8` states. Android-only gesture variables remain `unavailable` on desktop.

Use `controls deadzone VALUE` to adjust the stick deadzone (0..0.8; default 0.18):

```trg
add (controls)
controls deadzone 0.12

if controller_connected = press (
    if controller_a = press (
        say "A pressed"
    )
)
if controller_left_stick_magnitude > 0.2 (
    say controller_left_stick_x / controller_left_stick_y
)
```

```text
add (controls)

toggle was_pressed = false
while true (
    if key_x = press (
        if was_pressed = false (
            say "X was pressed"
            was_pressed = true
        )
    )
    else (
        was_pressed = false
    )
    if key_escape = press (
        break
    )
)
```


## Repository hygiene

Generated Windows executables, DLLs, object/resource files, Android Gradle caches, CMake intermediates, APKs, and machine-specific `local.properties` are ignored by Git. Build them locally with the scripts above or the Gradle wrapper; do not commit generated outputs.


## TRG test runner

Run the language regression suite from the repository root:

```sh
g++ -std=c++17 -O2 tests/run-tests.cpp -o trg-tests && ./trg-tests
```

The native C++17 runner builds a separate console-mode test executable from `TRG.cpp`, runs each marked regression script, checks its expected output markers, and fails if a script reports an interpreter error. It also builds and runs the standalone C++ contract tests. It is also run automatically by the **TRG language regression tests** GitHub Actions workflow on changes to the interpreter or tests. The test executable is kept in `.test-build/` and is not the desktop application.


## Android library

Use `add (android)` in Android TRG Studio to enable the JNI-backed Android library.

```trg
add (android)
android_apps
android_installed "com.example.app" installed
if installed (
    android_open "com.example.app"
)
android_notification "TRG" "Program started"
android_popup "TRG" "Hello from Android"
android_text "Message from TRG"
android_device device
android_battery battery
say device
say "Battery:" battery
```

Commands: `android_apps`, `android_installed PACKAGE RESULT`, `android_open PACKAGE`, `android_uninstall PACKAGE`, `android_install`, `android_settings PACKAGE`, `android_manage PACKAGE`, `android_notification TITLE MESSAGE`, `android_popup TITLE MESSAGE`, `android_text MESSAGE`, `android_monitor`, `android_foreground RESULT`, `android_events RESULT`, `android_device RESULT`, `android_battery RESULT`, and `android_close` / `android_terminate` (closes TRG Studio itself).

App installation and removal always use Android's system picker, installer, or uninstaller and require user confirmation. `android_monitor` opens Usage Access settings; foreground history and recent events are available only after the user grants that special access. Ordinary Android apps cannot silently force-stop other apps or inject touches into unrelated apps. App discovery is limited to launcher-visible packages.

## Android ads and in-app purchases

TRG's Android runtime includes a provider-based advertising API and Google Play Billing integration. Enable both with `add (monetization)`, or enable them separately with `add (ads)` and `add (purchase)`.

```trg
add (monetization)

ads provider admob
ads initialize
ads banner "YOUR_BANNER_UNIT_ID"

word rewarded = ""
ads rewarded "YOUR_REWARDED_UNIT_ID" rewarded
say "Reward result:" rewarded

purchase initialize
word details = ""
purchase details "premium_unlock" inapp details
say details

word purchase_result = ""
purchase buy "premium_unlock" inapp purchase_result
say purchase_result

word owned = ""
purchase restore owned
say owned

ads hide
```

**Ad providers:** `ads provider admob` selects the built-in Google Mobile Ads adapter. The Java runtime exposes the `TrgMonetization.AdProvider` interface and `MainActivity.registerTrgAdProvider(...)` hook so additional network SDKs can be integrated as adapters. Mediation networks still require their own compatible SDK dependencies and adapter implementation; there is no single SDK that automatically supports every ad network. Banner, interstitial, and rewarded formats are supported by the built-in adapter. Add an `ads privacy` action to the app's privacy/settings screen so users can reopen the UMP privacy options form when required.

**Privacy defaults:** the built-in AdMob adapter updates UMP consent information and defaults to under-age-of-consent treatment plus a G-rated content cap. The under-age flag prevents UMP from requesting consent; ad requests are made only when the SDK reports they are allowed. The `ads privacy` command exposes the privacy-options form when required. Additional provider adapters must preserve the same age, consent, and content-rating restrictions. Use age-appropriate inventory and follow the relevant privacy and app-store rules. The manifest currently contains Google's sample AdMob application ID for development; replace it with the app's own ID before release. Use Google's official test ad-unit IDs during development, and never click live ads in your own app.

**Purchases:** the integration uses Google Play Billing for one-time products (`inapp`) and subscriptions (`subs`). Product IDs must exist in the app's Play Console catalogue. `purchase buy` reports `purchased_unverified` for a completed device-side purchase; this is deliberately not an entitlement grant. Send the returned token from `purchase token PRODUCT_ID RESULT` to a secure backend and verify it with Google Play before unlocking content. Only then acknowledge a non-consumable/subscription purchase with `purchase acknowledge`, or consume a verified consumable with `purchase consume`. `purchase restore` checks currently owned products; it does not prove server-side validity. Test purchases with Play's test environment, not real customer transactions.

The Android monetization bridge is not available in desktop or Linux builds. Build the Android app with the repository's Gradle wrapper to include the Mobile Ads SDK 25.5.0, UMP 4.0.0, and Play Billing 9.2.1. See `examples/android-monetization.trg` for a complete source example.

### Mobile run preview

The Studio toolbar is now inside the editor screen and disappears when a program runs. The run screen renders only the program's actual TRG UI (if it creates UI elements) and its text output; it does not draw the editor toolbar or a duplicate IDE surface.


### Data-science grouping and joins

The `add (data)` library also supports `data group DATASET COLUMN RESULT` for category counts and `data join LEFT RIGHT LEFT_KEY RIGHT_KEY RESULT` for inner joins. Joins keep the left dataset's columns, omit the duplicate right key, and suffix colliding right-side column names with `_right`.

### Input prompts

`ask "Prompt text" DESTINATION_VARIABLE` displays the quoted prompt and stores the answer in the destination variable. Example: `ask "Your name?" name`.


## Git and GitHub automation

Enable use git in a TRG program to run real Git operations in the project directory: init, clone, status, stage, commit, push, pull, fetch, branches, logs, diffs, and remotes. Pull-request commands use the GitHub CLI (gh), which must be installed and authenticated separately (gh auth login). TRG does not collect or store GitHub passwords or tokens. See the Git and GitHub library section in manual.txt for the full command list.

## Batch-style build automation

Enable use batch to launch native programs without writing .bat syntax or echo commands. For example, TRG can invoke MinGW, Gradle, CMake, or an existing Windows .bat/.cmd script. Output is captured in batch_output, and batch_exit_code can be checked with normal TRG if blocks. batch cwd selects a working directory and batch reset returns to the project directory. Child processes run with the current user's permissions. Windows batch scripts are Windows-only; other targets use their native process APIs and installed tools.

## Standalone C++ interpreter

The full Windows build also creates `TRG-interpreter.exe`. This console-first interpreter target excludes the bundled `EditorSources.h` and Linux Studio editor assets, and uses function/data section garbage collection so unreachable IDE-only code is discarded from the interpreter executable and runs `.trg` files without launching TRG Studio. Build it directly with `build-interpreter.bat`.

Every button declaration must provide an explicit stable `name` and visible `label`, for example `button name launch label "Launch"`. Missing names and labels are errors; the runtime does not generate them. Buttons use the purple default fill and white text unless overridden. Reusable styles use `style my-style ( ... )`; the older `style name my-style` spelling remains accepted.


### Declarative UI layouts

TRG supports shared horizontal, vertical, grid, and absolute layout declarations. Give a named container a layout, then attach child UI objects with `parent`:

```trg
add (ui)
block name panel x 5 y 5 w 90 h 90 color "#21152F"
layout panel mode vertical gap 2 padding 4 align stretch
button name first label "First action" parent panel w 80 h 12 (
    say "First action selected."
)
```

The same computed geometry feeds the native render data and shared hit testing. See `examples/ui-layout.trg` and the “Shared C++ UI layout engine” section in `manual.txt`. Run `tests/run-ui-contract.bat` (Windows) or `tests/run-ui-contract.sh` (Linux) to run the C++ UI contract and layout regression tests.


## PowerShell and system libraries

The PowerShell library is implemented in the Windows C++ interpreter. It runs bounded, read-only PowerShell queries through the native process adapter and captures their output into TRG variables. It does not accept arbitrary PowerShell scripts or shell command strings.

```trg
add (powershell)

word ps_version = ""
word ps_os = ""
word process_list = ""
word service_list = ""
toggle project_file_exists = false

powershell version ps_version
powershell os ps_os
powershell processes process_list
powershell services service_list
powershell exists "main.trg" project_file_exists

say ps_version
say ps_os
say process_list
say service_list
say project_file_exists
```

Supported no-argument queries are `version`, `date`, `uptime`, `os`, `computer`, `memory`, `drives`, `network`, `processes`, and `services`. Named lookups use `powershell process NAME RESULT` and `powershell service NAME RESULT`; names are restricted to letters, numbers, dot, underscore and hyphen. Process and service listings are capped at 100 entries, named lookups at 20, network interfaces and drives at 32, and directory listings at 200. `exists` and `list` accept only paths inside the current TRG project folder. Absolute paths and paths that escape through parent components or symlinks are rejected. All PowerShell scripts are generated internally from a fixed query allowlist; TRG source cannot pass arbitrary scripts, flags, or command text to PowerShell. PowerShell must be installed and available as `powershell.exe`. The library is Windows-only.

Example:

```trg
add (powershell)
word computer = ""
word memory = ""
word drives = ""
word uptime = ""
powershell computer computer
powershell memory memory
powershell drives drives
powershell uptime uptime
say computer
say memory
say drives
say uptime
```

The new cross-platform `system` library provides host metadata without launching a shell:

```trg
add (system)

word platform = ""
word architecture = ""
word working_folder = ""
word home_folder = ""
word temporary_folder = ""
word account = ""

system info platform
system arch architecture
system cwd working_folder
system home home_folder
system temp temporary_folder
system user account

say platform
say architecture
say working_folder
```

Both libraries are available through `add (all)`. The C++ interpreter remains the compatibility runtime; the experimental C VM still requires host callbacks for platform libraries.


On Windows, run `tests/powershell_system.trg` with `TRG-interpreter.exe` to smoke-test the PowerShell and cross-platform system libraries. The fixture exercises PowerShell version/OS/process/service queries, project-contained path checks and listing, plus system metadata.

### Squishy physics

Enable collision-driven squash and stretch on a named UI block after registering it as a physics body. The collider keeps its original size; only the rendered shape deforms, then springs back smoothly.

```trg
add (ui)
add (physics)

block jelly x 20 y 20 w 20 h 20 color #A855F7
physics body jelly
squishy jelly true
squish jelly 0.5
squish-speed jelly 8
squish-bounce jelly 0.4
```

- `squishy NAME true|false` enables or disables the effect.
- `squish NAME 0..1` controls collision deformation strength.
- `squish-speed NAME VALUE` controls spring recovery speed (0..40, excluding zero).
- `squish-bounce NAME 0..1` controls perpendicular stretch.

Physics now caches collider bounds per step and uses an X-axis broadphase before exact overlap checks. Animation durations accept seconds (`2s`), milliseconds (`250ms`), minutes (`1m`), and bare seconds; duration is independent of the requested render FPS.

### Pointer aiming, line drawing, and stretch transforms

Create a named native art object, then aim it from a fixed anchor to the live pointer. A line object draws directly between the two points. Other art objects rotate toward the pointer and stretch along their local X axis. Put the command in an `every` loop so it tracks mouse or touch movement continuously.

```trg
add (ui)
add (art)

art beam line color #A65BFF
art arm square x 20 y 20 w 8 h 3 color #55CCFF
every 16ms (
    aim beam from x 10 y 50 to pointer
    aim arm from x 20 y 20 to pointer
)
```

The anchor is the line's start point and the current pointer is its endpoint. Line objects follow both endpoints; other art objects rotate and scale toward the pointer. Pointer input is available on desktop and Android touch.

### UI curves

Draw a quadratic curve with a compact endpoint-and-bend command:

```trg
add (ui)
curve from x 10 y 20 to x 90 y 20 bend 30 color #A65BFF z 5 w 2
```

The curve is drawn from the first point to the second; positive bend curves upward. `color`, `z`, and `w` are optional.

### Art scene property animation

The C++ scene API supports property tracks through `Scene::animateProperty(name, Animation)`.
Tracks interpolate position, dimensions, rotation, scale, opacity, radius, stroke width,
font size, fill colour and stroke colour. Easing supports `linear`, `ease-in`,
`ease-out` and `ease-in-out`; tracks can repeat, alternate, delay or run indefinitely.
Colour values use CSS `#RRGGBB` or `#RRGGBBAA` notation.


HBL networks also support offline consolidation and diagnostics: `ai hbl sleep MODEL [CYCLES]` gently consolidates existing correlated synapses while residual activations decay; `ai hbl evaluate MODEL RESULT` reports a bounded network-health heuristic plus activity, saturation, connectivity, and tick statistics. The health value is a structural diagnostic, not a measure of task accuracy.


### Starter extension libraries

The first extension release adds 20 imports. Each has two starter commands. File metadata commands only access files inside the active TRG project folder. These starter APIs do not claim to provide hardware capture or background services: camera and microphone commands inspect media files, speech commands count text, and notifications currently write a notification event to the TRG output. Clipboard access is implemented for Windows and desktop Linux; other runtimes report that it is unavailable.

| Import | Commands |
|---|---|
| `add (video)` | `video_exists PATH RESULT`, `video_size PATH RESULT` |
| `add (camera)` | `camera_photo_exists PATH RESULT`, `camera_photo_size PATH RESULT` |
| `add (speech)` | `speech_word_count TEXT RESULT`, `speech_character_count TEXT RESULT` |
| `add (midi)` | `midi_note_number C4 RESULT`, `midi_note_name 60 RESULT` |
| `add (microphone)` | `microphone_file_exists PATH RESULT`, `microphone_file_size PATH RESULT` |
| `add (bluetooth)` | `bluetooth_address_valid ADDRESS RESULT`, `bluetooth_name_valid NAME RESULT` |
| `add (gps)` | `gps_valid_coordinate LAT LON RESULT`, `gps_distance LAT1 LON1 LAT2 LON2 RESULT` |
| `add (sensors)` | `sensor_clamp VALUE MIN MAX RESULT`, `sensor_in_range VALUE MIN MAX RESULT` |
| `add (maps)` | `map_distance LAT1 LON1 LAT2 LON2 RESULT`, `map_url LAT LON RESULT` |
| `add (pdf)` | `pdf_exists PATH RESULT`, `pdf_size PATH RESULT` |
| `add (email)` | `email_valid ADDRESS RESULT`, `email_domain ADDRESS RESULT` |
| `add (websocket)` | `websocket_valid_url URL RESULT`, `websocket_message_size TEXT RESULT` |
| `add (server)` | `server_safe_path PATH RESULT`, `server_join_path BASE CHILD RESULT` |
| `add (image)` | `image_exists PATH RESULT`, `image_size PATH RESULT` |
| `add (spreadsheet)` | `spreadsheet_rows CSV_PATH RESULT`, `spreadsheet_columns CSV_PATH RESULT` |
| `add (markdown)` | `markdown_heading TEXT LEVEL RESULT`, `markdown_escape TEXT RESULT` |
| `add (fonts)` | `font_exists PATH RESULT`, `font_size PATH RESULT` |
| `add (clipboard)` | `clipboard_copy TEXT`, `clipboard_paste RESULT` |
| `add (notifications)` | `notification_show MESSAGE`, `notification_show_title TITLE MESSAGE` |
| `add (archive)` | `archive_exists PATH RESULT`, `archive_size PATH RESULT` |

`add (all)` enables these imports as well. The commands are intentionally small first-release utilities; platform-native camera, microphone, Bluetooth, GPS, sensor, PDF parsing, archive extraction, and OS notification backends remain future expansions.


### Expanded extension-library utilities — 100 more per library

Every one of the 20 extension imports now has **100 additional implemented utility commands**, in addition to its original two domain commands and 13 shared helpers. Prefix each suffix with the library name and an underscore. For example: `video_number_lerp`, `gps_text_slice`, and `archive_hex_encode`. This adds 2,000 command names across the 20 libraries.

| Family | 30/20/15/15/10 commands |
|---|---|
| Text (30) | `text_empty`, `text_is_number`, `text_is_integer`, `text_is_alpha`, `text_is_alphanumeric`, `text_is_digits`, `text_is_lowercase`, `text_is_uppercase`, `text_has_whitespace`, `text_first`, `text_last`, `text_before`, `text_after`, `text_slice`, `text_pad_left`, `text_pad_right`, `text_repeat`, `text_count`, `text_remove`, `text_replace_first`, `text_trim_left`, `text_trim_right`, `text_collapse_spaces`, `text_line_count`, `text_get_line`, `text_split_count`, `text_first_word`, `text_last_word`, `text_remove_prefix`, `text_remove_suffix` |
| Numbers (20) | `number_abs`, `number_round`, `number_floor`, `number_ceil`, `number_sqrt`, `number_log`, `number_log10`, `number_sin`, `number_cos`, `number_tan`, `number_min`, `number_max`, `number_clamp`, `number_lerp`, `number_map`, `number_percent`, `number_sign`, `number_even`, `number_odd`, `number_is_finite` |
| Paths (15) | `path_normalize`, `path_stem`, `path_parent`, `path_is_absolute`, `path_is_file`, `path_is_directory`, `path_exists`, `path_size`, `path_depth`, `path_with_extension`, `path_join`, `path_relative`, `path_extension_is`, `path_filename_no_ext`, `path_is_within_project` |
| Lists (15) | `list_count`, `list_first`, `list_last`, `list_contains`, `list_index`, `list_item`, `list_reverse`, `list_sort`, `list_unique`, `list_join`, `list_split`, `list_append`, `list_prepend`, `list_remove`, `list_sum` |
| Deep list operations (10) | `list_take`, `list_drop`, `list_slice`, `list_insert`, `list_remove_at`, `list_count_unique`, `list_contains_all`, `list_intersection`, `list_difference`, `list_sort_numeric` |
| Encoding (10) | `hex_encode`, `hex_decode`, `url_encode`, `url_decode`, `html_escape`, `html_unescape`, `json_escape`, `csv_escape`, `slugify`, `uri_valid` |


Additional list operations include bounded slicing/take/drop, 1-based insertion and removal, unique counts, containment checks, intersection/difference, and stable numeric sorting. They use the same library prefix (for example `gps_list_slice`) and reject invalid indexes or non-numeric sort input.

Use the library prefix on every command, such as `video_text_slice` or `gps_number_lerp`. Common forms are:

```trg
add (video)
video_text_slice "TRG language" 0 3 first_part
video_number_lerp 0 100 0.25 quarter
video_path_exists "assets/icon.png" has_icon
video_list_count "red,green,blue" "," colour_count
video_url_encode "TRG language" encoded
```

Text, number, path, list, and encoding commands return their result in the final named variable. Path inspection and file metadata commands remain confined to the active project folder. The commands are registered in the interpreter and both desktop and Android Studio autocomplete. Platform-specific hardware services are not implied by these generic utilities; the domain limitations in the starter-library section still apply.


### Deep extension-library utilities — 10 additional commands per library

All 20 extension libraries now expose the following ten additional commands. Prefix each command with the library name (for example, `video_text_title_case`, `gps_number_approach`, or `archive_list_frequency`). The commands are registered in the C++ interpreter and desktop autocomplete; Android's command dictionary loads the bundled `dictionary.txt`; autocomplete extracts its dedicated vocabulary list and library import index.

| Command suffix | Syntax after the library prefix | Result |
|---|---|---|
| `text_capitalize` | `TEXT RESULT` | Lowercase the text, then capitalize its first character. |
| `text_title_case` | `TEXT RESULT` | Capitalize the first character of each whitespace-separated word. |
| `text_reverse_words` | `TEXT RESULT` | Reverse word order while normalizing separators to one space. |
| `text_keep_digits` | `TEXT RESULT` | Keep only decimal digit characters. |
| `text_remove_digits` | `TEXT RESULT` | Remove decimal digit characters. |
| `number_clamp01` | `VALUE RESULT` | Clamp a number to the inclusive range 0–1. |
| `number_approach` | `CURRENT TARGET MAX_STEP RESULT` | Move toward the target by at most the non-negative step. |
| `number_distance` | `A B RESULT` | Return the absolute numeric distance between two values. |
| `number_in_range` | `VALUE MIN MAX RESULT` | Test whether a value is inside an inclusive numeric range. |
| `list_frequency` | `ITEMS DELIMITER VALUE RESULT` | Count exact matches of a value in a delimited list. |

Example:

```trg
add (video)
video_text_title_case "trg code language" title
video_number_approach 2 10 3 next_value
video_list_frequency "red,blue,red" "," "red" red_count
say title
say next_value
say red_count
```

The full regression fixture `tests/expanded_extension_libraries.trg` exercises all ten additions in every one of the 20 libraries (200 command cases), in addition to the existing expanded utility matrix. These are deterministic text, numeric, and delimited-list utilities; they do not imply that a library has gained a native camera, microphone, GPS, Bluetooth, archive, or other platform backend.


### Additional deep extension-library commands

Each of the 20 extension libraries also exposes these ten shared utilities. Prefix the suffix with the library name, for example `gps_number_wrap` or `archive_text_extract_numbers`.

| Suffix | Syntax after the library prefix | Purpose |
|---|---|---|
| `text_normalize` | `TEXT RESULT` | Trim and collapse whitespace. |
| `text_initials` | `TEXT RESULT` | Return uppercase initials from each word. |
| `text_truncate` | `TEXT MAX_LENGTH SUFFIX RESULT` | Truncate text and append a suffix within the maximum length. |
| `text_is_email` | `TEXT RESULT` | Validate a basic email-address shape. |
| `text_extract_numbers` | `TEXT RESULT` | Extract signed decimal and scientific-notation numbers into a comma-separated result. |
| `number_smoothstep` | `VALUE EDGE0 EDGE1 RESULT` | Smoothly interpolate between two edges. |
| `number_wrap` | `VALUE MIN MAX RESULT` | Wrap a number into the half-open interval [MIN, MAX). |
| `number_gcd` | `FIRST SECOND RESULT` | Calculate the greatest common divisor of two non-negative integers. |
| `number_factorial` | `VALUE RESULT` | Calculate factorial for whole numbers from 0 through 170. |
| `list_rotate` | `ITEMS DELIMITER SHIFT RESULT` | Rotate a delimited list by a signed number of positions. |

The regression matrix in `tests/deep_extension_libraries.trg` checks all 200 library-command combinations. These shared utilities do not claim to provide native hardware or service backends.


## Ten additional domain libraries

The standard library now includes ten additional imports. Each library has its own domain command and also supports the shared text, number, path, list, and encoding helper families.

| Import | Domain command | Purpose |
|---|---|---|
| `add (datetime)` | `datetime_days_in_month YEAR MONTH RESULT` | Calendar month length with Gregorian leap-year rules. |
| `add (geometry)` | `geometry_distance X1 Y1 X2 Y2 RESULT` | Euclidean distance between two points. |
| `add (color)` | `color_hex_to_rgb HEX RESULT` | Convert #RGB or #RRGGBB to decimal RGB components. |
| `add (uuid)` | `uuid_is_valid TEXT RESULT` | Validate canonical 36-character UUID syntax. |
| `add (xml)` | `xml_escape TEXT RESULT` | Escape XML special characters. |
| `add (yaml)` | `yaml_quote TEXT RESULT` | Produce a double-quoted YAML-safe scalar. |
| `add (checksum)` | `checksum_fnv1a TEXT RESULT` | Calculate a deterministic 32-bit FNV-1a checksum. |
| `add (csv)` | `csv_field_count RECORD RESULT` | Count fields in one CSV record while respecting quoted commas. |
| `add (validation)` | `validation_is_ipv4 ADDRESS RESULT` | Validate four-part IPv4 dotted-decimal addresses. |
| `add (encoding)` | `encoding_base64_encode TEXT RESULT` | Base64-encode text. |

Example:

```trg
add (datetime)
datetime_days_in_month 2024 2 days
assert_equal days 29

add (geometry)
geometry_distance 0 0 3 4 distance
assert_equal distance 5

add (color)
color_hex_to_rgb "#3A7F10" rgb
assert_equal rgb "58,127,16"

add (encoding)
encoding_base64_encode "TRG" encoded
assert_equal encoded "VFJH"
```

All ten imports are available individually and through `add (all)`. Their command names and shared helper prefixes are registered in the C++ interpreter and desktop Studio autocomplete.



## Ten additional domain libraries

Ten distinct standard-library imports are available individually and through `add (all)`. Each also receives the shared text, number, path, list, and encoding helper families.

| Import | Main command | Purpose |
|---|---|---|
| `add (datetime)` | `datetime_is_leap_year YEAR RESULT` | Gregorian leap-year check; also includes `datetime_days_in_month`. |
| `add (geometry)` | `geometry_distance X1 Y1 X2 Y2 RESULT` | Euclidean distance between two points. |
| `add (color)` | `color_hex_valid HEX RESULT` | Validate #RGB or #RRGGBB; also converts valid colours to RGB. |
| `add (validation)` | `validation_ipv4 ADDRESS RESULT` | Validate dotted-decimal IPv4 addresses. |
| `add (encoding)` | `encoding_hex_encode TEXT RESULT` | Encode text as hexadecimal; Base64 encoding is also available. |
| `add (hashing)` | `hashing_fnv1a TEXT RESULT` | Calculate a deterministic 64-bit FNV-1a checksum. |
| `add (randomx)` | `randomx_int MIN MAX RESULT` | Generate an inclusive random integer. |
| `add (collections)` | `collections_chunk_count TOTAL CHUNK_SIZE RESULT` | Calculate the number of fixed-size chunks needed. |
| `add (vector3)` | `vector3_dot AX AY AZ BX BY BZ RESULT` | Calculate a 3D vector dot product. |
| `add (formatting)` | `formatting_bytes BYTE_COUNT RESULT` | Format byte counts using B, KiB, MiB, GiB, or TiB. |

Example:

```trg
add (datetime)
datetime_is_leap_year 2000 leap
assert_equal leap true

add (geometry)
geometry_distance 0 0 3 4 distance
assert_equal distance 5

add (vector3)
vector3_dot 1 2 3 4 5 6 dot
assert_equal dot 32

add (formatting)
formatting_bytes 1536 human_size
assert_equal human_size "1.50 KiB"
```

The regression fixture is `tests/domain_libraries.trg`. These are deterministic utility APIs except for `randomx_int`, which uses a native random-number generator and supports inclusive integer bounds.


## Ten more focused libraries

| Import | Command | Purpose |
|---|---|---|
| `add (semver)` | `semver_compare VERSION_A VERSION_B RESULT` | Compare numeric version components |
| `add (toml)` | `toml_get SOURCE KEY RESULT` | Read a simple TOML key/value |
| `add (ini)` | `ini_get SOURCE SECTION KEY RESULT` | Read an INI value |
| `add (unicode)` | `unicode_codepoint TEXT RESULT` | Decode the first UTF-8 code point |
| `add (permutation)` | `permutation_count N R RESULT` | Calculate nPr |
| `add (markup)` | `markup_strip MARKUP RESULT` | Strip markup tags |
| `add (jsonschema)` | `jsonschema_type JSON EXPECTED_TYPE RESULT` | Basic JSON root-type check (not full JSON Schema validation) |
| `add (protocol)` | `protocol_scheme URL RESULT` | Extract a URL scheme |
| `add (csvtools)` | `csvtools_column_index HEADER_ROW DELIMITER COLUMN_NAME RESULT` | Find a 1-based CSV column index |
| `add (tree)` | `tree_depth PARENTHESIZED_TREE RESULT` | Validate parentheses and return maximum nesting depth |

Each library is enabled by one top-level `add (...)` directive. These commands are included in Studio autocomplete and the deep extension regression test.


## Ten additional focused libraries

| Import | Command | Purpose |
|---|---|---|
| add (easing) | easing_value MODE PROGRESS RESULT | Calculate linear, quadratic, cubic, or smoothstep easing. |
| add (bezier) | bezier_point P0 P1 P2 P3 PROGRESS RESULT | Sample a cubic Bézier curve. |
| add (angles) | angle_wrap DEGREES RESULT | Normalize degrees to the range (-180, 180]. |
| add (pathfind) | pathfind_route WIDTH HEIGHT START_X START_Y END_X END_Y BLOCKED_CELLS RESULT | Find a shortest four-direction grid route around blocked cells. |
| add (probability) | probability_binomial TRIALS SUCCESSES P RESULT | Calculate a binomial probability. |
| add (timeline) | timeline_sample KEYFRAMES TIME RESULT | Interpolate ordered time:value keyframes. |
| add (colorx) | colorx_lerp COLOR_A COLOR_B AMOUNT RESULT | Blend #RRGGBB or #AARRGGBB colours. |
| add (noise) | noise_value POSITION SEED RESULT | Generate deterministic smooth one-dimensional value noise. |
| add (stateflow) | stateflow_next CURRENT_STATE EVENT TRANSITIONS RESULT | Apply a matching state/event transition. |
| add (vector2) | vector2_length X Y RESULT | Calculate a 2D vector's magnitude. |

Each library is enabled with one top-level add (...) directive. These commands are included in Studio autocomplete and the deep extension regression fixture.


## Printer library

Enable the printer interface with `add (printer)`. The first native backend supports Windows print queues through the Windows spooler and CUPS queues on Linux. It deliberately sends plain text as a raw job so receipt/thermal printers that understand ESC/POS-style text do not need a large vendor-specific TRG driver bundle. Printer discovery is provided by the platform print queue. Android currently directs programs to the Android system print service rather than claiming unsupported direct hardware access.

```trg
add (printer)
printer list
printer default
printer text "Hello from TRG!"
printer document "report.pdf"
```

The initial backend uses the configured default printer for text jobs; document jobs use the platform print handler or CUPS queue. Vendor-specific languages and direct USB/Bluetooth transports are not yet implemented; printers that require proprietary drivers still need their platform driver.

## Native TRG engine

The engine is now callable directly from TRG source with `add (engine)`. It exposes fixed-step 3D simulation, named box/sphere bodies, static bodies (mass `0`), linear velocity, stepping, and position outputs. The dependency-free backend supplies deterministic AABB contact resolution; builds with Jolt enabled can use the full rigid-body backend. The engine math API also includes vec2/vec3/vec4, quaternions, and 4x4 matrices. This is the first integrated engine milestone: rotation-aware contacts, joints, broadphase acceleration, full scene rendering, GPU resource management, and TRGVM host dispatch remain follow-up work.

Example:

```trg
add (engine)
engine create 0 -9.81 0
engine box floor 0 -1 0 20 1 20 0
engine sphere ball 0 5 0 0.5 1
engine step 0.016
engine position ball ball_x ball_y ball_z
say ball_y
engine destroy
```


## Memory and Manual C++ APIs

The Memory library now has an optional C++ convenience layer in [TRG-Memory-Objects.h](TRG-Memory-Objects.h): typed vectors, maps, objects, optional/owned/shared values, results, and RAII allocations. The Manual library has an assembly-style portable virtual CPU in [TRG-Manual.h](TRG-Manual.h), with registers, flags, stack, bounded RAM, arithmetic, branches, and load/store instructions. Guides: [Memory](TRG-MEMORY-OBJECTS-GUIDE.md) and [Manual](TRG-MANUAL-GUIDE.md). These are native C++ APIs; they do not claim new .trg syntax or native host-assembly output. Smoke test: `bash tests/build-memory-manual-api.sh`.

### Memory variants

`add (memory)` also supports tagged variants: `variant_write`, `variant_read`, and `variant_type`. Variant payloads retain their active type and preserve exact 128-/256-bit integer values. See [TRG-MEMORY-GUIDE.md](TRG-MEMORY-GUIDE.md).

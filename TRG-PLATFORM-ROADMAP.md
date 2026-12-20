# TRG Platform, UI, Data, and AI Upgrade Plan

This plan extends the existing C++ interpreter without changing TRG's beginner-friendly command style. Windows and Android use the same source syntax and shared runtime model; platform-specific code is limited to rendering, input, filesystem integration, and operating-system services.

## Compatibility and project rules

- Keep existing TRG programs working; new syntax is additive.
- Keep the C++ interpreter as the runtime source of truth.
- Do not require Python, Qt, Node.js, or an external runtime for TRG itself.
- Preserve the purple default UI theme and never autocorrect source code.
- Every interactive UI control must have a stable name and visible label.
- Keep shared state and event semantics across Windows and Android.
- Do not call a feature complete until parser, runtime, renderer, interaction, accessibility, documentation, and regression coverage exist.
- Do not claim a build or platform test passed unless it was actually run.

## Linux desktop runtime — first graphical backend

Linux builds are available through `./build-linux.sh` or Windows `compile-linux.bat` (WSL). The C++ runtime is built as `libtrg.so` and linked into `trg-linux`. SDL2 and SDL2_ttf provide a native Linux window and text rendering.

The Linux renderer draws 2D blocks and circles, text, buttons, pixel buffers, and BMP sprites. Buttons execute their existing TRG bodies; pointer coordinates, repeating tasks, physics updates, and window resizing are connected to the interpreter.

The Linux TRG Studio milestone now includes a native SDL2 source editor launched by `./trg-linux` or `./trg-linux --studio`. Open a specific file with `./trg-linux edit path/to/file.trg`. The editor includes a resizable workspace, source view with line numbers and basic syntax colouring, keyboard text editing, indentation, clipboard shortcuts, undo, open/save path prompts, output display, and F5 execution. Runtime UI opens in a separate SDL2 preview window; closing it returns to the editor. The Studio and runtime share the same interpreter source and Linux renderer.

Remaining Linux parity work: interactive 3D viewport selection/manipulation, full image-format support, multi-document tabs, richer diagnostics and variable watches, native file-picker dialogs, and full parity with the Windows editor. Linux Studio now has source breakpoints, step over/into/out controls, execution-line highlighting, and keyword/command/property autocomplete. The Linux runtime now renders 3D scene objects with an isometric projection, rotation, face shading, depth sorting, and a ground grid.

Run `bash install-linux.sh` to install the launcher in `~/.local`, register `application/x-trg`, and associate the `.trg` extension with program execution. The installer also adds a separate TRG Studio application launcher.

The Linux-only library is enabled with `add (linux)` and provides system/kernel information, home/user/current/temp directory lookup, path existence checks, and opening a file, folder, or URL through `xdg-open`. It does not expose arbitrary shell execution.

## Verified implementation status

### Data science — first functional layer implemented

The current runtime supports `add (data)` with project-contained CSV load/save, named columns, row/column counts, display/head, numeric sum/mean/median/population-standard-deviation/min/max, filter, sort, unique values, category grouping, inner joins, drop, and rename.

Syntax:
```trg
add (data)
data load "students.csv" students
data group students grade grade_counts
data join students students grade grade joined
```

The inner join keeps left-side columns, omits the duplicate right join key, and suffixes colliding right-side column names with `_right`.

Known limits to address next:
- CSV loading now reads complete records across physical lines, supports escaped quotes and commas/newlines inside quoted fields, handles LF/CRLF and UTF-8 BOM headers, rejects malformed quote placement and extra columns, and enforces 16 MiB field, 10,000-column, and 1,000,000-row limits in the C++ interpreter and TRGVM.
- Values are stored as text rather than typed column arrays.
- Unique values are returned as a semicolon-joined word.
- Pivot/reshape, vectorized expressions, plotting, and matrix operations are not implemented.

Next data milestones:
1. Extend CSV tests across the Windows, Linux, and Android hosts and verify save/reload round-trips for multiline records.
2. Add schema inspection, missing-value handling, and typed numeric/text/boolean columns without breaking current text-based scripts.
3. Add vector operations and safe column expressions.
4. Add pivot/reshape and grouped aggregations.
5. Add bounded contiguous vector/matrix storage and common statistics.
6. Add train/test splitting and dataset-to-model workflows.
7. Add charts that consume named dataset columns.

### AI — neural networks, HBL, and neuroscience simulation foundations

The runtime retains its existing CPU logistic/dense-network training and model persistence, plus the differentiable tensor/autograd foundation in `TRG-AI.h`.

The C++ interpreter provides:
- HBL networks with named neurons, weighted directed connections, stimulation, synchronous propagation steps, leaky potential decay, per-neuron thresholds and bias, bounded Hebbian learning, numeric activation reads, active-state checks, statistics, connection removal, neuron removal, and reset.
- Configurable neuroscience simulation profiles for dopamine, serotonin, norepinephrine, acetylcholine, GABA, glutamate, and oxytocin. Presets are normalized model parameters (0–1), not measurements of biological chemistry. A profile can modulate an HBL model's learning rate.
- A local variable-order n-gram language model with bounded text ingestion, context windows (orders 1–5), longest-context backoff, temperature and top-k sampling, prompt-based next-token prediction, multi-token generation, tokenization, vocabulary inspection, model statistics, and reset/clear.

The local language model is a practical token-prediction baseline, **not a transformer LLM**. It does not claim large-scale language-model training.

Examples and regression coverage are in `tests/ai_hbl_neuro_text.trg`; user-facing syntax is documented in `manual.txt` and `README.md`.

Next AI milestones:
1. Implement a genuine small transformer language-model backend using the existing tensor/autograd layer: embeddings, positional encoding, multi-head self-attention, feed-forward blocks, softmax cross-entropy, and causal masking.
2. Add deterministic model seeds, train/validation/test splits, mini-batch training, gradient clipping, and checkpoint persistence.
3. Add configurable activation functions, loss functions, optimizers, and batch sizes to dense neural networks.
4. Add regression and multi-class classification, plus decision trees, random forests, k-means, and nearest-neighbour models.
5. Add feature scaling, categorical encoding, batch prediction, and dataset-to-model workflows.
6. Add HBL persistence, richer neuron dynamics, temporal traces, eligibility traces, and associative recall.

## UI component catalogue — target 79 widgets

This is a target API inventory, not a claim that all controls are implemented. The current runtime has established primitives such as buttons, text, blocks, sprites, and related controls. The complete shared widget catalogue, state contract, and native renderers remain unfinished.

### Inputs and selection
1. text_field
2. password_field
3. number_field
4. search_field
5. text_area
6. rich_text_editor
7. code_editor
8. checkbox
9. radio_group
10. switch
11. slider
12. range_slider
13. dropdown
14. combobox
15. autocomplete
16. segmented_control
17. date_picker
18. time_picker
19. color_picker
20. file_picker

### Actions and navigation
21. button
22. icon_button
23. floating_action_button
24. menu
25. context_menu
26. navbar
27. sidebar
28. tabs
29. breadcrumbs
30. pagination
31. stepper
32. accordion
33. tree_view
34. command_palette

### Data and charts
35. table
36. data_grid
37. list
38. list_item
39. bar_chart
40. line_chart
41. area_chart
42. pie_chart
43. scatter_chart
44. histogram
45. gauge
46. progress_bar
47. progress_ring
48. stat_card
49. timeline
50. calendar
51. kanban_board

### Display, media, and feedback
52. card
53. badge
54. chip
55. tag
56. avatar
57. tooltip
58. alert
59. toast
60. dialog
61. modal
62. loading_spinner
63. skeleton
64. divider
65. image
66. image_gallery
67. carousel
68. video_player
69. audio_player
70. markdown_view
71. map_view

### Layout and composition
72. container
73. grid
74. stack
75. scroll_area
76. split_panel
77. responsive_columns
78. spacer
79. resizable_panel

### Shared widget contract

Each widget needs a stable identifier and visible label. The final grammar must be implemented and documented before examples are advertised as executable syntax.

Shared state must cover:
- Identity: name, type, label, group, visibility, enabled/disabled.
- Geometry: x, y, width, height, min/max size, responsive layout hints.
- Appearance: background, foreground, border, radius, font, font size, opacity, padding, alignment.
- Data: value, placeholder, options, selected item, minimum, maximum, step.
- Behavior: click, change, submit, focus, blur, selection, open, close, drag, keyboard events.
- Accessibility: role, accessible label, hint, focus order, scalable text.

### Shared C++ UI contract — 9 December 2026

The first standalone C++17 contract layer is now present in `TRG-UI.h`:

- A shared widget type catalogue aligned with the 79-widget target inventory.
- A common widget record for identity, required visible label, grouping, parent, value, geometry, constraints, appearance, enabled/visible state, options, and accessibility metadata.
- Central validation for required names/labels, finite geometry and constraints, non-negative radius/padding, positive font size, opacity, and valid numeric ranges.
- Complete hierarchy validation rejects missing parents, non-container parents, and cycles before any layout snapshot is produced, including when no explicit layout spec exists.
- A `WidgetTree` with stable name-based lookup, update-in-place, removal, and full parent-hierarchy validation.
- A bounded FIFO `EventQueue` with ordered sequence numbers and explicit overflow rejection.
- Exclusive focus state in the shared widget tree, with focus/blur transitions clearing or setting the focused widget and Android state serialization carrying the same flag.
- An `EventDispatcher` that rejects missing, hidden, disabled, or event-incompatible targets; validates option-backed selections; records previous values; and only commits value changes after queue acceptance.
- A C++ regression test in `tests/ui_contract.cpp`, with Windows and POSIX runners at `tests/run-ui-contract.bat` and `tests/run-ui-contract.sh`.

The shared contract is now included by the legacy C++ interpreter through `TRG-UI.h`. A compatibility adapter builds a validated widget snapshot from the existing blocks, pixel buffers, sprites, text, and buttons; the legacy vectors remain authoritative so existing script syntax and command execution are preserved.

Integration completed in this milestone:
- Windows preview button input uses shared widget hit testing rather than a separate reverse-vector rectangle loop.
- Linux button input uses the same shared hit-test rules, and Linux block drawing obtains stable z-order from the shared widget tree.
- Windows and Linux preview modes support Tab / Shift+Tab focus traversal and Enter / Space activation for buttons, with visible focus outlines.
- Android JNI serializes shared widget records including role, accessible label, style/range metadata, focus order, and button draw order; accepts validated focus changes; and retains the current button index interface for script-body execution.
- Android touch hit testing consumes the shared button draw order; Android previews support Tab / Shift+Tab focus traversal and Enter / Space activation with a visible focus outline.
- Mouse activation updates the focused widget name across platforms.
- Button click events pass through the shared dispatcher on Windows, Linux, and Android before the button body executes. The handler receives `ui_event_widget`, `ui_event_type`, `ui_event_value`, `ui_event_previous_value`, `ui_event_key`, and `ui_event_sequence` TRG variables.
- `code.txt` has been synchronized with the updated `TRG.cpp`.

The shared contract provides deterministic draw ordering (ascending z-index with stable insertion-order ties), reverse-order hit testing (topmost visible and enabled widget wins by default), focus ordering, and wraparound focus traversal. The event dispatcher now validates boolean values for checkboxes/switches (stored canonically as true/false), finite numeric values against number-field/slider bounds, ordered comma-separated range-slider pairs, and option-backed selections for dropdowns, comboboxes, segmented controls, radio groups, and tabs. Invalid values are rejected before the widget value changes. Regression cases cover overlap, disabled-widget hit testing, draw order, required fields and numeric geometry, event-queue capacity/sequence ordering, forward/backward focus traversal, numeric bounds, boolean values, range ordering, tab options, missing parents, non-container parents, and cyclic hierarchies. `LayoutEngine::apply` rejects an invalid complete hierarchy before producing geometry, even when the caller supplies no layout specifications.

Remaining integration is explicit: native renderers still draw their existing widget categories rather than rendering all 79 catalogue types from a single generic tree; the legacy UI vectors remain the runtime source of truth; and value-change, submit, selection, open/close, drag, and accessibility events are not yet wired to native non-button control implementations. An earlier isolated C++17 smoke build of the base shared contract passed with `-Wall -Wextra -Werror -pedantic`, before the latest event-dispatcher additions. The expanded current regression suite, Windows `.bat` runner, POSIX `.sh` runner, Android Gradle/NDK build, and full Windows/Linux application builds have not been executed in this environment, so the latest changes and native platform compilation remain unverified.

### Cross-platform implementation stages

1. Shared C++ widget model, validation, defaults, stable names, labels, groups, values, and event payloads.
2. Windows renderer with drawing, hit testing, focus, keyboard input, and pointer interaction.
3. JNI serialization of the same widget records and values.
4. Android native renderer with touch, keyboard, accessibility, and scrolling.
5. State synchronization between controls, TRG variables, and event blocks.
6. Responsive layout, anchors, fill sizing, min/max constraints, row/column layout, and scroll containers.
7. Shared fixtures and parity tests that compare names, values, events, and visibility on both platforms.

Build the catalogue incrementally: finish a small end-to-end group of widgets before adding more parser names. A parser-only widget is not a completed widget.

## General language and runtime improvements

Priority order:
1. Static diagnostics for unknown names, invalid arguments, incompatible types, and source locations.
2. A stable test runner with assertions, test grouping, and clear pass/fail summaries.
3. Expand the separate TRGVM bytecode v1 compiler/runtime to cover functions, libraries, modules, and platform host services; keep the legacy interpreter until bytecode regression parity is complete.
4. Consistent module boundaries, imports, exports, and package metadata.
5. Debugger support: breakpoints, step, variable inspection, call stack, and watch expressions.
6. Profiler output for command time, function calls, memory estimates, and hot loops.
7. Async tasks and structured cancellation for network and long-running operations.
8. Stable typed collection APIs and efficient iteration.
9. A package/library manager with versioning and dependency checks.
10. Platform capability checks so scripts can adapt safely between Windows and Android.

## Input prompt syntax

The supported shorthand is:
```trg
ask variable / variable1 test
```

Every word after `ask`, except the final word, forms the prompt. The final word is the destination variable. No quotes are required for this word-based form.

## Completion standard

A feature is complete only when its syntax is documented, the C++ runtime implements it, Windows and Android behavior is verified where relevant, regression tests cover normal and invalid inputs, and the manual, README, and command dictionary agree with the code.


## Portability correction — main branch

The portable console path is now explicitly separated from the graphical Linux build:

- `TRG-VM.cpp` remains a C++17 standard-library-only compiler/runtime. It does not link SDL, Win32, WinHTTP, GDI+, or other operating-system libraries.
- `build-portable-vm.bat` builds `TRGVM.exe` with MinGW and runs the VM regression suite.
- `build-portable-vm.sh` builds `trgvm` with g++ and runs the same VM regression suite.
- `TRG-VM.h` is now valid C11 and C++: it uses `<stddef.h>` and `size_t`, while retaining C linkage for embedding from either language.
- The VM regression runners compile a small C11 translation unit against the public header, catching accidental C++-only API declarations.
- Numeric conversion rejects non-finite values (including textual `nan`/`inf`), input callbacks receive a bounded writable capacity with a guaranteed terminator, and multiline string diagnostics retain the string start line.
- `build-linux.sh` now builds and tests the portable VM before checking for SDL2. If SDL2/SDL2_ttf are absent, it still leaves a usable console bytecode runtime and exits successfully; graphical Studio/runtime builds remain optional.
- `build-steamos.sh` now follows the same order: it builds and tests the dependency-free TRGVM first, then skips optional graphical builds cleanly when SDL2 development packages are unavailable.

The portable artifact is architecture-neutral bytecode (`.trgb`), not a claim that one native executable runs unchanged on every OS or CPU.

### Remaining portability work

This is a first isolation milestone, not a completed cross-platform interpreter. TRGVM v1 currently supports a subset of TRG syntax; functions, full library interfaces, and the complete legacy language are not yet migrated. The legacy `TRG-interpreter.cpp` includes `TRG.cpp` and still inherits platform-specific dependencies. The next milestones are:

1. Define a platform-neutral host API for console I/O, files, clocks, paths, and environment capabilities.
2. Move VM input/output and filesystem access behind injectable host callbacks while keeping a standard-library default host.
3. Expand bytecode coverage with functions, call frames, modules, and portable library imports.
4. Add Linux, Windows, and Android VM conformance tests using identical `.trgb` fixtures.
5. Keep GUI backends optional and separate: SDL/native Linux, Win32 Windows, and JNI/Android.
6. Only claim full interpreter portability after the same language conformance suite passes on each target.

No SDL-free claim is made for the legacy interpreter or GUI. The SDL-free guarantee applies to the isolated TRGVM console build only.

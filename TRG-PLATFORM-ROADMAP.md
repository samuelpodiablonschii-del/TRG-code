# TRG Platform, UI, Data, and AI Upgrade Plan

This plan extends the current C++ interpreter without changing TRG's beginner-friendly command style. Windows and Android must use the same source syntax and component definitions. Platform-specific code is limited to rendering, input, filesystem integration, and operating-system services.

## Compatibility rules

- Keep existing TRG programs working; new syntax is additive.
- Keep the C++ interpreter as the runtime source of truth.
- Do not require Python, Qt, Node.js, or an external runtime.
- Keep the default UI theme purple and avoid automatic correction of source code.
- Every UI control has a stable `name` and visible `label`; no anonymous interactive controls.
- Keep a shared widget model and event/state contract, with native Windows and Android renderers.
- Test each widget on both platforms before marking it complete.
- Do not advertise a feature as implemented until its parser, state, renderer, interaction, accessibility behavior, and regression tests exist.

## Current implementation in this branch

### Data science — foundation implemented

The interpreter now has `add (data)` with project-contained CSV load/save, named columns, row/column counts, display/head, numeric sum/mean/median/population-standard-deviation/min/max, filter, sort, unique values, category grouping, inner joins, drop, and rename. A sample CSV and `tests/data_science.trg` exercise the first workflow.

Current limits: CSV records are line-based (multiline quoted cells are not supported); values are stored as text; unique values are returned as a semicolon-joined word; there are no pivots, plotting, vectorized expressions, or matrix engine yet.

### AI — current foundation

The interpreter already supports a small logistic model and dense neural networks with backpropagation. `ai evaluate MODEL ACCURACY_RESULT MSE_RESULT` reports training-set accuracy and mean squared error; `ai save MODEL FILE` and `ai load FILE MODEL` persist and validate versioned model files. Evaluation metrics use the training examples and must not be presented as held-out validation results.

## UI component catalogue — target 60+ widgets

The catalogue remains a target API inventory. The current runtime still exposes its established primitives (buttons, text, blocks, sprites, and related controls); the shared 79-widget parser, state contract, and full native renderers are not complete.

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

## Shared widget contract

Each widget should be declared with a stable identifier and visible label, for example:

```trg
add (ui)

widget name email_input type text_field label "Email" (
    x 8 y 12 w 84 h 8
    placeholder "name@example.com"
    value email
)

widget name remember_me type checkbox label "Remember me" (
    x 8 y 24 w 40 h 7
    value remember
)

widget name submit_button type button label "Continue" (
    x 8 y 36 w 30 h 9
    color "#7043BE"
    on_click (
        say "Submitted:" email
    )
)
```

The exact final grammar must be implemented and documented by the parser before these examples are treated as executable syntax.

Shared widget state should cover:
- identity: name, type, label, group, visibility, enabled/disabled
- geometry: x, y, width, height, min/max size, responsive layout hints
- appearance: background, foreground, border, radius, font, font size, opacity, padding, alignment
- data: value, placeholder, options, selected item, minimum, maximum, step
- behavior: click, change, submit, focus, blur, selection, open, close, drag, and keyboard events
- accessibility: role, accessible label, hint, focus order, and scalable text

## Cross-platform implementation stages

1. **Shared widget model:** define one C++ widget record, validation, defaults, stable names, labels, groups, values, and event payloads.
2. **Windows renderer:** draw each widget type in the existing desktop UI canvas and implement hit testing, focus, keyboard input, and pointer interaction.
3. **Android bridge:** serialize the same widget records and values through JNI; do not create a second widget syntax or a divergent data model.
4. **Android renderer:** render the same component catalogue with native Android canvas/view behavior, touch, keyboard, accessibility, and scrolling.
5. **State synchronization:** make input values readable and writable from TRG variables; ensure changes are visible to event blocks.
6. **Responsive layout:** add anchors, percentage/fill sizing, min/max constraints, row/column layout, and scroll containers.
7. **Parity tests:** run the same `.trg` fixtures on Windows and Android and compare widget names, values, events, and visibility.

## Data science roadmap

1. Typed numeric, text, boolean, and missing-value columns.
2. Vector operations and column expressions.
3. Dataset selection, joins, grouping, aggregation, pivot, and reshape.
4. CSV dialect options, JSON import/export, and database interoperability.
5. Matrix and vector primitives with bounds checks and efficient contiguous storage.
6. Correlation, covariance, quantiles, outlier detection, normalization, encoding, and train/test splitting.
7. Time-series resampling and rolling windows.
8. Charts and plotting widgets that consume dataset columns directly.
9. Data validation, schema inspection, and clear errors for malformed input.

## AI and machine-learning roadmap

1. Model persistence with versioned, validated files.
2. Explicit train/validation/test splits and reproducible random seeds.
3. Configurable activations, loss functions, optimizers, and batch sizes.
4. Numeric regression and multi-class classification.
5. Decision trees, random forests, k-means, and nearest-neighbour models.
6. Feature scaling, categorical encoding, and model metrics.
7. Batch prediction and dataset-to-model workflows.
8. Tokenization and embedding interfaces for text experiments.
9. Optional hardware acceleration only where the platform supports it and where a tested fallback exists.

TRG should compete by making common workflows concise, portable, and easy to learn—not by claiming full parity with every Python package or large-scale ML framework.

## General language and runtime improvements

- A real instruction/bytecode representation so loops do not repeatedly tokenize source.
- Better static diagnostics: unknown names, incompatible types, unreachable code, and source spans.
- Consistent module boundaries, imports, exports, and package metadata.
- A standard test runner with assertions, test grouping, and clear pass/fail summaries.
- Debugger support: breakpoints, step, variable inspection, call stack, and watch expressions.
- Profiler output for command time, function calls, memory estimates, and hot loops.
- Async tasks and structured cancellation for network and long-running operations.
- A stable collection API with typed lists, maps, sets, queues, and efficient iteration.
- A package/library manager with versioning and dependency checks.
- Clear platform capability checks so scripts can safely adapt between Windows and Android.

## Completion standard

A feature is complete only when its syntax is documented, the C++ runtime implements it, Windows and Android behavior is verified where relevant, regression tests cover normal and invalid inputs, and the manual and dictionary agree with the code.

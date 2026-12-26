# TRG Syntax Standard v2
Status: canonical design and migration contract
Scope: every TRG library, interpreter, VM, compiler, Studio editor, and documentation.

## The rule
TRG should be predictable: a learner learns one way to name things, assign values, set properties, call actions, and group statements. Libraries add vocabulary, never a new grammar.

## 1. Canonical spelling
- Keywords, command names, library names, and properties are lowercase.
- Use one canonical spelling for each operation. Existing aliases remain accepted for compatibility, but new examples and autocomplete prefer the canonical spelling.
- Multiword properties use the established hyphenated spelling where the runtime supports it; do not invent a second spelling in a new library.
- Names are case-insensitive only where the existing runtime already guarantees that behaviour. Do not silently change identifier semantics as part of a syntax cleanup.

## 2. Values and variables
Canonical declarations:
```trg
word playerName = "Sam"
num score = 10
toggle ready = true
```
- `word` is text, `num` is numeric, and `toggle` is boolean.
- `var` remains a supported inference-style declaration where the runtime supports it; do not replace it with `let`.
- Assignment always uses `=`.
- Arithmetic uses `+`, `-`, `*`, and `/`.
- Literal text passed to `say` must be quoted. An unquoted identifier in `say` must resolve to a declared variable; an unknown identifier contributes no output and produces a warning with a line number and a spelling suggestion when available.
- Numeric and boolean literals remain valid unquoted values in `say`.
- Use commas to separate output values with one space: `say "Hello", playerName`. A period inserts a newline. Adjacent values concatenate directly; `/` is division, not a text separator. The `+` operator is arithmetic, not text joining. Unquoted words are never implicit string literals in `say`.

## 3. Commands
Use the same order everywhere: command, target (when needed), then named properties or arguments.
```trg
say "Hello", name
say "Score:", score
move player x 10 y 20
color player #FF0000
size player 50
```
- A command that acts on an object names the object immediately after the command.
- Properties are named, not positional, whenever a command has multiple configurable properties.
- Property order is irrelevant: `x 10 y 20` and `y 20 x 10` mean the same thing.
- A property has one meaning across libraries. If two libraries need different concepts, use distinct property names rather than overloading one.
- Do not require redundant punctuation or braces.

## 4. Object creation
Object declarations use the object name first, then a creation expression, then named properties:
```trg
art player = create circle x 100 y 100 w 50 h 50 color #FF0000
art ground = create square x 0 y 400 w 800 h 50 color #00FF00
```
UI and art libraries should converge on this object/property model. Existing shorthand remains compatible until an explicit migration is shipped.

## 5. Blocks and control flow
All multi-statement blocks use parentheses. Braces are not part of canonical TRG syntax.
```trg
if score > 10 (
    say "Passed"
)
else (
    say "Try again"
)

while score < 100 (
    score = score + 1
)

every 16ms (
    move player x 1
)
```
- The opening parenthesis may follow the header or appear on the next line, consistently.
- `else if` and `else` attach to the preceding conditional.
- Indentation is for readability; parentheses define the block.
- Conditions use the same comparison and logical operators everywhere: `=`, `==`, `!=`/`≠`, `<`, `<=`, `>`, `>=`, `and`, `or`, `not`.

## 6. Libraries
Imports always use:
```trg
add (ui)
add (art)
add (physics)
add (audio)
```
A library may add commands, properties, and values, but must follow sections 1–5. Do not create a second import syntax for a new library.

## 7. Errors and tooling contract
- Parser, interpreter, VM, native compiler, and C runtime must agree on accepted syntax and evaluation.
- Errors identify the source line and column, the unexpected token, and a concise correction where possible.
- Studio autocomplete, syntax highlighting, snippets, and validation use the same canonical vocabulary as the manual. Autocomplete must include command names, subcommands, properties, keywords, and valid values; aliases may be offered as secondary completions.
- A syntax feature is not complete until it has parser/runtime tests and editor vocabulary coverage.
- Do not silently reinterpret valid existing programs. Compatibility aliases are deprecated only through a documented migration, never removed as part of a consistency-only change.

## 8. Anti-patterns
Do not introduce:
- braces for some blocks and parentheses for others;
- a different property order in each library;
- positional argument puzzles when named properties are clearer;
- multiple spellings for the same new operation;
- library-specific assignment operators;
- hidden indentation rules;
- examples that use syntax the current interpreter cannot run.

## 9. Definition of done for syntax changes
1. The canonical grammar is documented here.
2. Existing valid programs continue to work unless a separately approved breaking migration says otherwise.
3. Interpreter and VM tests cover the feature.
4. C frontend tests cover it when the C frontend claims support.
5. Desktop and Android Studio autocomplete/highlighting are updated in the same change.
6. `manual.txt`, `code.txt` command reference, and examples agree with the implementation.
7. Build and regression results are recorded; unrun tests are never described as passing.

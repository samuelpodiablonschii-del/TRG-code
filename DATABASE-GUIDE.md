# TRG-native database

TRG's `database` library is a small, file-backed record store with its own syntax. It is not SQL, does not embed a SQL parser, and does not require a database server.

## Quick start

```trg
use database
database "game.trgdb"

table players name:word score:num active:toggle
store players name "Ari" score 120 active true
store players name "Bea" score 95 active false

find players where score >= 100 into winners
say "Winners:" query_count

change players where name = "Bea" set score 110
sort players by score descending
count players into player_count
remove players where active = false

database save
```

## Commands

- `database "file.trgdb"` opens an existing database or creates it.
- `database save` writes changes to disk.
- `database begin` starts an in-memory transaction; changes are not written to disk until commit.
- `database commit` writes all transaction changes atomically at the database-file level and ends the transaction.
- `database rollback` discards every change made since `database begin` and restores the previous in-memory state.

Transactions cannot be nested. A transaction must be active before `commit` or `rollback`; opening a database is required before `begin`.
- `table NAME field:type ...` declares a table.
- `store TABLE field value [field value ...]` inserts a row.
- `find TABLE where FIELD OP VALUE into RESULT` returns matching row indexes.
- `change TABLE where FIELD OP VALUE set FIELD VALUE` updates all matching rows.
- `remove TABLE where FIELD OP VALUE` deletes all matching rows.
- `count TABLE into RESULT` returns the number of rows.
- `sort TABLE by FIELD ascending|descending` sorts and saves the table.
- `index create TABLE FIELD` builds an in-memory hash index for equality lookups on a field.
- `index drop TABLE FIELD` removes that index.

Indexes accelerate `find ... where FIELD = VALUE` lookups. Range comparisons continue to scan rows. Indexes are rebuilt on demand and invalidated by table mutations, so they do not change the on-disk database format.

Comparison operators: `=`, `!=`, `<`, `<=`, `>`, and `>=`.

## Field types

| Type | Meaning | Validation |
|---|---|---|
| `word` | Text | Any text |
| `num` | Number | Must parse as a number |
| `toggle` | Boolean | `true`, `false`, `1`, or `0` |
| `color` | Colour value | Stored as text |

Fields omitted by `store` are saved as empty values. Numeric comparisons use numeric ordering when both operands are numbers; otherwise comparisons use text ordering.

## Result variables

- `find` writes a list of matching row indexes to its result variable and sets `query_count`.
- `change` sets `changed_count`.
- `remove` sets `removed_count`.
- `store` sets `last_record` to the new row index.

## File compatibility and safety

New files use the versioned `TRGDB2` format, which persists field types. The runtime can still read older `TRGDB1` files; legacy columns are treated as `word`. Database paths are resolved inside the active TRG project directory. The current engine stores table rows in memory and writes the file when a mutation occurs or `database save` is called.

The older `table create`, `record`, and `row` commands remain available for compatibility.

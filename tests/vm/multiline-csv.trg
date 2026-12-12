// Regression test for RFC-style quoted CSV records spanning physical lines.
add (data)
data load "tests/vm/multiline.csv" entries
data rows entries row_count
assert_equal row_count 3
data save entries "tests/vm/multiline-output.csv"
data load "tests/vm/multiline-output.csv" reloaded
data rows reloaded reloaded_count
assert_equal reloaded_count 3
data show reloaded
say "CSV_MULTILINE_PASSED"

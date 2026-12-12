// Regression test for RFC-style quoted CSV records spanning physical lines.
add (data)
data load "tests/vm/multiline.csv" entries
data rows entries row_count
assert_equal row_count 3
data show entries
say "CSV_MULTILINE_PASSED"

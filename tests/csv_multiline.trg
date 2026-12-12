add (data)
data load "tests/multiline.csv" entries
data rows entries row_count
assert_equal row_count 3
data filter entries id = 2 selected
data rows selected selected_count
assert_equal selected_count 1
say "TRG_CSV_MULTILINE_PASSED"

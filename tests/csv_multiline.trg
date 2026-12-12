add (data)
data load "multiline.csv" entries
data rows entries row_count
assert_equal row_count 3
data filter entries id == 2 selected
data rows selected selected_count
assert_equal selected_count 1
data save entries "multiline-output.csv"
data load "multiline-output.csv" reloaded
data rows reloaded reloaded_count
assert_equal reloaded_count 3
data show reloaded
say "TRG_CSV_MULTILINE_PASSED"

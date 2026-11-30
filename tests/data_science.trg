// TRG data-science regression test
add (data)

data load "tests/students.csv" students
data rows students row_count
data columns students column_count
data mean students score average_score
data median students score middle_score
data std students score score_spread
data filter students score >= 80 high_scores
data rows high_scores high_count
data sort high_scores score descending
data unique students grade grades
data group students grade grade_counts
data join students students grade grade joined_students
data rows joined_students joined_count
data show high_scores
data save high_scores "tests/high-scores-output.csv"

say "DATA_ROWS=" row_count
say "DATA_COLUMNS=" column_count
say "DATA_MEAN=" average_score
say "DATA_MEDIAN=" middle_score
say "DATA_STD=" score_spread
say "DATA_FILTERED_ROWS=" high_count
say "DATA_GRADES=" grades
say "DATA_JOINED_ROWS=" joined_count
say "TRG_DATA_SCIENCE_TEST_COMPLETE"

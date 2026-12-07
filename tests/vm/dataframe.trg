// Portable CSV loading, filtering, statistics, grouping, joining, sorting, and saving.
add (data)
data load "tests/students.csv" students
data rows students row_count
data columns students column_count
data mean students score average
data median students score median_score
data std students score deviation
data filter students score >= 80 high_scores
data rows high_scores high_count
data sort high_scores score descending
data unique students grade grades
length grades grade_count
data group students grade grade_counts
dict_get grade_counts A grade_a_count
data join students students grade grade joined
data rows joined joined_count
data save high_scores "tests/vm/high-scores-output.csv"

if average < 84.19 (
    say "ERROR mean"
)
if average > 84.21 (
    say "ERROR mean"
)
if deviation < 11.31 (
    say "ERROR std"
)
if deviation > 11.33 (
    say "ERROR std"
)
say row_count
say column_count
say average
say median_score
say high_count
say grade_count
say grade_a_count
say joined_count
say "DATAFRAME_TESTS_PASSED"

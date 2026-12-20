// Regression coverage for the ten newly added focused utility libraries.
add (matrix)
matrix_transpose "1,2;3,4" 2 2 matrix_result
assert_equal matrix_result "1,3;2,4"

add (signal)
signal_smooth "1,2,3,4" 2 signal_result
assert_equal signal_result "1,1.5,2.5,3.5"

add (textsearch)
textsearch_distance "kitten" "sitting" text_distance
assert_equal text_distance 3

add (datecalc)
datecalc_days_between "2024-02-28" "2024-03-01" date_difference
assert_equal date_difference 2

add (unitsx)
unitsx_convert 100 "cm" "m" metres
assert_equal metres 1

add (graph)
graph_degree "A-B,A-C,B-C" "A" degree
assert_equal degree 2

add (statisticsx)
statisticsx_percentile "1,2,3,4,5" 50 median_value
assert_equal median_value 3

add (sortx)
sortx_numeric "3,1,2" sorted_values
assert_equal sorted_values "1,2,3"

add (simulation)
simulation_euler_step 0 2 2 1 next_position next_velocity
assert_equal next_position 3
assert_equal next_velocity 4

add (algebra)
algebra_quadratic_roots 1 -3 2 root_one root_two
assert_equal root_one 1
assert_equal root_two 2

say "TRG_FOCUSED_UTILITY_LIBRARIES_PASSED"

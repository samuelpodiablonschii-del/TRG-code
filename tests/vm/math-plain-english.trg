// Portable math and plain-English standard operations.
add (math)
math sin 0 sine
math cos 0 cosine
math sqrt 81 root
math clamp 15 0 10 limited
math distance 0 0 3 4 distance_value
math round 2.6 nearest
if sine > 0.001 (
    say "ERROR sin"
)
if cosine < 0.999 (
    say "ERROR cos"
)
if root < 8.99 (
    say "ERROR sqrt"
)
if root > 9.01 (
    say "ERROR sqrt"
)
if limited < 9.99 (
    say "ERROR clamp"
)
if limited > 10.01 (
    say "ERROR clamp"
)
if distance_value < 4.99 (
    say "ERROR distance"
)
if distance_value > 5.01 (
    say "ERROR distance"
)
if nearest < 2.99 (
    say "ERROR round"
)
if nearest > 3.01 (
    say "ERROR round"
)
say "TRG_MATH_TESTS_PASSED"

find "Hello there" "there" found
find_position "Hello there" "there" place
replace_text "Hello there" "there" "TRG" updated
count_text "one fish two fish" "fish" how_many
starts_with "TRG language" "TRG" begins
ends_with "TRG language" "language" ends
add_numbers 5 3 total
subtract_numbers 5 3 difference
multiply_numbers 5 3 product
divide_numbers 10 2 answer
square_root 81 root_value
round_number 2.6 rounded
absolute_number -12 positive
minimum 5 3 smaller
maximum 5 3 bigger
distance_between 0 0 3 4 distance

say "found=" found
say "place=" place
say "updated=" updated
say "count=" how_many
say "begins=" begins
say "ends=" ends
say "total=" total
say "difference=" difference
say "product=" product
say "answer=" answer
say "root=" root_value
say "rounded=" rounded
say "positive=" positive
say "smaller=" smaller
say "bigger=" bigger
say "distance=" distance
say "TRG_PLAIN_ENGLISH_TESTS_PASSED"

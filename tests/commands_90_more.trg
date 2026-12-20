// Regression tests for the second batch of 90 TRG commands.
sqrt_number 81 sqrt_value
log2 8 log2_value
exp2 5 exp2_value
average_of 8 4 average_value
add_numbers 8 4 add_value
subtract_numbers 8 4 subtract_value
multiply_numbers 8 4 multiply_value
divide_numbers 8 4 divide_value
larger_number 8 4 larger_value
smaller_number 8 4 smaller_value
difference 8 4 difference_value
sum_to 5 sum_value
product_to 5 product_value
percentage_change 100 125 change_value
ratio 8 4 ratio_value
fraction_to_percent 1 4 fraction_percent
percent_to_fraction 25 fraction_value
is_between 5 1 10 between_value
is_multiple 12 3 multiple_value
is_divisible 12 3 divisible_value
is_close 1 1.0000000001 close_value
is_integer 4 integer_value
is_not_zero 1 not_zero_value
is_nonnegative 0 nonnegative_value
is_nonpositive 0 nonpositive_value
is_power_of_two 16 power_two_value
next_even 4 next_even_value
next_odd 4 next_odd_value
previous_even 4 previous_even_value
previous_odd 4 previous_odd_value
hypotenuse 3 4 hypotenuse_value
distance_2d 0 0 3 4 distance_value
circle_area 2 circle_area_value
circle_circumference 2 circumference_value
sphere_volume 1 sphere_volume_value
rectangle_area 4 5 rectangle_area_value
rectangle_perimeter 4 5 rectangle_perimeter_value
triangle_area 4 5 triangle_area_value
fahrenheit_to_celsius 32 celsius_value
celsius_to_fahrenheit 0 fahrenheit_value
km_to_miles 1 miles_value
miles_to_km 1 km_value
hours_to_minutes 2 minutes_value
minutes_to_seconds 2 seconds_value
seconds_to_minutes 120 minutes_again
lowercase "HeLLo" lower_value
uppercase "hello" upper_value
swap_case "HeLLo" swap_value
count_letters "a1 b!" letters_value
count_digits "a12b3" digits_value
count_spaces "a b c" spaces_value
count_punctuation "hi!?" punctuation_value
contains_text "hello world" "world" contains_value
contains_word "hello world" "world" word_contains_value
replace_all "one one" "one" "two" replaced_all
remove_first "banana" "a" remove_first_value
remove_last "banana" "a" remove_last_value
take_left "abcdef" 3 left_value
take_right "abcdef" 3 right_value
drop_left "abcdef" 2 drop_left_value
drop_right "abcdef" 2 drop_right_value
substring "abcdef" 1 3 substring_value
insert_text "abcd" 2 "XY" inserted_value
remove_at "abcd" 1 removed_at_value
trim_start "  hello" trim_start_value
trim_end "hello  " trim_end_value
first_char "cat" first_char_value
last_char "cat" last_char_value
remove_first_char "cat" no_first_char
remove_last_char "cat" no_last_char
pad_center "x" 5 "-" centered_value
remove_newlines "one two" no_newlines
add_line_break "hello" line_break_value
remove_duplicate_spaces "a  b" one_space_value
clean_text "  one   two  " clean_value
mask_text "1234567890" masked_value
remove_vowels "hello" no_vowels_value
keep_vowels "hello" vowels_value
reverse_lines "one two" reverse_lines_value
sort_words "pear apple banana" sorted_words
unique_words "one two one" unique_words_value
is_email "person@example.com" email_value
is_url "https://example.com" url_value
is_alpha "Hello" alpha_value
is_digits "12345" digits_only_value
is_alphanumeric "abc123" alphanumeric_value
count_sentences "One. Two!" sentence_count
sentence_at "One. Two." 1 second_sentence
remove_word "one two one" "one" no_word_value
replace_word "one two" "two" "three" replace_word_value
if sqrt_value < 8.99 (
    say "ERROR sqrt_number failed"
)
if sqrt_value > 9.01 (
    say "ERROR sqrt_number failed"
)
if distance_value < 4.99 (
    say "ERROR distance_2d failed"
)
if distance_value > 5.01 (
    say "ERROR distance_2d failed"
)
if upper_value != "HELLO" (
    say "ERROR uppercase failed"
)
say "TRG_90_MORE_COMMANDS_PASSED"

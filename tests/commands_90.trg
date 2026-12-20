// Regression coverage for the 90 added numeric and text commands.
square 5 sq
assert_equal sq 25
cube 3 cb
assert_equal cb 27
factorial 5 fac
assert_equal fac 120
is_even 4 even
assert_equal even true
is_odd 5 odd
assert_equal odd true
is_prime 97 prime
assert_equal prime true
is_whole 3.5 whole
assert_equal whole false
sign -4 sign_value
assert_equal sign_value -1
reciprocal 4 reciprocal_value
assert_equal reciprocal_value 0.25
radians 180 radians_value
assert_equal radians_value 3.141592653589793
degrees 3.141592653589793 degrees_value
assert_equal degrees_value 180
logarithm 2 log_value
assert_equal log_value 0.6931471805599453
log10 100 log10_value
assert_equal log10_value 2
exponential 0 exp_value
assert_equal exp_value 1
sine 0 sine_value
assert_equal sine_value 0
cosine 0 cosine_value
assert_equal cosine_value 1
tangent 0 tangent_value
assert_equal tangent_value 0
asin 0 asin_value
assert_equal asin_value 0
acos 1 acos_value
assert_equal acos_value 0
atan 0 atan_value
assert_equal atan_value 0
sinh 0 sinh_value
assert_equal sinh_value 0
cosh 0 cosh_value
assert_equal cosh_value 1
tanh 0 tanh_value
assert_equal tanh_value 0
cube_root -8 cbrt_value
assert_equal cbrt_value -2
round_down 2.9 down_value
assert_equal down_value 2
round_up 2.1 up_value
assert_equal up_value 3
round_nearest 2.5 nearest_value
assert_equal nearest_value 3
absolute -9 abs_value
assert_equal abs_value 9
percentage 200 15 percentage_value
assert_equal percentage_value 30
percent_of 30 200 percent_value
assert_equal percent_value 15
power 2 3 power_value
assert_equal power_value 8
remainder 10 3 remainder_value
assert_equal remainder_value 1
midpoint 2 4 midpoint_value
assert_equal midpoint_value 3
distance_3d 0 0 0 1 2 2 distance_value
assert_equal distance_value 3
clamp_number 15 0 10 clamped
assert_equal clamped 10
round_to 3.14159 2 rounded
assert_equal rounded 3.14
minimum 4 7 min_value
assert_equal min_value 4
maximum 4 7 max_value
assert_equal max_value 7
is_positive 1 positive
assert_equal positive true
is_negative -1 negative
assert_equal negative true
is_zero 0 zero_value
assert_equal zero_value true
is_finite 5 finite_value
assert_equal finite_value true
to_binary 10 binary_value
assert_equal binary_value "1010"
to_octal 8 octal_value
assert_equal octal_value "10"
to_hex 255 hex_value
assert_equal hex_value "FF"
capitalize "hello world" cap_value
assert_equal cap_value "Hello World"
title_case "hello world" title_value
assert_equal title_value "Hello World"
reverse_text "abc" reverse_value
assert_equal reverse_value "cba"
trim_text "  hi  " trim_value
assert_equal trim_value "hi"
starts_with "hello" "he" starts_value
assert_equal starts_value true
ends_with "hello" "lo" ends_value
assert_equal ends_value true
count_words "one two three" word_count
assert_equal word_count 3
count_lines "one\ntwo" line_count
assert_equal line_count 2
first_word "one two" first_value
assert_equal first_value "one"
last_word "one two" last_value
assert_equal last_value "two"
remove_spaces "a b c" no_spaces
assert_equal no_spaces "abc"
count_chars "abc" char_count
assert_equal char_count 3
word empty_input = "   "
is_empty empty_input empty_value
assert_equal empty_value true
is_number "12.5" number_value
assert_equal number_value true
is_uppercase "ABC" uppercase_value
assert_equal uppercase_value true
is_lowercase "abc" lowercase_value
assert_equal lowercase_value true
repeat_text "ha" 3 repeated
assert_equal repeated "hahaha"
pad_left "7" 3 "0" left_padded
assert_equal left_padded "007"
pad_right "7" 3 "0" right_padded
assert_equal right_padded "700"
char_at "cat" 1 character
assert_equal character "a"
word_at "one two" 1 selected_word
assert_equal selected_word "two"
find_text "hello" "ll" found_index
assert_equal found_index 2
before_text "hello world" " " before_value
assert_equal before_value "hello"
after_text "hello world" " " after_value
assert_equal after_value "world"
remove_text "hello" "l" removed_text
assert_equal removed_text "helo"
replace_first "hello" "l" "x" replaced_text
assert_equal replaced_text "hexlo"
reverse_words "one two" reversed_words
assert_equal reversed_words "two one"
normalize_spaces " one  two " normalized
assert_equal normalized "one two"
add_prefix "world" "hello " prefixed
assert_equal prefixed "hello world"
add_suffix "hello" "!" suffixed
assert_equal suffixed "hello!"
word quoted_text = "'hi'"
strip_quotes quoted_text unquoted
assert_equal unquoted "hi"
remove_digits "a1b2" no_digits
assert_equal no_digits "ab"
remove_letters "a1b2" no_letters
assert_equal no_letters "12"
keep_digits "a1b2" only_digits
assert_equal only_digits "12"
keep_letters "a1b2" only_letters
assert_equal only_letters "ab"
remove_punctuation "hi!" no_punctuation
assert_equal no_punctuation "hi"
slugify "Hello World" slug
assert_equal slug "hello-world"
snake_case "Hello World" snake
assert_equal snake "hello_world"
camel_case "hello world" camel
assert_equal camel "helloWorld"
kebab_case "Hello World" kebab
assert_equal kebab "hello-world"
initials "Ada Lovelace" initials_value
assert_equal initials_value "A.L."
count_vowels "hello" vowel_count
assert_equal vowel_count 2
count_consonants "hello" consonant_count
assert_equal consonant_count 3
is_palindrome "Never odd or even" palindrome
assert_equal palindrome true
duplicate_text "ha" duplicate_value
assert_equal duplicate_value "haha"
say "TRG_90_COMMANDS_PASSED"

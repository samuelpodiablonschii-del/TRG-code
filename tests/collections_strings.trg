// Regression tests for the expanded TRG list and string commands.
list fruits = "apple", "banana"
insert fruits 1 "pear"
get fruits 1 selected
index_of selected "ea" found_at
pop fruits last_item
join fruits ", " joined
split "red|green|blue" "|" colors
trim "  hello TRG  " clean_text
substring "TRG language" 0 3 prefix
contains clean_text "TRG" has_trg
length colors color_count

say "selected=" selected
say "found_at=" found_at
say "last_item=" last_item
say "joined=" joined
say "color_count=" color_count
say "clean_text=" clean_text
say "prefix=" prefix
say "has_trg=" has_trg
word person = "Ada"
num score = 98.7654
say "hello ${person}, score=${score}"
format "player=${person}" player_label
format_number score 2 formatted_score
if player_label = "player=Ada" (
    if formatted_score = "98.77" (
        say "TRG_STRING_INTERPOLATION_PASSED"
    )
)
list numbers = 5, 2, 5, 1, 2
sort numbers asc
unique numbers
join numbers "," unique_numbers
if unique_numbers = "1,2,5" (
    say "TRG_SORT_UNIQUE_PASSED"
)
reverse numbers
get numbers 0 highest
if highest = 5 (
    say "TRG_REVERSE_PASSED"
)

list plain_values = "first"
add "second" to plain_values
peek at plain_values into plain_first
take from plain_values into plain_last
if plain_first = "first" (
    if plain_last = "second" (
        say "TRG_PLAIN_LIST_SYNTAX_PASSED"
    )
)

stack history
add "first" to history
add "second" to history
peek at history into latest
take from history into removed
if latest = "second" (
    if removed = "second" (
        say "TRG_STACK_PASSED"
    )
)

queue tasks
add "one" to tasks
add "two" to tasks
peek at tasks into next_task
take from tasks into completed_task
if next_task = "one" (
    if completed_task = "one" (
        say "TRG_QUEUE_PASSED"
    )
)

set_create names
set_add names "Ada"
set_add names "Grace"
set_add names "Ada"
set_has names "Grace" has_grace
set_count names names_count
if has_grace = true (
    if names_count = 2 (
        say "TRG_SET_PASSED"
    )
)

define double_value item (
    return item * 2
)
map numbers double_value doubled
join doubled "," doubled_text
if doubled_text = "10,4,2" (
    say "TRG_MAP_PASSED"
)
define is_large item (
    if item > 3 (
        return true
    )
    return false
)
filter numbers is_large large_values
length large_values large_count
if large_count = 1 (
    say "TRG_FILTER_PASSED"
)

num closure_offset = 7
lambda add_offset value (
    return value + closure_offset
)
add_offset 5 -> closure_result
if closure_result = 12 (
    say "TRG_LAMBDA_CAPTURE_PASSED"
)
function add_offset_alias = add_offset
add_offset_alias 3 -> alias_result
if alias_result = 10 (
    say "TRG_FUNCTION_ALIAS_PASSED"
)

num closure_counter = 0
lambda increment_counter amount (
    closure_counter = closure_counter + amount
    return closure_counter
)
increment_counter 2 -> first_count
increment_counter 3 -> second_count
if second_count = 5 (
    say "TRG_CLOSURE_STATE_PASSED"
)

type_of names set_type
exists missing_variable missing_exists
if set_type = "set" (
    if missing_exists = false (
        say "TRG_INTROSPECTION_PASSED"
    )
)
assert names_count = 2
assert_equal second_count 5
test begin "TRG collection tools"
test assert names_count = 2
test equal second_count 5
test summary

import "module_math.trg" as math
dict_get math "answer" module_answer
math.multiply 3 -> module_result
assert_equal module_answer 42
assert_equal module_result 18
if module_answer = 42 (
    if module_result = 18 (
        say "TRG_MODULE_IMPORT_PASSED"
    )
)
try (
    math.secret 3 -> private_result
)
catch module_error (
    if module_error != "" (
        say "TRG_MODULE_PRIVATE_PASSED"
    )
)

random 7 7 into fixed_roll
assert_equal fixed_roll 7
say "TRG_INTO_DESTINATION_PASSED"

say "TRG_FEATURE_TESTS_PASSED"

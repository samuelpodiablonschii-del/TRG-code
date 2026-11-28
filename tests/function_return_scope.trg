// Function return values, parameter passing, and local-scope regression test.
define add_bonus amount (
    num private_value = 100
    return amount + 5
)

add_bonus 3 -> result
if result = 8 (
    if private_value = 100 (
        say "ERROR function-local variable leaked"
    )
    else (
        say "TRG_FUNCTION_RETURN_SCOPE_PASSED"
    )
)
else (
    say "ERROR function return value was incorrect"
)

list source_list = 1, 2
define pass_list value (
    return value
)
pass_list source_list -> returned_list
get returned_list 0 first_item
if first_item = 1 (
    say "TRG_TYPED_LIST_ARGUMENT_PASSED"
)
else (
    say "ERROR function lost typed list argument"
)

dictionary player
dict_set player score 10
define pass_dictionary value (
    return value
)
pass_dictionary player -> copied_player
dict_get copied_player score dictionary_score
if dictionary_score = 10 (
    say "TRG_TYPED_DICTIONARY_ARGUMENT_PASSED"
)
else (
    say "ERROR function lost typed dictionary argument"
)


// Declaration keywords are case-insensitive inside function scopes too.
DEFINE mixed_case_scope (
    NUM private_value = 41
    RETURN private_value
)
mixed_case_scope -> mixed_result
if mixed_result = 41 (
    if private_value = 41 (
        say "ERROR mixed-case function-local declaration leaked"
    )
    else (
        say "TRG_CASE_INSENSITIVE_SCOPE_PASSED"
    )
)
else (
    say "ERROR mixed-case function declaration returned the wrong value"
)

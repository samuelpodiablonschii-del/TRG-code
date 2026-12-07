forward_add 5 -> forward_result
say forward_result

define forward_add value (
    return value + 2
)

// Function frames, nested calls, return values, and recursive calls.
num private_value = 7

define add_bonus amount (
    num private_value = 100
    return amount + 5
)

add_bonus 3 -> bonus
say bonus
say private_value

define double_value value (
    return value * 2
)

define compute_value value (
    double_value value -> intermediate
    return intermediate + 1
)

compute_value 4 -> computed
say computed

define factorial n (
    if n <= 1 (
        return 1
    )
    decrease n
    factorial n -> partial
    return partial * (n + 1)
)

factorial 5 -> factorial_result
say factorial_result

num closure_offset = 7
lambda add_offset value (
    return value + closure_offset
)
add_offset 5 -> closure_result
function add_offset_alias = add_offset
add_offset_alias 3 -> alias_result
say closure_result
say alias_result

num closure_counter = 0
lambda increment_counter amount (
    closure_counter = closure_counter + amount
    return closure_counter
)
increment_counter 2 -> first_count
increment_counter 3 -> second_count
say first_count
say second_count

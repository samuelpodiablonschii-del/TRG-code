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

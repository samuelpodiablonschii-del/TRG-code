// Import exported module values and functions.
import "../module_math.trg" as math
dict_get math "answer" module_answer
math.multiply 3 -> module_result
say module_answer
say module_result

try (
    math.secret 3 -> private_result
)
catch module_error (
    if module_error != "" (
        say "private-function-hidden"
    )
)

// Example isolated module. Only answer and multiply are exported.
num private_factor = 6
num answer = 42
export answer

define helper value (
    return value * private_factor
)

define multiply value (
    num multiplied = 0
    helper value -> multiplied
    return multiplied
)
export multiply

define secret value (
    return value + 100
)

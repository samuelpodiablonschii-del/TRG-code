// Exceptions, assertions, and existence checks.
num value = 1
try (
    assert_equal value 2
)
catch error (
    contains error "assert_equal failed" assertion_caught
    say assertion_caught
)

try (
    throw "explicit failure"
)
catch message (
    contains message "explicit failure" throw_caught
    say throw_caught
)

assert true
assert_equal 3 3
exists value value_exists
exists missing missing_exists
say value_exists
say missing_exists

test begin "portable VM assertions"
test assert value = 1
test equal value 1
test summary

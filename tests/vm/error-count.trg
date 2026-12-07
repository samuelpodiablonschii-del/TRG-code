missing_command

num observed = error_count
if observed = 1 (
    say "one-uncaught-error"
)

try (
    another_missing_command
)
catch failure (
    num caught = error_count
    if caught = 2 (
        say "two-total-errors"
    )
)

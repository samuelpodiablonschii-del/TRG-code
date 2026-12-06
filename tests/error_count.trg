missing_command

num observed = error_count
if observed = 1 (
    say "TRG_ERROR_COUNT_UNCAUGHT_PASSED"
)

try (
    another_missing_command
)
catch failure (
    num caught = error_count
    if caught = 2 (
        say "TRG_ERROR_COUNT_CAUGHT_PASSED"
    )
)

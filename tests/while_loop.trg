// Both keywords must execute the same condition-controlled loop semantics.
num while_count = 0
while while_count < 3 (
    increase while_count
)

num loop_count = 0
loop loop_count < 2 (
    increase loop_count
)

num break_count = 0
while break_count < 10 (
    increase break_count
    if break_count = 4 (
        break
    )
)

num outer_count = 0
num inner_count = 0
while outer_count < 2 (
    increase outer_count
    inner_count = 0
    loop inner_count < 2 (
        increase inner_count
    )
)

if while_count = 3 and loop_count = 2 and break_count = 4 and outer_count = 2 and inner_count = 2 (
    say "TRG_WHILE_AND_LOOP_PASSED"
)
else (
    say "ERROR while and loop did not behave identically"
)

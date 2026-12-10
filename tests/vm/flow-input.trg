num count = 0
while count < 10 (
    increase count
    if count = 3 (
        continue
    )
    if count = 6 (
        break
    )
    say count
)
num loop_count = 0
loop loop_count < 3 (
    increase loop_count
)
say loop_count
repeat 4 (
    say "tick"
    break
)
ask "Name?" name
say "Hello" name

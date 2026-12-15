// Regression coverage for fixed-count repeat and numeric shorthand.
num score = 0
score += 2
score++

num repetitions = 0
repeat 10
(
    repetitions++
)

num nested = 0
repeat 2
(
    repeat 3
    (
        nested += 1
    )
)

test begin "repeat and increment"
test equal score 3
test equal repetitions 10
test equal nested 6
test summary

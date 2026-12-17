// Regression test for parenthesized multiline executable code variables.
num flag = 1
code hehe = (
    if flag = 1 (
        say "hi"
    )
    say "nah"
)

hehe
say "TRG_CODE_BLOCKS_PASSED"

// A code variable's numeric say-expression can be checked without printing during the condition.
num a = 5
num b = 10
code add1 = (
    say a + b
)
if add1 = 15 (
    add1
)
say "TRG_CODE_BLOCK_CONDITION_PASSED"

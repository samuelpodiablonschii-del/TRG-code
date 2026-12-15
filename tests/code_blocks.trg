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

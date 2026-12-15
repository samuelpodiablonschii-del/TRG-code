// Regression test: comma and period are text separators; slash is division.
code lebleb = (
    say "lebleb"
)
word mk = hi

lebleb
say "lebleb" , hi
say "first" . "second"
say 8 / 2
say "TRG_CODE_TEST_PASSED"


// Named code expressions are evaluated using current variables.
num Num1 = 2
num Num2 = 3
word operator = "add"
num answer
word question
code add = Num1 + Num2
code subtract = Num1 - Num2
num divided = 8 / 2

if operator = "add" (
    answer = add
    question = Num1 , "+" , Num2 , "="
)
else if operator = "subtract" (
    answer = subtract
    question = Num1 , "-" , Num2 , "="
)
say question , answer

operator = "subtract"
if operator = "add" (
    answer = add
    question = Num1 , "+" , Num2 , "="
)
else if operator = "subtract" (
    answer = subtract
    question = Num1 , "-" , Num2 , "="
)
say question , answer
say divided
say "TRG_CODE_EXPRESSION_TEST_PASSED"

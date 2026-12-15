// Regression test for executable code variables and explicit say separators.
code lebleb = say "lebleb"
word mk = hi

lebleb mk
say "lebleb" / hi
say "TRG_CODE_TEST_PASSED"


// Regression: named code expressions evaluate using current variables.
num Num1 = 2
num Num2 = 3
word operator = "add"
num answer
word question
code add = Num1 + Num2
code subtract = Num1 - Num2

if operator = "add" (
    answer = add
    question = Num1 / "+" / Num2 / "="
)
else if operator = "subtract" (
    answer = subtract
    question = Num1 / "-" / Num2 / "="
)
say question / answer

operator = "subtract"
if operator = "add" (
    answer = add
    question = Num1 / "+" / Num2 / "="
)
else if operator = "subtract" (
    answer = subtract
    question = Num1 / "-" / Num2 / "="
)
say question / answer
say "TRG_CODE_EXPRESSION_TEST_PASSED"

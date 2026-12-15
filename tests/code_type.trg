// Regression test for executable code variables and explicit say separators.
code lebleb = say "lebleb"
word mk = hi

lebleb mk
say "lebleb" / hi
say "TRG_CODE_TEST_PASSED"


 // Regression: code expressions are evaluated against current variables.
num left = 2
num right = 3
num total
word equation
code add = left + right
total = add
equation = left / "+" / right / "="
if total = 5 (
    say equation / total
)
else (
    say "ERROR code expression was not evaluated"
)
say "TRG_CODE_EXPRESSION_TEST_PASSED"

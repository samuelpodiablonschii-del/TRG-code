// Beginner syntax regression test.
let player = "Sam"
let score = 10
let ready = true

print "PLAYER=" player
print "SCORE=" score
print "READY=" ready

score = score + 5
print "UPDATED=" score

if ready = true (
    print "TRG_BEGINNER_TESTS_PASSED"
)
else (
    print "TRG_BEGINNER_TESTS_FAILED"
)


if orientation = "landscape" (
    say "TRG_ORIENTATION_LANDSCAPE_PASSED"
)
if aspect_ratio = "16:9" (
    say "TRG_ASPECT_RATIO_16_9_PASSED"
)


// Condition parser regressions: symbols inside text, grouped maths,
// logical precedence, and both word and symbolic operators.
word condition_text = "left > right and x = y"
num condition_left = 2
num condition_right = 3
toggle condition_enabled = true

if condition_text = "left > right and x = y" (
    say "TRG_CONDITION_QUOTED_TEXT_PASSED"
)
else (
    say "ERROR condition parser split a quoted string"
)

if (condition_left + 1) = condition_right (
    say "TRG_CONDITION_PARENTHESES_PASSED"
)
else (
    say "ERROR condition parser failed a grouped arithmetic expression"
)

if condition_left < condition_right and condition_right <= 3 (
    say "TRG_CONDITION_AND_PASSED"
)
else (
    say "ERROR condition parser failed AND comparisons"
)

if false or true and condition_enabled (
    say "TRG_CONDITION_PRECEDENCE_PASSED"
)
else (
    say "ERROR condition parser used incorrect logical precedence"
)

if not false and !false (
    say "TRG_CONDITION_NEGATION_PASSED"
)
else (
    say "ERROR condition parser failed logical negation"
)

if "a > b" == "a > b" (
    say "TRG_CONDITION_QUOTED_SYMBOLS_PASSED"
)
else (
    say "ERROR condition parser treated quoted comparison symbols as operators"
)

if false || (condition_left < condition_right) && true (
    say "TRG_CONDITION_SYMBOLIC_LOGIC_PASSED"
)
else (
    say "ERROR condition parser failed symbolic logical operators"
)

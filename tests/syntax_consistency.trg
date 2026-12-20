// TRG syntax consistency regression test.
// Exercises canonical declarations, assignment, command arguments, and blocks.
word playerName = "Sam"
num score = 10
var inferredScore = 15
toggle ready = true

score = score + 5

if ready = true (
    say "PLAYER=" playerName
    say "SCORE=" score
    say "INFERRED=" inferredScore
)
else (
    say "ERROR: readiness block failed"
)

if score = 15 and ready = true (
    say "TRG_SYNTAX_CONSISTENCY_PASSED"
)
else (
    say "ERROR: canonical expression syntax failed"
)

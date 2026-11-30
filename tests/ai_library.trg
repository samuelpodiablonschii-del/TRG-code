// Test the built-in beginner AI library with a small OR classifier.
add (ai)

ai create gate 2
ai teach gate 0;0 0
ai teach gate 0;1 1
ai teach gate 1;0 1
ai teach gate 1;1 1
ai train gate 3000 0.1
ai evaluate gate training_accuracy training_mse
ai save gate "tests/gate.trgai"
ai load "tests/gate.trgai" restored_gate
ai classify restored_gate 1;0 restored_on

ai classify gate 0;0 off
ai classify gate 1;0 on
if off = true (
    say "ERROR AI incorrectly classified zero inputs as true"
)
if on = false (
    say "ERROR AI failed to recognise the OR input"
)
say "AI_OR_OFF=" off
say "AI_OR_ON=" on
say "AI_TRAINING_ACCURACY=" training_accuracy
say "AI_TRAINING_MSE=" training_mse
say "AI_RESTORED_ON=" restored_on
say "TRG_AI_TESTS_PASSED"

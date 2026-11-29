// Language semantics: namespaces, lexical scope, assignment direction and power associativity.
use manual
register total num
register_add total 7
if total = 7 (
    say "TRG_CANONICAL_REGISTER_ADD_PASSED"
)
else (
    say "ERROR canonical register_add failed"
)

num power = 2 ^ 3 ^ 2
num negative_power = -2 ^ 2
if power = 512 (
    say "TRG_POWER_RIGHT_ASSOCIATIVITY_PASSED"
)
else (
    say "ERROR exponentiation was not right-associative"
)
if negative_power = -4 (
    say "TRG_UNARY_POWER_PRECEDENCE_PASSED"
)
else (
    say "ERROR unary sign precedence failed"
)

num base_value = 5
num assigned_value = 0
set assigned_value = base_value + 2
if assigned_value = 7 (
    say "TRG_EXPLICIT_ASSIGNMENT_PASSED"
)
else (
    say "ERROR explicit set assignment failed"
)

num global_counter = 1
define increment_global (
    global_counter = global_counter + 1
)
define inspect_private (
    if private_secret = "inside" (
        say "ERROR nested function accessed a caller-local variable"
    )
    else (
        say "TRG_CALLER_LOCAL_ISOLATION_PASSED"
    )
)
define inspect_outer (
    word private_secret = "inside"
    inspect_private
    increment_global
    if private_secret = "inside" (
        say "TRG_CALLER_LOCAL_REMAINS_LOCAL_PASSED"
    )
    else (
        say "ERROR caller local changed unexpectedly"
    )
)
inspect_outer
if global_counter = 2 (
    say "TRG_GLOBAL_WRITE_THROUGH_PASSED"
)
else (
    say "ERROR global write was not visible"
)

define read_global_shadow (
    return global_counter
)
define shadow_global (
    num global_counter = 99
    read_global_shadow -> observed_global
    if observed_global = 2 (
        say "TRG_LEXICAL_GLOBAL_SHADOWING_PASSED"
    )
    else (
        say "ERROR nested function read the caller local instead of the global"
    )
    if global_counter = 99 (
        say "TRG_FUNCTION_LOCAL_SHADOW_PASSED"
    )
    else (
        say "ERROR function local was overwritten"
    )
)
shadow_global
if global_counter = 2 (
    say "TRG_GLOBAL_RESTORED_AFTER_SCOPE_PASSED"
)
else (
    say "ERROR local shadow leaked into global scope"
)

struct Player (
    word name = "Ada"
    num score = 4
)
new Player hero
if hero.score = 4 (
    say "TRG_STRUCT_DECLARATION_PASSED"
)
else (
    say "ERROR struct declaration failed"
)

// Recoverable runtime errors should not abort the containing program or count as unhandled.
num recovery_result = 0
try (
    unknown_recovery_probe_command
    recovery_result = 99
)
catch caught_error (
    recovery_result = 7
    if caught_error = "" (
        say "ERROR try/catch did not expose the error message"
    )
)
if recovery_result = 7 (
    say "TRG_TRY_CATCH_RECOVERY_PASSED"
)
else (
    say "ERROR try/catch did not recover"
)

try (
    throw "intentional test exception"
)
catch thrown_message (
    if thrown_message = "intentional test exception" (
        say "TRG_THROW_CATCH_PASSED"
    )
)

say "TRG_LANGUAGE_DESIGN_PASSED"

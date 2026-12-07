// Core TRGVM smoke test: values, arithmetic, conditions, and loops.
word title = Portable TRG VM
num count = 2
num computed = 2 + 3 * 4
say computed
num powered = 2 ^ 3 ^ 2
num rooted = sqrt(81)
say powered
say rooted
set computed = computed - 4
say computed
say Starting / title
increase count
say count
if count = 3 (
    say if branch
)
else if count = 4 (
    say else-if branch
)
else (
    say else branch
)
repeat 3 (
    say tick
)
while count > 0 (
    decrease count
)
say finished
// Boolean operators must skip the unused side.
if false and (1 / 0 = 0) (
    say "short-circuit-failed-and"
)
if true or (1 / 0 = 0) (
    say "short-circuit-ok"
)
if true and (2 + 2 = 4) (
    say "short-circuit-and"
)
if false or (2 + 2 = 4) (
    say "short-circuit-or"
)

if false && (1 / 0 = 0) (
    say "symbolic-short-circuit-failed"
)
if true || (1 / 0 = 0) (
    say "symbolic-or-ok"
)
if true && (3 * 3 = 9) (
    say "symbolic-and-ok"
)
if false || (3 * 3 = 9) (
    say "symbolic-fallback-ok"
)

toggle ready
color default_color
color accent = #ABCDEF
toggle enabled = true
if ready = false (
    say "toggle-default-false"
)
if enabled = true (
    say "toggle-explicit-true"
)
say default_color
say accent

num direct_score = 10
direct_score = direct_score + 2
word direct_title = "old"
direct_title = "new title"
enabled = false
say direct_score
say direct_title
say enabled

// Beginner-friendly choose regression fixture
word Direction = "north"

choose Direction (
    "south" (
        say "wrong branch"
    )
    "north" (
        say "north branch passed"
    )
    otherwise (
        say "wrong fallback"
    )
)

word unknown = "west"
choose unknown (
    "north" (
        say "wrong second branch"
    )
    otherwise (
        say "otherwise passed"
    )
)

// Numeric selectors are supported too; quoted branches are text values.
num score = 2
choose score (
    "1" (
        say "wrong numeric branch"
    )
    "2" (
        say "numeric text branch passed"
    )
    otherwise (
        say "wrong numeric fallback"
    )
)

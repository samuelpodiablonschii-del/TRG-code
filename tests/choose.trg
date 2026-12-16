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

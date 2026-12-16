// switch/case/default regression fixture
word mode = "ready"
switch mode (
    case "loading" (
        say "wrong branch"
    )
    case "ready" (
        say "string case passed"
    )
    default (
        say "wrong default"
    )
)

num score = 2
switch score (
    case 1 (
        say "wrong numeric branch"
    )
    case 2 (
        say "numeric case passed"
        break
        say "break failed"
    )
    default (
        say "wrong numeric default"
    )
)

word fallback = "unknown"
switch fallback (
    case "known" (
        say "wrong fallback branch"
    )
    default (
        say "default passed"
    )
)

switch mode (
    // This comment is ignored by the switch parser.
    default (
        say "wrong early default"
    )
    case "ready" (
        say "default order passed"
    )
)

enum Direction (
    north
    east
    south
    west
)
switch Direction.north (
    case "north" (
        say "enum member passed"
    )
    default (
        say "enum member failed"
    )
)

add (ui)
curve from x 10 y 20 to x 90 y 20 bend 30 color #A65BFF z 5 width 2
if error_count == 0 (
    say "TRG_CURVE_PASSED"
) else (
    say "TRG_CURVE_FAILED"
)

add (ui)
add (style)

style my-style
(
    label "hi"
    x 7
    y 8
    width 28
    height 10
    background #7043BE
    text #FFFFFF
)

button style my-style (
    say "clicked"
)

if error_count = 0 (
    say "TRG_STYLE_SHORTHAND_PASSED"
)

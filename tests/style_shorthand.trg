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
    font-color #FFFFFF
    font-size 0.4
    text-align center
    text-bold true
)

button name action label "hi" style my-style font-color #FFFFFF font-size 0.4 (
    say "clicked"
)

text caption "Styled" x 5 y 5 size 4 font-color #FFFFFF font-size 4 text-align center text-bold true

if error_count = 0 (
    say "TRG_STYLE_SHORTHAND_PASSED"
)
